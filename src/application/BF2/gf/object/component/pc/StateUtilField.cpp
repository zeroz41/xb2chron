#include "gf/pc/StateUtilField.h"
#include "classes/gf/pc/GfPropertyField.h"
#include "classes/gf/GfComPropertyPc.h"
#include "classes/gf/GfComBehaviorPc.h"
#include "classes/gf/GfComAsm.h"
#include "classes/gf/GfGameRide.h"
#include "classes/gf/GfObj.h"
#include "gf/MsgGameRideEvent.h"
#include "gf/MsgPcFieldNotifyRiderEvent.h"
#include "gf/pc/StateUtil.h"
#include "gf/GfObjUtil.h"
#include "classes/gf/pc/AccessPlugin.h"
#include "classes/gf/pc/FallIntoColiPlugin.h"
#include "classes/gf/pc/LookAtPlugin.h"
#include "classes/gf/pc/LurePlugin.h"
#include "classes/gf/pc/WaterInPlugin.h"
#include "mm/Plane.h"
#include "classes/gf/GfGamePlayerFormation.h"
#include "classes/gf/GfComTransform.h"
#include "gf/pc/AgentUtilField.h"
#include "classes/gf/GfObjProperty.h"
#include "gf/GfTargetProperty.h"
#include "gf/MsgPcFieldNotifySkillEvent.h"
#include "classes/gf/pc/FadePlugin.h"
#include "classes/gf/GfGamePlayerCamera.h"
#include "gf/pc/MoveUtilField.h"
#include "classes/gf/GfAppendHandles.h"
#include "classes/gf/pc/FallDistancePlugin.h"
#include "gf/MsgUnk_1000022.h"
#include "float.h"
#include "string.h"
#include "fw/MessageObjectPost.h"
#include "classes/gf/GfGameMoverSwitcher.h"
#include "gf/MsgUnk_1000032.h"
#include "gf/FileStaticVec3.h"   // Switch 2: these units construct its two constants
#include "classes/gf/GfComCollider.h"
#include "classes/fw/ColiObject.h"
#include "classes/gf/pc/FallDamagePlugin.h"
#include "classes/gf/pc/AttachPlugin.h"

namespace gf { namespace pc {

void StateUtilField::notifySkillAct(gf::GfComBehaviorPc& behavior, bool act) {
    GfComPropertyPc* property = behavior.m_owner->getComponent<GfComPropertyPc>(gf::GFCOM_SLOT_PROPERTY);
    if (property == nullptr) {
        return;
    }
    if (GfObj* obj = GfObjUtil::getObj(property->m_field.m_noticeSender)) {
        MsgPcFieldNotifySkillEvent msg(!act);
        fw::MessageObject* sender = &static_cast<fw::MessageObject&>(*behavior.getObj());
        static_cast<fw::MessageObject*>(obj)->recieveMessage(sender, msg);
        if (!act) {
            property->m_field.m_noticeSender = reinterpret_cast<GF_OBJ_HANDLE*>(-1);
        }
    }
}

bool StateUtilField::execAsmCmd(gf::GfComAsm& comAsm, ASM_CMD_ID_FIELD id) {
    return comAsm.execCmd(getASMCmdNameField(id), gf::AnimLayer(0));
}

bool StateUtilField::requestBattleStart(gf::GfComPropertyPc& property) {
    if (property.m_battleStartKind != 2) {
        return false;
    }
    if (GfGameRide::testRideOn()) {
        GfGameRide* ride = GfGameRide::sys();
        property.getObj()->postMessage(ride, MsgGameRideEvent(1), 0.0f);
    } else {
        GfGameMoverSwitcher* switcher = GfGameMoverSwitcher::sys();
        property.getObj()->postMessage(switcher, MsgUnk_1000032(1), 0.0f);
    }
    return true;
}

void StateUtilField::notifyRiderEvent(gf::GfComBehaviorPc& behavior, VehicleEvent event) {
    MsgPcFieldNotifyRiderEvent msg(event);
    StateUtil::sendMessageToRider(behavior, msg);
}

void StateUtilField::requestGetOffRider(gf::GfComBehaviorPc& behavior) {
    if (GfGameRide* ride = GfGameRide::sys()) {
        MsgGameRideEvent msg(2);
        fw::MessageObject* sender = &static_cast<fw::MessageObject&>(*behavior.getObj());
        static_cast<fw::MessageObject*>(ride)->recieveMessage(sender, msg);
    }
}

bool StateUtilField::testVechile(gf::GfComBehaviorPc& behavior) {
    return GfGameRide::isVehicle(behavior.getObj()->m_handle);
}

void StateUtilField::setEnableFallIntoColi(gf::GfComBehaviorPc& behavior, bool enable) {
    if (FallIntoColiPlugin* plugin = behavior.getPlugin<FallIntoColiPlugin>(9)) {
        plugin->setActivate(enable);
    }
}

void StateUtilField::setAccessFlag(gf::GfComBehaviorPc& behavior, bool flag) {
    if (AccessPlugin* plugin = behavior.getPlugin<AccessPlugin>(4)) {
        plugin->setActivate(flag);
    }
}

void StateUtilField::setLookAtFlag(gf::GfComBehaviorPc& behavior, bool flag) {
    GfComPropertyPc* property = behavior.m_owner->getComponent<GfComPropertyPc>(gf::GFCOM_SLOT_PROPERTY);
    if (flag) {
        property->m_field.m_statusFlags |= 0x2;
    } else {
        property->m_field.m_statusFlags &= ~0x2;
    }
    if (StateUtil::getTarget(behavior) == reinterpret_cast<GF_OBJ_HANDLE*>(-1)) {
        if (LookAtPlugin* plugin = behavior.getPlugin<LookAtPlugin>(5)) {
            plugin->setActivate(flag);
        }
    }
}

void StateUtilField::setEnableLure(gf::GfComBehaviorPc& behavior, bool enable) {
    if (LurePlugin* plugin = behavior.getPlugin<LurePlugin>(15)) {
        plugin->setActivate(enable);
    }
}

gf::GfObj* StateUtilField::getLureTarget(gf::GfComBehaviorPc& behavior) {
    if (LurePlugin* plugin = behavior.getPlugin<LurePlugin>(15)) {
        return GfObjUtil::getObj(plugin->m_target);
    }
    return nullptr;
}

gf::GF_OBJ_HANDLE* StateUtilField::getLureTargetHandle(gf::GfComBehaviorPc& behavior) {
    if (LurePlugin* plugin = behavior.getPlugin<LurePlugin>(15)) {
        return plugin->m_target;
    }
    return reinterpret_cast<GF_OBJ_HANDLE*>(-1);
}

gf::GfObj* StateUtilField::getAccessTarget(gf::GfComBehaviorPc& behavior) {
    if (AccessPlugin* plugin = behavior.getPlugin<AccessPlugin>(4)) {
        return GfObjUtil::getObj(plugin->m_target);
    }
    return nullptr;
}

bool StateUtilField::isStop(gf::GfComPropertyPc& property, unsigned int noInputFrames) {
    return property.m_field.getMoveParam()->m_stopFrames <= noInputFrames;
}

void StateUtilField::flipAutoRun(gf::GfComPropertyPc& property) {
    if (testAutoRun(property)) {
        setAutoRun(property, false);
    } else if (!property.m_velocity.isZero()) {
        setAutoRun(property, true);
    }
}

void StateUtilField::setAutoRun(gf::GfComPropertyPc& property, bool on) {
    property.m_field.m_statusFlags =
        on ? (property.m_field.m_statusFlags | 0x100) : (property.m_field.m_statusFlags & ~0x100);
    if (on) {
        mm::Vec3 dir =
            property.m_inputDir.x * property.m_stickSideDir + property.m_inputDir.y * property.m_groundFrontDir;
        float power = 0.0f;
        if (!dir.isZero()) {
            power = dir.length();
            dir.normalizeEst();
        } else {
            dir = property.m_moveDir;
        }
        property.m_field.m_autoRunDir = dir;
        property.m_field.m_autoRunPower = power;
    }
}

bool StateUtilField::testAutoRun(gf::GfComPropertyPc& property) {
    return (property.m_field.m_statusFlags & 0x100) != 0;
}

bool StateUtilField::isInputInverseDir(gf::GfComPropertyPc& property) {
    mm::Vec3 dir = property.m_inputDir.y * property.m_groundFrontDir + property.m_inputDir.x * property.m_stickSideDir;
    return dir.dot(property.m_moveDir) < 0.0f;
}

float StateUtilField::setAsmSpeedMove(gf::GfComPropertyPc& property) {
    GfComAsm* comAsm = property.m_owner->getComponent<GfComAsm>(gf::GFCOM_SLOT_ANIM);
    float speed = property.m_velocity.length();
    if (property.m_setupKind & 1) {
        float effect = MoveUtilField::getSpeedEffect(property) + 1.0f;
        speed = speed / effect;
        float maxSpeed = property.m_field.getParam<GfPropertyField::LandBrakeParam>(3)->m_maxSpeed;
        speed = effect * (speed < maxSpeed ? speed : maxSpeed);
    }
    float asmSpeed = speed * 60.0f * 60.0f / 1000.0f;
    comAsm->setVariable("V_speed", asmSpeed);
    return asmSpeed;
}

bool StateUtilField::isTurnEndRangeCacheInput(gf::GfComPropertyPc& property, const mm::Vec3& dir) {
    float angle = mm::acos(mm::clamp(dir.dot(property.m_moveDir), -1.0f, 1.0f));
    return property.m_field.getMoveParam()->m_turnEndRange >= angle;
}

void StateUtilField::setAutoRunInput(gf::GfComPropertyPc& property) {
    if (property.existInputXY()) {
        mm::Vec3 dir;
        dir = property.m_inputDir.x * property.m_stickSideDir + property.m_inputDir.y * property.m_groundFrontDir;
        dir.normalizeEst();
        property.m_field.m_autoRunDir = dir;
        property.setInputDirPow(dir, property.m_field.m_autoRunPower);
    } else {
        property.setInputDirPow(property.m_field.m_autoRunDir, property.m_field.m_autoRunPower);
    }
}

bool StateUtilField::isBackRangeAir(gf::GfComPropertyPc& property) {
    float angle = calcInputDiffAngleVel(property);
    return angle >= property.m_field.getMoveParam()->m_backRangeAir;
}

bool StateUtilField::ignoreOnGroundJump(gf::GfComPropertyPc& property, float time) {
    return property.m_field.getMoveParam()->m_groundIgnoreTime > time;
}

void StateUtilField::notifyTurn(gf::GfComBehaviorPc& behavior) {
    GfComPropertyPc* property = behavior.m_owner->getComponent<GfComPropertyPc>(gf::GFCOM_SLOT_PROPERTY);
    if (property->m_setupKind == 0) {
        GfGamePlayerFormation::sys()->m_flip ^= 1;
    }
}

void StateUtilField::setIdleStatus(gf::GfComPropertyPc& property, bool idle) {
    if (idle) {
        property.m_field.m_statusFlags |= 0x4;
    } else {
        property.m_field.m_statusFlags &= ~0x4;
    }
}

void StateUtilField::setAirStatus(gf::GfComBehaviorPc& behavior, bool air) {
    GfComPropertyPc* property = behavior.m_owner->getComponent<GfComPropertyPc>(gf::GFCOM_SLOT_PROPERTY);
    if (air) {
        property->m_field.m_statusFlags |= 0x200;
    } else {
        property->m_field.m_statusFlags &= ~0x200;
    }
}

void StateUtilField::setSpecialActStatus(gf::GfComBehaviorPc& behavior, bool status) {
    GfComPropertyPc* property = behavior.m_owner->getComponent<GfComPropertyPc>(gf::GFCOM_SLOT_PROPERTY);
    if (status) {
        property->m_field.m_statusFlags |= 0x400;
    } else {
        property->m_field.m_statusFlags &= ~0x400;
    }
}

bool StateUtilField::isStartSlidePosuture(gf::GfComBehaviorPc& behavior) {
    GfComPropertyPc* property = behavior.m_owner->getComponent<GfComPropertyPc>(gf::GFCOM_SLOT_PROPERTY);
    const GfComPropertyPc::SlideParam* param = property->getParamAdapter(4).get<GfComPropertyPc::SlideParam>();
    if (StateUtil::isOnSlideGround(behavior)) {
        if (property->pad_f0 >= param->m_startSlideValue) {
            return true;
        }
        mm::Vec3 velocity =
            property->m_velocity + mm::Vec3::unitY * property->m_moveVec2.x + property->pad_d0 * property->m_moveSpeed;
        if (property->pad_d0.dot(velocity) >= param->m_startSlideSpeed) {
            return true;
        }
    }
    return false;
}

bool StateUtilField::isEndSlipPosuture(gf::GfComBehaviorPc& behavior) {
    GfComPropertyPc* property = behavior.m_owner->getComponent<GfComPropertyPc>(gf::GFCOM_SLOT_PROPERTY);
    const GfComPropertyPc::SlideParam* param = property->getParamAdapter(4).get<GfComPropertyPc::SlideParam>();
    if (isSlideSlope(*property)) {
        return false;
    }
    mm::Vec3 velocity =
        property->m_velocity + mm::Vec3::unitY * property->m_moveVec2.x + property->pad_d0 * property->m_moveSpeed;
    return property->pad_d0.dot(velocity) <= param->m_landSpeed;
}

bool StateUtilField::isSlideSlope(gf::GfComPropertyPc& property) {
    const EnviromentSensor* sensor = property.getEnvSensor();
    bool slope = false;
    bool inRange;
    if ((sensor->m_flags & 1) && (sensor->m_vertical.m_ground.m_attr & 0x20)) {
        const GfComPropertyPc::SlideParam* param = property.getParamAdapter(4).get<GfComPropertyPc::SlideParam>();
        float cosine = mm::clamp(sensor->m_vertical.m_ground.m_plane.normal.dot(mm::Vec3::unitY), -1.0f, 1.0f);
        if (mm::acos(cosine) * 57.2957764f > param->m_slopeAngle) {
            slope = true;
            float height = property.m_pos.y - sensor->m_vertical.m_ground.m_pos.y;
            inRange = height >= -0.001f && height <= param->m_slopeHeight;
        }
    }
    return slope && inRange;
}

void StateUtilField::onLandSliding(gf::GfComBehaviorPc& behavior) {
    GfComPropertyPc* property = behavior.m_owner->getComponent<GfComPropertyPc>(gf::GFCOM_SLOT_PROPERTY);
    const GfComPropertyPc::SlideParam* param = property->getParam<GfComPropertyPc::SlideParam>(4);
    float speed = property->m_moveSpeed;
    property->m_moveSpeed = speed < param->m_landSpeed ? speed : param->m_landSpeed;
    property->m_velocity = mm::Vec3::zero;
}

bool StateUtilField::isBigLandDistance(gf::GfComBehaviorPc& behavior) {
    if (FallDistancePlugin* plugin = behavior.getPlugin<FallDistancePlugin>(17)) {
        GfComPropertyPc* property = behavior.m_owner->getComponent<GfComPropertyPc>(gf::GFCOM_SLOT_PROPERTY);
        const GfComPropertyPc::GravityParam* param = property->getParamAdapter(1).get<GfComPropertyPc::GravityParam>();
        return plugin->calcDistance(property->m_pos) + 0.01f >= param->m_bigLandDistance;
    }
    return false;
}

void StateUtilField::notifyJumpEnd(gf::GfComBehaviorPc& behavior) {
    if (GfAppendHandles* handles = GfObjUtil::getExtraMountObject(behavior.getObj()->m_handle)) {
        MsgUnk_1000022 msg;
        handles->sendMessage(behavior.getObj(), msg);
    }
}

void StateUtilField::setEnableWaterIn(gf::GfComBehaviorPc& behavior, bool enable) {
    if (WaterInPlugin* plugin = behavior.getPlugin<WaterInPlugin>(18)) {
        plugin->setActivate(enable);
    }
}

bool StateUtilField::isBigSplashFallSpeed(gf::GfComBehaviorPc& behavior) {
    GfComPropertyPc* property = behavior.m_owner->getComponent<GfComPropertyPc>(gf::GFCOM_SLOT_PROPERTY);
    const GfComPropertyPc::GravityParam* param =
        property->getParamAdapter(1).get<GfComPropertyPc::GravityParam>();
    float speed = property->getLocomotion()->m_translation.y + property->m_moveSpeed * property->pad_d0.y;
    speed = property->m_colVel.y + speed;
    speed = property->m_moveVec2.x + speed;
    return speed <= -param->m_bigSplashFallSpeed;
}

void StateUtilField::setWaterDiveMove(gf::GfComPropertyPc& property, bool dive) {
    GfComTransform* transform = property.m_owner->getComponent<GfComTransform>(gf::GFCOM_SLOT_TRANSFORM);
    fw::Transform& local = transform->m_childFrame->getLocalTransformForWrite();
    if (dive) {
        float surface = property.m_waterSurfaceY - property.m_chestHeight;
        mm::Vec3 pos(property.m_pos);
        local.position = mm::Vec3(0.0f, property.m_pos.y - surface, 0.0f);
        pos.y = surface;
        property.m_pos = pos;
        property.m_wallJumpState = 1;
    } else {
        local.position = mm::Vec3::zero;
        local.rotation = mm::Quat::identity;
        property.m_owner->findComponent<GfComBehaviorPc>(gf::GFCOM_SLOT_BEHAVIOR)->resetHeadColPosition(property.m_transform);
        property.m_wallJumpState = 0;
    }
    transform->m_childFrame->syncWorldTransform();
}

bool StateUtilField::isSwimMoveFromAir(gf::GfComPropertyPc& property) {
    const GfPropertyField::WaterParam* param =
        property.m_field.m_paramList->getAdapter(9).get<GfPropertyField::WaterParam>();
    float speed = property.m_velocity.length();
    if (!property.existInputXY()) {
        return false;
    }
    return speed >= param->m_swimMoveFromAirSpeed;
}

void StateUtilField::startWaterWarpFade(gf::GfComBehaviorPc& behavior) {
    behavior.getPlugin<FadePlugin>(11)->setActivate(true);
}

bool StateUtilField::isInterruptionWater(gf::GfComPropertyPc& property) {
    float surface = property.m_waterSurfaceY - property.m_chestHeight;
    return property.m_pos.y - surface >= 0.2f;
}

float StateUtilField::getChildFrameHeight(gf::GfComponent& component) {
    GfComTransform* transform = component.m_owner->getComponent<GfComTransform>(gf::GFCOM_SLOT_TRANSFORM);
    fw::ReferenceFrame* frame = transform->m_childFrame.operator->();
    frame->syncLocalTransform();
    return frame->m_localTransform.position.y;
}

void StateUtilField::setChildFrameHeight(gf::GfComponent& component, float height) {
    GfComTransform* transform = component.m_owner->getComponent<GfComTransform>(gf::GFCOM_SLOT_TRANSFORM);
    transform->m_childFrame->getLocalTransformForWrite().position.y = height;
}

void StateUtilField::setAsmSpeedSwim(gf::GfComPropertyPc& property) {
    const GfPropertyField::SwimSpeedParam* param =
        property.m_field.m_paramList->getAdapter(10).get<GfPropertyField::SwimSpeedParam>();
    float speed = property.m_velocity.length();
    float range = param->m_maxSpeed - param->m_minSpeed;
    float rate;
    if (mm::fabs(range) > FLT_EPSILON) {
        rate = (speed - param->m_minSpeed) / range;
    } else {
        rate = 0.0f;
    }
    rate = mm::clamp(rate, 0.0f, 1.0f);
    const GfPropertyField::WaterParam* water = property.m_field.getParam<GfPropertyField::WaterParam>(9);
    rate = rate + (1.0f - rate) * water->m_swimMinAnimSpeed;
    property.m_owner->getComponent<GfComAsm>(gf::GFCOM_SLOT_ANIM)->setSpeed(rate, AnimLayer(0));
}

bool StateUtilField::isSwimFromAir(gf::GfComPropertyPc& property) {
    const GfPropertyField::WaterParam* param = property.m_field.getParam<GfPropertyField::WaterParam>(9);
    return property.m_moveVec2.x >= param->m_swimFromAirSpeed;
}

bool StateUtilField::testCloud(gf::GfComPropertyPc& property) {
    const EnviromentSensor* sensor = property.getEnvSensor();
    bool inWater = sensor->m_flags & 2;
    bool cloud = sensor->m_vertical.m_water.m_kind == 11;
    return inWater && cloud;
}

bool StateUtilField::isWallIdleMotion(gf::GfComAsm& comAsm) {
    const char* name = comAsm.getStateName(AnimLayer(0));
    if (name != nullptr && (strcmp(name, "S_climbidle_base") == 0 || strcmp(name, "S_climbidle_mirror") == 0)) {
        return true;
    }
    return false;
}

const GfPropertyField::WallInfo* StateUtilField::getWallInfoBase(gf::GfComPropertyPc& property) {
    const EnviromentSensor* sensor = property.getEnvSensor();
    const GfPropertyField::WallInfo* info = property.m_field.getWallInfo();
    if (info != nullptr && !(property.m_field.m_statusFlags & 0x10000)) {
        if (const GfPropertyField::WallInfo* sensed = sensor->getWallInfo()) {
            info = sensed;
        }
    }
    return info;
}

GfPropertyField::WALL_MOVE_MODE StateUtilField::decideWallMoveMode(gf::GfComPropertyPc& property) {
    if (!property.existInputXY()) {
        return GfPropertyField::WALL_MOVE_MODE(-1);
    }
    const GfPropertyField::WallInfo* wall;
    if ((property.m_stateFlags & 0x400) && (wall = property.m_field.getWallInfo()) != nullptr && (wall->m_flags & 0x80)) {
        float x = property.m_inputDir.x;
        float y = property.m_inputDir.y;
        float scale = 1.0f / ::sqrtf(x * x + y * y);
        mm::Vec2 dir(x * scale, y * scale);
        return GfPropertyField::WALL_MOVE_MODE(dir.x * mm::Vec2::unitY.x + dir.y * mm::Vec2::unitY.y >= 0.0f ? 0 : 4);
    }
    float x = property.m_inputDir.x;
    float y = property.m_inputDir.y;
    float scale = 1.0f / ::sqrtf(x * x + y * y);
    mm::Vec2 dir(x * scale, y * scale);
    float angle = mm::acos(mm::clamp(dir.x * mm::Vec2::unitY.x + dir.y * mm::Vec2::unitY.y, -1.0f, 1.0f));
    angle = dir.x >= 0.0f ? angle : -angle;
    angle += 0.392699093f;
    angle = angle >= 0.0f ? angle : angle + 6.28318548f;
    return GfPropertyField::WALL_MOVE_MODE(static_cast<unsigned int>(angle / 0.785398185f));
}

bool StateUtilField::isWallUpMove(GfPropertyField::WALL_MOVE_MODE mode) {
    return (mode == 0 || mode == 1) | (mode == 7);
}

ASM_CMD_ID_FIELD StateUtilField::getAsmID(GfPropertyField::WALL_MOVE_MODE mode) {
    switch (mode) {
    case 0:
    case 1:
    case 7:
        return ASM_CMD_ID_FIELD(13);  // "C_climbup"
    case 2:
        return ASM_CMD_ID_FIELD(15);  // "C_climbright"
    case 3:
    case 4:
    case 5:
        return ASM_CMD_ID_FIELD(14);  // "C_climbdown"
    case 6:
        return ASM_CMD_ID_FIELD(16);  // "C_climbleft"
    default:
        return ASM_CMD_ID_FIELD(12);  // "C_climbidle"
    }
}

bool StateUtilField::isWallFall(gf::GfComPropertyPc& property) {
    // the sensor is fetched but not read (the call stays in the original)
    const EnviromentSensor* sensor = property.getEnvSensor();
    GfComBehaviorPc* behavior = property.m_owner->getComponent<GfComBehaviorPc>(gf::GFCOM_SLOT_BEHAVIOR);
    return (StateUtil::getClimbWallInfo(*behavior) == nullptr) | property.m_inputFlags[3];
}

mm::Vec3 StateUtilField::calcWallPreparePosition(gf::GfComPropertyPc& property, const mm::Vec3& wallPos,
                                                 const mm::Plane& wallPlane) {
    mm::Vec3 pos = wallPos;
    const mm::Vec3& normal = wallPlane.normal;
    if (wallPos.y >= property.m_pos.y) {
        float dist = property.m_field.m_upLanding0Dist + property.m_field.m_wallBlendTarget;
        pos = mm::Vec3(dist * normal.x, dist * normal.y, dist * normal.z) + pos;
    } else {
        float dist = property.m_field.m_downLanding0Dist - property.m_field.m_wallBlendTarget;
        pos = pos - mm::Vec3(dist * normal.x, dist * normal.y, dist * normal.z);
    }
    return pos;
}

bool StateUtilField::isWallPreparePosition(gf::GfComPropertyPc& property, const mm::Vec3& preparePos) {
    mm::Vec3 diff = property.m_pos - preparePos;
    diff.y = 0.0f;
    float distSq = diff.dot(diff);
    const WallAiParam* param = AgentUtilField::getAIParamAdapter(property, PARAM_ID_FIELD_AI(5)).get<WallAiParam>();
    return distSq <= param->prepareRange * param->prepareRange;
}

bool StateUtilField::isEnableWallPrepare(gf::GfComPropertyPc& property) {
    if (property.m_setupKind == 0) {
        return false;
    }
    unsigned int index = property.m_setupKind - 2;
    GF_OBJ_HANDLE* handle = GfGamePlayerFormation::sys()->m_players[index].m_handle;
    if (handle == reinterpret_cast<GF_OBJ_HANDLE*>(-1)) {
        return false;
    }
    return GfObjUtil::getProperty(handle)->m_target->m_state == 3;
}

bool StateUtilField::isEnableWallAdsorptionStart(gf::GfComPropertyPc& property, const mm::Vec3& wallPos,
                                                 const mm::Vec3& preparePos) {
    const WallAiParam* param = AgentUtilField::getAIParamAdapter(property, PARAM_ID_FIELD_AI(5)).get<WallAiParam>();
    if (fn_71005DF660(property, wallPos, param->minDist)) {
        return false;
    }
    return isWallPreparePosition(property, preparePos);
}

bool StateUtilField::fn_71005DF660(gf::GfComPropertyPc& property, const mm::Vec3& pos, float range) {
    float rangeSq = range * range;
    GfGamePlayerFormation* formation = GfGamePlayerFormation::sys();
    // declared before the loop: the original keeps it in one stack slot across the unrolled iterations
    mm::Vec3 diff;
    for (unsigned int i = 0; i < 6; i++) {
        if (i == property.m_setupKind) {
            continue;
        }
        GF_OBJ_HANDLE* handle = formation->m_players[i].m_handle;
        if (handle == reinterpret_cast<GF_OBJ_HANDLE*>(-1)) {
            continue;
        }
        const GfObjProperty::TargetInfo* target = GfObjUtil::getProperty(handle)->m_target;
        if (target->m_state != 3) {
            continue;
        }
        diff = pos - target->pad_10;
        if (diff.dot(diff) <= rangeSq) {
            return true;
        }
    }
    return false;
}

void StateUtilField::sendMessageWallChilds(gf::GfComPropertyPc& property, fw::Message& msg) {
    GfComBehaviorPc* behavior = property.m_owner->getComponent<GfComBehaviorPc>(gf::GFCOM_SLOT_BEHAVIOR);
    GfGamePlayerFormation* formation = GfGamePlayerFormation::sys();
    // index 0 (the leader) skipped in the loop, not by starting at 1: the original reloads m_setupKind each
    // iteration, which a loop from 1 does not
    for (unsigned int i = 0; i < 9; i++) {
        if (i == 0) {
            continue;
        }
        const GfGamePlayerFormation::Player& player = formation->m_players[i];
        if ((property.m_setupKind == 0 && player.m_standalone) || property.m_setupKind == player.m_followIndex) {
            StateUtil::sendMessageGfObj(*behavior, player.m_handle, msg);
        }
    }
}

bool StateUtilField::isNearPlayer(gf::GfComPropertyPc& property, const mm::Vec3& pos, float range) {
    float rangeSq = range * range;
    GfGamePlayerFormation* formation = GfGamePlayerFormation::sys();
    for (unsigned int i = 0; i < 6; i++) {
        if (i != property.m_setupKind && formation->m_players[i].m_handle != reinterpret_cast<GF_OBJ_HANDLE*>(-1)) {
            mm::Vec3 diff = pos - GfObjUtil::getProperty(formation->m_players[i].m_handle)->m_target->pad_10;
            if (diff.dot(diff) <= rangeSq) {
                return true;
            }
        }
    }
    return false;
}

void StateUtilField::setWallMoveMode(gf::GfComBehaviorPc& behavior, bool on) {
    fw::ComponentObject* comp = behavior.m_owner->m_components[gf::GFCOM_SLOT_PROPERTY];
    GfComPropertyPc* property = comp != nullptr ? mm::mtl::rttiCast<GfComPropertyPc>(comp) : nullptr;
    fw::ColiObject* coli = behavior.m_owner->findComponent<GfComCollider>(gf::GFCOM_SLOT_COLLIDER)->getColiObject(0);
    if (on) {
        property->m_wallJumpState = 2;
        coli->clearState(fw::ColiState(0));
        coli->clearState(fw::ColiState(1));
    } else {
        property->m_wallJumpState = 0;
        coli->setState(fw::ColiState(0));
        coli->setState(fw::ColiState(1));
        if (FallDamagePlugin* plugin = behavior.getPlugin<FallDamagePlugin>(7)) {
            plugin->cacheMaxHeight(true);
        }
        if (FallDistancePlugin* plugin = behavior.getPlugin<FallDistancePlugin>(17)) {
            plugin->cacheMaxHeight(true);
        }
        behavior.resetHeadColPosition(property->m_transform);
    }
    property->m_field.m_statusFlags =
        (property->m_field.m_statusFlags & ~0x10) | (on ? 0x10 : 0);
    property->m_field.m_wallMoveMode = -1;
    if (AttachPlugin* plugin = behavior.getPlugin<AttachPlugin>(12)) {
        plugin->changeWallMode(on);
    }
}

bool StateUtilField::isWallClimbEnd(gf::GfComPropertyPc& property) {
    if (property.m_velocity.dot(mm::Vec3::unitY) <= 0.0f) {
        return false;
    }
    const EnviromentSensor* sensor = property.getEnvSensor();
    if ((sensor->m_flags & 2) && sensor->m_wallObj != reinterpret_cast<GF_OBJ_HANDLE*>(-1)) {
        return false;
    }
    GfComBehaviorPc* behavior = property.m_owner->findComponent<GfComBehaviorPc>(gf::GFCOM_SLOT_BEHAVIOR);
    const EnviromentSensor::GroundInfo* ground = StateUtil::getClimbEndGroundInfo(*behavior);
    if (ground == nullptr) {
        return false;
    }
    if (ground->m_plane.normal.dot(mm::Vec3::unitY) < 0.9f) {
        return false;
    }
    return property.m_pos.dot(ground->m_plane.normal) + ground->m_plane.d >= -property.m_field.m_upLanding1Height;
}

bool StateUtilField::isMovableWall(gf::GfComPropertyPc& property, GfPropertyField::WALL_MOVE_MODE mode) {
    bool movable = static_cast<unsigned int>(mode) < 8;
    if (property.m_field.m_statusFlags & 0x80) {
        movable &= !isWallUpMove(mode);
    }
    const EnviromentSensor* sensor = property.getEnvSensor();
    if (!movable) {
        return false;
    }
    if (!(sensor->m_flags & 2) || sensor->m_wallObj == reinterpret_cast<GF_OBJ_HANDLE*>(-1)) {
        return true;
    }
    if (!isWallUpMove(mode) || !(sensor->m_flags & 0x100)) {
        return true;
    }
    float height = fmaxf(property.m_field.m_climbUpTime + 1.3f, 0.0f);
    if (sensor->m_ground2.m_pos.y - property.m_pos.y <= height) {
        return false;
    }
    return true;
}

bool StateUtilField::isWallDetach(gf::GfComPropertyPc& property) {
    const EnviromentSensor* sensor = property.getEnvSensor();
    if (!(sensor->m_flags & 1) || (sensor->m_vertical.m_ground.m_attr & 0x10)) {
        return false;
    }
    const EnviromentSensor::GroundInfo& ground = sensor->m_vertical.m_ground;
    float dist = property.m_pos.dot(ground.m_plane.normal) + ground.m_plane.d;
    return dist < -property.m_field.m_downLanding1Height;
}


void StateUtilField::resetCameraForWall(gf::GfComBehaviorPc& behavior, Timing timing) {
    // the camera timing each Timing resets with (proposed name, not the original's: the symbols leave it
    // unnamed, lbl_71009C5A44)
    static const ResetCameraWallTiming TIMINGS[] = {
        ResetCameraWallTiming(0), ResetCameraWallTiming(1), ResetCameraWallTiming(2)};
    GfComPropertyPc* property = behavior.m_owner->findComponent<GfComPropertyPc>(gf::GFCOM_SLOT_PROPERTY);
    if (property->m_stateFlags & 0x400) {
        GfGamePlayerCamera::resetCameraClimb(TIMINGS[timing]);
    }
}

bool StateUtilField::isSlideGroundLanding(gf::GfComPropertyPc& property) {
    if (!(property.m_stateFlags & 0x10)) {
        return false;
    }
    const EnviromentSensor* sensor = property.getEnvSensor();
    if (!(sensor->m_flags & 1)) {
        return false;
    }
    if (!(sensor->m_vertical.m_ground.m_attr & 0x20)) {
        return false;
    }
    const GfComPropertyPc::SlideParam* param = property.getParamAdapter(4).get<GfComPropertyPc::SlideParam>();
    float cosine = mm::clamp(sensor->m_vertical.m_ground.m_plane.normal.dot(mm::Vec3::unitY), -1.0f, 1.0f);
    return mm::acos(cosine) * 57.2957764f > param->m_slopeAngle;
}

bool StateUtilField::isFallFromSlideState(gf::GfComPropertyPc& property) {
    const EnviromentSensor* sensor = property.getEnvSensor();
    if (!(sensor->m_flags & 1)) {
        return true;
    }
    const GfComPropertyPc::SlideParam* param = property.getParam<GfComPropertyPc::SlideParam>(4);
    return property.m_pos.y - sensor->m_vertical.m_ground.m_pos.y >= param->m_fallHeight;
}

void StateUtilField::setAsmSpeedSlideBrake(gf::GfComPropertyPc& property) {
    GfComAsm* comAsm = property.m_owner->getComponent<GfComAsm>(gf::GFCOM_SLOT_ANIM);
    comAsm->setVariable("V_speed", property.m_moveSpeed * 60.0f * 60.0f / 1000.0f);
}

bool StateUtilField::isSlideStop(gf::GfComPropertyPc& property) {
    const GfComPropertyPc::SlideParam* param = property.getParam<GfComPropertyPc::SlideParam>(4);
    return property.m_moveSpeed <= param->m_stopSpeed;
}

}}  // namespace gf::pc
