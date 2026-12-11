// GfWaveBattlePadSlot (Switch 2 only): its members follow GfWaveBattlePadSlotList's code in the original (they are
// that unit's inline methods), see NOTES.
#include "classes/gf/unit_71005455F0.h"

namespace gf {

GfWaveBattlePadSlot::GfWaveBattlePadSlot(mm::mtl::IAllocator* allocator, int padNo, int slot,
                                         IGfWaveBattlePadListener* listener)
    : m_enabled(false), m_isAvailable(false), m_pad(allocator), m_listener(listener), m_padNo(padNo), m_slot(slot) {}

GfWaveBattlePadSlot::~GfWaveBattlePadSlot() {
    m_pad.fn_7100546670();
}

void GfWaveBattlePadSlot::fn_7100546010(bool enable) {
    if (m_enabled == enable) {
        return;
    }
    m_enabled = enable;
    if (enable) {
        m_pad.fn_71005460E0(m_padNo, m_listener);
        m_listener->onPadEnable();
    } else {
        m_pad.fn_7100546670();
        m_listener->onPadDisable();
    }
}

void GfWaveBattlePadSlot::fn_7100546080() {
    if (m_enabled == true) {
        m_pad.fn_71005466A0();
    }
}

}  // namespace gf

template void std::vector<gf::GfWaveBattlePadSlot*, mm::mtl::StlAllocator<gf::GfWaveBattlePadSlot*> >::__throw_length_error() const;
