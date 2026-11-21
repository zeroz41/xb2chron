#include "classes/gf/GfComBehaviorNpc.h"
#include "classes/gf/npc/StateApproachPc.h"
#include "classes/gf/npc/StateIdle.h"
#include "classes/gf/npc/StateTalk.h"
#include "classes/gmk/AGmkBase.h"
#include "gf/GfSetupPfTalk.h"
#include "classes/gf/TFieldExecCmd.h"
#include "classes/gf/GfComBehaviorNpc.h"
#include "classes/gf/npc/StateApproachPc.h"
#include "classes/gf/npc/StateIdle.h"
#include "classes/gf/npc/StateTalk.h"
#include "classes/gf/GfComAsm.h"
#include "classes/gf/GfComCollider.h"
#include "classes/gf/GfDataBdat.h"
#include "classes/gf/GfGameManager.h"
#include "classes/gf/GfGameParty.h"
#include "classes/gf/GfObj.h"
#include "classes/gf/GfObjManager.h"
#include "classes/gf/GfObjSetupNpc.h"
#include "classes/gf/SCOM_ACHIEV_INC.h"
#include "classes/gf/SCOM_ADD_DEVELOP.h"
#include "classes/fw/ColiObject.h"
#include "classes/gmk/AGmkBase.h"
#include "gf/GfDataDevelop.h"
#include "gf/GfDataMap.h"
#include "gf/GfExecSchedule.h"
#include "gf/GfObjAcc.h"
#include "gf/GfObjInfo.h"
#include "gf/GfPlayFactory.h"
#include "gf/GfSetupPfTalk.h"
#include "fw/Transform.h"
#include "fw/UpdateInfo.h"
#include "mm/Mat44.h"
#include "mm/mtl/FixStr.h"
#include "mm/mtl/RTTI.h"
#include "plugin/Bdat.h"
#include <math.h>
#include <string.h>
#ifdef XC2_SW2
#include "gf/FileStaticVec3.h"   // Switch 2: these units construct its two constants
#endif

namespace gf {
namespace npc {

void StateApproachPc::enter(GfComBehaviorNpc* owner, ai::State*) {
    owner->validateLocalSteer(static_cast<STATE_ID>(m_stateID));
    m_seq = &StateApproachPc::seqTurnPc;
}

void StateApproachPc::seqTurnPc(GfComBehaviorNpc& owner, const fw::UpdateInfo&) {
    if (gmk::isPlayerExist()) {
        owner.execTurnCmdToPos(gmk::getPlayerPos());
        m_seq = &StateApproachPc::seqWaitTurnEnd;
    }
}

void StateApproachPc::leave(GfComBehaviorNpc* owner, ai::State* next) {
    if (next != nullptr) {
        owner->validateLocalSteer(static_cast<STATE_ID>(next->m_stateID));
    }
    m_seq = nullptr;
}

void StateApproachPc::update(GfComBehaviorNpc* owner, const fw::UpdateInfo& info) {
    m_execCmd.update(info.m_deltaTime);
    if (m_seq) {
        (this->*m_seq)(*owner, info);
    }
}

void StateApproachPc::seqWaitTurnEnd(GfComBehaviorNpc& owner, const fw::UpdateInfo&) {
    if (owner.m_turnCmd.pad_6c) {
        m_execCmd.create(TFieldExecCmd<GfComAsm>::CreateInfo(static_cast<GfObj*>(owner.m_owner)->m_handle, "C_move"));
        m_seq = &StateApproachPc::seqApproachPc;
    }
}

void StateApproachPc::seqApproachPc(GfComBehaviorNpc& owner, const fw::UpdateInfo& info) {
    if (!m_execCmd.m_done) {
        return;
    }
    if (m_execCmd.m_executed) {
        owner.init(true);
    }
    if (!gmk::isPlayerExist()) {
        return;
    }
    gmk::AGmkBase* gmk = owner.getBindedGmkInst();
    if (gmk == nullptr) {
        return;
    }
    owner.setGoalPos(gmk::getPlayerPos());
    if (!isCondMatch(owner)) {
        requestState(1);
        return;
    }
    bool far;
    {
        GfObjAcc acc(static_cast<GfObj*>(owner.m_owner));
        const mm::Vec3& pos = acc.getWorldTransform().position;
        const mm::Vec3& playerPos = gmk::getPlayerPos();
        mm::Vec3 toPlayer = playerPos - pos;
        toPlayer.y = 0.0f;
        far = !(playerPos.y - pos.y < 1.0f && toPlayer.dot(toPlayer) < 1.0f);
    }
    if (far) {
        GfObjAcc acc(static_cast<GfObj*>(owner.m_owner));
        const mm::Vec3& npcPos = acc.getWorldTransform().position;
        mm::Vec3 gmkPos = *gmk->m_pos;
        mm::Vec3 toGmk = npcPos - gmkPos;
        float dy = toGmk.y;
        toGmk.y = 0.0f;
        float distSq = toGmk.dot(toGmk);
        if (!(GfComBehaviorNpc::BdatInfo::getDistYThreshold() < dy) &&
            !(owner.m_bdatInfo.m_approachDistSq < distSq)) {
            owner.moveToGoal(info.m_deltaTime);
            return;
        }
    }
    TFieldExecCmd<GfComAsm>::CreateInfo idle;
    idle.handle = static_cast<GfObj*>(owner.m_owner)->m_handle;
    idle.cmdName = "C_idle";
    idle.timeout = 5.0f;
    m_execCmd.create(idle);
    m_seq = &StateApproachPc::seqApproachPcIdle;
}

bool StateApproachPc::isCondMatch(const GfComBehaviorNpc& owner) {
    if (!gmk::isPlayerExist() || !(owner.m_bdatInfo.m_approachDistSq > 0.0f) ||
        GfComBehaviorNpc::BdatInfo::getDistYThreshold() * GfComBehaviorNpc::BdatInfo::getDistYThreshold() <
            owner.m_playerDistYSq ||
        owner.m_bdatInfo.m_approachDistSq < owner.m_playerDistSq) {
        return false;
    }
    return true;
}

void StateApproachPc::seqApproachPcIdle(GfComBehaviorNpc& owner, const fw::UpdateInfo&) {
    if (m_execCmd.m_executed) {
        owner.init(false);
    }
    if (!isCondMatch(owner)) {
        requestState(1);
    }
}

}}
