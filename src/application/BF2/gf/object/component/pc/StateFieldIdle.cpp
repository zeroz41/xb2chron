#include "classes/gf/pc/StateFieldMoveCommon.h"
#include "classes/gf/pc/StateFieldStopBrake.h"
#include "classes/gf/pc/StateFieldJump.h"
#include "gf/pc/StateUtil.h"
#include "gf/pc/StateUtilField.h"
#include "classes/gf/SCOM_FIELD_VOICE.h"
#include "gf/pc/MoveUtilField.h"
#include "classes/gf/pc/StateFieldIdle.h"
#include "classes/gf/pc/StateFieldIdleTurn.h"
#include "classes/gf/pc/StateFieldTurn.h"
#include "classes/gf/pc/StateFieldAirDead.h"
#include "classes/gf/pc/StateFieldOnGround.h"
#include "classes/gf/GfComPropertyPc.h"
#include "gf/pc/StateUtil.h"
#include "gf/pc/StateUtilField.h"
#include "classes/gf/pc/StateFieldIdle.h"
#include "classes/gf/pc/GfPropertyField.h"
#include "classes/gf/GfComPropertyPc.h"
#include "gf/MsgPcFieldSetUniqueMotion.h"
#include "gf/MsgPcFieldTestEnableUniqueMotion.h"
#include "fw/ColiCheck.h"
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
#include "gf/MsgPcFieldHighJump.h"
#include "classes/gf/GfComAsm.h"
#include "classes/gf/GfGameRide.h"
#include "classes/gf/GfObj.h"
#include "classes/ai/State.h"
#include "classes/gf/SCOM_FIELD_VOICE.h"
#include "classes/gf/pc/AccessPlugin.h"
#include "gf/ParamObj.h"
#include "gf/pc/MoveUtilField.h"
#include "anm/QsTransform.h"
#include "btl/Utility.h"
#include "gf/MsgPcBattleStart.h"
#include "gf/MsgPcFieldGetAccessType.h"
#include "classes/gf/GfMenuManager.h"
#include "mm/Math.h"
#include <string.h>
#include "mm/Vec3.h"

namespace gf {
namespace pc {


void StateFieldAir::enter(GfComBehaviorPc* behavior, ai::State* prev) {
    StateUtil::setEnableGravity(*behavior, false);
    StateUtilField::setEnableFallIntoColi(*behavior, true);
    StateUtilField::setAirStatus(*behavior, true);
    StateUtilField::setEnableWaterIn(*behavior, true);
    StateUtil::setEnableFallDistChecker(*behavior, true);
}

void StateFieldAir::leave(GfComBehaviorPc* behavior, ai::State* next) {
    StateUtilField::setEnableWaterIn(*behavior, false);
    StateUtil::setEnableGravity(*behavior, true);
    StateUtilField::setEnableFallIntoColi(*behavior, false);
    StateUtilField::setAirStatus(*behavior, false);
    StateUtil::setEnableFallDistChecker(*behavior, false);
    if (next != nullptr && next->m_stateID == 0x36) {
        StateUtilField::setSlideDirForce(*behavior->m_owner->getComponent<GfComPropertyPc>(gf::GFCOM_SLOT_PROPERTY));
    }
}

void StateFieldAir::update(GfComBehaviorPc* behavior, const fw::UpdateInfo& info) {
    GfComPropertyPc* property = behavior->m_owner->getComponent<GfComPropertyPc>(gf::GFCOM_SLOT_PROPERTY);
    GfComAsm* comAsm = behavior->m_owner->getComponent<GfComAsm>(gf::GFCOM_SLOT_ANIM);
    if (StateUtilField::isWallAdsorptionAir(*property) && StateUtilField::execAsmCmd(*comAsm, ASM_CMD_ID_FIELD(0xC))) {
        requestState(0x29);
        return;
    }
    if (property->m_waterLevel != 3) {
        return;
    }
    if (property->m_stateFlags & 0x800) {
        if (StateUtilField::execAsmCmd(*comAsm, ASM_CMD_ID_FIELD(0xB))) {
            requestState(0x23);
        }
        return;
    }
    if (StateUtilField::isSwimFromAir(*property)) {
        if (StateUtilField::isSwimMoveFromAir(*property)) {
            if (StateUtilField::execAsmCmd(*comAsm, ASM_CMD_ID_FIELD_SWIM_00)) {
                requestState(0x16);
            }
        } else if (StateUtilField::execAsmCmd(*comAsm, ASM_CMD_ID_FIELD_WATERIDLE)) {
            requestState(0x14);
        }
    } else if (StateUtilField::execAsmCmd(*comAsm, ASM_CMD_ID_FIELD_WATERIDLE)) {
        if (StateUtilField::isSwimMoveFromAir(*property)) {
            requestState(0x1B);
        } else {
            requestState(0x19);
        }
    }
}

void StateFieldIdle::enter(GfComBehaviorPc* behavior, ai::State* prev) {
    StateUtil::setEnableDownIK(*behavior, true);
    GfComPropertyPc* property = behavior->m_owner->getComponent<GfComPropertyPc>(gf::GFCOM_SLOT_PROPERTY);
    property->m_velocity = mm::Vec3::zero;
    property->m_moveVec2.y = 0.0f;
    StateUtilField::setIdleStatus(*property, true);
}

void StateFieldIdle::leave(GfComBehaviorPc* behavior, ai::State* next) {
    StateUtilField::setIdleStatus(*behavior->m_owner->getComponent<GfComPropertyPc>(gf::GFCOM_SLOT_PROPERTY), false);
    StateUtil::setEnableDownIK(*behavior, false);
    StateUtil::setEnableLookIK(*behavior, true);
}

bool StateFieldIdle::checkSpace(GfComBehaviorPc* behavior) const {
    GfComPropertyPc* property = behavior->m_owner->getComponent<GfComPropertyPc>(gf::GFCOM_SLOT_PROPERTY);
    if (property->m_field.m_uniqueIdleSpace > 1.1920929e-07f) {
        fw::ColiCheckConfig config;
        config.m_mode = 0;
        config.m_option = false;
        config.m_flags = 9;
        config.m_mask = 0x80000076;
        mm::Vec3 base = property->m_frontDir * 0.6f + property->m_pos;
        float length = property->m_field.m_uniqueIdleSpace - 0.5f;
        length = length > 0.01f ? length : 0.01f;
        mm::Vec3 start = base + property->m_moveDir * 0.5f;
        mm::Vec3 end = base + length * property->m_moveDir;
        fw::TColiCheckResult<256> result;
        return !fw::ColiCheck::testCapsule(result, start, end, 0.5f, config);
    }
    return true;
}

void StateFieldIdle::procMsgPcFieldHighJump(GfComBehaviorPc* behavior, fw::MessageObject* from,
                                            MsgPcFieldHighJump& msg) {
    msg.m_accepted = true;
    requestState(0x11);
}

void StateFieldIdle::procMsgPcFieldTestEnableUniqueMotion(GfComBehaviorPc* behavior, fw::MessageObject* from,
                                                          MsgPcFieldTestEnableUniqueMotion& msg) {
    bool enable = false;
    if (!GfGameRide::isVehicle(behavior->getObj()->m_handle)) {
        bool hasState = false;
        bool isIdle;
        if (GfComAsm* comAsm = behavior->getObj()->getComponent<GfComAsm>(gf::GFCOM_SLOT_ANIM)) {
            if (const char* state = comAsm->getStateName(AnimLayer(0))) {
                hasState = true;
                isIdle = strcmp("S_idle", state) == 0;
            }
        }
        enable = hasState && isIdle;
    }
    msg.m_result = enable;
}

}  // namespace pc
}  // namespace gf
