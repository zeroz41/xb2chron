// Switch 2 only: wave battle player states (PlayerStateGuard, PlayerStateIdle, PlayerStateMove; see their header).
// Their getName strings name the classes; no symbol, RTTI or donor names this unit.
#include "gf/FileStaticVec3.h"  // Switch 2: this unit constructs its two constants (its only static initializer)
#include "classes/gf/unit_71005B2AE0.h"
#include "classes/gf/unit_71005A7230.h"
#include "classes/gf/unit_71005BA290.h"
#include "classes/gf/GfComAsm.h"
#include "classes/gf/GfComSlot.h"
#include "classes/gf/GfObj.h"
#include "fw/UpdateInfo.h"

#include <cstring>

namespace gf {

PlayerStateGuard::PlayerStateGuard() : m_asm(nullptr), m_property(nullptr), m_ending(false) {}

PlayerStateGuard::~PlayerStateGuard() {}

void PlayerStateGuard::fn_71005B2B60(GfComBehaviorWavePlayer* owner, ai::State* prev) {
    m_property = owner->getObj()->getComponent<TUnk_E3FD40>(GFCOM_SLOT_PROPERTY);
    m_property->fn_71005BCC10();
    m_property->m_state &= ~0x2u;
    m_property->m_state |= 0x40;
    m_asm = owner->getObj()->getComponent<GfComAsm>(GFCOM_SLOT_ANIM);
    m_asm->execCmd("C_guard_00_00", static_cast<AnimLayer>(0));
}

const char* PlayerStateGuard::getName() const {
    return "PlayerStateGuard";
}

void PlayerStateGuard::onEnter(void* owner, ai::State* prev) {
    fn_71005B2B60(static_cast<GfComBehaviorWavePlayer*>(owner), prev);
}

void PlayerStateGuard::onLeave(void* owner, ai::State* next) {
    m_property->fn_71005BCCF0();
    m_property->m_state |= 0x2;
    m_property->m_state &= ~0x40u;
    m_ending = false;
    m_asm = nullptr;
    m_property = nullptr;
}

void PlayerStateGuard::onStep(void* owner, const void* arg) {
    if (!m_property->m_stepTimer.fn_71005C0010() && !(m_property->m_state & 0x400)) {
        if (!m_ending) {
            if (!(m_property->m_padActions & 0x20)) {
                m_ending = true;
                m_asm->execCmd("C_guard_00_02", static_cast<AnimLayer>(0));
            }
        } else if (m_asm->isEnd(static_cast<AnimLayer>(0))) {
            fn_71005B16B0(4);
        }
    }
}

PlayerStateIdle::PlayerStateIdle() : m_asm(nullptr), m_property(nullptr) {}

PlayerStateIdle::~PlayerStateIdle() {}

const char* PlayerStateIdle::getName() const {
    return "PlayerStateIdle";
}

void PlayerStateIdle::onEnter(void* owner, ai::State* prev) {
    GfComBehaviorWavePlayer* behavior = static_cast<GfComBehaviorWavePlayer*>(owner);
    m_property = behavior->getObj()->findComponent<TUnk_E3FD40>(GFCOM_SLOT_PROPERTY);
    m_property->m_state |= 0x2;
    m_asm = behavior->getObj()->findComponent<GfComAsm>(GFCOM_SLOT_ANIM);
    m_asm->execCmd("C_btidle", static_cast<AnimLayer>(0));
}

void PlayerStateIdle::onLeave(void* owner, ai::State* next) {
    m_property->m_state &= ~0x2u;
    m_asm = nullptr;
    m_property = nullptr;
}

void PlayerStateIdle::onStep(void* owner, const void* arg) {
    fn_71005B2DE0(static_cast<GfComBehaviorWavePlayer*>(owner), *static_cast<const fw::UpdateInfo*>(arg));
}

PlayerStateMove::PlayerStateMove() : m_asm(nullptr), m_property(nullptr) {}

PlayerStateMove::~PlayerStateMove() {}

void PlayerStateMove::fn_71005B3180(GfComBehaviorWavePlayer* owner, ai::State* prev) {
    m_property = owner->getObj()->findComponent<TUnk_E3FD40>(GFCOM_SLOT_PROPERTY);
    m_property->m_state |= 0x2;
    m_property->m_state |= 0x200;
    m_asm = owner->getObj()->getComponent<GfComAsm>(GFCOM_SLOT_ANIM);
    if (m_asm->fn_710057C850("C_btmoveF", static_cast<AnimLayer>(0))) {
        m_asm->execCmd("C_btmoveF", static_cast<AnimLayer>(0));
    } else if (std::strcmp("S_btmoveF", m_asm->getStateName(static_cast<AnimLayer>(0))) != 0) {
        m_asm->setState("S_btmoveF", static_cast<AnimLayer>(0));
    }
}

const char* PlayerStateMove::getName() const {
    return "PlayerStateMove";
}

void PlayerStateMove::onEnter(void* owner, ai::State* prev) {
    fn_71005B3180(static_cast<GfComBehaviorWavePlayer*>(owner), prev);
}

void PlayerStateMove::onLeave(void* owner, ai::State* next) {
    m_property->m_state &= ~0x200u;
    m_property->m_state &= ~0x2u;
    mm::Vec3& velocity = m_property->m_lastVec;
    velocity.x = mm::Vec3::zero.x;
    velocity.z = mm::Vec3::zero.z;
    m_property->m_moveBlend = 0.0f;
    m_asm = nullptr;
    m_property = nullptr;
}

void PlayerStateMove::onStep(void* owner, const void* arg) {
    fn_71005B32B0(static_cast<GfComBehaviorWavePlayer*>(owner), *static_cast<const fw::UpdateInfo*>(arg));
}

}  // namespace gf
