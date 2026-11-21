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
#include "classes/gf/GfComBehaviorPc.h"
#include "classes/gf/GfObj.h"
#include "classes/gf/GfAllocator.h"
#include "classes/btl/BattleGlobal.h"
#include "classes/btl/ChainAttackManager.h"
#include "classes/btl/CharacterManager.h"
#include "btl/challenge_battle_manager.h"
#include "gf/MsgPcBattleStart.h"
#include "mm/mtl/Delegate.h"
#include "classes/gf/npc/StateWalk.h"
#include "classes/gf/GfComBehaviorNpc.h"
#include "classes/gf/GfComAsm.h"
#include "classes/gf/TFieldExecCmd.h"
#include "classes/gmk/GmkRouteNavi.h"
#include "classes/gmk/AGmkBase.h"
#include "classes/gf/GfComTransform.h"
#include "math.h"
#ifdef XC2_SW2
#include "gf/FileStaticVec3.h"   // Switch 2: these units construct its two constants
#endif

namespace gf {
namespace npc {

void StateWalk::updateGoalPos(GfComBehaviorNpc& owner) {
    if (gmk::GmkRouteNavi* navi = owner.getGmkRouteNavi()) {
        const mm::Vec3& pos = owner.getPos();
        validateGmkRouteNaviConsideringGfLocalSteer(*navi, owner.m_localSteer, pos);
        gmk::GmkRouteNavi::UpdateInfo naviInfo;
        naviInfo.m_pos.x = pos.x;
        naviInfo.m_pos.y = pos.y;
        naviInfo.m_pos.z = pos.z;
        navi->update(naviInfo);
        if (navi->isValid()) {
            owner.setGoalPos(navi->pad_90);
        }
    } else if (gmk::AGmkBase* gmk = owner.getBindedGmkInst()) {
        owner.setGoalPos(*gmk->m_pos);
    }
}

void StateWalk::enter(GfComBehaviorNpc* owner, ai::State* prev) {
    updateGoalPos(*owner);
    owner->execTurnCmdToGoal();
    m_seq = &StateWalk::seqWaitTurnEnd;
}

void StateWalk::seqWaitTurnEnd(GfComBehaviorNpc& owner, const fw::UpdateInfo&) {
    if (owner.m_turnCmd.pad_6c) {
        m_execCmd.create(TFieldExecCmd<GfComAsm>::CreateInfo(static_cast<GfObj*>(owner.m_owner)->m_handle, "C_move"));
        m_seq = &StateWalk::seqUpdateMove;
    }
}

void StateWalk::update(GfComBehaviorNpc* owner, const fw::UpdateInfo& info) {
    updateGoalPos(*owner);
    if (owner->isStateCondMatch(static_cast<STATE_ID>(4))) {
        requestState(4);
        return;
    }
    if (m_seq) {
        (this->*m_seq)(*owner, info);
    }
}

void StateWalk::leave(GfComBehaviorNpc* owner, ai::State* next) {}

void StateWalk::seqUpdateMove(GfComBehaviorNpc& owner, const fw::UpdateInfo& info) {
    m_execCmd.update(info.m_deltaTime);
    if (!m_execCmd.m_done) {
        return;
    }
    if (m_execCmd.m_executed) {
        owner.init(true);
    }
    owner.execTurnCmdToGoal();
    if (!owner.m_turnCmd.pad_6c) {
        m_seq = &StateWalk::seqWaitTurnEnd;
        return;
    }
    if (owner.getGmkRouteNavi() == nullptr) {
        const mm::Vec3& pos = owner.getPos();
        float dx = owner.m_goalPos.x - pos.x;
        float dy = owner.m_goalPos.y - pos.y;
        float dz = owner.m_goalPos.z - pos.z;
        // within 0.1 of the goal: the original's literal is the folded float product 0.1f * 0.1f (0x3C23D70B), not
        // 0.01f (0x3C23D70A)
        if (dx * dx + dy * dy + dz * dz < 0.1f * 0.1f) {
            gmk::AGmkBase* gmk = owner.getBindedGmkInst();
            if (gmk == nullptr || gmk->getGmkType() != 3) {
                requestState(0);
                return;
            }
            m_execCmd.create(TFieldExecCmd<GfComAsm>::CreateInfo(static_cast<GfObj*>(owner.m_owner)->m_handle, "C_walkend"));
            m_seq = &StateWalk::seqWaitMoveEnd;
        }
    }
    owner.moveToGoal(info.m_deltaTime);
}

void StateWalk::seqWaitMoveEnd(GfComBehaviorNpc& owner, const fw::UpdateInfo& info) {
    m_execCmd.update(info.m_deltaTime);
    if (m_execCmd.m_done) {
        if (gmk::AGmkBase* gmk = owner.getBindedGmkInst()) {
            mm::Vec3 half = gmk->m_pos[1];
            half = half * 0.5f;
            float sx = sinf(half.x);
            float cx = cosf(half.x);
            float sy = sinf(half.y);
            float cy = cosf(half.y);
            float sz = sinf(half.z);
            float cz = cosf(half.z);
            mm::Quat rot;
            rot.x = sx * cy * cz - cx * sy * sz;
            rot.y = cx * sy * cz + sx * cy * sz;
            rot.z = cx * cy * sz - sx * sy * cz;
            rot.w = cx * cy * cz + sx * sy * sz;
            mm::Vec3 front = rot.rotate(mm::Vec3::unitZ);
            owner.execTurnCmd(atan2f(front.x, front.z));
            m_seq = &StateWalk::seqInterpPosRotToGoal;
            pad_60 = 0.0f;
        }
    }
}

void StateWalk::seqInterpPosRotToGoal(GfComBehaviorNpc& owner, const fw::UpdateInfo& info) {
    if (owner.m_turnCmd.pad_6c && owner.getBindedGmkInst() != nullptr) {
        fw::Transform& transform = owner.m_owner->getComponent<GfComTransform>(gf::GFCOM_SLOT_TRANSFORM)->getFrame()->getWorldTransformForWrite();
        transform.position += (owner.m_goalPos - transform.position) * (info.m_deltaTime / 0.5f);
        pad_60 += info.m_deltaTime;
        if (pad_60 >= 0.5f) {
            transform.position = owner.m_goalPos;
            requestState(0);
        }
    }
}

}}
