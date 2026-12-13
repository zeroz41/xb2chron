#include "classes/gf/pc/StateFieldWall.h"
#include "classes/gf/pc/GfPropertyField.h"
#include "classes/gf/pc/StateFieldWallAdsorptionAir.h"
#include "gf/pc/StateUtilField.h"
#include "gf/pc/StateUtil.h"
#include "classes/gf/GfComPropertyPc.h"
#include "classes/gf/pc/StateFieldWallAdsorptionUnderGround.h"
#include "classes/gf/pc/StateFieldOnWall.h"
#include "classes/gf/pc/StateFieldWallPrepareJump.h"
#include "classes/gf/pc/GfPropertyField.h"
#include "gf/pc/StateUtilField.h"
#include "gf/pc/StateUtil.h"
#include "gf/MsgPcFieldNotifyWallJump.h"
#include "ai/Hfsm.h"
#include "classes/gf/pc/StateField.h"
#include "classes/gf/pc/StateFieldAccess.h"
#include "classes/gf/pc/StateFieldAir.h"
#include "classes/gf/pc/StateFieldAirDead.h"
#include "classes/gf/pc/StateFieldAlive.h"
#include "classes/gf/pc/StateFieldBigJump.h"
#include "classes/gf/pc/StateFieldDead.h"
#include "classes/gf/pc/StateFieldExtraControl.h"
#include "classes/gf/pc/StateFieldFall.h"
#include "classes/gf/pc/StateFieldIdle.h"
#include "classes/gf/pc/StateFieldIdleTurn.h"
#include "classes/gf/pc/StateFieldJump.h"
#include "classes/gf/pc/StateFieldLand.h"
#include "classes/gf/pc/StateFieldLandBig.h"
#include "classes/gf/pc/StateFieldLure.h"
#include "classes/gf/pc/StateFieldMove.h"
#include "classes/gf/pc/StateFieldMoveCommon.h"
#include "classes/gf/pc/StateFieldOnGround.h"
#include "classes/gf/pc/StateFieldOnWall.h"
#include "classes/gf/pc/StateFieldPrepareBigJump.h"
#include "classes/gf/pc/StateFieldRideOn.h"
#include "classes/gf/pc/StateFieldSlide.h"
#include "classes/gf/pc/StateFieldSlideLandBrake.h"
#include "classes/gf/pc/StateFieldSlideMove.h"
#include "classes/gf/pc/StateFieldStart.h"
#include "classes/gf/pc/StateFieldStopBrake.h"
#include "classes/gf/pc/StateFieldTalk.h"
#include "classes/gf/pc/StateFieldTurn.h"
#include "classes/gf/pc/StateFieldWall.h"
#include "classes/gf/pc/StateFieldWallAdsorptionAir.h"
#include "classes/gf/pc/StateFieldWallAdsorptionGround.h"
#include "classes/gf/pc/StateFieldWallAdsorptionUnderGround.h"
#include "classes/gf/pc/StateFieldWallClimbEnd.h"
#include "classes/gf/pc/StateFieldWallIdle.h"
#include "classes/gf/pc/StateFieldWallJump.h"
#include "classes/gf/pc/StateFieldWallJumpEnd.h"
#include "classes/gf/pc/StateFieldWallJumpMove.h"
#include "classes/gf/pc/StateFieldWallJumpStart.h"
#include "classes/gf/pc/StateFieldWallLand.h"
#include "classes/gf/pc/StateFieldWallMove.h"
#include "classes/gf/pc/StateFieldWallPerformance.h"
#include "classes/gf/pc/StateFieldWallPrepareJump.h"
#include "classes/gf/pc/StateFieldWater.h"
#include "classes/gf/pc/StateFieldWaterBrake.h"
#include "classes/gf/pc/StateFieldWaterDead.h"
#include "classes/gf/pc/StateFieldWaterDeadDive.h"
#include "classes/gf/pc/StateFieldWaterDeadIdle.h"
#include "classes/gf/pc/StateFieldWaterDeadRise.h"
#include "classes/gf/pc/StateFieldWaterDeadSink.h"
#include "classes/gf/pc/StateFieldWaterDive.h"
#include "classes/gf/pc/StateFieldWaterIdle.h"
#include "classes/gf/pc/StateFieldWaterIdleTurn.h"
#include "classes/gf/pc/StateFieldWaterNormal.h"
#include "classes/gf/pc/StateFieldWaterPrepareWarp.h"
#include "classes/gf/pc/StateFieldWaterRise.h"
#include "classes/gf/pc/StateFieldWaterSink.h"
#include "classes/gf/pc/StateFieldWaterSwim.h"
#include "classes/gf/pc/StateFieldWaterSwimRise.h"
#include "classes/gf/pc/StateFieldWaterSwimSink.h"
#include "classes/gf/pc/StateFieldWaterWarpDive.h"
#include "classes/gf/pc/StateFieldWaterWarpRise.h"
#include "classes/gf/pc/StateFieldWaterWarpRiseBuddy.h"
#include "classes/gf/GfComBehaviorPc.h"
#include "fw/UpdateInfo.h"
#include "classes/gf/GfGameManager.h"
#include "gf/pc/StateUtilField.h"
#include "gf/MsgPcFieldWallJump.h"
#include "classes/gf/GfComAsm.h"
#include "classes/gf/GfComPropertyPc.h"
#include "classes/gf/GfObj.h"
#include "classes/gf/GfComSound.h"
#include "gf/SoundVariable.h"
#include "anm/QsTransform.h"
#include "classes/gf/SCOM_QUEST_GIMMICK.h"
#include "gf/MsgPcFieldNotifyWall.h"
#include "mm/Math.h"
#include "gf/pc/MoveUtilField.h"
#include "classes/gf/pc/AccessPlugin.h"
#include "classes/ai/State.h"
#include "gf/MsgPcFieldNotifyAction.h"
#include "gf/MsgPcFieldGetAccessType.h"
#include "mm/Vec3.h"

namespace gf {
namespace pc {

void StateFieldWall::flushWallType(GfComBehaviorPc* behavior) {
    GfComPropertyPc* property = behavior->m_owner->getComponent<GfComPropertyPc>(gf::GFCOM_SLOT_PROPERTY);
    GfComSound* sound = behavior->m_owner->getComponent<GfComSound>(gf::GFCOM_SLOT_SOUND);
    if (const GfPropertyField::WallInfo* info = property->m_field.getWallInfo()) {
        if (info->m_flags & 0x80) {
            const char* name = getSoundVariableName(SoundVariable(2));
            sound->m_variables.setVariable(name, 1);
        } else {
            const char* name = getSoundVariableName(SoundVariable(2));
            sound->m_variables.setVariable(name, 0);
        }
    }
}

void StateFieldWall::leave(GfComBehaviorPc* behavior, ai::State*) {
    StateUtil::setEnableLookIK(*behavior, true);
    StateUtilField::notifyRiderEvent(*behavior, VehicleEvent(1));
    StateUtilField::setWallMoveMode(*behavior, false);
    GfComPropertyPc* property = behavior->m_owner->findComponent<GfComPropertyPc>(gf::GFCOM_SLOT_PROPERTY);
    property->m_field.m_statusFlags &= ~0x40;
    // the facing as Euler angles, kept only about the up axis
    mm::Quat q = property->m_rot;
    float x2 = q.x + q.x;
    float y2 = q.y + q.y;
    float z2 = q.z + q.z;
    float xx = q.x * x2;
    float xy = q.x * y2;
    float xz = q.x * z2;
    float yy = q.y * y2;
    float yz = q.y * z2;
    float zz = q.z * z2;
    float wx = q.w * x2;
    float wy = q.w * y2;
    float wz = q.w * z2;
    float m00 = 1.0f - (yy + zz);
    float m01 = xy + wz;
    float m02 = xz - wy;
    float m11 = 1.0f - (xx + zz);
    float m20 = xz + wy;
    float m21 = yz - wx;
    float m22 = 1.0f - (xx + yy);
    mm::Vec3 r;
    r.x = mm::asin(-m21);
    if (r.x < 1.57079637f) {
        if (r.x > -1.57079637f) {
            r.z = ::atan2f(m01, m11);
            r.y = ::atan2f(m20, m22);
        } else {
            r.z = -::atan2f(m02, m00);
            r.y = 0.0f;
        }
    } else {
        r.z = ::atan2f(m02, m00);
        r.y = 0.0f;
    }
    r.x = 0.0f;
    r.z = 0.0f;
    float sx = ::sinf(r.x * 0.5f);
    float cx = ::cosf(r.x * 0.5f);
    float sy = ::sinf(r.y * 0.5f);
    float cy = ::cosf(r.y * 0.5f);
    float sz = ::sinf(r.z * 0.5f);
    float cz = ::cosf(r.z * 0.5f);
    property->m_rot = mm::Quat(sx * cy * cz + cx * sy * sz, cx * sy * cz - sx * cy * sz, cx * cy * sz - sx * sy * cz,
                               cx * cy * cz + sx * sy * sz);
    property->syncDirection();
    property->m_field.m_statusFlags &= ~0x80;
}

void StateFieldWall::update(GfComBehaviorPc* behavior, const fw::UpdateInfo&) {
    flushWallType(behavior);
    GfComPropertyPc* property = behavior->m_owner->findComponent<GfComPropertyPc>(gf::GFCOM_SLOT_PROPERTY);
    if (property->m_field.getWallInfo() == nullptr) {
        GfComAsm* comAsm = behavior->m_owner->getComponent<GfComAsm>(gf::GFCOM_SLOT_ANIM);
        if (StateUtilField::execAsmCmd(*comAsm, ASM_CMD_ID_FIELD(0))) {
            requestState(3);
        }
    }
}

}  // namespace pc
}  // namespace gf
