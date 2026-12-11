#ifndef UNIT_7100568D60_H
#define UNIT_7100568D60_H

namespace gf { class GF_OBJ_HANDLE; }

// Switch 2 only: unit_7100568D60 answers the mplus_ai script plugin (unit_7100765860.cpp), the wave-battle twin of
// btl_ai, from PtrSingleton<gf::GfGameWaveBattle>'s objects. No symbol or donor names these functions; each comment
// names the mplus_ai entry that calls it (and the btl::Utility function its btl_ai twin calls).
// isValidId (btl::Utility::AI_IsValidID)
bool fn_7100568DF0(int id);
// getEnemyAttackType
unsigned char fn_710056AB00(int id);
// havePlayersWithLowHitPoint
bool fn_710056AB80(float rate);
// isFeverTime
bool fn_710056AC90();
// isTankUsingRoleArts
bool fn_710056ACC0();
// the handle of the member `id` (-1 without one): getHpRateById, getLevelById and isAngryById pass it on
// (btl::Utility::AI_GetCharacterHandle)
gf::GF_OBJ_HANDLE* fn_7100568DA0(int id);
// getHpRateById (btl::Utility::AI_GetHpPercent)
float fn_7100569450(gf::GF_OBJ_HANDLE* handle);
// getLevelById
int fn_71005694E0(gf::GF_OBJ_HANDLE* handle);
// isAngryById
bool fn_71005695F0(gf::GF_OBJ_HANDLE* handle);
// getUsingArtsEnemyNum
int fn_7100569780();
// the id of the member the handle's AI targets, -1 without one (GfWaveBattleAiData::getHandleTarget passes it to
// fn_7100568DA0, as ai::AiData's passes btl::Utility::AI_GetTargetCharacterID's to AI_GetCharacterHandle)
int fn_7100568E50(gf::GF_OBJ_HANDLE* handle);
// whether the handle's object is in that state (GfWaveBattleAiData::update asks 5 where ai::AiData::update asks
// btl::Utility::AI_CheckState for 1)
bool fn_710056A270(gf::GF_OBJ_HANDLE* handle, int state, int arg);
// getBattleEnemyNum (btl::Utility::AI_GetEnemyNum)
int fn_7100568F40();

#endif
