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
#include "gf/GfObjUtil.h"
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

void PlayerStateBattle::fn_71005B1740(GfComBehaviorWavePlayer* owner, const fw::UpdateInfo& info) {
    GfGameWaveBattle* battle = GfGameWaveBattle::sys();
    int target = battle->fn_710054D630()->fn_7100556E20(m_property->getObj()->m_handle);
    mm::Vec3 pos = m_property->m_startTransform.position;
    pos.y += m_property->m_height;
    mm::Vec3 dir;
    m_property->fn_71005BB2F0(dir);
    battle->fn_710054D590()->m_effectCtrl->fn_710055CD00(target, pos, dir);
    if (!m_property->fn_71005BC0F0()) {
        switch (owner->fn_71005A8080()) {
        case 17:
        case 18:
            break;
        default:
            fn_71005B16B0(17);
            break;
        }
    } else {
        if ((m_property->m_state & 0x4) != 0) {
            return;
        }
        if (m_property->m_stepTimer.fn_71005C0010()) {
            return;
        }
        if ((m_property->m_state & 0x400) != 0) {
            return;
        }
        GfGameWaveBattle* game = GfGameWaveBattle::sys();
        if (!game->fn_710054D3C0()) {
            return;
        }
        int outcome = game->fn_710054D590()->fn_7100556C80();
        if (outcome == 1 || outcome == 2) {
            fn_71005B16B0(1);
        }
    }
}

PlayerStateBlowAway::PlayerStateBlowAway()
    : m_asm(nullptr), m_property(nullptr), m_timer(), m_velocity(mm::Vec3::zero), m_gravity(mm::Vec3::zero) {}

PlayerStateBlowAway::~PlayerStateBlowAway() {}

const char* PlayerStateBlowAway::getName() const {
    return "PlayerStateBlowAway";
}

void PlayerStateBlowAway::onEnter(void* owner, ai::State* prev) {
    GfComBehaviorWavePlayer* behavior = static_cast<GfComBehaviorWavePlayer*>(owner);
    m_property = behavior->getObj()->findComponent<TUnk_E3FD40>(GFCOM_SLOT_PROPERTY);
    m_property->m_state |= 0x8u;
    m_asm = behavior->getObj()->findComponent<GfComAsm>(GFCOM_SLOT_ANIM);
    m_asm->execCmd("C_knockback_00_00", static_cast<AnimLayer>(0));
    float time = m_property->m_blowAwayTime;
    m_velocity = mm::Vec3::unitY * (time * 4.905f);
    m_gravity = mm::Vec3(0.0f, -9.81f, 0.0f);
    m_property->m_vecs[0] = m_velocity;
    m_timer.fn_710055F310(time);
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

void PlayerStateDead::fn_71005B1C90(GfComBehaviorWavePlayer* owner, ai::State* prev) {
    owner->fn_71005A7DB0();
    m_property = owner->getObj()->getComponent<TUnk_E3FD40>(GFCOM_SLOT_PROPERTY);
    if (m_property->fn_71005BB7B0()) {
        m_property->fn_71005BC810(7);
    }
    m_property->m_state &= ~0x1000u;
    m_asm = owner->getObj()->getComponent<GfComAsm>(GFCOM_SLOT_ANIM);
    m_asm->execCmd("C_dead", static_cast<AnimLayer>(0));
    if (m_property->fn_71005BB1C0() == 0x405) {
        GF_OBJ_HANDLE* handle = m_property->getObj()->m_handle;
        if (!GfObjUtil::isVolumeFadeForUser(handle)) {
            GfObjUtil::setVolumeFadeUserFlag(handle, true);
            GfObjAcc acc(handle);
            acc.setExtMeshAlpha(1, 0.0f);
        }
    }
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
