// Switch 2 only: the base of the wave battle player's states (PlayerStateBase; see its header). No symbol, RTTI or
// donor names the class or this unit.
#include "classes/gf/unit_71005B1670.h"

namespace gf {

PlayerStateBase::PlayerStateBase() {}

PlayerStateBase::~PlayerStateBase() {}

void PlayerStateBase::fn_71005B16B0(unsigned int id) {
    m_reqState = id;
}

}  // namespace gf
