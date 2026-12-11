// Switch 2 only: wave battle player states (PlayerStateDown, PlayerStateFeverTimeDirection, PlayerStateField,
// PlayerStateFieldGimmick; see their header). Their getName strings name the classes; no symbol, RTTI or donor names
// this unit.
#include "gf/FileStaticVec3.h"  // Switch 2: this unit constructs its two constants (its only static initializer)
#include "classes/gf/unit_71005B1FF0.h"
#include "classes/gf/unit_71005A7230.h"
#include "classes/gf/unit_71005BA290.h"
#include "classes/gf/unit_71005BF9A0.h"
#include "classes/gf/GfBdatChrBlMP.h"
#include "classes/gf/GfComAsm.h"
#include "classes/gf/GfComEffectCaster.h"
#include "classes/gf/GfComSlot.h"
#include "classes/gf/GfDataBdat.h"
#include "classes/gf/GfObj.h"
#include "classes/gf/unit_710054C580.h"
#include "classes/gf/unit_71005460A0.h"
#include "classes/gmk/AGmkBase.h"
#include "fw/UpdateInfo.h"
#include "gf/GfObjUtil.h"
#include "plugin/Bdat.h"

namespace gf {

PlayerStateDown::PlayerStateDown() : m_property(nullptr) {}

PlayerStateDown::~PlayerStateDown() {}

const char* PlayerStateDown::getName() const {
    return "PlayerStateDown";
}

void PlayerStateDown::onEnter(void* owner, ai::State* prev) {
    m_property = static_cast<GfComBehaviorWavePlayer*>(owner)->getObj()->findComponent<TUnk_E3FD40>(
        GFCOM_SLOT_PROPERTY);
    m_property->m_state &= ~0x1000u;
    m_timer.fn_710055F310(static_cast<unsigned short>(Bdat::getValCheck(GfDataBdat::getFP(500), "Value", 42, 2)));
}

void PlayerStateDown::onLeave(void* owner, ai::State* next) {
    m_property->m_state |= 0x1000;
    m_property = nullptr;
}

void PlayerStateDown::onStep(void* owner, const void* arg) {
    if (!m_property->m_stepTimer.fn_71005C0010() && !(m_property->m_state & 0x400)) {
        m_timer.fn_710055F370(static_cast<const fw::UpdateInfo*>(arg)->m_deltaTime);
        if (m_timer.m_finished) {
            m_timer.fn_710055F360();
            fn_71005B16B0(16);
        }
    }
}

PlayerStateFeverTimeDirection::PlayerStateFeverTimeDirection()
    : m_asm(nullptr), m_effectCaster(nullptr), m_property(nullptr), m_time(0.0f), m_start(0.0f), m_end(0.0f),
      m_middle(0.0f) {}

PlayerStateFeverTimeDirection::~PlayerStateFeverTimeDirection() {}

void PlayerStateFeverTimeDirection::fn_71005B2260(GfComBehaviorWavePlayer* owner, ai::State* prev) {
    m_property = owner->getObj()->findComponent<TUnk_E3FD40>(GFCOM_SLOT_PROPERTY);
    m_property->m_state &= ~0x2u;
    m_property->m_state |= 0x100;
    m_property->m_state &= ~0x1000u;
    m_property->m_stepTimer.fn_71005C00A0();
    m_property->m_vecTimer.fn_71005C02A0();
    m_asm = owner->getObj()->getComponent<GfComAsm>(GFCOM_SLOT_ANIM);
    m_asm->execCmd("C_fever_00_00", static_cast<AnimLayer>(0));
    float time;
    const char* state = m_asm->getStateName(static_cast<AnimLayer>(0));
    m_asm->getPlaybackTime(state, &time);
    GfBdatChrBlMP* bdat = GfBdatChrBlMP::sys();
    unsigned int id = m_property->fn_71005BB1B0();
    m_time = 0.0f;
    unsigned int last = ::floorf(time * 30.0f) - 1.0f;
    unsigned int start = bdat->fn_71001F4F00(id);
    start = start < last ? start : last;
    unsigned int end = bdat->fn_71001F4F10(id);
    end = end < last ? end : last;
    m_start = start / 30.0f;
    m_end = end / 30.0f;
    m_middle = (m_end - m_start) * 0.5f;
    GfComEffectCaster* caster = owner->getObj()->getComponent<GfComEffectCaster>(GFCOM_SLOT_EFFECT_CASTER);
    m_effectCaster = caster;
    caster->m_onlyEffectName = m_asm->fn_710057C8B0(static_cast<AnimLayer>(0));
}

void PlayerStateFeverTimeDirection::fn_71005B2440(GfComBehaviorWavePlayer* owner, ai::State* next) {
    GfWaveBattleArtsScene* scene = GfGameWaveBattle::sys()->fn_710054D590()->m_artsScene;
    if (scene->fn_7100546F00()) {
        if (next == nullptr) {
            scene->fn_7100546B60(true);
        } else if (next->m_stateID != 4) {
            scene->fn_7100546B60(false);
        }
    } else {
        scene->fn_7100546EE0();
    }
    m_property->m_state |= 0x2;
    m_property->m_state &= ~0x100u;
    m_property->m_state |= 0x1000;
    m_effectCaster->m_onlyEffectName = nullptr;
    m_asm = nullptr;
    m_effectCaster = nullptr;
    m_property = nullptr;
}

const char* PlayerStateFeverTimeDirection::getName() const {
    return "PlayerStateFeverTimeDirection";
}

void PlayerStateFeverTimeDirection::onEnter(void* owner, ai::State* prev) {
    fn_71005B2260(static_cast<GfComBehaviorWavePlayer*>(owner), prev);
}

void PlayerStateFeverTimeDirection::onLeave(void* owner, ai::State* next) {
    fn_71005B2440(static_cast<GfComBehaviorWavePlayer*>(owner), next);
}

void PlayerStateFeverTimeDirection::onStep(void* owner, const void* arg) {
    fn_71005B2500(static_cast<GfComBehaviorWavePlayer*>(owner), *static_cast<const fw::UpdateInfo*>(arg));
}

PlayerStateField::PlayerStateField() {}

PlayerStateField::~PlayerStateField() {}

const char* PlayerStateField::getName() const {
    return "PlayerStateField";
}

void PlayerStateField::onEnter(void* owner, ai::State* prev) {}

void PlayerStateField::onLeave(void* owner, ai::State* next) {}

void PlayerStateField::onStep(void* owner, const void* arg) {
    if (GfGameWaveBattle::sys()->fn_710054D3E0()) {
        fn_71005B16B0(3);
    }
}

PlayerStateFieldGimmick::PlayerStateFieldGimmick()
    : m_asm(nullptr), m_property(nullptr), m_gimmick(reinterpret_cast<GF_OBJ_HANDLE*>(-1)), m_time(0.0f),
      m_duration(1.0f), m_done(false) {}

PlayerStateFieldGimmick::~PlayerStateFieldGimmick() {}

void PlayerStateFieldGimmick::fn_71005B2950(GfComBehaviorWavePlayer* owner, const fw::UpdateInfo& info) {
    if (m_property->m_state & 0x400) {
        return;
    }
    if (m_property->m_padActions & 0x2) {
        fn_71005B16B0(14);
        return;
    }
    if (m_property->m_stepTimer.fn_71005C0010() || m_done) {
        return;
    }
    m_time += info.m_deltaTime;
    if (m_time >= m_duration) {
        if (GfObjUtil::getObj(m_gimmick) != nullptr) {
            gmk::AGmkBase* gmk = gmk::getBindedGmkInst(m_gimmick);
            if (gmk != nullptr) {
                gmk->unbindToGameObj(m_gimmick);
                GfObjUtil::destroy(m_gimmick);
                m_gimmick = reinterpret_cast<GF_OBJ_HANDLE*>(-1);
            }
        }
        m_done = true;
        fn_71005B16B0(4);
    }
}

const char* PlayerStateFieldGimmick::getName() const {
    return "PlayerStateFieldGimmick";
}

void PlayerStateFieldGimmick::onEnter(void* owner, ai::State* prev) {
    fn_71005B2800(static_cast<GfComBehaviorWavePlayer*>(owner), prev);
}

void PlayerStateFieldGimmick::onLeave(void* owner, ai::State* next) {
    m_property->m_state |= 0x2;
    m_asm = nullptr;
    m_property = nullptr;
    m_gimmick = reinterpret_cast<GF_OBJ_HANDLE*>(-1);
    m_time = 0.0f;
    m_done = false;
}

void PlayerStateFieldGimmick::onStep(void* owner, const void* arg) {
    fn_71005B2950(static_cast<GfComBehaviorWavePlayer*>(owner), *static_cast<const fw::UpdateInfo*>(arg));
}

}  // namespace gf
