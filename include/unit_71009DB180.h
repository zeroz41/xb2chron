#ifndef UNIT_71009DB180_H
#define UNIT_71009DB180_H

#include "unit_71009CB3F0.h"
#include "unit_71009CF7B0.h"
#include "unit_7100A54B80.h"
#include "unit_7100A227E0.h"
#include "unit_7100ACD620.h"
#include "unit_7100B49580.h"  // SpatialArray
#include "AkAudiolib/Common/AkHashTable.h"
#include "unit_7100A02D00.h"  // fn_7100A1F4B0
#include "unit_7100A3BD60.h"  // fn_7100A40360
#include "AK/SoundEngine/unit_7100B66060.h"  // g_fFreqRatio
#include "unit_71009743E0.h"
#include "unit_7100A48490.h"
#include "unit_710096A780.h"   // fn_710096C8C0
#include "unit_71009699A0.h"   // fn_710096A0E0
#include "unit_71009D4A80.h"   // fn_71009D4E80
#include "unit_7100A03900.h"   // fn_7100A040C0
#include "unit_7100A34280.h"   // TUnk_1CA668
#include "unit_7100A66EA0.h"   // TUnk_1CA628
#include "unit_7100A924E0.h"   // TUnk_1CBA30
#include "unit_7100A987D0.h"   // fn_7100A9C300
#include "unit_7100A90F00.h"   // g_pTransitionManager
#include "AK/Tools/Common/AkAtomic.h"  // AkAtomicDec32

// Wwise (Audiokinetic) 2024.1 code with no symbols, no RTTI: known by its tables and strings only. The class and
// field names are not the original's; the SDK roles in the comments are inferred.

// A queued event of TUnk_E58200 (0x18 bytes from pool 0), kept sorted by frame. The names are not the original's.
struct TUnk_E58200Item {
    TUnk_E58200Item(const TUnk_9CB180Event& in_event, AkUInt32 in_uFrame)
        : m_event(in_event), m_uFrame(in_uFrame), m_pNext(0) {}

    TUnk_9CB180Event m_event;   // +0x0
    AkUInt32 m_uFrame;          // +0xC: frames left before the event is due
    TUnk_E58200Item* m_pNext;   // +0x10
};

// table 0x7100E58200: a MIDI context fed with events from outside (inferred the SDK's CAkMidiDeviceCtx role: no node
// of its own, events queued by frame and handed on when due; constructor fn_71009DB180, destructor fn_71009DB200,
// deleting destructor fn_71009DB290); 0x78 bytes from a TUnk_E57C70 base. Its manager (m_pMgr) lists it while it
// plays. The names are not the original's.
class TUnk_E58200 : public TUnk_E57C70 {
public:
    TUnk_E58200(TUnk_E57CC8* in_pMgr, TUnk_A70410* in_pGameObj, const AkUInt64* in_pKey,
                const TUnk_E57C70Source* in_pSource, AkUInt32 in_uArg, bool in_bFlag);
    ~TUnk_E58200() override;
    // Slot 2: the base's answer; on 1 the playing id (m_source.m_uC) is registered and the manager lists the context.
    AkUInt32 fn_71009CB140() override;
    AkUInt32 fn_71009CACB0(AkUInt32 in_uValue) override;  // slot 4: in_uValue
    bool fn_71009CACE0() override;                        // slot 6: whether events are queued
    // Slot 7: looks the node m_uArg up in the engine's node index (m_pNode, a reference held); whether it is there.
    // Not written: g_pIndex->m_items[0].fn_71009E04C0<TUnk_A4BE10>(m_uArg) gives 40 words, the original tests the
    // item for null after the unlock where ours carries a flag (as the copy 0x71009E0600).
    bool fn_71009CA980() override;
    TUnk_E57CC8* fn_71009C9E50() override;                // slot 8: m_pMgr
    // Slot 9: stops once (unregisters the playing id, forgets the manager).
    virtual void fn_71009DB320();

    // Queues in_event at in_uFrame, after the events due no later (not once stopped).
    void fn_71009DB4C0(const TUnk_9CB180Event& in_event, AkUInt32 in_uFrame);
    // Advances by in_uFrames: the events due within them go to io_pList, the others wait that much less.
    void fn_71009DB5A0(TUnk_9CB180List* io_pList, AkUInt32 in_uFrames);
    bool fn_71009DB6A0();  // whether the context can go: no flag, the last reference, nothing queued
    void fn_71009DB6D0();  // pauses (tells the manager once)
    void fn_71009DB720();  // resumes (tells the manager once)

    TUnk_E57CC8* m_pMgr;          // +0x58
    TUnk_E58200Item* m_pLast;     // +0x60
    TUnk_E58200Item* m_pFirst;    // +0x68
    AkUInt8 m_bFlag : 1;          // +0x70 bit 0: a constructor argument (role unproven)
    AkUInt8 m_bStopped : 1;       // +0x70 bit 1: set by slot 9 (role inferred)
    AkUInt8 m_bPaused : 1;        // +0x70 bit 2 (role inferred: fn_71009DB6D0 / fn_71009DB720)
};

// Takes the system tick into *out_piTime (inferred the SDK's AKPLATFORM::PerformanceCounter: the perform prologue job
// computes the address before the tick call).
inline void AkPerformanceCounter(AkInt64* out_piTime) {
    *out_piTime = nn::os::GetSystemTick().GetInt64Value();
}

// Waits for *in_pVal to drop to 0: spins (yield hint) for g_fFreqRatio * 0.01 ticks, then sleeps in steps
// (fn_7100AD01F0) until it does (inferred the SDK's AkSpinWaitForZero; the RenderAudio fn_71009DCA00 and the queue
// reservation fn_71009DCB40 wait for the message writers with it).
inline void AkSpinWaitForZero(volatile AkInt32* in_pVal) {
    if (AkAtomicLoad32(in_pVal) == 0) {
        return;
    }
    AkInt64 iEndSpinTime;
    AkPerformanceCounter(&iEndSpinTime);
    iEndSpinTime += (AkInt64)(g_fFreqRatio * 0.01);
    while (AkAtomicLoad32(in_pVal) != 0) {
        __builtin_arm_yield();
        AkInt64 iCurrentTime;
        AkPerformanceCounter(&iCurrentTime);
        if (iCurrentTime > iEndSpinTime) {
            break;
        }
    }
    while (AkAtomicLoad32(in_pVal) != 0) {
        fn_7100AD01F0();
    }
}

// The audio manager's queue of messages from the sound-engine API (a ring of bytes; inferred the SDK's message queue in
// CAkAudioMgr). Its constructor clears the pointers only. The names are not the original's.
struct TUnk_1CA618Queue {
    TUnk_1CA618Queue() : m_pRead(0), m_pWrite(0), m_pBase(0), m_pEnd(0) {}

    // Takes in_uSize bytes from pool 0x10: 1 (AK_Success), or 2 (AK_Fail) without them.
    AKRESULT Init(AkUInt32 in_uSize) {
        m_pBase = static_cast<AkUInt8*>(fn_710096C370(0x10, in_uSize));
        if (!m_pBase) {
            return AK_Fail;
        }
        __atomic_store_n(&m_pRead, m_pBase, __ATOMIC_RELEASE);
        __atomic_store_n(&m_pWrite, m_pBase, __ATOMIC_RELEASE);
        m_uSize = in_uSize;
        m_pEnd = m_pBase + in_uSize;
        return AK_Success;
    }
    // Gives the ring back to pool 0x10.
    void Term() {
        if (m_pBase) {
            fn_710096C3B0(0x10, m_pBase);
            m_pBase = 0;
        }
    }

    AkUInt8* m_pRead;   // +0x0: the next message to perform (atomic)
    AkUInt8* m_pWrite;  // +0x8: where the next message goes (atomic)
    AkUInt8* m_pBase;   // +0x10
    AkUInt8* m_pEnd;    // +0x18
    AkUInt32 m_uSize;   // +0x20
};

// An item of the audio manager's pending-action lists (0x18 bytes). The names are not the original's.
struct TUnk_1CA618PendingItem {
    TUnk_1CA618PendingItem* m_pNext;  // +0x0
    // +0x8: the order key: the action's due tick in m_pending (fn_71009E2300), its target's id in m_pausedPending
    // (fn_71009E2040)
    AkUInt32 m_uKey;
    AkUInt8 pad_C[0x4];
    AkActionPending* m_pPending;       // +0x10: the pending action (fn_71009E36E0 reads its action)
};

// A list of the audio manager's pending actions over a pool of 0x20 items kept from pool 0 (0x28 bytes; inferred the
// SDK's CAkList2 with its kept item pool). The names are not the original's.
struct TUnk_1CA618PendingList {
    TUnk_1CA618PendingList() : m_pFirst(0), m_pLast(0), m_pFree(0), m_pPool(0), m_uPoolSize(0), m_uLength(0) {}

    // Takes the pool and chains its items as the free list: 1 (AK_Success), or 0x34 (AK_InsufficientMemory).
    AKRESULT Init() {
        m_pPool = static_cast<TUnk_1CA618PendingItem*>(fn_710096C370(0, 0x20 * sizeof(TUnk_1CA618PendingItem)));
        if (!m_pPool) {
            return AK_InsufficientMemory;
        }
        m_pFree = m_pPool;
        m_uPoolSize = 0x20;
        TUnk_1CA618PendingItem* pItem = m_pFree;
        TUnk_1CA618PendingItem* pLast;
        for (AkUInt32 i = 0; i < m_uPoolSize; ++i) {
            pLast = pItem;
            pItem->m_pNext = pItem + 1;
            ++pItem;
        }
        pLast->m_pNext = 0;
        return AK_Success;
    }

    // Unlinks in_pItem (in_pPrev is the item before it) and puts it on the free list (inferred CAkList2::RemoveItem).
    void RemoveItem(TUnk_1CA618PendingItem* in_pItem, TUnk_1CA618PendingItem* in_pPrev) {
        if (in_pItem == m_pFirst) {
            m_pFirst = in_pItem->m_pNext;
        } else {
            in_pPrev->m_pNext = in_pItem->m_pNext;
        }
        if (in_pItem == m_pLast) {
            m_pLast = in_pPrev;
        }
        in_pItem->m_pNext = m_pFree;
        m_pFree = in_pItem;
        --m_uLength;
    }

    // Lists in_pPending at in_uKey, after the items of keys no greater; the item comes from the free list, else from
    // pool 0 (kept on the free list afterwards): AK_Success, or AK_InsufficientMemory (inferred the SDK's
    // CAkMultiKeyList::Insert over CAkList2's kept items).
    AKRESULT Insert(AkUInt32 in_uKey, AkActionPending* in_pPending) {
        if (!m_pFree) {
            TUnk_1CA618PendingItem* pNew =
                static_cast<TUnk_1CA618PendingItem*>(fn_710096C370(0, sizeof(TUnk_1CA618PendingItem)));
            if (!pNew) {
                return AK_InsufficientMemory;
            }
            pNew->m_pNext = m_pFree;
            m_pFree = pNew;
        }
        m_pFree->m_uKey = in_uKey;
        m_pFree->m_pPending = in_pPending;
        TUnk_1CA618PendingItem* pItem = m_pFirst;
        if (!pItem) {
            m_pLast = m_pFree;
            m_pFree = m_pFree->m_pNext;
            m_pLast->m_pNext = 0;
            m_pFirst = m_pLast;
        } else {
            TUnk_1CA618PendingItem* pNew;
            if (in_uKey < pItem->m_uKey) {
                pNew = m_pFree;
                m_pFirst = pNew;
            } else {
                TUnk_1CA618PendingItem* pPrev;
                do {
                    pPrev = pItem;
                    pItem = pItem->m_pNext;
                } while (pItem && pItem->m_uKey <= in_uKey);
                pNew = m_pFree;
                if (!pItem) {
                    m_pLast = pNew;
                }
                pPrev->m_pNext = pNew;
            }
            m_pFree = m_pFree->m_pNext;
            pNew->m_pNext = pItem;
        }
        ++m_uLength;
        return AK_Success;
    }

    // An item with the one before it (inferred CAkList2::IteratorEx).
    struct IteratorEx {
        IteratorEx& operator++() {
            pPrevItem = pItem;
            pItem = pItem->m_pNext;
            return *this;
        }

        TUnk_1CA618PendingItem* pItem;
        TUnk_1CA618PendingItem* pPrevItem;
    };
    IteratorEx BeginEx() {
        IteratorEx it;
        it.pItem = m_pFirst;
        it.pPrevItem = 0;
        return it;
    }
    // Removes the iterator's item; the iterator returned is at the next one.
    IteratorEx Erase(const IteratorEx& in_rIter) {
        IteratorEx returnedIt;
        returnedIt.pItem = in_rIter.pItem->m_pNext;
        returnedIt.pPrevItem = in_rIter.pPrevItem;
        RemoveItem(in_rIter.pItem, in_rIter.pPrevItem);
        return returnedIt;
    }
    // Moves every item to the free list (inferred CAkList2::RemoveAll).
    void RemoveAll() {
        while (m_pFirst) {
            TUnk_1CA618PendingItem* pItem = m_pFirst;
            m_pFirst = pItem->m_pNext;
            if (m_pLast == pItem) {
                m_pLast = 0;
            }
            pItem->m_pNext = m_pFree;
            m_pFree = pItem;
            --m_uLength;
        }
    }
    bool InPool(TUnk_1CA618PendingItem* in_pItem) {
        return in_pItem >= m_pPool && in_pItem < m_pPool + m_uPoolSize;
    }
    // Empties the list and gives back the items taken outside the pool, then the pool (inferred CAkList2::Term).
    void Term() {
        RemoveAll();
        TUnk_1CA618PendingItem* pItem = m_pFree;
        while (pItem) {
            TUnk_1CA618PendingItem* pNext = pItem->m_pNext;
            if (!InPool(pItem)) {
                fn_710096C3B0(0, pItem);
            }
            pItem = pNext;
        }
        if (m_pPool) {
            fn_710096C3B0(0, m_pPool);
            m_pPool = 0;
        }
        m_pFirst = 0;
        m_pLast = 0;
        m_pFree = 0;
        m_uPoolSize = 0;
    }

    TUnk_1CA618PendingItem* m_pFirst;  // +0x0
    TUnk_1CA618PendingItem* m_pLast;   // +0x8
    TUnk_1CA618PendingItem* m_pFree;   // +0x10
    TUnk_1CA618PendingItem* m_pPool;   // +0x18
    AkUInt32 m_uPoolSize;              // +0x20
    AkUInt32 m_uLength;                // +0x24
};

// A handler of the audio manager's message type 0x38 (0x20 bytes): fn_71009DC500 hands a message with its id to its
// callback. The names are not the original's.
struct TUnk_1CA618Handler {
    AkUInt32 m_uId;  // +0x0
    AkUInt8 pad_4[0x1C];
};

// What the audio manager renders this time (0xC bytes at its start; written by the perform jobs). The names are not
// the original's.
struct TUnk_1CA618Frame {
    AkUInt32 m_uNumBuffers;  // +0x0: the buffers due (fn_71009DED20)
    // +0x4: the buffers rendered in this perform (EndPerformIteration moves one from m_uNumBuffers; signed: the
    // ProcessPlayCmds job compares it with uMaxBuffersPerPerform by b.le)
    AkInt32 m_iNumDone;
    bool m_bRender;          // +0x8: some buffers are due
};

// A message of the audio manager's queue (inferred the SDK's AkQueuedMsg): its size and type, then the type's
// payload at +4. 4-byte packed: the payloads' 64-bit game objects sit at +4 (stur in every poster). The payload names
// follow the sound-engine calls that post them (inferred from their arguments); the names are not the original's.
#pragma pack(push, 4)
// Type 7: a state group's state (inferred SetState: the two flags are stored as 16-bit values).
struct TUnk_1CA618MsgState {
    AkUInt32 uStateGroupID;    // +0x4
    AkUInt32 uStateID;         // +0x8
    AkUInt16 bSkipTransition;  // +0xC
    AkUInt16 bSkipExtension;   // +0xE
};
// Type 8: a game object's switch (inferred SetSwitch).
struct TUnk_1CA618MsgSwitch {
    AkUInt64 gameObjID;       // +0x4
    AkUInt32 uSwitchGroupID;  // +0xC
    AkUInt32 uSwitchStateID;  // +0x10
};
// Type 11: registers a game object (inferred RegisterGameObj; the flag is always cleared, role unproven).
struct TUnk_1CA618MsgRegisterObj {
    AkUInt64 gameObjID;  // +0x4
    bool bFlag;          // +0xC
};
// Type 12: unregisters a game object (inferred UnregisterGameObj).
struct TUnk_1CA618MsgUnregisterObj {
    AkUInt64 gameObjID;  // +0x4
};
// Type 20: an emitter's output volume towards a listener (inferred SetGameObjectOutputBusVolume).
struct TUnk_1CA618MsgOutputVolume {
    AkUInt64 emitterID;   // +0x4
    AkUInt64 listenerID;  // +0xC
    AkReal32 fVolume;     // +0x14
};
// Type 2: an RTPC's value on a game object (inferred SetRTPCValue without a transition; the playing id is 0 there).
struct TUnk_1CA618MsgRtpc {
    AkUInt64 gameObjID;   // +0x4
    AkUInt32 uRtpcID;     // +0xC
    AkReal32 fValue;      // +0x10
    AkUInt32 playingID;   // +0x14
};
// Type 3: the same over a transition (inferred SetRTPCValue with a change duration or the interpolation bypassed).
struct TUnk_1CA618MsgRtpcTransition {
    TUnk_1CA618MsgRtpc rtpc;                 // +0x4
    AkInt32 iTransitionDuration;             // +0x18 (milliseconds)
    AkInt32 eFadeCurve;                      // +0x1C
    bool bBypassInternalValueInterpolation;  // +0x20
};
// Type 13: a game object's position (inferred SetPosition).
struct TUnk_1CA618MsgPosition {
    AkUInt64 gameObjID;             // +0x4
    TUnk_9D20D0Position position;   // +0xC
    AkUInt8 eFlags;                 // +0x3C
};
// Type 33: stops a playing id (inferred StopPlayingID).
struct TUnk_1CA618MsgStopPlayingID {
    AkUInt32 playingID;              // +0x4
    AkInt32 uTransitionDuration;     // +0x8
    AkInt32 eFadeCurve;              // +0xC
};
// Type 57: an action on a playing id (fn_71009D3ED0; inferred ExecuteActionOnPlayingID: 1 pause, 2 resume).
struct TUnk_1CA618MsgPlayingIDAction {
    AkInt32 eActionType;          // +0x4
    AkUInt32 playingID;           // +0x8
    AkInt32 uTransitionDuration;  // +0xC
    AkInt32 eFadeCurve;           // +0x10
};
// Type 47: whether the system's audio output is the TV / external one (role inferred from fn_7100AD06C0).
struct TUnk_1CA618MsgExternalOutput {
    AkUInt64 outputDeviceID;  // +0x4
    bool bExternalOutput;     // +0xC
};
// Type 26: a bank slot to unload (TUnk_9F3320::fn_71009F3BA0 queues it; inferred the SDK's KillBank message).
struct TUnk_1CA618MsgUnloadSlot {
    TUnk_9EB7D0* pSlot;  // +0x4
};
// Type 55: the main output's settings (TUnk_1CA618::fn_71009E3E90 posts the init settings' copy at +0x24; role
// inferred).
struct TUnk_1CA618MsgOutputSettings {
    TUnk_A22960 settings;  // +0x4
};
// Type 53: sends plug-in custom game data to a bus (inferred SendPluginCustomGameData; the buffer was copied from pool 5).
struct TUnk_1CA618MsgPluginCustomData {
    AkUInt32 busID;         // +0x4
    AkUInt64 busObjectID;   // +0x8
    AkPluginType eType;     // +0x10
    AkUInt32 uCompanyID;    // +0x14
    AkUInt32 uPluginID;     // +0x18
    void* pData;            // +0x1C
    AkUInt32 uSizeInBytes;  // +0x24
};
// Type 40: seeks an event's sounds on a game object (inferred SeekOnEvent with a position in milliseconds; the event
// keeps the reference its lookup took).
class TUnk_E5A598;  // unit_7100A02D00.h
struct TUnk_1CA618MsgSeekOnEvent {
    AkUInt64 gameObjID;              // +0x4
    TUnk_E5A598* pEvent;             // +0xC
    AkUInt32 eventID;                // +0x14
    AkInt32 iPosition;               // +0x18
    AkUInt32 playingID;              // +0x1C
    AkUInt16 bIsPercent;             // +0x20
    AkUInt16 bSeekToNearestMarker;   // +0x22
};
struct TUnk_1CA618Msg {
    AkUInt16 uSize;  // +0x0
    AkUInt16 uType;  // +0x2
    union {
        TUnk_1CA618MsgPosition position;
        TUnk_1CA618MsgStopPlayingID stopPlayingID;
        TUnk_1CA618MsgPlayingIDAction playingIDAction;
        TUnk_1CA618MsgExternalOutput externalOutput;
        TUnk_1CA618MsgState state;
        TUnk_1CA618MsgSwitch switchState;
        TUnk_1CA618MsgRegisterObj registerObj;
        TUnk_1CA618MsgUnregisterObj unregisterObj;
        TUnk_1CA618MsgOutputVolume outputVolume;
        TUnk_1CA618MsgRtpc rtpc;
        TUnk_1CA618MsgRtpcTransition rtpcTransition;
        TUnk_1CA618MsgPluginCustomData pluginCustomData;
        TUnk_1CA618MsgUnloadSlot unloadSlot;
        TUnk_1CA618MsgOutputSettings outputSettings;
        TUnk_1CA618MsgSeekOnEvent seekOnEvent;
    };
};
#pragma pack(pop)

// The audio manager (0xF0 bytes from pool 0x10, behind *lbl_71011CA618; made and initialized by fn_71009D1200, ended
// and deleted by fn_71009D1AC0; inferred the SDK's CAkAudioMgr: fn_71009DCE90 passes the job names
// "CAkAudioMgr::PerformPrologue" etc.). No vtable. The names are not the original's.
class TUnk_ContinueItem;  // the fade-back record (unit_71009E50F0.h)
class TUnk_1CA618 {
public:
    TUnk_1CA618();   // fn_71009DC120
    ~TUnk_1CA618();  // fn_71009DC190
    // Allocates the message queue and the two pending lists, then takes the tick: 1 (AK_Success), 2 without the
    // queue, 0x34 without a list (inferred Init).
    AKRESULT fn_71009DC1E0();
    void fn_71009DC2F0();  // takes the system tick into m_iLastTick (role unproven)
    AkUInt32 fn_71009DED20();     // the buffers due since m_iLastTick (inferred)
    // Makes the iteration jobs BeginPerformIteration, ProcessMsgQueue and ProcessPlayCmds (role from the job names).
    AkJobResult fn_71009DEEF0();
    // Processes the message queue (inferred: in_bFlag role unproven); sets *out_pbRecount when the buffers due must be
    // counted again, answers whether it processed something (the ProcessMsgQueue job).
    bool fn_71009DD060(bool in_bFlag, bool* out_pbRecount);
    bool fn_71009E1020();  // works the pending actions due by m_uBufferTick; answers whether any (role unproven)
    // Makes the jobs ProcessAllCommands, EndRender and EndPerformIteration (role from the job names).
    AkJobResult fn_71009DF040();
    // The work of the jobs named "CAkAudioMgr::ProcessMsgQueue", "CAkAudioMgr::ProcessPlayCmds" and
    // "CAkAudioMgr::EndPerformIteration" (no symbols: inlined into their jobs only).
    AkJobResult ProcessMsgQueue();
    static AkJobResult ProcessPlayCmds(TUnk_1CA618* in_pMgr);
    AkJobResult EndPerformIteration();
    // Counts the buffers due (none when in_bFlag is set; role unproven) into m_frame, resets the output when no buffer
    // came for longer than the hardware timeout, then makes the iteration jobs (fn_71009DEEF0). Named after its job
    // "CAkAudioMgr::BeginPerform" (it has no symbol: inlined into the job only).
    AkJobResult BeginPerform(bool in_bFlag);
    // Performs once (inferred Perform); in_bFlag role unproven.
    void fn_71009DCE90(bool in_bFlag);
    void fn_71009DEED0();  // performs, unless rendering offline (the audio thread's loop calls it)
    void fn_71009E3800();  // stops the audio thread, or else ends the performing in this thread (inferred StopThread)
    // On the pending actions of a node (fn_71009E1280 stop, fn_71009E1560 pause, fn_71009E18C0 resume,
    // fn_71009E1BE0 break).
    AKRESULT fn_71009E1280(TUnk_A4BE10* in_pNode, TUnk_A70410* in_pGameObj, AkUInt32 in_playingID);
    void fn_71009E1560(TUnk_A4BE10* in_pNode, TUnk_A70410* in_pGameObj, bool in_bFlag, AkUInt32 in_playingID);
    void fn_71009E18C0(TUnk_A4BE10* in_pNode, TUnk_A70410* in_pGameObj, bool in_bFlag, AkUInt32 in_playingID);
    AKRESULT fn_71009E1BE0(TUnk_A4BE10* in_pNode, TUnk_A70410* in_pGameObj, AkUInt32 in_playingID);
    // On all pending actions but the excepted objects' (fn_71009E2760 pause, fn_71009E2BA0 stop, fn_71009E3240
    // resume).
    void fn_71009E2760(TUnk_A70410* in_pGameObj, AkNodeArray<AkNodeObjectKey>* in_pExceptList, bool in_bFlag,
                       AkUInt32 in_playingID);
    AKRESULT fn_71009E2BA0(TUnk_A70410* in_pGameObj, AkNodeArray<AkNodeObjectKey>* in_pExceptList,
                       AkUInt32 in_playingID);
    void fn_71009E3240(TUnk_A70410* in_pGameObj, AkNodeArray<AkNodeObjectKey>* in_pExceptList, bool in_bFlag,
                       AkUInt32 in_playingID);
    // Every running pending action of in_pGameObj (any when null) and in_playingID (any when 0) that is a play and
    // continue (0x503) and not an exception resumes its transitions (fn_71009E3240 ends with it; inferred
    // ResumeNotPausedPendingAction; in_bFlag unused).
    void fn_71009E3540(TUnk_A70410* in_pGameObj, AkNodeArray<AkNodeObjectKey>* in_pExceptList, bool in_bFlag,
                       AkUInt32 in_playingID);
    // Whether in_pAction's target, one of its parents or of the first output bus up the chain and that bus's own
    // output buses is in in_pExceptList (key: the node's id and whether it is a bus); false for no list or no target
    // (inferred IsAnException; `this` unused).
    bool fn_71009E29E0(TUnk_E58508* in_pAction, AkNodeArray<AkNodeObjectKey>* in_pExceptList);
    // m_uBufferTick (the "CAkLEngine::SoftwarePerformEpilogue" job notes it on a sink starvation; inferred the SDK's
    // CAkAudioMgr::GetBufferTick).
    AkUInt32 GetBufferTick() const { return m_uBufferTick; }
    // Renders: wakes the audio thread, or performs in the caller (inferred RenderAudio; in_bFlag role unproven).
    AKRESULT fn_71009DCA00(bool in_bAllowSyncRender, bool in_bFlag);
    // Whether the queue holds messages (read and write positions differ; inferred the SDK's message queue IsEmpty).
    bool HasMessages() { return AkAtomicLoadPtr(&m_queue.m_pRead) != AkAtomicLoadPtr(&m_queue.m_pWrite); }
    // Reserves a message of in_uType and in_uSize bytes in the queue (size and type stored) and raises
    // m_iPendingWriters; FinishQueueWrite drops it again (inferred ReserveQueue).
    TUnk_1CA618Msg* fn_71009DCB40(AkUInt16 in_uType, AkUInt32 in_uSize);
    // The writer of a reserved message is done (inferred FinishQueueWrite).
    void FinishQueueWrite() { AkAtomicDec32(&m_iPendingWriters); }
    // Starts performing: under the engine's lock, the audio thread when the engine has one, else the lower engine's
    // fn_7100A22840 (AK_Success); then renders once (the sound engine's init fn_71009D1200 calls it; inferred Start).
    AKRESULT fn_71009E3770();
    // Every pending action of type 0x503 (play and continue), running or paused, forgets in_pFadeBack (inferred the
    // SDK's ClearCrossFadeOccurence).
    void fn_71009E36E0(TUnk_ContinueItem* in_pFadeBack);
    // Posts the main output's settings (message type 55; fn_71009EE920 passes the init settings' copy at +0x24).
    void fn_71009E3E90(const TUnk_A22960* in_pSettings);
    // Moves a paused pending action back to m_pending (its due tick moved on by the time it was paused), in due-tick
    // order; flushes the action when no list item can be had (inferred TransferToPending; not written).
    void fn_71009E2300(AkActionPending* in_pPending);
    // Queues in_pPending to run in_uFrameOffset samples on (in_bFlag: bit 0 tested; 0x270 bytes, not written; callers
    // fn_7100ADD800 and seven more; lead: the SDK's EnqueueOrExecuteAction, inferred).
    void fn_71009DF360(AkActionPending* in_pPending, AkUInt32 in_uFrameOffset, bool in_bFlag);
    // Runs the actions of in_pEvent: a pending action per action (global ones without a game object; game-object ones
    // only for an object with a position component) carrying the playing ids and the custom parameters, queued with
    // g_pAudioMgr->fn_71009DF360 (inferred ExecuteEvent; static: the original takes the event first and reaches the
    // manager through g_pAudioMgr; in_gameObjID unused). Callers: TUnk_E57D28::fn_71009CFDE0 and three more.
    static void fn_71009DF1A0(TUnk_E5A598* in_pEvent, TUnk_A70410* in_pGameObj, AkUInt64 in_gameObjID,
                              AkUInt32 in_playingID, AkUInt32 in_targetPlayingID,
                              const TUnk_A567A0Params& in_customParams, AkUInt32 in_uFrameOffset, bool in_bFlag);
    // Resumes the paused pending actions of in_playingID: those paused once more than resumed only count down
    // (inferred ResumePausedPendingItems).
    void fn_71009E0D20(AkUInt32 in_playingID);
    // Ends every paused (fn_71009DC7C0) / waiting (fn_71009DC8E0) pending action without running it (the term
    // fn_71009DC320 calls both; inferred RemoveAllPausedPendingAction / RemoveAllPendingAction).
    void fn_71009DC7C0();
    void fn_71009DC8E0();
    // Gives back what the queued messages still hold (fn_71009DC500, not written; inferred the queue's flush), ends
    // the pending actions, then frees the queue and both lists (fn_71009DC320; inferred Term).
    void fn_71009DC500();
    void fn_71009DC320();
    // Lists in_pPending as paused under its target's id with in_uPauseCount pauses still to resume, noting the paused
    // tick; flushes the action when no list item can be had (inferred InsertAsPaused).
    void fn_71009E2040(AkUInt32 in_uElementID, AkActionPending* in_pPending, AkUInt32 in_uPauseCount);
    // Pauses the pending actions of in_playingID (fn_71009E0BE0) / of in_pAction (fn_71009E2200): paused ones count
    // one more pause, waiting ones move to m_pausedPending (inferred PausePending; actions of type 0x1820 are left
    // alone by playing id).
    void fn_71009E0BE0(AkUInt32 in_playingID);
    void fn_71009E2200(TUnk_E58508* in_pAction);
    // On the pending actions of in_pAction for in_pNode, by in_eKind (2 and 3 walk the pending list; 1 always; not
    // written). TUnk_E5B720::fn_7100A32D80 passes kind 3 for each node of a note's actions (role unproven).
    AKRESULT fn_71009E24C0(TUnk_E58508* in_pAction, TUnk_A4BE10* in_pNode, AkUInt32 in_eKind);
    // The reverse for the pending actions of in_pAction: one pause less each (TUnk_9CD990::fn_71009CEA00 and
    // fn_71009CE380 call it; inferred ResumePausedPending, the name is not the original's).
    void fn_71009E30C0(TUnk_E58508* in_pAction);
    // The same for the paused pending actions of the action in_actionID (and of in_playingID, unless 0): AK_Success
    // (fn_71009DF5E0 calls it; inferred ResumePausedPendingItems, the name is not the original's).
    AKRESULT fn_71009DFE60(AkUInt32 in_actionID, AkUInt32 in_playingID);
    // Pauses one pending action: a waiting one moves to m_pausedPending, a paused one counts one more pause (a
    // play-and-continue action passes on its own pause count); AK_Success (inferred PausePending of one action).
    AKRESULT fn_71009E3D80(AkActionPending* in_pPending);
    // Whether in_pAction's target is in_pNode or under it: a bus (slot 2 answers 4) is searched along the target's
    // output busses, any other node along its parents (inferred the SDK's IsElementOf).
    bool fn_71009E1F00(TUnk_A4BE10* in_pNode, TUnk_E58508* in_pAction);
    // Wakes the audio thread (the sink context's slot 16 fn_7100A3ADE0, inlined; inferred the SDK's
    // CAkAudioMgr::WakeupEventsConsumer).
    void WakeupEventsConsumer() { m_audioThread.fn_7100ACFFC0(); }

private:
    TUnk_1CA618Frame m_frame;                 // +0x0
    AkUInt8 pad_C[0x4];
    TUnk_1CA618Queue m_queue;                 // +0x10
    TUnk_1CA618PendingList m_pending;         // +0x38 (fn_71009DC8E0 ends its actions; role unproven)
    TUnk_1CA618PendingList m_pausedPending;   // +0x60 (fn_71009DC7C0 ends its actions; role unproven)
    AkUInt32 m_uBufferTick;                   // +0x88: compared with the pending actions' ticks (role inferred)
    // +0x8C: atomically counted by fn_71009DCA00 (role unproven). Volatile (the SDK's AkAtomic32 role): the
    // constructor stores it alone.
    volatile AkInt32 m_iPerformCount;
    TUnk_ACFFA0 m_audioThread;                // +0x90
    AkInt64 m_iLastTick;                      // +0xC0: the system tick of the last buffer (role inferred)
    AkInt64 m_iThisTick;                      // +0xC8: fn_71009DED20 counts the buffers due since m_iLastTick
    // +0xD0: the performs that found no buffer due; BeginPerform resets the output once they pass the hardware
    // timeout (inferred m_uCallsWithoutTicks)
    AkUInt32 m_uCallsWithoutBuffers;
    // +0xD4: fn_71009DCA00 waits for it to drop to 0 (role inferred). Volatile (the SDK's AkAtomic32 role).
    volatile AkInt32 m_iPendingWriters;
    AkReal32 m_fFractionalBuffers;            // +0xD8: the part of a buffer fn_71009DED20 carries over
    // +0xDC: set when ProcessMsgQueue processed something; ProcessPlayCmds then updates g_pObjectRegistry once and
    // clears it (role unproven)
    bool m_bState;
    SpatialArray<TUnk_1CA618Handler, 0> m_handlers;  // +0xE0
};

extern TUnk_1CA618* g_pAudioMgr;  // lbl_71011CA618 (the name is not the original's)

// The sizes of the queued messages the sound-engine API reserves (inferred the SDK's AkQueuedMsg::Sizeof_* role):
// each caller reserves its message type (the number after the caller) with this size through fn_71009DCB40.
AkUInt16 fn_71009DC010();  // fn_71009D2260, type 39
AkUInt16 fn_71009DC020();  // fn_71009D0380
AkUInt16 fn_71009DC030();  // fn_71009D2BA0, type 1
AkUInt16 fn_71009DC040();  // fn_71009CF980 / fn_71009CFA90 / fn_71009D2580, type 2
AkUInt16 fn_71009DC050();  // the same callers, type 3
AkUInt16 fn_71009DC060();  // fn_71009D2830, type 7
AkUInt16 fn_71009DC070();  // fn_71009D26E0, type 8
AkUInt16 fn_71009DC080();  // fn_71009D32B0, type 11
AkUInt16 fn_71009DC090();  // fn_71009D3340, type 12
AkUInt16 fn_71009DC0A0();  // fn_71009D20D0, type 13
AkUInt16 fn_71009DC0B0();  // fn_71009D28D0, type 20
AkUInt16 fn_71009DC0C0();  // fn_71009F3BA0, type 26
AkUInt16 fn_71009DC0D0();  // fn_71009D3E50, type 33
AkUInt16 fn_71009DC0E0();  // fn_71009D3ED0, type 57
AkUInt16 fn_71009DC0F0();  // fn_71009D2FC0, type 40
AkUInt16 fn_71009DC100();  // fn_71009D2B00, type 47
AkUInt16 fn_71009DC110();  // fn_71009CFBA0, type 53

#endif
