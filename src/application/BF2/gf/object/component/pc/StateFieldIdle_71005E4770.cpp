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

inline const char* StateFieldIdle::getName() const {
    return "StateFieldIdle";
}

inline void StateFieldIdle::onEnter(void* owner, ai::State* prev) {
    enter(static_cast<GfComBehaviorPc*>(owner), prev);
}

inline void StateFieldIdle::onLeave(void* owner, ai::State* next) {
    leave(static_cast<GfComBehaviorPc*>(owner), next);
}

inline void StateFieldIdle::onStep(void* owner, const void* arg) {
    update(static_cast<GfComBehaviorPc*>(owner), *static_cast<const fw::UpdateInfo*>(arg));
}

void StateFieldOnGround::enter(GfComBehaviorPc* behavior, ai::State* prev) {
    StateUtilField::setAccessFlag(*behavior, true);
    StateUtil::setEnableFootStep(*behavior, true);
    m_keepAccess = false;
    m_keepLure = false;
    StateUtilField::setEnableLure(*behavior, true);
    if (AccessPlugin* plugin = behavior->getPlugin<AccessPlugin>(4)) {
        plugin->m_accessKinds = 0x2E;
    }
}

void StateFieldOnGround::leave(GfComBehaviorPc* behavior, ai::State* next) {
    if (!m_keepAccess) {
        StateUtilField::setAccessFlag(*behavior, false);
    }
    StateUtil::setEnableFootStep(*behavior, false);
    if (!m_keepLure) {
        StateUtilField::setEnableLure(*behavior, false);
    }
    if (AccessPlugin* plugin = behavior->getPlugin<AccessPlugin>(4)) {
        plugin->m_accessKinds = 0;
    }
}

void StateFieldIdle::update(GfComBehaviorPc* behavior, const fw::UpdateInfo& info) {
    GfComPropertyPc* property = behavior->m_owner->getComponent<GfComPropertyPc>(gf::GFCOM_SLOT_PROPERTY);
    GfComAsm* comAsm = behavior->m_owner->getComponent<GfComAsm>(gf::GFCOM_SLOT_ANIM);
    const char* state = comAsm->getStateName(AnimLayer(0));
    StateUtil::setEnableLookIK(*behavior, state != nullptr && strcmp(state, "S_idle") == 0);
    if (property->existInputXY() && StateUtilField::execAsmCmd(*comAsm, ASM_CMD_ID_FIELD(1))) {
        if (StateUtilField::isInputInverseDir(*property)) {
            requestState(4);
        } else {
            requestState(7);
        }
    }
}

bool StateFieldIdle::recieveMessage(void* owner, fw::MessageObject* from, fw::Message& msg) {
    GfComBehaviorPc* behavior = static_cast<GfComBehaviorPc*>(owner);
    switch (msg.m_id) {
    case MsgPcFieldHighJump::ID:
        procMsgPcFieldHighJump(behavior, from, static_cast<MsgPcFieldHighJump&>(msg));
        return true;
    case MsgPcFieldTestEnableUniqueMotion::ID:
        procMsgPcFieldTestEnableUniqueMotion(behavior, from, static_cast<MsgPcFieldTestEnableUniqueMotion&>(msg));
        return true;
    case MsgPcFieldSetUniqueMotion::ID:
        procMsgPcFieldSetUniqueMotion(behavior, from, static_cast<MsgPcFieldSetUniqueMotion&>(msg));
        return true;
    }
    return false;
}

void StateFieldIdle::procMsgPcFieldSetUniqueMotion(GfComBehaviorPc* behavior, fw::MessageObject* from,
                                                   MsgPcFieldSetUniqueMotion& msg) {
    if (GfGameRide::isVehicle(static_cast<GfObj*>(behavior->m_owner)->m_handle)) {
        return;
    }
    GfComAsm* comAsm = behavior->m_owner->getComponent<GfComAsm>(gf::GFCOM_SLOT_ANIM);
    if (comAsm == nullptr) {
        return;
    }
    const char* state = comAsm->getStateName(AnimLayer(0));
    if (state == nullptr || strcmp("S_idle", state) != 0) {
        return;
    }
    if (!checkSpace(behavior)) {
        return;
    }
    if (GfComAsm* motionAsm = behavior->m_owner->getComponent<GfComAsm>(gf::GFCOM_SLOT_ANIM)) {
        unsigned int motion = msg.m_motion;
        msg.m_flag = StateUtilField::execAsmCmd(*motionAsm, ASM_CMD_ID_FIELD(motion < 3 ? motion + 0x22 : 0x22));
    }
}

void StateFieldIdleTurn::enter(GfComBehaviorPc* behavior, ai::State* prev) {
    behavior->m_owner->getComponent<GfComAsm>(gf::GFCOM_SLOT_ANIM)->setVariable("V_speed", 8.0f);
    GfComPropertyPc* property = behavior->m_owner->getComponent<GfComPropertyPc>(gf::GFCOM_SLOT_PROPERTY);
    property->m_velocity = mm::Vec3::zero;
    property->m_moveVec2.y = 0.0f;
    m_dir = property->m_inputDir.y * property->m_groundFrontDir + property->m_inputDir.x * property->m_stickSideDir;
    if (m_dir.isZero()) {
        m_dir = property->m_moveDirInv;
    } else {
        float length = m_dir.length();
        if (length <= 1e-6f) {
            m_dir = mm::Vec3::zero;
        } else {
            float scale = 1.0f / length;
            m_dir.x = scale * m_dir.x;
            m_dir.y = scale * m_dir.y;
            m_dir.z = scale * m_dir.z;
        }
    }
    StateUtilField::notifyTurn(*behavior);
}

void StateFieldIdleTurn::leave(GfComBehaviorPc* behavior, ai::State* next) {
    GfComPropertyPc* property = behavior->m_owner->getComponent<GfComPropertyPc>(gf::GFCOM_SLOT_PROPERTY);
    property->m_velocity = mm::Vec3::zero;
    property->m_moveVec2.y = 0.0f;
}

void StateFieldIdleTurn::update(GfComBehaviorPc* behavior, const fw::UpdateInfo& info) {
    GfComPropertyPc* property = behavior->m_owner->getComponent<GfComPropertyPc>(gf::GFCOM_SLOT_PROPERTY);
    if (StateUtilField::isTurnEndRangeCacheInput(*property, m_dir)) {
        GfComAsm* comAsm = behavior->m_owner->getComponent<GfComAsm>(gf::GFCOM_SLOT_ANIM);
        if (!property->existInputXY() && StateUtilField::execAsmCmd(*comAsm, ASM_CMD_ID_FIELD(0))) {
            requestState(3);
            return;
        }
        StateUtilField::execAsmCmd(*comAsm, ASM_CMD_ID_FIELD(1));
        const char* state = comAsm->getStateName(AnimLayer(0));
        if (state != nullptr && strcmp(state, "S_move") == 0) {
            requestState(7);
            return;
        }
    }
    MoveUtilField::updateMoveTurn(info, *property, m_dir);
}

}}
