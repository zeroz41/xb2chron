#ifndef UNIT_71009CAE20_H
#define UNIT_71009CAE20_H

#include "unit_71009F6DB0.h"

// Wwise (Audiokinetic) 2024.1 MIDI code with no symbols, no RTTI: known by its tables only. The class and field names
// are not the original's; the SDK roles in the comments are inferred (the status-byte tests 0x80/0x90/0xB0..0xFB0 with
// controller 0x40, the per-channel loops).

class TUnk_E57CC8;

// A MIDI event as a context queues it (12 bytes, 4-aligned: copied with one 8-byte and one 4-byte move; fn_71009CB180
// tests the status byte at +0). The names are not the original's.
struct TUnk_9CB180Event {
    AkUInt8 m_uStatus;   // +0x0: the status byte
    AkUInt8 m_data[7];   // +0x1 (roles unproven)
    AkUInt32 m_uValue;   // +0x8 (role unproven)
};

// The event list fn_71009CB180 adds to (its 0x28-byte entries come from pool 0, sorted by frame); its layout is not
// recovered. The name is not the original's.
class TUnk_9CB180List;

// A counted block a MIDI context shares (fn_71009D02E0, unit_71009CF7B0, drops a reference: at 0 it gives the block of
// each 0x20-byte entry from +0x10 back to pool 0, then the block itself). The names are not the original's.
struct TUnk_9D02E0 {
    AkInt32 m_iRef;           // +0x0
    AkUInt32 m_uNumEntries;   // +0x4

    void fn_71009D02E0();
};

// What a MIDI context is made from (0x18 bytes; copied into TUnk_E57C70::m_source, adding a reference to m_pData).
// The names are not the original's.
struct TUnk_E57C70Source {
    TUnk_E57C70Source() : m_pData(0) {}
    ~TUnk_E57C70Source() {
        if (m_pData) {
            m_pData->fn_71009D02E0();
        }
    }
    TUnk_E57C70Source& operator=(const TUnk_E57C70Source& in_other) {
        m_uC = in_other.m_uC;
        m_uA = in_other.m_uA;
        m_uB = in_other.m_uB;
        TUnk_9D02E0* pData = in_other.m_pData;
        if (pData) {
            ++pData->m_iRef;
        }
        m_pData = pData;
        return *this;
    }

    TUnk_9D02E0* m_pData;  // +0x0
    AkUInt64 m_uA;         // +0x8 (role unproven)
    AkUInt32 m_uB;         // +0x10 (role unproven)
    AkUInt32 m_uC;         // +0x14 (role unproven)
};

// table 0x7100E57C70: the MIDI context base (inferred the SDK's CAkMidiBaseCtx; constructor fn_71009CAFB0, destructor
// fn_71009CB050; abstract: its deleting destructor fn_71009CB130 is a trap); 0x58 bytes. Counted (m_iRef: 1 from the
// constructor; fn_71009CB370 destroys it and gives it back to pool 0 at 0). A manager (TUnk_E57CC8) keeps its
// contexts in a list through m_pNextCtx. Pure slots are named after TUnk_E57AD0's overriders.
class TUnk_E57C70 {
public:
    TUnk_E57C70(TUnk_A70410* in_pGameObj, const AkUInt64* in_pKey, const TUnk_E57C70Source* in_pSource,
                AkUInt32 in_uArg);
    virtual ~TUnk_E57C70();
    virtual AkUInt32 fn_71009CB140();  // 1 when slot 7 answers true, else 2
    virtual AkUInt32 fn_71009CB3D0();  // 0 (TUnk_E57AD0 answers its node's key)
    // Slot 4: TUnk_E57AD0 asks its parent context (TUnk_E53FC0 slot 13) and hands the value back without one.
    virtual AkUInt32 fn_71009CACB0(AkUInt32 in_uValue) = 0;
    virtual bool fn_71009CB3E0();      // false
    virtual bool fn_71009CACE0() { return true; }  // slot 6 (the one copy is in unit_71009C9530)
    virtual bool fn_71009CA980() = 0;
    virtual TUnk_E57CC8* fn_71009C9E50() = 0;  // slot 8: the context's manager (fn_71009CB300 reads it)

    AkUInt32 fn_71009CB350();  // adds a reference; the new count
    AkUInt32 fn_71009CB370();  // drops a reference: at 0 destroys the context and gives it back to pool 0
    void fn_71009CB300();      // hands the context to its manager's fn_71009CBE00 when it has a manager and a node
    // Adds in_event at in_uFrame to io_pList (a 0x28-byte entry from pool 0; in_uOffset keeps 30 bits, the two flags
    // are its bits 30 and 31) for a channel message (status 0x80..0xEF) or 0xFE, unless m_bDisabled is set; raises
    // m_iRef. Not written (unit_71009CAE20).
    void fn_71009CB180(TUnk_9CB180List* io_pList, const TUnk_9CB180Event* in_pEvent, AkUInt32 in_uFrame,
                       AkUInt32 in_uOffset, bool in_bFlagA, bool in_bFlagB);

    TUnk_E57C70* m_pNextCtx;      // +0x8: the manager's list (TUnk_E57CC8::fn_71009CB540) (the name is not the original's)
    TUnk_A70410* m_pGameObj;      // +0x10: a reference is held (the name is not the original's)
    TUnk_E57C70Source m_source;   // +0x18
    AkUInt64 m_uKey;              // +0x30 (role unproven; the name is not the original's)
    AkUInt32 m_uArg;              // +0x38 (role unproven; the name is not the original's)
    TUnk_A4BE10* m_pNode;         // +0x40: null from the constructor, a reference is held (the name is not the original's)
    AkUInt8 m_uState;             // +0x48 (role unproven; the name is not the original's)
    AkInt32 m_iRef;               // +0x4C (the name is not the original's)
    bool m_bDisabled;             // +0x50: no MIDI events are queued while set (role unproven)
};

#endif
