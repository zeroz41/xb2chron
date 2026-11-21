#include "mm/mtl/Delegate.h"
#include "classes/gf/pc/PadField.h"
#include "btl/Utility.h"
#include "anm/AsmAnnotetion.h"
#include "classes/gf/GfComBehaviorPc.h"
#include "gf/pc/AgentUtilField.h"
#include "classes/gf/GfMoveRunControler.h"
#include "gf/pc/MoveUtilField.h"
#include "classes/gf/pc/PadField.h"
#include "gf/pc/MoveUtilField.h"
#include "classes/gf/GfMoveFallControler.h"
#include "classes/gf/GfMoveJumpBackControler.h"
#include "classes/gf/GfMoveTurnControler.h"
#include "classes/gf/GfMoveBrakeControler.h"
#include "classes/gf/GfMoveWaterSinkControler.h"
#include "classes/gf/GfMoveWaterRiseControler.h"
#include "classes/gf/GfMoveSlideControler.h"
#include "classes/fw/ParamList.h"
#include "classes/gf/GfComBehaviorPc.h"
#include "gf/pc/AgentUtilField.h"
#include "classes/anm/ResASM.h"
#include "anm/AsmAnnotetion.h"
#include "classes/gf/GfComPropertyPc.h"
#include "classes/gf/GfGameManager.h"
#include "classes/gf/GfAllocator.h"
#include "classes/btl/BattleGlobal.h"
#include "btl/challenge_battle_manager.h"
#include "btl/Utility.h"
#include "classes/fw/UpdatableObject.h"
#include "classes/gf/GfGamePlayerFormation.h"
#include "classes/gf/GfObj.h"
#include "classes/gf/pc/AIAgent.h"
#include "classes/gf/pc/BlackBoardField.h"
#include "gf/OwnerBonus.h"
#include "gf/pc/StateUtilField.h"
#include "classes/navi/NvmshAcObj.h"
#include "gf/GfObjUtil.h"
#include "classes/gf/GfObjProperty.h"
#include "gf/GfTargetProperty.h"
#include "gf/pc/AIAgentField.h"
#include "mm/Math.h"
#include "mm/mtl/RTTI.h"
#include <float.h>
#include <math.h>
#ifdef XC2_SW2
#include "gf/FileStaticVec3.h"   // Switch 2: these units construct its two constants
#endif

namespace gf {
namespace pc {

// the state machine's S_uniqueA state carries a "look" annotation: 0 entering it, 1 leaving it
void registerAsmCallbackField(GF_OBJ_HANDLE* obj, anm::ResASM* res) {
    anm::AsmAnnotetion annotation;
    annotation.m_name = "look";
    annotation.m_type = 0;
    annotation.m_value = 0;
    res->setEnterAnnotation(1, "S_uniqueA", annotation);
    annotation.m_name = "look";
    annotation.m_type = 0;
    annotation.m_value = 1;
    res->setLeaveAnnotation(1, "S_uniqueA", annotation);
    res->sortAnnotation(1);
}

// the run speed's rate the owner bonuses give (within 1 to 1.5, less 1), less the field's slow-down in shallow water
float MoveUtilField::getSpeedEffect(GfComPropertyPc& property) {
    const OwnerBonus& bonus = GfGameManager::getOwnerBonus();
    float rate = bonus.m_speedRate + bonus.m_values[1] * 0.01f;
    if (rate < 1.0f) {
        rate = 1.0f;
    } else if (rate > 1.5f) {
        rate = 1.5f;
    }
    float effect = 0.0f;
    effect += rate - 1.0f;
    if (property.m_waterLevel == 2) {
        const GfPropertyField::MoveParam* param =
            property.m_field.m_paramList->getAdapter(0).get<GfPropertyField::MoveParam>();
        bool flagged = (property.m_stateFlags & 0x2000) != 0;
        const float& speedDown = flagged ? param->m_wadeSpeedDownFlagged : param->m_wadeSpeedDown;
        effect -= speedDown;
    }
    return effect;
}

void MoveUtilField::updateBrake(const fw::UpdateInfo& info, GfComPropertyPc& property) {
    GfMoveBrakeControler controler;
    GfMoveBrakeControler::Packet packet;
    packet.m_velocity = property.m_velocity;
    packet.m_param = property.m_field.m_paramList->getAdapter(1);
    controler.update(info, packet);
    property.m_velocity = packet.m_velocity;
}

void MoveUtilField::updateMoveTurn(const fw::UpdateInfo& info, GfComPropertyPc& property, const mm::Vec3& target) {
    GfMoveTurnControler controler;
    GfMoveTurnControler::Packet packet;
    packet.m_angularSpeed = property.m_moveVec2.y;
    packet.m_param = property.m_field.m_paramList->getAdapter(4);
    packet.m_target = target;
    packet.m_direction = property.m_moveDir;
    controler.update(info, packet);
    property.m_moveVec2.y = packet.m_angularSpeed;
}

void MoveUtilField::updateMoveWalkTurn(const fw::UpdateInfo& info, GfComPropertyPc& property, const mm::Vec3& target) {
    GfMoveTurnControler controler;
    GfMoveTurnControler::Packet packet;
    packet.m_angularSpeed = property.m_moveVec2.y;
    packet.m_param = property.m_field.m_paramList->getAdapter(5);
    packet.m_target = target;
    packet.m_direction = property.m_moveDir;
    controler.update(info, packet);
    property.m_moveVec2.y = packet.m_angularSpeed;
}

void setMoveJumpPacket(GfComPropertyPc& property, GfMoveJumpControler::Packet* packet);

void MoveUtilField::updateMoveJump(const fw::UpdateInfo& info, GfComPropertyPc& property) {
    GfMoveJumpControler controler;
    GfMoveJumpControler::Packet packet;
    setMoveJumpPacket(property, &packet);
    controler.update(info, packet);
    property.m_velocity = packet.m_velocity;
    property.m_moveVec2.y = packet.m_angularVelocity;
}

void MoveUtilField::updateMoveJumpBack(const fw::UpdateInfo& info, GfComPropertyPc& property) {
    GfMoveJumpBackControler controler;
    GfMoveJumpBackControler::Packet packet;
    packet.m_velocity = property.m_velocity;
    packet.m_param = property.m_field.m_paramList->getAdapter(7);
    mm::Vec3 input = property.m_inputDir.y * property.m_groundFrontDir + property.m_inputDir.x * property.m_stickSideDir;
    if (!input.isZero()) {
        packet.m_inputLength = mm::clamp(input.length(), 0.0f, 1.0f);
    } else {
        packet.m_inputLength = 0.0f;
    }
    packet.m_direction = property.m_moveDir;
    controler.update(info, packet);
    property.m_velocity = packet.m_velocity;
    property.m_moveVec2.y = 0.0f;
}

// the landing's brake: the speed kept along the facing, from the field's entry 3 by how far the stick points ahead,
// no more than the speed the PC has
void MoveUtilField::updateLandBrake(const fw::UpdateInfo& info, GfComPropertyPc& property) {
    const GfPropertyField::LandBrakeParam* param = property.m_field.getParam<GfPropertyField::LandBrakeParam>(3);
    mm::Vec3 input = property.m_inputDir.y * property.m_groundFrontDir + property.m_inputDir.x * property.m_stickSideDir;
    float rate = input.dot(property.m_moveDir);
    rate = rate > 0.0f ? rate : 0.0f;
    float speed = param->m_minSpeed + (param->m_maxSpeed - param->m_minSpeed) * rate;
    float length = property.m_velocity.length();
    property.m_velocity = property.m_moveDir * (length > speed ? speed : length);
}

void MoveUtilField::updateFallDown(const fw::UpdateInfo& info, GfComPropertyPc& property) {
    GfMoveFallControler controler;
    GfMoveFallControler::Packet packet;
    packet.m_speed = property.m_moveVec2.x;
    packet.m_param = property.m_field.m_paramList->getAdapter(8);
    controler.update(info, packet);
    property.m_moveVec2.x = packet.m_speed;
}

void MoveUtilField::updateMoveWaterTurn(const fw::UpdateInfo& info, GfComPropertyPc& property, const mm::Vec3& target) {
    GfMoveTurnControler controler;
    GfMoveTurnControler::Packet packet;
    packet.m_angularSpeed = property.m_moveVec2.y;
    packet.m_param = property.m_field.m_paramList->getAdapter(11);
    packet.m_target = target;
    packet.m_direction = property.m_moveDir;
    controler.update(info, packet);
    property.m_moveVec2.y = packet.m_angularSpeed;
}

void MoveUtilField::updateMoveWaterSink(const fw::UpdateInfo& info, GfComPropertyPc& property) {
    GfMoveWaterSinkControler controler;
    GfMoveWaterSinkControler::Packet packet;
    packet.m_speed = property.m_moveVec2.x;
    packet.m_param = property.m_field.m_paramList->getAdapter(12);
    controler.update(info, packet);
    property.m_moveVec2.x = packet.m_speed;
}

// rising through water: slowing once the child frame is near the surface (entry 13's rise parameters)
void MoveUtilField::updateMoveWaterRise(const fw::UpdateInfo& info, GfComPropertyPc& property) {
    GfMoveWaterRiseControler controler;
    GfMoveWaterRiseControler::Packet packet;
    packet.m_speed = property.m_moveVec2.x;
    packet.m_param = property.m_field.m_paramList->getAdapter(13);
    const GfPropertyField::WaterParam* water =
        property.m_field.m_paramList->getAdapter(9).get<GfPropertyField::WaterParam>();
    packet.m_decelerate = fabsf(StateUtilField::getChildFrameHeight(property)) <= water->m_riseSlowHeight;
    controler.update(info, packet);
    property.m_moveVec2.x = packet.m_speed;
}

// the same rise out of a water hole (entry 14's rise parameters)
void MoveUtilField::updateMoveWaterHoleRise(const fw::UpdateInfo& info, GfComPropertyPc& property) {
    GfMoveWaterRiseControler controler;
    GfMoveWaterRiseControler::Packet packet;
    packet.m_speed = property.m_moveVec2.x;
    packet.m_param = property.m_field.m_paramList->getAdapter(14);
    const GfPropertyField::WaterParam* water =
        property.m_field.m_paramList->getAdapter(9).get<GfPropertyField::WaterParam>();
    packet.m_decelerate = fabsf(StateUtilField::getChildFrameHeight(property)) <= water->m_riseSlowHeight;
    controler.update(info, packet);
    property.m_moveVec2.x = packet.m_speed;
}

}}

namespace gf {

void GfComBehaviorPc::callbackField(GfComAsm* asmCom, const CallBackCache& cache) {}

}
