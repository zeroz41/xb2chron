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

namespace gf {
namespace enemy {

bool StateFieldAreaWalk::getGoalPosWater(mm::Vec3& pos, const GfComBehaviorEnemy& owner) const {
    if (!getGoalPosRandom(pos, owner)) {
        return false;
    }
    fw::TColiCheckResult<256> result;
    result.clear();
    mm::Vec3 start = pos;
    start.y += 5.0f;
    mm::Vec3 end = pos;
    end.y -= 5.0f;
    fw::ColiCheckConfig config;
    config.m_mask = ~0u;
    config.m_flags = 9;
    config.m_mode = 1;
    config.m_option = false;
    if (!fw::ColiCheck::testLineChara(result, start, end, config)) {
        return false;
    }
    // the water surface the line hit (material 1)
    if (result.getMaterial(0).m_id != 1) {
        return false;
    }
    pos = result.getPosition(0);
    return true;
}

void StateFieldAreaWalk::enter(GfComBehaviorEnemy* owner, ai::State*) {
    if (owner->m_field.getGmkRouteNavi() != nullptr || owner->getBindedGmkInst() == nullptr) {
        requestState(1);
        return;
    }
    if (owner->isFlyInsect()) {
        m_walkKind = 2;
    } else if (owner->isFlyCircle()) {
        m_walkKind = 3;
        m_circleReverse = ml::mtRandf1() > 0.5f;
    } else if (owner->isWater()) {
        m_walkKind = 4;
    } else {
        m_walkKind = 1;
    }
    owner->m_field.applyFieldMoveSpeed(static_cast<STATE_ID>(m_stateID), *owner);
    m_seq = &StateFieldAreaWalk::seqInitGoalPos;
}

void StateFieldAreaWalk::leave(GfComBehaviorEnemy*, ai::State*) {}

void StateFieldAreaWalk::update(GfComBehaviorEnemy* owner, const fw::UpdateInfo& info) {
    if (m_seq) {
        (this->*m_seq)(*owner, info);
    }
}

void StateFieldAreaWalk::seqWaitTurnEnd(GfComBehaviorEnemy& owner, const fw::UpdateInfo&) {
    if (owner.m_turnCmd.m_turnEnd) {
        m_execCmd.create(TFieldExecCmd<GfComAsm>::CreateInfo(static_cast<GfObj*>(owner.m_owner)->m_handle, "C_move"));
        m_moveTime = 0;
        m_seq = &StateFieldAreaWalk::seqMoveToGoal;
    }
}

void StateFieldAreaWalk::seqMoveToGoal(GfComBehaviorEnemy& owner, const fw::UpdateInfo& info) {
    m_execCmd.update(info.m_deltaTime);
    if (!m_execCmd.m_done) {
        return;
    }
    bool fly = owner.isFly();
    if (!fly && !canGetMoveVec(owner.m_field.m_navObj)) {
        requestState(1);
        return;
    }
    m_moveTime += info.m_deltaTime;
    if (owner.m_field.isArrivedToGoal() || m_moveTime > 5.0f) {
        if (!fly) {
            owner.m_field.applyFieldMoveSpeed(static_cast<GfBehaviorEnemyField::MoveSpeed>(1), owner);
            m_execCmd.create(TFieldExecCmd<GfComAsm>::CreateInfo(static_cast<GfObj*>(owner.m_owner)->m_handle, "C_walkend"));
            m_seq = &StateFieldAreaWalk::seqWaitMoveEnd;
        } else if (m_walkKind == 3) {
            m_seq = &StateFieldAreaWalk::seqInitGoalPos;
        } else {
            m_seq = &StateFieldAreaWalk::seqChangeState;
        }
    }
    owner.m_field.moveToGoal(info.m_deltaTime);
}

}  // namespace enemy
}  // namespace gf
