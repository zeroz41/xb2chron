#ifndef UNIT_710055FFC0_H
#define UNIT_710055FFC0_H

namespace gf { class GfMenuBladeList; }
namespace gf { class GF_OBJ_HANDLE; }
namespace gf { class GfComPropertyWaveEnemy; }
namespace mm { class Vec3; class Mat44; }
namespace gf { class GfObj; }
namespace gf { struct GfRequestBladeData; }
namespace fw { class EffectPack; }
namespace fw { class Transform; }
#include "mm/mtl/FixedVector.h"
#include "classes/gf/unit_710056B020.h"
#include "mm/mtl/StlAllocator.h"
#include <vector>

namespace gf {
// Switch 2 only (Mercenaries Plus): 0x18 bytes, one per blade of a mission's blade list (fn_7100562580 fills them
// with the zeros after m_power, sorted): the blade, its list index, its role and its power, and what the mission
// rate and blade selection functions of unit_710055FFC0 mark on it. No symbol, RTTI or donor names it (the struct
// and field names are not the original's).
struct MissionBladeEntry {
    unsigned int m_blade;  // 0x0
    unsigned int m_index;  // 0x4: its index in the blade list
    int m_role;            // 0x8: GfDataBlade::getRole (1..3; the index lists are kept per role)
    float m_power;         // 0xC: from its normal attack damage, role and trust rank (MP_Common "Value" rows)
    bool m_selected;       // 0x10: in a role list (fn_71005643E0 clears it when it takes it out)
    bool m_combo;          // 0x11: one of a blade combination row whose blades are all listed (fn_7100565CE0)
    bool m_attrPair;       // 0x12: another listed blade has an attribute of its pair (fn_7100563860)
    bool m_missionSkill;   // 0x13: has one of the mission's field skills (fn_7100565AC0)
    bool m_blocked;        // 0x14: set for every Hana blade when a Hana blade joins a list (fn_71005640A0), cleared
                           // when one leaves it (fn_71005643E0)
};
typedef std::vector<MissionBladeEntry, mm::mtl::StlAllocator<MissionBladeEntry> > MissionBladeEntries;
// the indices (into a MissionBladeEntries) of the blades of one role
typedef std::vector<unsigned int, mm::mtl::StlAllocator<unsigned int> > MissionBladeIndices;
}  // namespace gf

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
// fills out with the blades of bladeList (blade 0 and common blades left out) that fn_71005628A0 picks for
// MP_MissionList row, role 2 first, then role 1, then role 3; false when none is picked (GfMenuObjMnu308
// MercenaryPlusForm::UnitListener passes its m_pairList and m_unitBlades)
bool fn_7100562260(unsigned int row, GfMenuBladeList* bladeList, GfMenuBladeList* out);
// one MissionBladeEntry per blade of bladeList (power = the mean of its normal attack's min and max damage over its
// role's MP_Common_Difficulty "Value" (rows 14, 13, 15), plus its trust rank times "Value" 16, plus "Value" 17),
// sorted by power, strongest first; false for an empty list
bool fn_7100562580(const GfMenuBladeList* bladeList, MissionBladeEntries& entries);
// picks the blades of entries for MP_MissionList row into the three role lists (2, 1, 3): Hana blades dropped unless
// a Hana mercenary team (1005..1007) is active, at most six, each role filled, then rated (fn_7100563860) and
// improved (not written; the last parameter's meaning is not known)
bool fn_71005628A0(unsigned int row, MissionBladeEntries& entries, MissionBladeIndices& role2,
                   MissionBladeIndices& role1, MissionBladeIndices& role3, GfMenuBladeList* bladeList, bool flag);
// a rate (percent) and a message id for the row and the blades
bool fn_71005633C0(unsigned int row, GfMenuBladeList* bladeList, float* rate, unsigned int* message);
float fn_7100563C00();  // MP_Common_Difficulty's "Value" of row 18 (a float; table 504)
// whether the movers fulfil the blade conditions of MP_MissionList row (its "MerMissionID" mission): false when
// the mission's flag is 0 or one of its three conditions (GfDataMercenaries::fn_71002A15F0) counts fewer movers
// (fn_7100563D80) than it needs; the wave version of GfMenuObjUtil::checkMissionCond (GfWaveBattleParty's
// fn_7100556A60 calls it with GfWaveBattleMoverCtrl::fn_710056B7F0)
bool fn_7100563C40(unsigned int row, const GfWaveBattleMoverCtrl::Settings* settings);
// how many of the six movers (DataParamAcc of type 4 of the blade ids; 0 = none) fulfil data: weapon kind (type 1),
// blade power (2), race (3), gender (4), arts and its level (5), field skill and its level (6), attribute (7); the
// wave version of GfMenuObjUtil::getMissionCondBladeCount
unsigned int fn_7100563D80(const GfRequestBladeData& data, const GfWaveBattleMoverCtrl::Settings* settings);
// puts entries[index] into role's list (role2 for 2, role1 for 1, role3 otherwise) and selects it (a Hana blade blocks
// every Hana blade); with mark and two or more blades listed, marks their mission skills (fn_7100565AC0), attribute
// pairs and blade combination (fn_7100565CE0) (the parameter names are not the original's)
void fn_71005640A0(unsigned int row, MissionBladeEntries& entries, MissionBladeIndices& role2,
                   MissionBladeIndices& role1, MissionBladeIndices& role3, int role, unsigned int index,
                   bool mark);
// takes the last blade of role's list (role2 for 2, role1 for 1, role3 otherwise) that has no bonus mark (combo,
// attribute pair, mission skill) out of it and unselects it (a Hana blade unblocks every Hana blade); false when
// there is none (not written: 48 words, loop induction form, lane q5c wip)
bool fn_71005643E0(MissionBladeEntries& entries, MissionBladeIndices& role2, MissionBladeIndices& role1,
                   MissionBladeIndices& role3, int role);
// swaps entries[index] in: takes the last blade of role's list (role2 for 2, role1 for 1, role3 otherwise) without
// a bonus mark (combo, attribute pair, mission skill) out of it and puts entries[index]'s m_index into the list of
// its role; true when the success rate (fn_7100563860) then ranks rank or better (1 best .. 5, MP_Common_Difficulty
// "Value" 1..4); false when no blade can leave (the parameter names are not the original's)
bool fn_7100564520(unsigned int row, MissionBladeEntries& entries, MissionBladeIndices& role2,
                   MissionBladeIndices& role1, MissionBladeIndices& role3, int role, unsigned int index,
                   unsigned int rank);
// unless a blade of list has a mission skill mark: the first unselected, unblocked blade with one of MP_MissionList
// row's field skills (fn_7100566080) takes the place of a blade of its role without a bonus mark (fn_71005643E0;
// list's combo and attribute pair marks are cleared first) and is added with marks (fn_71005640A0); true when one
// was (the parameter names are not the original's)
bool fn_7100564840(unsigned int row, MissionBladeEntries& entries, const MissionBladeIndices& list,
                   MissionBladeIndices& role2, MissionBladeIndices& role1, MissionBladeIndices& role3);
// the success rate (percent) of MP_MissionList row with the blades of the three role lists into *rate: their powers
// sum, times MP_Common_Difficulty "Value" 11 when two of them have paired attributes and "Value" 12 when they make a
// blade combination (fn_7100565AC0 marks their mission skills), over six times the row's "DifficultyReference";
// false (rate untouched) without blades (not written: 15 words of register choice, lane q5c wip)
bool fn_7100563860(unsigned int row, MissionBladeEntries& entries, const MissionBladeIndices& role2,
                   const MissionBladeIndices& role1, const MissionBladeIndices& role3, float* rate);
// marks the listed blades that have one of MP_MissionList row's field skills (fn_7100566080), unless one is
// marked already
void fn_7100565AC0(unsigned int row, MissionBladeEntries& entries, const MissionBladeIndices& list);
// marks the listed blades that make up a whole blade combination row (Blade1ID..Blade3ID), unless one is marked
// already (not written)
void fn_7100565CE0(MissionBladeEntries& entries, const MissionBladeIndices& list);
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
