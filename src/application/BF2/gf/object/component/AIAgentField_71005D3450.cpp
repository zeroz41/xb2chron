#include "mm/mtl/IntrusivePtr.h"
#include "mm/Plane.h"
#include "ai/BehaviorTree.h"
#include "gf/pc/AIAgentField.h"
#include "classes/gf/pc/BlackBoardField.h"
#include "classes/ai/ParallelNode.h"
#include "classes/ai/SelectorNode.h"
#include "classes/ai/SequenceNode.h"
#include "classes/gf/pc/TaskFieldSensor.h"
#include "classes/gf/pc/TaskFieldCheckWarp.h"
#include "classes/gf/pc/TaskFieldCheckWarpBattleWaterDead.h"
#include "classes/gf/pc/TaskFieldJump.h"
#include "classes/gf/pc/TaskFieldFollowTarget.h"
#include "classes/gf/pc/TaskFieldFollowMainPc.h"
#include "classes/gf/pc/TaskFieldWallFall.h"
#include "classes/gf/pc/TaskFieldWallJumpWait.h"
#include "classes/gf/pc/TaskFieldWallPrepare.h"
#include "classes/gf/pc/TaskFieldWallEscape.h"
#include "classes/gf/pc/TaskFieldWallFollow.h"
#include "classes/gf/pc/TaskFieldFollowBuddyPc.h"
#include "classes/gf/pc/TaskFieldRetreat.h"
#include "classes/gf/pc/TaskFieldIdleTurn.h"
#include "classes/gf/pc/TaskFieldIdle.h"
#include "classes/fw/NaviManager.h"
#include "classes/fw/ParamManager.h"
#include "classes/fw/ParamList.h"
#include "fw/Allocator.h"
#include "classes/gf/GfGamePlayerFormation.h"
#include "classes/gf/GfComPropertyPc.h"
#include "classes/gf/pc/StateBattleBase.h"
#include "classes/gf/pc/StateBattleActionBase.h"
#include "classes/gf/pc/StateBattleBladeArts.h"
#include "classes/gf/pc/StateBattleBladeChange.h"
#include "classes/gf/pc/StateBattleHanaBusterReboot.h"
#include "classes/gf/pc/StateBattleBladeGuard.h"
#include "classes/gf/pc/StateBattleBreak.h"
#include "classes/gf/pc/StateBattleDead.h"
#include "classes/gf/pc/StateBattleDown.h"
#include "classes/gf/pc/StateBattleIdle.h"
#include "classes/gf/pc/StateBattleFormationChange.h"
#include "classes/gf/pc/StateBattleIraSpArts.h"
#include "classes/gf/pc/StateBattleIraBladeChange.h"
#include "classes/gf/pc/StateBattleKizunaMax.h"
#include "classes/gf/pc/StateBattleKnockBack.h"
#include "classes/gf/pc/StateBattleMindEye.h"
#include "classes/gf/pc/StateBattleOCG.h"
#include "classes/gf/pc/StateBattleMove.h"
#include "classes/gf/pc/StateBattlePutAwayWeapon.h"
#include "classes/gf/pc/StateBattlePutOutWeapon.h"
#include "classes/gf/pc/StateBattleRepelled.h"
#include "classes/gf/pc/StateBattleRescue.h"
#include "classes/gf/pc/StateBattleSpAttack.h"
#include "classes/gf/pc/StateBattleStart.h"
#include "classes/gf/pc/StateBattleSupport.h"
#include "classes/btl/BattleCharacter.h"
#include "btl/Utility.h"
#include "gf/GfObjUtil.h"
#include "classes/gf/DataParamAcc.h"
#include "classes/btl/BattleGlobal.h"
#include "classes/gf/GfObj.h"
#include "classes/gf/GfComBehaviorPc.h"
#include "gf/MsgObjectNotifyDead.h"
#include "gf/pc/StateUtil.h"
#include "gf/pc/StateUtilBattle.h"
#include "classes/navi/NvmshAcObj.h"
#include "gf/MsgPcFieldNotifyHighJump.h"
#include "gf/MsgPcFieldNotifyBigJump.h"
#include "gf/MsgPcFieldNotifyWaterWarp.h"
#include "gf/MsgPcFieldNotifyWaterWarpBuddy.h"
#include "gf/MsgPcFieldNotifyWarp.h"
#include "gf/pc/AgentUtilField.h"
#include "fw/Transform.h"
#include "mm/Quat.h"
#include "ml/MTRand.h"
#include "math.h"
#ifdef XC2_SW2
#include "gf/FileStaticVec3.h"   // Switch 2: these units construct its two constants
#endif

namespace gf {
namespace pc {
namespace {

// a battle state and the battle character's action it runs (the names are not the original's)
struct StateAction {
    STATE_ID m_state;
    btl::BattleCharacter::ACTION_ID m_action;
};

}}}

namespace gf {
namespace pc {

// lbl_71009C5904 (the name is not the original's): the battle states 0x3F..0x57, by action
static const StateAction s_stateActions[25] = {
    {STATE_ID(0x3F), btl::BattleCharacter::ACTION_ID(0)},
    {STATE_ID(0x40), btl::BattleCharacter::ACTION_ID(1)},
    {STATE_ID(0x41), btl::BattleCharacter::ACTION_ID(2)},
    {STATE_ID(0x42), btl::BattleCharacter::ACTION_ID(3)},
    {STATE_ID(0x43), btl::BattleCharacter::ACTION_ID(4)},
    {STATE_ID(0x44), btl::BattleCharacter::ACTION_ID(5)},
    {STATE_ID(0x45), btl::BattleCharacter::ACTION_ID(6)},
    {STATE_ID(0x46), btl::BattleCharacter::ACTION_ID(7)},
    {STATE_ID(0x47), btl::BattleCharacter::ACTION_ID(8)},
    {STATE_ID(0x48), btl::BattleCharacter::ACTION_ID(9)},
    {STATE_ID(0x49), btl::BattleCharacter::ACTION_ID(10)},
    {STATE_ID(0x4A), btl::BattleCharacter::ACTION_ID(11)},
    {STATE_ID(0x4B), btl::BattleCharacter::ACTION_ID(12)},
    {STATE_ID(0x4C), btl::BattleCharacter::ACTION_ID(13)},
    {STATE_ID(0x4D), btl::BattleCharacter::ACTION_ID(14)},
    {STATE_ID(0x4E), btl::BattleCharacter::ACTION_ID(15)},
    {STATE_ID(0x4F), btl::BattleCharacter::ACTION_ID(16)},
    {STATE_ID(0x50), btl::BattleCharacter::ACTION_ID(17)},
    {STATE_ID(0x51), btl::BattleCharacter::ACTION_ID(18)},
    {STATE_ID(0x52), btl::BattleCharacter::ACTION_ID(19)},
    {STATE_ID(0x53), btl::BattleCharacter::ACTION_ID(20)},
    {STATE_ID(0x54), btl::BattleCharacter::ACTION_ID(21)},
    {STATE_ID(0x55), btl::BattleCharacter::ACTION_ID(22)},
    {STATE_ID(0x56), btl::BattleCharacter::ACTION_ID(23)},
    {STATE_ID(0x57), btl::BattleCharacter::ACTION_ID(24)},
};

bool StateUtilBattle::IsBattleState(STATE_ID state) {
    return state >= 0x3E && state < 0x58;
}

STATE_ID StateUtilBattle::ConversionActionToState(btl::BattleCharacter::ACTION_ID action) {
    return s_stateActions[action].m_state;
}

btl::BattleCharacter::ACTION_ID StateUtilBattle::ConversionStateToAction(STATE_ID state) {
    if (state < 0x3F) {
        return btl::BattleCharacter::ACTION_ID(0);
    }
    return s_stateActions[state - 0x3F].m_action;
}

}}
