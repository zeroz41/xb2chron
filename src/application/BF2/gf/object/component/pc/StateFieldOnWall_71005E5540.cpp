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
#include "gf/FileStaticVec3.h"   // Switch 2: these units construct its two constants

namespace gf {
namespace pc {

void StateFieldSlide::enter(GfComBehaviorPc* behavior, ai::State*) {
    behavior->m_owner->findComponent<GfComPropertyPc>(gf::GFCOM_SLOT_PROPERTY)->m_field.m_statusFlags |= 0x800;
}

void StateFieldSlide::leave(GfComBehaviorPc* behavior, ai::State*) {
    behavior->m_owner->findComponent<GfComPropertyPc>(gf::GFCOM_SLOT_PROPERTY)->m_field.m_statusFlags &= ~0x800;
}

void StateFieldSlide::update(GfComBehaviorPc*, const fw::UpdateInfo&) {}

void StateFieldSlideMove::enter(GfComBehaviorPc* behavior, ai::State*) {
    GfComPropertyPc* property = behavior->m_owner->findComponent<GfComPropertyPc>(gf::GFCOM_SLOT_PROPERTY);
    mm::Vec3 velocity =
        property->m_velocity + mm::Vec3::unitY * property->m_moveVec2.x + property->pad_d0 * property->m_moveSpeed;
    property->m_moveSpeed = property->pad_d0.dot(velocity);
    property->m_velocity = mm::Vec3::zero;
    property->m_moveVec2.x = 0.0f;
    property->m_moveVec2.y = 0.0f;
    mm::Vec3 angles(0.7853982f, 0.0f, 0.0f);
    StateUtil::changeGroundAnglesForMotion(*behavior, angles);
}

void StateFieldSlideMove::leave(GfComBehaviorPc* behavior, ai::State*) {
    StateUtil::changeGroundAnglesForMotion(*behavior, mm::Vec3::zero);
}

void StateFieldSlideMove::update(GfComBehaviorPc* behavior, const fw::UpdateInfo& info) {
    GfComPropertyPc* property = behavior->m_owner->getComponent<GfComPropertyPc>(gf::GFCOM_SLOT_PROPERTY);
    GfComAsm* comAsm = behavior->m_owner->getComponent<GfComAsm>(gf::GFCOM_SLOT_ANIM);
    if (StateUtilField::isEndSlipPosuture(*behavior) && StateUtilField::execAsmCmd(*comAsm, ASM_CMD_ID_FIELD_MOVE)) {
        if (property->existInputXY()) {
            requestState(7);
        } else {
            requestState(0x37);
        }
        return;
    }
    if (StateUtilField::isFallFromSlideState(*property) && StateUtilField::execAsmCmd(*comAsm, ASM_CMD_ID_FIELD_FALL)) {
        requestState(0xF);
        return;
    }
    if (property->m_inputFlags[2] && (property->m_field.m_statusFlags & 0x20000) &&
        StateUtilField::execAsmCmd(*comAsm, ASM_CMD_ID_FIELD(2))) {
        requestState(0xC);
        return;
    }
    MoveUtilField::updateMoveSlide(info, *property);
}

void StateFieldSlideLandBrake::enter(GfComBehaviorPc* behavior, ai::State*) {
    // null test written here, not via getComponent: through the inlined getter clang drops the check the original keeps
    fw::ComponentObject* component = behavior->m_owner->m_components[gf::GFCOM_SLOT_PROPERTY];
    GfComPropertyPc* property = component != nullptr ? mm::mtl::rttiCast<GfComPropertyPc>(component) : nullptr;
    StateUtilField::setAsmSpeedSlideBrake(*property);
    property->m_moveVec2.x = 0.0f;
}

void StateFieldSlideLandBrake::leave(GfComBehaviorPc*, ai::State*) {}

void StateFieldSlideLandBrake::update(GfComBehaviorPc* behavior, const fw::UpdateInfo&) {
    GfComPropertyPc* property = behavior->m_owner->getComponent<GfComPropertyPc>(gf::GFCOM_SLOT_PROPERTY);
    GfComAsm* comAsm = behavior->m_owner->getComponent<GfComAsm>(gf::GFCOM_SLOT_ANIM);
    if (StateUtilField::isFallFromSlideState(*property) && StateUtilField::execAsmCmd(*comAsm, ASM_CMD_ID_FIELD_FALL)) {
        requestState(0xF);
        return;
    }
    if (property->m_inputFlags[2] && (property->m_field.m_statusFlags & 0x20000) &&
        StateUtilField::execAsmCmd(*comAsm, ASM_CMD_ID_FIELD(2))) {
        requestState(0xC);
        return;
    }
    if (StateUtilField::isStartSlidePosuture(*behavior) && StateUtilField::execAsmCmd(*comAsm, ASM_CMD_ID_FIELD(0x19))) {
        requestState(0x36);
        return;
    }
    if (property->existInputXY()) {
        property->m_moveSpeed = 0.0f;
        requestState(7);
        return;
    }
    if (StateUtilField::isSlideStop(*property) && StateUtilField::execAsmCmd(*comAsm, ASM_CMD_ID_FIELD_IDLE)) {
        requestState(3);
        return;
    }
    StateUtilField::setAsmSpeedSlideBrake(*property);
}

}}
