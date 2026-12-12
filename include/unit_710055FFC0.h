#ifndef UNIT_710055FFC0_H
#define UNIT_710055FFC0_H

namespace gf { class GfMenuBladeList; }
namespace gf { class GF_OBJ_HANDLE; }
namespace gf { class GfComPropertyWaveEnemy; }
namespace mm { class Vec3; class Mat44; }
namespace gf { class GfObj; }
namespace fw { class EffectPack; }
namespace fw { class Transform; }
#include "mm/mtl/FixedVector.h"

// Switch 2 code with no symbols and no class known yet (unit_710055FFC0); placeholders GfMenuMissionAdapter's
// display callbacks call (whether they are free functions or static members is not known).
namespace gf {
// sets the weather of the map mapJump leads to (GfDataMap::getMapID) to mission's MP_MissionList "Weather" plus 1 (5
// from 4 on), its time to 0 and length to 100, when the map has a weather record: the wave version of
// GfArenaUtil::setupBattleMapWeather (GfWaveBattleParty::fn_7100556B20 calls it)
void fn_710055FFC0(unsigned int mission, unsigned int mapJump);
// 1 - value / limit while value is under limit (MP_Common "Value" row 24 / 100), else 0
float fn_7100560600(float value);
// 10..17 for level 1..8, else 0
int fn_7100560680(unsigned char level);
// 1..8 by side (0, 1), kind (1, 2) and alt; 0 for others
int fn_71005606A0(unsigned char kind, unsigned char side, bool alt);
// 1 for id 60000, 2 for 60001, fn_7100560680(level) for 60003, else id itself
unsigned int fn_7100560710(unsigned int id, unsigned char level);
// the BTL_SE row whose "PackName" is packName; 0 for none (or no name)
int fn_7100560760(const char* packName);
// gathers obj's effect caster's effect packs into packs: its weapon ones (getWeaponEffectPack(id, flag)) for kind 1,
// its own (getEffectPack) for kind 0; always false
bool fn_7100560810(mm::mtl::FixedVector<fw::EffectPack*, 8>& packs, GfObj* obj, int kind, int id,
                   unsigned char flag);
// the level of field skill skill among gimmick's three (DataParamAcc of type 4), -1 (0xFFFF) when it has not that skill
// (a short: fn_71005608B0 compares it signed)
short fn_7100560C00(unsigned int gimmick, unsigned short skill);
// MP_MissionList's "Difficulty" of the row into *difficulty; true
bool fn_7100562200(unsigned int row, GfMenuBladeList* bladeList, unsigned int* difficulty);
// a rate (percent) and a message id for the row and the blades
bool fn_71005633C0(unsigned int row, GfMenuBladeList* bladeList, float* rate, unsigned int* message);
float fn_7100563C00();  // MP_Common_Difficulty's "Value" of row 18 (a float; table 504)
// whether the gimmick bound to gmkHandle (gmk::getBindedGmkInst; false for the invalid handle -1 or no gimmick) lists
// id: it reads the gimmick's BDAT row "RSC_ID" (0x34C bytes; unit_71005B9C90's fn_71005B9F00 and three
// functions of unit_71005AAD80's range call it)
bool fn_71005608B0(GF_OBJ_HANDLE* gmkHandle, unsigned int id);
// where the enemy's effect caster places "EFP_SYS_100": its EFP matrix's translation in the frame of the bone the
// EFP data names; false (out untouched) without an effect caster, that EFP data or that bone
// (GfComPropertyWaveEnemy::fn_71005B7FE0 puts the kizuna line's end there)
bool fn_7100561180(GfComPropertyWaveEnemy* enemy, mm::Vec3& out);
// the effect point "EFP_ATK_%03d" (kind 0: of the object itself), "EFP_MZL_%03d" (1) or "EFP_WPN_%03d" (2: of the
// object's weapon, GfMountManager::getGfWeapon's first or, for index over 100, second handle) of index: its transform
// into point and the object's matrix (GfObjAcc::fn_71006010E0) into objMatrix; false without such an effect point
// (fn_710063AAF0 and fn_710063B470 call it)
bool fn_7100561340(GF_OBJ_HANDLE* handle, unsigned int kind, int index, mm::Mat44& point, mm::Mat44& objMatrix);
// the character-sphere check of a box (unwritten, 0x514 bytes, NEON): extent's length is the sphere's radius, offset
// turned by frame's rotation and added to its position the sphere's centre (fw::ColiCheck::testSphereChara with a
// ColiCheckConfig of mask); dir's x or z must be non-zero; true with out set when a hit lies inside the box (the
// parameter names are not the original's; GfComPropertyWaveEnemy::fn_71005B7E10's frame, fn_71005B89E0's and
// fn_71005B8A00's vectors from fn_71005A5470)
bool fn_7100561760(const fw::Transform& frame, const mm::Vec3& extent, const mm::Vec3& offset, const mm::Vec3& dir,
                   unsigned int mask, mm::Vec3& out);
// fn_7100561760 with masks 0x10000 and 0x20000 (fn_71005A5470 and fn_71005A5A80 call the first)
bool fn_7100561740(const fw::Transform& frame, const mm::Vec3& extent, const mm::Vec3& offset, const mm::Vec3& dir,
                   mm::Vec3& out);
bool fn_7100561C80(const fw::Transform& frame, const mm::Vec3& extent, const mm::Vec3& offset, const mm::Vec3& dir,
                   mm::Vec3& out);
// places effect (cleared when EffectManager no longer has it) on the enemy: at bone (the enemy's position raised by
// its chara data's m_effectHeight when there is no such bone; the position itself without a bone), moved by offset
// and turned by rotate (angles) in the bone's frame when given, scaled by scale (the chara data's m_effectScale when
// not positive)
void fn_7100561C90(float scale, unsigned int* effect, GfComPropertyWaveEnemy* enemy, const char* bone,
                   const mm::Vec3* offset, const mm::Vec3* rotate);
}  // namespace gf

#endif
