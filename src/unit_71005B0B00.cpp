// Switch 2 only (Mercenaries Plus): the wave battle player's attack state (PlayerStateAttack; see its header)
#include "gf/FileStaticVec3.h"  // Switch 2: this unit constructs its two constants (its only static initializer)
#include "classes/gf/unit_71005B0B00.h"
#include "classes/gf/unit_71005A7230.h"
#include "classes/gf/unit_71005BA290.h"
#include "classes/gf/GfAllocator.h"
#include "classes/gf/GfComSound.h"
#include "fw/UpdateInfo.h"
#include "mm/Vec3.h"

namespace gf {

PlayerStateAttack::PlayerStateAttack()
    : m_asm(nullptr), m_sound(nullptr), m_property(nullptr), m_effectCaster(nullptr), m_nextAnim(nullptr),
      m_anim(nullptr), m_timeline(getAllocator(ALLOCATOR(0))), m_ses(getAllocator(ALLOCATOR(0))), m_time(0.0f),
      m_hitEnd(0.0f), m_animTime(0.0f), m_playbackTime(0.0f), m_animOffset(0.0f), m_combo(false) {}

PlayerStateAttack::~PlayerStateAttack() {}

void PlayerStateAttack::fn_71005B13E0(const char* name, float volume) {
    int attribute = m_sound->getAttributeVariable();
    m_sound->setAttributeVariable(m_property->fn_71005BBFA0());
    m_sound->playSe(name, volume, mm::Vec3::zero, true);
    m_sound->setAttributeVariable(attribute);
}

const char* PlayerStateAttack::getName() const {
    return "PlayerStateAttack";
}

void PlayerStateAttack::onEnter(void* owner, ai::State* prev) {
    fn_71005B0CC0(static_cast<GfComBehaviorWavePlayer*>(owner), prev);
}

void PlayerStateAttack::onLeave(void* owner, ai::State* next) {
    m_timeline.fn_71005ABB60();
    m_ses.fn_71005AC8C0();
    m_property->fn_71005BC1A0(m_combo);
    m_property->m_state &= ~0x4u;
    m_property->m_state &= ~0x2u;
    m_property->m_state |= 0x1000;
    m_nextAnim = nullptr;
    m_anim = nullptr;
    m_property = nullptr;
    m_effectCaster = nullptr;
    m_asm = nullptr;
    m_sound = nullptr;
    m_time = 0.0f;
    m_hitEnd = 0.0f;
    m_animTime = 0.0f;
    m_playbackTime = 0.0f;
    m_animOffset = 0.0f;
    m_combo = false;
}

void PlayerStateAttack::onStep(void* owner, const void* arg) {
    fn_71005B1060(static_cast<GfComBehaviorWavePlayer*>(owner), *static_cast<const fw::UpdateInfo*>(arg));
}

}  // namespace gf
