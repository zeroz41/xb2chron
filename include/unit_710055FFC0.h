#ifndef UNIT_710055FFC0_H
#define UNIT_710055FFC0_H

namespace gf { class GfMenuBladeList; }
namespace gf { class GF_OBJ_HANDLE; }

// Switch 2 code with no symbols and no class known yet (unit_710055FFC0); placeholders GfMenuMissionAdapter's
// display callbacks call (whether they are free functions or static members is not known).
namespace gf {
// MP_MissionList's "Difficulty" of the row into *difficulty; true
bool fn_7100562200(unsigned int row, GfMenuBladeList* bladeList, unsigned int* difficulty);
// a rate (percent) and a message id for the row and the blades
bool fn_71005633C0(unsigned int row, GfMenuBladeList* bladeList, float* rate, unsigned int* message);
float fn_7100563C00();  // MP_Common_Reward's "Value" of row 18
// whether the gimmick bound to gmkHandle (gmk::getBindedGmkInst; false for the invalid handle -1 or no gimmick) lists
// id: it reads the gimmick's BDAT row "RSC_ID" (0x34C bytes; unit_71005B9C90's fn_71005B9F00 and three
// functions of unit_71005AAD80's range call it)
bool fn_71005608B0(GF_OBJ_HANDLE* gmkHandle, unsigned int id);
}  // namespace gf

#endif
