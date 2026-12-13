#ifndef UNIT_71009F7060_H
#define UNIT_71009F7060_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "AK/Tools/Common/AkLock.h"
#include "unit_7100A48490.h"
#include "unit_7100A89490.h"
#include "unit_7100A06DD0.h"

// Wwise (Audiokinetic) 2024.1 node classes of unit_71009F7060 (no symbols or RTTI): known by their tables only, the
// names are placeholders (TUnk_<table>) and the member names roles, none is the original's.

// table 0x7100E59D90 (D2 fn_7100A02710, D0 fn_7100A029B0 traps: abstract; 0xE8 bytes): a node level directly under the
// node root, beside TUnk_E5C258, with a child array at +0xD0. Adds slots 87 (the child count) and 88 (pure). Its
// destructor is inline (TUnk_E59980's has it inlined; its own copy comes out with the table at the end of the unit).
// It overrides the root's slots 11..14, 16, 18, 19, 42, 70 and 71 (bodies not written, not declared).
class TUnk_E59D90 : public TUnk_A4BE10 {
public:
    TUnk_E59D90() {}
    virtual ~TUnk_E59D90() {}
    virtual AkUInt32 fn_7100A029A0() { return m_children.m_length; }  // slot 87
    virtual void fn_71009FFFE0() = 0;  // slot 88 (named after TUnk_E59980's overrider; arguments not recovered)

    AkNodeHybridArray<TUnk_A4BE10*, 8> m_children;  // +0xD0 (role name)
};

// An item of TUnk_E59980's list at +0x110 (0x18 bytes, items of 0x20; contents not recovered).
struct TUnk_E59980Entry {
    AkUInt8 pad_0[0x18];
};

// An item of TUnk_E59980's fade lists at +0x138 / +0x160 (0x28 bytes, items of 0x30): a key and its fade (role names,
// not the original's).
struct TUnk_E59980KeyedFade {
    AkUInt32 m_uKey;            // +0x0 (role unproven)
    TUnk_E5A348 m_fade;         // +0x8
};

// table 0x7100E59980 (constructor fn_71009FDE10, D2 fn_71009FDEC0, D0 fn_71009FE470; 0x190 bytes): a bus-like node
// (inferred, the SDK's CAkBus role): a second child array at +0xE8 (slot 87 counts both), three item lists, and a
// place in s_buses while it lives. Its slots 89/90 (A026D0 = 4, A026E0 = 1) override TUnk_A1F340's type slots, 92 its
// slot fn_7100A08420 (index 1). Its own type slots and the base-thunk copies sit with TUnk_E59D90's at the end of the
// unit (inline).
class TUnk_E59980 : public TUnk_E59D90 {
public:
    TUnk_E59980();
    virtual ~TUnk_E59980();
    // Overrides of the root's pure slots (bodies not written).
    void fn_7100A10380(AkUInt8 in_index, const void* in_pUnused) override;  // slot 2: fn_71009FFFA0 (to fn_7100A9A5E0)
    void fn_7100A4C490() override;  // slot 7 (fn_7100A01D00): empty
    void fn_71009764A0() override;  // slot 23
    void fn_7100975180() override;  // slot 24
    void fn_7100976540() override;  // slot 26
    void fn_7100976700() override;  // slot 27
    void fn_7100976840() override;  // slot 28
    void fn_7100976980() override;  // slot 30
    void fn_7100976A80() override;  // slot 31
    void fn_7100976BA0(bool in_bFlag, TUnk_A70410* in_pGameObj) override;  // slot 32 (fn_71009FFFB0)
    void fn_7100976CE0(AkUInt32 in_uValue, bool in_bFlag, TUnk_A70410* in_pGameObj) override;  // slot 33 (fn_71009FFFC0)
    void fn_7100976E20(TUnk_A70410* in_pGameObj) override;  // slot 34 (fn_71009FFFD0)
    void fn_7100A4ACF0() override;  // slot 37
    void fn_7100A4AE90() override;  // slot 38
    void fn_7100A488A0() override;  // slot 48
    void fn_7100A49250() override;  // slot 49
    // slot 51
    void fn_7100A492F0(TUnk_A70410* in_pGameObj, AkUInt32 in_eFadeCurve, AkInt32 in_transitionTime) override;
    // slot 52 (fn_7100A02030): the node root's
    void fn_7100A51460(TUnk_A70410* in_pGameObj, AkUInt32 in_eFadeCurve, AkInt32 in_transitionTime) override;
    void fn_7100A49450(AkUInt32 in_eFadeCurve, AkInt32 in_transitionTime) override;  // slot 53 (fn_7100A02040)
    void fn_7100A4AF80() override;  // slot 57
    void fn_7100A4AA70() override;  // slot 64
    void fn_7100A4A9F0() override;  // slot 65
    void fn_7100A4ABE0() override;  // slot 66
    void fn_7100A4A3E0() override;  // slot 73
    void fn_7100A4A540() override;  // slot 74
    void fn_7100A4A720() override;  // slot 75
    AkUInt32 fn_7100A029A0() override;  // slot 87 (fn_71009F8AB0): both child arrays' counts
    void fn_71009FFFE0() override;  // slot 88
    AkUInt32 fn_7100A083C0() override { return 4; }  // slot 89
    AkUInt32 fn_7100A083D0() override { return 1; }  // slot 90
    virtual void fn_7100A01780();  // slot 91 (not written)
    void fn_7100A08420() override { fn_7100A1F340(this, 1); }  // slot 92: back to index 1

    // Under s_lock: takes the bus out of s_pendingBuses when bit 6 of +0x18C says it is listed there and runs slot
    // 26 on it, then terms the array once it is empty (not written).
    void fn_71009FE0A0();

    AkNodeHybridArray<TUnk_A4BE10*, 8> m_busChildren;  // +0xE8: walked with m_children (fn_71009FE680) (role name)
    void* m_pReserved;          // +0x100: the constructor zeroes it; no reader seen (role unproven)
    AkReal32 m_fMinVolumeDB;    // +0x108: -96.3 from the constructor (role unproven)
    AkStatePoolList<TUnk_E59980Entry> m_entries;  // +0x110 (role unproven)
    AkStatePoolList<TUnk_E59980KeyedFade> m_fadesA;    // +0x138 (role unproven)
    AkStatePoolList<TUnk_E59980KeyedFade> m_fadesB;    // +0x160 (role unproven)
    // +0x188: -1 from the constructor: then fn_7100A025E0 takes the first one set up the output buses (+0x78) (role
    // unproven).
    AkInt32 m_iBusId;
    AkUInt8 m_uBits0 : 4;       // +0x18C bits 0..3: 0 from the constructor (role unproven)
    AkUInt8 m_bBit4 : 1;        // 1 from the constructor (role unproven)
    AkUInt8 m_bBit5 : 1;        // 1 from the constructor (role unproven)
    AkUInt8 m_bPending : 1;     // bit 6: listed in s_pendingBuses (fn_71009FE0A0)
    AkUInt8 m_bBit7 : 1;        // not set by the constructor (role unproven)

    // lbl_71011CAB50: the buses waiting for fn_71009FE0A0 (under s_lock) (proposed name).
    static AkNodeArray<TUnk_E59980*> s_pendingBuses;
    // lbl_71011CAB60: every bus (under the global lock TUnk_A1F540; fn_7100A025E0 walks it by m_iBusId) (proposed name).
    static AkNodeArray<TUnk_E59980*> s_buses;
    // lbl_71011CAB71: cleared when the last bus goes (proposed name; role unproven).
    static bool s_bBusesListed;
    // lbl_71011CAB78: the lock of s_pendingBuses (proposed name).
    static CAkLock s_lock;
};

// table 0x7100E59408 (factory fn_71009F8180, pool 2; constructor fn_71009F8050, D2 fn_71009F80A0, D0 fn_71009F80D0;
// 0x190 bytes): a TUnk_E59980 answering 4 / 2 in the type slots.
class TUnk_E59408 : public TUnk_E59980 {
public:
    // fn_71009F8050 (not written: it calls TUnk_E59980's constructor, which a body here inlines. F8050..F8AF0 reads like
    // another file than fn_71009FDE10's: the destructor below tail-calls the base one instead of aliasing it).
    TUnk_E59408();
    virtual ~TUnk_E59408();
    AkUInt32 fn_7100A083C0() override;  // slot 89 (fn_71009F8AC0)
    AkUInt32 fn_7100A083D0() override;  // slot 90 (fn_71009F8AD0)

    static TUnk_E59408* fn_71009F8180();  // a new one from pool 2
};

#endif
