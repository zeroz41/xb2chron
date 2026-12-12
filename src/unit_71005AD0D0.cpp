// Switch 2 only (Mercenaries Plus): a wave battle enemy's attack end state (EnemyStateAttackEnd; see its header)
#include "gf/FileStaticVec3.h"  // Switch 2: this unit constructs the FileStaticVec3 constants (its static initializer)
#include "classes/gf/unit_71005AD0D0.h"
#include "classes/gf/unit_71005B6980.h"
#include "classes/gf/GfComAsm.h"
#include "classes/gf/GfComSlot.h"
#include "classes/gf/GfObj.h"
#include "mm/mtl/FixStr.h"

namespace gf {

EnemyStateAttackEnd::EnemyStateAttackEnd() : m_asm(nullptr), m_property(nullptr) {}

EnemyStateAttackEnd::~EnemyStateAttackEnd() {}

void EnemyStateAttackEnd::fn_71005AD150(GfComponent* owner, ai::State* prev) {
    m_property = owner->getObj()->findComponent<GfComPropertyWaveEnemy>(GFCOM_SLOT_PROPERTY);
    m_property->m_reservedA = 0;
    m_asm = owner->getObj()->getComponent<GfComAsm>(GFCOM_SLOT_ANIM);
    mm::mtl::FixStr<32> anim;
    anim.format("C_arts_%02d_02", m_property->m_actIndex);
    m_asm->execCmd(anim.m_str, static_cast<AnimLayer>(0));
}

const char* EnemyStateAttackEnd::getName() const {
    return "EnemyStateAttackEnd";
}

void EnemyStateAttackEnd::onEnter(void* owner, ai::State* prev) {
    fn_71005AD150(static_cast<GfComponent*>(owner), prev);
}

void EnemyStateAttackEnd::onLeave(void* owner, ai::State* next) {
    m_property->m_flags &= ~0x8u;
    m_property->m_flags |= 0x4;
    m_asm = nullptr;
    m_property = nullptr;
}

void EnemyStateAttackEnd::onStep(void* owner, const void* arg) {
    if (!m_property->m_stepTimer.fn_71005C0010() && !(m_property->m_flags & 0x2000) &&
        m_asm->isEnd(static_cast<AnimLayer>(0))) {
        fn_71005AD930(1);
    }
}

}  // namespace gf
