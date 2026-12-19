#ifndef UNIT_7100A08570_H
#define UNIT_7100A08570_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "AK/SoundEngine/Common/AkIndexable.h"
#include "AK/Tools/Common/AkLock.h"
#include "unit_71009CF7B0.h"  // TUnk_9D02E0, g_pPlayingIdRegistry
#include "unit_71009DB180.h"  // g_pAudioMgr
#include "unit_71009F6DB0.h"  // TUnk_A70410
#include "unit_7100A48490.h"  // AkNodeArray
#include "unit_7100A54B80.h"  // TUnk_A56450

// Wwise (Audiokinetic) 2024.1 code of unit_7100A08570, no symbols or RTTI: the names are not the original's.

// One item of a TUnk_A085A0's play list (0x18 bytes): an audio node, a delay, the client's data and a counted block of
// external sources (TUnk_9D02E0). Lead, inferred: the SDK's AK::SoundEngine::DynamicSequence::PlaylistItem; role names,
// not the original's.
struct TUnk_A085A0Item {
    // Drops the reference on m_pExternalSrcs (fn_7100A099B0, unit_7100A099B0; out of line, not written).
    ~TUnk_A085A0Item();

    // The block's reference moves with the item: the old one is dropped first, the new one counted after the copy.
    TUnk_A085A0Item& operator=(const TUnk_A085A0Item& in_rCopy) {
        if (m_pExternalSrcs) {
            m_pExternalSrcs->fn_71009D02E0();
        }
        m_audioNodeID = in_rCopy.m_audioNodeID;
        m_msDelay = in_rCopy.m_msDelay;
        m_pCustomInfo = in_rCopy.m_pCustomInfo;
        m_pExternalSrcs = in_rCopy.m_pExternalSrcs;
        if (m_pExternalSrcs) {
            ++m_pExternalSrcs->m_iRef;
        }
        return *this;
    }

    AkUInt32 m_audioNodeID;        // +0x0
    AkInt32 m_msDelay;             // +0x4
    void* m_pCustomInfo;           // +0x8
    TUnk_9D02E0* m_pExternalSrcs;  // +0x10
};

// A play list of audio nodes the client plays one after the other on a game object (index object: reference count
// +0x14, a message's release runs slot 5). States: 0 stopped, 1 playing, 2 waiting for the next item. Lead, inferred:
// the SDK's CAkDynamicSequence; its table and constructor are not found yet. Named after its next-item function;
// role names, not the original's.
class TUnk_A085A0 : public TUnk_A1F340 {
public:
    // Takes the game object and a reference on it.
    void fn_7100A08570(TUnk_A70410* in_pGameObj);
    // The next item to play: its node (0 when the list is empty, then the state becomes 2), its delay and the
    // client's data; items without a node are dropped and notified (fn_7100A56DA0).
    AkUInt32 fn_7100A085A0(AkInt32& out_msDelay, void*& out_pCustomInfo);
    // Plays from the stopped or waiting state when not paused: takes the next item until one starts
    // (fn_7100A08840 answers AK_Success), notifying the ones that do not.
    AKRESULT fn_7100A08740(AkInt32 in_transitionDuration, AkUInt32 in_eFadeCurve);
    // Starts one item (not written).
    AKRESULT fn_7100A08840(AkUInt32 in_audioNodeID, AkInt32 in_msDelay, AkInt32 in_transitionDuration,
                           AkUInt32 in_eFadeCurve);
    // Stops (in_bBreak false) or breaks the playing items (not written; the state goes to 0).
    AKRESULT fn_7100A08BF0(AkInt32 in_transitionDuration, AkUInt32 in_eFadeCurve);
    void fn_7100A08C20(bool in_bBreak, AkInt32 in_transitionDuration, AkUInt32 in_eFadeCurve);
    // Breaks after the current item: stops with no fade when not stopped.
    AKRESULT fn_7100A08F40();
    // Plays again when it waits for an item and the list has one.
    void fn_7100A09860();
    // An action on the sequence of a game object (null: any): 0 stops, 1 pauses, 2 resumes (the pause count is kept;
    // the time paused adds up at m_uPausedTime). Lead, inferred: the SDK's AkActionOnEventType.
    void fn_7100A09890(AkUInt32 in_eAction, TUnk_A70410* in_pGameObj);

    // Clears the item waiting to play (its block is kept).
    void ClearQueuedItem() {
        m_queuedItem.m_audioNodeID = 0;
        m_queuedItem.m_pCustomInfo = 0;
    }

    AkNodeArray<TUnk_A085A0Item> m_playList;  // +0x18
    CAkLock m_lockPlaylist;                   // +0x28
    AkUInt32 m_eState;                        // +0x48
    TUnk_A70410* m_pGameObj;                  // +0x50
    TUnk_9D02E0* m_pExternalSrcs;             // +0x58: the playing item's block
    AkUInt8 pad_60[0xC];
    AkUInt32 m_playingID;                     // +0x6C
    AkUInt8 pad_70[0x20];
    TUnk_A085A0Item m_queuedItem;             // +0x90
    AkUInt32 m_uPauseCount;                   // +0xA8
    AkUInt32 m_uPauseTick;                    // +0xAC: the buffer tick of the first pause
    AkUInt32 m_uPausedTime;                   // +0xB0: buffer ticks spent paused
    AkUInt32 m_uBreakTime;                    // +0xB4: cleared by stop and break (role unproven)
};

#endif
