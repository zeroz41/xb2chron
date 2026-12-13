#include "mm/Vec3.h"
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
namespace {

// a mob's setup when its info holds one of its own kind (7), as gf_game_obj.cpp's enemy setup (inline, the name is
// not the original's)
inline GfObjSetupMob* getMobSetup(GF_OBJ_HANDLE* handle) {
    GFOBJ_INFO* info = GfObjManager::getObjInfo(handle);
    if (info != nullptr && info->m_setup != nullptr && info->m_setup->m_type == info->m_obj->m_type &&
        info->m_obj->m_type == 7) {
        return mm::mtl::rttiCast<GfObjSetupMob>(info->m_setup);
    }
    return nullptr;
}

}}

namespace gf {
namespace mob {

void StateIdle::enter(GfComBehaviorMob* owner, ai::State* prev) {
    if (prev != nullptr) {
        execEndSchedule(*owner);
    }
    GfComAsm* com = owner->m_owner->getComponent<GfComAsm>(gf::GFCOM_SLOT_ANIM);
    const char* state = com != nullptr ? com->getStateName(AnimLayer(0)) : nullptr;
    const char* idle = getMobSetup(owner->getObj()->m_handle)->m_stateName.m_str;
    if (state == nullptr || strcmp(idle, state) != 0) {
        mm::mtl::FixStr<32> cmd(idle);
        cmd[0] = 'C';
        m_execCmd.create(TFieldExecCmd<GfComAsm>::CreateInfo(owner->getObj()->m_handle, cmd.m_str));
    }
    owner->pad_53d9 = true;
}

void StateIdle::leave(GfComBehaviorMob* owner, ai::State*) { execEndSchedule(*owner); }

}}
