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

void StateFieldJump::enter(GfComBehaviorPc* behavior, ai::State* prev) {
    GfComPropertyPc* property = behavior->m_owner->getComponent<GfComPropertyPc>(gf::GFCOM_SLOT_PROPERTY);
    property->m_moveVec2.x = 0.0f;
    property->m_moveVec2.y = 0.0f;
    m_time = 0.0f;
    m_speed = 0.0f;
    m_fromSlide = false;
    if (prev != nullptr && prev->m_stateID == 0x36) {
        m_fromSlide = true;
    }
    SCOM_FIELD_VOICE::createJump(ParamObj(behavior->getObj()->m_handle));
}

void StateFieldJump::leave(GfComBehaviorPc* behavior, ai::State* next) {
    if (next != nullptr && next->m_stateID != 0xD && next->m_stateID != 0xF) {
        StateUtilField::notifyJumpEnd(*behavior);
    }
}

void StateFieldJump::update(GfComBehaviorPc* behavior, const fw::UpdateInfo& info) {
    GfComPropertyPc* property = behavior->m_owner->getComponent<GfComPropertyPc>(gf::GFCOM_SLOT_PROPERTY);
    GfComAsm* comAsm = behavior->m_owner->getComponent<GfComAsm>(gf::GFCOM_SLOT_ANIM);
    const Param* param = property->m_paramList->getAdapter(1).get<Param>();
    anm::QsTransform locomotion = *comAsm->getLocomotion();
    locomotion.m_translation = param->m_locomotionScale * locomotion.m_translation;
    property->setLocomotion(locomotion);
    m_time += info.m_deltaTime;
    if (!StateUtilField::ignoreOnGroundJump(*property, m_time)) {
        if (property->m_stateFlags & 0x10) {
            if (!StateUtilField::isSlideGroundLanding(*property) ||
                !StateUtilField::execAsmCmd(*comAsm, ASM_CMD_ID_FIELD(0x19))) {
                if (property->m_moveSpeed > 0.0f && StateUtilField::execAsmCmd(*comAsm, ASM_CMD_ID_FIELD_MOVE)) {
                    StateUtilField::onLandSliding(*behavior);
                    requestState(0x37);
                } else if (StateUtilField::isBigLandDistance(*behavior)) {
                    StateUtilField::execAsmCmd(*comAsm, ASM_CMD_ID_FIELD(4));
                    requestState(0xE);
                } else {
                    StateUtilField::execAsmCmd(*comAsm, ASM_CMD_ID_FIELD(3));
                    requestState(0xD);
                }
                return;
            }
            requestState(0x36);
            return;
        }
        if (StateUtilField::isSlideSlope(*property) && StateUtilField::execAsmCmd(*comAsm, ASM_CMD_ID_FIELD(0x19))) {
            requestState(0x36);
            return;
        }
    }
    if (comAsm->isEnd(static_cast<AnimLayer>(0)) &&
        strcmp(comAsm->getStateName(static_cast<AnimLayer>(0)), "S_jump_01") == 0) {
        property->m_moveVec2.x = m_speed;
        property->m_stateFlags &= ~4u;
        if (StateUtilField::execAsmCmd(*comAsm, ASM_CMD_ID_FIELD(6))) {
            requestState(0xF);
            return;
        }
    }
    const GfComPropertyPc::Locomotion* applied = property->getLocomotion();
    if (mm::fabs(applied->m_translation.y) > 1.1920929e-07f) {
        m_speed = applied->m_translation.y / info.m_deltaTime;
    }
    if (m_fromSlide) {
        return;
    }
    if (StateUtilField::isBackRangeAir(*property)) {
        MoveUtilField::updateMoveJumpBack(info, *property);
    } else {
        MoveUtilField::updateMoveJump(info, *property);
    }
}

}}
