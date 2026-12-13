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

void StateFieldOnWall::enter(GfComBehaviorPc* behavior, ai::State*) {
    GfComPropertyPc* property = behavior->m_owner->getComponent<GfComPropertyPc>(gf::GFCOM_SLOT_PROPERTY);
    property->m_field.m_statusFlags |= 0x20;
    StateUtilField::setAccessFlag(*behavior, true);
    StateUtil::setEnvSensor(*behavior, 0x100, true);
    property->m_field.m_wallBlend = property->m_field.m_wallBlendTarget;
    m_wallInfo = *property->m_field.getWallInfo();
    MsgPcFieldNotifyWall msg;
    msg.m_plane = m_wallInfo.m_plane;
    msg.m_pos = property->m_pos;
    msg.m_rot = property->m_rot;
    msg.m_type = 0;
    StateUtilField::sendMessageWallChilds(*property, msg);
    if (AccessPlugin* plugin = behavior->getPlugin<AccessPlugin>(4)) {
        plugin->m_accessKinds = 8;
    }
}

void StateFieldOnWall::update(GfComBehaviorPc* behavior, const fw::UpdateInfo&) {
    GfComPropertyPc* property = behavior->m_owner->getComponent<GfComPropertyPc>(gf::GFCOM_SLOT_PROPERTY);
    if (StateUtilField::isWallDetach(*property) &&
        StateUtilField::execAsmCmd(*behavior->m_owner->getComponent<GfComAsm>(gf::GFCOM_SLOT_ANIM), ASM_CMD_ID_FIELD(0x14))) {
        requestState(0x2C);
        return;
    }
    GfObj* target = StateUtilField::getAccessTarget(*behavior);
    if (target != nullptr && property->m_inputFlags[0]) {
        MsgPcFieldGetAccessType msg;
        behavior->getObj()->sendMessage(target, msg);
        if (msg.m_type == 3) {
            requestState(0x30);
            return;
        }
    }
    if (StateUtilField::isWallFall(*property) &&
        StateUtilField::execAsmCmd(*behavior->m_owner->getComponent<GfComAsm>(gf::GFCOM_SLOT_ANIM), ASM_CMD_ID_FIELD(6))) {
        requestState(0xF);
        return;
    }
    if (const EnviromentSensor::WallInfo* info = StateUtil::getClimbWallInfo(*behavior)) {
        property->m_field.m_wallInfo = *info;
        property->m_field.m_statusFlags |= 0x40;
        m_wallInfo = *info;
    }
}

}}
