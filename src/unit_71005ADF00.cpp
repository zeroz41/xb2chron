// Switch 2 only (Mercenaries Plus): a wave battle enemy blade's send state (EnemyStateBladeSend; see its header)
#include "gf/FileStaticVec3.h"  // Switch 2: this unit constructs its two constants (its only static initializer)
#include "classes/gf/unit_71005ADF00.h"
#include "classes/gf/unit_71005B6980.h"
#include "classes/gf/GfComAsm.h"
#include "classes/gf/GfComSlot.h"
#include "classes/gf/GfComponent.h"
#include "classes/gf/GfObj.h"

namespace gf {

EnemyStateBladeSend::EnemyStateBladeSend() : m_asm(nullptr), m_property(nullptr) {}

EnemyStateBladeSend::~EnemyStateBladeSend() {}

const char* EnemyStateBladeSend::getName() const {
    return "EnemyStateBladeSend";
}

void EnemyStateBladeSend::onEnter(void* owner, ai::State* prev) {
    GfComponent* component = static_cast<GfComponent*>(owner);
    m_property = component->getObj()->findComponent<GfComPropertyWaveEnemy>(GFCOM_SLOT_PROPERTY);
    m_property->m_flags &= ~0x20000u;
    m_property->fn_71005B93C0();
    m_asm = component->getObj()->findComponent<GfComAsm>(GFCOM_SLOT_ANIM);
    m_asm->execCmd("C_send", static_cast<AnimLayer>(0));
}

void EnemyStateBladeSend::onLeave(void* owner, ai::State* next) {
    m_asm = nullptr;
    m_property->m_flags &= ~0x20000u;
    m_property = nullptr;
}

void EnemyStateBladeSend::onStep(void* owner, const void* arg) {
    if (!m_property->m_stepTimer.fn_71005C0010() && !(m_property->m_flags & 0x2000) && m_property->fn_71005B8110()) {
        fn_71005AD930(2);
    }
}

}  // namespace gf
