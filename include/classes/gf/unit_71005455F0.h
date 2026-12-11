#ifndef CLASSES_GF_UNIT_71005455F0_H
#define CLASSES_GF_UNIT_71005455F0_H

#include "classes/gf/unit_71005460A0.h"
#include "mm/mtl/Vector.h"

namespace mm { namespace mtl { class IAllocator; } }

namespace gf {

// Switch 2 only (Mercenaries Plus): one party slot's pad (0x68 bytes, no table). GfWaveBattlePadSlotList::fn_7100545AA0 news it
// with the pad number, the slot index and the listener its pad forwards to; while enabled its pad is bound and
// updated. No symbol, RTTI or donor names it or its fields (the names are not the original's).
class GfWaveBattlePadSlot {
public:
    GfWaveBattlePadSlot(mm::mtl::IAllocator* allocator, int padNo, int slot, IGfWaveBattlePadListener* listener);
    // unbinds the pad
    ~GfWaveBattlePadSlot();
    // binds (enable) or unbinds the pad, then tells the listener (slot 20 / 21); nothing when unchanged
    void fn_7100546010(bool enable);
    // runs the pad while enabled
    void fn_7100546080();

    bool m_enabled;
    bool m_isAvailable;  // set by fn_7100545AA0's caller (unit_71005BA290) on the slot it gets back; the list skips the others
    GfWaveBattlePad m_pad;
    IGfWaveBattlePadListener* m_listener;
    int m_padNo;
    int m_slot;  // its index in the list (fn_7100545C60, fn_7100545C90 return it)
};

// Switch 2 only (Mercenaries Plus): the party's pad slots (0x50 bytes, no table), GfWaveBattleParty's constructor
// news it (gf allocator 0). One slot is current at a time; a requested switch moves to the next available slot in a
// direction. No symbol, RTTI or donor names it or its fields (the names are not the original's).
class GfWaveBattlePadSlotList {
public:
    explicit GfWaveBattlePadSlotList(mm::mtl::IAllocator* allocator);
    ~GfWaveBattlePadSlotList();
    // applies a requested switch, then updates every slot
    void fn_7100545900();
    // switches from the requested slot to the next available one in m_direction (1: forward, else backward)
    void fn_7100545940();
    // asks for a switch from slot in direction (applied by fn_7100545900)
    void fn_7100545A90(GfWaveBattlePadSlot* slot, int direction);
    // news a slot at index slot (growing the list), enables it if enable and makes it current then
    GfWaveBattlePadSlot* fn_7100545AA0(int padNo, IGfWaveBattlePadListener* listener, int slot, bool enable);
    // removes and deletes slot (switching away from it first when it is enabled and m_switchOnRemove), nulls it
    void fn_7100545B80(GfWaveBattlePadSlot*& slot);
    // the current slot's index if it is enabled, else -1
    int fn_7100545C60() const;
    // the indices of the available, enabled slots
    mm::mtl::Vector<int> fn_7100545C90() const;

    mm::mtl::IAllocator* m_allocator;
    // a std::vector, not an mm::mtl::Vector: remove erases at std::find's iterator with no begin() arithmetic
    std::vector<GfWaveBattlePadSlot*, mm::mtl::StlAllocator<GfWaveBattlePadSlot*> > m_slots;
    GfWaveBattlePadSlot* m_requested;
    int m_direction;
    GfWaveBattlePadSlot* m_current;
    // what fn_7100545940 tells about a switch (slot 2: new slot index, old slot index); no writer in this unit
    void* m_switchListener;
    bool m_switchOnRemove;
};

}  // namespace gf

#endif
