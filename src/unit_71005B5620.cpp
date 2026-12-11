// Switch 2 only (Mercenaries Plus): the wave battle's player states (not written) and its hit components' base
#include "classes/gf/unit_71005B5620.h"

namespace gf {

GfComWaveHit::GfComWaveHit() {
    // the original clears the owner the component is registered with (GfComProperty's constructor does not)
    m_owner = nullptr;
    m_flags = 0;
    m_shapeOwner = 2;
    m_user = nullptr;
}

GfComWaveHit::~GfComWaveHit() {}

void GfComWaveHit::fn_71005B5CC0(bool second) {
    if (m_flags & FLAG_FIRST_SET) {
        if (!second) {
            return;
        }
        if (m_flags & FLAG_ACTIVE) {
            fn_71005B5FF0();
            m_flags &= ~FLAG_FIRST_SET;
            if (m_flags & FLAG_ACTIVE) {
                fn_71005B6030();
            }
        } else {
            m_flags &= ~FLAG_FIRST_SET;
        }
    } else {
        if (second) {
            return;
        }
        if (m_flags & FLAG_ACTIVE) {
            fn_71005B60A0();
            m_flags |= FLAG_FIRST_SET;
            if (m_flags & FLAG_ACTIVE) {
                fn_71005B5F80();
            }
        } else {
            m_flags |= FLAG_FIRST_SET;
        }
    }
}

const mm::mtl::RTTI* GfComWaveHit::getRTTI() const {
    return &m_rtti;
}

void GfComWaveHit::changeLayer(unsigned int, unsigned int) {}

void GfComWaveHit::fn_71005B5DA0(int owner) {
    m_shapeOwner = owner;
}

void GfComWaveHit::fn_71005B5DB0(void* user) {
    m_user = user;
}

mm::mtl::RTTI GfComWaveHit::m_rtti("", &GfComponent::m_rtti, nullptr);

}  // namespace gf
