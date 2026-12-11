#ifndef CLASSES_GF_UNIT_71005B1670_H
#define CLASSES_GF_UNIT_71005B1670_H

#include "classes/gf/GfStateBase.h"

namespace gf {
// Switch 2 only (Mercenaries Plus): the base of the wave battle player's states (PlayerStateBattle, ...; their
// getName answers the class name), which the wave player behavior (GfComBehaviorWavePlayer) registers with its
// ai::Hfsm. Its table lbl_7100E3F3B8 adds slot 8 to GfStateBase's; its constructor and destructor are out of line
// (unit_71005B1670), each state's destructor tail-calls the base one. No symbol, RTTI or donor names it (the name is
// not the original's).
class PlayerStateBase : public ::gf::GfStateBase {
public:
    PlayerStateBase();               // fn_71005B1670
    virtual ~PlayerStateBase();      // slot 0: fn_71005B1690 (empty)
    // slot 8: asks the state machine for state id after this step (stores m_reqState; the states call it through
    // the table with their next state)
    virtual void fn_71005B16B0(unsigned int id);
};
}  // namespace gf

#endif
