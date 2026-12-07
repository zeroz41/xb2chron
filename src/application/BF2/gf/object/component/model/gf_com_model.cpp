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
#include "gf/MsgDebugActivateComponentWindow.h"
#include "gf/MsgUnk_100003A.h"
#include "gf/MsgObjectNotifyDead.h"

namespace gf {
namespace {
}  // namespace

namespace mob {

void StateMove::seqWaitTurnEnd(GfComBehaviorMob& owner, const fw::UpdateInfo&) {
    if (owner.m_turnCmd.pad_6c) {
        owner.init(true);
        m_execCmd.create(TFieldExecCmd<GfComAsm>::CreateInfo(static_cast<GfObj*>(owner.m_owner)->m_handle, "C_move"));
        m_seq = &StateMove::seqUpdateMove;
    }
}

}  // namespace mob

GfComModel::~GfComModel() {}

void GfComModel::setup(const SetupInfo& info) {
    if (info.m_handle == reinterpret_cast<GF_ASSET_HANDLE*>(-1)) {
        return;
    }
    pad_10 = info.m_handle;
    m_scale = info.m_scale;
    fw::ModelObject::ModelSetup modelSetup;
    if (GfAssetResource* resource = GfAssetManager::getResource(pad_10, info.m_file, static_cast<GfAssetType>(0))) {
        modelSetup.name = resource->getAssetName();
        modelSetup.resource = resource->getAssetData();
        modelSetup.scn = GfManager::getSetupParam().m_scn;
        modelSetup.layer = getLayer();
        modelSetup.arg = info.m_arg;
        modelSetup.keepScale = info.m_keepScale;
        modelSetup.scale = info.m_scale;
        m_model = fw::ModelObject::create(getAllocator(ALLOCATOR(0)), modelSetup);
        if (GfComTransform* transform = m_owner->getComponent<GfComTransform>(gf::GFCOM_SLOT_TRANSFORM)) {
            m_frame = transform->getFrame();
            m_model->m_frame = m_frame;
        }
        if (info.pad_20) {
            ml::ScnObjAccEtcParams params(m_model->getInterface());
            params.setRimBloom(false);
        }
    }
    if (m_model != nullptr && info.m_skeleton != nullptr) {
        m_skeleton = info.m_skeleton;
        m_skeleton->addRef();
        m_pose = anm::Factory::createPose(m_skeleton, getAllocator(ALLOCATOR(0)));
        m_pose->setReferencePose();
        anm::Pose* pose = m_pose;
        pose->syncLocalSpace();
        pose->syncModelSpace();
        m_extraTruckBuffer = anm::Factory::createExtraTruckBuffer(m_skeleton, "EX_extraControl", getAllocator(ALLOCATOR(0)));
        m_poseModifier.bind(m_pose, m_model, m_extraTruckBuffer, getAllocator(ALLOCATOR(0)));
        mm::mtl::PtrSingleton<fw::AnimationManager>::sys()->addPoseModifier(getLayer(), m_poseModifier);
        if (!info.pad_20) {
            m_volumeFade.bind(m_model);
            m_volumeFade.m_condition.set(this, &GfComModel::isVolumeFadeForUser);
            mm::mtl::PtrSingleton<fw::AnimationManager>::sys()->addAfterModifier(getLayer(), m_volumeFade);
        }
    }
    if (info.m_boneFrameCount != 0) {
        m_boneFrames.setAllocator(getAllocator(ALLOCATOR(0)));
        m_boneFrames.reserve(info.m_boneFrameCount);
        pad_1168.setAllocator(getAllocator(ALLOCATOR(0)));
        pad_1168.reserve(info.m_boneFrameCount);
    }
}

void GfComModel::cleanup() {
    if (m_boneFrames.capacity() != 0) {
        for (unsigned int i = 0; i < m_boneFrames.size(); i++) {
            BoneFrameInfo& info = m_boneFrames[i];
            m_poseModifier.unbindReferenceFrame(info.frame);
            if (GfComTransform* transform = m_owner->getComponent<GfComTransform>(gf::GFCOM_SLOT_TRANSFORM)) {
                transform->getFrame().get()->removeChild(*info.frame.get());
            }
            fw::ReferenceFrame* frame = m_boneFrames[i].frame.get();
            fw::ReferenceFrame::unlinkParent(*frame);
            fw::ReferenceFrame::unlinkChild(*frame);
        }
        m_boneFrames.destroy();
    }
    if (m_poseModifier.isBound()) {
        m_poseModifier.unbind();
        mm::mtl::PtrSingleton<fw::AnimationManager>::sys()->removePoseModifier(getLayer(), m_poseModifier);
    }
    if (m_volumeFade.m_model != nullptr) {
        m_volumeFade.m_condition.m_invoker = nullptr;
        m_volumeFade.unbind();
        mm::mtl::PtrSingleton<fw::AnimationManager>::sys()->removeAfterModifier(getLayer(), m_volumeFade);
    }
    if (m_extraTruckBuffer != nullptr) {
        m_extraTruckBuffer->release();
        m_extraTruckBuffer = nullptr;
    }
    if (m_pose != nullptr) {
        m_pose->release();
        m_pose = nullptr;
    }
    if (m_skeleton != nullptr) {
        m_skeleton->release();
        m_skeleton = nullptr;
    }
    m_frame = nullptr;
    if (m_model != nullptr) {
        m_model->release();
        m_model = nullptr;
    }
    pad_10 = reinterpret_cast<GF_ASSET_HANDLE*>(-1);
}

bool GfComModel::recieveMessage(fw::MessageObject*, fw::Message& msg) {
    switch (msg.m_id) {
    case MsgDebugActivateComponentWindow::ID:
    case MsgObjectNotifyDamage::ID:
    case MsgObjectNotifyDead::ID:
        return true;
    }
    return false;
}

GfComModel::GfComModel()
    : pad_10(reinterpret_cast<GF_ASSET_HANDLE*>(-1)), m_model(nullptr), m_skeleton(nullptr), m_pose(nullptr), m_extraTruckBuffer(nullptr), m_scale(1.0f),
      m_pViewer(nullptr) {
    m_viewerListener.m_pOwner = this;
}

bool GfComModel::isVolumeFadeForUser() const { return GfObjUtil::isVolumeFadeForUser(static_cast<GfObj*>(m_owner)->m_handle); }

bool GfComModel::isRender() const {
    if (m_model != nullptr) {
        return m_model->isRender();
    }
    return false;
}

void GfComModel::setModelScale(float scale) {
    m_scale = scale;
    if (m_model != nullptr) {
        m_model->setScale(scale);
    }
}

void GfComModel::ViewerListener::onWkStandbyLogout() {
    if (m_pOwner != nullptr) {
        m_pOwner->m_pViewer = nullptr;
    }
}
}  // namespace gf

#ifdef XC2_SW2
template bool mm::mtl::Delegate<bool(float)>::memberFuncInvoker<gf::GfComModel>(const mm::mtl::Delegate<bool(float)>*, float);
#else
template bool mm::mtl::Delegate<bool()>::memberFuncInvoker<gf::GfComModel>(const mm::mtl::Delegate<bool()>*);
#endif

namespace gf {

namespace {
// the index of the skeleton's mount named name, 0xFFFF when none is (the name is not the original's)
inline unsigned short getMountIndex(const anm::Skeleton* skeleton, const char* name) {
    for (unsigned int i = 0; i < skeleton->m_mountNames.size(); i++) {
        if (strcmp(name, skeleton->m_mountNames[i]) == 0) {
            return i;
        }
    }
    return 0xFFFF;
}

// the first of model's bone frames made on bone, the end when none is (the name is not the original's)
inline GfComModel::BoneFrameInfo* findBoneFrame(GfComModel& model, unsigned short bone) {
    GfComModel::BoneFrameInfo* it = model.m_boneFrames.begin();
    GfComModel::BoneFrameInfo* end = model.m_boneFrames.end();
    for (; it != end; ++it) {
        if (it->bone == bone) {
            break;
        }
    }
    return it;
}

// the first of model's mount frames made on mount, the end when none is (the name is not the original's)
inline GfComModel::BoneFrameInfo* findMountFrame(GfComModel& model, unsigned short mount) {
    GfComModel::BoneFrameInfo* it = model.pad_1168.begin();
    GfComModel::BoneFrameInfo* end = model.pad_1168.end();
    for (; it != end; ++it) {
        if (it->bone == mount) {
            break;
        }
    }
    return it;
}
// the frame its object's transform places it by (the name is not the original's)
inline fw::ReferenceFrame* getTransformFrame(GfComModel& model) {
    GfComTransform* com_trans = model.m_owner->getComponent<GfComTransform>(gf::GFCOM_SLOT_TRANSFORM);
#line 618
    MM_ASSERT(com_trans != NULL);
    return com_trans->getFrame().get();
}
}  // namespace

mm::mtl::IntrusivePtr<fw::ReferenceFrame> GfComModel::createBoneReferenceFrame(const char* bone) {
    mm::mtl::IntrusivePtr<fw::ReferenceFrame> frame;
    if (m_skeleton == nullptr) {
        return frame;
    }
    unsigned short index = 0xFFFF;
    if (bone != nullptr) {
        index = m_skeleton->getBoneIndex(bone);
    }
    if (index != 0xFFFF) {
        BoneFrameInfo* it = findBoneFrame(*this, index);
        if (it != m_boneFrames.end()) {
            it->count++;
            frame = it->frame;
        } else {
            frame = createBoneReferenceFrameImpl(index);
            BoneFrameInfo info;
            info.bone = index;
            info.frame = frame;
            info.count = 1;
            m_boneFrames.push_back(info);
        }
        return frame;
    }
    const anm::Skeleton* skeleton = m_skeleton;
    index = getMountIndex(skeleton, bone);
    if (index == 0xFFFF) {
        return frame;
    }
    unsigned short parent = skeleton->m_mountBones[index];
    mm::mtl::IntrusivePtr<fw::ReferenceFrame> parentFrame;
    if (parent != 0xFFFF) {
        BoneFrameInfo* it = findBoneFrame(*this, parent);
        if (it != m_boneFrames.end()) {
            it->count++;
            parentFrame = it->frame;
        } else {
            parentFrame = createBoneReferenceFrameImpl(parent);
            BoneFrameInfo info;
            info.bone = parent;
            info.frame = parentFrame;
            info.count = 1;
            m_boneFrames.push_back(info);
        }
    }
    BoneFrameInfo* it = findMountFrame(*this, index);
    if (it != pad_1168.end()) {
        it->count++;
        frame = it->frame;
    } else {
        frame = createMountReferenceFrameImpl(index);
        BoneFrameInfo info;
        info.bone = index;
        info.frame = frame;
        info.count = 1;
        pad_1168.push_back(info);
    }
    if (parentFrame) {
        parentFrame->addChild(*frame);
    }
    return frame;
}

mm::mtl::IntrusivePtr<fw::ReferenceFrame> GfComModel::createBoneReferenceFrameImpl(unsigned short index) {
#line 544
    mm::mtl::IntrusivePtr<fw::ReferenceFrame> frame(new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) fw::ReferenceFrame);
    m_poseModifier.bindReferenceFrameToBone(index, frame);
    getTransformFrame(*this)->addChild(*frame.get());
    GfComTransform* com_trans = m_owner->getComponent<GfComTransform>(gf::GFCOM_SLOT_TRANSFORM);
#line 549
    MM_ASSERT(com_trans != NULL);
    com_trans->addReferenceFrame(frame);
    return frame;
}

mm::mtl::IntrusivePtr<fw::ReferenceFrame> GfComModel::createMountReferenceFrameImpl(unsigned short index) {
#line 580
    mm::mtl::IntrusivePtr<fw::ReferenceFrame> frame(new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) fw::ReferenceFrame);
    GfComTransform* com_trans = m_owner->getComponent<GfComTransform>(gf::GFCOM_SLOT_TRANSFORM);
#line 583
    MM_ASSERT(com_trans != NULL);
    com_trans->addAfterReferenceFrame(frame);
    const anm::Skeleton* skeleton = m_skeleton;
    if (skeleton != nullptr) {
        fw::Transform& local = frame->getLocalTransformForWrite();
        const anm::QsTransform& mount = skeleton->m_mountTransforms[index];
        local.position = mm::Vec3(mount.m_translation.x, mount.m_translation.y, mount.m_translation.z);
        local.rotation = mount.m_rotation;
    }
    return frame;
}

mm::mtl::IntrusivePtr<fw::ReferenceFrame> GfComModel::getBoneReferenceFrame(const char* bone) {
    if (m_skeleton == nullptr) {
        return nullptr;
    }
    unsigned short index = 0xFFFF;
    if (bone != nullptr) {
        index = m_skeleton->getBoneIndex(bone);
    }
    if (index != 0xFFFF) {
        BoneFrameInfo* it = findBoneFrame(*this, index);
        if (it == m_boneFrames.end()) {
            return nullptr;
        }
        return it->frame;
    }
    index = getMountIndex(m_skeleton, bone);
    if (index != 0xFFFF) {
        BoneFrameInfo* it = findMountFrame(*this, index);
        if (it == pad_1168.end()) {
            return nullptr;
        }
        return it->frame;
    }
    return nullptr;
}

bool GfComModel::addBoneReferenceFrame(const char* bone, mm::mtl::IntrusivePtr<fw::ReferenceFrame>& frame) {
    mm::mtl::IntrusivePtr<fw::ReferenceFrame> boneFrame = createBoneReferenceFrame(bone);
    if (boneFrame) {
        boneFrame->addChild(*frame.get());
        return true;
    }
    return false;
}

void GfComModel::removeBoneReferenceFrame(const char* bone, mm::mtl::IntrusivePtr<fw::ReferenceFrame>& frame) {
    mm::mtl::IntrusivePtr<fw::ReferenceFrame> boneFrame = getBoneReferenceFrame(bone);
    if (boneFrame) {
        boneFrame->removeChild(*frame);
        destroyBoneReferenceFrame(bone);
    }
}

void GfComModel::destroyBoneReferenceFrameImpl(mm::mtl::IntrusivePtr<fw::ReferenceFrame> frame) {
    GfComTransform* com_trans = m_owner->getComponent<GfComTransform>(gf::GFCOM_SLOT_TRANSFORM);
#line 564
    MM_ASSERT(com_trans != NULL);
    com_trans->removeReferenceFrame(frame);
    m_poseModifier.unbindReferenceFrame(frame);
    if (GfComTransform* transform = m_owner->getComponent<GfComTransform>(gf::GFCOM_SLOT_TRANSFORM)) {
        transform->getFrame().get()->removeChild(*frame.get());
    }
}

void GfComModel::destroyMountReferenceFrameImpl(mm::mtl::IntrusivePtr<fw::ReferenceFrame> frame) {
    GfComTransform* com_trans = m_owner->getComponent<GfComTransform>(gf::GFCOM_SLOT_TRANSFORM);
#line 604
    MM_ASSERT(com_trans != NULL);
    com_trans->removeAfterReferenceFrame(frame);
}

bool GfComModel::clacBoneRotateMS(unsigned short bone, mm::Quat* rot) const {
    const anm::Skeleton* skeleton = m_skeleton;
    if (skeleton == nullptr || bone >= skeleton->m_referencePose.size()) {
        return false;
    }
    anm::QsTransform transform = skeleton->m_referencePose[bone];
    for (short parent = m_skeleton->getParentIndex(bone); parent != -1; parent = m_skeleton->getParentIndex(parent)) {
        anm::TransformUtil::mul(skeleton->m_referencePose[parent], transform, &transform);
    }
    *rot = transform.m_rotation;
    return true;
}

void GfComModel::changeLayer(unsigned int oldLayer, unsigned int layer) {
    if (oldLayer == layer) {
        return;
    }
    fw::AnimationManager* manager = mm::mtl::PtrSingleton<fw::AnimationManager>::sys();
    if (manager != nullptr && m_model != nullptr && m_skeleton != nullptr) {
        manager->removePoseModifier(getLayer(), m_poseModifier);
        manager->addPoseModifier(layer, m_poseModifier);
        manager->removeAfterModifier(getLayer(), m_volumeFade);
        manager->addAfterModifier(layer, m_volumeFade);
    }
    m_model->changeLayer(layer);
}

mm::mtl::RTTI GfComModel::m_rtti("GfComModel", &GfComponent::m_rtti, nullptr);

}  // namespace gf

// destroyBoneReferenceFrame (not identical yet) erases bone and mount frames
template mm::mtl::Vector<gf::GfComModel::BoneFrameInfo>::iterator mm::mtl::Vector<gf::GfComModel::BoneFrameInfo>::erase(mm::mtl::Vector<gf::GfComModel::BoneFrameInfo>::iterator);
