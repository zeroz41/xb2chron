#ifndef UNIT_7100568D60_H
#define UNIT_7100568D60_H

namespace gf { class GF_OBJ_HANDLE; }
namespace mm { class Vec3; }
namespace mm { namespace mtl { template <typename T, unsigned long N> class FixedVector; } }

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

// What the mpAiData script class (unit_710074FFF0.cpp, the wave-battle twin of aiData) calls; each comment names
// the mpAiData method and the btl::Utility function aiData's same-named method calls there.
// getId (AI_GetCharacterAIID): the AI id of the handle's object
int fn_7100568D60(gf::GF_OBJ_HANDLE* handle);
// getTargetMeNum (AI_GetAimCharacterNum)
int fn_7100569020(gf::GF_OBJ_HANDLE* handle);
// getDiffHeightTarget (AI_GetVertDiff)
float fn_7100568EC0(gf::GF_OBJ_HANDLE* handle, gf::GF_OBJ_HANDLE* target);
// getTargetDirection / getDirectionTarget (AI_GetTargetDirection)
int fn_710056A4F0(gf::GF_OBJ_HANDLE* target, gf::GF_OBJ_HANDLE* handle);
// getTargetDirectionCount / getDirectionCount (AI_CheckCharacterNum)
int fn_710056A580(gf::GF_OBJ_HANDLE* handle, int num, int mode);
// getDistancePoint: the gimmick point by id (AI_GetGimmickPoint) or the handle's (AI_GetCharacterGimmickPoint),
// and the target's position (AI_GetObjectPosition)
bool fn_710056AAF0(mm::Vec3& point, int pointId);
bool fn_710056AAE0(gf::GF_OBJ_HANDLE* handle, mm::Vec3& point);
bool fn_7100568E40(gf::GF_OBJ_HANDLE* handle, mm::Vec3& pos);
// getAutoAttackState (AI_GetAutoAttackState)
int fn_710056A420(gf::GF_OBJ_HANDLE* handle);
// actionArts (AI_StartActionArts)
bool fn_7100569570(gf::GF_OBJ_HANDLE* handle, int arts, int arg);
// actionAngry (AI_SetAngry; the time is a float here)
bool fn_7100569660(gf::GF_OBJ_HANDLE* handle, float time);
// actionBladeSend (aiData has no such method)
bool fn_71005696F0(gf::GF_OBJ_HANDLE* handle);
// moveChaseTarget / moveChaseTargetById (AI_StartMoveTarget, without its target id)
bool fn_7100569990(gf::GF_OBJ_HANDLE* handle, float distance, float speed);
// moveDirectionTarget by direction 1..4 (AI_StartMoveFront / Left / Right / Back, without the target id)
bool fn_7100569A50(gf::GF_OBJ_HANDLE* handle, float distance, float time);
bool fn_7100569B30(gf::GF_OBJ_HANDLE* handle, float distance, float time);
bool fn_7100569C90(gf::GF_OBJ_HANDLE* handle, float distance, float time);
bool fn_7100569DF0(gf::GF_OBJ_HANDLE* handle, float distance, float time);
// moveStepBack (AI_StartMoveBackward)
bool fn_710056A0D0(gf::GF_OBJ_HANDLE* handle, float distance, float time);
// moveSatellite (AI_StartMoveSatellite)
bool fn_7100569ED0(gf::GF_OBJ_HANDLE* handle, bool mode, float distance);
// moveStop (AI_MoveStop)
bool fn_710056A190(gf::GF_OBJ_HANDLE* handle, bool flag);
// turnTarget (AI_TurnTarget)
void fn_7100569880(gf::GF_OBJ_HANDLE* handle);
// isArts (AI_IsEnableArts) / isDriverArts (AI_IsEnableArtsByID)
bool fn_710056A6C0(gf::GF_OBJ_HANDLE* handle, int arts, int arg);
bool fn_710056A8A0(gf::GF_OBJ_HANDLE* handle, int id, int arg);

// The helpers those call (no build names them).
// slot indices, one per watched slot (GfWaveBattleObjWatcher keeps 87; its callers zero the 87 bytes)
typedef mm::mtl::FixedVector<unsigned char, 87> SlotIndexList;
// btl::Utility::GetCharacterList's twin: the used slots of one side into list (mode 0 the other side's, 1 handle's
// own, 2 the party's; flags 0x2 skips the downed, 0x40 handle itself), returns how many
int fn_7100569120(SlotIndexList& list, gf::GF_OBJ_HANDLE* handle, int mode, unsigned int flags);
// whether handle's object is up (fn_710056A6C0 asks it of the target)
bool fn_710056A7C0(gf::GF_OBJ_HANDLE* handle);

#endif
