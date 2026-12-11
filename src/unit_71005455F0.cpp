// GfWaveBattlePadSlotList (Switch 2 only). fn_71005455F0, fn_7100545720 and fn_71005458A0 at the start of this range
// are unit_71005439D0's (its functions call them, its deferred tail): not written here, see NOTES.
#include "classes/gf/unit_71005455F0.h"

#include <algorithm>

#include "classes/gf/GfAllocator.h"
#include "classes/mm/mtl/IAllocator.h"

namespace gf {

GfWaveBattlePadSlotList::GfWaveBattlePadSlotList(mm::mtl::IAllocator* allocator)
    : m_allocator(allocator), m_slots(allocator), m_requested(nullptr), m_direction(0), m_current(nullptr),
      m_switchListener(nullptr), m_switchOnRemove(false) {}

GfWaveBattlePadSlotList::~GfWaveBattlePadSlotList() {}

void GfWaveBattlePadSlotList::fn_7100545900() {
    fn_7100545940();
    for (GfWaveBattlePadSlot* slot : m_slots) {
        slot->fn_7100546080();
    }
}

void GfWaveBattlePadSlotList::fn_7100545A90(GfWaveBattlePadSlot* slot, int direction) {
    m_requested = slot;
    m_direction = direction;
}

GfWaveBattlePadSlot* GfWaveBattlePadSlotList::fn_7100545AA0(int padNo, IGfWaveBattlePadListener* listener, int slot,
                                                  bool enable) {
    GfWaveBattlePadSlot* padSlot =
        new (m_allocator, 16, MM_NEW_FILE, MM_NEW_LINE) GfWaveBattlePadSlot(m_allocator, padNo, slot, listener);
    if (m_slots.size() <= static_cast<size_t>(slot)) {
        m_slots.resize(slot + 1);
    }
    m_slots[slot] = padSlot;
    padSlot->fn_7100546010(enable);
    if (enable) {
        m_current = padSlot;
    }
    return padSlot;
}

void GfWaveBattlePadSlotList::fn_7100545B80(GfWaveBattlePadSlot*& slot) {
    auto it = std::find(m_slots.begin(), m_slots.end(), slot);
    if (it != m_slots.end()) {
        if (m_switchOnRemove == true && slot->m_enabled == true) {
            m_requested = slot;
            m_direction = 1;
            fn_7100545940();
        }
        m_slots.erase(it);
    }
    if (slot != nullptr) {
        delete slot;
        slot = nullptr;
    }
}

int GfWaveBattlePadSlotList::fn_7100545C60() const {
    if (m_current != nullptr && m_current->m_enabled == true) {
        return m_current->m_slot;
    }
    return -1;
}

mm::mtl::Vector<int> GfWaveBattlePadSlotList::fn_7100545C90() const {
    mm::mtl::Vector<int> slots(getAllocator(ALLOCATOR(0)));
    slots.reserve(m_slots.size());
    for (GfWaveBattlePadSlot* slot : m_slots) {
        if (slot->m_isAvailable == true && slot->m_enabled == true) {
            int index = slot->m_slot;
            slots.push_back(index);
        }
    }
    return slots;
}

}  // namespace gf
