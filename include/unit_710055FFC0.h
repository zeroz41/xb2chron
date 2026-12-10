#ifndef UNIT_710055FFC0_H
#define UNIT_710055FFC0_H

namespace gf { class GfMenuBladeList; }

// Switch 2 code with no symbols and no class known yet (unit_710055FFC0); placeholders GfMenuMissionAdapter's
// display callbacks call (whether they are free functions or static members is not known).
namespace gf {
// MP_MissionList's "Difficulty" of the row into *difficulty; true
bool fn_7100562200(unsigned int row, GfMenuBladeList* bladeList, unsigned int* difficulty);
// a rate (percent) and a message id for the row and the blades
bool fn_71005633C0(unsigned int row, GfMenuBladeList* bladeList, float* rate, unsigned int* message);
float fn_7100563C00();  // MP_Common_Reward's "Value" of row 18
}  // namespace gf

#endif
