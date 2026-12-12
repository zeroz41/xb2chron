// Switch 2 only (Mercenaries Plus): a wave battle enemy's move state (EnemyStateMove; see its header)
#include "gf/FileStaticVec3.h"  // Switch 2: this unit constructs its two constants (its only static initializer)
#include "classes/gf/unit_71005AF290.h"
#include "classes/gf/GfComBehaviorWaveEnemy.h"
#include "classes/gf/unit_71005B6980.h"
#include "classes/gf/GfComAsm.h"
#include "classes/gf/GfComSlot.h"
#include "classes/gf/GfObj.h"
#include "classes/gf/WaveChrData.h"
#include "fw/UpdateInfo.h"

namespace gf {

EnemyStateMove::EnemyStateMove() : m_asm(nullptr), m_property(nullptr), m_lastPosition(mm::Vec3::zero) {}

EnemyStateMove::~EnemyStateMove() {}

void EnemyStateMove::fn_71005AF4B0(GfComBehaviorWaveEnemy* owner, const fw::UpdateInfo& info) {
    if (m_property->m_stepTimer.fn_71005C0010() || (m_property->m_flags & 0x2000)) {
        return;
    }
    if (m_property->m_flags & 0x80) {
        fn_71005AD930(7);
        return;
    }
    if (m_property->m_flags & 0x10) {
        fn_71005AD930(3);
        return;
    }
    if ((m_property->m_flags & 0x20000) && m_property->m_chrData->m_kind) {
        fn_71005AD930(6);
        return;
    }
    m_property->fn_71005B9B20();
    if (!m_property->fn_71005B8110() || fn_71005AF600(info)) {
        fn_71005AD930(1);
        return;
    }
    if (m_property->m_flags & 0x100000) {
        if (fn_71005AF9E0()) {
            fn_71005AD930(1);
        }
        return;
    }
    m_timer.fn_710055F370(info.m_deltaTime);
    if (m_timer.m_finished || fn_71005AFA70()) {
        fn_71005AD930(1);
        return;
    }
    bool stuck = fn_71005AFB00(info.m_deltaTime);
    m_lastPosition = m_property->fn_71005B7DE0();
    if (stuck) {
        fn_71005AD930(1);
    }
}

const char* EnemyStateMove::getName() const {
    return "EnemyStateMove";
}

void EnemyStateMove::onEnter(void* owner, ai::State* prev) {
    fn_71005AF360(static_cast<GfComBehaviorWaveEnemy*>(owner), prev);
}

void EnemyStateMove::onLeave(void* owner, ai::State* next) {
    m_property->fn_71005B99F0();
    m_property->m_flags &= ~0x4u;
    m_property->m_flags &= ~0x100000u;
    mm::Vec3& velocity = m_property->m_linkPositionB;
    velocity.x = mm::Vec3::zero.x;
    velocity.z = mm::Vec3::zero.z;
    m_property->m_turnBlend = 0.0f;
    m_asm = nullptr;
    m_property = nullptr;
}

void EnemyStateMove::onStep(void* owner, const void* arg) {
    fn_71005AF4B0(static_cast<GfComBehaviorWaveEnemy*>(owner), *static_cast<const fw::UpdateInfo*>(arg));
}

}  // namespace gf
