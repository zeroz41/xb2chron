// Switch 2 only: wave battle player states (PlayerStatePutAwayWeapon, PlayerStateReadyWeapon, PlayerStateRoleArts;
// see their header). Their getName strings name the classes; no symbol, RTTI or donor names this unit.
#include "gf/FileStaticVec3.h"  // Switch 2: this unit constructs its two constants (its only static initializer)
#include "classes/gf/unit_71005B3750.h"
#include "classes/gf/unit_71005A7230.h"
#include "classes/gf/unit_71005BA290.h"
#include "classes/gf/GfComAsm.h"
#include "classes/gf/GfComSlot.h"
#include "classes/gf/GfObj.h"
#include "fw/UpdateInfo.h"

#include <cstring>

namespace gf {

PlayerStatePutAwayWeapon::PlayerStatePutAwayWeapon() : m_asm(nullptr) {}

PlayerStatePutAwayWeapon::~PlayerStatePutAwayWeapon() {}

void PlayerStatePutAwayWeapon::fn_71005B37D0(GfComBehaviorWavePlayer* owner, ai::State* prev) {
    m_asm = owner->getObj()->getComponent<GfComAsm>(GFCOM_SLOT_ANIM);
    if (m_asm->fn_710057C850("C_btend", static_cast<AnimLayer>(0))) {
        m_asm->execCmd("C_btend", static_cast<AnimLayer>(0));
    } else if (std::strcmp("S_btend", m_asm->getStateName(static_cast<AnimLayer>(0))) != 0) {
        m_asm->setState("S_btend", static_cast<AnimLayer>(0));
    }
}

const char* PlayerStatePutAwayWeapon::getName() const {
    return "PlayerStatePutAwayWeapon";
}

void PlayerStatePutAwayWeapon::onEnter(void* owner, ai::State* prev) {
    fn_71005B37D0(static_cast<GfComBehaviorWavePlayer*>(owner), prev);
}

void PlayerStatePutAwayWeapon::onLeave(void* owner, ai::State* next) {
    m_asm = nullptr;
}

void PlayerStatePutAwayWeapon::onStep(void* owner, const void* arg) {}

PlayerStateReadyWeapon::PlayerStateReadyWeapon() : m_asm(nullptr) {}

PlayerStateReadyWeapon::~PlayerStateReadyWeapon() {}

const char* PlayerStateReadyWeapon::getName() const {
    return "PlayerStateReadyWeapon";
}

void PlayerStateReadyWeapon::onEnter(void* owner, ai::State* prev) {
    m_asm = static_cast<GfComBehaviorWavePlayer*>(owner)->getObj()->findComponent<GfComAsm>(GFCOM_SLOT_ANIM);
    m_asm->execCmd("C_btidle", static_cast<AnimLayer>(0));
}

void PlayerStateReadyWeapon::onLeave(void* owner, ai::State* next) {
    m_asm = nullptr;
}

void PlayerStateReadyWeapon::onStep(void* owner, const void* arg) {
    fn_71005B16B0(4);
}

PlayerStateRoleArts::PlayerStateRoleArts()
    : m_asm(nullptr), m_property(nullptr), m_time(0.0f), m_duration(1.0f), m_done(false) {}

PlayerStateRoleArts::~PlayerStateRoleArts() {}

void PlayerStateRoleArts::fn_71005B3A80(GfComBehaviorWavePlayer* owner, ai::State* prev) {
    m_property = owner->getObj()->findComponent<TUnk_E3FD40>(GFCOM_SLOT_PROPERTY);
    m_property->m_soundTriggers[0].fn_71005B6780();
    m_property->fn_71005BC810(9);
    m_property->m_state |= 0x2;
    m_asm = owner->getObj()->getComponent<GfComAsm>(GFCOM_SLOT_ANIM);
    m_asm->execCmd("C_roleskill_00_00", static_cast<AnimLayer>(0));
}

void PlayerStateRoleArts::fn_71005B3B50(GfComBehaviorWavePlayer* owner, const fw::UpdateInfo& info) {
    if (m_property->m_state & 0x400) {
        return;
    }
    if (m_property->m_padActions & 0x2) {
        fn_71005B16B0(14);
        return;
    }
    if (m_property->m_stepTimer.fn_71005C0010()) {
        return;
    }
    if (!m_done) {
        m_time += info.m_deltaTime;
        if (m_duration <= m_time) {
            m_property->m_chrParams.fn_71005BFDC0();
            unsigned char kind = m_property->fn_71005BBFB0();
            if (kind >= 1 && kind <= 3) {
                fn_71005B3C50(owner, kind);
            }
            m_done = true;
        }
    }
    if (m_asm->isEnd(static_cast<AnimLayer>(0))) {
        fn_71005B16B0(4);
    }
}

const char* PlayerStateRoleArts::getName() const {
    return "PlayerStateRoleArts";
}

void PlayerStateRoleArts::onEnter(void* owner, ai::State* prev) {
    fn_71005B3A80(static_cast<GfComBehaviorWavePlayer*>(owner), prev);
}

void PlayerStateRoleArts::onLeave(void* owner, ai::State* next) {
    m_property->m_soundTriggers[0].fn_71005B6790();
    m_property->m_state &= ~0x2u;
    m_done = false;
    m_asm = nullptr;
    m_property = nullptr;
    m_time = 0.0f;
}

void PlayerStateRoleArts::onStep(void* owner, const void* arg) {
    fn_71005B3B50(static_cast<GfComBehaviorWavePlayer*>(owner), *static_cast<const fw::UpdateInfo*>(arg));
}

}  // namespace gf
