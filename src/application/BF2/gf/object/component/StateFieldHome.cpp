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
#include "gf/FileStaticVec3.h"   // Switch 2: these units construct its two constants

namespace gf {

template <typename T>
bool TFieldExecCmd<T>::execCmd(T& com, const char* name) const {
    bool result = false;
    if (com.getStateName(AnimLayer(0)) != nullptr) {
        // the command "C_xxx" plays the state "S_xxx": it runs already when the names match after the prefix
        mm::mtl::FixStr<32> state(com.getStateName(AnimLayer(0)));
        if (strcmp(name + 1, state.m_str + 1) == 0) {
            result = true;
        } else {
            result = com.execCmd(name, AnimLayer(0));
        }
    }
    return result;
}

// update's (not identical yet)
template bool TFieldExecCmd<GfComAsm>::execCmd(GfComAsm& com, const char* name) const;

namespace enemy {

void StateFieldBlade::enter(GfComBehaviorEnemy* owner, ai::State*) {
    owner->m_field.applyFieldMoveSpeed(static_cast<GfBehaviorEnemyField::MoveSpeed>(0), *owner);
    m_execCmd.create(TFieldExecCmd<GfComAsm>::CreateInfo(static_cast<GfObj*>(owner->m_owner)->m_handle, "C_idle"));
    m_seq = &StateFieldBlade::seqWaitIdle;
}

StateFieldHome::StateFieldHome() : m_seq(nullptr), pad_60(false), pad_64(0) {}

void StateFieldHome::enter(GfComBehaviorEnemy* owner, ai::State*) {
    GfObjAcc acc(static_cast<GfObj*>(owner->m_owner)->m_handle);
    if (acc.isEnemyBlade()) {
        requestState(15);
        return;
    }
    gmk::AGmkBase* gmk = gmk::getBindedGmkInst(static_cast<GfObj*>(owner->m_owner)->m_handle);
    if (gmk != nullptr && gmk->getGmkType() == gmk::GmkSalvageLocator::TYPE) {
        gmk::GmkSalvageLocator* locator = static_cast<gmk::GmkSalvageLocator*>(gmk);
        if (GfGameManager::isEnemyChangeBattleOK()) {
            locator->syncDepopTboxes();
        } else {
            locator->onEnemyHomeToPlayerAccess(static_cast<GfObj*>(owner->m_owner)->m_handle);
        }
    }
    m_execCmd.create(TFieldExecCmd<GfComAsm>::CreateInfo(static_cast<GfObj*>(owner->m_owner)->m_handle, "C_idle"));
    m_seq = &StateFieldHome::seqWaitIdle;
    pad_60 = false;
    pad_64 = 0;
}

void StateFieldHome::seqWaitIdle(GfComBehaviorEnemy&, const fw::UpdateInfo& info) {
    m_execCmd.update(info.m_deltaTime);
    if (m_execCmd.m_done && m_execCmd.m_executed) {
        m_seq = &StateFieldHome::seqInitHomePos;
    }
}

void StateFieldHome::update(GfComBehaviorEnemy* owner, const fw::UpdateInfo& info) {
    if (!pad_60) {
        pad_64 += info.m_deltaTime;
        if (pad_64 > 10.0f) {
            pad_60 = true;
            SCOM_DESTROY_GAME_OBJ::create(static_cast<GfObj*>(owner->m_owner)->m_handle, 1.0f, 0);
        }
    }
    if (owner->isStateCondMatch(static_cast<STATE_ID>(1)) && owner->m_field.isArrivedToGoal() && !pad_60) {
        pad_60 = true;
        SCOM_DESTROY_GAME_OBJ::create(static_cast<GfObj*>(owner->m_owner)->m_handle, 1.0f, 0);
    }
    if (m_seq) {
        (this->*m_seq)(*owner, info);
    }
}

void StateFieldHome::seqInitHomePos(GfComBehaviorEnemy& owner, const fw::UpdateInfo&) {
    mm::Vec3 home;
    if (gmk::GmkRouteNavi* navi = owner.m_field.getGmkRouteNavi()) {
        if (!navi->isValid()) {
            return;
        }
        const mm::Vec3& pos = owner.getTransform().position;
        gmk::GmkRouteNavi::UpdateInfo naviInfo;
        naviInfo.m_pos.x = pos.x;
        naviInfo.m_pos.y = pos.y;
        naviInfo.m_pos.z = pos.z;
        navi->update(naviInfo);
        if (!navi->pad_80) {
            return;
        }
        home = navi->pad_90;
    } else {
        GfObjSetupEnemy* setup =
            mm::mtl::rttiCast<GfObjSetupEnemy>(GfObjManager::getObjInfo(static_cast<GfObj*>(owner.m_owner)->m_handle)->m_setup);
        home = setup->m_initialPos;
    }
    owner.m_field.m_goalPos = home;
    owner.execTurnCmdToGoal();
    m_seq = &StateFieldHome::seqWaitTurnEnd;
}

void StateFieldHome::seqWaitTurnEnd(GfComBehaviorEnemy& owner, const fw::UpdateInfo&) {
    if (owner.m_turnCmd.m_turnEnd) {
        owner.m_field.applyFieldMoveSpeed(static_cast<GfBehaviorEnemyField::MoveSpeed>(1), owner);
        m_seq = &StateFieldHome::seqMoveToHomePos;
        m_execCmd.create(TFieldExecCmd<GfComAsm>::CreateInfo(static_cast<GfObj*>(owner.m_owner)->m_handle, "C_move"));
    }
}

void StateFieldHome::seqMoveToHomePos(GfComBehaviorEnemy& owner, const fw::UpdateInfo& info) {
    m_execCmd.update(info.m_deltaTime);
    if (!m_execCmd.m_done) {
        return;
    }
    const float dt = info.m_deltaTime;
    owner.m_field.moveToGoal(dt);
}

bool StateFieldHome::isCondMatch(const GfComBehaviorEnemy&) { return gmk::isPlayerExist(); }

StateFieldHome::~StateFieldHome() {}

const char* StateFieldHome::getName() const { return "StateFieldHome"; }

void StateFieldHome::onEnter(void* owner, ai::State* prev) { enter(static_cast<GfComBehaviorEnemy*>(owner), prev); }

void StateFieldHome::onLeave(void*, ai::State*) {}

void StateFieldHome::onStep(void* owner, const void* arg) {
    update(static_cast<GfComBehaviorEnemy*>(owner), *static_cast<const fw::UpdateInfo*>(arg));
}

}  // namespace enemy
}  // namespace gf
