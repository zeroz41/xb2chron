// Switch 2 only (Mercenaries Plus): a wave battle enemy's death state (EnemyStateDead; see its header)
#include "gf/FileStaticVec3.h"  // Switch 2: this unit constructs its two constants (its only static initializer)
#include <cstring>
#include "classes/gf/unit_71005AE310.h"
#include "classes/gf/GfComBehaviorWaveEnemy.h"
#include "classes/gf/unit_71005B6980.h"
#include "classes/gf/GfComAsm.h"
#include "classes/gf/GfComSlot.h"
#include "classes/gf/GfObj.h"

namespace gf {

EnemyStateDead::EnemyStateDead() : m_asm(nullptr), m_property(nullptr) {}

EnemyStateDead::~EnemyStateDead() {}

void EnemyStateDead::fn_71005AE390(GfComBehaviorWaveEnemy* owner, ai::State* prev) {
    owner->fn_71005A4590();
    m_property = owner->getObj()->findComponent<GfComPropertyWaveEnemy>(GFCOM_SLOT_PROPERTY);
    m_property->m_flags &= ~0x200u;
    m_property->fn_71005B9380();
    m_property->fn_71005B9470();
    m_asm = owner->getObj()->getComponent<GfComAsm>(GFCOM_SLOT_ANIM);
    if (m_asm->fn_710057C850("C_dead", static_cast<AnimLayer>(0))) {
        m_asm->execCmd("C_dead", static_cast<AnimLayer>(0));
    } else if (std::strcmp(m_asm->getStateName(static_cast<AnimLayer>(0)), "S_dead") != 0) {
        m_asm->setState("S_dead", static_cast<AnimLayer>(0));
    }
}

const char* EnemyStateDead::getName() const {
    return "EnemyStateDead";
}

void EnemyStateDead::onEnter(void* owner, ai::State* prev) {
    fn_71005AE390(static_cast<GfComBehaviorWaveEnemy*>(owner), prev);
}

void EnemyStateDead::onLeave(void* owner, ai::State* next) {
    fn_71005AE4E0(static_cast<GfComBehaviorWaveEnemy*>(owner), next);
}

void EnemyStateDead::onStep(void* owner, const void* arg) {
    if (m_asm->isEnd(static_cast<AnimLayer>(0))) {
        fn_71005AD930(11);
    }
}

}  // namespace gf
