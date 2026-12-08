#ifndef CLASSES_GF_UNIT_710054C580_H
#define CLASSES_GF_UNIT_710054C580_H

#include "classes/mm/mtl/PtrSingleton.h"

namespace fw { class Message; }
namespace gf { class GfSetupParam; }
namespace gf { class GfWaveBattleMoverCtrl; }
namespace gf { class GfWaveBattleAiList; }

namespace gf {
// Switch 2 only: two functions of unit_710054C580 for an unnamed class (table 0x7100E3C988, 0xB0 bytes, instance at
// lbl_7101070C48) that runs an ai::Fsm with states StateWaitFadeIn, StateStartWave, StateExecBattle, StateResultWin,
// StateResultLose and StateDestroy. No symbol, RTTI or donor names the class, so these stay free placeholders.
// fn_710054C580 builds the instance (operator new(0xB0), constructor fn_710054C5F0) like the other GfGame* builds;
// fn_710054C5D0 destroys it through its virtual destructor.
void fn_710054C580(const GfSetupParam& param);
void fn_710054C5D0();

// The class itself (vtable lbl_7100E3C988, 0xB0 bytes, its ai::Fsm at 0x8, instance in PtrSingleton::sys()'s
// s_instance at lbl_7101070C48). GfGameManager's getControlMover family hands the control to its mover while one of
// its three state tests holds. The name is not the original's (the states start, run and end waves of a battle).
class GfGameWaveBattle : public ::mm::mtl::PtrSingleton< ::gf::GfGameWaveBattle> {
public:
    virtual ~GfGameWaveBattle();  // slot 0: fn_710054CA70
    // whether the fsm's current state id (+0x8 of the state at fsm+0x8) is not 0
    bool fn_710054D360();
    // whether the fsm's current state id is in [4, 14)
    bool fn_710054D3A0();
    // bit 2 / bit 4 of the flag byte at 0x78
    bool fn_710054D2E0();
    bool fn_710054D310();
    // the mover control object at 0x98
    GfWaveBattleMoverCtrl* fn_710054D6A0();
    // the object at +0x8 of the one at 0xA0 (the mplus_ai plugin's aiSize counts its entries)
    GfWaveBattleAiList* fn_710054D600();
    // passes the message to the object at 0x90 (its slot 3, recieveMessage(itself, msg)); the Mercenaries Plus
    // mapjump commands send MsgGameWaveBattle through it
    void fn_710054CBC0(fw::Message& msg);
    // stores the flag byte at 0xAC; GfPlayComStartMercenariesPlus sets it while it lives
    void fn_710054D5F0(bool flag);
};
}  // namespace gf

#endif
