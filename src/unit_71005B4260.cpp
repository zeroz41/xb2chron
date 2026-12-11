// Switch 2 only: wave battle player states (PlayerStateSpecialArts, and PlayerStateSpecialArtsAttack, not written;
// see their header). Their getName strings name the classes; no symbol, RTTI or donor names this unit.
#include "gf/FileStaticVec3.h"  // Switch 2: this unit constructs its two constants (its only static initializer)
#include "classes/gf/unit_71005B4260.h"
#include "classes/gf/unit_71005A7230.h"
#include "classes/gf/unit_71005BA290.h"
#include "classes/gf/GfComAsm.h"
#include "classes/gf/GfComSlot.h"
#include "classes/gf/GfObj.h"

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

}  // namespace gf
