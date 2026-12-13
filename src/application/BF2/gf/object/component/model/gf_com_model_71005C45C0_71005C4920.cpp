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

void StateSquadMember::enter(GfComBehaviorMob* owner, ai::State*) {
    m_execCmd.create(TFieldExecCmd<GfComAsm>::CreateInfo(owner->getObj()->m_handle, "C_move"));
    m_seq = &StateSquadMember::seqUpdateMove;
    owner->init(true);
}

void StateSquadMember::seqUpdateIdle(GfComBehaviorMob& owner, const fw::UpdateInfo&) {
    float dist = (owner.m_goalPos - owner.getPos()).lengthXZ();
    if (pad_18 <= dist) {
        m_execCmd.create(TFieldExecCmd<GfComAsm>::CreateInfo(owner.getObj()->m_handle, "C_move"));
        m_seq = &StateSquadMember::seqUpdateMove;
        owner.init(true);
    }
}

void StateSquadMember::seqUpdateMove(GfComBehaviorMob& owner, const fw::UpdateInfo& info) {
    if (m_execCmd.m_info.handle != reinterpret_cast<GF_OBJ_HANDLE*>(-1) && m_execCmd.m_info.cmdName.length() != 0 &&
        !m_execCmd.m_done) {
        return;
    }
    float dist = (owner.m_goalPos - owner.getPos()).lengthXZ();
    GfFieldMoveSpeed& speed = owner.m_moveSpeed;
    float rate;
    if (dist < pad_18) {
        if (!m_isGoalMoved) {
            m_execCmd.create(TFieldExecCmd<GfComAsm>::CreateInfo(owner.getObj()->m_handle, "C_idle"));
            m_seq = &StateSquadMember::seqUpdateIdle;
            owner.initMoveSpeed(0.5f);
            owner.init(false);
            return;
        }
        rate = (dist - 0.1f) / pad_18;
        rate = rate < 0.0f ? 0.0f : rate;
    } else if (dist < 1.0f) {
        float t = (dist - pad_18) / (1.0f - pad_18);
        float max = speed.m_speedMin < 1e-6f ? 0.0f : speed.m_speedMax / speed.m_speedMin;
        rate = 1.0f + (max - 1.0f) * t;
    } else {
        rate = speed.m_speedMin < 1e-6f ? 0.0f : speed.m_speedMax / speed.m_speedMin;
    }
    speed.setSpeedKmph(rate * speed.m_speedMin, 0.5f);
    owner.moveToGoal(info.m_deltaTime);
}

void StateSquadMember::leave(GfComBehaviorMob*, ai::State*) {}

void StateSquadMember::update(GfComBehaviorMob* owner, const fw::UpdateInfo& info) {
    if (!(owner->m_squadNavi.isInSquad() && owner->m_squadNavi.m_index != 0)) {
        requestState(0);
        owner->initMoveSpeed(0.5f);
        return;
    }
    mm::Vec3 pos;
    float rotY;
    if (owner->m_squadNavi.getPosRotY(pos, rotY)) {
        mm::Vec3 prev = owner->m_goalPos;
        owner->setGoalPos(pos);
        float dx = pos.x - prev.x;
        float dz = pos.z - prev.z;
        m_isGoalMoved = dx * dx + dz * dz > 0.0001f;
        m_execCmd.update(info.m_deltaTime);
        if (m_seq) {
            (this->*m_seq)(*owner, info);
        }
    }
}

bool StateSquadMember::isCondMatch(const GfComBehaviorMob& owner) { return owner.isSquadMember(); }

}}
