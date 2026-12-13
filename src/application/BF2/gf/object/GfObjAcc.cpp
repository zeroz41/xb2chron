#include "gf/GfObjAcc.h"
#include "gf/GfAlphaProperty.h"
#include "gf/MsgObjectAlpha.h"
#include "gf/GfObjInfo.h"
#include "gf/GfObjUtil.h"
#include "classes/gf/GfObjManager.h"
#include "classes/gf/GfComProperty.h"
#include "gf/GfObjAcc.h"
#include "gf/GfAlphaProperty.h"
#include "gf/MsgObjectAlpha.h"
#include "gf/GfObjInfo.h"
#include "gf/GfObjUtil.h"
#include "classes/gf/GfObj.h"
#include "classes/gf/GfObjManager.h"
#include "classes/gf/GfComProperty.h"
#include "classes/gf/GfComTransform.h"
#include "classes/gf/GfComModel.h"
#include "classes/ml/ScnObjModel.h"
#include "classes/gf/GfComModel.h"
#include "classes/gf/GfAppendHandles.h"
#include "classes/fw/ModelObject.h"
#include "classes/fw/ReferenceFrame.h"
#include "classes/ml/ScnObjModel.h"
#include "classes/gf/GfAssetManager.h"
#include "classes/gf/GfAssetManager.h"
#include "classes/gf/GfObjSetupEnemy.h"
#include "classes/fw/Framework.h"
#include "gf/GfDataEnemy.h"
#include "fw/Transform.h"
#include "ml/ScnObjAccResMdlInfo.h"
#include "classes/gf/GfComCollider.h"
#include "classes/fw/ColiObject.h"
#include "classes/anm/Skeleton.h"
#include "classes/anm/Pose.h"
#include "fw/TransformUtil.h"
#include "classes/gf/GfObjSetupMap.h"
#include "ml/ScnObjAccResSubMesh.h"
#include "ml/ScnObjAccEtcParams.h"
#include "classes/btl/BattleManager.h"
#include "classes/btl/CharacterManager.h"
#include "classes/btl/CharacterParameter.h"
#include "classes/gmk/AGmkBase.h"
#include "classes/gmk/GmkCamp.h"
#include "gf/GfTargetProperty.h"
#include "classes/gf/GfBdatRsc.h"
#include "classes/gf/DataParamAcc.h"
#include "gf/FileStaticVec3.h"   // Switch 2: these units construct its two constants

namespace gf {

GfObjAcc::GfObjAcc(GfObj* obj) {
    m_obj = obj;
    m_info = obj != nullptr ? GfObjManager::getObjInfo(obj->m_handle) : nullptr;
}

GfObjAcc::GfObjAcc(GF_OBJ_HANDLE* handle) {
    m_info = GfObjManager::getObjInfo(handle);
    if (m_info != nullptr) {
        m_obj = m_info->m_obj;
    } else {
        m_obj = nullptr;
    }
}

const fw::Transform& GfObjAcc::getWorldTransform() const {
    // Proposed name, not the original's: the symbols leave it unnamed (lbl_7100EACE60, guard lbl_7100EACE80)
    static fw::Transform s_transform;
    if (m_obj != nullptr) {
        if (GfComTransform* transform = m_obj->getComponent<GfComTransform>(gf::GFCOM_SLOT_TRANSFORM)) {
            return transform->m_frame->getWorldTransform();
        }
    }
    if (m_info == nullptr) {
        s_transform.position = mm::Vec3::zero;
        s_transform.rotation = mm::Quat::identity;
        return s_transform;
    }
    return m_info->m_transform;
}

const fw::Transform& GfObjAcc::getWorldTransformNoSync() const {
    // Proposed name, not the original's: the symbols leave it unnamed (lbl_7100EACE90, guard lbl_7100EACEB0)
    static fw::Transform s_transform;
    if (m_obj != nullptr) {
        if (GfComTransform* transform = m_obj->getComponent<GfComTransform>(gf::GFCOM_SLOT_TRANSFORM)) {
            return transform->m_frame->m_worldTransform;
        }
    }
    if (m_info == nullptr) {
        s_transform.position = mm::Vec3::zero;
        s_transform.rotation = mm::Quat::identity;
        return s_transform;
    }
    return m_info->m_transform;
}

bool GfObjAcc::isValidTransform() const {
    if (m_obj != nullptr && m_obj->m_components[gf::GFCOM_SLOT_TRANSFORM] != nullptr) {
        return m_obj->m_components[gf::GFCOM_SLOT_TRANSFORM]->getRTTI()->isKindOf(&GfComTransform::m_rtti);
    }
    return false;
}

float GfObjAcc::getAlpha(OBJ_ALPHA kind) const {
    float alpha = 1.0f;
    if (m_obj != nullptr) {
        if (GfComProperty* property = m_obj->getComponent<GfComProperty>(gf::GFCOM_SLOT_PROPERTY)) {
            if (property->m_alpha.get() != nullptr) {
                alpha = property->m_alpha->m_alpha[kind];
            }
        }
    }
    return alpha;
}

void GfObjAcc::setAlpha(OBJ_ALPHA kind, float alpha) {
    if (m_obj == nullptr) {
        return;
    }
    if (getAlpha(kind) != alpha) {
        MsgObjectAlpha msg(kind, alpha);
        m_obj->sendMessage(m_obj, msg);
        if (isAlphaChanged()) {
            if (GfObjManager* manager = GfObjManager::get()) {
                manager->addApplyParam(getHandle());
            }
        }
    }
}

bool GfObjAcc::isAlphaChanged() const {
    if (m_obj != nullptr) {
        if (GfComProperty* property = m_obj->getComponent<GfComProperty>(gf::GFCOM_SLOT_PROPERTY)) {
            if (GfAlphaProperty* alpha = property->m_alpha.get()) {
                GfObjAcc parent(GfObjUtil::getParentObj(m_obj));
                if (parent.isAlphaChanged()) {
                    return true;
                }
                return alpha->m_changed;
            }
        }
    }
    return false;
}

void GfObjAcc::setAlphaEvent(float alpha) { setAlpha(static_cast<OBJ_ALPHA>(3), alpha); }

float GfObjAcc::getAlphaEvent() const { return getAlpha(static_cast<OBJ_ALPHA>(3)); }

void GfObjAcc::setAlphaEvtDisp(float alpha) { setAlpha(static_cast<OBJ_ALPHA>(5), alpha); }

void GfObjAcc::setAlphaCamera(float alpha) { setAlpha(static_cast<OBJ_ALPHA>(2), alpha); }

float GfObjAcc::getAlphaCamera() const { return getAlpha(static_cast<OBJ_ALPHA>(2)); }

void GfObjAcc::setAlphaLife(float alpha) { setAlpha(static_cast<OBJ_ALPHA>(4), alpha); }

float GfObjAcc::getAlphaLife() const { return getAlpha(static_cast<OBJ_ALPHA>(4)); }

void GfObjAcc::setAlphaNormal(float alpha) { setAlpha(static_cast<OBJ_ALPHA>(0), alpha); }

float GfObjAcc::getAlphaNormal() const { return getAlpha(static_cast<OBJ_ALPHA>(0)); }

float GfObjAcc::getAlpha() const {
    float alpha = 1.0f;
    if (m_obj != nullptr) {
        if (GfComProperty* property = m_obj->getComponent<GfComProperty>(gf::GFCOM_SLOT_PROPERTY)) {
            if (property->m_alpha.get() != nullptr) {
                alpha = property->m_alpha->m_total;
                if (GfObj* parent = GfObjUtil::getParentObj(m_obj)) {
                    if (GfComProperty* parentProperty = parent->getComponent<GfComProperty>(gf::GFCOM_SLOT_PROPERTY)) {
                        if (parentProperty->m_alpha.get() != nullptr) {
                            alpha *= parentProperty->m_alpha->m_total;
                            if (GfObj* grand = GfObjUtil::getParentObj(parent)) {
                                if (GfComProperty* grandProperty = grand->getComponent<GfComProperty>(gf::GFCOM_SLOT_PROPERTY)) {
                                    if (grandProperty->m_alpha.get() != nullptr) {
                                        alpha *= grandProperty->m_alpha->m_total;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return alpha;
}

void GfObjAcc::applyAlpha() {
    if (m_obj != nullptr) {
        if (GfComModel* model = m_obj->getComponent<GfComModel>(gf::GFCOM_SLOT_MODEL)) {
            if (model->m_model != nullptr) {
                if (ml::ScnObjModel* scn = model->m_model->getInterface()) {
                    scn->setAlpha(getAlpha());
                }
            }
        }
    }
}

ml::ScnObjModel* GfObjAcc::getScnModel() const {
    if (m_obj != nullptr) {
        if (GfComModel* model = m_obj->getComponent<GfComModel>(gf::GFCOM_SLOT_MODEL)) {
            if (model->m_model != nullptr) {
                return model->m_model->getInterface();
            }
        }
    }
    return nullptr;
}

void GfObjAcc::setFrameSpeed(float speed) {
    if (ml::ScnObjModel* scn = getScnModel()) {
        scn->setFrameSpd(speed);
    }
}

void GfObjAcc::setCameraFade(bool on) { GfObjUtil::setFlag(m_info, 10, on); }

bool GfObjAcc::setFlag(unsigned int flag, bool on) { return GfObjUtil::setFlag(m_info, flag, on); }

bool GfObjAcc::testFlag(unsigned int flag) const { return GfObjUtil::testFlag(m_info, flag); }

bool GfObjAcc::isCameraFadeDisableForEvent() const { return GfObjUtil::testFlag(m_info, 11); }

void GfObjAcc::setCameraFadeDisableForEvent(bool on) { GfObjUtil::setFlag(m_info, 11, on); }

bool GfObjAcc::isCameraFadeDisableForBattle() const { return GfObjUtil::testFlag(m_info, 12); }

void GfObjAcc::setCameraFadeDisableForBattle(bool on) { GfObjUtil::setFlag(m_info, 12, on); }

bool GfObjAcc::isCameraFadeAllOK() const {
    float alpha = getAlphaCamera();
    if (testFlag(10) && (!isCameraFadeDisableForEvent() || (isCameraFadeDisableForEvent() && alpha < 1.0f)) &&
        (!isCameraFadeDisableForBattle() || (isCameraFadeDisableForBattle() && alpha < 1.0f)) && !hasParent()) {
        return true;
    }
    return false;
}

bool GfObjAcc::hasParent() const {
    return m_obj != nullptr && GfObjUtil::getParentObj(m_obj) != nullptr;
}

void GfObjAcc::setDisp(OBJDISP disp, bool on) {
    if (m_obj == nullptr) {
        return;
    }
    if (((m_info->m_dispOff & disp) != 0) == on) {
        m_info->m_dispOff = on ? (m_info->m_dispOff & ~disp) : (m_info->m_dispOff | disp);
        GfObjUtil::setFlag(m_info, 1, true);
        mm::mtl::IntrusiveList<fw::UpdatableObject>& children = m_obj->m_children;
        for (mm::mtl::IntrusiveList<fw::UpdatableObject>::iterator it = children.begin(), end = children.end();
             it != end; ++it) {
            fw::UpdatableObject& child = *it;
            GfObj* obj = child.getRTTI()->isKindOf(&GfObj::m_rtti) ? static_cast<GfObj*>(&child) : nullptr;
            GfObjUtil::setFlag(GfObjAcc(obj->m_handle).m_info, 1, true);
        }
    }
    if (GfAppendHandles* handles = GfObjUtil::getExtraMountObject(getHandle())) {
        for (int i = 0; i < 10; i++) {
            GF_OBJ_HANDLE* handle = handles->getObjHandles()[i];
            if (handle != reinterpret_cast<GF_OBJ_HANDLE*>(-1) && handle != getHandle()) {
                GfObjAcc(handle).setDisp(static_cast<OBJDISP>(2), on);
            }
        }
    }
}

GfObj* GfObjAcc::getObj() const { return m_obj; }

GF_OBJ_HANDLE* GfObjAcc::getHandle() const {
    return m_info != nullptr ? m_info->m_handle : reinterpret_cast<GF_OBJ_HANDLE*>(-1);
}

bool GfObjAcc::isDisp(OBJDISP disp) const {
    if (m_obj == nullptr) {
        return true;
    }
    if (disp == 0) {
        return m_info->m_dispOff == 0;
    }
    return (m_info->m_dispOff & disp) == 0;
}

bool GfObjAcc::isDispChanged() const {
    if (m_obj == nullptr) {
        return false;
    }
    GfObjAcc parent(GfObjUtil::getParentObj(m_obj));
    if (parent.isDispChanged()) {
        return true;
    }
    return testFlag(1);
}

void GfObjAcc::applyDisp() {
    if (m_obj == nullptr) {
        return;
    }
    bool disp = false;
    if (isDisp(static_cast<OBJDISP>(0))) {
        GfObj* parent = GfObjUtil::getParentObj(m_obj);
        disp = parent == nullptr || GfObjAcc(parent).isDisp(static_cast<OBJDISP>(0));
    }
    if (ml::ScnObjModel* scn = getScnModel()) {
        scn->setDisp(disp);
    }
    if (testFlag(1)) {
        setFlag(1, false);
    }
}

void GfObjAcc::setGpuClip(bool on) { GfObjUtil::setFlag(m_info, 3, on); }

void GfObjAcc::setModelScaleForMenu(const mm::Vec3& scale) {
    if (m_obj == nullptr) {
        return;
    }
    m_info->m_modelScale = scale;
    if (ml::ScnObjModel* scn = getScnModel()) {
        mm::Vec3 s = scale * GfObjUtil::getSetupScale(getHandle());
        if (GfObj* parent = GfObjUtil::getParentObj(m_obj)) {
            s *= GfObjUtil::getSetupScale(parent->m_handle);
        }
        scn->setScl(s);
    }
}

void GfObjAcc::setModelScale(float scale) {
    if (m_obj == nullptr) {
        return;
    }
    m_info->m_modelScale = mm::Vec3(scale, scale, scale);
    if (GfComModel* model = m_obj->getComponent<GfComModel>(gf::GFCOM_SLOT_MODEL)) {
        model->setModelScale(scale);
    }
}

const mm::Vec3& GfObjAcc::getModelScaleXYZ() const {
    return m_info != nullptr ? m_info->m_modelScale : mm::Vec3::unit;
}

float GfObjAcc::getModelScale() const { return getModelScaleXYZ().x; }

void GfObjAcc::setRenderCameraFade(bool on) {
    if (m_obj != nullptr) {
        if (GfComModel* model = m_obj->getComponent<GfComModel>(gf::GFCOM_SLOT_MODEL)) {
            if (model->m_model != nullptr) {
                if (ml::ScnObjModel* scn = model->m_model->getInterface()) {
                    ml::ScnObjAccResMdlInfo info(scn);
                    info.setSpAlphaMode(on);
                }
            }
        }
    }
    mm::mtl::IntrusiveList<fw::UpdatableObject>& children = m_obj->m_children;
    for (mm::mtl::IntrusiveList<fw::UpdatableObject>::iterator it = children.begin(), end = children.end(); it != end;
         ++it) {
        fw::UpdatableObject& child = *it;
        GfObj* obj = child.getRTTI()->isKindOf(&GfObj::m_rtti) ? static_cast<GfObj*>(&child) : nullptr;
        GfObjAcc acc(obj->m_handle);
        acc.setRenderCameraFade(on);
    }
}

// empty in 3.0.1
void GfObjAcc::setGravity(bool on) {}

bool GfObjAcc::isReload() const {
    if (testFlag(5)) {
        return true;
    }
    return GfAssetManager::isReload(m_info->m_assetHandle);
}

bool GfObjAcc::isRebuild() const { return GfObjUtil::testFlag(m_info, 6); }

void GfObjAcc::setAttribute(unsigned int attribute) {
    if (m_obj != nullptr) {
        m_obj->m_attribute = attribute;
    }
}

unsigned int GfObjAcc::getAttribute() const {
    return m_obj != nullptr ? m_obj->m_attribute : 0;
}

float GfObjAcc::getModelRadius() const {
    if (m_obj != nullptr) {
        if (GfComModel* model = m_obj->getComponent<GfComModel>(gf::GFCOM_SLOT_MODEL)) {
            if (model->m_model != nullptr) {
                if (ml::ScnObjModel* scn = model->m_model->getInterface()) {
                    return scn->getLength();
                }
            }
        }
    }
    return 0.0f;
}

float GfObjAcc::getModelAlpha() const {
    if (m_obj != nullptr) {
        if (GfComModel* model = m_obj->getComponent<GfComModel>(gf::GFCOM_SLOT_MODEL)) {
            if (model->m_model != nullptr) {
                if (ml::ScnObjModel* scn = model->m_model->getInterface()) {
                    return scn->getAlpha();
                }
            }
        }
    }
    return 1.0f;
}

void GfObjAcc::applyClip() {
    if (m_obj != nullptr) {
        if (GfComModel* model = m_obj->getComponent<GfComModel>(gf::GFCOM_SLOT_MODEL)) {
            if (model->m_model != nullptr) {
                if (ml::ScnObjModel* scn = model->m_model->getInterface()) {
                    scn->setClip(GfObjUtil::testFlag(m_info, 2));
                }
            }
        }
    }
}

void GfObjAcc::applyClipGpu() {
    if (m_obj != nullptr) {
        if (GfComModel* model = m_obj->getComponent<GfComModel>(gf::GFCOM_SLOT_MODEL)) {
            if (model->m_model != nullptr) {
                if (ml::ScnObjModel* scn = model->m_model->getInterface()) {
                    ml::ScnObjAccResMdlInfo info(scn);
                    info.setGpuClip(GfObjUtil::testFlag(m_info, 3));
                }
            }
        }
    }
}

bool GfObjAcc::isValidProperty() const {
    if (m_obj != nullptr && m_obj->m_components[gf::GFCOM_SLOT_PROPERTY] != nullptr) {
        return m_obj->m_components[gf::GFCOM_SLOT_PROPERTY]->getRTTI()->isKindOf(&GfComProperty::m_rtti);
    }
    return false;
}

bool GfObjAcc::isValidModel() const {
    if (m_obj != nullptr && m_obj->m_components[gf::GFCOM_SLOT_MODEL] != nullptr) {
        return m_obj->m_components[gf::GFCOM_SLOT_MODEL]->getRTTI()->isKindOf(&GfComModel::m_rtti);
    }
    return false;
}

bool GfObjAcc::isDestroy() const { return GfObjUtil::testFlag(m_info, 0); }

int GfObjAcc::getType() const { return m_obj != nullptr ? m_obj->m_type : 0; }

void GfObjAcc::setCalcCameraAlpha() { GfObjUtil::setFlag(m_info, 13, true); }

unsigned int GfObjAcc::getMultiBindUniqId() const {
    return m_info != nullptr ? m_info->m_multiBindUniqId : 0;
}

bool GfObjAcc::isMultiBindWaiting() const {
    if (m_info == nullptr || m_info->m_multiBindUniqId == 0) {
        return false;
    }
    return !GfObjManager::get()->isValidMultiBind(m_info->m_handle, m_info->m_multiBindUniqId);
}

GF_ASSET_HANDLE* GfObjAcc::getAssetHandle() const {
    return m_info != nullptr ? m_info->m_assetHandle : reinterpret_cast<GF_ASSET_HANDLE*>(-1);
}

GF_OBJ_HANDLE* GfObjAcc::getTarget() const {
    if (m_obj != nullptr) {
        if (GfComProperty* property = m_obj->getComponent<GfComProperty>(gf::GFCOM_SLOT_PROPERTY)) {
            if (property->m_target.get() != nullptr) {
                return property->m_target->m_target;
            }
        }
    }
    return reinterpret_cast<GF_OBJ_HANDLE*>(-1);
}

void GfObjAcc::setUserData(GfObjUserData kind, unsigned long data) {
    if (m_info != nullptr) {
        m_info->m_userData[kind] = data;
    }
}

void* GfObjAcc::getUserData(GfObjUserData kind) const {
    return m_info != nullptr ? reinterpret_cast<void*>(m_info->m_userData[kind]) : nullptr;
}

int GfObjAcc::getBoneIdx(const char* bone) {
    if (m_obj == nullptr) {
        return -1;
    }
    GfComModel* model = m_obj->getComponent<GfComModel>(gf::GFCOM_SLOT_MODEL);
    if (model == nullptr || model->m_skeleton == nullptr) {
        return -1;
    }
    short index = -1;
    if (bone != nullptr) {
        index = model->m_skeleton->getBoneIndex(bone);
    }
    return index;
}

bool GfObjAcc::getBoneTransform(fw::Transform& transform, const char* bone) {
    return getBoneTransform(transform, getBoneIdx(bone));
}

bool GfObjAcc::getBoneTransform(fw::Transform& transform, int boneIdx) {
    bool ret = false;
    if (boneIdx != -1 && m_obj != nullptr) {
        GfComModel* model = m_obj->getComponent<GfComModel>(gf::GFCOM_SLOT_MODEL);
        if (model != nullptr && model->m_pose != nullptr) {
            const fw::Transform& world = getWorldTransform();
            const anm::QsTransform& bone = model->m_pose->getBoneModelSpace(boneIdx);
            transform.position =
                world.position +
                world.rotation.rotate(mm::Vec3(bone.m_translation.x, bone.m_translation.y, bone.m_translation.z)) *
                    model->m_scale;
            transform.rotation = bone.m_rotation * world.rotation;
            ret = true;
        }
    }
    return ret;
}

unsigned int GfObjAcc::getBdatId() const {
    if (m_obj == nullptr) {
        return 0;
    }
    switch (m_obj->m_type) {
    case 3:
    case 4:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 15:
        return GfObjUtil::getObjSetup(getHandle())->m_bdatId;
    case 1: {
        GfObjSetup* setup = GfObjManager::getObjInfo(getHandle())->m_setup;
        GfObjSetupMap* map =
            setup->getRTTI()->isKindOf(&GfObjSetupMap::m_rtti) ? static_cast<GfObjSetupMap*>(setup) : nullptr;
        return map->pad_6c;
    }
    case 5: {
        GfObjSetup* setup = GfObjManager::getObjInfo(getHandle())->m_setup;
        GfObjSetupEnemy* enemy =
            setup->getRTTI()->isKindOf(&GfObjSetupEnemy::m_rtti) ? static_cast<GfObjSetupEnemy*>(setup) : nullptr;
        return enemy->getEnArrangeID();
    }
    }
    return 0;
}

unsigned int GfObjAcc::getNpcRscId() const { return getBdatId(); }

unsigned int GfObjAcc::getDriverId() const { return getBdatId(); }

unsigned int GfObjAcc::getBladeId() const {
    if (isEnemyBlade()) {
        return GfDataEnemy::getBladeID(getBdatId());
    }
    return getBdatId();
}

bool GfObjAcc::isEnemyBlade() const {
    GfObjSetup* setup = GfObjUtil::getObjSetup(getHandle());
    return setup != nullptr && isEnemyBladeCreateType(setup->m_createType);
}

unsigned int GfObjAcc::getEnArrangeId() const { return getBdatId(); }

unsigned int GfObjAcc::getEnRscId() const {
    if (m_obj == nullptr || m_obj->m_type != 5) {
        return 0;
    }
    GfObjSetup* setup = GfObjManager::getObjInfo(getHandle())->m_setup;
    GfObjSetupEnemy* enemy =
        setup->getRTTI()->isKindOf(&GfObjSetupEnemy::m_rtti) ? static_cast<GfObjSetupEnemy*>(setup) : nullptr;
    return enemy->m_bdatId;
}

// getEnRscId's form, returning the enemy setup's m_enParamId
unsigned int GfObjAcc::getEnParamId() const {
    if (m_obj == nullptr || m_obj->m_type != 5) {
        return 0;
    }
    GfObjSetup* setup = GfObjManager::getObjInfo(getHandle())->m_setup;
    GfObjSetupEnemy* enemy =
        setup->getRTTI()->isKindOf(&GfObjSetupEnemy::m_rtti) ? static_cast<GfObjSetupEnemy*>(setup) : nullptr;
    return enemy->m_enParamId;
}

unsigned int GfObjAcc::getPcWeaponId() const { return getBdatId(); }

bool GfObjAcc::isLoadedWaitOK() const {
    if (m_info != nullptr && m_info->m_subHandle != reinterpret_cast<GF_OBJ_HANDLE*>(-1) &&
        GfObjUtil::isValid(m_info->m_subHandle) && !GfObjUtil::isUpdate(m_info->m_subHandle)) {
        return false;
    }
    if (testFlag(26)) {
        return false;
    }
    if (testFlag(8)) {
        return testFlag(9);
    }
    return true;
}

unsigned int GfObjAcc::getView() const { return m_info != nullptr ? m_info->m_view : 0; }

unsigned int GfObjAcc::getLayer() const { return m_obj != nullptr ? m_obj->m_updateBit : 4; }

bool GfObjAcc::isLayerPause() const { return fw::Framework::isLayerPause(getLayer()); }

void GfObjAcc::setCollisionChar(bool on) {
    if (m_obj != nullptr) {
        if (GfComCollider* collider = m_obj->getComponent<GfComCollider>(gf::GFCOM_SLOT_COLLIDER)) {
            for (unsigned int i = 0; i < collider->m_coliObjects.size(); i++) {
                if (collider->getColiObject(i) != nullptr) {
                    if (on) {
                        collider->getColiObject(i)->setState(static_cast<fw::ColiState>(1));
                    } else {
                        collider->getColiObject(i)->clearState(static_cast<fw::ColiState>(1));
                    }
                }
            }
        }
    }
}

void GfObjAcc::setCollisionGround(bool on) {
    if (m_obj != nullptr) {
        if (GfComCollider* collider = m_obj->getComponent<GfComCollider>(gf::GFCOM_SLOT_COLLIDER)) {
            for (unsigned int i = 0; i < collider->m_coliObjects.size(); i++) {
                if (collider->getColiObject(i) != nullptr) {
                    if (on) {
                        collider->getColiObject(i)->setState(static_cast<fw::ColiState>(0));
                    } else {
                        collider->getColiObject(i)->clearState(static_cast<fw::ColiState>(0));
                    }
                }
            }
        }
    }
}

void GfObjAcc::setExtMeshAlpha(unsigned int mesh, float alpha) {
    if (m_obj != nullptr) {
        if (GfComModel* model = m_obj->getComponent<GfComModel>(gf::GFCOM_SLOT_MODEL)) {
            if (model->m_model != nullptr) {
                if (ml::ScnObjModel* scn = model->m_model->getInterface()) {
                    ml::ScnObjAccResSubMesh acc(scn);
                    if (acc.getExtMax() > 0) {
                        acc.setExtAlpha(mesh, alpha);
                    }
                }
            }
        }
    }
}

int GfObjAcc::getExtMeshMax() const {
    if (m_obj != nullptr) {
        if (GfComModel* model = m_obj->getComponent<GfComModel>(gf::GFCOM_SLOT_MODEL)) {
            if (model->m_model != nullptr) {
                if (ml::ScnObjModel* scn = model->m_model->getInterface()) {
                    ml::ScnObjAccResSubMesh acc(scn);
                    return acc.getExtMax();
                }
            }
        }
    }
    return 0;
}

int GfObjAcc::getExtMeshIdx(const char* name) const {
    if (m_obj != nullptr) {
        if (GfComModel* model = m_obj->getComponent<GfComModel>(gf::GFCOM_SLOT_MODEL)) {
            if (model->m_model != nullptr) {
                if (ml::ScnObjModel* scn = model->m_model->getInterface()) {
                    ml::ScnObjAccResSubMesh acc(scn);
                    return acc.getExtIdx(name);
                }
            }
        }
    }
    return -1;
}

const char* GfObjAcc::getExtMeshName(int mesh) const {
    if (m_obj != nullptr) {
        if (GfComModel* model = m_obj->getComponent<GfComModel>(gf::GFCOM_SLOT_MODEL)) {
            if (model->m_model != nullptr) {
                if (ml::ScnObjModel* scn = model->m_model->getInterface()) {
                    ml::ScnObjAccResSubMesh acc(scn);
                    return acc.getExtName(mesh);
                }
            }
        }
    }
    return "";
}

const char* GfObjAcc::getDebugName() const { return ""; }

bool GfObjAcc::isBattle() const {
    // Switch 2 asks for the battle manager, then reads the character manager unchecked
    if (btl::BattleManager::get() == nullptr) {
        return false;
    }
    btl::BattleCharacter* chr = mm::mtl::PtrSingleton<btl::CharacterManager>::sys()->GetCharacterConst(getHandle());
    if (chr == nullptr) {
        return false;
    }
    btl::CharacterParameter* param = chr->GetCharacterParameter(false);
    return param != nullptr && param->m_hasHateTarget;
}

void GfObjAcc::setupExtraParts() {
    // Proposed names, not the original's: the symbols leave both unnamed (lbl_7100B69E80, lbl_7100B69EB0); the first
    // serves the enemy of RSC row 0x106 (its fourth part is ExtraPartsE, not ExtraPartsD)
    static const char* const s_extraPartsEn106[] = {
        "ExtraPartsA", "ExtraPartsB", "ExtraPartsC", "ExtraPartsE", "ExtraPartsE", "ExtraPartsF",
    };
    static const char* const s_extraParts[] = {
        "ExtraPartsA", "ExtraPartsB", "ExtraPartsC", "ExtraPartsD", "ExtraPartsE", "ExtraPartsF",
    };
    if (m_obj == nullptr) {
        return;
    }
    GfComModel* model = m_obj->getComponent<GfComModel>(gf::GFCOM_SLOT_MODEL);
    if (model == nullptr || model->m_model == nullptr) {
        return;
    }
    ml::ScnObjModel* scn = model->m_model->getInterface();
    if (scn == nullptr) {
        return;
    }
    ml::ScnObjAccResSubMesh subMesh(scn);
    subMesh.getExtMax();
    DataParamAcc param(getType(), getBdatId(), static_cast<GimmickType>(0));
    // Switch 2's RSC table has that enemy at row 0x10D
    const char* const* names = getEnRscId() == 0x10D ? s_extraPartsEn106 : s_extraParts;
    int num = 6;
    if (param.getObjType() == 5) {
        GfBdatRsc* rsc = GfBdatRsc::get();
        if (rsc->getRscEnExtraParts5(getEnRscId()) == 0 && rsc->getRscEnExtraParts6(getEnRscId()) == 0) {
            num = 4;
        } else {
            num = 6;
        }
    }
    for (int i = 0; i < num; i++) {
        int index = subMesh.getExtIdx(names[i]);
        if (index >= 0) {
            if (param.isHideInitExtraParts(i)) {
                subMesh.setExtAlpha(index, 0.0f);
            } else {
                subMesh.setExtAlpha(index, param.isDispInitExtraParts(i) ? 1.0f : 0.0f);
            }
        }
    }
}

void GfObjAcc::setEtcParam(int index, float value) {
    if (m_obj != nullptr) {
        if (GfComModel* model = m_obj->getComponent<GfComModel>(gf::GFCOM_SLOT_MODEL)) {
            if (model->m_model != nullptr) {
                if (ml::ScnObjModel* scn = model->m_model->getInterface()) {
                    ml::ScnObjAccEtcParams params(scn);
                    params.setInitParams(index, value);
                }
            }
        }
    }
}

int GfObjAcc::getEtcParamIndex(const char* name) const {
    if (m_obj != nullptr) {
        if (GfComModel* model = m_obj->getComponent<GfComModel>(gf::GFCOM_SLOT_MODEL)) {
            if (model->m_model != nullptr) {
                if (ml::ScnObjModel* scn = model->m_model->getInterface()) {
                    ml::ScnObjAccEtcParams params(scn);
                    return params.getIndex(name);
                }
            }
        }
    }
    return -1;
}

bool GfObjAcc::isPartyObj() const { return GfObjUtil::testFlag(m_info, 18); }

unsigned int GfObjAcc::getPartyID() const { return GfObjUtil::getPartyID(getHandle()); }

bool GfObjAcc::isCollideModelClip() const {
    if (m_obj != nullptr) {
        if (GfComModel* model = m_obj->getComponent<GfComModel>(gf::GFCOM_SLOT_MODEL)) {
            if (model->m_model != nullptr) {
                if (ml::ScnObjModel* scn = model->m_model->getInterface()) {
                    ml::ScnObjAccResMdlInfo info(scn);
                    return info.isCamCheckResl();
                }
            }
        }
    }
    return false;
}

void GfObjAcc::setEnableCollideModelClip(bool on) {
    if (m_obj != nullptr) {
        if (GfComModel* model = m_obj->getComponent<GfComModel>(gf::GFCOM_SLOT_MODEL)) {
            if (model->m_model != nullptr) {
                if (ml::ScnObjModel* scn = model->m_model->getInterface()) {
                    ml::ScnObjAccResMdlInfo info(scn);
                    info.setCamCheckMode(on);
                }
            }
        }
    }
}

float GfObjAcc::getTargetSearchOffset() const {
    if (m_obj != nullptr) {
        if (m_obj->m_type == 8) {
            gmk::AGmkBase* gmk = gmk::getBindedGmkInst(getHandle());
            if (gmk != nullptr && gmk->getGmkType() == gmk::GmkCamp::TYPE) {
                return static_cast<gmk::GmkCamp*>(gmk)->pad_58;
            }
        } else if (m_obj->m_type == 6) {
            if (getBdatId() == 0xE4D) {
                return 4.0f;
            }
        }
    }
    return 0.0f;
}

}  // namespace gf
