// Switch 2 only: wave battle player states (PlayerStateBattle, PlayerStateBlowAway, PlayerStateDead,
// PlayerStateDeadEnd; see their header). Their getName strings name the classes; no symbol, RTTI or donor names
// this unit.
#include "gf/FileStaticVec3.h"  // Switch 2: this unit constructs its two constants (its only static initializer)
#include "classes/gf/unit_71005B16C0.h"
#include "classes/gf/unit_71005A7230.h"
#include "classes/gf/unit_71005BA290.h"
#include "classes/gf/GfComAsm.h"
#include "classes/gf/GfComSlot.h"
#include "classes/gf/GfObj.h"
#include "classes/gf/SCOM_DESTROY_GAME_OBJ.h"
#include "classes/gf/unit_710054C580.h"
#include "gf/GfObjAcc.h"
#include "fw/UpdateInfo.h"

namespace gf {

PlayerStateBattle::PlayerStateBattle() : m_property(nullptr) {}

PlayerStateBattle::~PlayerStateBattle() {}

const char* PlayerStateBattle::getName() const {
    return "PlayerStateBattle";
}

void PlayerStateBattle::onEnter(void* owner, ai::State* prev) {
    GfComBehaviorWavePlayer* behavior = static_cast<GfComBehaviorWavePlayer*>(owner);
    m_property = behavior->getObj()->getComponent<TUnk_E3FD40>(GFCOM_SLOT_PROPERTY);
    behavior->fn_71005A7E20();
}

void PlayerStateBattle::onLeave(void* owner, ai::State* next) {
    static_cast<GfComBehaviorWavePlayer*>(owner)->fn_71005A7DB0();
    m_property = nullptr;
}

void PlayerStateBattle::onStep(void* owner, const void* arg) {
    fn_71005B1740(static_cast<GfComBehaviorWavePlayer*>(owner), *static_cast<const fw::UpdateInfo*>(arg));
}

PlayerStateBlowAway::PlayerStateBlowAway()
    : m_asm(nullptr), m_property(nullptr), m_timer(), m_velocity(mm::Vec3::zero), m_gravity(mm::Vec3::zero) {}

PlayerStateBlowAway::~PlayerStateBlowAway() {}

const char* PlayerStateBlowAway::getName() const {
    return "PlayerStateBlowAway";
}

void PlayerStateBlowAway::onLeave(void* owner, ai::State* next) {
    m_property->m_state &= ~0x8u;
    m_velocity = mm::Vec3::zero;
    m_gravity = mm::Vec3::zero;
    m_asm = nullptr;
    m_property = nullptr;
}

PlayerStateDead::PlayerStateDead() : m_asm(nullptr), m_property(nullptr) {}

PlayerStateDead::~PlayerStateDead() {}

const char* PlayerStateDead::getName() const {
    return "PlayerStateDead";
}

void PlayerStateDead::onEnter(void* owner, ai::State* prev) {
    fn_71005B1C90(static_cast<GfComBehaviorWavePlayer*>(owner), prev);
}

void PlayerStateDead::onLeave(void* owner, ai::State* next) {
    if ((m_property->m_state & 0x1) && m_property->fn_71005BB7B0()) {
        m_property->fn_71005BBA70();
    }
    m_asm = nullptr;
    m_property = nullptr;
}

void PlayerStateDead::onStep(void* owner, const void* arg) {
    if (m_asm->isEnd(static_cast<AnimLayer>(0))) {
        fn_71005B16B0(18);
    }
}

PlayerStateDeadEnd::PlayerStateDeadEnd() {}

PlayerStateDeadEnd::~PlayerStateDeadEnd() {}

const char* PlayerStateDeadEnd::getName() const {
    return "PlayerStateDeadEnd";
}

void PlayerStateDeadEnd::onEnter(void* owner, ai::State* prev) {
    GfComBehaviorWavePlayer* behavior = static_cast<GfComBehaviorWavePlayer*>(owner);
    GfObjAcc acc(behavior->getObj());
    GfGameWaveBattle::sys()->fn_710054D590()->m_effectWorks->fn_71005538C0(acc.getBladeId());
    SCOM_DESTROY_GAME_OBJ::create(behavior->getObj()->m_handle, 0.5f, 0);
}

void PlayerStateDeadEnd::onLeave(void* owner, ai::State* next) {}

void PlayerStateDeadEnd::onStep(void* owner, const void* arg) {}

}  // namespace gf
