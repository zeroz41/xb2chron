// Switch 2 only (Mercenaries Plus): a wave battle enemy's damage state (EnemyStateDamage; see its header)
#include "gf/FileStaticVec3.h"  // Switch 2: this unit constructs its two constants (its only static initializer)
#include "classes/gf/unit_71005AE100.h"
#include "classes/gf/unit_71005B6980.h"
#include "classes/gf/GfComAsm.h"
#include "classes/gf/GfComSlot.h"
#include "classes/gf/GfComponent.h"
#include "classes/gf/GfObj.h"

namespace gf {

EnemyStateDamage::EnemyStateDamage() : m_asm(nullptr), m_property(nullptr) {}

EnemyStateDamage::~EnemyStateDamage() {}

const char* EnemyStateDamage::getName() const {
    return "EnemyStateDamage";
}

void EnemyStateDamage::onEnter(void* owner, ai::State* prev) {
    GfComponent* component = static_cast<GfComponent*>(owner);
    m_property = component->getObj()->findComponent<GfComPropertyWaveEnemy>(GFCOM_SLOT_PROPERTY);
    m_property->m_flags |= 0x4;
    m_asm = component->getObj()->findComponent<GfComAsm>(GFCOM_SLOT_ANIM);
    m_asm->execCmd("C_damage", static_cast<AnimLayer>(0));
}

void EnemyStateDamage::onLeave(void* owner, ai::State* next) {
    m_property->m_flags &= ~0x4u;
    m_property = nullptr;
    m_asm = nullptr;
}

void EnemyStateDamage::onStep(void* owner, const void* arg) {
    if (!m_property->m_stepTimer.fn_71005C0010() && !(m_property->m_flags & 0x2000) &&
        m_asm->isEnd(static_cast<AnimLayer>(0))) {
        fn_71005AD930(1);
    }
}

}  // namespace gf
