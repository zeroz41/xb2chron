// Switch 2 only (Mercenaries Plus): a wave battle enemy's down state (EnemyStateDown; see its header)
#include "gf/FileStaticVec3.h"  // Switch 2: this unit constructs its two constants (its only static initializer)
#include "classes/gf/unit_71005AEB50.h"
#include "classes/gf/GfComBehaviorWaveEnemy.h"
#include "classes/gf/unit_71005B6980.h"
#include "classes/gf/GfComAsm.h"
#include "classes/gf/GfComSlot.h"
#include "classes/gf/GfObj.h"
#include "fw/UpdateInfo.h"

namespace gf {

EnemyStateDown::EnemyStateDown() : m_asm(nullptr), m_property(nullptr), m_step(0) {}

EnemyStateDown::~EnemyStateDown() {}

void EnemyStateDown::fn_71005AEBD0(GfComBehaviorWaveEnemy* owner, ai::State* prev) {
    m_property = owner->getObj()->findComponent<GfComPropertyWaveEnemy>(GFCOM_SLOT_PROPERTY);
    m_property->m_flags &= ~0x4u;
    m_property->m_flags |= 0x100;
    m_property->m_flags &= ~0x200u;
    m_asm = owner->getObj()->getComponent<GfComAsm>(GFCOM_SLOT_ANIM);
    if (prev != nullptr && prev->m_stateID == 9) {
        if (!m_asm->fn_710057C850("C_downpose", static_cast<AnimLayer>(0))) {
            m_asm->setState("S_bounce", static_cast<AnimLayer>(0));
        }
        m_step = 2;
    } else {
        m_asm->execCmd("C_down_00", static_cast<AnimLayer>(0));
        m_step = 0;
    }
}

void EnemyStateDown::fn_71005AED10(GfComBehaviorWaveEnemy* owner, const fw::UpdateInfo& info) {
    if (m_property->m_stepTimer.fn_71005C0010() || (m_property->m_flags & 0x2000)) {
        return;
    }
    switch (m_step) {
    case 0:
        if (m_asm->isEnd(static_cast<AnimLayer>(0)) && m_asm->execCmd("C_down_01", static_cast<AnimLayer>(0))) {
            m_step++;
        }
        break;
    case 1:
        if (m_asm->isEnd(static_cast<AnimLayer>(0)) && m_asm->execCmd("C_bounce", static_cast<AnimLayer>(0))) {
            m_step++;
        }
        break;
    case 2:
        if (m_asm->isEnd(static_cast<AnimLayer>(0)) && m_asm->execCmd("C_downpose", static_cast<AnimLayer>(0))) {
            m_step++;
        }
        break;
    case 3:
        // the rise once the trunk is whole again
        if (!m_property->m_trunk.m_broken && m_asm->execCmd("C_rise", static_cast<AnimLayer>(0))) {
            m_step++;
        }
        break;
    case 4:
        if (m_asm->isEnd(static_cast<AnimLayer>(0))) {
            fn_71005AD930(1);
        }
        break;
    }
}

const char* EnemyStateDown::getName() const {
    return "EnemyStateDown";
}

void EnemyStateDown::onEnter(void* owner, ai::State* prev) {
    fn_71005AEBD0(static_cast<GfComBehaviorWaveEnemy*>(owner), prev);
}

void EnemyStateDown::onLeave(void* owner, ai::State* next) {
    m_property->m_flags |= 0x4;
    m_property->m_flags &= ~0x100u;
    // bit 0x200 back to what bit 0x400 keeps
    m_property->m_flags = (m_property->m_flags & ~0x200u) | (((m_property->m_flags >> 10) & 1) << 9);
    m_asm = nullptr;
    m_property = nullptr;
}

void EnemyStateDown::onStep(void* owner, const void* arg) {
    fn_71005AED10(static_cast<GfComBehaviorWaveEnemy*>(owner), *static_cast<const fw::UpdateInfo*>(arg));
}

}  // namespace gf
