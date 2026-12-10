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

namespace gf {
namespace pc {

void AgentUtilField::setIdleInput(GfComPropertyPc& property) {
    property.setInputDirPow(property.m_moveDir, 0.0f);
}

// the formation's standalone players follow by the main PC's parameters, the others by the buddies'
float AgentUtilField::setFollowInput(float distance, navi::NvmshAcObj* nvmshAcObj, GfComPropertyPc& property) {
    GfGamePlayerFormation* formation = GfGamePlayerFormation::get();
    unsigned int kind = property.m_setupKind;
    if (formation->m_players[kind].m_standalone) {
        return funcFollowInput<FollowMainPcParam, PARAM_ID_FIELD_AI(0), PARAM_ID_FIELD_AI(1)>(distance, nvmshAcObj,
                                                                                            property);
    }
    return funcFollowInput<FollowBuddyPcParam, PARAM_ID_FIELD_AI(2), PARAM_ID_FIELD_AI(3)>(distance, nvmshAcObj,
                                                                                         property);
}

template <typename PARAM, PARAM_ID_FIELD_AI ID, PARAM_ID_FIELD_AI WATER_ID>
float funcFollowInput(float distance, navi::NvmshAcObj* nvmshAcObj, GfComPropertyPc& property) {
    const PARAM* param =
        AgentUtilField::getAIParamAdapter(property, property.m_waterLevel == 3 ? WATER_ID : ID).template get<PARAM>();
    float range = ::fabsf(param->powMaxDist - param->powMinDist);
    float pow;
    if (range > FLT_EPSILON) {
        pow = (distance - param->powMinDist) / range;
    } else {
        pow = 0.0f;
    }
    pow = mm::clamp(pow, 0.0f, 1.0f);
    property.setInputDirPow(nvmshAcObj->getMoveVec(), pow);
    return pow;
}

template float funcFollowInput<FollowMainPcParam, PARAM_ID_FIELD_AI(0), PARAM_ID_FIELD_AI(1)>(
    float, navi::NvmshAcObj*, GfComPropertyPc&);

template float funcFollowInput<FollowBuddyPcParam, PARAM_ID_FIELD_AI(2), PARAM_ID_FIELD_AI(3)>(
    float, navi::NvmshAcObj*, GfComPropertyPc&);

// the stick that follows the wall toward pos: each axis pushed fully once pos is past the field's climb thresholds
// along it (up/down by m_frontDir, to the sides by m_sideDir)
mm::Vec2 AgentUtilField::calcFollowWallInput(const mm::Vec3& pos, GfComPropertyPc& property) {
    mm::Vec2 input = mm::Vec2::zero;
    mm::Vec3 diff = pos - property.m_pos;
    float front = diff.dot(property.m_frontDir);
    if (front >= 0.0f) {
        input.y = front >= property.m_field.m_climbUpTime ? 1.0f : 0.0f;
    } else {
        input.y = front <= -property.m_field.m_climbDownTime ? -1.0f : 0.0f;
    }
    float side = diff.dot(property.m_sideDir);
    if (side >= 0.0f) {
        input.x = side >= property.m_field.m_climbSideTime ? 1.0f : 0.0f;
    } else {
        input.x = side <= -property.m_field.m_climbSideTime ? -1.0f : 0.0f;
    }
    return input;
}

// the stick toward pos on the wall: its y by the side of the facing pos is on, its x pushed fully only once pos is
// m_climbSideTime or more to either side
void AgentUtilField::setFollowWallEndInput(const mm::Vec3& pos, GfComPropertyPc& property) {
    mm::Vec3 diff = pos - property.m_pos;
    property.m_inputDir.y = diff.dot(property.m_frontDir) >= 0.0f ? 1.0f : -1.0f;
    float side = diff.dot(property.m_sideDir);
    if (side >= 0.0f) {
        property.m_inputDir.x = side >= property.m_field.m_climbSideTime ? 1.0f : 0.0f;
    } else {
        property.m_inputDir.x = side <= -property.m_field.m_climbSideTime ? -1.0f : 0.0f;
    }
}

// the transform the PC follows a wall climber by while the blackboard's bit 4 is set: its player index / 2 times
// the wall AI's delay back in the blackboard's queue; false when the queue is not that long
bool AgentUtilField::getWallFollowTransform(const BlackBoardField& bb, fw::Transform* transform) {
    GfComPropertyPc& property = *bb.m_property;
    fw::ParamAdapter adapter = getAIParamAdapter(property, PARAM_ID_FIELD_AI(5));
    if (bb.m_flags.m_value & 0x10) {
        unsigned int index = adapter.get<WallAiParam>()->delay * (property.m_setupKind >> 1);
        if (bb.m_wallFollowTransforms.size() > index) {
            *transform = bb.m_wallFollowTransforms[index];
            return true;
        }
    }
    return false;
}

fw::ParamAdapter AgentUtilField::getAIParamAdapter(GfComPropertyPc& property, PARAM_ID_FIELD_AI id) {
    GfComBehaviorPc* behavior = property.m_owner->findComponent<GfComBehaviorPc>(gf::GFCOM_SLOT_BEHAVIOR);
    AIAgent* agent = mm::mtl::rttiCast<AIAgent>(behavior->m_agent.get());
    return agent->m_field.m_paramList->getAdapter(id);
}

// whether the climb toward the wall's end is over: not while the blackboard's bit 4 is set, otherwise once no player
// is within the wall AI's climbEndSafeRange of the end
bool AgentUtilField::isWallEndMove(const BlackBoardField& bb) {
    if (bb.m_flags.m_value & 0x10) {
        return false;
    }
    GfComPropertyPc& property = *bb.m_property;
    const WallAiParam* param = getAIParamAdapter(property, PARAM_ID_FIELD_AI(5)).get<WallAiParam>();
    return !StateUtilField::isNearPlayer(property, bb.m_wallEndPos, param->climbEndSafeRange);
}

// whether the PC may climb by input: not while another player is within the wall AI's nearRange of where the
// stick would take it along the wall
bool AgentUtilField::isEnableWallMove(GfComPropertyPc& property, const mm::Vec2& input) {
    float front = input.y * (input.y >= 0.0f ? property.m_field.m_climbUpTime : property.m_field.m_climbDownTime);
    float side = input.x * property.m_field.m_climbSideTime;
    mm::Vec3 pos = property.m_frontDir * front + property.m_sideDir * side + property.m_pos;
    const WallAiParam* param = getAIParamAdapter(property, PARAM_ID_FIELD_AI(5)).get<WallAiParam>();
    mm::Vec3 push;
    return !calcParentPlayerPush(property, pos, param->nearRange, &push);
}

// whether any player of the formation that is climbing (its target state 3) is within the wall AI's nearRange of pos
bool AgentUtilField::existNearChimbPlayer(GfComPropertyPc& property, const mm::Vec3& pos) {
    GfGamePlayerFormation* formation = GfGamePlayerFormation::get();
    const WallAiParam* param = getAIParamAdapter(property, PARAM_ID_FIELD_AI(5)).get<WallAiParam>();
    bool exist = false;
    for (int i = 0; i < 9; i++) {
        if (formation->m_players[i].m_standalone) {
            GfObjProperty* player = GfObjUtil::getProperty(formation->m_players[i].m_handle);
            if (player != nullptr && player->m_target->m_state == 3) {
                mm::Vec3 diff = player->m_target->pad_10 - pos;
                exist |= diff.length() - param->nearRange < 0.0f;
            }
        }
    }
    return exist;
}

// whether any player of the formation jumps off a wall (its field status bits 4 and 10)
bool AgentUtilField::isWallJumpAnyPlayer() {
    GfGamePlayerFormation* formation = GfGamePlayerFormation::get();
    bool jump = false;
    for (int i = 0; i < 9; i++) {
        if (formation->m_players[i].m_standalone) {
            GfObj* obj = GfObjUtil::getObj(formation->m_players[i].m_handle);
            if (obj != nullptr) {
                GfComPropertyPc* property = obj->findComponent<GfComPropertyPc>(gf::GFCOM_SLOT_PROPERTY);
                if (property->m_field.m_statusFlags & 0x10) {
                    jump |= (property->m_field.m_statusFlags & 0x400) != 0;
                }
            }
        }
    }
    return jump;
}

}}
