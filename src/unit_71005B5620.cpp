// Switch 2 only (Mercenaries Plus): the wave battle's player states (PlayerStateSpecialArtsDirection,
// PlayerStateWakeUp; see their header) and its hit components' base
#include "classes/gf/unit_71005B5620.h"
#include "classes/gf/unit_71005460A0.h"
#include "classes/gf/unit_71005A7230.h"
#include "classes/gf/unit_71005BA290.h"
#include "classes/gf/GfBdatChrBlMP.h"
#include "classes/gf/GfComAsm.h"
#include "classes/gf/GfComEffectCaster.h"
#include "classes/gf/GfComSlot.h"
#include "classes/gf/GfObj.h"
#include "fw/UpdateInfo.h"

#include <cmath>

namespace gf {

PlayerStateSpecialArtsDirection::PlayerStateSpecialArtsDirection()
    : m_asm(nullptr), m_effectCaster(nullptr), m_property(nullptr), m_time(0.0f), m_start(0.0f), m_end(0.0f),
      m_third(0.0f), m_browWeight(0.0f), m_eyeWeight(0.0f) {}

PlayerStateSpecialArtsDirection::~PlayerStateSpecialArtsDirection() {}

void PlayerStateSpecialArtsDirection::fn_71005B56A0(GfComBehaviorWavePlayer* owner, ai::State* prev) {
    m_property = owner->getObj()->findComponent<TUnk_E3FD40>(GFCOM_SLOT_PROPERTY);
    m_property->m_state |= 0x100;
    m_property->m_stepTimer.fn_71005C00A0();
    m_asm = owner->getObj()->getComponent<GfComAsm>(GFCOM_SLOT_ANIM);
    float time;
    const char* state = m_asm->getStateName(static_cast<AnimLayer>(0));
    m_asm->getPlaybackTime(state, &time);
    GfBdatChrBlMP* bdat = GfBdatChrBlMP::sys();
    unsigned int id = m_property->fn_71005BB1B0();
    m_time = 0.0f;
    unsigned int last = ::floorf(time * 30.0f) - 1.0f;
    unsigned int start = bdat->fn_71001F4EE0(id);
    start = start < last ? start : last;
    unsigned int end = bdat->fn_71001F4EF0(id);
    end = end < last ? end : last;
    m_start = start / 30.0f;
    m_end = end / 30.0f;
    m_third = (m_end - m_start) / 3.0f;
    m_browWeight = bdat->fn_71001F4FE0(id);
    m_eyeWeight = bdat->fn_71001F4FF0(id);
    GfComEffectCaster* caster = owner->getObj()->getComponent<GfComEffectCaster>(GFCOM_SLOT_EFFECT_CASTER);
    m_effectCaster = caster;
    caster->m_onlyEffectName = m_asm->fn_710057C8B0(static_cast<AnimLayer>(0));
}

void PlayerStateSpecialArtsDirection::fn_71005B5860(GfComBehaviorWavePlayer* owner, const fw::UpdateInfo& info) {
    if (m_property->m_state & 0x400) {
        return;
    }
    float prev = m_time;
    float now = prev + info.m_deltaTime;
    m_time = now;
    GfWaveBattleArtsScene* scene = GfGameWaveBattle::sys()->fn_710054D590()->m_artsScene;
    bool begin = (m_start == 0.0f && prev == 0.0f) || (prev < m_start && m_start <= now);
    bool ended = m_end <= now;
    if (begin) {
        scene->fn_71005467C0(true, m_third, m_browWeight, m_eyeWeight);
        scene->fn_7100546D20(info);
    } else {
        scene->fn_7100546D20(info);
        if (ended) {
            scene->fn_7100546B60(false);
            fn_71005B16B0(13);
        }
    }
}

const char* PlayerStateSpecialArtsDirection::getName() const {
    return "PlayerStateSpecialArtsDirection";
}

void PlayerStateSpecialArtsDirection::onEnter(void* owner, ai::State* prev) {
    fn_71005B56A0(static_cast<GfComBehaviorWavePlayer*>(owner), prev);
}

void PlayerStateSpecialArtsDirection::onLeave(void* owner, ai::State* next) {
    GfWaveBattleArtsScene* scene = GfGameWaveBattle::sys()->fn_710054D590()->m_artsScene;
    if (scene->fn_7100546F00()) {
        if (next == nullptr) {
            scene->fn_7100546B60(true);
        } else if (next->m_stateID != 13) {
            scene->fn_7100546B60(false);
        }
    } else {
        scene->fn_7100546EE0();
    }
    m_property->m_state &= ~0x100u;
    m_effectCaster->m_onlyEffectName = nullptr;
    m_asm = nullptr;
    m_effectCaster = nullptr;
    m_property = nullptr;
}

void PlayerStateSpecialArtsDirection::onStep(void* owner, const void* arg) {
    fn_71005B5860(static_cast<GfComBehaviorWavePlayer*>(owner), *static_cast<const fw::UpdateInfo*>(arg));
}

PlayerStateWakeUp::PlayerStateWakeUp() : m_asm(nullptr), m_property(nullptr) {}

PlayerStateWakeUp::~PlayerStateWakeUp() {}

const char* PlayerStateWakeUp::getName() const {
    return "PlayerStateWakeUp";
}

void PlayerStateWakeUp::onEnter(void* owner, ai::State* prev) {
    GfComBehaviorWavePlayer* player = static_cast<GfComBehaviorWavePlayer*>(owner);
    m_property = player->getObj()->findComponent<TUnk_E3FD40>(GFCOM_SLOT_PROPERTY);
    m_property->m_state &= ~0x1000u;
    m_asm = player->getObj()->findComponent<GfComAsm>(GFCOM_SLOT_ANIM);
    m_asm->execCmd("C_knockback_00_02", static_cast<AnimLayer>(0));
}

void PlayerStateWakeUp::onLeave(void* owner, ai::State* next) {
    m_property->m_state |= 0x1000;
    m_asm = nullptr;
    m_property = nullptr;
}

void PlayerStateWakeUp::onStep(void* owner, const void* arg) {
    if (!m_property->m_stepTimer.fn_71005C0010() && !(m_property->m_state & 0x400) &&
        m_asm->isEnd(static_cast<AnimLayer>(0))) {
        fn_71005B16B0(4);
    }
}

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
