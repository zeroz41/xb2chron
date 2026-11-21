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

namespace gf {
namespace pc {

void StateFieldMoveCommon::enter(GfComBehaviorPc* behavior, ai::State* prev) {
    m_noInputFrames = 0;
}

void StateFieldMoveCommon::leave(GfComBehaviorPc* behavior, ai::State* next) {
    behavior->m_owner->getComponent<GfComPropertyPc>(gf::GFCOM_SLOT_PROPERTY);
}

void StateFieldMoveCommon::update(GfComBehaviorPc* behavior, const fw::UpdateInfo& info) {
    GfComPropertyPc* property = behavior->m_owner->getComponent<GfComPropertyPc>(gf::GFCOM_SLOT_PROPERTY);
    m_noInputFrames = property->existInputXY() ? 0 : m_noInputFrames + 1;
    behavior->m_owner->getComponent<GfComAsm>(gf::GFCOM_SLOT_ANIM);
    if (StateUtilField::isStop(*property, m_noInputFrames)) {
        requestState(5);
    }
}

void StateFieldMove::enter(GfComBehaviorPc* behavior, ai::State* prev) {
    GfComPropertyPc* property = behavior->m_owner->getComponent<GfComPropertyPc>(gf::GFCOM_SLOT_PROPERTY);
    MoveUtilField::enterMoveRun(*property, false);
    StateUtilField::setAsmSpeedMove(*property);
    StateUtil::changePlacementDownDist(*behavior, 0.05f);
    StateUtil::setEnableDownIK(*behavior, false);
}

void StateFieldMove::leave(GfComBehaviorPc* behavior, ai::State* next) {
    StateUtil::resetPlacementDownDist(*behavior);
}

void StateFieldMove::update(GfComBehaviorPc* behavior, const fw::UpdateInfo& info) {
    GfComPropertyPc* property = behavior->m_owner->getComponent<GfComPropertyPc>(gf::GFCOM_SLOT_PROPERTY);
    behavior->m_owner->getComponent<GfComAsm>(gf::GFCOM_SLOT_ANIM);
    if (StateUtilField::isTurnRange(*property, m_inputQueue)) {
        requestState(8);
        return;
    }
    MoveUtilField::updateMoveRun(info, *property);
    StateUtilField::setAsmSpeedMove(*property);
}

void StateFieldTurn::enter(GfComBehaviorPc* behavior, ai::State* prev) {
    GfComPropertyPc* property = behavior->m_owner->getComponent<GfComPropertyPc>(gf::GFCOM_SLOT_PROPERTY);
    StateUtilField::setAsmSpeedMove(*property);
    property->m_velocity = mm::Vec3::zero;
    property->m_moveVec2.y = 0.0f;
    m_walk = prev->m_stateID != 7;
    m_dir = property->m_inputDir.y * property->m_groundFrontDir + property->m_inputDir.x * property->m_stickSideDir;
    if (!m_dir.isZero()) {
        float length = m_dir.length();
        if (length <= 1e-6f) {
            m_dir = mm::Vec3::zero;
        } else {
            float scale = 1.0f / length;
            m_dir.x = scale * m_dir.x;
            m_dir.y = scale * m_dir.y;
            m_dir.z = scale * m_dir.z;
        }
    } else {
        m_dir = property->m_moveDirInv;
    }
    StateUtilField::notifyTurn(*behavior);
}

void StateFieldTurn::leave(GfComBehaviorPc* behavior, ai::State* next) {
    GfComPropertyPc* property = behavior->m_owner->getComponent<GfComPropertyPc>(gf::GFCOM_SLOT_PROPERTY);
    if (next != nullptr && next->m_stateID != 0xC) {
        property->m_velocity = mm::Vec3::zero;
    }
    property->m_moveVec2.y = 0.0f;
}

void StateFieldTurn::update(GfComBehaviorPc* behavior, const fw::UpdateInfo& info) {
    GfComPropertyPc* property = behavior->m_owner->getComponent<GfComPropertyPc>(gf::GFCOM_SLOT_PROPERTY);
    if (StateUtilField::isTurnEndRangeCacheInput(*property, m_dir)) {
        requestState(7);
        return;
    }
    if (m_walk) {
        MoveUtilField::updateMoveWalkTurn(info, *property, m_dir);
    } else {
        MoveUtilField::updateMoveTurn(info, *property, m_dir);
    }
}

void StateFieldStopBrake::enter(GfComBehaviorPc* behavior, ai::State* prev) {
    behavior->m_owner->findComponent<GfComPropertyPc>(gf::GFCOM_SLOT_PROPERTY)->m_moveVec2.y = 0.0f;
    m_stopped = false;
}

void StateFieldStopBrake::leave(GfComBehaviorPc* behavior, ai::State* next) {}

void StateFieldStopBrake::update(GfComBehaviorPc* behavior, const fw::UpdateInfo& info) {
    GfComPropertyPc* property = behavior->m_owner->getComponent<GfComPropertyPc>(gf::GFCOM_SLOT_PROPERTY);
    GfComAsm* comAsm = behavior->m_owner->getComponent<GfComAsm>(gf::GFCOM_SLOT_ANIM);
    if (property->existInputXY() && StateUtilField::execAsmCmd(*comAsm, ASM_CMD_ID_FIELD_MOVE)) {
        if (StateUtilField::isInputInverseDir(*property)) {
            requestState(4);
        } else {
            requestState(7);
        }
        return;
    }
    const GfPropertyField::MoveParam* param =
        property->m_field.m_paramList->getAdapter(0).get<GfPropertyField::MoveParam>();
    MoveUtilField::updateBrake(info, *property);
    float speed = property->m_velocity.length();
    if (speed <= 0.0f && (param->m_brakeStopSpeed != 0.0f
                              ? strcmp(comAsm->getStateName(static_cast<AnimLayer>(0)), "S_idle") == 0
                              : StateUtilField::execAsmCmd(*comAsm, ASM_CMD_ID_FIELD_IDLE))) {
        requestState(3);
        return;
    }
    if (param->m_brakeStopSpeed != 0.0f && !m_stopped && speed <= param->m_brakeStopSpeed &&
        StateUtilField::execAsmCmd(*comAsm, ASM_CMD_ID_FIELD(5))) {
        m_stopped = true;
        StateUtil::setEnableDownIK(*behavior, true);
        property->m_velocity = mm::Vec3::zero;
    }
    StateUtilField::setAsmSpeedMove(*property);
}

}}
