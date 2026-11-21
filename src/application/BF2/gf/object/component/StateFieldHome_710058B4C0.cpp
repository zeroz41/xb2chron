#include "classes/gf/GfStateBase.h"
#include "classes/gf/enemy/StateBattleBase.h"
#include "classes/gf/enemy/StateBattleActionBase.h"
#include "classes/gf/enemy/StateBattle.h"
#include "classes/gf/enemy/StateFieldHome.h"
#include "classes/gf/enemy/StateFieldSquadMember.h"
#include "classes/btl/BattleCharacter.h"
#include "classes/gmk/AGmkBase.h"
#include "classes/gf/GfComBehaviorEnemy.h"
#include "classes/gf/enemy/StateFieldWalk.h"
#include "classes/gf/enemy/StateFieldAreaWalk.h"
#include "classes/gf/enemy/StateFieldBlade.h"
#include "classes/gf/enemy/StateFieldSpawn.h"
#include "classes/gf/GfObj.h"
#include "classes/btl/CharacterManager.h"
#include "classes/fw/UpdatableObject.h"
#include "classes/gf/GfComPropertyEnemy.h"
#include "gf/MsgObjectNotifyAsmCallback.h"
#include "fw/Message.h"
#include "fw/UpdateInfo.h"
#include "classes/gf/GfBehaviorEnemyField.h"
#include "classes/gf/GfComAsm.h"
#include "classes/gf/SCOM_DESTROY_GAME_OBJ.h"
#include "classes/gf/GfFieldLocalSteer.h"
#include "gf/GfObjAcc.h"
#include "classes/gf/GfMountManager.h"
#include "classes/gf/DataParamAcc.h"
#include "classes/gf/GfBdatRsc.h"
#include "gf/SDataEnemy.h"
#include "classes/mm/mtl/PtrSingleton.h"
#include "classes/gmk/GmkRouteNavi.h"
#include "classes/gmk/GmkSalvageLocator.h"
#include "classes/gf/GfGameManager.h"
#include "classes/gf/GfObjManager.h"
#include "classes/gf/GfObjSetupEnemy.h"
#include "fw/Transform.h"
#include "fw/ColiCheck.h"
#include "ml/MTRand.h"
#ifdef XC2_SW2
#include "gf/FileStaticVec3.h"   // Switch 2: these units construct its two constants
#endif

namespace gf {
namespace enemy {

void StateFieldAreaWalk::seqWaitMoveEnd(GfComBehaviorEnemy&, const fw::UpdateInfo& info) {
    m_execCmd.update(info.m_deltaTime);
    if (m_execCmd.m_done) {
        m_seq = &StateFieldAreaWalk::seqChangeState;
    }
}

void StateFieldAreaWalk::seqChangeState(GfComBehaviorEnemy& owner, const fw::UpdateInfo&) {
    STATE_ID next = owner.getNextFieldStateId();
    if (owner.isStateCondMatch(next)) {
        requestState(next);
    } else {
        requestState(1);
    }
}

bool StateFieldAreaWalk::isCondMatch(const GfComBehaviorEnemy& owner) {
    gmk::AGmkBase* gmk = owner.getBindedGmkInst();
    if (gmk == nullptr || gmk->getGmkType() != 0) {
        return false;
    }
    // a type 0 gimmick's data starts with a float the enemy's arrival distance is compared with
    if (*reinterpret_cast<const float*>(gmk->m_createInfo.m_data) <= owner.m_field.pad_18) {
        return false;
    }
    return true;
}

}}
