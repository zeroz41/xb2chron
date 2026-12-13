#ifndef UNIT_7100A48490_H
#define UNIT_7100A48490_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "unit_710096A780.h"

// Wwise (Audiokinetic) 2024.1 sound-engine node classes, no symbols or RTTI: known by their tables only, the names are
// not the original's.

// Growable array of the sound engine (role name, not the original's): items from pool 0, m_length in use of
// m_reserved. term() destroys the items, empties it and gives the block back.
template <typename T>
struct AkNodeArray {
    T* m_items;
    AkUInt32 m_length;
    AkUInt32 m_reserved;

    AkNodeArray() : m_items(0), m_length(0), m_reserved(0) {}

    T& Last() { return *(m_items + m_length - 1); }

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

// The node hierarchy's root at +0: its constructor fn_7100A4BE10, its destructor fn_7100A4BEE0 (the one call that
// ends the node classes' destructors: the secondary bases' destructors are inline and empty). Deeper bases (constructor
// fn_7100A46750) are not split out.
class TUnk_A4BE10 {
public:
    TUnk_A4BE10();  // fn_7100A4BE10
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
    virtual ~TUnk_E54428() {}
    virtual AkUInt32 fn_710097AF50() const;  // 3 in every class of this unit (role unknown)
    virtual AkUInt32 fn_710097AF60() const;  // the class's own type id
    virtual void fn_7100A4C430();
    virtual void fn_71009771D0();
    virtual void fn_7100A466E0();

private:
    unsigned char pad_8[0x10];
};

// The node's base at +0x28 (sub-table lbl_7100E54470 of TUnk_E54108): destructors and 19 slots the bases implement.
class TUnk_E5C258;

class TUnk_E54470 {
public:
    virtual ~TUnk_E54470() {}
    virtual void fn_7100A46A60();
    virtual void fn_7100A46AC0();
    virtual void fn_7100A87630();
    virtual void fn_7100A87670();
    virtual void fn_7100A46900();
    virtual void fn_7100A46940();
    virtual void fn_7100A87160();
    virtual TUnk_E54428* fn_71009771E0() const;
    virtual TUnk_E54428* fn_7100977200() const;
    virtual void fn_7100A46C30();
    virtual void fn_7100A46B00();
    virtual void fn_7100A46C40();
    virtual void fn_7100A87BA0();
    virtual void fn_7100A468A0();
    virtual void fn_7100A469E0();
    virtual void fn_7100A46840();
    virtual bool fn_7100977220() const;  // the node at +0x10 is set
    virtual TUnk_E5C258* fn_7100977230() const;
    virtual TUnk_E5C258* fn_7100977240() const;

private:
    unsigned char pad_8[0x8];

protected:
    // +0x10 (node +0x38): slots 8/9 give its +0x10 base or null, slots 17..19 test and give it (fn_71009771E0..
    // fn_7100977240, defined in unit_71009743E0); the name is not the original's.
    TUnk_E5C258* m_pLinkedNode;
};

// A growable array with room for N bytes inside the object, used before the first allocation (role name, not the
// original's; it reads like the SDK's AkArray over AkHybridAllocator: the buffer first, then items, length, reserved).
// Blocks come from pool 0. term() empties it and gives a block back unless it is the inside buffer.
template <typename T, AkUInt32 N>
struct AkNodeHybridArray {
    AkUInt8 m_buffer[N];
    T* m_items;
    AkUInt32 m_length;
    AkUInt32 m_reserved;

    AkNodeHybridArray() : m_items(0), m_length(0), m_reserved(0) {}
    ~AkNodeHybridArray() { term(); }

    void term() {
        if (m_items) {
            m_length = 0;
            if (static_cast<void*>(m_items) != m_buffer) {
                fn_710096C3B0(0, m_items);
            }
            m_items = 0;
            m_reserved = 0;
        }
    }
};

// table 0x7100E5C258 (constructor fn_7100A48490, destructor fn_7100A484F0); 0xE0 bytes. The node level under
// TUnk_E54528. Primary slots 2..89 are named after this table's entries; a pure slot is named after the first
// overrider seen (TUnk_E54528's, else TUnk_E58FB0's). It derives from the node root and its three secondary bases
// the way TUnk_E54108 does.
class TUnk_E5C258 : public TUnk_A4BE10, public TUnk_E54410, public TUnk_E54428, public TUnk_E54470 {
public:
    TUnk_E5C258();
    virtual ~TUnk_E5C258();
    virtual void fn_7100975C60() = 0;  // slot 2
    virtual void fn_7100977320();
    virtual void fn_7100975E90();
    virtual void fn_7100A4BFC0();
    virtual void fn_7100A4C3D0();
    virtual void fn_7100A4C490();
    virtual void fn_7100975EB0();
    virtual void fn_7100A4C530();
    virtual void fn_7100A4CA80();
    virtual void fn_7100A4CB50();
    virtual void fn_7100A4CB60();
    virtual void fn_7100A4CB70();
    virtual void fn_7100A4CB80();
    virtual void fn_7100A4CBA0();
    virtual void fn_7100A4CC30();
    virtual void fn_7100A4CC60();
    virtual void fn_7100A4CC80();
    virtual void fn_7100A4B310();
    virtual AkUInt32 fn_7100976490();  // 1 (fn_7100976490)
    virtual AkUInt32 fn_7100977330();  // 0
    virtual AkUInt32 fn_71009772D0();  // 0
    virtual void fn_71009764A0() = 0;  // slot 23
    virtual void fn_7100975180() = 0;  // slot 24
    virtual void fn_7100A4CD80();
    virtual void fn_7100976540() = 0;  // slot 26
    virtual void fn_7100976700() = 0;  // slot 27
    virtual void fn_7100976840() = 0;  // slot 28
    virtual void fn_71009772E0(AkUInt32 in_id);  // empty; TUnk_E54108 reacts to id 0x21
    virtual void fn_7100976980() = 0;  // slot 30
    virtual void fn_7100976A80() = 0;  // slot 31
    virtual void fn_7100976BA0() = 0;  // slot 32
    virtual void fn_7100976CE0() = 0;  // slot 33
    virtual void fn_7100976E20() = 0;  // slot 34
    virtual void fn_7100A53C40();
    virtual void fn_7100A4CDF0();
    virtual void fn_7100A4ACF0();
    virtual void fn_7100A4AE90();
    virtual void fn_7100A52050();
    virtual void fn_7100A52140();
    virtual void fn_7100A4CE60();
    virtual void fn_7100A4CE70();
    virtual void fn_7100A4CE80();
    virtual void fn_7100A4CC40();
    virtual void fn_7100A4CC50();
    virtual void fn_7100A4CE90();
    virtual void fn_7100A4CFA0();
    virtual void fn_7100A488A0();
    virtual void fn_7100A49250();
    virtual void fn_7100A512A0();
    virtual void fn_7100A492F0();
    virtual void fn_7100A51460();
    virtual void fn_7100A49450();
    virtual void fn_7100977340(AkUInt32 in_uA, AkUInt32 in_uB);  // slot 54 (fn_7100975E90 passes 0, 0)
    virtual void fn_71009772F0(AkUInt32 in_uA, AkUInt32 in_uB);
    virtual void fn_7100977300(AkUInt32 in_uA, AkUInt32 in_uB);
    virtual void fn_7100A4AF80();
    virtual void fn_7100A485C0();
    virtual void fn_7100A48740(AkUInt32 in_id, AkUInt8 in_value);  // slot 59: TUnk_E55600 handles id 0x3D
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
    virtual void fn_7100A4F200(AkUInt32 in_id);  // TUnk_E54108 reacts to id 0x21 first
    virtual void fn_7100A4F2E0(AkUInt32 in_uA, AkUInt32 in_uB);
    virtual void fn_7100A4F380(AkUInt32 in_uA, AkUInt32 in_uB);
    virtual void fn_7100A53120();
    virtual AkUInt32 fn_71009F7400() = 0;  // slot 87
    virtual void fn_7100A49360();
    virtual void fn_7100977160();

    void fn_7100A537B0();  // the destructor's first call (unit_7100A4F7A0): hands the object at +0x60 to fn_7100A1F070

private:
    unsigned char pad_40[0x90];

protected:
    // +0xD0: a block from pool 2 that slots 58/59 (fn_7100A485C0, fn_7100A48740) grow with fn_710096C390 and the
    // destructor gives back (role name, not the original's).
    AkUInt8* m_pPropBundle;
    // +0xD8: bit fields; the constructor zeroes these three. fn_7100A4A820 reads the first two (walking up the parents
    // unless bit 4 of +0xCB is set). Role names, not the original's.
    AkUInt16 : 3;
    AkUInt16 m_uBelowThresholdMode : 3;
    AkUInt16 : 2;
    AkUInt16 m_uVirtualQueueMode : 4;
    AkUInt16 m_uOtherMode : 3;  // no reader seen
};

// table 0x7100E54528 (in unit_71009743E0's data; no out-of-line constructor, its destructor is inline: the node
// classes' destructors restore this table, then empty m_children); 0xF8 bytes. Adds slots 90 and 91 (pure; named
// after TUnk_E58FB0's overrider). A node with children: m_children holds them sorted by the key at the child's +0x20
// (fn_71009F7340 binary-searches it).
class TUnk_E54528 : public TUnk_E5C258 {
public:
    TUnk_E54528() {}
    virtual ~TUnk_E54528() {}
    virtual AkUInt32 fn_71009771A0();  // the number of children (m_children's length)
    virtual AKRESULT fn_71009F7340(TUnk_A4BE10* child) = 0;

    AkNodeHybridArray<TUnk_A4BE10*, 8> m_children;  // +0xE0 (role name)
};

#endif
