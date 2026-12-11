// Switch 2 only (Mercenaries Plus): a wave battle enemy's attack state (EnemyStateAttackUpdate; see its header)
#include "gf/FileStaticVec3.h"  // Switch 2: this unit constructs the FileStaticVec3 constants (its static initializer)
#include "classes/gf/unit_71005AD330.h"
#include "classes/gf/unit_71005B6980.h"
#include "classes/gf/GfAllocator.h"
#include "classes/gf/GfBdatMP.h"
#include "classes/gf/GfComAsm.h"
#include "classes/gf/GfComSlot.h"
#include "classes/gf/GfObj.h"
#include "classes/gf/unit_7100638130.h"
#include "classes/gf/unit_710063AAD0.h"
#include "mm/mtl/FixStr.h"

namespace gf {

EnemyStateAttackUpdate::EnemyStateAttackUpdate()
    : m_asm(nullptr), m_property(nullptr), m_anim(nullptr), m_timeline(getAllocator(ALLOCATOR(0))), m_time(0.0f),
      m_animTime(0.0f), m_playbackTime(0.0f), m_animOffset(0.0f), m_ended(false) {}

EnemyStateAttackUpdate::~EnemyStateAttackUpdate() {}


void EnemyStateAttackUpdate::fn_71005AD680(GfComponent* owner, const fw::UpdateInfo& info) {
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
    if (m_asm->isEnd(static_cast<AnimLayer>(0))) {
        m_ended = true;
        fn_71005AD930(5);
    }
}

void EnemyStateAttackUpdate::fn_71005B1360(float time, unsigned int a, unsigned int b, unsigned int c,
                                           GfWaveBattleAttackParam* param) {
    fn_7100638230(time, a, b, c, false, m_property, param);
}

void EnemyStateAttackUpdate::fn_71005B13A0(float time, unsigned int a, unsigned int b, unsigned int c,
                                           unsigned int d, WaveAttackHitInfo* info) {
    fn_710063AAF0(time, a, b, c, d, m_property, info);
}

const char* EnemyStateAttackUpdate::getName() const {
    return "EnemyStateAttackUpdate";
}

void EnemyStateAttackUpdate::onEnter(void* owner, ai::State* prev) {
    fn_71005AD460(static_cast<GfComponent*>(owner), prev);
}

void EnemyStateAttackUpdate::onLeave(void* owner, ai::State* next) {
    m_timeline.fn_71005ABB60();
    if (!m_ended) {
        m_property->m_flags &= ~0x8u;
        m_property->m_reservedA = 0;
    }
    m_property = nullptr;
    m_anim = nullptr;
    m_asm = nullptr;
    m_time = 0.0f;
    m_animTime = 0.0f;
    m_playbackTime = 0.0f;
    m_animOffset = 0.0f;
    m_ended = false;
}

void EnemyStateAttackUpdate::onStep(void* owner, const void* arg) {
    fn_71005AD680(static_cast<GfComponent*>(owner), *static_cast<const fw::UpdateInfo*>(arg));
}

}  // namespace gf
