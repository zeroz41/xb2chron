#ifndef UNIT_7100979E10_H
#define UNIT_7100979E10_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "unit_710096A780.h"

// Wwise (Audiokinetic) sound-engine node classes with no symbols, RTTI or donor (neither Switch 1 nor the 2.0.0
// dump holds them). The classes are known by their tables only (TUnk_<table>, or TUnk_<constructor> where no table
// of the class itself is seen). Lead (inferred, not applied): the interactive-music library; the three node classes
// report 11, 10 and 12 from their second type slot, the bank (HIRC) type ids of the music track, segment and switch.

// Growable array of the sound engine (role name, not the original's): items from pool 0, m_length in use of
// m_reserved. term() destroys the items, empties it and gives the block back.
template <typename T>
struct AkNodeArray {
    T* m_items;
    AkUInt32 m_length;
    AkUInt32 m_reserved;

    AkNodeArray() : m_items(0), m_length(0), m_reserved(0) {}

    void removeAll() {
        for (T *it = m_items, *end = m_items + m_length; it != end; ++it) {
            it->~T();
        }
        m_length = 0;
    }
    void term() {
        if (m_items) {
            removeAll();
            fn_710096C3B0(0, m_items);
            m_items = 0;
            m_reserved = 0;
        }
    }
};

// The node hierarchy's root at +0: its constructor fn_7100A4BE10 (deeper bases not split out yet). It stands in for
// the classes between it and TUnk_E54108 (constructors fn_7100A46750, fn_7100A48490; table lbl_7100E54528 is the one
// fn_71009744B0 restores before the bases' destructors).
class TUnk_A4BE10 {
public:
    virtual ~TUnk_A4BE10();
};

// The node's base at +8: one slot and no destructor (sub-table lbl_7100E54410 of TUnk_E54108).
class TUnk_E54410 {
public:
    virtual void fn_7100A4CFD0();
};

// The node's base at +0x10 (sub-table lbl_7100E54428 of TUnk_E54108): destructors, then the two type slots every
// node class answers (3 and its own type id), then three slots the bases implement.
class TUnk_E54428 {
public:
    virtual ~TUnk_E54428();
    virtual AkUInt32 fn_710097AF50() const;  // 3 in every class of this unit (role unknown)
    virtual AkUInt32 fn_710097AF60() const;  // the class's own type id
    virtual void fn_7100A4C430();
    virtual void fn_71009771D0();
    virtual void fn_7100A466E0();

private:
    unsigned char pad_8[0x10];
};

// The node's base at +0x28 (sub-table lbl_7100E54470 of TUnk_E54108): destructors and 19 slots the bases implement.
class TUnk_E54470 {
public:
    virtual ~TUnk_E54470();
    virtual void fn_7100A46A60();
    virtual void fn_7100A46AC0();
    virtual void fn_7100A87630();
    virtual void fn_7100A87670();
    virtual void fn_7100A46900();
    virtual void fn_7100A46940();
    virtual void fn_7100A87160();
    virtual void fn_71009771E0();
    virtual void fn_7100977200();
    virtual void fn_7100A46C30();
    virtual void fn_7100A46B00();
    virtual void fn_7100A46C40();
    virtual void fn_7100A87BA0();
    virtual void fn_7100A468A0();
    virtual void fn_7100A469E0();
    virtual void fn_7100A46840();
    virtual void fn_7100977220();
    virtual void fn_7100977230();
    virtual void fn_7100977240();
};

// table 0x7100E54108: the node base the classes below derive from (constructor fn_7100974440, destructor
// fn_71009744B0); 0x118 bytes.
//
// The primary slots after the destructors (2..95) are declared here for the whole chain: a slot is named after the
// bases' entry the three node tables below share, else after the first table's (lbl_7100E54A90) entry; slot 41 is
// fn_7100974600 (TUnk_E56158 overrides it with fn_7100986260). Slots 93 and 95 are the +0x10 base's type slots.
class TUnk_E54108 : public TUnk_A4BE10, public TUnk_E54410, public TUnk_E54428, public TUnk_E54470 {
public:
    TUnk_E54108();
    virtual ~TUnk_E54108();
    virtual void fn_7100975C60();
    virtual void fn_7100975D80();
    virtual void fn_7100975E90();
    virtual void fn_7100A4BFC0();
    virtual void fn_7100A4C3D0();
    virtual void fn_7100A4C490();
    virtual void fn_7100975EB0();
    virtual void fn_7100A4C530();
    virtual void fn_7100A4CA80();
    virtual void fn_7100975EC0();
    virtual void fn_7100975F50();
    virtual void fn_7100976000();
    virtual void fn_7100976120();
    virtual void fn_7100A4CBA0();
    virtual void fn_7100976180();
    virtual void fn_7100A4CC60();
    virtual void fn_71009762C0();
    virtual void fn_71009763E0();
    virtual void fn_7100976490();
    virtual void fn_7100974EE0();  // slot 21: the track's fn_710097A400 falls back to it
    virtual void fn_7100975080();
    virtual void fn_71009764A0();
    virtual void fn_7100975160();
    virtual void fn_7100A4CD80();
    virtual void fn_7100976540();
    virtual void fn_7100976700();
    virtual void fn_7100976840();
    virtual void fn_7100975870();
    virtual void fn_7100976980();
    virtual void fn_7100976A80();
    virtual void fn_7100976BA0();
    virtual void fn_7100976CE0();
    virtual void fn_7100976E20();
    virtual void fn_7100A53C40();
    virtual void fn_7100A4CDF0();
    virtual void fn_7100A4ACF0();
    virtual void fn_7100A4AE90();
    virtual void fn_7100A52050();
    virtual void fn_7100A52140();
    virtual void fn_7100974600();
    virtual void fn_7100976F40();
    virtual void fn_7100A4CE80();
    virtual void fn_71009745E0();
    virtual void fn_71009745F0();
    virtual void fn_7100A4CE90();
    virtual void fn_7100A4CFA0();
    virtual void fn_7100A488A0();
    virtual void fn_7100A49250();
    virtual void fn_7100A512A0();
    virtual void fn_7100A492F0();
    virtual void fn_7100A51460();
    virtual void fn_7100A49450();
    virtual void fn_7100975400();
    virtual void fn_71009752E0();
    virtual void fn_7100975520();
    virtual void fn_7100A4AF80();
    virtual void fn_7100975680();
    virtual void fn_7100975860(AkUInt32 in_id, AkUInt8 in_value);  // slot 59: TUnk_E55600 handles id 0x3D
    virtual void fn_7100A4FFA0();
    virtual void fn_7100A50000();
    virtual void fn_7100A50220();
    virtual void fn_7100A50320();
    virtual void fn_7100A4AA70();
    virtual void fn_7100A4A9F0();
    virtual void fn_7100A4ABE0();
    virtual void fn_7100A51730();
    virtual void fn_7100A51820();
    virtual void fn_7100A518C0();
    virtual void fn_7100976FC0();
    virtual void fn_7100977080();
    virtual void fn_7100977110();
    virtual void fn_7100A4A3E0();
    virtual void fn_7100A4A540();
    virtual void fn_7100A4A720();
    virtual void fn_7100A50760();
    virtual void fn_7100A4A890();
    virtual void fn_7100A4EF90();
    virtual void fn_7100A51C60();
    virtual void fn_7100A51EC0();
    virtual void fn_7100A47D00();
    virtual void fn_7100A4F0C0();
    virtual void fn_7100975650();
    virtual void fn_7100977140();
    virtual void fn_7100977150();
    virtual void fn_7100A53120();
    virtual void fn_710097A5F0();
    virtual void fn_7100A49360();
    virtual void fn_7100977160();
    virtual void fn_71009771A0();
    virtual void fn_710097A420();
    virtual void fn_710097A540();
    AkUInt32 fn_710097AF50() const override;  // slot 93 (the +0x10 base's slot)
    virtual void fn_71009758A0();
    AkUInt32 fn_710097AF60() const override;  // slot 95 (the +0x10 base's slot)

private:
    unsigned char pad_30[0xE8];
};

// table 0x7100E56158 (constructor fn_71009850D0, destructor fn_7100985120); 0x128 bytes.
class TUnk_E56158 : public TUnk_E54108 {
public:
    TUnk_E56158();
    virtual ~TUnk_E56158();
    void fn_7100974600() override;  // slot 41: fn_7100986260

private:
    unsigned char pad_118[0x10];
};

// An item of TUnk_E551D8's array: a 16-byte record owning a pool-2 block at +8 (role name, not the original's).
struct AkNodeOwnedBlockItem {
    AkUInt64 m_key;  // the name is not the original's
    void* m_block;   // the name is not the original's

    ~AkNodeOwnedBlockItem() {
        if (m_block) {
            fn_710096C3B0(2, m_block);
        }
    }
};

// table 0x7100E551D8 (constructor fn_710097C1C0, created by fn_710097C3A0); 0x130 bytes; type id 10.
class TUnk_E551D8 : public TUnk_E54108 {
public:
    TUnk_E551D8();
    virtual ~TUnk_E551D8();
    static TUnk_E551D8* fn_710097C3A0();

    virtual AkUInt32 fn_710097AF50() const;
    virtual AkUInt32 fn_710097AF60() const;

private:
    AkNodeArray<AkNodeOwnedBlockItem> m_items;  // the name is not the original's
    AkUInt32 m_count;                           // the name is not the original's
};

// Member of TUnk_E55600 at +0x138 (constructor fn_7100A07570, destructor fn_7100A07590); 0x18 bytes.
// fn_7100A07570 sets +0 to 0, +8 to null, +0x10 to 100 and +0x12 to 0; fn_7100A07590 gives the +8 block back to
// pool 1. TUnk_E55600's slot 59 (fn_710097DED0) stores its id-0x3D value at +0x12.
class TUnk_A07570 {
public:
    TUnk_A07570();
    ~TUnk_A07570();

private:
    unsigned char pad_0[0x12];

public:
    AkUInt8 m_value;  // set through id 0x3D (the name is not the original's)

private:
    unsigned char pad_13[0x5];
};

// table 0x7100E55600 (constructor fn_710097D940, created by fn_710097DB10); 0x160 bytes; type id 12.
class TUnk_E55600 : public TUnk_E56158 {
public:
    TUnk_E55600();
    virtual ~TUnk_E55600();
    static TUnk_E55600* fn_710097DB10();

    void fn_7100975680() override;
    void fn_7100975860(AkUInt32 in_id, AkUInt8 in_value) override;

    virtual AkUInt32 fn_710097AF50() const;
    virtual AkUInt32 fn_710097AF60() const;

private:
    AkNodeArray<AkUInt32> m_ids;  // the name is not the original's
    TUnk_A07570 m_aux;  // the name is not the original's
    void* m_block;          // a pool-2 block (the name is not the original's)
    AkUInt32 m_blockCount;  // the name is not the original's
    bool m_flag;            // set to true by the constructor (the name is not the original's)
};

// table 0x7100E54EB8: three slots (destructors and one returning 1); 0x28 bytes (the deleting destructor's size).
class TUnk_E54EB8 {
public:
    virtual ~TUnk_E54EB8() {}
    virtual AkUInt32 fn_710097AFB0();

private:
    unsigned char pad_8[0x20];
};

// The primary base of TUnk_E565A0: ten slots before its destructor (entries of lbl_7100E55A28, all in
// unit_71009743E0), 0x18 bytes; TUnk_E565A0's destructor ends with its destructor fn_71009784F0.
class TUnk_9784F0 {
public:
    virtual void fn_71009743D0();
    virtual void fn_7100973C60();
    virtual void fn_7100973A20();
    virtual void fn_7100973B60();
    virtual void fn_7100973BE0();
    virtual void fn_71009742C0();
    virtual void fn_7100974320();
    virtual void fn_7100974380();
    virtual void fn_7100973D50();
    virtual void fn_7100973D60();
    virtual ~TUnk_9784F0();

private:
    unsigned char pad_8[0x10];
};

// TUnk_E565A0's base at +0x18 (sub-table lbl_7100E566F8): one slot (fn_7100974290; lead: the +0x18 thunk of primary
// slot 16, fn_7100974280) before the destructors.
class TUnk_E566F8 {
public:
    virtual void fn_7100974290();
    virtual ~TUnk_E566F8();

private:
    unsigned char pad_8[0x8];
};

// TUnk_E565A0's base at +0x28 (sub-table lbl_7100E56720): one slot.
class TUnk_E56720 {
public:
    virtual void fn_71009738F0();
};

// table 0x7100E565A0 (destructor fn_710098ADE0, unit_710098AC20); only the slots used here are declared after the
// destructor (lbl_7100E565A0 could not be read with `zkit data`).
class TUnk_E565A0 : public TUnk_9784F0, public TUnk_E566F8, public TUnk_E56720 {
public:
    virtual ~TUnk_E565A0();
    virtual void* fn_710097EED0();  // slot 27 of lbl_7100E55A28 (placeholder named after that entry)

private:
    unsigned char pad_30[0x60];
};

// table 0x7100E55A28: 0x90 bytes (the deleting destructor's size); destructor with no work of its own.
class TUnk_E55A28 : public TUnk_E565A0 {
public:
    ~TUnk_E55A28() override;
    void* fn_710097EED0() override;
};

#endif
