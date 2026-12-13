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
#include "gf/FileStaticVec3.h"   // Switch 2: these units construct its two constants

namespace gf { namespace pc {

void MoveUtilField::enterMoveRun(GfComPropertyPc& property, bool accelerate) {
    GfMoveRunControler controler;
    GfMoveRunControler::Packet packet;
    setMoveRunPacket(property, &packet);
    controler.enter(packet, accelerate);
    property.m_velocity = packet.m_velocity;
    property.m_moveVec2.y = packet.m_angularVelocity;
}

void MoveUtilField::updateMoveRun(const fw::UpdateInfo& info, GfComPropertyPc& property) {
    GfMoveRunControler controler;
    GfMoveRunControler::Packet packet;
    setMoveRunPacket(property, &packet);
    controler.update(info, packet);
    property.m_velocity = packet.m_velocity;
    property.m_moveVec2.y = packet.m_angularVelocity;
}

// the stick's direction across the ground, the jump's facing without input, and its tilt
void setMoveJumpPacket(GfComPropertyPc& property, GfMoveJumpControler::Packet* packet) {
    packet->m_velocity = property.m_velocity;
    packet->m_angularVelocity = property.m_moveVec2.y;
    packet->m_param = property.m_field.m_paramList->getAdapter(6);
    packet->m_inputDirection =
        property.m_inputDir.y * property.m_groundFrontDir + property.m_inputDir.x * property.m_stickSideDir;
    if (!packet->m_inputDirection.isZero()) {
        float length = packet->m_inputDirection.length();
        float scale = 1.0f / length;
        packet->m_inputRate = mm::clamp(length, 0.0f, 1.0f);
        packet->m_inputDirection = scale * packet->m_inputDirection;
    } else {
        packet->m_inputRate = 0.0f;
        packet->m_inputDirection = property.m_moveDir;
    }
    packet->m_direction = property.m_moveDir;
}

void MoveUtilField::enterMoveSwim(GfComPropertyPc& property) {
    GfMoveRunControler controler;
    GfMoveRunControler::Packet packet;
    setMoveSwimPacket(property, &packet);
    controler.enter(packet, true);
    property.m_velocity = packet.m_velocity;
    property.m_moveVec2.y = packet.m_angularVelocity;
}

void MoveUtilField::updateMoveSwim(const fw::UpdateInfo& info, GfComPropertyPc& property) {
    GfMoveRunControler controler;
    GfMoveRunControler::Packet packet;
    setMoveSwimPacket(property, &packet);
    controler.update(info, packet);
    property.m_velocity = packet.m_velocity;
    property.m_moveVec2.y = packet.m_angularVelocity;
}

void MoveUtilField::updateMoveSlide(const fw::UpdateInfo& info, GfComPropertyPc& property) {
    const SlideParam* param = property.getParamAdapter(4).get<SlideParam>();
    GfMoveSlideControler controler;
    GfMoveSlideControler::Packet packet;
    setMoveSlidePacket(property, *param, &packet);
    controler.update(info, packet);
    property.m_velocity = packet.m_velocity;
    property.m_moveVec2.y = packet.m_angularVelocity;
}

}}  // namespace gf::pc

namespace gf {

}  // namespace gf

namespace gf { namespace pc {

// Switch 2 gives the relay its allocator here, as PadBattle does
PadField::PadField() : m_relay(getAllocator(ALLOCATOR(0))), m_property(nullptr) {}

void PadField::setup(int padNo, GfComPropertyPc& property) {
    m_relay.bind(padNo, 0);
    m_relay.bindAction("decide", this, &PadField::decideAction);
    m_relay.bindAction("jump", this, &PadField::jumpAction);
    m_relay.bindAction("lock", this, &PadField::lockAction);
    m_relay.bindAction("wall_release", this, &PadField::wallReleaseAction);
    m_relay.bindAction("lure", this, &PadField::lureAction);
    m_relay.bindAxis("move_front", this, &PadField::moveFront);
    m_relay.bindAxis("move_side", this, &PadField::moveSide);
}

void PadField::decideAction() const {
    if (btl::Utility::IsBanOperateForField() || btl::BattleGlobal::sys()->IsPause(-1)) {
        return;
    }
    setInput(InputID(0));
}

void PadField::jumpAction() const {
    if (GfGameManager::isDisableJumpForRide()) {
        return;
    }
    if (btl::Utility::IsBanOperateForField() || btl::BattleGlobal::sys()->IsPause(-1)) {
        return;
    }
    setInput(InputID(2));
}

void PadField::lockAction() const {
    if (GfGameManager::isDisableAutoRun()) {
        return;
    }
    if (btl::Utility::IsBanOperateForField() || btl::BattleGlobal::sys()->IsPause(-1)) {
        return;
    }
    setInput(InputID(1));
}

void PadField::wallReleaseAction() const {
    if (btl::Utility::IsBanOperateForField() || btl::BattleGlobal::sys()->IsPause(-1)) {
        return;
    }
    setInput(InputID(3));
}

void PadField::lureAction() const {
    if (btl::Utility::IsBanOperateForField() || btl::BattleGlobal::sys()->IsPause(-1)) {
        return;
    }
    if (btl::ChallengeBattleManager::sys()->IsResult()) {
        return;
    }
    setInput(InputID(4));
}

void PadField::moveFront(float value) {
    if (m_property != nullptr && (m_property->m_stateFlags & 1)) {
        if (btl::Utility::IsBanOperateForField()) {
            m_property->m_inputDir.y = 0.0f;
        } else {
            m_property->m_inputDir.y = value;
        }
    }
}

void PadField::moveSide(float value) {
    if (m_property != nullptr && (m_property->m_stateFlags & 1)) {
        if (btl::Utility::IsBanOperateForField()) {
            m_property->m_inputDir.x = 0.0f;
        } else {
            m_property->m_inputDir.x = value;
        }
    }
}

void PadField::cleanup(GfComPropertyPc& property) {
    m_relay.unbind();
}

void PadField::update(const fw::UpdateInfo& info, GfComPropertyPc& property) {
    m_property = &property;
    m_relay.update();
    m_property = nullptr;
}

void PadField::setInput(InputID id) const {
    if (m_property != nullptr) {
        m_property->m_inputFlags.set(id);
    }
}

}}  // namespace gf::pc
