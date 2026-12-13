// Switch 2 only (Mercenaries Plus): a wave battle enemy's idle state (EnemyStateIdle; see its header)
#include "gf/FileStaticVec3.h"  // Switch 2: this unit constructs its two constants (its only static initializer)
#include <cstring>
#include "classes/gf/unit_71005AEEE0.h"
#include "classes/gf/GfComBehaviorWaveEnemy.h"
#include "classes/gf/unit_71005B6980.h"
#include "classes/gf/unit_710054C580.h"
#include "classes/gf/GfComAsm.h"
#include "classes/gf/GfComSlot.h"
#include "classes/gf/GfObj.h"
#include "classes/gf/WaveChrData.h"

namespace gf {

EnemyStateIdle::EnemyStateIdle() : m_asm(nullptr), m_property(nullptr) {}

EnemyStateIdle::~EnemyStateIdle() {}

// the sixths of the idle animation an enemy starts at, by its place in the battle (lbl_7100C32538; the name is not
// the original's)
static const int s_idleStarts[6] = {0, 2, 4, 1, 3, 5};

void EnemyStateIdle::fn_71005AEF60(GfComBehaviorWaveEnemy* owner, ai::State* prev) {
    m_property = owner->getObj()->findComponent<GfComPropertyWaveEnemy>(GFCOM_SLOT_PROPERTY);
    m_property->m_flags |= 0x4;
    m_asm = owner->getObj()->getComponent<GfComAsm>(GFCOM_SLOT_ANIM);
    if (!(m_property->m_flags & 0x2)) {
        // the first idle: the enemies start at different times
        m_property->m_flags |= 0x2;
        m_asm->setState("S_btidle", static_cast<AnimLayer>(0));
        float time;
        if (m_asm->getPlaybackTime("S_btidle", &time)) {
            int index = GfGameWaveBattle::sys()->fn_710054D630()->fn_7100556E20(owner->getObj()->m_handle);
            float start = time * s_idleStarts[index % 6] / 6.0f;
            m_asm->setLocalTime(start, static_cast<AnimLayer>(0));
        }
    } else if (m_asm->fn_710057C850("C_btidle", static_cast<AnimLayer>(0))) {
        m_asm->execCmd("C_btidle", static_cast<AnimLayer>(0));
    } else if (std::strcmp(m_asm->getStateName(static_cast<AnimLayer>(0)), "S_btidle") != 0) {
        m_asm->setState("S_btidle", static_cast<AnimLayer>(0));
    }
}

const char* EnemyStateIdle::getName() const {
    return "EnemyStateIdle";
}

void EnemyStateIdle::onEnter(void* owner, ai::State* prev) {
    fn_71005AEF60(static_cast<GfComBehaviorWaveEnemy*>(owner), prev);
}

void EnemyStateIdle::onLeave(void* owner, ai::State* next) {
    m_property->m_flags &= ~0x4u;
    m_asm = nullptr;
    m_property = nullptr;
}

void EnemyStateIdle::onStep(void* owner, const void* arg) {
    if (m_property->m_stepTimer.fn_71005C0010() || (m_property->m_flags & 0x2000)) {
        return;
    }
    if (m_property->m_flags & 0x80) {
        fn_71005AD930(7);
    } else if (m_property->m_flags & 0x10) {
        fn_71005AD930(3);
    } else if (m_property->fn_71005B8110()) {
        fn_71005AD930(2);
    } else if ((m_property->m_flags & 0x20000) && m_property->m_chrData->m_kind) {
        fn_71005AD930(6);
    }
}

}  // namespace gf
