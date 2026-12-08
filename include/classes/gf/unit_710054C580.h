#ifndef CLASSES_GF_UNIT_710054C580_H
#define CLASSES_GF_UNIT_710054C580_H

namespace gf { class GfSetupParam; }

namespace gf {
// Switch 2 only: two functions of unit_710054C580 for an unnamed class (table 0x7100E3C988, 0xB0 bytes, instance at
// lbl_7101070C48) that runs an ai::Fsm with states StateWaitFadeIn, StateStartWave, StateExecBattle, StateResultWin,
// StateResultLose and StateDestroy. No symbol, RTTI or donor names the class, so these stay free placeholders.
// fn_710054C580 builds the instance (operator new(0xB0), constructor fn_710054C5F0) like the other GfGame* builds;
// fn_710054C5D0 destroys it through its virtual destructor.
void fn_710054C580(const GfSetupParam& param);
void fn_710054C5D0();
}  // namespace gf

#endif
