#include "classes/gf/GfBdatMP.h"
#include "plugin/Bdat.h"
#include "classes/gf/GfAllocator.h"
#include "classes/gf/GfDataBdat.h"

namespace gf {
// the MP_ tables' column handles bdatRefresh looks up (the names are not the original's: table + column string)
static unsigned char* s_memberMPMovementBladeMoveAccel;  // lbl_7100F2BB78, MP_Movement "BladeMoveAccel"
static unsigned char* s_memberMPMovementBladeMoveBrake;  // lbl_7100F2BB80, MP_Movement "BladeMoveBrake"
static unsigned char* s_memberMPMovementBladeMoveSpeedMin;  // lbl_7100F2BB88, MP_Movement "BladeMoveSpeedMin"
static unsigned char* s_memberMPMovementBladeMoveSpeedMaxRev;  // lbl_7100F2BB90, MP_Movement "BladeMoveSpeedMaxRev"
static unsigned char* s_memberMPMovementBladeAngularSpeedMin;  // lbl_7100F2BB98, MP_Movement "BladeAngularSpeedMin"
static unsigned char* s_memberMPMovementBladeAngularSpeedMax;  // lbl_7100F2BBA0, MP_Movement "BladeAngularSpeedMax"
static unsigned char* s_memberMPMovementEnemyMoveAccel;  // lbl_7100F2BBA8, MP_Movement "EnemyMoveAccel"
static unsigned char* s_memberMPMovementEnemyMoveBrake;  // lbl_7100F2BBB0, MP_Movement "EnemyMoveBrake"
static unsigned char* s_memberMPMovementEnemyMoveSpeedMin;  // lbl_7100F2BBB8, MP_Movement "EnemyMoveSpeedMin"
static unsigned char* s_memberMPMovementEnemyMoveSpeedMaxRev;  // lbl_7100F2BBC0, MP_Movement "EnemyMoveSpeedMaxRev"
static unsigned char* s_memberMPMovementEnemyAngularSpeedMin;  // lbl_7100F2BBC8, MP_Movement "EnemyAngularSpeedMin"
static unsigned char* s_memberMPMovementEnemyAngularSpeedMax;  // lbl_7100F2BBD0, MP_Movement "EnemyAngularSpeedMax"
static unsigned char* s_memberMPFormationOffsetBladePosX;  // lbl_7100F2BBD8, MP_Formation "OffsetBladePosX"
static unsigned char* s_memberMPFormationOffsetBladeRotY;  // lbl_7100F2BBE0, MP_Formation "OffsetBladeRotY"
static unsigned char* s_memberMPFormationOffsetBladePosZ;  // lbl_7100F2BBE8, MP_Formation "OffsetBladePosZ"
static unsigned char* s_memberMPCollider_BoxSizeX;  // lbl_7100F2BBF0, MP_Collider_Box "SizeX"
static unsigned char* s_memberMPCollider_BoxSizeY;  // lbl_7100F2BBF8, MP_Collider_Box "SizeY"
static unsigned char* s_memberMPCollider_BoxSizeZ;  // lbl_7100F2BC00, MP_Collider_Box "SizeZ"
static unsigned char* s_memberMPCollider_CapsuleHeight;  // lbl_7100F2BC08, MP_Collider_Capsule "Height"
static unsigned char* s_memberMPCollider_CapsuleRadius;  // lbl_7100F2BC10, MP_Collider_Capsule "Radius"
static unsigned char* s_memberMPCollider_SphereRadius;  // lbl_7100F2BC18, MP_Collider_Sphere "Radius"
static unsigned char* s_memberMPBulletBulletEffectID;  // lbl_7100F2BC20, MP_Bullet "BulletEffectID"
static unsigned char* s_memberMPBulletOneShotFlag;  // lbl_7100F2BC28, MP_Bullet "Flag"
static unsigned char* s_memberMPBulletOneShot;  // lbl_7100F2BC30, MP_Bullet "OneShot"
static unsigned char* s_memberMPBulletGravityFlag;  // lbl_7100F2BC38, MP_Bullet "Flag"
static unsigned char* s_memberMPBulletGravity;  // lbl_7100F2BC40, MP_Bullet "Gravity"
static unsigned char* s_memberMPBulletTargetFlag;  // lbl_7100F2BC48, MP_Bullet "Flag"
static unsigned char* s_memberMPBulletTarget;  // lbl_7100F2BC50, MP_Bullet "Target"
static unsigned char* s_memberMPBulletPlaneFlag;  // lbl_7100F2BC58, MP_Bullet "Flag"
static unsigned char* s_memberMPBulletPlane;  // lbl_7100F2BC60, MP_Bullet "Plane"
static unsigned char* s_memberMPBulletHomingFlag;  // lbl_7100F2BC68, MP_Bullet "Flag"
static unsigned char* s_memberMPBulletHoming;  // lbl_7100F2BC70, MP_Bullet "Homing"
static unsigned char* s_memberMPBulletLifeTime;  // lbl_7100F2BC78, MP_Bullet "LifeTime"
static unsigned char* s_memberMPBulletVelocityX;  // lbl_7100F2BC80, MP_Bullet "VelocityX"
static unsigned char* s_memberMPBulletVelocityY;  // lbl_7100F2BC88, MP_Bullet "VelocityY"
static unsigned char* s_memberMPBulletVelocityZ;  // lbl_7100F2BC90, MP_Bullet "VelocityZ"
static unsigned char* s_memberMPBulletAccelerationX;  // lbl_7100F2BC98, MP_Bullet "AccelerationX"
static unsigned char* s_memberMPBulletAccelerationY;  // lbl_7100F2BCA0, MP_Bullet "AccelerationY"
static unsigned char* s_memberMPBulletAccelerationZ;  // lbl_7100F2BCA8, MP_Bullet "AccelerationZ"
static unsigned char* s_memberMPBulletPositionX;  // lbl_7100F2BCB0, MP_Bullet "PositionX"
static unsigned char* s_memberMPBulletPositionY;  // lbl_7100F2BCB8, MP_Bullet "PositionY"
static unsigned char* s_memberMPBulletPositionZ;  // lbl_7100F2BCC0, MP_Bullet "PositionZ"
static unsigned char* s_memberMPBulletEfpType;  // lbl_7100F2BCC8, MP_Bullet "EfpType"
static unsigned char* s_memberMPBulletEfp1;  // lbl_7100F2BCD0, MP_Bullet "Efp1"
static unsigned char* s_memberMPBulletRotationX;  // lbl_7100F2BCD8, MP_Bullet "RotationX"
static unsigned char* s_memberMPBulletRotationY;  // lbl_7100F2BCE0, MP_Bullet "RotationY"
static unsigned char* s_memberMPBulletHomingSensingRadian;  // lbl_7100F2BCE8, MP_Bullet "HomingSensingRadian"
static unsigned char* s_memberMPBulletHomingTrackingRadian;  // lbl_7100F2BCF0, MP_Bullet "HomingTrackingRadian"
static unsigned char* s_memberMPBulletHomingTime;  // lbl_7100F2BCF8, MP_Bullet "HomingTime"
static unsigned char* s_memberMPBulletEffectAtrFlag;  // lbl_7100F2BD00, MP_BulletEffect "Flag"
static unsigned char* s_memberMPBulletEffectAtr;  // lbl_7100F2BD08, MP_BulletEffect "Atr"
static unsigned char* s_memberMPBulletEffectEffPack;  // lbl_7100F2BD10, MP_BulletEffect "EffPack"
static unsigned char* s_memberMPBulletEffectWpnType;  // lbl_7100F2BD18, MP_BulletEffect "WpnType"
static unsigned char* s_memberMPBulletEffectMuzzle;  // lbl_7100F2BD20, MP_BulletEffect "Muzzle"
static unsigned char* s_memberMPBulletEffectBullet;  // lbl_7100F2BD28, MP_BulletEffect "Bullet"
static unsigned char* s_memberMPBulletEffectImpact;  // lbl_7100F2BD30, MP_BulletEffect "Impact"
static unsigned char* s_memberMPBulletEffectMuzzleScale;  // lbl_7100F2BD38, MP_BulletEffect "MuzzleScale"
static unsigned char* s_memberMPBulletEffectBulletScale;  // lbl_7100F2BD40, MP_BulletEffect "BulletScale"
static unsigned char* s_memberMPBulletEffectImpactScale;  // lbl_7100F2BD48, MP_BulletEffect "ImpactScale"
static unsigned char* s_memberMPBulletEffectMuzSePack;  // lbl_7100F2BD50, MP_BulletEffect "MuzSePack"
static unsigned char* s_memberMPBulletEffectMuzSeSlot;  // lbl_7100F2BD58, MP_BulletEffect "MuzSeSlot"
static unsigned char* s_memberMPBulletEffectImpSePack;  // lbl_7100F2BD60, MP_BulletEffect "ImpSePack"
static unsigned char* s_memberMPBulletEffectImpSeSlot;  // lbl_7100F2BD68, MP_BulletEffect "ImpSeSlot"
static unsigned char* s_memberMPBl_SkillColliderShape;  // lbl_7100F2BD70, MP_Bl_Skill "ColliderShape"
static unsigned char* s_memberMPBl_SkillColliderID;  // lbl_7100F2BD78, MP_Bl_Skill "ColliderID"
static unsigned char* s_memberMPBl_SkillColliderBeginTime;  // lbl_7100F2BD80, MP_Bl_Skill "ColliderBeginTime"
static unsigned char* s_memberMPBl_SkillColliderLifeTime;  // lbl_7100F2BD88, MP_Bl_Skill "ColliderLifeTime"
static unsigned char* s_memberMPBl_SkillHitInterval;  // lbl_7100F2BD90, MP_Bl_Skill "HitInterval"
static unsigned char* s_memberMPBl_SkillSePack;  // lbl_7100F2BD98, MP_Bl_Skill "SePack"
static unsigned char* s_memberMPBl_SkillSeSlot;  // lbl_7100F2BDA0, MP_Bl_Skill "SeSlot"
static unsigned char* s_memberMPBl_SkillSeBeginTime;  // lbl_7100F2BDA8, MP_Bl_Skill "SeBeginTime"
static unsigned char* s_memberMPBl_SkillSeLifeTime;  // lbl_7100F2BDB0, MP_Bl_Skill "SeLifeTime"
static unsigned char* s_memberMPBl_SkillSeInterval;  // lbl_7100F2BDB8, MP_Bl_Skill "SeInterval"
static unsigned char* s_memberMPBl_SkillAtr;  // lbl_7100F2BDC0, MP_Bl_Skill "Atr"
static unsigned char* s_memberMPBl_SkillAttackType;  // lbl_7100F2BDC8, MP_Bl_Skill "AttackType"
static unsigned char* s_memberMPBl_SkillBulletID;  // lbl_7100F2BDD0, MP_Bl_Skill "BulletID"
static unsigned char* s_memberMPBl_SkillEfpType;  // lbl_7100F2BDD8, MP_Bl_Skill "EfpType"
static unsigned char* s_memberMPBl_SkillHitEff;  // lbl_7100F2BDE0, MP_Bl_Skill "HitEff"
static unsigned char* s_memberMPBl_SkillHitStopDuration;  // lbl_7100F2BDE8, MP_Bl_Skill "HitStopDuration"
static unsigned char* s_memberMPBl_SkillKnockBackDistance;  // lbl_7100F2BDF0, MP_Bl_Skill "KnockBackDistance"
static unsigned char* s_memberMPBl_SkillKnockBackDuration;  // lbl_7100F2BDF8, MP_Bl_Skill "KnockBackDuration"
static unsigned char* s_memberMPBl_SkillCameraShakeMagunitudeX;  // lbl_7100F2BE00, MP_Bl_Skill "CameraShakeMagunitudeX"
static unsigned char* s_memberMPBl_SkillCameraShakeMagunitudeY;  // lbl_7100F2BE08, MP_Bl_Skill "CameraShakeMagunitudeY"
static unsigned char* s_memberMPBl_SkillCameraShakeMagunitudeZ;  // lbl_7100F2BE10, MP_Bl_Skill "CameraShakeMagunitudeZ"
static unsigned char* s_memberMPBl_SkillCameraShakeInterval;  // lbl_7100F2BE18, MP_Bl_Skill "CameraShakeInterval"
static unsigned char* s_memberMPBl_SkillCameraShakeDuration;  // lbl_7100F2BE20, MP_Bl_Skill "CameraShakeDuration"
static unsigned char* s_memberMPBl_SkillOffsetPosX;  // lbl_7100F2BE28, MP_Bl_Skill "OffsetPosX"
static unsigned char* s_memberMPBl_SkillOffsetPosZ;  // lbl_7100F2BE30, MP_Bl_Skill "OffsetPosZ"
static unsigned char* s_memberMPBl_SkillOffsetPosY;  // lbl_7100F2BE38, MP_Bl_Skill "OffsetPosY"
static unsigned char* s_memberMPBl_SkillSPSkillFlag;  // lbl_7100F2BE40, MP_Bl_Skill "Flag"
static unsigned char* s_memberMPBl_SkillSPSkill;  // lbl_7100F2BE48, MP_Bl_Skill "SPSkill"
static unsigned char* s_memberMPBl_SkillAttachElementalBallFlag;  // lbl_7100F2BE50, MP_Bl_Skill "Flag"
static unsigned char* s_memberMPBl_SkillAttachElementalBall;  // lbl_7100F2BE58, MP_Bl_Skill "AttachElementalBall"
static unsigned char* s_memberMPBl_SkillUseStrengthPowerFlag;  // lbl_7100F2BE60, MP_Bl_Skill "Flag"
static unsigned char* s_memberMPBl_SkillUseStrengthPower;  // lbl_7100F2BE68, MP_Bl_Skill "UseStrengthPower"
static unsigned char* s_memberMPBl_SkillFinalBlowOfSPSkillFlag;  // lbl_7100F2BE70, MP_Bl_Skill "Flag"
static unsigned char* s_memberMPBl_SkillFinalBlowOfSPSkill;  // lbl_7100F2BE78, MP_Bl_Skill "FinalBlowOfSPSkill"
static unsigned char* s_memberMPBl_SkillAttackPower;  // lbl_7100F2BE80, MP_Bl_Skill "AttackPower"
static unsigned char* s_memberMPBl_SkillAttackRatio;  // lbl_7100F2BE88, MP_Bl_Skill "AttackRatio"
static unsigned char* s_memberMPBl_SkillDownPower;  // lbl_7100F2BE90, MP_Bl_Skill "DownPower"
static unsigned char* s_memberMPBl_SkillDownRatio;  // lbl_7100F2BE98, MP_Bl_Skill "DownRatio"
static unsigned char* s_memberMPBl_SkillHatePower;  // lbl_7100F2BEA0, MP_Bl_Skill "HatePower"
static unsigned char* s_memberMPBl_SkillHateRatio;  // lbl_7100F2BEA8, MP_Bl_Skill "HateRatio"
static unsigned char* s_memberMPBl_SkillAttackRange;  // lbl_7100F2BEB0, MP_Bl_Skill "AttackRange"
static unsigned char* s_memberMPBl_SkillMoveRadius;  // lbl_7100F2BEB8, MP_Bl_Skill "MoveRadius"
static unsigned char* s_memberMPBl_SkillRootMotionBoxExtentsX;  // lbl_7100F2BEC0, MP_Bl_Skill "RootMotionBoxExtentsX"
static unsigned char* s_memberMPBl_SkillRootMotionBoxExtentsY;  // lbl_7100F2BEC8, MP_Bl_Skill "RootMotionBoxExtentsY"
static unsigned char* s_memberMPBl_SkillRootMotionBoxExtentsZ;  // lbl_7100F2BED0, MP_Bl_Skill "RootMotionBoxExtentsZ"
static unsigned char* s_memberMPBl_SkillRootMotionBoxOffsetX;  // lbl_7100F2BED8, MP_Bl_Skill "RootMotionBoxOffsetX"
static unsigned char* s_memberMPBl_SkillRootMotionBoxOffsetY;  // lbl_7100F2BEE0, MP_Bl_Skill "RootMotionBoxOffsetY"
static unsigned char* s_memberMPBl_SkillRootMotionBoxOffsetZ;  // lbl_7100F2BEE8, MP_Bl_Skill "RootMotionBoxOffsetZ"
static unsigned char* s_memberMPBl_SkillFeverGaugeValue;  // lbl_7100F2BEF0, MP_Bl_Skill "FeverGaugeValue"
static unsigned char* s_memberMPBl_SkillRoleSkillValue;  // lbl_7100F2BEF8, MP_Bl_Skill "RoleSkillValue"
static unsigned char* s_memberMPBl_SkillSPSkillValue;  // lbl_7100F2BF00, MP_Bl_Skill "SPSkillValue"
static unsigned char* s_memberMPBl_SkillSPSkillValueByFeverTime;  // lbl_7100F2BF08, MP_Bl_Skill "SPSkillValueByFeverTime"
static unsigned char* s_memberMPBl_SkillHitType;  // lbl_7100F2BF10, MP_Bl_Skill "HitType"
static unsigned char* s_memberMPEn_SkillColliderShape;  // lbl_7100F2BF18, MP_En_Skill "ColliderShape"
static unsigned char* s_memberMPEn_SkillColliderID;  // lbl_7100F2BF20, MP_En_Skill "ColliderID"
static unsigned char* s_memberMPEn_SkillColliderBeginTime;  // lbl_7100F2BF28, MP_En_Skill "ColliderBeginTime"
static unsigned char* s_memberMPEn_SkillColliderLifeTime;  // lbl_7100F2BF30, MP_En_Skill "ColliderLifeTime"
static unsigned char* s_memberMPEn_SkillHitInterval;  // lbl_7100F2BF38, MP_En_Skill "HitInterval"
static unsigned char* s_memberMPEn_SkillAttackType;  // lbl_7100F2BF40, MP_En_Skill "AttackType"
static unsigned char* s_memberMPEn_SkillBulletID;  // lbl_7100F2BF48, MP_En_Skill "BulletID"
static unsigned char* s_memberMPEn_SkillEfpType;  // lbl_7100F2BF50, MP_En_Skill "EfpType"
static unsigned char* s_memberMPEn_SkillHitEff;  // lbl_7100F2BF58, MP_En_Skill "HitEff"
static unsigned char* s_memberMPEn_SkillHitStopDuration;  // lbl_7100F2BF60, MP_En_Skill "HitStopDuration"
static unsigned char* s_memberMPEn_SkillKnockBackDistance;  // lbl_7100F2BF68, MP_En_Skill "KnockBackDistance"
static unsigned char* s_memberMPEn_SkillKnockBackDuration;  // lbl_7100F2BF70, MP_En_Skill "KnockBackDuration"
static unsigned char* s_memberMPEn_SkillBlowAwayDuration;  // lbl_7100F2BF78, MP_En_Skill "BlowAwayDuration"
static unsigned char* s_memberMPEn_SkillCameraShakeMagunitudeX;  // lbl_7100F2BF80, MP_En_Skill "CameraShakeMagunitudeX"
static unsigned char* s_memberMPEn_SkillCameraShakeMagunitudeY;  // lbl_7100F2BF88, MP_En_Skill "CameraShakeMagunitudeY"
static unsigned char* s_memberMPEn_SkillCameraShakeMagunitudeZ;  // lbl_7100F2BF90, MP_En_Skill "CameraShakeMagunitudeZ"
static unsigned char* s_memberMPEn_SkillCameraShakeInterval;  // lbl_7100F2BF98, MP_En_Skill "CameraShakeInterval"
static unsigned char* s_memberMPEn_SkillCameraShakeDuration;  // lbl_7100F2BFA0, MP_En_Skill "CameraShakeDuration"
static unsigned char* s_memberMPEn_SkillOffsetPosX;  // lbl_7100F2BFA8, MP_En_Skill "OffsetPosX"
static unsigned char* s_memberMPEn_SkillOffsetPosY;  // lbl_7100F2BFB0, MP_En_Skill "OffsetPosY"
static unsigned char* s_memberMPEn_SkillOffsetPosZ;  // lbl_7100F2BFB8, MP_En_Skill "OffsetPosZ"
static unsigned char* s_memberMPEn_SkillUseStrengthPowerFlag;  // lbl_7100F2BFC0, MP_En_Skill "Flag"
static unsigned char* s_memberMPEn_SkillUseStrengthPower;  // lbl_7100F2BFC8, MP_En_Skill "UseStrengthPower"
static unsigned char* s_memberMPEn_SkillAttackPower;  // lbl_7100F2BFD0, MP_En_Skill "AttackPower"
static unsigned char* s_memberMPEn_SkillAttackRatio;  // lbl_7100F2BFD8, MP_En_Skill "AttackRatio"
static unsigned char* s_memberMPEn_SkillAttackRange;  // lbl_7100F2BFE0, MP_En_Skill "AttackRange"
static unsigned char* s_memberMPEn_SkillMoveRadius;  // lbl_7100F2BFE8, MP_En_Skill "MoveRadius"
static unsigned char* s_memberMPEn_SkillRootMotionBoxExtentsX;  // lbl_7100F2BFF0, MP_En_Skill "RootMotionBoxExtentsX"
static unsigned char* s_memberMPEn_SkillRootMotionBoxExtentsY;  // lbl_7100F2BFF8, MP_En_Skill "RootMotionBoxExtentsY"
static unsigned char* s_memberMPEn_SkillRootMotionBoxExtentsZ;  // lbl_7100F2C000, MP_En_Skill "RootMotionBoxExtentsZ"
static unsigned char* s_memberMPEn_SkillRootMotionBoxOffsetX;  // lbl_7100F2C008, MP_En_Skill "RootMotionBoxOffsetX"
static unsigned char* s_memberMPEn_SkillRootMotionBoxOffsetY;  // lbl_7100F2C010, MP_En_Skill "RootMotionBoxOffsetY"
static unsigned char* s_memberMPEn_SkillRootMotionBoxOffsetZ;  // lbl_7100F2C018, MP_En_Skill "RootMotionBoxOffsetZ"
static unsigned char* s_memberMPEn_SkillHitType;  // lbl_7100F2C020, MP_En_Skill "HitType"
static unsigned char* s_memberMPEn_SkillHitSeSlot;  // lbl_7100F2C028, MP_En_Skill "HitSeSlot"
static unsigned char* s_memberMPEn_SkillAtr;  // lbl_7100F2C030, MP_En_Skill "Atr"
static unsigned char* s_memberMPCollectionMissionCompleteFlag;  // lbl_7100F2C038, MP_CollectionMission "Flag"
static unsigned char* s_memberMPCollectionMissionComplete;  // lbl_7100F2C040, MP_CollectionMission "Complete"
static unsigned char* s_memberMPCollectionMissionItem_1;  // lbl_7100F2C048, MP_CollectionMission "Item_1"
static unsigned char* s_memberMPCollectionMissionItem_1_Value;  // lbl_7100F2C050, MP_CollectionMission "Item_1_Value"
static unsigned char* s_memberMPCollectionMissionItem_2;  // lbl_7100F2C058, MP_CollectionMission "Item_2"
static unsigned char* s_memberMPCollectionMissionItem_2_Value;  // lbl_7100F2C060, MP_CollectionMission "Item_2_Value"
static unsigned char* s_memberMPCollectionMissionItem_3;  // lbl_7100F2C068, MP_CollectionMission "Item_3"
static unsigned char* s_memberMPCollectionMissionItem_3_Value;  // lbl_7100F2C070, MP_CollectionMission "Item_3_Value"
static unsigned char* s_memberMPDefenseMissionDefObjID;  // lbl_7100F2C078, MP_DefenseMission "DefObjID"
static unsigned char* s_memberMPDefenseMissionDefObjType;  // lbl_7100F2C080, MP_DefenseMission "DefObjType"
static unsigned char* s_memberMPDefenseMissionRSC_ID;  // lbl_7100F2C088, MP_DefenseMission "RSC_ID"
static unsigned char* s_memberMPDefenseMissionObjHP;  // lbl_7100F2C090, MP_DefenseMission "ObjHP"
static unsigned char* s_memberMPDefenseMissionHate;  // lbl_7100F2C098, MP_DefenseMission "Hate"
static unsigned char* s_memberMPDefenseMissionColliderShape;  // lbl_7100F2C0A0, MP_DefenseMission "ColliderShape"
static unsigned char* s_memberMPDefenseMissionColliderID;  // lbl_7100F2C0A8, MP_DefenseMission "ColliderID"
static unsigned char* s_memberMPDefenseMissionColliderOffsetX;  // lbl_7100F2C0B0, MP_DefenseMission "ColliderOffsetX"
static unsigned char* s_memberMPDefenseMissionColliderOffsetY;  // lbl_7100F2C0B8, MP_DefenseMission "ColliderOffsetY"
static unsigned char* s_memberMPDefenseMissionColliderOffsetZ;  // lbl_7100F2C0C0, MP_DefenseMission "ColliderOffsetZ"
static unsigned char* s_memberMPMissionListMerMissionID;  // lbl_7100F2C0C8, MP_MissionList "MerMissionID"
static unsigned char* s_memberMPMissionListWeather;  // lbl_7100F2C0D0, MP_MissionList "Weather"
static unsigned char* s_memberMPMissionListMapJump;  // lbl_7100F2C0D8, MP_MissionList "MapJump"
static unsigned char* s_memberMPMissionListCollectionMissionID;  // lbl_7100F2C0E0, MP_MissionList "CollectionMissionID"
static unsigned char* s_memberMPMissionListDefenseMissionID;  // lbl_7100F2C0E8, MP_MissionList "DefenseMissionID"
static unsigned char* s_memberMPMissionListMSG_ID;  // lbl_7100F2C0F0, MP_MissionList "MSG_ID"
static unsigned char* s_memberMPMissionListSummary;  // lbl_7100F2C0F8, MP_MissionList "Summary"
static unsigned char* s_memberMPMissionListRewardCoeff;  // lbl_7100F2C100, MP_MissionList "RewardCoeff"
static unsigned char* s_memberMPMissionListItemID1;  // lbl_7100F2C108, MP_MissionList "ItemID1"
static unsigned char* s_memberMPMissionListItemNumber1;  // lbl_7100F2C110, MP_MissionList "ItemNumber1"
static unsigned char* s_memberMPMissionListPurposeID;  // lbl_7100F2C118, MP_MissionList "PurposeID"
static unsigned char* s_memberMPMissionListFSkillID1;  // lbl_7100F2C120, MP_MissionList "FSkillID1"
static unsigned char* s_memberMPMissionListFSkillID2;  // lbl_7100F2C128, MP_MissionList "FSkillID2"
static unsigned char* s_memberMPMissionListFSkillID3;  // lbl_7100F2C130, MP_MissionList "FSkillID3"

// per column: init looks its handle up, get reads a row's value (the init and flag getter names are not the
// original's: table + column string; the out-of-line getters are placeholders)
// MP_Movement "BladeMoveAccel"
void initMPMovementBladeMoveAccel(const CBdatWrapper& bdat) {
    s_memberMPMovementBladeMoveAccel = bdat.getMember("BladeMoveAccel");
}

unsigned int fn_710022BC90(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPMovementBladeMoveAccel != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned char)bdat.getValCheck(s_memberMPMovementBladeMoveAccel, id, 1);
    }
    return 0;
}

// MP_Movement "BladeMoveBrake"
void initMPMovementBladeMoveBrake(const CBdatWrapper& bdat) {
    s_memberMPMovementBladeMoveBrake = bdat.getMember("BladeMoveBrake");
}

unsigned int fn_710022BDA0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPMovementBladeMoveBrake != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned char)bdat.getValCheck(s_memberMPMovementBladeMoveBrake, id, 1);
    }
    return 0;
}

// MP_Movement "BladeMoveSpeedMin"
void initMPMovementBladeMoveSpeedMin(const CBdatWrapper& bdat) {
    s_memberMPMovementBladeMoveSpeedMin = bdat.getMember("BladeMoveSpeedMin");
}

unsigned int fn_710022BEB0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPMovementBladeMoveSpeedMin != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberMPMovementBladeMoveSpeedMin, id, 2);
    }
    return 0;
}

// MP_Movement "BladeMoveSpeedMaxRev"
void initMPMovementBladeMoveSpeedMaxRev(const CBdatWrapper& bdat) {
    s_memberMPMovementBladeMoveSpeedMaxRev = bdat.getMember("BladeMoveSpeedMaxRev");
}

unsigned int fn_710022BFC0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPMovementBladeMoveSpeedMaxRev != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberMPMovementBladeMoveSpeedMaxRev, id, 2);
    }
    return 0;
}

// MP_Movement "BladeAngularSpeedMin"
void initMPMovementBladeAngularSpeedMin(const CBdatWrapper& bdat) {
    s_memberMPMovementBladeAngularSpeedMin = bdat.getMember("BladeAngularSpeedMin");
}

unsigned int fn_710022C0D0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPMovementBladeAngularSpeedMin != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberMPMovementBladeAngularSpeedMin, id, 2);
    }
    return 0;
}

// MP_Movement "BladeAngularSpeedMax"
void initMPMovementBladeAngularSpeedMax(const CBdatWrapper& bdat) {
    s_memberMPMovementBladeAngularSpeedMax = bdat.getMember("BladeAngularSpeedMax");
}

unsigned int fn_710022C1E0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPMovementBladeAngularSpeedMax != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberMPMovementBladeAngularSpeedMax, id, 2);
    }
    return 0;
}

// MP_Movement "EnemyMoveAccel"
void initMPMovementEnemyMoveAccel(const CBdatWrapper& bdat) {
    s_memberMPMovementEnemyMoveAccel = bdat.getMember("EnemyMoveAccel");
}

unsigned int fn_710022C2F0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPMovementEnemyMoveAccel != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned char)bdat.getValCheck(s_memberMPMovementEnemyMoveAccel, id, 1);
    }
    return 0;
}

// MP_Movement "EnemyMoveBrake"
void initMPMovementEnemyMoveBrake(const CBdatWrapper& bdat) {
    s_memberMPMovementEnemyMoveBrake = bdat.getMember("EnemyMoveBrake");
}

unsigned int fn_710022C400(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPMovementEnemyMoveBrake != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned char)bdat.getValCheck(s_memberMPMovementEnemyMoveBrake, id, 1);
    }
    return 0;
}

// MP_Movement "EnemyMoveSpeedMin"
void initMPMovementEnemyMoveSpeedMin(const CBdatWrapper& bdat) {
    s_memberMPMovementEnemyMoveSpeedMin = bdat.getMember("EnemyMoveSpeedMin");
}

unsigned int fn_710022C510(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPMovementEnemyMoveSpeedMin != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberMPMovementEnemyMoveSpeedMin, id, 2);
    }
    return 0;
}

// MP_Movement "EnemyMoveSpeedMaxRev"
void initMPMovementEnemyMoveSpeedMaxRev(const CBdatWrapper& bdat) {
    s_memberMPMovementEnemyMoveSpeedMaxRev = bdat.getMember("EnemyMoveSpeedMaxRev");
}

unsigned int fn_710022C620(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPMovementEnemyMoveSpeedMaxRev != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberMPMovementEnemyMoveSpeedMaxRev, id, 2);
    }
    return 0;
}

// MP_Movement "EnemyAngularSpeedMin"
void initMPMovementEnemyAngularSpeedMin(const CBdatWrapper& bdat) {
    s_memberMPMovementEnemyAngularSpeedMin = bdat.getMember("EnemyAngularSpeedMin");
}

unsigned int fn_710022C730(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPMovementEnemyAngularSpeedMin != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberMPMovementEnemyAngularSpeedMin, id, 2);
    }
    return 0;
}

// MP_Movement "EnemyAngularSpeedMax"
void initMPMovementEnemyAngularSpeedMax(const CBdatWrapper& bdat) {
    s_memberMPMovementEnemyAngularSpeedMax = bdat.getMember("EnemyAngularSpeedMax");
}

unsigned int fn_710022C840(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPMovementEnemyAngularSpeedMax != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberMPMovementEnemyAngularSpeedMax, id, 2);
    }
    return 0;
}

// MP_Formation "OffsetBladePosX"
void initMPFormationOffsetBladePosX(const CBdatWrapper& bdat) {
    s_memberMPFormationOffsetBladePosX = bdat.getMember("OffsetBladePosX");
}

float fn_710022C950(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPFormationOffsetBladePosX != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPFormationOffsetBladePosX, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_Formation "OffsetBladeRotY"
void initMPFormationOffsetBladeRotY(const CBdatWrapper& bdat) {
    s_memberMPFormationOffsetBladeRotY = bdat.getMember("OffsetBladeRotY");
}

float fn_710022CA50(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPFormationOffsetBladeRotY != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPFormationOffsetBladeRotY, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_Formation "OffsetBladePosZ"
void initMPFormationOffsetBladePosZ(const CBdatWrapper& bdat) {
    s_memberMPFormationOffsetBladePosZ = bdat.getMember("OffsetBladePosZ");
}

float fn_710022CB50(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPFormationOffsetBladePosZ != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPFormationOffsetBladePosZ, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_Collider_Box "SizeX"
void initMPCollider_BoxSizeX(const CBdatWrapper& bdat) {
    s_memberMPCollider_BoxSizeX = bdat.getMember("SizeX");
}

float fn_710022CC50(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPCollider_BoxSizeX != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPCollider_BoxSizeX, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_Collider_Box "SizeY"
void initMPCollider_BoxSizeY(const CBdatWrapper& bdat) {
    s_memberMPCollider_BoxSizeY = bdat.getMember("SizeY");
}

float fn_710022CD50(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPCollider_BoxSizeY != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPCollider_BoxSizeY, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_Collider_Box "SizeZ"
void initMPCollider_BoxSizeZ(const CBdatWrapper& bdat) {
    s_memberMPCollider_BoxSizeZ = bdat.getMember("SizeZ");
}

float fn_710022CE50(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPCollider_BoxSizeZ != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPCollider_BoxSizeZ, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_Collider_Capsule "Height"
void initMPCollider_CapsuleHeight(const CBdatWrapper& bdat) {
    s_memberMPCollider_CapsuleHeight = bdat.getMember("Height");
}

float fn_710022CF50(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPCollider_CapsuleHeight != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPCollider_CapsuleHeight, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_Collider_Capsule "Radius"
void initMPCollider_CapsuleRadius(const CBdatWrapper& bdat) {
    s_memberMPCollider_CapsuleRadius = bdat.getMember("Radius");
}

float fn_710022D050(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPCollider_CapsuleRadius != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPCollider_CapsuleRadius, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_Collider_Sphere "Radius"
void initMPCollider_SphereRadius(const CBdatWrapper& bdat) {
    s_memberMPCollider_SphereRadius = bdat.getMember("Radius");
}

float fn_710022D150(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPCollider_SphereRadius != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPCollider_SphereRadius, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_Bullet "BulletEffectID"
void initMPBulletBulletEffectID(const CBdatWrapper& bdat) {
    s_memberMPBulletBulletEffectID = bdat.getMember("BulletEffectID");
}

unsigned int fn_710022D250(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBulletBulletEffectID != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberMPBulletBulletEffectID, id, 2);
    }
    return 0;
}

// MP_Bullet "OneShot", with its MP_Bullet "Flag"
void initMPBulletOneShot(const CBdatWrapper& bdat) {
    s_memberMPBulletOneShotFlag = bdat.getMember("Flag");
    s_memberMPBulletOneShot = bdat.getMember("OneShot");
}

bool getMPBulletOneShot(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBulletOneShotFlag != nullptr && s_memberMPBulletOneShot != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return bdat.getFlagVal(s_memberMPBulletOneShotFlag, id, s_memberMPBulletOneShot) != 0;
    }
    return false;
}

// MP_Bullet "Gravity", with its MP_Bullet "Flag"
void initMPBulletGravity(const CBdatWrapper& bdat) {
    s_memberMPBulletGravityFlag = bdat.getMember("Flag");
    s_memberMPBulletGravity = bdat.getMember("Gravity");
}

bool getMPBulletGravity(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBulletGravityFlag != nullptr && s_memberMPBulletGravity != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return bdat.getFlagVal(s_memberMPBulletGravityFlag, id, s_memberMPBulletGravity) != 0;
    }
    return false;
}

// MP_Bullet "Target", with its MP_Bullet "Flag"
void initMPBulletTarget(const CBdatWrapper& bdat) {
    s_memberMPBulletTargetFlag = bdat.getMember("Flag");
    s_memberMPBulletTarget = bdat.getMember("Target");
}

bool getMPBulletTarget(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBulletTargetFlag != nullptr && s_memberMPBulletTarget != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return bdat.getFlagVal(s_memberMPBulletTargetFlag, id, s_memberMPBulletTarget) != 0;
    }
    return false;
}

// MP_Bullet "Plane", with its MP_Bullet "Flag"
void initMPBulletPlane(const CBdatWrapper& bdat) {
    s_memberMPBulletPlaneFlag = bdat.getMember("Flag");
    s_memberMPBulletPlane = bdat.getMember("Plane");
}

bool getMPBulletPlane(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBulletPlaneFlag != nullptr && s_memberMPBulletPlane != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return bdat.getFlagVal(s_memberMPBulletPlaneFlag, id, s_memberMPBulletPlane) != 0;
    }
    return false;
}

// MP_Bullet "Homing", with its MP_Bullet "Flag"
void initMPBulletHoming(const CBdatWrapper& bdat) {
    s_memberMPBulletHomingFlag = bdat.getMember("Flag");
    s_memberMPBulletHoming = bdat.getMember("Homing");
}

bool getMPBulletHoming(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBulletHomingFlag != nullptr && s_memberMPBulletHoming != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return bdat.getFlagVal(s_memberMPBulletHomingFlag, id, s_memberMPBulletHoming) != 0;
    }
    return false;
}

// MP_Bullet "LifeTime"
void initMPBulletLifeTime(const CBdatWrapper& bdat) {
    s_memberMPBulletLifeTime = bdat.getMember("LifeTime");
}

float fn_710022D360(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBulletLifeTime != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPBulletLifeTime, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_Bullet "VelocityX"
void initMPBulletVelocityX(const CBdatWrapper& bdat) {
    s_memberMPBulletVelocityX = bdat.getMember("VelocityX");
}

float fn_710022D460(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBulletVelocityX != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPBulletVelocityX, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_Bullet "VelocityY"
void initMPBulletVelocityY(const CBdatWrapper& bdat) {
    s_memberMPBulletVelocityY = bdat.getMember("VelocityY");
}

float fn_710022D560(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBulletVelocityY != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPBulletVelocityY, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_Bullet "VelocityZ"
void initMPBulletVelocityZ(const CBdatWrapper& bdat) {
    s_memberMPBulletVelocityZ = bdat.getMember("VelocityZ");
}

float fn_710022D660(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBulletVelocityZ != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPBulletVelocityZ, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_Bullet "AccelerationX"
void initMPBulletAccelerationX(const CBdatWrapper& bdat) {
    s_memberMPBulletAccelerationX = bdat.getMember("AccelerationX");
}

float fn_710022D760(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBulletAccelerationX != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPBulletAccelerationX, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_Bullet "AccelerationY"
void initMPBulletAccelerationY(const CBdatWrapper& bdat) {
    s_memberMPBulletAccelerationY = bdat.getMember("AccelerationY");
}

float fn_710022D860(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBulletAccelerationY != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPBulletAccelerationY, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_Bullet "AccelerationZ"
void initMPBulletAccelerationZ(const CBdatWrapper& bdat) {
    s_memberMPBulletAccelerationZ = bdat.getMember("AccelerationZ");
}

float fn_710022D960(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBulletAccelerationZ != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPBulletAccelerationZ, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_Bullet "PositionX"
void initMPBulletPositionX(const CBdatWrapper& bdat) {
    s_memberMPBulletPositionX = bdat.getMember("PositionX");
}

float fn_710022DA60(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBulletPositionX != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPBulletPositionX, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_Bullet "PositionY"
void initMPBulletPositionY(const CBdatWrapper& bdat) {
    s_memberMPBulletPositionY = bdat.getMember("PositionY");
}

float fn_710022DB60(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBulletPositionY != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPBulletPositionY, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_Bullet "PositionZ"
void initMPBulletPositionZ(const CBdatWrapper& bdat) {
    s_memberMPBulletPositionZ = bdat.getMember("PositionZ");
}

float fn_710022DC60(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBulletPositionZ != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPBulletPositionZ, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_Bullet "EfpType"
void initMPBulletEfpType(const CBdatWrapper& bdat) {
    s_memberMPBulletEfpType = bdat.getMember("EfpType");
}

unsigned int fn_710022DD60(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBulletEfpType != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned char)bdat.getValCheck(s_memberMPBulletEfpType, id, 1);
    }
    return 0;
}

// MP_Bullet "Efp1"
void initMPBulletEfp1(const CBdatWrapper& bdat) {
    s_memberMPBulletEfp1 = bdat.getMember("Efp1");
}

unsigned int fn_710022DE70(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBulletEfp1 != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned char)bdat.getValCheck(s_memberMPBulletEfp1, id, 1);
    }
    return 0;
}

// MP_Bullet "RotationX"
void initMPBulletRotationX(const CBdatWrapper& bdat) {
    s_memberMPBulletRotationX = bdat.getMember("RotationX");
}

float fn_710022DF80(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBulletRotationX != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPBulletRotationX, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_Bullet "RotationY"
void initMPBulletRotationY(const CBdatWrapper& bdat) {
    s_memberMPBulletRotationY = bdat.getMember("RotationY");
}

float fn_710022E080(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBulletRotationY != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPBulletRotationY, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_Bullet "HomingSensingRadian"
void initMPBulletHomingSensingRadian(const CBdatWrapper& bdat) {
    s_memberMPBulletHomingSensingRadian = bdat.getMember("HomingSensingRadian");
}

float fn_710022E180(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBulletHomingSensingRadian != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPBulletHomingSensingRadian, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_Bullet "HomingTrackingRadian"
void initMPBulletHomingTrackingRadian(const CBdatWrapper& bdat) {
    s_memberMPBulletHomingTrackingRadian = bdat.getMember("HomingTrackingRadian");
}

float fn_710022E280(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBulletHomingTrackingRadian != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPBulletHomingTrackingRadian, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_Bullet "HomingTime"
void initMPBulletHomingTime(const CBdatWrapper& bdat) {
    s_memberMPBulletHomingTime = bdat.getMember("HomingTime");
}

float fn_710022E380(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBulletHomingTime != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPBulletHomingTime, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_BulletEffect "Atr", with its MP_BulletEffect "Flag"
void initMPBulletEffectAtr(const CBdatWrapper& bdat) {
    s_memberMPBulletEffectAtrFlag = bdat.getMember("Flag");
    s_memberMPBulletEffectAtr = bdat.getMember("Atr");
}

bool getMPBulletEffectAtr(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBulletEffectAtrFlag != nullptr && s_memberMPBulletEffectAtr != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return bdat.getFlagVal(s_memberMPBulletEffectAtrFlag, id, s_memberMPBulletEffectAtr) != 0;
    }
    return false;
}

// MP_BulletEffect "EffPack"
void initMPBulletEffectEffPack(const CBdatWrapper& bdat) {
    s_memberMPBulletEffectEffPack = bdat.getMember("EffPack");
}

unsigned int fn_710022E480(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBulletEffectEffPack != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned char)bdat.getValCheck(s_memberMPBulletEffectEffPack, id, 1);
    }
    return 0;
}

// MP_BulletEffect "WpnType"
void initMPBulletEffectWpnType(const CBdatWrapper& bdat) {
    s_memberMPBulletEffectWpnType = bdat.getMember("WpnType");
}

unsigned int fn_710022E590(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBulletEffectWpnType != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned char)bdat.getValCheck(s_memberMPBulletEffectWpnType, id, 1);
    }
    return 0;
}

// MP_BulletEffect "Muzzle"
void initMPBulletEffectMuzzle(const CBdatWrapper& bdat) {
    s_memberMPBulletEffectMuzzle = bdat.getMember("Muzzle");
}

const char* fn_710022E6A0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBulletEffectMuzzle != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (const char*)bdat.getValCheck(s_memberMPBulletEffectMuzzle, id, 7);
    }
    return nullptr;
}

// MP_BulletEffect "Bullet"
void initMPBulletEffectBullet(const CBdatWrapper& bdat) {
    s_memberMPBulletEffectBullet = bdat.getMember("Bullet");
}

const char* fn_710022E7D0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBulletEffectBullet != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (const char*)bdat.getValCheck(s_memberMPBulletEffectBullet, id, 7);
    }
    return nullptr;
}

// MP_BulletEffect "Impact"
void initMPBulletEffectImpact(const CBdatWrapper& bdat) {
    s_memberMPBulletEffectImpact = bdat.getMember("Impact");
}

const char* fn_710022E900(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBulletEffectImpact != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (const char*)bdat.getValCheck(s_memberMPBulletEffectImpact, id, 7);
    }
    return nullptr;
}

// MP_BulletEffect "MuzzleScale"
void initMPBulletEffectMuzzleScale(const CBdatWrapper& bdat) {
    s_memberMPBulletEffectMuzzleScale = bdat.getMember("MuzzleScale");
}

unsigned int fn_710022EA30(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBulletEffectMuzzleScale != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberMPBulletEffectMuzzleScale, id, 2);
    }
    return 0;
}

// MP_BulletEffect "BulletScale"
void initMPBulletEffectBulletScale(const CBdatWrapper& bdat) {
    s_memberMPBulletEffectBulletScale = bdat.getMember("BulletScale");
}

unsigned int fn_710022EB40(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBulletEffectBulletScale != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberMPBulletEffectBulletScale, id, 2);
    }
    return 0;
}

// MP_BulletEffect "ImpactScale"
void initMPBulletEffectImpactScale(const CBdatWrapper& bdat) {
    s_memberMPBulletEffectImpactScale = bdat.getMember("ImpactScale");
}

unsigned int fn_710022EC50(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBulletEffectImpactScale != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberMPBulletEffectImpactScale, id, 2);
    }
    return 0;
}

// MP_BulletEffect "MuzSePack"
void initMPBulletEffectMuzSePack(const CBdatWrapper& bdat) {
    s_memberMPBulletEffectMuzSePack = bdat.getMember("MuzSePack");
}

unsigned int fn_710022ED60(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBulletEffectMuzSePack != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberMPBulletEffectMuzSePack, id, 2);
    }
    return 0;
}

// MP_BulletEffect "MuzSeSlot"
void initMPBulletEffectMuzSeSlot(const CBdatWrapper& bdat) {
    s_memberMPBulletEffectMuzSeSlot = bdat.getMember("MuzSeSlot");
}

unsigned int fn_710022EE70(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBulletEffectMuzSeSlot != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned char)bdat.getValCheck(s_memberMPBulletEffectMuzSeSlot, id, 1);
    }
    return 0;
}

// MP_BulletEffect "ImpSePack"
void initMPBulletEffectImpSePack(const CBdatWrapper& bdat) {
    s_memberMPBulletEffectImpSePack = bdat.getMember("ImpSePack");
}

unsigned int fn_710022EF80(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBulletEffectImpSePack != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberMPBulletEffectImpSePack, id, 2);
    }
    return 0;
}

// MP_BulletEffect "ImpSeSlot"
void initMPBulletEffectImpSeSlot(const CBdatWrapper& bdat) {
    s_memberMPBulletEffectImpSeSlot = bdat.getMember("ImpSeSlot");
}

unsigned int fn_710022F090(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBulletEffectImpSeSlot != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned char)bdat.getValCheck(s_memberMPBulletEffectImpSeSlot, id, 1);
    }
    return 0;
}

// MP_Bl_Skill "ColliderShape"
void initMPBl_SkillColliderShape(const CBdatWrapper& bdat) {
    s_memberMPBl_SkillColliderShape = bdat.getMember("ColliderShape");
}

unsigned int fn_710022F1A0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBl_SkillColliderShape != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned char)bdat.getValCheck(s_memberMPBl_SkillColliderShape, id, 1);
    }
    return 0;
}

// MP_Bl_Skill "ColliderID"
void initMPBl_SkillColliderID(const CBdatWrapper& bdat) {
    s_memberMPBl_SkillColliderID = bdat.getMember("ColliderID");
}

unsigned int fn_710022F2B0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBl_SkillColliderID != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberMPBl_SkillColliderID, id, 2);
    }
    return 0;
}

// MP_Bl_Skill "ColliderBeginTime"
void initMPBl_SkillColliderBeginTime(const CBdatWrapper& bdat) {
    s_memberMPBl_SkillColliderBeginTime = bdat.getMember("ColliderBeginTime");
}

float fn_710022F3C0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBl_SkillColliderBeginTime != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPBl_SkillColliderBeginTime, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_Bl_Skill "ColliderLifeTime"
void initMPBl_SkillColliderLifeTime(const CBdatWrapper& bdat) {
    s_memberMPBl_SkillColliderLifeTime = bdat.getMember("ColliderLifeTime");
}

float fn_710022F4C0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBl_SkillColliderLifeTime != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPBl_SkillColliderLifeTime, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_Bl_Skill "HitInterval"
void initMPBl_SkillHitInterval(const CBdatWrapper& bdat) {
    s_memberMPBl_SkillHitInterval = bdat.getMember("HitInterval");
}

float fn_710022F5C0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBl_SkillHitInterval != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPBl_SkillHitInterval, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_Bl_Skill "SePack"
void initMPBl_SkillSePack(const CBdatWrapper& bdat) {
    s_memberMPBl_SkillSePack = bdat.getMember("SePack");
}

unsigned int fn_710022F6C0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBl_SkillSePack != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberMPBl_SkillSePack, id, 2);
    }
    return 0;
}

// MP_Bl_Skill "SeSlot"
void initMPBl_SkillSeSlot(const CBdatWrapper& bdat) {
    s_memberMPBl_SkillSeSlot = bdat.getMember("SeSlot");
}

unsigned int fn_710022F7D0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBl_SkillSeSlot != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberMPBl_SkillSeSlot, id, 2);
    }
    return 0;
}

// MP_Bl_Skill "SeBeginTime"
void initMPBl_SkillSeBeginTime(const CBdatWrapper& bdat) {
    s_memberMPBl_SkillSeBeginTime = bdat.getMember("SeBeginTime");
}

float fn_710022F8E0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBl_SkillSeBeginTime != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPBl_SkillSeBeginTime, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_Bl_Skill "SeLifeTime"
void initMPBl_SkillSeLifeTime(const CBdatWrapper& bdat) {
    s_memberMPBl_SkillSeLifeTime = bdat.getMember("SeLifeTime");
}

float fn_710022F9E0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBl_SkillSeLifeTime != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPBl_SkillSeLifeTime, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_Bl_Skill "SeInterval"
void initMPBl_SkillSeInterval(const CBdatWrapper& bdat) {
    s_memberMPBl_SkillSeInterval = bdat.getMember("SeInterval");
}

float fn_710022FAE0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBl_SkillSeInterval != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPBl_SkillSeInterval, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_Bl_Skill "Atr"
void initMPBl_SkillAtr(const CBdatWrapper& bdat) {
    s_memberMPBl_SkillAtr = bdat.getMember("Atr");
}

unsigned int fn_710022FBE0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBl_SkillAtr != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned char)bdat.getValCheck(s_memberMPBl_SkillAtr, id, 1);
    }
    return 0;
}

// MP_Bl_Skill "AttackType" (no getter is left: none reads it)
void initMPBl_SkillAttackType(const CBdatWrapper& bdat) {
    s_memberMPBl_SkillAttackType = bdat.getMember("AttackType");
}

// MP_Bl_Skill "BulletID"
void initMPBl_SkillBulletID(const CBdatWrapper& bdat) {
    s_memberMPBl_SkillBulletID = bdat.getMember("BulletID");
}

unsigned int fn_710022FCF0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBl_SkillBulletID != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberMPBl_SkillBulletID, id, 2);
    }
    return 0;
}

// MP_Bl_Skill "EfpType" (no getter is left: none reads it)
void initMPBl_SkillEfpType(const CBdatWrapper& bdat) {
    s_memberMPBl_SkillEfpType = bdat.getMember("EfpType");
}

// MP_Bl_Skill "HitEff"
void initMPBl_SkillHitEff(const CBdatWrapper& bdat) {
    s_memberMPBl_SkillHitEff = bdat.getMember("HitEff");
}

unsigned int fn_710022FE00(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBl_SkillHitEff != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberMPBl_SkillHitEff, id, 2);
    }
    return 0;
}

// MP_Bl_Skill "HitStopDuration"
void initMPBl_SkillHitStopDuration(const CBdatWrapper& bdat) {
    s_memberMPBl_SkillHitStopDuration = bdat.getMember("HitStopDuration");
}

float fn_710022FF10(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBl_SkillHitStopDuration != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPBl_SkillHitStopDuration, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_Bl_Skill "KnockBackDistance"
void initMPBl_SkillKnockBackDistance(const CBdatWrapper& bdat) {
    s_memberMPBl_SkillKnockBackDistance = bdat.getMember("KnockBackDistance");
}

float fn_7100230010(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBl_SkillKnockBackDistance != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPBl_SkillKnockBackDistance, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_Bl_Skill "KnockBackDuration"
void initMPBl_SkillKnockBackDuration(const CBdatWrapper& bdat) {
    s_memberMPBl_SkillKnockBackDuration = bdat.getMember("KnockBackDuration");
}

float fn_7100230110(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBl_SkillKnockBackDuration != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPBl_SkillKnockBackDuration, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_Bl_Skill "CameraShakeMagunitudeX"
void initMPBl_SkillCameraShakeMagunitudeX(const CBdatWrapper& bdat) {
    s_memberMPBl_SkillCameraShakeMagunitudeX = bdat.getMember("CameraShakeMagunitudeX");
}

float fn_7100230210(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBl_SkillCameraShakeMagunitudeX != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPBl_SkillCameraShakeMagunitudeX, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_Bl_Skill "CameraShakeMagunitudeY"
void initMPBl_SkillCameraShakeMagunitudeY(const CBdatWrapper& bdat) {
    s_memberMPBl_SkillCameraShakeMagunitudeY = bdat.getMember("CameraShakeMagunitudeY");
}

float fn_7100230310(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBl_SkillCameraShakeMagunitudeY != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPBl_SkillCameraShakeMagunitudeY, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_Bl_Skill "CameraShakeMagunitudeZ"
void initMPBl_SkillCameraShakeMagunitudeZ(const CBdatWrapper& bdat) {
    s_memberMPBl_SkillCameraShakeMagunitudeZ = bdat.getMember("CameraShakeMagunitudeZ");
}

float fn_7100230410(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBl_SkillCameraShakeMagunitudeZ != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPBl_SkillCameraShakeMagunitudeZ, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_Bl_Skill "CameraShakeInterval"
void initMPBl_SkillCameraShakeInterval(const CBdatWrapper& bdat) {
    s_memberMPBl_SkillCameraShakeInterval = bdat.getMember("CameraShakeInterval");
}

float fn_7100230510(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBl_SkillCameraShakeInterval != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPBl_SkillCameraShakeInterval, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_Bl_Skill "CameraShakeDuration"
void initMPBl_SkillCameraShakeDuration(const CBdatWrapper& bdat) {
    s_memberMPBl_SkillCameraShakeDuration = bdat.getMember("CameraShakeDuration");
}

float fn_7100230610(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBl_SkillCameraShakeDuration != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPBl_SkillCameraShakeDuration, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_Bl_Skill "OffsetPosX"
void initMPBl_SkillOffsetPosX(const CBdatWrapper& bdat) {
    s_memberMPBl_SkillOffsetPosX = bdat.getMember("OffsetPosX");
}

float fn_7100230710(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBl_SkillOffsetPosX != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPBl_SkillOffsetPosX, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_Bl_Skill "OffsetPosZ"
void initMPBl_SkillOffsetPosZ(const CBdatWrapper& bdat) {
    s_memberMPBl_SkillOffsetPosZ = bdat.getMember("OffsetPosZ");
}

float fn_7100230810(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBl_SkillOffsetPosZ != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPBl_SkillOffsetPosZ, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_Bl_Skill "OffsetPosY"
void initMPBl_SkillOffsetPosY(const CBdatWrapper& bdat) {
    s_memberMPBl_SkillOffsetPosY = bdat.getMember("OffsetPosY");
}

float fn_7100230910(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBl_SkillOffsetPosY != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPBl_SkillOffsetPosY, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_Bl_Skill "SPSkill", with its MP_Bl_Skill "Flag"
void initMPBl_SkillSPSkill(const CBdatWrapper& bdat) {
    s_memberMPBl_SkillSPSkillFlag = bdat.getMember("Flag");
    s_memberMPBl_SkillSPSkill = bdat.getMember("SPSkill");
}

bool getMPBl_SkillSPSkill(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBl_SkillSPSkillFlag != nullptr && s_memberMPBl_SkillSPSkill != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return bdat.getFlagVal(s_memberMPBl_SkillSPSkillFlag, id, s_memberMPBl_SkillSPSkill) != 0;
    }
    return false;
}

// MP_Bl_Skill "AttachElementalBall", with its MP_Bl_Skill "Flag"
void initMPBl_SkillAttachElementalBall(const CBdatWrapper& bdat) {
    s_memberMPBl_SkillAttachElementalBallFlag = bdat.getMember("Flag");
    s_memberMPBl_SkillAttachElementalBall = bdat.getMember("AttachElementalBall");
}

bool getMPBl_SkillAttachElementalBall(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBl_SkillAttachElementalBallFlag != nullptr && s_memberMPBl_SkillAttachElementalBall != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return bdat.getFlagVal(s_memberMPBl_SkillAttachElementalBallFlag, id, s_memberMPBl_SkillAttachElementalBall) != 0;
    }
    return false;
}

// MP_Bl_Skill "UseStrengthPower", with its MP_Bl_Skill "Flag"
void initMPBl_SkillUseStrengthPower(const CBdatWrapper& bdat) {
    s_memberMPBl_SkillUseStrengthPowerFlag = bdat.getMember("Flag");
    s_memberMPBl_SkillUseStrengthPower = bdat.getMember("UseStrengthPower");
}

bool getMPBl_SkillUseStrengthPower(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBl_SkillUseStrengthPowerFlag != nullptr && s_memberMPBl_SkillUseStrengthPower != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return bdat.getFlagVal(s_memberMPBl_SkillUseStrengthPowerFlag, id, s_memberMPBl_SkillUseStrengthPower) != 0;
    }
    return false;
}

// MP_Bl_Skill "FinalBlowOfSPSkill", with its MP_Bl_Skill "Flag"
void initMPBl_SkillFinalBlowOfSPSkill(const CBdatWrapper& bdat) {
    s_memberMPBl_SkillFinalBlowOfSPSkillFlag = bdat.getMember("Flag");
    s_memberMPBl_SkillFinalBlowOfSPSkill = bdat.getMember("FinalBlowOfSPSkill");
}

bool getMPBl_SkillFinalBlowOfSPSkill(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBl_SkillFinalBlowOfSPSkillFlag != nullptr && s_memberMPBl_SkillFinalBlowOfSPSkill != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return bdat.getFlagVal(s_memberMPBl_SkillFinalBlowOfSPSkillFlag, id, s_memberMPBl_SkillFinalBlowOfSPSkill) != 0;
    }
    return false;
}

// MP_Bl_Skill "AttackPower"
void initMPBl_SkillAttackPower(const CBdatWrapper& bdat) {
    s_memberMPBl_SkillAttackPower = bdat.getMember("AttackPower");
}

unsigned int fn_7100230A10(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBl_SkillAttackPower != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberMPBl_SkillAttackPower, id, 2);
    }
    return 0;
}

// MP_Bl_Skill "AttackRatio"
void initMPBl_SkillAttackRatio(const CBdatWrapper& bdat) {
    s_memberMPBl_SkillAttackRatio = bdat.getMember("AttackRatio");
}

float fn_7100230B20(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBl_SkillAttackRatio != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPBl_SkillAttackRatio, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_Bl_Skill "DownPower"
void initMPBl_SkillDownPower(const CBdatWrapper& bdat) {
    s_memberMPBl_SkillDownPower = bdat.getMember("DownPower");
}

unsigned int fn_7100230C20(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBl_SkillDownPower != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberMPBl_SkillDownPower, id, 2);
    }
    return 0;
}

// MP_Bl_Skill "DownRatio"
void initMPBl_SkillDownRatio(const CBdatWrapper& bdat) {
    s_memberMPBl_SkillDownRatio = bdat.getMember("DownRatio");
}

float fn_7100230D30(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBl_SkillDownRatio != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPBl_SkillDownRatio, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_Bl_Skill "HatePower"
void initMPBl_SkillHatePower(const CBdatWrapper& bdat) {
    s_memberMPBl_SkillHatePower = bdat.getMember("HatePower");
}

unsigned int fn_7100230E30(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBl_SkillHatePower != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberMPBl_SkillHatePower, id, 2);
    }
    return 0;
}

// MP_Bl_Skill "HateRatio"
void initMPBl_SkillHateRatio(const CBdatWrapper& bdat) {
    s_memberMPBl_SkillHateRatio = bdat.getMember("HateRatio");
}

float fn_7100230F40(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBl_SkillHateRatio != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPBl_SkillHateRatio, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_Bl_Skill "AttackRange"
void initMPBl_SkillAttackRange(const CBdatWrapper& bdat) {
    s_memberMPBl_SkillAttackRange = bdat.getMember("AttackRange");
}

float fn_7100231040(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBl_SkillAttackRange != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPBl_SkillAttackRange, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_Bl_Skill "MoveRadius"
void initMPBl_SkillMoveRadius(const CBdatWrapper& bdat) {
    s_memberMPBl_SkillMoveRadius = bdat.getMember("MoveRadius");
}

float fn_7100231140(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBl_SkillMoveRadius != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPBl_SkillMoveRadius, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_Bl_Skill "RootMotionBoxExtentsX"
void initMPBl_SkillRootMotionBoxExtentsX(const CBdatWrapper& bdat) {
    s_memberMPBl_SkillRootMotionBoxExtentsX = bdat.getMember("RootMotionBoxExtentsX");
}

float fn_7100231240(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBl_SkillRootMotionBoxExtentsX != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPBl_SkillRootMotionBoxExtentsX, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_Bl_Skill "RootMotionBoxExtentsY"
void initMPBl_SkillRootMotionBoxExtentsY(const CBdatWrapper& bdat) {
    s_memberMPBl_SkillRootMotionBoxExtentsY = bdat.getMember("RootMotionBoxExtentsY");
}

float fn_7100231340(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBl_SkillRootMotionBoxExtentsY != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPBl_SkillRootMotionBoxExtentsY, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_Bl_Skill "RootMotionBoxExtentsZ"
void initMPBl_SkillRootMotionBoxExtentsZ(const CBdatWrapper& bdat) {
    s_memberMPBl_SkillRootMotionBoxExtentsZ = bdat.getMember("RootMotionBoxExtentsZ");
}

float fn_7100231440(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBl_SkillRootMotionBoxExtentsZ != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPBl_SkillRootMotionBoxExtentsZ, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_Bl_Skill "RootMotionBoxOffsetX"
void initMPBl_SkillRootMotionBoxOffsetX(const CBdatWrapper& bdat) {
    s_memberMPBl_SkillRootMotionBoxOffsetX = bdat.getMember("RootMotionBoxOffsetX");
}

float fn_7100231540(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBl_SkillRootMotionBoxOffsetX != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPBl_SkillRootMotionBoxOffsetX, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_Bl_Skill "RootMotionBoxOffsetY"
void initMPBl_SkillRootMotionBoxOffsetY(const CBdatWrapper& bdat) {
    s_memberMPBl_SkillRootMotionBoxOffsetY = bdat.getMember("RootMotionBoxOffsetY");
}

float fn_7100231640(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBl_SkillRootMotionBoxOffsetY != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPBl_SkillRootMotionBoxOffsetY, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_Bl_Skill "RootMotionBoxOffsetZ"
void initMPBl_SkillRootMotionBoxOffsetZ(const CBdatWrapper& bdat) {
    s_memberMPBl_SkillRootMotionBoxOffsetZ = bdat.getMember("RootMotionBoxOffsetZ");
}

float fn_7100231740(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBl_SkillRootMotionBoxOffsetZ != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPBl_SkillRootMotionBoxOffsetZ, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_Bl_Skill "FeverGaugeValue"
void initMPBl_SkillFeverGaugeValue(const CBdatWrapper& bdat) {
    s_memberMPBl_SkillFeverGaugeValue = bdat.getMember("FeverGaugeValue");
}

unsigned int fn_7100231840(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBl_SkillFeverGaugeValue != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberMPBl_SkillFeverGaugeValue, id, 2);
    }
    return 0;
}

// MP_Bl_Skill "RoleSkillValue"
void initMPBl_SkillRoleSkillValue(const CBdatWrapper& bdat) {
    s_memberMPBl_SkillRoleSkillValue = bdat.getMember("RoleSkillValue");
}

unsigned int fn_7100231950(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBl_SkillRoleSkillValue != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberMPBl_SkillRoleSkillValue, id, 2);
    }
    return 0;
}

// MP_Bl_Skill "SPSkillValue"
void initMPBl_SkillSPSkillValue(const CBdatWrapper& bdat) {
    s_memberMPBl_SkillSPSkillValue = bdat.getMember("SPSkillValue");
}

unsigned int fn_7100231A60(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBl_SkillSPSkillValue != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberMPBl_SkillSPSkillValue, id, 2);
    }
    return 0;
}

// MP_Bl_Skill "SPSkillValueByFeverTime"
void initMPBl_SkillSPSkillValueByFeverTime(const CBdatWrapper& bdat) {
    s_memberMPBl_SkillSPSkillValueByFeverTime = bdat.getMember("SPSkillValueByFeverTime");
}

unsigned int fn_7100231B70(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBl_SkillSPSkillValueByFeverTime != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberMPBl_SkillSPSkillValueByFeverTime, id, 2);
    }
    return 0;
}

// MP_Bl_Skill "HitType"
void initMPBl_SkillHitType(const CBdatWrapper& bdat) {
    s_memberMPBl_SkillHitType = bdat.getMember("HitType");
}

unsigned int fn_7100231C80(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPBl_SkillHitType != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned char)bdat.getValCheck(s_memberMPBl_SkillHitType, id, 1);
    }
    return 0;
}

// MP_En_Skill "ColliderShape"
void initMPEn_SkillColliderShape(const CBdatWrapper& bdat) {
    s_memberMPEn_SkillColliderShape = bdat.getMember("ColliderShape");
}

unsigned int fn_7100231D90(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPEn_SkillColliderShape != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned char)bdat.getValCheck(s_memberMPEn_SkillColliderShape, id, 1);
    }
    return 0;
}

// MP_En_Skill "ColliderID"
void initMPEn_SkillColliderID(const CBdatWrapper& bdat) {
    s_memberMPEn_SkillColliderID = bdat.getMember("ColliderID");
}

unsigned int fn_7100231EA0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPEn_SkillColliderID != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberMPEn_SkillColliderID, id, 2);
    }
    return 0;
}

// MP_En_Skill "ColliderBeginTime"
void initMPEn_SkillColliderBeginTime(const CBdatWrapper& bdat) {
    s_memberMPEn_SkillColliderBeginTime = bdat.getMember("ColliderBeginTime");
}

float fn_7100231FB0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPEn_SkillColliderBeginTime != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPEn_SkillColliderBeginTime, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_En_Skill "ColliderLifeTime"
void initMPEn_SkillColliderLifeTime(const CBdatWrapper& bdat) {
    s_memberMPEn_SkillColliderLifeTime = bdat.getMember("ColliderLifeTime");
}

float fn_71002320B0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPEn_SkillColliderLifeTime != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPEn_SkillColliderLifeTime, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_En_Skill "HitInterval"
void initMPEn_SkillHitInterval(const CBdatWrapper& bdat) {
    s_memberMPEn_SkillHitInterval = bdat.getMember("HitInterval");
}

float fn_71002321B0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPEn_SkillHitInterval != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPEn_SkillHitInterval, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_En_Skill "AttackType" (no getter is left: none reads it)
void initMPEn_SkillAttackType(const CBdatWrapper& bdat) {
    s_memberMPEn_SkillAttackType = bdat.getMember("AttackType");
}

// MP_En_Skill "BulletID"
void initMPEn_SkillBulletID(const CBdatWrapper& bdat) {
    s_memberMPEn_SkillBulletID = bdat.getMember("BulletID");
}

unsigned int fn_71002322B0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPEn_SkillBulletID != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberMPEn_SkillBulletID, id, 2);
    }
    return 0;
}

// MP_En_Skill "EfpType" (no getter is left: none reads it)
void initMPEn_SkillEfpType(const CBdatWrapper& bdat) {
    s_memberMPEn_SkillEfpType = bdat.getMember("EfpType");
}

// MP_En_Skill "HitEff"
void initMPEn_SkillHitEff(const CBdatWrapper& bdat) {
    s_memberMPEn_SkillHitEff = bdat.getMember("HitEff");
}

unsigned int fn_71002323C0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPEn_SkillHitEff != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberMPEn_SkillHitEff, id, 2);
    }
    return 0;
}

// MP_En_Skill "HitStopDuration"
void initMPEn_SkillHitStopDuration(const CBdatWrapper& bdat) {
    s_memberMPEn_SkillHitStopDuration = bdat.getMember("HitStopDuration");
}

float fn_71002324D0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPEn_SkillHitStopDuration != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPEn_SkillHitStopDuration, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_En_Skill "KnockBackDistance"
void initMPEn_SkillKnockBackDistance(const CBdatWrapper& bdat) {
    s_memberMPEn_SkillKnockBackDistance = bdat.getMember("KnockBackDistance");
}

float fn_71002325D0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPEn_SkillKnockBackDistance != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPEn_SkillKnockBackDistance, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_En_Skill "KnockBackDuration"
void initMPEn_SkillKnockBackDuration(const CBdatWrapper& bdat) {
    s_memberMPEn_SkillKnockBackDuration = bdat.getMember("KnockBackDuration");
}

float fn_71002326D0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPEn_SkillKnockBackDuration != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPEn_SkillKnockBackDuration, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_En_Skill "BlowAwayDuration"
void initMPEn_SkillBlowAwayDuration(const CBdatWrapper& bdat) {
    s_memberMPEn_SkillBlowAwayDuration = bdat.getMember("BlowAwayDuration");
}

float fn_71002327D0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPEn_SkillBlowAwayDuration != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPEn_SkillBlowAwayDuration, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_En_Skill "CameraShakeMagunitudeX"
void initMPEn_SkillCameraShakeMagunitudeX(const CBdatWrapper& bdat) {
    s_memberMPEn_SkillCameraShakeMagunitudeX = bdat.getMember("CameraShakeMagunitudeX");
}

float fn_71002328D0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPEn_SkillCameraShakeMagunitudeX != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPEn_SkillCameraShakeMagunitudeX, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_En_Skill "CameraShakeMagunitudeY"
void initMPEn_SkillCameraShakeMagunitudeY(const CBdatWrapper& bdat) {
    s_memberMPEn_SkillCameraShakeMagunitudeY = bdat.getMember("CameraShakeMagunitudeY");
}

float fn_71002329D0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPEn_SkillCameraShakeMagunitudeY != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPEn_SkillCameraShakeMagunitudeY, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_En_Skill "CameraShakeMagunitudeZ"
void initMPEn_SkillCameraShakeMagunitudeZ(const CBdatWrapper& bdat) {
    s_memberMPEn_SkillCameraShakeMagunitudeZ = bdat.getMember("CameraShakeMagunitudeZ");
}

float fn_7100232AD0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPEn_SkillCameraShakeMagunitudeZ != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPEn_SkillCameraShakeMagunitudeZ, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_En_Skill "CameraShakeInterval"
void initMPEn_SkillCameraShakeInterval(const CBdatWrapper& bdat) {
    s_memberMPEn_SkillCameraShakeInterval = bdat.getMember("CameraShakeInterval");
}

float fn_7100232BD0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPEn_SkillCameraShakeInterval != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPEn_SkillCameraShakeInterval, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_En_Skill "CameraShakeDuration"
void initMPEn_SkillCameraShakeDuration(const CBdatWrapper& bdat) {
    s_memberMPEn_SkillCameraShakeDuration = bdat.getMember("CameraShakeDuration");
}

float fn_7100232CD0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPEn_SkillCameraShakeDuration != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPEn_SkillCameraShakeDuration, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_En_Skill "OffsetPosX"
void initMPEn_SkillOffsetPosX(const CBdatWrapper& bdat) {
    s_memberMPEn_SkillOffsetPosX = bdat.getMember("OffsetPosX");
}

float fn_7100232DD0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPEn_SkillOffsetPosX != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPEn_SkillOffsetPosX, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_En_Skill "OffsetPosY"
void initMPEn_SkillOffsetPosY(const CBdatWrapper& bdat) {
    s_memberMPEn_SkillOffsetPosY = bdat.getMember("OffsetPosY");
}

float fn_7100232ED0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPEn_SkillOffsetPosY != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPEn_SkillOffsetPosY, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_En_Skill "OffsetPosZ"
void initMPEn_SkillOffsetPosZ(const CBdatWrapper& bdat) {
    s_memberMPEn_SkillOffsetPosZ = bdat.getMember("OffsetPosZ");
}

float fn_7100232FD0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPEn_SkillOffsetPosZ != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPEn_SkillOffsetPosZ, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_En_Skill "UseStrengthPower", with its MP_En_Skill "Flag"
void initMPEn_SkillUseStrengthPower(const CBdatWrapper& bdat) {
    s_memberMPEn_SkillUseStrengthPowerFlag = bdat.getMember("Flag");
    s_memberMPEn_SkillUseStrengthPower = bdat.getMember("UseStrengthPower");
}

bool getMPEn_SkillUseStrengthPower(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPEn_SkillUseStrengthPowerFlag != nullptr && s_memberMPEn_SkillUseStrengthPower != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return bdat.getFlagVal(s_memberMPEn_SkillUseStrengthPowerFlag, id, s_memberMPEn_SkillUseStrengthPower) != 0;
    }
    return false;
}

// MP_En_Skill "AttackPower"
void initMPEn_SkillAttackPower(const CBdatWrapper& bdat) {
    s_memberMPEn_SkillAttackPower = bdat.getMember("AttackPower");
}

float fn_71002330D0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPEn_SkillAttackPower != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPEn_SkillAttackPower, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_En_Skill "AttackRatio"
void initMPEn_SkillAttackRatio(const CBdatWrapper& bdat) {
    s_memberMPEn_SkillAttackRatio = bdat.getMember("AttackRatio");
}

float fn_71002331D0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPEn_SkillAttackRatio != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPEn_SkillAttackRatio, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_En_Skill "AttackRange"
void initMPEn_SkillAttackRange(const CBdatWrapper& bdat) {
    s_memberMPEn_SkillAttackRange = bdat.getMember("AttackRange");
}

float fn_71002332D0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPEn_SkillAttackRange != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPEn_SkillAttackRange, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_En_Skill "MoveRadius"
void initMPEn_SkillMoveRadius(const CBdatWrapper& bdat) {
    s_memberMPEn_SkillMoveRadius = bdat.getMember("MoveRadius");
}

float fn_71002333D0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPEn_SkillMoveRadius != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPEn_SkillMoveRadius, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_En_Skill "RootMotionBoxExtentsX"
void initMPEn_SkillRootMotionBoxExtentsX(const CBdatWrapper& bdat) {
    s_memberMPEn_SkillRootMotionBoxExtentsX = bdat.getMember("RootMotionBoxExtentsX");
}

float fn_71002334D0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPEn_SkillRootMotionBoxExtentsX != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPEn_SkillRootMotionBoxExtentsX, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_En_Skill "RootMotionBoxExtentsY"
void initMPEn_SkillRootMotionBoxExtentsY(const CBdatWrapper& bdat) {
    s_memberMPEn_SkillRootMotionBoxExtentsY = bdat.getMember("RootMotionBoxExtentsY");
}

float fn_71002335D0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPEn_SkillRootMotionBoxExtentsY != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPEn_SkillRootMotionBoxExtentsY, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_En_Skill "RootMotionBoxExtentsZ"
void initMPEn_SkillRootMotionBoxExtentsZ(const CBdatWrapper& bdat) {
    s_memberMPEn_SkillRootMotionBoxExtentsZ = bdat.getMember("RootMotionBoxExtentsZ");
}

float fn_71002336D0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPEn_SkillRootMotionBoxExtentsZ != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPEn_SkillRootMotionBoxExtentsZ, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_En_Skill "RootMotionBoxOffsetX"
void initMPEn_SkillRootMotionBoxOffsetX(const CBdatWrapper& bdat) {
    s_memberMPEn_SkillRootMotionBoxOffsetX = bdat.getMember("RootMotionBoxOffsetX");
}

float fn_71002337D0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPEn_SkillRootMotionBoxOffsetX != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPEn_SkillRootMotionBoxOffsetX, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_En_Skill "RootMotionBoxOffsetY"
void initMPEn_SkillRootMotionBoxOffsetY(const CBdatWrapper& bdat) {
    s_memberMPEn_SkillRootMotionBoxOffsetY = bdat.getMember("RootMotionBoxOffsetY");
}

float fn_71002338D0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPEn_SkillRootMotionBoxOffsetY != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPEn_SkillRootMotionBoxOffsetY, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_En_Skill "RootMotionBoxOffsetZ"
void initMPEn_SkillRootMotionBoxOffsetZ(const CBdatWrapper& bdat) {
    s_memberMPEn_SkillRootMotionBoxOffsetZ = bdat.getMember("RootMotionBoxOffsetZ");
}

float fn_71002339D0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPEn_SkillRootMotionBoxOffsetZ != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPEn_SkillRootMotionBoxOffsetZ, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_En_Skill "HitType" (no getter is left: none reads it)
void initMPEn_SkillHitType(const CBdatWrapper& bdat) {
    s_memberMPEn_SkillHitType = bdat.getMember("HitType");
}

// MP_En_Skill "HitSeSlot" (no getter is left: none reads it)
void initMPEn_SkillHitSeSlot(const CBdatWrapper& bdat) {
    s_memberMPEn_SkillHitSeSlot = bdat.getMember("HitSeSlot");
}

// MP_En_Skill "Atr"
void initMPEn_SkillAtr(const CBdatWrapper& bdat) {
    s_memberMPEn_SkillAtr = bdat.getMember("Atr");
}

unsigned int fn_7100233AD0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPEn_SkillAtr != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned char)bdat.getValCheck(s_memberMPEn_SkillAtr, id, 1);
    }
    return 0;
}

// MP_CollectionMission "Complete", with its MP_CollectionMission "Flag"
void initMPCollectionMissionComplete(const CBdatWrapper& bdat) {
    s_memberMPCollectionMissionCompleteFlag = bdat.getMember("Flag");
    s_memberMPCollectionMissionComplete = bdat.getMember("Complete");
}

bool getMPCollectionMissionComplete(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPCollectionMissionCompleteFlag != nullptr && s_memberMPCollectionMissionComplete != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return bdat.getFlagVal(s_memberMPCollectionMissionCompleteFlag, id, s_memberMPCollectionMissionComplete) != 0;
    }
    return false;
}

// MP_CollectionMission "Item_1"
void initMPCollectionMissionItem_1(const CBdatWrapper& bdat) {
    s_memberMPCollectionMissionItem_1 = bdat.getMember("Item_1");
}

unsigned int fn_7100233BE0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPCollectionMissionItem_1 != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberMPCollectionMissionItem_1, id, 2);
    }
    return 0;
}

// MP_CollectionMission "Item_1_Value"
void initMPCollectionMissionItem_1_Value(const CBdatWrapper& bdat) {
    s_memberMPCollectionMissionItem_1_Value = bdat.getMember("Item_1_Value");
}

unsigned int fn_7100233CF0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPCollectionMissionItem_1_Value != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned char)bdat.getValCheck(s_memberMPCollectionMissionItem_1_Value, id, 1);
    }
    return 0;
}

// MP_CollectionMission "Item_2"
void initMPCollectionMissionItem_2(const CBdatWrapper& bdat) {
    s_memberMPCollectionMissionItem_2 = bdat.getMember("Item_2");
}

unsigned int fn_7100233E00(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPCollectionMissionItem_2 != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberMPCollectionMissionItem_2, id, 2);
    }
    return 0;
}

// MP_CollectionMission "Item_2_Value"
void initMPCollectionMissionItem_2_Value(const CBdatWrapper& bdat) {
    s_memberMPCollectionMissionItem_2_Value = bdat.getMember("Item_2_Value");
}

unsigned int fn_7100233F10(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPCollectionMissionItem_2_Value != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned char)bdat.getValCheck(s_memberMPCollectionMissionItem_2_Value, id, 1);
    }
    return 0;
}

// MP_CollectionMission "Item_3"
void initMPCollectionMissionItem_3(const CBdatWrapper& bdat) {
    s_memberMPCollectionMissionItem_3 = bdat.getMember("Item_3");
}

unsigned int fn_7100234020(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPCollectionMissionItem_3 != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberMPCollectionMissionItem_3, id, 2);
    }
    return 0;
}

// MP_CollectionMission "Item_3_Value"
void initMPCollectionMissionItem_3_Value(const CBdatWrapper& bdat) {
    s_memberMPCollectionMissionItem_3_Value = bdat.getMember("Item_3_Value");
}

unsigned int fn_7100234130(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPCollectionMissionItem_3_Value != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned char)bdat.getValCheck(s_memberMPCollectionMissionItem_3_Value, id, 1);
    }
    return 0;
}

// MP_DefenseMission "DefObjID"
void initMPDefenseMissionDefObjID(const CBdatWrapper& bdat) {
    s_memberMPDefenseMissionDefObjID = bdat.getMember("DefObjID");
}

const char* fn_7100234240(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPDefenseMissionDefObjID != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (const char*)bdat.getValCheck(s_memberMPDefenseMissionDefObjID, id, 7);
    }
    return nullptr;
}

// MP_DefenseMission "DefObjType"
void initMPDefenseMissionDefObjType(const CBdatWrapper& bdat) {
    s_memberMPDefenseMissionDefObjType = bdat.getMember("DefObjType");
}

unsigned int fn_7100234370(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPDefenseMissionDefObjType != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberMPDefenseMissionDefObjType, id, 2);
    }
    return 0;
}

// MP_DefenseMission "RSC_ID"
void initMPDefenseMissionRSC_ID(const CBdatWrapper& bdat) {
    s_memberMPDefenseMissionRSC_ID = bdat.getMember("RSC_ID");
}

unsigned int fn_7100234480(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPDefenseMissionRSC_ID != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberMPDefenseMissionRSC_ID, id, 2);
    }
    return 0;
}

// MP_DefenseMission "ObjHP"
void initMPDefenseMissionObjHP(const CBdatWrapper& bdat) {
    s_memberMPDefenseMissionObjHP = bdat.getMember("ObjHP");
}

unsigned int fn_7100234590(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPDefenseMissionObjHP != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberMPDefenseMissionObjHP, id, 2);
    }
    return 0;
}

// MP_DefenseMission "Hate"
void initMPDefenseMissionHate(const CBdatWrapper& bdat) {
    s_memberMPDefenseMissionHate = bdat.getMember("Hate");
}

unsigned int fn_71002346A0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPDefenseMissionHate != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberMPDefenseMissionHate, id, 2);
    }
    return 0;
}

// MP_DefenseMission "ColliderShape"
void initMPDefenseMissionColliderShape(const CBdatWrapper& bdat) {
    s_memberMPDefenseMissionColliderShape = bdat.getMember("ColliderShape");
}

unsigned int fn_71002347B0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPDefenseMissionColliderShape != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned char)bdat.getValCheck(s_memberMPDefenseMissionColliderShape, id, 1);
    }
    return 0;
}

// MP_DefenseMission "ColliderID"
void initMPDefenseMissionColliderID(const CBdatWrapper& bdat) {
    s_memberMPDefenseMissionColliderID = bdat.getMember("ColliderID");
}

unsigned int fn_71002348C0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPDefenseMissionColliderID != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberMPDefenseMissionColliderID, id, 2);
    }
    return 0;
}

// MP_DefenseMission "ColliderOffsetX"
void initMPDefenseMissionColliderOffsetX(const CBdatWrapper& bdat) {
    s_memberMPDefenseMissionColliderOffsetX = bdat.getMember("ColliderOffsetX");
}

float fn_71002349D0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPDefenseMissionColliderOffsetX != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPDefenseMissionColliderOffsetX, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_DefenseMission "ColliderOffsetY"
void initMPDefenseMissionColliderOffsetY(const CBdatWrapper& bdat) {
    s_memberMPDefenseMissionColliderOffsetY = bdat.getMember("ColliderOffsetY");
}

float fn_7100234AD0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPDefenseMissionColliderOffsetY != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPDefenseMissionColliderOffsetY, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_DefenseMission "ColliderOffsetZ"
void initMPDefenseMissionColliderOffsetZ(const CBdatWrapper& bdat) {
    s_memberMPDefenseMissionColliderOffsetZ = bdat.getMember("ColliderOffsetZ");
}

float fn_7100234BD0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPDefenseMissionColliderOffsetZ != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberMPDefenseMissionColliderOffsetZ, id, 8);
        return val.value;
    }
    return 0.0f;
}

// MP_MissionList "MerMissionID"
void initMPMissionListMerMissionID(const CBdatWrapper& bdat) {
    s_memberMPMissionListMerMissionID = bdat.getMember("MerMissionID");
}

unsigned int fn_7100234CD0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPMissionListMerMissionID != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberMPMissionListMerMissionID, id, 2);
    }
    return 0;
}

// MP_MissionList "Weather"
void initMPMissionListWeather(const CBdatWrapper& bdat) {
    s_memberMPMissionListWeather = bdat.getMember("Weather");
}

unsigned int fn_7100234DE0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPMissionListWeather != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned char)bdat.getValCheck(s_memberMPMissionListWeather, id, 1);
    }
    return 0;
}

// MP_MissionList "MapJump"
void initMPMissionListMapJump(const CBdatWrapper& bdat) {
    s_memberMPMissionListMapJump = bdat.getMember("MapJump");
}

unsigned int fn_7100234EF0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPMissionListMapJump != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberMPMissionListMapJump, id, 2);
    }
    return 0;
}

// MP_MissionList "CollectionMissionID"
void initMPMissionListCollectionMissionID(const CBdatWrapper& bdat) {
    s_memberMPMissionListCollectionMissionID = bdat.getMember("CollectionMissionID");
}

unsigned int fn_7100235000(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPMissionListCollectionMissionID != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberMPMissionListCollectionMissionID, id, 2);
    }
    return 0;
}

// MP_MissionList "DefenseMissionID"
void initMPMissionListDefenseMissionID(const CBdatWrapper& bdat) {
    s_memberMPMissionListDefenseMissionID = bdat.getMember("DefenseMissionID");
}

unsigned int fn_7100235110(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPMissionListDefenseMissionID != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberMPMissionListDefenseMissionID, id, 2);
    }
    return 0;
}

// MP_MissionList "MSG_ID"
void initMPMissionListMSG_ID(const CBdatWrapper& bdat) {
    s_memberMPMissionListMSG_ID = bdat.getMember("MSG_ID");
}

unsigned int fn_7100235220(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPMissionListMSG_ID != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberMPMissionListMSG_ID, id, 2);
    }
    return 0;
}

// MP_MissionList "Summary"
void initMPMissionListSummary(const CBdatWrapper& bdat) {
    s_memberMPMissionListSummary = bdat.getMember("Summary");
}

unsigned int fn_7100235330(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPMissionListSummary != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberMPMissionListSummary, id, 2);
    }
    return 0;
}

// MP_MissionList "RewardCoeff"
void initMPMissionListRewardCoeff(const CBdatWrapper& bdat) {
    s_memberMPMissionListRewardCoeff = bdat.getMember("RewardCoeff");
}

unsigned int fn_7100235440(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPMissionListRewardCoeff != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberMPMissionListRewardCoeff, id, 2);
    }
    return 0;
}

// MP_MissionList "ItemID1"
void initMPMissionListItemID1(const CBdatWrapper& bdat) {
    s_memberMPMissionListItemID1 = bdat.getMember("ItemID1");
}

unsigned int fn_7100235550(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPMissionListItemID1 != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberMPMissionListItemID1, id, 2);
    }
    return 0;
}

// MP_MissionList "ItemNumber1"
void initMPMissionListItemNumber1(const CBdatWrapper& bdat) {
    s_memberMPMissionListItemNumber1 = bdat.getMember("ItemNumber1");
}

unsigned int fn_7100235660(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPMissionListItemNumber1 != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned char)bdat.getValCheck(s_memberMPMissionListItemNumber1, id, 1);
    }
    return 0;
}

// MP_MissionList "PurposeID"
void initMPMissionListPurposeID(const CBdatWrapper& bdat) {
    s_memberMPMissionListPurposeID = bdat.getMember("PurposeID");
}

unsigned int fn_7100235770(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPMissionListPurposeID != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberMPMissionListPurposeID, id, 2);
    }
    return 0;
}

// MP_MissionList "FSkillID1"
void initMPMissionListFSkillID1(const CBdatWrapper& bdat) {
    s_memberMPMissionListFSkillID1 = bdat.getMember("FSkillID1");
}

unsigned int fn_7100235880(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPMissionListFSkillID1 != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberMPMissionListFSkillID1, id, 2);
    }
    return 0;
}

// MP_MissionList "FSkillID2"
void initMPMissionListFSkillID2(const CBdatWrapper& bdat) {
    s_memberMPMissionListFSkillID2 = bdat.getMember("FSkillID2");
}

unsigned int fn_7100235990(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPMissionListFSkillID2 != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberMPMissionListFSkillID2, id, 2);
    }
    return 0;
}

// MP_MissionList "FSkillID3"
void initMPMissionListFSkillID3(const CBdatWrapper& bdat) {
    s_memberMPMissionListFSkillID3 = bdat.getMember("FSkillID3");
}

unsigned int fn_7100235AA0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPMissionListFSkillID3 != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberMPMissionListFSkillID3, id, 2);
    }
    return 0;
}

GfBdatMP::GfBdatMP() {
    m_fpMP_Common = nullptr;
    m_fpMP_Camera = nullptr;
    m_fpMP_Movement = nullptr;
    m_fpMP_Formation = nullptr;
    m_fpMP_Collider_Box = nullptr;
    m_fpMP_Collider_Sphere = nullptr;
    m_fpMP_Collider_Capsule = nullptr;
    m_fpMP_Bullet = nullptr;
    m_fpMP_BulletEffect = nullptr;
    m_fpMP_Bl_Skill = nullptr;
    m_fpMP_En_Skill = nullptr;
    m_fpMP_CollectionMission = nullptr;
    m_fpMP_DefenseMission = nullptr;
    m_fpMP_MissionList = nullptr;
    bdatRefresh();
}

GfBdatMP::~GfBdatMP() {
    fn_7100235C60();
}

// destroys the tables' wrappers (the role of GfBdatBlade::destroyFP)
void GfBdatMP::fn_7100235C60() {
    if (m_fpMP_Common != nullptr) {
        delete m_fpMP_Common;
        m_fpMP_Common = nullptr;
    }
    if (m_fpMP_Camera != nullptr) {
        delete m_fpMP_Camera;
        m_fpMP_Camera = nullptr;
    }
    if (m_fpMP_Movement != nullptr) {
        delete m_fpMP_Movement;
        m_fpMP_Movement = nullptr;
    }
    if (m_fpMP_Formation != nullptr) {
        delete m_fpMP_Formation;
        m_fpMP_Formation = nullptr;
    }
    if (m_fpMP_Collider_Box != nullptr) {
        delete m_fpMP_Collider_Box;
        m_fpMP_Collider_Box = nullptr;
    }
    if (m_fpMP_Collider_Sphere != nullptr) {
        delete m_fpMP_Collider_Sphere;
        m_fpMP_Collider_Sphere = nullptr;
    }
    if (m_fpMP_Collider_Capsule != nullptr) {
        delete m_fpMP_Collider_Capsule;
        m_fpMP_Collider_Capsule = nullptr;
    }
    if (m_fpMP_Bullet != nullptr) {
        delete m_fpMP_Bullet;
        m_fpMP_Bullet = nullptr;
    }
    if (m_fpMP_BulletEffect != nullptr) {
        delete m_fpMP_BulletEffect;
        m_fpMP_BulletEffect = nullptr;
    }
    if (m_fpMP_Bl_Skill != nullptr) {
        delete m_fpMP_Bl_Skill;
        m_fpMP_Bl_Skill = nullptr;
    }
    if (m_fpMP_En_Skill != nullptr) {
        delete m_fpMP_En_Skill;
        m_fpMP_En_Skill = nullptr;
    }
    if (m_fpMP_CollectionMission != nullptr) {
        delete m_fpMP_CollectionMission;
        m_fpMP_CollectionMission = nullptr;
    }
    if (m_fpMP_DefenseMission != nullptr) {
        delete m_fpMP_DefenseMission;
        m_fpMP_DefenseMission = nullptr;
    }
    if (m_fpMP_MissionList != nullptr) {
        delete m_fpMP_MissionList;
        m_fpMP_MissionList = nullptr;
    }
}

// opens the tables (the role of GfBdatBlade::createFP)
void GfBdatMP::fn_71002363A0() {
    m_fpMP_Common = new (getAllocator(ALLOCATOR(1)), GF_NEW_FILE, GF_NEW_LINE, 8) CBdatWrapper(GfDataBdat::getFP(BDAT_MP_Common));
    m_fpMP_Camera = new (getAllocator(ALLOCATOR(1)), GF_NEW_FILE, GF_NEW_LINE, 8) CBdatWrapper(GfDataBdat::getFP(BDAT_MP_Camera));
    m_fpMP_Movement = new (getAllocator(ALLOCATOR(1)), GF_NEW_FILE, GF_NEW_LINE, 8) CBdatWrapper(GfDataBdat::getFP(BDAT_MP_Movement));
    m_fpMP_Formation = new (getAllocator(ALLOCATOR(1)), GF_NEW_FILE, GF_NEW_LINE, 8) CBdatWrapper(GfDataBdat::getFP(BDAT_MP_Formation));
    m_fpMP_Collider_Box = new (getAllocator(ALLOCATOR(1)), GF_NEW_FILE, GF_NEW_LINE, 8) CBdatWrapper(GfDataBdat::getFP(BDAT_MP_Collider_Box));
    m_fpMP_Collider_Sphere = new (getAllocator(ALLOCATOR(1)), GF_NEW_FILE, GF_NEW_LINE, 8) CBdatWrapper(GfDataBdat::getFP(BDAT_MP_Collider_Sphere));
    m_fpMP_Collider_Capsule = new (getAllocator(ALLOCATOR(1)), GF_NEW_FILE, GF_NEW_LINE, 8) CBdatWrapper(GfDataBdat::getFP(BDAT_MP_Collider_Capsule));
    m_fpMP_Bullet = new (getAllocator(ALLOCATOR(1)), GF_NEW_FILE, GF_NEW_LINE, 8) CBdatWrapper(GfDataBdat::getFP(BDAT_MP_Bullet));
    m_fpMP_BulletEffect = new (getAllocator(ALLOCATOR(1)), GF_NEW_FILE, GF_NEW_LINE, 8) CBdatWrapper(GfDataBdat::getFP(BDAT_MP_BulletEffect));
    m_fpMP_Bl_Skill = new (getAllocator(ALLOCATOR(1)), GF_NEW_FILE, GF_NEW_LINE, 8) CBdatWrapper(GfDataBdat::getFP(BDAT_MP_Bl_Skill));
    m_fpMP_En_Skill = new (getAllocator(ALLOCATOR(1)), GF_NEW_FILE, GF_NEW_LINE, 8) CBdatWrapper(GfDataBdat::getFP(BDAT_MP_En_Skill));
    m_fpMP_CollectionMission = new (getAllocator(ALLOCATOR(1)), GF_NEW_FILE, GF_NEW_LINE, 8) CBdatWrapper(GfDataBdat::getFP(BDAT_MP_CollectionMission));
    m_fpMP_DefenseMission = new (getAllocator(ALLOCATOR(1)), GF_NEW_FILE, GF_NEW_LINE, 8) CBdatWrapper(GfDataBdat::getFP(BDAT_MP_DefenseMission));
    m_fpMP_MissionList = new (getAllocator(ALLOCATOR(1)), GF_NEW_FILE, GF_NEW_LINE, 8) CBdatWrapper(GfDataBdat::getFP(BDAT_MP_MissionList));
}

void GfBdatMP::bdatRefresh() {
    fn_7100235C60();
    fn_71002363A0();
    initMPMovementBladeMoveAccel(*m_fpMP_Movement);
    initMPMovementBladeMoveBrake(*m_fpMP_Movement);
    initMPMovementBladeMoveSpeedMin(*m_fpMP_Movement);
    initMPMovementBladeMoveSpeedMaxRev(*m_fpMP_Movement);
    initMPMovementBladeAngularSpeedMin(*m_fpMP_Movement);
    initMPMovementBladeAngularSpeedMax(*m_fpMP_Movement);
    initMPMovementEnemyMoveAccel(*m_fpMP_Movement);
    initMPMovementEnemyMoveBrake(*m_fpMP_Movement);
    initMPMovementEnemyMoveSpeedMin(*m_fpMP_Movement);
    initMPMovementEnemyMoveSpeedMaxRev(*m_fpMP_Movement);
    initMPMovementEnemyAngularSpeedMin(*m_fpMP_Movement);
    initMPMovementEnemyAngularSpeedMax(*m_fpMP_Movement);
    initMPFormationOffsetBladePosX(*m_fpMP_Formation);
    initMPFormationOffsetBladeRotY(*m_fpMP_Formation);
    initMPFormationOffsetBladePosZ(*m_fpMP_Formation);
    initMPCollider_BoxSizeX(*m_fpMP_Collider_Box);
    initMPCollider_BoxSizeY(*m_fpMP_Collider_Box);
    initMPCollider_BoxSizeZ(*m_fpMP_Collider_Box);
    initMPCollider_CapsuleHeight(*m_fpMP_Collider_Capsule);
    initMPCollider_CapsuleRadius(*m_fpMP_Collider_Capsule);
    initMPCollider_SphereRadius(*m_fpMP_Collider_Sphere);
    initMPBulletBulletEffectID(*m_fpMP_Bullet);
    initMPBulletOneShot(*m_fpMP_Bullet);
    initMPBulletGravity(*m_fpMP_Bullet);
    initMPBulletTarget(*m_fpMP_Bullet);
    initMPBulletPlane(*m_fpMP_Bullet);
    initMPBulletHoming(*m_fpMP_Bullet);
    initMPBulletLifeTime(*m_fpMP_Bullet);
    initMPBulletVelocityX(*m_fpMP_Bullet);
    initMPBulletVelocityY(*m_fpMP_Bullet);
    initMPBulletVelocityZ(*m_fpMP_Bullet);
    initMPBulletAccelerationX(*m_fpMP_Bullet);
    initMPBulletAccelerationY(*m_fpMP_Bullet);
    initMPBulletAccelerationZ(*m_fpMP_Bullet);
    initMPBulletPositionX(*m_fpMP_Bullet);
    initMPBulletPositionY(*m_fpMP_Bullet);
    initMPBulletPositionZ(*m_fpMP_Bullet);
    initMPBulletEfpType(*m_fpMP_Bullet);
    initMPBulletEfp1(*m_fpMP_Bullet);
    initMPBulletRotationX(*m_fpMP_Bullet);
    initMPBulletRotationY(*m_fpMP_Bullet);
    initMPBulletHomingSensingRadian(*m_fpMP_Bullet);
    initMPBulletHomingTrackingRadian(*m_fpMP_Bullet);
    initMPBulletHomingTime(*m_fpMP_Bullet);
    initMPBulletEffectAtr(*m_fpMP_BulletEffect);
    initMPBulletEffectEffPack(*m_fpMP_BulletEffect);
    initMPBulletEffectWpnType(*m_fpMP_BulletEffect);
    initMPBulletEffectMuzzle(*m_fpMP_BulletEffect);
    initMPBulletEffectBullet(*m_fpMP_BulletEffect);
    initMPBulletEffectImpact(*m_fpMP_BulletEffect);
    initMPBulletEffectMuzzleScale(*m_fpMP_BulletEffect);
    initMPBulletEffectBulletScale(*m_fpMP_BulletEffect);
    initMPBulletEffectImpactScale(*m_fpMP_BulletEffect);
    initMPBulletEffectMuzSePack(*m_fpMP_BulletEffect);
    initMPBulletEffectMuzSeSlot(*m_fpMP_BulletEffect);
    initMPBulletEffectImpSePack(*m_fpMP_BulletEffect);
    initMPBulletEffectImpSeSlot(*m_fpMP_BulletEffect);
    initMPBl_SkillColliderShape(*m_fpMP_Bl_Skill);
    initMPBl_SkillColliderID(*m_fpMP_Bl_Skill);
    initMPBl_SkillColliderBeginTime(*m_fpMP_Bl_Skill);
    initMPBl_SkillColliderLifeTime(*m_fpMP_Bl_Skill);
    initMPBl_SkillHitInterval(*m_fpMP_Bl_Skill);
    initMPBl_SkillSePack(*m_fpMP_Bl_Skill);
    initMPBl_SkillSeSlot(*m_fpMP_Bl_Skill);
    initMPBl_SkillSeBeginTime(*m_fpMP_Bl_Skill);
    initMPBl_SkillSeLifeTime(*m_fpMP_Bl_Skill);
    initMPBl_SkillSeInterval(*m_fpMP_Bl_Skill);
    initMPBl_SkillAtr(*m_fpMP_Bl_Skill);
    initMPBl_SkillAttackType(*m_fpMP_Bl_Skill);
    initMPBl_SkillBulletID(*m_fpMP_Bl_Skill);
    initMPBl_SkillEfpType(*m_fpMP_Bl_Skill);
    initMPBl_SkillHitEff(*m_fpMP_Bl_Skill);
    initMPBl_SkillHitStopDuration(*m_fpMP_Bl_Skill);
    initMPBl_SkillKnockBackDistance(*m_fpMP_Bl_Skill);
    initMPBl_SkillKnockBackDuration(*m_fpMP_Bl_Skill);
    initMPBl_SkillCameraShakeMagunitudeX(*m_fpMP_Bl_Skill);
    initMPBl_SkillCameraShakeMagunitudeY(*m_fpMP_Bl_Skill);
    initMPBl_SkillCameraShakeMagunitudeZ(*m_fpMP_Bl_Skill);
    initMPBl_SkillCameraShakeInterval(*m_fpMP_Bl_Skill);
    initMPBl_SkillCameraShakeDuration(*m_fpMP_Bl_Skill);
    initMPBl_SkillOffsetPosX(*m_fpMP_Bl_Skill);
    initMPBl_SkillOffsetPosZ(*m_fpMP_Bl_Skill);
    initMPBl_SkillOffsetPosY(*m_fpMP_Bl_Skill);
    initMPBl_SkillSPSkill(*m_fpMP_Bl_Skill);
    initMPBl_SkillAttachElementalBall(*m_fpMP_Bl_Skill);
    initMPBl_SkillUseStrengthPower(*m_fpMP_Bl_Skill);
    initMPBl_SkillFinalBlowOfSPSkill(*m_fpMP_Bl_Skill);
    initMPBl_SkillAttackPower(*m_fpMP_Bl_Skill);
    initMPBl_SkillAttackRatio(*m_fpMP_Bl_Skill);
    initMPBl_SkillDownPower(*m_fpMP_Bl_Skill);
    initMPBl_SkillDownRatio(*m_fpMP_Bl_Skill);
    initMPBl_SkillHatePower(*m_fpMP_Bl_Skill);
    initMPBl_SkillHateRatio(*m_fpMP_Bl_Skill);
    initMPBl_SkillAttackRange(*m_fpMP_Bl_Skill);
    initMPBl_SkillMoveRadius(*m_fpMP_Bl_Skill);
    initMPBl_SkillRootMotionBoxExtentsX(*m_fpMP_Bl_Skill);
    initMPBl_SkillRootMotionBoxExtentsY(*m_fpMP_Bl_Skill);
    initMPBl_SkillRootMotionBoxExtentsZ(*m_fpMP_Bl_Skill);
    initMPBl_SkillRootMotionBoxOffsetX(*m_fpMP_Bl_Skill);
    initMPBl_SkillRootMotionBoxOffsetY(*m_fpMP_Bl_Skill);
    initMPBl_SkillRootMotionBoxOffsetZ(*m_fpMP_Bl_Skill);
    initMPBl_SkillFeverGaugeValue(*m_fpMP_Bl_Skill);
    initMPBl_SkillRoleSkillValue(*m_fpMP_Bl_Skill);
    initMPBl_SkillSPSkillValue(*m_fpMP_Bl_Skill);
    initMPBl_SkillSPSkillValueByFeverTime(*m_fpMP_Bl_Skill);
    initMPBl_SkillHitType(*m_fpMP_Bl_Skill);
    initMPEn_SkillColliderShape(*m_fpMP_En_Skill);
    initMPEn_SkillColliderID(*m_fpMP_En_Skill);
    initMPEn_SkillColliderBeginTime(*m_fpMP_En_Skill);
    initMPEn_SkillColliderLifeTime(*m_fpMP_En_Skill);
    initMPEn_SkillHitInterval(*m_fpMP_En_Skill);
    initMPEn_SkillAttackType(*m_fpMP_En_Skill);
    initMPEn_SkillBulletID(*m_fpMP_En_Skill);
    initMPEn_SkillEfpType(*m_fpMP_En_Skill);
    initMPEn_SkillHitEff(*m_fpMP_En_Skill);
    initMPEn_SkillHitStopDuration(*m_fpMP_En_Skill);
    initMPEn_SkillKnockBackDistance(*m_fpMP_En_Skill);
    initMPEn_SkillKnockBackDuration(*m_fpMP_En_Skill);
    initMPEn_SkillBlowAwayDuration(*m_fpMP_En_Skill);
    initMPEn_SkillCameraShakeMagunitudeX(*m_fpMP_En_Skill);
    initMPEn_SkillCameraShakeMagunitudeY(*m_fpMP_En_Skill);
    initMPEn_SkillCameraShakeMagunitudeZ(*m_fpMP_En_Skill);
    initMPEn_SkillCameraShakeInterval(*m_fpMP_En_Skill);
    initMPEn_SkillCameraShakeDuration(*m_fpMP_En_Skill);
    initMPEn_SkillOffsetPosX(*m_fpMP_En_Skill);
    initMPEn_SkillOffsetPosY(*m_fpMP_En_Skill);
    initMPEn_SkillOffsetPosZ(*m_fpMP_En_Skill);
    initMPEn_SkillUseStrengthPower(*m_fpMP_En_Skill);
    initMPEn_SkillAttackPower(*m_fpMP_En_Skill);
    initMPEn_SkillAttackRatio(*m_fpMP_En_Skill);
    initMPEn_SkillAttackRange(*m_fpMP_En_Skill);
    initMPEn_SkillMoveRadius(*m_fpMP_En_Skill);
    initMPEn_SkillRootMotionBoxExtentsX(*m_fpMP_En_Skill);
    initMPEn_SkillRootMotionBoxExtentsY(*m_fpMP_En_Skill);
    initMPEn_SkillRootMotionBoxExtentsZ(*m_fpMP_En_Skill);
    initMPEn_SkillRootMotionBoxOffsetX(*m_fpMP_En_Skill);
    initMPEn_SkillRootMotionBoxOffsetY(*m_fpMP_En_Skill);
    initMPEn_SkillRootMotionBoxOffsetZ(*m_fpMP_En_Skill);
    initMPEn_SkillHitType(*m_fpMP_En_Skill);
    initMPEn_SkillHitSeSlot(*m_fpMP_En_Skill);
    initMPEn_SkillAtr(*m_fpMP_En_Skill);
    initMPCollectionMissionComplete(*m_fpMP_CollectionMission);
    initMPCollectionMissionItem_1(*m_fpMP_CollectionMission);
    initMPCollectionMissionItem_1_Value(*m_fpMP_CollectionMission);
    initMPCollectionMissionItem_2(*m_fpMP_CollectionMission);
    initMPCollectionMissionItem_2_Value(*m_fpMP_CollectionMission);
    initMPCollectionMissionItem_3(*m_fpMP_CollectionMission);
    initMPCollectionMissionItem_3_Value(*m_fpMP_CollectionMission);
    initMPDefenseMissionDefObjID(*m_fpMP_DefenseMission);
    initMPDefenseMissionDefObjType(*m_fpMP_DefenseMission);
    initMPDefenseMissionRSC_ID(*m_fpMP_DefenseMission);
    initMPDefenseMissionObjHP(*m_fpMP_DefenseMission);
    initMPDefenseMissionHate(*m_fpMP_DefenseMission);
    initMPDefenseMissionColliderShape(*m_fpMP_DefenseMission);
    initMPDefenseMissionColliderID(*m_fpMP_DefenseMission);
    initMPDefenseMissionColliderOffsetX(*m_fpMP_DefenseMission);
    initMPDefenseMissionColliderOffsetY(*m_fpMP_DefenseMission);
    initMPDefenseMissionColliderOffsetZ(*m_fpMP_DefenseMission);
    initMPMissionListMerMissionID(*m_fpMP_MissionList);
    initMPMissionListWeather(*m_fpMP_MissionList);
    initMPMissionListMapJump(*m_fpMP_MissionList);
    initMPMissionListCollectionMissionID(*m_fpMP_MissionList);
    initMPMissionListDefenseMissionID(*m_fpMP_MissionList);
    initMPMissionListMSG_ID(*m_fpMP_MissionList);
    initMPMissionListSummary(*m_fpMP_MissionList);
    initMPMissionListRewardCoeff(*m_fpMP_MissionList);
    initMPMissionListItemID1(*m_fpMP_MissionList);
    initMPMissionListItemNumber1(*m_fpMP_MissionList);
    initMPMissionListPurposeID(*m_fpMP_MissionList);
    initMPMissionListFSkillID1(*m_fpMP_MissionList);
    initMPMissionListFSkillID2(*m_fpMP_MissionList);
    initMPMissionListFSkillID3(*m_fpMP_MissionList);
}

// MP_Movement "BladeMoveAccel"
unsigned int GfBdatMP::fn_7100237920(unsigned int id) const {
    return fn_710022BC90(*m_fpMP_Movement, id);
}

// MP_Movement "BladeMoveBrake"
unsigned int GfBdatMP::fn_7100237930(unsigned int id) const {
    return fn_710022BDA0(*m_fpMP_Movement, id);
}

// MP_Movement "BladeMoveSpeedMin"
unsigned int GfBdatMP::fn_7100237940(unsigned int id) const {
    return fn_710022BEB0(*m_fpMP_Movement, id);
}

// MP_Movement "BladeMoveSpeedMaxRev"
unsigned int GfBdatMP::fn_7100237950(unsigned int id) const {
    return fn_710022BFC0(*m_fpMP_Movement, id);
}

// MP_Movement "BladeAngularSpeedMin"
unsigned int GfBdatMP::fn_7100237960(unsigned int id) const {
    return fn_710022C0D0(*m_fpMP_Movement, id);
}

// MP_Movement "BladeAngularSpeedMax"
unsigned int GfBdatMP::fn_7100237970(unsigned int id) const {
    return fn_710022C1E0(*m_fpMP_Movement, id);
}

// MP_Movement "EnemyMoveAccel"
unsigned int GfBdatMP::fn_7100237980(unsigned int id) const {
    return fn_710022C2F0(*m_fpMP_Movement, id);
}

// MP_Movement "EnemyMoveBrake"
unsigned int GfBdatMP::fn_7100237990(unsigned int id) const {
    return fn_710022C400(*m_fpMP_Movement, id);
}

// MP_Movement "EnemyMoveSpeedMin"
unsigned int GfBdatMP::fn_71002379A0(unsigned int id) const {
    return fn_710022C510(*m_fpMP_Movement, id);
}

// MP_Movement "EnemyMoveSpeedMaxRev"
unsigned int GfBdatMP::fn_71002379B0(unsigned int id) const {
    return fn_710022C620(*m_fpMP_Movement, id);
}

// MP_Movement "EnemyAngularSpeedMin"
unsigned int GfBdatMP::fn_71002379C0(unsigned int id) const {
    return fn_710022C730(*m_fpMP_Movement, id);
}

// MP_Movement "EnemyAngularSpeedMax"
unsigned int GfBdatMP::fn_71002379D0(unsigned int id) const {
    return fn_710022C840(*m_fpMP_Movement, id);
}

// MP_Formation first id
unsigned int GfBdatMP::fn_71002379E0() const {
    return Bdat::getIdTop(m_fpMP_Formation->m_fp);
}

// MP_Formation end id
unsigned int GfBdatMP::fn_71002379F0() const {
    return Bdat::getIdTop(m_fpMP_Formation->m_fp) + Bdat::getIdCount(m_fpMP_Formation->m_fp);
}

// MP_Formation "OffsetBladePosX"
float GfBdatMP::fn_7100237A30(unsigned int id) const {
    return fn_710022C950(*m_fpMP_Formation, id);
}

// MP_Formation "OffsetBladeRotY"
float GfBdatMP::fn_7100237A40(unsigned int id) const {
    return fn_710022CA50(*m_fpMP_Formation, id);
}

// MP_Formation "OffsetBladePosZ"
float GfBdatMP::fn_7100237A50(unsigned int id) const {
    return fn_710022CB50(*m_fpMP_Formation, id);
}

// MP_Collider_Box "SizeX"
float GfBdatMP::fn_7100237A60(unsigned int id) const {
    return fn_710022CC50(*m_fpMP_Collider_Box, id);
}

// MP_Collider_Box "SizeY"
float GfBdatMP::fn_7100237A70(unsigned int id) const {
    return fn_710022CD50(*m_fpMP_Collider_Box, id);
}

// MP_Collider_Box "SizeZ"
float GfBdatMP::fn_7100237A80(unsigned int id) const {
    return fn_710022CE50(*m_fpMP_Collider_Box, id);
}

// MP_Collider_Capsule "Height"
float GfBdatMP::fn_7100237A90(unsigned int id) const {
    return fn_710022CF50(*m_fpMP_Collider_Capsule, id);
}

// MP_Collider_Capsule "Radius"
float GfBdatMP::fn_7100237AA0(unsigned int id) const {
    return fn_710022D050(*m_fpMP_Collider_Capsule, id);
}

// MP_Collider_Sphere "Radius"
float GfBdatMP::fn_7100237AB0(unsigned int id) const {
    return fn_710022D150(*m_fpMP_Collider_Sphere, id);
}

// MP_Bullet "BulletEffectID"
unsigned int GfBdatMP::fn_7100237AC0(unsigned int id) const {
    return fn_710022D250(*m_fpMP_Bullet, id);
}

// MP_Bullet "OneShot"
bool GfBdatMP::fn_7100237AD0(unsigned int id) const {
    return getMPBulletOneShot(*m_fpMP_Bullet, id);
}

// MP_Bullet "Gravity"
bool GfBdatMP::fn_7100237B70(unsigned int id) const {
    return getMPBulletGravity(*m_fpMP_Bullet, id);
}

// MP_Bullet "Target"
bool GfBdatMP::fn_7100237C10(unsigned int id) const {
    return getMPBulletTarget(*m_fpMP_Bullet, id);
}

// MP_Bullet "Plane"
bool GfBdatMP::fn_7100237CB0(unsigned int id) const {
    return getMPBulletPlane(*m_fpMP_Bullet, id);
}

// MP_Bullet "Homing"
bool GfBdatMP::fn_7100237D50(unsigned int id) const {
    return getMPBulletHoming(*m_fpMP_Bullet, id);
}

// MP_Bullet "LifeTime"
float GfBdatMP::fn_7100237DF0(unsigned int id) const {
    return fn_710022D360(*m_fpMP_Bullet, id);
}

// MP_Bullet "VelocityX"
float GfBdatMP::fn_7100237E00(unsigned int id) const {
    return fn_710022D460(*m_fpMP_Bullet, id);
}

// MP_Bullet "VelocityY"
float GfBdatMP::fn_7100237E10(unsigned int id) const {
    return fn_710022D560(*m_fpMP_Bullet, id);
}

// MP_Bullet "VelocityZ"
float GfBdatMP::fn_7100237E20(unsigned int id) const {
    return fn_710022D660(*m_fpMP_Bullet, id);
}

// MP_Bullet "AccelerationX"
float GfBdatMP::fn_7100237E30(unsigned int id) const {
    return fn_710022D760(*m_fpMP_Bullet, id);
}

// MP_Bullet "AccelerationY"
float GfBdatMP::fn_7100237E40(unsigned int id) const {
    return fn_710022D860(*m_fpMP_Bullet, id);
}

// MP_Bullet "AccelerationZ"
float GfBdatMP::fn_7100237E50(unsigned int id) const {
    return fn_710022D960(*m_fpMP_Bullet, id);
}

// MP_Bullet "PositionX"
float GfBdatMP::fn_7100237E60(unsigned int id) const {
    return fn_710022DA60(*m_fpMP_Bullet, id);
}

// MP_Bullet "PositionY"
float GfBdatMP::fn_7100237E70(unsigned int id) const {
    return fn_710022DB60(*m_fpMP_Bullet, id);
}

// MP_Bullet "PositionZ"
float GfBdatMP::fn_7100237E80(unsigned int id) const {
    return fn_710022DC60(*m_fpMP_Bullet, id);
}

// MP_Bullet "EfpType"
unsigned int GfBdatMP::fn_7100237E90(unsigned int id) const {
    return fn_710022DD60(*m_fpMP_Bullet, id);
}

// MP_Bullet "Efp1"
unsigned int GfBdatMP::fn_7100237EA0(unsigned int id) const {
    return fn_710022DE70(*m_fpMP_Bullet, id);
}

// MP_Bullet "RotationX"
float GfBdatMP::fn_7100237EB0(unsigned int id) const {
    return fn_710022DF80(*m_fpMP_Bullet, id);
}

// MP_Bullet "RotationY"
float GfBdatMP::fn_7100237EC0(unsigned int id) const {
    return fn_710022E080(*m_fpMP_Bullet, id);
}

// MP_Bullet "HomingSensingRadian"
float GfBdatMP::fn_7100237ED0(unsigned int id) const {
    return fn_710022E180(*m_fpMP_Bullet, id);
}

// MP_Bullet "HomingTrackingRadian"
float GfBdatMP::fn_7100237EE0(unsigned int id) const {
    return fn_710022E280(*m_fpMP_Bullet, id);
}

// MP_Bullet "HomingTime"
float GfBdatMP::fn_7100237EF0(unsigned int id) const {
    return fn_710022E380(*m_fpMP_Bullet, id);
}

// MP_BulletEffect "Atr"
bool GfBdatMP::fn_7100237F00(unsigned int id) const {
    return getMPBulletEffectAtr(*m_fpMP_BulletEffect, id);
}

// MP_BulletEffect "EffPack"
unsigned int GfBdatMP::fn_7100237FA0(unsigned int id) const {
    return fn_710022E480(*m_fpMP_BulletEffect, id);
}

// MP_BulletEffect "WpnType"
unsigned int GfBdatMP::fn_7100237FB0(unsigned int id) const {
    return fn_710022E590(*m_fpMP_BulletEffect, id);
}

// MP_BulletEffect "Muzzle"
const char* GfBdatMP::fn_7100237FC0(unsigned int id) const {
    return fn_710022E6A0(*m_fpMP_BulletEffect, id);
}

// MP_BulletEffect "Bullet"
const char* GfBdatMP::fn_7100237FD0(unsigned int id) const {
    return fn_710022E7D0(*m_fpMP_BulletEffect, id);
}

// MP_BulletEffect "Impact"
const char* GfBdatMP::fn_7100237FE0(unsigned int id) const {
    return fn_710022E900(*m_fpMP_BulletEffect, id);
}

// MP_BulletEffect "MuzzleScale"
unsigned int GfBdatMP::fn_7100237FF0(unsigned int id) const {
    return fn_710022EA30(*m_fpMP_BulletEffect, id);
}

// MP_BulletEffect "BulletScale"
unsigned int GfBdatMP::fn_7100238000(unsigned int id) const {
    return fn_710022EB40(*m_fpMP_BulletEffect, id);
}

// MP_BulletEffect "ImpactScale"
unsigned int GfBdatMP::fn_7100238010(unsigned int id) const {
    return fn_710022EC50(*m_fpMP_BulletEffect, id);
}

// MP_BulletEffect "MuzSePack"
unsigned int GfBdatMP::fn_7100238020(unsigned int id) const {
    return fn_710022ED60(*m_fpMP_BulletEffect, id);
}

// MP_BulletEffect "MuzSeSlot"
unsigned int GfBdatMP::fn_7100238030(unsigned int id) const {
    return fn_710022EE70(*m_fpMP_BulletEffect, id);
}

// MP_BulletEffect "ImpSePack"
unsigned int GfBdatMP::fn_7100238040(unsigned int id) const {
    return fn_710022EF80(*m_fpMP_BulletEffect, id);
}

// MP_BulletEffect "ImpSeSlot"
unsigned int GfBdatMP::fn_7100238050(unsigned int id) const {
    return fn_710022F090(*m_fpMP_BulletEffect, id);
}

// MP_Bl_Skill "ColliderShape"
unsigned int GfBdatMP::fn_7100238060(unsigned int id) const {
    return fn_710022F1A0(*m_fpMP_Bl_Skill, id);
}

// MP_Bl_Skill "ColliderID"
unsigned int GfBdatMP::fn_7100238070(unsigned int id) const {
    return fn_710022F2B0(*m_fpMP_Bl_Skill, id);
}

// MP_Bl_Skill "ColliderBeginTime"
float GfBdatMP::fn_7100238080(unsigned int id) const {
    return fn_710022F3C0(*m_fpMP_Bl_Skill, id);
}

// MP_Bl_Skill "ColliderLifeTime"
float GfBdatMP::fn_7100238090(unsigned int id) const {
    return fn_710022F4C0(*m_fpMP_Bl_Skill, id);
}

// MP_Bl_Skill "HitInterval"
float GfBdatMP::fn_71002380A0(unsigned int id) const {
    return fn_710022F5C0(*m_fpMP_Bl_Skill, id);
}

// MP_Bl_Skill "SePack"
unsigned int GfBdatMP::fn_71002380B0(unsigned int id) const {
    return fn_710022F6C0(*m_fpMP_Bl_Skill, id);
}

// MP_Bl_Skill "SeSlot"
unsigned int GfBdatMP::fn_71002380C0(unsigned int id) const {
    return fn_710022F7D0(*m_fpMP_Bl_Skill, id);
}

// MP_Bl_Skill "SeBeginTime"
float GfBdatMP::fn_71002380D0(unsigned int id) const {
    return fn_710022F8E0(*m_fpMP_Bl_Skill, id);
}

// MP_Bl_Skill "SeLifeTime"
float GfBdatMP::fn_71002380E0(unsigned int id) const {
    return fn_710022F9E0(*m_fpMP_Bl_Skill, id);
}

// MP_Bl_Skill "SeInterval"
float GfBdatMP::fn_71002380F0(unsigned int id) const {
    return fn_710022FAE0(*m_fpMP_Bl_Skill, id);
}

// MP_Bl_Skill "Atr"
unsigned int GfBdatMP::fn_7100238100(unsigned int id) const {
    return fn_710022FBE0(*m_fpMP_Bl_Skill, id);
}

// MP_Bl_Skill "BulletID"
unsigned int GfBdatMP::fn_7100238110(unsigned int id) const {
    return fn_710022FCF0(*m_fpMP_Bl_Skill, id);
}

// MP_Bl_Skill "HitEff"
unsigned int GfBdatMP::fn_7100238120(unsigned int id) const {
    return fn_710022FE00(*m_fpMP_Bl_Skill, id);
}

// MP_Bl_Skill "HitStopDuration"
float GfBdatMP::fn_7100238130(unsigned int id) const {
    return fn_710022FF10(*m_fpMP_Bl_Skill, id);
}

// MP_Bl_Skill "KnockBackDistance"
float GfBdatMP::fn_7100238140(unsigned int id) const {
    return fn_7100230010(*m_fpMP_Bl_Skill, id);
}

// MP_Bl_Skill "KnockBackDuration"
float GfBdatMP::fn_7100238150(unsigned int id) const {
    return fn_7100230110(*m_fpMP_Bl_Skill, id);
}

// MP_Bl_Skill "CameraShakeMagunitudeX"
float GfBdatMP::fn_7100238160(unsigned int id) const {
    return fn_7100230210(*m_fpMP_Bl_Skill, id);
}

// MP_Bl_Skill "CameraShakeMagunitudeY"
float GfBdatMP::fn_7100238170(unsigned int id) const {
    return fn_7100230310(*m_fpMP_Bl_Skill, id);
}

// MP_Bl_Skill "CameraShakeMagunitudeZ"
float GfBdatMP::fn_7100238180(unsigned int id) const {
    return fn_7100230410(*m_fpMP_Bl_Skill, id);
}

// MP_Bl_Skill "CameraShakeInterval"
float GfBdatMP::fn_7100238190(unsigned int id) const {
    return fn_7100230510(*m_fpMP_Bl_Skill, id);
}

// MP_Bl_Skill "CameraShakeDuration"
float GfBdatMP::fn_71002381A0(unsigned int id) const {
    return fn_7100230610(*m_fpMP_Bl_Skill, id);
}

// MP_Bl_Skill "OffsetPosX"
float GfBdatMP::fn_71002381B0(unsigned int id) const {
    return fn_7100230710(*m_fpMP_Bl_Skill, id);
}

// MP_Bl_Skill "OffsetPosZ"
float GfBdatMP::fn_71002381C0(unsigned int id) const {
    return fn_7100230810(*m_fpMP_Bl_Skill, id);
}

// MP_Bl_Skill "OffsetPosY"
float GfBdatMP::fn_71002381D0(unsigned int id) const {
    return fn_7100230910(*m_fpMP_Bl_Skill, id);
}

// MP_Bl_Skill "SPSkill"
bool GfBdatMP::fn_71002381E0(unsigned int id) const {
    return getMPBl_SkillSPSkill(*m_fpMP_Bl_Skill, id);
}

// MP_Bl_Skill "AttachElementalBall"
bool GfBdatMP::fn_7100238280(unsigned int id) const {
    return getMPBl_SkillAttachElementalBall(*m_fpMP_Bl_Skill, id);
}

// MP_Bl_Skill "UseStrengthPower"
bool GfBdatMP::fn_7100238320(unsigned int id) const {
    return getMPBl_SkillUseStrengthPower(*m_fpMP_Bl_Skill, id);
}

// MP_Bl_Skill "FinalBlowOfSPSkill"
bool GfBdatMP::fn_71002383C0(unsigned int id) const {
    return getMPBl_SkillFinalBlowOfSPSkill(*m_fpMP_Bl_Skill, id);
}

// MP_Bl_Skill "AttackPower"
unsigned int GfBdatMP::fn_7100238460(unsigned int id) const {
    return fn_7100230A10(*m_fpMP_Bl_Skill, id);
}

// MP_Bl_Skill "AttackRatio"
float GfBdatMP::fn_7100238470(unsigned int id) const {
    return fn_7100230B20(*m_fpMP_Bl_Skill, id);
}

// MP_Bl_Skill "DownPower"
unsigned int GfBdatMP::fn_7100238480(unsigned int id) const {
    return fn_7100230C20(*m_fpMP_Bl_Skill, id);
}

// MP_Bl_Skill "DownRatio"
float GfBdatMP::fn_7100238490(unsigned int id) const {
    return fn_7100230D30(*m_fpMP_Bl_Skill, id);
}

// MP_Bl_Skill "HatePower"
unsigned int GfBdatMP::fn_71002384A0(unsigned int id) const {
    return fn_7100230E30(*m_fpMP_Bl_Skill, id);
}

// MP_Bl_Skill "HateRatio"
float GfBdatMP::fn_71002384B0(unsigned int id) const {
    return fn_7100230F40(*m_fpMP_Bl_Skill, id);
}

// MP_Bl_Skill "AttackRange"
float GfBdatMP::fn_71002384C0(unsigned int id) const {
    return fn_7100231040(*m_fpMP_Bl_Skill, id);
}

// MP_Bl_Skill "MoveRadius"
float GfBdatMP::fn_71002384D0(unsigned int id) const {
    return fn_7100231140(*m_fpMP_Bl_Skill, id);
}

// MP_Bl_Skill "RootMotionBoxExtentsX"
float GfBdatMP::fn_71002384E0(unsigned int id) const {
    return fn_7100231240(*m_fpMP_Bl_Skill, id);
}

// MP_Bl_Skill "RootMotionBoxExtentsY"
float GfBdatMP::fn_71002384F0(unsigned int id) const {
    return fn_7100231340(*m_fpMP_Bl_Skill, id);
}

// MP_Bl_Skill "RootMotionBoxExtentsZ"
float GfBdatMP::fn_7100238500(unsigned int id) const {
    return fn_7100231440(*m_fpMP_Bl_Skill, id);
}

// MP_Bl_Skill "RootMotionBoxOffsetX"
float GfBdatMP::fn_7100238510(unsigned int id) const {
    return fn_7100231540(*m_fpMP_Bl_Skill, id);
}

// MP_Bl_Skill "RootMotionBoxOffsetY"
float GfBdatMP::fn_7100238520(unsigned int id) const {
    return fn_7100231640(*m_fpMP_Bl_Skill, id);
}

// MP_Bl_Skill "RootMotionBoxOffsetZ"
float GfBdatMP::fn_7100238530(unsigned int id) const {
    return fn_7100231740(*m_fpMP_Bl_Skill, id);
}

// MP_Bl_Skill "FeverGaugeValue"
unsigned int GfBdatMP::fn_7100238540(unsigned int id) const {
    return fn_7100231840(*m_fpMP_Bl_Skill, id);
}

// MP_Bl_Skill "RoleSkillValue"
unsigned int GfBdatMP::fn_7100238550(unsigned int id) const {
    return fn_7100231950(*m_fpMP_Bl_Skill, id);
}

// MP_Bl_Skill "SPSkillValue"
unsigned int GfBdatMP::fn_7100238560(unsigned int id) const {
    return fn_7100231A60(*m_fpMP_Bl_Skill, id);
}

// MP_Bl_Skill "SPSkillValueByFeverTime"
unsigned int GfBdatMP::fn_7100238570(unsigned int id) const {
    return fn_7100231B70(*m_fpMP_Bl_Skill, id);
}

// MP_Bl_Skill "HitType"
unsigned int GfBdatMP::fn_7100238580(unsigned int id) const {
    return fn_7100231C80(*m_fpMP_Bl_Skill, id);
}

// MP_En_Skill "ColliderShape"
unsigned int GfBdatMP::fn_7100238590(unsigned int id) const {
    return fn_7100231D90(*m_fpMP_En_Skill, id);
}

// MP_En_Skill "ColliderID"
unsigned int GfBdatMP::fn_71002385A0(unsigned int id) const {
    return fn_7100231EA0(*m_fpMP_En_Skill, id);
}

// MP_En_Skill "ColliderBeginTime"
float GfBdatMP::fn_71002385B0(unsigned int id) const {
    return fn_7100231FB0(*m_fpMP_En_Skill, id);
}

// MP_En_Skill "ColliderLifeTime"
float GfBdatMP::fn_71002385C0(unsigned int id) const {
    return fn_71002320B0(*m_fpMP_En_Skill, id);
}

// MP_En_Skill "HitInterval"
float GfBdatMP::fn_71002385D0(unsigned int id) const {
    return fn_71002321B0(*m_fpMP_En_Skill, id);
}

// MP_En_Skill "BulletID"
unsigned int GfBdatMP::fn_71002385E0(unsigned int id) const {
    return fn_71002322B0(*m_fpMP_En_Skill, id);
}

// MP_En_Skill "HitEff"
unsigned int GfBdatMP::fn_71002385F0(unsigned int id) const {
    return fn_71002323C0(*m_fpMP_En_Skill, id);
}

// MP_En_Skill "HitStopDuration"
float GfBdatMP::fn_7100238600(unsigned int id) const {
    return fn_71002324D0(*m_fpMP_En_Skill, id);
}

// MP_En_Skill "KnockBackDistance"
float GfBdatMP::fn_7100238610(unsigned int id) const {
    return fn_71002325D0(*m_fpMP_En_Skill, id);
}

// MP_En_Skill "KnockBackDuration"
float GfBdatMP::fn_7100238620(unsigned int id) const {
    return fn_71002326D0(*m_fpMP_En_Skill, id);
}

// MP_En_Skill "BlowAwayDuration"
float GfBdatMP::fn_7100238630(unsigned int id) const {
    return fn_71002327D0(*m_fpMP_En_Skill, id);
}

// MP_En_Skill "CameraShakeMagunitudeX"
float GfBdatMP::fn_7100238640(unsigned int id) const {
    return fn_71002328D0(*m_fpMP_En_Skill, id);
}

// MP_En_Skill "CameraShakeMagunitudeY"
float GfBdatMP::fn_7100238650(unsigned int id) const {
    return fn_71002329D0(*m_fpMP_En_Skill, id);
}

// MP_En_Skill "CameraShakeMagunitudeZ"
float GfBdatMP::fn_7100238660(unsigned int id) const {
    return fn_7100232AD0(*m_fpMP_En_Skill, id);
}

// MP_En_Skill "CameraShakeInterval"
float GfBdatMP::fn_7100238670(unsigned int id) const {
    return fn_7100232BD0(*m_fpMP_En_Skill, id);
}

// MP_En_Skill "CameraShakeDuration"
float GfBdatMP::fn_7100238680(unsigned int id) const {
    return fn_7100232CD0(*m_fpMP_En_Skill, id);
}

// MP_En_Skill "OffsetPosX"
float GfBdatMP::fn_7100238690(unsigned int id) const {
    return fn_7100232DD0(*m_fpMP_En_Skill, id);
}

// MP_En_Skill "OffsetPosY"
float GfBdatMP::fn_71002386A0(unsigned int id) const {
    return fn_7100232ED0(*m_fpMP_En_Skill, id);
}

// MP_En_Skill "OffsetPosZ"
float GfBdatMP::fn_71002386B0(unsigned int id) const {
    return fn_7100232FD0(*m_fpMP_En_Skill, id);
}

// MP_En_Skill "UseStrengthPower"
bool GfBdatMP::fn_71002386C0(unsigned int id) const {
    return getMPEn_SkillUseStrengthPower(*m_fpMP_En_Skill, id);
}

// MP_En_Skill "AttackPower"
float GfBdatMP::fn_7100238760(unsigned int id) const {
    return fn_71002330D0(*m_fpMP_En_Skill, id);
}

// MP_En_Skill "AttackRatio"
float GfBdatMP::fn_7100238770(unsigned int id) const {
    return fn_71002331D0(*m_fpMP_En_Skill, id);
}

// MP_En_Skill "AttackRange"
float GfBdatMP::fn_7100238780(unsigned int id) const {
    return fn_71002332D0(*m_fpMP_En_Skill, id);
}

// MP_En_Skill "MoveRadius"
float GfBdatMP::fn_7100238790(unsigned int id) const {
    return fn_71002333D0(*m_fpMP_En_Skill, id);
}

// MP_En_Skill "RootMotionBoxExtentsX"
float GfBdatMP::fn_71002387A0(unsigned int id) const {
    return fn_71002334D0(*m_fpMP_En_Skill, id);
}

// MP_En_Skill "RootMotionBoxExtentsY"
float GfBdatMP::fn_71002387B0(unsigned int id) const {
    return fn_71002335D0(*m_fpMP_En_Skill, id);
}

// MP_En_Skill "RootMotionBoxExtentsZ"
float GfBdatMP::fn_71002387C0(unsigned int id) const {
    return fn_71002336D0(*m_fpMP_En_Skill, id);
}

// MP_En_Skill "RootMotionBoxOffsetX"
float GfBdatMP::fn_71002387D0(unsigned int id) const {
    return fn_71002337D0(*m_fpMP_En_Skill, id);
}

// MP_En_Skill "RootMotionBoxOffsetY"
float GfBdatMP::fn_71002387E0(unsigned int id) const {
    return fn_71002338D0(*m_fpMP_En_Skill, id);
}

// MP_En_Skill "RootMotionBoxOffsetZ"
float GfBdatMP::fn_71002387F0(unsigned int id) const {
    return fn_71002339D0(*m_fpMP_En_Skill, id);
}

// MP_En_Skill "Atr"
unsigned int GfBdatMP::fn_7100238800(unsigned int id) const {
    return fn_7100233AD0(*m_fpMP_En_Skill, id);
}

// MP_CollectionMission "Complete"
bool GfBdatMP::fn_7100238810(unsigned int id) const {
    return getMPCollectionMissionComplete(*m_fpMP_CollectionMission, id);
}

// MP_CollectionMission "Item_1"
unsigned int GfBdatMP::fn_71002388B0(unsigned int id) const {
    return fn_7100233BE0(*m_fpMP_CollectionMission, id);
}

// MP_CollectionMission "Item_1_Value"
unsigned int GfBdatMP::fn_71002388C0(unsigned int id) const {
    return fn_7100233CF0(*m_fpMP_CollectionMission, id);
}

// MP_CollectionMission "Item_2"
unsigned int GfBdatMP::fn_71002388D0(unsigned int id) const {
    return fn_7100233E00(*m_fpMP_CollectionMission, id);
}

// MP_CollectionMission "Item_2_Value"
unsigned int GfBdatMP::fn_71002388E0(unsigned int id) const {
    return fn_7100233F10(*m_fpMP_CollectionMission, id);
}

// MP_CollectionMission "Item_3"
unsigned int GfBdatMP::fn_71002388F0(unsigned int id) const {
    return fn_7100234020(*m_fpMP_CollectionMission, id);
}

// MP_CollectionMission "Item_3_Value"
unsigned int GfBdatMP::fn_7100238900(unsigned int id) const {
    return fn_7100234130(*m_fpMP_CollectionMission, id);
}

// MP_DefenseMission "DefObjID"
const char* GfBdatMP::fn_7100238910(unsigned int id) const {
    return fn_7100234240(*m_fpMP_DefenseMission, id);
}

// MP_DefenseMission "DefObjType"
unsigned int GfBdatMP::fn_7100238920(unsigned int id) const {
    return fn_7100234370(*m_fpMP_DefenseMission, id);
}

// MP_DefenseMission "RSC_ID"
unsigned int GfBdatMP::fn_7100238930(unsigned int id) const {
    return fn_7100234480(*m_fpMP_DefenseMission, id);
}

// MP_DefenseMission "ObjHP"
unsigned int GfBdatMP::fn_7100238940(unsigned int id) const {
    return fn_7100234590(*m_fpMP_DefenseMission, id);
}

// MP_DefenseMission "Hate"
unsigned int GfBdatMP::fn_7100238950(unsigned int id) const {
    return fn_71002346A0(*m_fpMP_DefenseMission, id);
}

// MP_DefenseMission "ColliderShape"
unsigned int GfBdatMP::fn_7100238960(unsigned int id) const {
    return fn_71002347B0(*m_fpMP_DefenseMission, id);
}

// MP_DefenseMission "ColliderID"
unsigned int GfBdatMP::fn_7100238970(unsigned int id) const {
    return fn_71002348C0(*m_fpMP_DefenseMission, id);
}

// MP_DefenseMission "ColliderOffsetX"
float GfBdatMP::fn_7100238980(unsigned int id) const {
    return fn_71002349D0(*m_fpMP_DefenseMission, id);
}

// MP_DefenseMission "ColliderOffsetY"
float GfBdatMP::fn_7100238990(unsigned int id) const {
    return fn_7100234AD0(*m_fpMP_DefenseMission, id);
}

// MP_DefenseMission "ColliderOffsetZ"
float GfBdatMP::fn_71002389A0(unsigned int id) const {
    return fn_7100234BD0(*m_fpMP_DefenseMission, id);
}

// MP_MissionList first id
unsigned int GfBdatMP::fn_71002389B0() const {
    return Bdat::getIdTop(m_fpMP_MissionList->m_fp);
}

// MP_MissionList end id
unsigned int GfBdatMP::fn_71002389C0() const {
    return Bdat::getIdTop(m_fpMP_MissionList->m_fp) + Bdat::getIdCount(m_fpMP_MissionList->m_fp);
}

// MP_MissionList "MerMissionID"
unsigned int GfBdatMP::fn_7100238A00(unsigned int id) const {
    return fn_7100234CD0(*m_fpMP_MissionList, id);
}

// MP_MissionList "Weather"
unsigned int GfBdatMP::fn_7100238A10(unsigned int id) const {
    return fn_7100234DE0(*m_fpMP_MissionList, id);
}

// MP_MissionList "MapJump"
unsigned int GfBdatMP::fn_7100238A20(unsigned int id) const {
    return fn_7100234EF0(*m_fpMP_MissionList, id);
}

// MP_MissionList "CollectionMissionID"
unsigned int GfBdatMP::fn_7100238A30(unsigned int id) const {
    return fn_7100235000(*m_fpMP_MissionList, id);
}

// MP_MissionList "DefenseMissionID"
unsigned int GfBdatMP::fn_7100238A40(unsigned int id) const {
    return fn_7100235110(*m_fpMP_MissionList, id);
}

// MP_MissionList "MSG_ID"
unsigned int GfBdatMP::fn_7100238A50(unsigned int id) const {
    return fn_7100235220(*m_fpMP_MissionList, id);
}

// MP_MissionList "Summary"
unsigned int GfBdatMP::fn_7100238A60(unsigned int id) const {
    return fn_7100235330(*m_fpMP_MissionList, id);
}

// MP_MissionList "RewardCoeff"
unsigned int GfBdatMP::fn_7100238A70(unsigned int id) const {
    return fn_7100235440(*m_fpMP_MissionList, id);
}

// MP_MissionList "ItemID1"
unsigned int GfBdatMP::fn_7100238A80(unsigned int id) const {
    return fn_7100235550(*m_fpMP_MissionList, id);
}

// MP_MissionList "ItemNumber1"
unsigned int GfBdatMP::fn_7100238A90(unsigned int id) const {
    return fn_7100235660(*m_fpMP_MissionList, id);
}

// MP_MissionList "PurposeID"
unsigned int GfBdatMP::fn_7100238AA0(unsigned int id) const {
    return fn_7100235770(*m_fpMP_MissionList, id);
}

// MP_MissionList "FSkillID1"
unsigned int GfBdatMP::fn_7100238AB0(unsigned int id) const {
    return fn_7100235880(*m_fpMP_MissionList, id);
}

// MP_MissionList "FSkillID2"
unsigned int GfBdatMP::fn_7100238AC0(unsigned int id) const {
    return fn_7100235990(*m_fpMP_MissionList, id);
}

// MP_MissionList "FSkillID3"
unsigned int GfBdatMP::fn_7100238AD0(unsigned int id) const {
    return fn_7100235AA0(*m_fpMP_MissionList, id);
}

}  // namespace gf
