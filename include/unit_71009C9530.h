#ifndef UNIT_71009C9530_H
#define UNIT_71009C9530_H

#include "unit_71009CCCF0.h"
#include "unit_71009827E0.h"  // TUnk_E55D50 (the node at +0xE0)
#include "unit_71009743E0.h"
#include "unit_71009CF7B0.h"
#include "unit_7100A6FA10.h"

// Wwise (Audiokinetic) 2024.1 MIDI code with no symbols, no RTTI: known by its tables only. The class and field names
// are not the original's; the SDK roles in the comments are inferred.

// An item of TUnk_E57AD0::m_gains (0x18 bytes): the context mutes itself when the product of the gains is 0. The
// names are not the original's.
struct TUnk_E57AD0Gain {
    AkUInt8 pad_0[0x10];
    AkReal32 m_fGain;  // +0x10
    AkUInt8 pad_14[0x4];
};

// Sets in_pKey's gain in io_pGains to in_fGain (finds the item by key and bit 0 of the kind, adds one when there is
// none; fn_71009CAE20 grows the array); the callers act on a true result (roles unproven; placeholder). Its
// callers: TUnk_E57AD0's fn_71009CA100 (m_gains) and the voice's fn_7100A43A30 (TUnk_E5BE80::m_gains).
bool fn_71009CA220(AkNodeArray<TUnk_E57AD0Gain>* io_pGains, const TUnk_A43A80Arg* in_pKey, AkReal32 in_fGain,
                   bool in_bFlag);

// table 0x7100E57AD0: the MIDI clip context (inferred the SDK's CAkMidiClipCtx; constructor fn_71009C9530, destructor
// fn_71009C9680, deleting destructor fn_71009C9840); 0x1A8 bytes. Bases: the MIDI context TUnk_E57C70 at +0, a child
// context TUnk_E54098 at +0x58, a listed context TUnk_E5BF98 at +0x70. Its new primary slots 9..12 implement
// TUnk_E5BF98's slots 10, 5, 6 and 7; slots 13..22 implement TUnk_E54098's (slots 13, 15, 19 and 20 are empty: which of
// TUnk_E54098's slots 1, 5, 6 and 7 each implements is not provable from the bytes). The +0x58 and +0x70 sub-tables'
// entries are thunks with the bodies inlined.
class TUnk_E57AD0 : public TUnk_E57C70, public TUnk_E54098, public TUnk_E5BF98 {
public:
    // Slot 8: the context's manager. Declared first: the table is emitted with it while the destructor is not
    // written.
    TUnk_E57CC8* fn_71009C9E50() override;
    virtual ~TUnk_E57AD0();
    AkUInt32 fn_71009CB3D0() override;  // slot 3: the key of the node at +0xE0, 0 without one
    AkUInt32 fn_71009CACB0(AkUInt32 in_uValue) override {
        if (m_pParent) {
            return m_pParent->fn_710097EEE0(in_uValue);
        }
        return in_uValue;
    }
    bool fn_71009CB3E0() override { return m_bStopped; }  // slot 5

    void fn_7100A43800(AkNodeParamTarget* io_pTarget, AkUInt32 in_paramID, AkUInt32 in_uArg2, AkReal32 in_fValue,
                       AkReal32 in_fArg) override {
        fn_7100970940(false);
    }
    void fn_710097BCA0(bool in_bFlag, AkUInt32 in_uValue) override {}
    void fn_710097BCB0(bool in_bFlag, const AkUInt64& in_uMask) override {}
    AkUInt64 fn_71009FD660() const override { return 0x200000000; }

    void fn_710097BC70() override {}
    // Stops the clip at in_uTime (-1: now; the earliest time wins otherwise).
    void fn_710097B590(AkUInt32 in_uTime) override;
    void fn_710097B7E0(void* in_pOwner, AkReal32 in_fValue) override {}
    void fn_710097B7C0(AkUInt32 in_uTime) override;
    void fn_710097B6B0() override;  // pauses (tells the manager once)
    void fn_710097B6E0() override;  // resumes (tells the manager once)
    void fn_710097B8A0(AkUInt32 in_paramID, AkReal32 in_fValue) override {}
    void fn_710097BC80() override {}
    void fn_710097B780() override { fn_71009CB350(); }
    void fn_710097B7A0() override { fn_71009CB370(); }

    bool fn_71009C9E90(const AkUInt8* in_pData);  // whether the media handle holds in_pData
    // Whether the media handle's data comes from the loaded bank in_pSlot (it compares the handle's +0x8, where
    // TUnk_9EB340::Take keeps a type 2 item's bank; the manager's fn_71009CD520 stops the contexts that use it).
    bool fn_71009C9E80(TUnk_9EB7D0* in_pSlot);
    // Takes the media again into a new handle: when it has data of the old size, the track reads it and m_handle takes
    // it over (true); else it is released (false, also without a bank manager). The manager's fn_71009CD520 /
    // fn_71009CD5E0 call it (role inferred: a reloaded bank's data; not written, 2 words of store pairing apart).
    bool fn_71009C9EA0();
    // Adds the context's due events for in_uFrame to io_pList (the manager's fn_71009CCEA0 collects them from every
    // context; not written).
    void fn_71009CA5E0(TUnk_9CB180List* io_pList, AkUInt32 in_uFrame);
    // Slot 7: drops the node held at m_pNode, then asks m_pMidiNode and its parents (up to the first that has its
    // own) for property 0x49 (m_uArg) and the flag given after it (m_uState: the bus index entry); looks that node
    // up (m_pNode, a reference held) and whether it is there (inferred: the clip's MIDI target node). Not written:
    // 40 words apart in block placement only (the original tests the item once per index entry).
    bool fn_71009CA980() override;
    // Property 0x48 of m_pMidiNode or its first parent that has its own; when it is 0, the own tempo of the first
    // parent with its own timing (0 without one).
    AkReal32 fn_71009C9D60();
    // Sets in_pKey's gain (fn_71009CA220) and mutes the context (m_bDisabled) when the product of the gains is 0;
    // the manager hears of it then (the E55D50 node's fn_71009849A0 / fn_7100984A40 call it).
    void fn_71009CA100(const TUnk_A43A80Arg* in_pKey, AkReal32 in_fGain, bool in_bFlag);

    TUnk_E57CC8* m_pMgr;            // +0xD8 (the name is not the original's)
    TUnk_E55D50* m_pMidiNode;       // +0xE0: a reference is held (role unproven; the name is not the original's)
    TUnk_A6F9E0* m_pMedia;          // +0xE8: fills m_handle (role unproven; the name is not the original's)
    TUnk_9EB340 m_handle;           // +0xF0 (the name is not the original's)
    TUnk_E57D08 m_track;            // +0x110: the MIDI track reader (the name is not the original's)
    AkNodeArray<TUnk_E57AD0Gain> m_gains;  // +0x180 (the name is not the original's)
    AkUInt32 m_uArgA;               // +0x190: a constructor argument (role unproven)
    AkUInt32 m_uArgB;               // +0x194: a constructor argument (role unproven)
    AkUInt32 m_uStopTime;           // +0x198: -1 from the constructor; the stop time (role unproven)
    AkUInt8 m_bPaused : 1;          // +0x19C bit 0 (role inferred: E54098 slots 3/4)
    AkUInt8 m_bStopReleased : 1;    // +0x19C bit 1: the stop's reference was dropped (role unproven)
    AkUInt8 m_bCtorFlag : 1;        // +0x19C bit 2: set by the constructor (role unknown)
    AkUInt8 m_bStopped : 1;         // +0x19C bit 3: stopped now (slot 5 answers it)
    AkUInt8 m_bLoading : 1;         // +0x19C bit 4 (role unproven)
    AkUInt8 pad_19C_5 : 3;
    TUnk_E57AD0* m_pNextInNode;     // +0x1A0: the node's list of clip contexts (the name is not the original's)
};

#endif
