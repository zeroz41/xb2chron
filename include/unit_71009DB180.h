#ifndef UNIT_71009DB180_H
#define UNIT_71009DB180_H

#include "unit_71009CB3F0.h"
#include "unit_71009CF7B0.h"
#include "unit_7100A54B80.h"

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
    // Not written (the index's inlined reader lock).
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
