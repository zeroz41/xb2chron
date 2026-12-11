// Switch 2 only: wave battle player states (PlayerStateSpecialArts, and PlayerStateSpecialArtsAttack, whose entry and
// step are not written; see their header). Their getName strings name the classes; no symbol, RTTI or donor names
// this unit.
#include "gf/FileStaticVec3.h"  // Switch 2: this unit constructs its two constants (its only static initializer)
#include "classes/gf/unit_71005B4260.h"
#include "classes/gf/unit_71005A7230.h"
#include "classes/gf/unit_71005BA290.h"
#include "classes/gf/GfAllocator.h"
#include "classes/gf/GfComAsm.h"
#include "classes/gf/GfComSound.h"
#include "classes/gf/GfComSlot.h"
#include "classes/gf/GfObj.h"
#include "classes/gf/unit_7100638130.h"
#include "classes/gf/unit_710063AAD0.h"
#include "fw/UpdateInfo.h"
#include "mm/Vec3.h"

namespace gf {

PlayerStateSpecialArts::PlayerStateSpecialArts() : m_asm(nullptr), m_property(nullptr) {}

PlayerStateSpecialArts::~PlayerStateSpecialArts() {}

void PlayerStateSpecialArts::fn_71005B42E0(GfComBehaviorWavePlayer* owner, ai::State* prev) {
    m_property = owner->getObj()->getComponent<TUnk_E3FD40>(GFCOM_SLOT_PROPERTY);
    m_property->fn_71005BC810(10);
    m_property->m_soundTriggers[1].fn_71005B6780();
    m_property->m_state |= 0x800;
    m_property->m_state &= ~0x1000u;
    m_property->m_vecTimer.fn_71005C02A0();
    m_asm = owner->getObj()->getComponent<GfComAsm>(GFCOM_SLOT_ANIM);
    m_asm->execCmd("C_specialskill_00_00", static_cast<AnimLayer>(0));
}

const char* PlayerStateSpecialArts::getName() const {
    return "PlayerStateSpecialArts";
}

void PlayerStateSpecialArts::onEnter(void* owner, ai::State* prev) {
    fn_71005B42E0(static_cast<GfComBehaviorWavePlayer*>(owner), prev);
}

void PlayerStateSpecialArts::onLeave(void* owner, ai::State* next) {
    m_property->m_soundTriggers[1].fn_71005B6790();
    m_property->m_state &= ~0x800u;
    m_property->m_state |= 0x1000;
    m_asm = nullptr;
    m_property = nullptr;
}

void PlayerStateSpecialArts::onStep(void* owner, const void* arg) {
    if (!m_property->m_stepTimer.fn_71005C0010() && !(m_property->m_state & 0x400) &&
        m_asm->isEnd(static_cast<AnimLayer>(0))) {
        fn_71005B16B0(4);
    }
}

PlayerStateSpecialArtsAttack::PlayerStateSpecialArtsAttack()
    : m_asm(nullptr), m_sound(nullptr), m_property(nullptr), m_anim(nullptr),
      m_timeline(getAllocator(ALLOCATOR(0))), m_ses(getAllocator(ALLOCATOR(0))), m_time(0.0f), m_animTime(0.0f),
      m_playbackTime(0.0f), m_animOffset(0.0f) {}

PlayerStateSpecialArtsAttack::~PlayerStateSpecialArtsAttack() {}

void PlayerStateSpecialArtsAttack::fn_71005B52D0(GfComBehaviorWavePlayer* owner, const fw::UpdateInfo& info) {
    float localTime = m_asm->getLocalTime(static_cast<AnimLayer>(0));
    const char* anim = m_asm->getStateName(static_cast<AnimLayer>(0));
    float delta;
    if (m_anim == anim) {
        delta = localTime - m_animTime;
    } else {
        // a new animation: the rest of the previous one, then the new one's time past its offset
        float rest = m_playbackTime - m_animTime;
        m_anim = anim;
        m_asm->getPlaybackTime(m_asm->getStateName(static_cast<AnimLayer>(0)), &m_playbackTime);
        delta = localTime + rest - m_animOffset;
        m_asm->fn_710057C5F0(m_asm->getStateName(static_cast<AnimLayer>(0)), &m_animOffset);
    }
    m_animTime = localTime;
    m_time += delta;
    m_timeline.fn_71005ABC00(m_time);
    m_ses.fn_71005ACA80(m_time);
}

void PlayerStateSpecialArtsAttack::fn_71005B1360(float time, unsigned int a, unsigned int b, unsigned int c,
                                                 GfWaveBattleAttackParam* param) {
    fn_71006389A0(time, a, b, c, false, m_property, param);
}

void PlayerStateSpecialArtsAttack::fn_71005B13A0(float time, unsigned int a, unsigned int b, unsigned int c,
                                                 unsigned int d, WaveAttackHitInfo* info) {
    fn_710063B470(time, a, b, c, d, m_property, info);
}

void PlayerStateSpecialArtsAttack::fn_71005B13E0(const char* name, float volume) {
    int attribute = m_sound->getAttributeVariable();
    m_sound->setAttributeVariable(m_property->fn_71005BBFA0());
    m_sound->playSe(name, volume, mm::Vec3::zero, true);
    m_sound->setAttributeVariable(attribute);
}

const char* PlayerStateSpecialArtsAttack::getName() const {
    return "PlayerStateSpecialArtsAttack";
}

void PlayerStateSpecialArtsAttack::onEnter(void* owner, ai::State* prev) {
    fn_71005B4680(static_cast<GfComBehaviorWavePlayer*>(owner), prev);
}

void PlayerStateSpecialArtsAttack::onLeave(void* owner, ai::State* next) {
    m_timeline.fn_71005ABB60();
    m_ses.fn_71005AC8C0();
    WaveMoveWork& moveWork = m_property->m_moveWork;
    moveWork.m_dropCount = 0;
    moveWork.m_tick = 0;
    m_property->m_state &= ~0x4u;
    m_property->m_state &= ~0x2u;
    m_property = nullptr;
    m_anim = nullptr;
    m_asm = nullptr;
    m_sound = nullptr;
    m_time = 0.0f;
    m_animTime = 0.0f;
    m_playbackTime = 0.0f;
    m_animOffset = 0.0f;
}

void PlayerStateSpecialArtsAttack::onStep(void* owner, const void* arg) {
    fn_71005B52D0(static_cast<GfComBehaviorWavePlayer*>(owner), *static_cast<const fw::UpdateInfo*>(arg));
}

}  // namespace gf
