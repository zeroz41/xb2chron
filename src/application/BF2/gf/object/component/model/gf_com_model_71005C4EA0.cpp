#include "gf/FileStaticVec3.h"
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

namespace gf {
namespace mob {

void StateMove::enter(GfComBehaviorMob* owner, ai::State*) {
    execEndSchedule(*owner);
    owner->init(true);
    m_execCmd.create(TFieldExecCmd<GfComAsm>::CreateInfo(owner->getObj()->m_handle, "C_move"));
    m_seq = &StateMove::seqUpdateMove;
}

void StateMove::seqWaitMoveEnd(GfComBehaviorMob& owner, const fw::UpdateInfo& info) {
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
            m_seq = &StateMove::seqInterpPosRotToGoal;
            pad_60 = 0.0f;
        }
    }
}

void StateMove::seqWaitTurnEnd(GfComBehaviorMob& owner, const fw::UpdateInfo&) {
    if (owner.m_turnCmd.m_turnEnd) {
        owner.init(true);
        m_execCmd.create(TFieldExecCmd<GfComAsm>::CreateInfo(owner.getObj()->m_handle, "C_move"));
        m_seq = &StateMove::seqUpdateMove;
    }
}

void StateMove::leave(GfComBehaviorMob*, ai::State*) {}

void StateMove::update(GfComBehaviorMob* owner, const fw::UpdateInfo& info) {
    if (owner->m_squadNavi.isInSquad() && owner->m_squadNavi.m_index != 0) {
        requestState(3);
        return;
    }
    if (m_seq) {
        (this->*m_seq)(*owner, info);
    }
}

void StateMove::seqInterpPosRotToGoal(GfComBehaviorMob& owner, const fw::UpdateInfo& info) {
    if (owner.m_turnCmd.m_turnEnd && owner.getBindedGmkInst() != nullptr) {
        fw::Transform& transform = owner.m_owner->getComponent<GfComTransform>(gf::GFCOM_SLOT_TRANSFORM)->getFrame()->getWorldTransformForWrite();
        transform.position += (owner.m_goalPos - transform.position) * (info.m_deltaTime / 0.5f);
        pad_60 += info.m_deltaTime;
        if (pad_60 >= 0.5f) {
            transform.position = owner.m_goalPos;
            requestState(0);
        }
    }
}

bool StateMove::isCondMatch(const GfComBehaviorMob& owner) { return owner.pad_b8 != nullptr; }

}}
