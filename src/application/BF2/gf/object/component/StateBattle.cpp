#include "classes/gf/pc/StateBattleBase.h"
#include "classes/gf/pc/StateBattleActionBase.h"
#include "classes/gf/pc/StateBattle.h"
#include "classes/gf/pc/StateBattleStart.h"
#include "classes/gf/pc/StateBattleIdle.h"
#include "classes/gf/pc/StateBattlePutOutWeapon.h"
#include "classes/gf/pc/StateBattlePutAwayWeapon.h"
#include "classes/gf/pc/StateBattleMove.h"
#include "classes/gf/pc/StateBattleKizunaMax.h"
#include "classes/gf/pc/StateBattleAttack.h"
#include "classes/gf/pc/StateBattleArts.h"
#include "classes/gf/pc/StateBattleIraSpArts.h"
#include "classes/gf/pc/StateBattleBladeArts.h"
#include "classes/gf/pc/StateBattleBladeChange.h"
#include "classes/gf/pc/StateBattleIraBladeChange.h"
#include "classes/gf/pc/StateBattleSpAttack.h"
#include "classes/gf/pc/StateBattleSupport.h"
#include "classes/gf/pc/StateBattleBladeGuard.h"
#include "classes/gf/pc/StateBattleRepelled.h"
#include "classes/gf/pc/StateBattleDown.h"
#include "classes/gf/pc/StateBattleKnockBack.h"
#include "classes/gf/pc/StateBattleBreak.h"
#include "classes/gf/pc/StateBattleDead.h"
#include "classes/gf/pc/StateBattleRescue.h"
#include "classes/gf/pc/StateBattleMindEye.h"
#include "classes/gf/pc/StateBattleOCG.h"
#include "classes/gf/pc/StateBattleHanaBusterReboot.h"
#include "classes/gf/pc/StateBattleFormationChange.h"
#include "gf/pc/AIAgentBattle.h"
#include "classes/gf/pc/PadBattle.h"
#include "classes/gf/pc/GfPropertyBattle.h"
#include "classes/gf/GfComPropertyPc.h"
#include "classes/fw/NaviManager.h"
#include "ai/Hfsm.h"
#include "gf/pc/StateUtil.h"
#include "classes/btl/BattleCharacter.h"
#include "classes/btl/BattleGlobal.h"
#include "btl/Utility.h"
#include "classes/gf/GfObj.h"
#ifdef XC2_SW2
#include "gf/FileStaticVec3.h"   // Switch 2: these units construct its two constants
#endif

namespace gf {
namespace pc {

// registers the player's battle states with its Hfsm (called by GfComBehaviorPc::setup)
void registerBattleStates(ai::Hfsm& hfsm) {
    hfsm.registerState<StateBattle>(62, -1);
    hfsm.registerState<StateBattleStart>(63, 62);
    hfsm.registerState<StateBattleIdle>(64, 62);
    hfsm.registerState<StateBattlePutOutWeapon>(65, 62);
    hfsm.registerState<StateBattlePutAwayWeapon>(66, 62);
    hfsm.registerState<StateBattleMove>(67, 62);
    hfsm.registerState<StateBattleKizunaMax>(68, 62);
    hfsm.registerState<StateBattleAttack>(69, 62);
    hfsm.registerState<StateBattleArts>(70, 62);
    hfsm.registerState<StateBattleIraSpArts>(71, 62);
    hfsm.registerState<StateBattleBladeArts>(72, 62);
    hfsm.registerState<StateBattleBladeChange>(73, 62);
    hfsm.registerState<StateBattleIraBladeChange>(74, 62);
    hfsm.registerState<StateBattleSpAttack>(75, 62);
    hfsm.registerState<StateBattleSupport>(76, 62);
    hfsm.registerState<StateBattleBladeGuard>(77, 62);
    hfsm.registerState<StateBattleRepelled>(78, 62);
    hfsm.registerState<StateBattleDown>(79, 62);
    hfsm.registerState<StateBattleKnockBack>(80, 62);
    hfsm.registerState<StateBattleBreak>(81, 62);
    hfsm.registerState<StateBattleDead>(82, 62);
    hfsm.registerState<StateBattleRescue>(83, 62);
    hfsm.registerState<StateBattleMindEye>(84, 62);
    hfsm.registerState<StateBattleOCG>(85, 62);
    hfsm.registerState<StateBattleHanaBusterReboot>(86, 62);
    hfsm.registerState<StateBattleFormationChange>(87, 62);
}

}  // namespace pc
}  // namespace gf
