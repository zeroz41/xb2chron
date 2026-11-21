#include "classes/fw/AnimVolumeFadeModifier.h"
#include "classes/anm/Skeleton.h"
#include "classes/fw/AnimPoseModifier.h"
#include "classes/gf/GfComModel.h"
#include "mm/mtl/IntrusivePtr.h"
#include "classes/fw/ReferenceFrame.h"
#include "classes/gf/GfComModel.h"
#include "classes/gf/GfComBehaviorMob.h"
#include "classes/gf/mob/StateApproachPc.h"
#include "classes/gf/mob/StateIdle.h"
#include "classes/gf/mob/StateMove.h"
#include "classes/gf/mob/StateSquadMember.h"
#include "classes/fw/AnimPoseModifier.h"
#include "classes/fw/AnimVolumeFadeModifier.h"
#include "classes/gf/GfComModel.h"
#include "classes/gf/GfComModel/ViewerListener.h"
#include "classes/gf/GfComBehaviorMob.h"
#include "classes/gf/mob/StateApproachPc.h"
#include "classes/gf/mob/StateIdle.h"
#include "classes/gf/mob/StateMove.h"
#include "classes/gf/mob/StateSquadMember.h"
#include "gf/GfExecSchedule.h"
#include "classes/gf/GfObj.h"
#include "classes/gmk/AGmkBase.h"
#include "classes/fw/ModelObject.h"
#include "gf/GfObjUtil.h"
#include "fw/Message.h"
#include "fw/UpdateInfo.h"
#include "math.h"
#include "classes/gf/GfComTransform.h"
#include "classes/gf/GfAllocator.h"
#include "classes/anm/Skeleton.h"
#include "classes/anm/Pose.h"
#include "classes/anm/ExtraTruckBuffer.h"
#include "mm/mtl/Delegate.h"
#include "classes/gf/GfObjManager.h"
#include "classes/gf/GfObjSetupMob.h"
#include "classes/gf/GfComAsm.h"
#include "gf/GfObjInfo.h"
#include "gf/GfObjAcc.h"
#include "mm/mtl/RTTI.h"
#include "mm/mtl/FixStr.h"
#include "anm/TransformUtil.h"
#include "classes/gf/GfAssetManager.h"
#include "classes/gf/GfAssetResource.h"
#include "classes/gf/GfManager.h"
#include "gf/GfSetupParam.h"
#include "anm/Factory.h"
#include "ml/ScnObjAccEtcParams.h"
#include "classes/fw/AnimationManager.h"
#include <string.h>
#ifdef XC2_SW2
#include "gf/FileStaticVec3.h"   // Switch 2: these units construct its two constants
#endif

namespace gf {
namespace mob {

void StateApproachPc::enter(GfComBehaviorMob* owner, ai::State*) {
    owner->pad_53d9 = true;
    m_seq = &StateApproachPc::seqTurnPc;
}

void StateApproachPc::seqTurnPc(GfComBehaviorMob& owner, const fw::UpdateInfo&) {
    if (gmk::isPlayerExist()) {
        owner.execTurnCmdToPos(gmk::getPlayerPos());
        m_seq = &StateApproachPc::seqWaitTurnEnd;
    }
}

void StateApproachPc::seqWaitTurnEnd(GfComBehaviorMob& owner, const fw::UpdateInfo&) {
    if (owner.m_turnCmd.pad_6c) {
        m_execCmd.create(TFieldExecCmd<GfComAsm>::CreateInfo(static_cast<GfObj*>(owner.m_owner)->m_handle, "C_move"));
        m_seq = &StateApproachPc::seqApproachPc;
    }
}

void StateApproachPc::leave(GfComBehaviorMob*, ai::State*) { m_seq = nullptr; }

void StateApproachPc::update(GfComBehaviorMob* owner, const fw::UpdateInfo& info) {
    m_execCmd.update(info.m_deltaTime);
    if (m_seq) {
        (this->*m_seq)(*owner, info);
    }
}

void StateApproachPc::seqApproachPc(GfComBehaviorMob& owner, const fw::UpdateInfo& info) {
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
        owner.pad_53d9 = false;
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
        const mm::Vec3& mobPos = acc.getWorldTransform().position;
        mm::Vec3 gmkPos = *gmk->m_pos;
        mm::Vec3 toGmk = mobPos - gmkPos;
        float dy = toGmk.y;
        toGmk.y = 0.0f;
        float distSq = toGmk.dot(toGmk);
        if (!(2.0f < dy) && !(owner.m_bdatInfo.m_approachDistSq < distSq)) {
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

bool StateApproachPc::isCondMatch(const GfComBehaviorMob& owner) {
    bool result = false;
    if (gmk::isPlayerExist() && owner.m_bdatInfo.m_approachDistSq > 0.0f && !(owner.pad_53d4 > 4.0f) &&
        !(owner.m_bdatInfo.m_approachDistSq < owner.pad_53d0)) {
        result = true;
    }
    return result;
}

void StateApproachPc::seqApproachPcIdle(GfComBehaviorMob& owner, const fw::UpdateInfo&) {
    if (m_execCmd.m_executed) {
        owner.init(false);
    }
    if (!isCondMatch(owner)) {
        owner.pad_53d9 = false;
        requestState(1);
    }
}

}}
