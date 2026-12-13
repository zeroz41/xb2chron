#ifndef UNIT_71009CCCF0_H
#define UNIT_71009CCCF0_H

#include "unit_71009CB3F0.h"
#include "unit_7100979E10.h"
#include "unit_7100A89490.h"  // AkStatePoolList

// A MIDI event (8 bytes; inferred the SDK's AkMidiEvent: a type byte, a channel byte, then a 4-aligned union whose
// note view holds the note and the velocity at +4/+5). The names are not the original's.
struct TUnk_MidiEvent {
    AkUInt8 m_byType;      // +0x0: 0x80 note off, 0x90 note on
    AkUInt8 m_byChan;      // +0x1: 0xFF for none
    AkUInt8 pad_2[0x2];
    AkUInt8 m_byNote;      // +0x4
    AkUInt8 m_byVelocity;  // +0x5
    AkUInt8 pad_6[0x2];
};

// A link of TUnk_9CD6A0's voice list. The names are not the original's.
struct TUnk_9CD6A0Voice {
    TUnk_9CD6A0Voice* m_pNext;  // +0x0
    AkUInt8 pad_8[0x8];
    TUnk_E5BE80* m_pVoice;      // +0x10
};

class TUnk_E58418;

// A play-and-continue action a note holds, with the kind it was given (TUnk_E58418::fn_71009E51B0 adds them). Role
// names, not the original's.
struct TUnk_9CD6A0PlayAction {
    AkUInt32 m_uKind;           // +0x0
    TUnk_E58418* m_pAction;     // +0x8
};

// The voices a note plays (counted, pool 0; destructor fn_71009CD6A0, fn_71009CD910 adds a reference,
// fn_71009CD930 drops one). A manager that drops the note clears m_pNoteLink. The names are not the original's.
class TUnk_9CD6A0 {
public:
    ~TUnk_9CD6A0();
    AkUInt32 fn_71009CD910();
    AkUInt32 fn_71009CD930();

    AkInt32 m_iRef;                // +0x0
    AkUInt8 pad_4[0x14];
    TUnk_9CD990* m_pNoteLink;      // +0x18 (role unproven)
    AkUInt8 pad_20[0x28];
    TUnk_9CD6A0Voice* m_pVoices;   // +0x48
    AkUInt8 pad_50[0x20];
    // +0x70: the play-and-continue actions holding the note (the destructor empties it; 0x18-byte items).
    AkStatePoolList<TUnk_9CD6A0PlayAction> m_actions;
};

// A note a MIDI manager plays (no table; counted, pool 0; constructor fn_71009CD990, destructor fn_71009CDA00,
// fn_71009CDA90 drops a reference). Inferred the SDK's MIDI note state. The names are not the original's.
class TUnk_9CD990 {
public:
    TUnk_9CD990(TUnk_E57C70* in_pCtx, TUnk_A4BE10* in_pNode);
    ~TUnk_9CD990();
    AkUInt32 fn_71009CDA90();
    // A playing note-on turns into its note-off (state 1 -> 2); true when it did.
    bool fn_71009CE600();
    // Stops every voice of the note (TUnk_E5BE80::fn_7100A42E70 with kind 4, after clearing its pending offset).
    void fn_71009CE900();

    TUnk_9CD990* m_pNext;     // +0x0: TUnk_E57CC8's note list
    AkInt32 m_iRef;           // +0x8
    TUnk_9CD6A0* m_pVoices;   // +0x10
    TUnk_E57C70* m_pCtx;      // +0x18: a reference is held
    TUnk_A4BE10* m_pNode;     // +0x20: a reference is held
    TUnk_MidiEvent m_event;   // +0x28
    AkUInt8 pad_30[0x8];
    AkUInt8 m_bNoteOnPending : 1;  // +0x38 bit 0: cleared when the note-on turns into its note-off (role unproven)
    AkUInt8 m_eState : 2;     // +0x38 bits 1-2: 1 playing, 2 released (role unproven)
    AkUInt8 m_bHeld : 1;      // +0x38 bit 3: cleared by the constructor (role unproven)
};

// table 0x7100E57D08: a MIDI reader the clip context holds (constructor fn_71009CEAB0; destructor fn_71009CEB00, empty;
// deleting destructor fn_71009CEB10). 0x70 bytes. The names are not the original's.
class TUnk_E57D08 {
public:
    TUnk_E57D08();  // fn_71009CEAB0 (in wip: fields not named yet)
    virtual ~TUnk_E57D08();

    AkUInt8 pad_8[0x68];
};

// table 0x7100E57CE8: a MIDI manager (constructor fn_71009CCCF0, destructor fn_71009CCD30 = the base's).
class TUnk_E57CE8 : public TUnk_E57CC8 {
public:
    TUnk_E57CE8();
    ~TUnk_E57CE8();
    void fn_71009CCF80(const AkUInt64* in_pArg, TUnk_E57C70* in_pCtx) override;
};

// whether the sound engine is initialized (reads g_bInitialized) (inferred AK::SoundEngine::IsInitialized;
// fw::SoundLibrary::fn_71007289A0 updates nothing before)
bool fn_71009CF670();

#endif
