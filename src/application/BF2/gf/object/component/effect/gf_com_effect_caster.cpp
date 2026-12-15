#include "classes/fw/EffectCasterBase.h"
#include "classes/fw/EffectManager.h"
#include "classes/fw/EffectPoint.h"
#include "classes/fw/EffectResData.h"
#include "classes/gf/EffectCaster.h"
#include "classes/gf/GfComEffectCaster.h"
#include "gf/FileStaticVec3.h"
#include "classes/gf/GfComEffect.h"
#include "classes/fw/EffectCasterBase.h"
#include "classes/fw/EffectManager.h"
#include "classes/fw/EffectPoint.h"
#include "classes/fw/Framework.h"
#include "classes/fw/ModelObject.h"
#include "classes/fw/ReferenceFrame.h"
#include "classes/mm/mtl/IAllocator.h"
#include "classes/gf/GfComModel.h"
#include "classes/gf/GfComTransform.h"
#include "classes/gf/GfGameManager.h"
#include "classes/gf/GfObj.h"
#include "classes/gf/GfAssetManager.h"
#include "classes/gf/GfAssetResource.h"
#include "gf/GfObjAcc.h"
#include "gf/MsgFxBuff.h"
#include "classes/gf/GfComEvtAnim.h"
#include "classes/gf/GfExtendPacking.h"
#include "gf/MsgFxWeapon.h"
#include "classes/gf/GfComAsm.h"
#include "gf/GfObjUtil.h"
#include "gf/GfDataWeapon.h"
#include "gf/GfDataBlade.h"
#include "classes/gf/DataParamAcc.h"
#include "classes/fw/EffectPack.h"
#include "effect/SendParam.h"
#include "gf/GfEffectGround.h"
#include "gf/GfEnvProperty.h"
#include "classes/gf/GfComProperty.h"
#include <float.h>
#include <stdlib.h>
#include <string.h>
#include "classes/fw/EffectResData.h"
#include "classes/gf/EffectCaster.h"
#include "classes/gf/GfComEffectCaster.h"
#include "mm/mtl/Delegate.h"
#include "classes/gf/EffectMountSetupEv.h"

// the ASM annotation name registerAsmCallbackEffect registers effects under
const char* ASM_CB_NAME_EFFECT = "asm_effect";

namespace gf {

// Proposed name, not the original's: the symbols leave it unnamed (lbl_7100EABD68). setupCaster sets it (and the
// caster's flag at 0xA0) for the first caster of the party leader; the destructor clears it.
static bool s_leaderCasterSet;

void GfComEffectCaster::procMsgFxForceCancel(fw::MessageObject*, MsgFxForceCancel&) {
    if (m_resData) {
        for (fw::EffectAnnotationData* it = m_resData->m_annotations.begin(); it != m_resData->m_annotations.end();
             ++it) {
            if (it->m_cancelable && it->m_effectHandle) {
                effectEnd(it->m_effectHandle);
                it->m_effectHandle = 0;
            }
        }
    }
}

void GfComEffectCaster::procMsgFxBuff(fw::MessageObject*, MsgFxBuff& msg) {
    GfComAsm* com = m_owner->getComponent<GfComAsm>(gf::GFCOM_SLOT_ANIM);
    if (m_resData != nullptr && com != nullptr) {
        GfObjAcc acc(getObj());
        for (fw::EffectAnnotationData* it = m_resData->m_annotations.begin(); it != m_resData->m_annotations.end();
             ++it) {
            if (it->m_type == 9 && strstr(it->m_stateName.m_str, com->getStateName(AnimLayer(0))) != nullptr) {
                EffectSetUp setup;
                setup.m_name = it->m_effectName.m_str;
                setup.m_attachKind = it->m_attachKind;
                setup.m_scale = m_effectScale * it->m_scale;
                setup.m_managerSpeed = it->m_managerSpeed;
                setup.m_weaponAlpha = it->m_weaponAlpha;
                setup.m_casterObj = msg.m_casterObj;
                setup.m_pos = it->m_position;
                setup.m_rot = it->m_rotation;
                setup.m_worldOffset = it->m_worldOffset;
                setup.m_worldRotation = it->m_worldRotation;
                setup.m_fixedScale = it->m_fixedScale;
                if (it->m_fixedScale == 1) {
                    setup.m_scale = it->m_scale;
                }
                it->m_effectHandle = effectStart(setup, it->m_pointName.m_str);
            }
        }
    }
}

void GfComEffectCaster::procMsgFxWeapon(fw::MessageObject*, MsgFxWeapon& msg) {
    if (m_resData != nullptr) {
        for (fw::EffectAnnotationData* it = m_resData->m_annotations.begin(); it != m_resData->m_annotations.end();
             ++it) {
            if (it->m_type == 2) {
                switch (msg.m_type) {
                case 0: {
                    EffectSetUp setup;
                    setup.m_name = it->m_effectName.m_str;
                    setup.m_attachKind = it->m_attachKind;
                    setup.m_scale = m_effectScale * it->m_scale;
                    setup.m_managerSpeed = it->m_managerSpeed;
                    setup.m_weaponAlpha = it->m_weaponAlpha;
                    setup.m_weaponEffect = 1;
                    setup.m_pos = it->m_position;
                    setup.m_rot = it->m_rotation;
                    setup.m_worldOffset = it->m_worldOffset;
                    setup.m_worldRotation = it->m_worldRotation;
                    setup.m_fixedScale = it->m_fixedScale;
                    if (it->m_fixedScale == 1) {
                        setup.m_scale = it->m_scale;
                    }
                    it->m_effectHandle = effectStart(setup, it->m_pointName.m_str);
                    break;
                }
                case 1:
                    effectEnd(it->m_effectHandle);
                    break;
                }
            }
        }
    }
}

GfComEffectCaster::GfComEffectCaster()
    : m_waterDepthLimit(FLT_MIN), m_chestHeight(FLT_MIN), pad_30(0), pad_38(0), m_resData(nullptr), pad_48(nullptr),
      m_caster(nullptr), m_pPoint(nullptr), pad_117ac(0), pad_117c4(0), m_running(false) {
    pad_116e0 = mm::Mat44(mm::Mat44::identity);
    pad_11720 = mm::Mat44(mm::Mat44::identity);
    pad_18 = 0.0f;
    pad_1c = -1.0f;
    pad_20 = -1.0f;
    pad_11760 = "cmn_001_020";
    pad_11774 = "cmn_001_000";
    m_motionFrame = 0.0f;
    pad_117b4 = 1;
    m_viewnum = 0;
    m_tailId = -1;
    pad_14 = false;
}

GfComEffectCaster::~GfComEffectCaster() {
    s_leaderCasterSet = false;
    cleanup();
}

void GfComEffectCaster::cleanup() {
    for (EventEfHandleTbl* it = m_eventEfHandles.begin(); it != m_eventEfHandles.end(); ++it) {
        if (it->m_frame) {
            it->m_frame->release();
            it->m_frame = nullptr;
        }
    }
    m_eventEfHandles.clear();
    for (Param* it = m_params.begin(); it != m_params.end(); ++it) {
        if (it->m_id) {
            mm::mtl::PtrSingleton<fw::EffectManager>::sys()->remove(it->m_id);
        }
        if (it->m_onBoneFrame && m_pPoint) {
            m_pPoint->m_releaseFrame(it->m_pointName.m_str);
        }
    }
    m_params.clear();
    if (pad_48) {
        pad_48->release();
        pad_48 = nullptr;
    }
    for (unsigned int i = 0; i < m_packs.size(); ++i) {
        if (m_packs[i].m_pack) {
            m_packs[i].m_pack->release();
            m_packs[i].m_pack = nullptr;
        }
    }
    m_packs.clear();
    if (EffectCaster* caster = m_caster) {
        if (caster->m_pPoint) {
            caster->m_pPoint->release();
            caster->m_pPoint = nullptr;
        }
        caster->m_isDead = true;
        m_caster = nullptr;
    }
    if (m_pPoint) {
        m_pPoint->release();
        m_pPoint = nullptr;
    }
}

void GfComEffectCaster::setup(const SetupInfo& info) {
    pad_48 = nullptr;
    m_viewnum = info.m_viewnum;
    m_layer = info.m_layer;
    pad_117ac = info.m_kind;
    GfAssetResource* efb = GfObjUtil::getResourceEfb(getObj()->m_handle);
    pad_48 = efb ? fw::EffectPack::createFromMemory(efb->getAssetData(), efb->getAssetSize(), efb->getAssetName(), false)
                 : nullptr;
    m_effectScale = info.m_effectScale;
    mm::mtl::FixedVector<const char*, 128> names;
    GfAssetManager::getFileNameByExt(names, info.m_asset, ".wiefb");
    for (const char*& name : names) {
        if (GfAssetResource* resource = GfAssetManager::getResource(info.m_asset, name)) {
            unsigned int id = 0;
            if (const char* number = strchr(resource->getAssetName(), '_')) {
                char digits[4] = {};
                digits[0] = number[1];
                digits[1] = number[2];
                digits[2] = '\0';
                id = atoi(digits);
            }
            PackEntry entry;
            entry.m_pack = fw::EffectPack::createFromMemory(resource->getAssetData(), resource->getAssetSize(),
                                                            resource->getAssetName(), false);
            entry.m_id = id;
            m_packs.push_back(entry);
        }
    }
    setupEfp(info);
    if (m_caster == nullptr) {
        setupCaster(m_pPoint);
    }
    setupEfTail(1);
    if (GfComAsm* asmCom = m_owner->getComponent<GfComAsm>(gf::GFCOM_SLOT_ANIM)) {
        asmCom->m_callbacks[3].name = ASM_CB_NAME_EFFECT;
        asmCom->m_callbacks[3].delegate.set(this, &GfComEffectCaster::asmCallback);
    } else if (GfComEvtAnim* evtAnim = m_owner->getComponent<GfComEvtAnim>(gf::GFCOM_SLOT_ANIM)) {
        evtAnim->m_asm.m_callbacks[3].name = ASM_CB_NAME_EFFECT;
        evtAnim->m_asm.m_callbacks[3].delegate.set(this, &GfComEffectCaster::evtAnimCallback);
    }
    GfExtendResource* extend = GfAssetManager::getExtentResource(info.m_asset, 0);
    if (extend && extend->getRTTI()->isKindOf(&GfExtendPacking::m_rtti)) {
        GfExtendPacking* packing = static_cast<GfExtendPacking*>(extend);
        if (packing->m_pEffectResData) {
            m_resData = packing->m_pEffectResData;
            GfObjAcc acc(getObj());
            for (fw::EffectAnnotationData* it = packing->m_pEffectResData->m_annotations.begin();
                 it != packing->m_pEffectResData->m_annotations.end(); ++it) {
                if (it->m_type == 0) {
                    EffectSetUp setup;
                    setup.m_name = it->m_effectName.m_str;
                    if (it->m_attachKind == 1) {
                        setup.m_caster = m_caster;
                    } else {
                        setup.m_caster = nullptr;
                    }
                    setup.m_scale = m_effectScale * it->m_scale;
                    setup.m_managerSpeed = it->m_managerSpeed;
                    setup.m_weaponAlpha = it->m_weaponAlpha;
                    setup.m_pos = it->m_position;
                    setup.m_rot = it->m_rotation;
                    setup.m_worldOffset = it->m_worldOffset;
                    setup.m_worldRotation = it->m_worldRotation;
                    setup.m_fixedScale = it->m_fixedScale;
                    if (it->m_fixedScale == 1) {
                        setup.m_scale = it->m_scale;
                    }
                    effectStart(setup, it->m_pointName.m_str);
                }
            }
        }
    }
}

void GfComEffectCaster::setupEfp(const SetupInfo& info) {
    GfObjAcc acc(getObj());
    fw::UpdatableObject* owner = m_owner;
    GfAssetResource* resource;
    switch (pad_117ac) {
    case 0:
    case 1:
        resource = GfAssetManager::getResource(info.m_asset, static_cast<GfFileIdx>(61), static_cast<GfAssetType>(0));
        break;
    case 3:
    case 5:
        resource = GfAssetManager::getResource(info.m_asset, static_cast<GfFileIdx>(3), static_cast<GfAssetType>(0));
        break;
    case 4:
    case 8:
        resource = GfAssetManager::getResource(info.m_asset, static_cast<GfFileIdx>(2), static_cast<GfAssetType>(0));
        break;
    case 2:
    case 6:
    case 7:
        resource = GfAssetManager::getResource(info.m_asset, static_cast<GfFileIdx>(9), static_cast<GfAssetType>(0));
        break;
    default:
        return;
    }
    if (resource) {
        fw::EfpInitData init;
        init.pad_0 = info.m_layer;
        init.scale = 1.0f;
        if (GfComModel* model = owner->getComponent<GfComModel>(gf::GFCOM_SLOT_MODEL)) {
            init.createFrame.set(model, &GfComModel::createBoneReferenceFrame);
            init.releaseFrame.set(model, &GfComModel::destroyBoneReferenceFrame);
            init.model = model->m_model;
        }
        init.allocator = fw::Framework::getAllocator();
        init.data = resource->getAssetData();
        init.size = resource->getAssetSize();
        m_pPoint = new (init.allocator, 16, MM_NEW_FILE, MM_NEW_LINE_SW1(606)) fw::EffectPoint(init);
        if (m_pPoint) {
            m_pPoint->addRef();
        }
    }
}

void GfComEffectCaster::setupEfTail(unsigned int id) {
    if (pad_117ac != 0) {
        if (m_tailId != id) {
            mm::mtl::FixedVector<const char*, 128> names;
            GF_ASSET_HANDLE* asset = GfObjUtil::getAssetHandle(getObj()->m_handle);
            if (GfAssetManager::getFileNameByExt(names, asset, ".wiswt")) {
                if (GfAssetResource* resource = GfAssetManager::getResource(asset, names[0])) {
                    EffectCaster* caster = m_caster;
                    void* data = resource->getAssetData();
                    unsigned int size = resource->getAssetSize();
                    caster->pad_20 = data;
                    caster->pad_28 = size;
                    m_tailId = id;
                }
            }
        }
    } else if (m_caster && m_tailId != id) {
        mm::mtl::FixedVector<const char*, 128> names;
        GF_ASSET_HANDLE* asset = GfObjUtil::getAssetHandle(getObj()->m_handle);
        GfAssetManager::getFileNameByExt(names, asset, ".wiswt");
        for (const char* name : names) {
            if (GfAssetResource* resource = GfAssetManager::getResource(asset, name)) {
                if (const char* number = strchr(resource->getAssetName(), '_')) {
                    char digits[4] = {};
                    digits[0] = number[1];
                    digits[1] = number[2];
                    digits[2] = '\0';
                    if (atoi(digits) == id) {
                        EffectCaster* caster = m_caster;
                        void* data = resource->getAssetData();
                        unsigned int size = resource->getAssetSize();
                        caster->pad_20 = data;
                        caster->pad_28 = size;
                        m_tailId = id;
                        return;
                    }
                }
            }
        }
    }
}

void GfComEffectCaster::setupCaster(const fw::EffectPoint* point) {
    GfComTransform* transform = m_owner->getComponent<GfComTransform>(gf::GFCOM_SLOT_TRANSFORM);
    const mm::mtl::IntrusivePtr<fw::ReferenceFrame>& frame = transform->getFrame();
    m_caster = new (fw::Framework::getAllocator(), 16, MM_NEW_FILE, MM_NEW_LINE_SW1(669)) EffectCaster(point, m_layer);
    if (m_caster) {
        m_caster->pad_8 = frame;
        m_caster->m_pOwner = this;
        if (!s_leaderCasterSet && getObj()->m_handle == GfGameManager::getPartyLeader()) {
            s_leaderCasterSet = true;
            m_caster->m_isLeader = true;
        }
        if (GfComModel* model = m_owner->getComponent<GfComModel>(gf::GFCOM_SLOT_MODEL)) {
            if (model->m_model) {
                EffectCaster* caster = m_caster;
                caster->m_pModel = model->m_model->getInterface();
            }
        }
    }
}

// the names of the parameters are not the original's
void GfComEffectCaster::changeLayer(unsigned int prevLayer, unsigned int layer) {
    if (prevLayer != layer) {
        m_layer = layer;
        if (m_caster) {
            m_caster->changeLayer(prevLayer, layer);
        }
    }
}

void GfComEffectCaster::asmCallback(GfComAsm*, const CallBackCache& cache) { callbackImpl(cache); }

void GfComEffectCaster::evtAnimCallback(GfComEvtAnim*, const CallBackCache& cache) { callbackImpl(cache); }

fw::EffectPoint* GfComEffectCaster::getEffectPoint() { return m_pPoint; }

void GfComEffectCaster::registerAsmCallbackEffect(GF_OBJ_HANDLE*, anm::ResASM* asmRes, fw::EffectResData* resData) {
    if (asmRes && resData) {
        resData->registerAsmAnnotation(asmRes, 3, ASM_CB_NAME_EFFECT);
    }
}

// 1.0.0's GfComEffectCaster::effectEnd(unsigned int) (0x71005076BC, the same loop without the zero check); 3.0.1
// inlines every call
inline void GfComEffectCaster::effectEnd(unsigned int handle) {
    if (handle == 0) {
        return;
    }
    for (Param& param : m_params) {
        if (param.m_id == handle && param.m_id != 0) {
            mm::mtl::PtrSingleton<fw::EffectManager>::sys()->dead(handle);
            param.pad_ba = true;
            return;
        }
    }
}

void GfComEffectCaster::updateParam(GfComEffectCaster* caster, Param* param, float rate, bool) {
    effect::SendParam sendParam;
    calcMtxAndScale(caster, param, rate, false, sendParam);
    switch (calcFollowAnnotetionTag(param, sendParam)) {
    case 0:
        mm::mtl::PtrSingleton<fw::EffectManager>::sys()->setParam(param->m_id, &sendParam);
        break;
    case 1:
        sendParam.m_flagB = false;
        mm::mtl::PtrSingleton<fw::EffectManager>::sys()->setParam(param->m_id, &sendParam);
        break;
    case 2:
        // kills the running effect, once
        if (!param->pad_ba) {
            effectEnd(param->m_id);
        }
        break;
    }
}

bool GfComEffectCaster::getEfpMatrix(const char* name, mm::Mat44& mtx) {
    if (m_caster) {
        if (m_caster->m_pPoint == nullptr) {
            return false;
        }
        int index = m_caster->m_pPoint->getPointIndex(name);
        if (index != -1) {
            mtx.mulSafe(m_caster->m_pPoint->getPointTransform(index), m_caster->m_mtx);
            return true;
        }
    }
    return false;
}

int GfComEffectCaster::calcFollowAnnotetionTag(Param* param, effect::SendParam& sendParam) {
    int result;
    switch (param->m_followKind) {
    case 0:
        return 0;
    default:
        return GfEffectGround::isOnWaterSurface(this) ? 2 : 0;
    case 4:
        GfEffectGround::calcSwimEffectParam(this, false, false, sendParam);
        return 0;
    case 7:
    case 8:
    case 9:
    case 13:
        result = GfEffectGround::calcSwimEffectParam(this, false, false, sendParam);
        break;
    case 10:
    case 11:
        result = GfEffectGround::calcSwimEffectParam(this, false, true, sendParam);
        break;
    case 12:
        result = GfEffectGround::calcSwimEffectParam(this, true, false, sendParam);
        break;
    case 14: {
        GfEnvProperty* env = m_owner->findComponent<GfComProperty>(gf::GFCOM_SLOT_PROPERTY)->m_env.get();
        // the flags are read before the null check (the original loads them first)
        if (!(env->m_flags & 2) || env == nullptr) {
            return 0;
        }
        GfObjAcc acc(getObj());
        return acc.getWorldTransform().position.y - env->m_grounds[0].m_position.y > 3.0f ? 0 : 2;
    }
    }
    return static_cast<unsigned int>(result) < 3 ? result : 0;
}

GfComEffectCaster::Param* GfComEffectCaster::findEffectCasterParam(unsigned int id) {
    for (Param* it = m_params.begin(); it != m_params.end(); ++it) {
        if (it->m_id == id) {
            return it;
        }
    }
    return nullptr;
}

fw::EffectPack* GfComEffectCaster::getWeaponEffectPack(const char* name) {
    if (strncmp(name, "cmn", 3) != 0) {
        unsigned int type;
        {
            DataParamAcc acc(getObj()->m_handle);
            type = GfDataWeapon::getEffWeaponType(GfDataBlade::fn_71002A50B0(acc, -1));
        }
        fw::EffectPack* found = nullptr;
        for (unsigned int i = 0; i < m_packs.size(); ++i) {
            if (m_packs.at(i)->m_id == type || GfGameManager::isGameTypeIra()) {
                if (m_packs[i].m_pack && m_packs[i].m_pack->searchEfb(name)) {
                    found = m_packs[i].m_pack;
                    break;
                }
            }
        }
        if (found) {
            return found;
        }
        fw::EffectPack* pack = pad_48;
        if (pad_117ac == 3 || pad_117ac == 4) {
            GF_OBJ_HANDLE* parent = GfObjUtil::getParentHandle(getObj()->m_handle);
            if (parent != reinterpret_cast<GF_OBJ_HANDLE*>(-1)) {
                GfObjUtil::getAssetHandle(parent);
                GfAssetResource* resource = GfObjUtil::getResourceEfb(getObj()->m_handle);
                if (resource) {
                    pack = fw::EffectPack::createFromMemory(resource->getAssetData(), resource->getAssetSize(),
                                                            resource->getAssetName(), false);
                } else {
                    pack = nullptr;
                }
            }
        }
        return pack;
    }
    return nullptr;
}

// the names of the parameters are not the original's
const char* GfComEffectCaster::getEfpData(const char* name, mm::Mat44& mtx) {
    if (m_caster && m_caster->m_pPoint) {
        const char* parent = m_caster->m_pPoint->getParentName(name);
        mtx = m_caster->m_pPoint->getOffset(name);
        return parent;
    }
    return nullptr;
}

void GfComEffectCaster::createFromFileName(const mm::Mat44& mtx, const char* fileName) const {
    effect::SendParam param;
    param.m_mtx = mtx;
    unsigned int handle = mm::mtl::PtrSingleton<fw::EffectManager>::sys()->create(fileName, nullptr, &param, true);
    if (m_viewnum) {
        mm::mtl::PtrSingleton<fw::EffectManager>::sys()->setViewnum(handle, m_viewnum);
    }
}

void GfComEffectCaster::addMountEffectEv(const EffectMountSetupEv& setup) {
    if (setup.m_id == 0) {
        return;
    }
    EventEfHandleTbl handle;
    handle.m_boneName = setup.m_boneName;
    handle.m_id = setup.m_id;
    handle.m_frame = nullptr;
    handle.m_offset = setup.m_pos;
    handle.m_onBoneFrame = setup.m_onBoneFrame;
    handle.m_worldOffset = setup.m_worldOffset;
    handle.m_posOnly2 = setup.m_posOnly2;
    if (handle.m_onBoneFrame) {
        if (m_pPoint) {
            handle.m_frame = m_pPoint->m_createFrame(handle.m_boneName.m_str);
        } else if (GfComModel* model = m_owner->getComponent<GfComModel>(gf::GFCOM_SLOT_MODEL)) {
            handle.m_frame = model->createBoneReferenceFrame(handle.m_boneName.m_str);
        }
    }
    m_eventEfHandles.push_back(handle);
}

bool GfComEffectCaster::removeMountEffectEv(unsigned int id) {
    for (EventEfHandleTbl& handle : m_eventEfHandles) {
        if (handle.m_id == id) {
            if (handle.m_onBoneFrame) {
                if (m_pPoint) {
                    m_pPoint->m_releaseFrame(handle.m_boneName.m_str);
                } else if (GfComModel* model = m_owner->getComponent<GfComModel>(gf::GFCOM_SLOT_MODEL)) {
                    model->destroyBoneReferenceFrame(handle.m_boneName.m_str);
                }
            }
            m_eventEfHandles.erase(&handle);
            return true;
        }
    }
    return false;
}

// moves each event-mounted effect to its bone (the mounted frame, else the effect point's bone on the caster's
// matrix) plus its offset (turned by the matrix unless m_worldOffset is set), and drops the entries whose effect is gone
// (handing the bone's frame back as removeMountEffectEv does). Switch 2 reads nothing from the update info.
void GfComEffectCaster::applyEvent(const fw::UpdateInfo&) {
    for (EventEfHandleTbl* it = m_eventEfHandles.begin(); it != m_eventEfHandles.end();) {
        if (m_caster) {
            effect::SendParam sendParam;
            mm::Mat44 mtx = m_caster->m_mtx;
            mm::Vec3 pos = it->m_offset;
            if (it->m_boneName.length() > 0) {
                if (it->m_onBoneFrame == true && it->m_frame) {
                    it->m_frame->syncWorldMatrix();
                    mtx = it->m_frame->m_worldMatrix;
                } else if (fw::EffectPoint* point = m_caster->m_pPoint) {
                    int index = point->getPointIndex(it->m_boneName.m_str);
                    mtx.mul(m_caster->m_pPoint->getPointTransform(index), m_caster->m_mtx);
                }
            }
            sendParam.m_mtx = mtx;
            if (!it->m_worldOffset) {
                float x = pos.x * mtx.m[0][0] + pos.y * mtx.m[1][0] + pos.z * mtx.m[2][0] + 0.0f;
                float y = pos.x * mtx.m[0][1] + pos.y * mtx.m[1][1] + pos.z * mtx.m[2][1] + 0.0f;
                float z = pos.x * mtx.m[0][2] + pos.y * mtx.m[1][2] + pos.z * mtx.m[2][2] + 0.0f;
                pos = mm::Vec3(x, y, z);
            }
            sendParam.m_mtx.addTrans(pos);
            if (it->m_posOnly2 == true) {
                mm::mtl::PtrSingleton<fw::EffectManager>::sys()->setParamPosOnly2(it->m_id, &sendParam);
            } else {
                mm::mtl::PtrSingleton<fw::EffectManager>::sys()->setParamPosOnly(it->m_id, &sendParam);
            }
        }
        if (mm::mtl::PtrSingleton<fw::EffectManager>::sys()->isExist(it->m_id)) {
            ++it;
            continue;
        }
        if (it->m_onBoneFrame == true) {
            if (m_pPoint) {
                m_pPoint->m_releaseFrame(it->m_boneName.m_str);
            } else if (GfComModel* model = m_owner->getComponent<GfComModel>(gf::GFCOM_SLOT_MODEL)) {
                model->destroyBoneReferenceFrame(it->m_boneName.m_str);
            }
        }
        it = m_eventEfHandles.erase(it);
    }
}

void EffectCaster::postUpdate(const fw::UpdateInfo& info) {
    if (m_pOwner != nullptr) {
        m_pOwner->apply(info);
        m_pOwner->applyEvent(info);
        if (m_pOwner != nullptr) {
            setMotionFrame(m_pOwner->m_motionFrame);
            setStateName(m_pOwner->m_stateName.m_str);
        }
    }
    if (m_isLeader) {
        fw::EffectManager::sys()->m_leaderMtx = m_mtx;
    }
}

void GfComEffectCaster::setCaster(unsigned int handle) {
    mm::mtl::PtrSingleton<fw::EffectManager>::sys()->setParam(handle, m_caster, 1.0f);
}

bool GfComEffectCaster::setSpeed(unsigned int id, float speed) {
    if (Param* param = findEffectCasterParam(id)) {
        param->m_speed = speed;
        return true;
    }
    return false;
}

bool GfComEffectCaster::startTimer(unsigned int id) {
    if (Param* param = findEffectCasterParam(id)) {
        param->m_timer = 0.0f;
        return true;
    }
    return false;
}

bool GfComEffectCaster::getEffectPack(mm::mtl::FixedVector<fw::EffectPack*, 8>& packs) {
    packs.clear();
    if (pad_48) {
        packs.push_back(pad_48);
    }
    if (GfGameManager::isGameTypeIra()) {
        for (PackEntry& entry : m_packs) {
            packs.push_back(entry.m_pack);
        }
    }
    return !packs.empty();
}

bool GfComEffectCaster::getWeaponEffectPack(mm::mtl::FixedVector<fw::EffectPack*, 8>& packs, int id, int) {
    packs.clear();
    for (PackEntry& entry : m_packs) {
        if (entry.m_id == id) {
            packs.push_back(entry.m_pack);
        }
    }
    return !packs.empty();
}

void GfComEffectCaster::applyEffpointByMatrix(const mm::Mat44& mtx) {
    if (m_caster) {
        m_caster->flushDirectMatrix(mtx);
    }
}

void GfComEffectCaster::fn_71005885C0() {
    for (Param* it = m_params.begin(); it != m_params.end(); ++it) {
        mm::mtl::PtrSingleton<fw::EffectManager>::sys()->remove(it->m_id);
    }
}

void EffectCaster::flushDirectMatrix(const mm::Mat44& mtx) {
    m_mtx = mtx;
    mm::Mat44 pointMtx(mtx);
    setEfpMat(pointMtx, "root", 0);
    if (m_pPoint != nullptr) {
        int index = 1;
        for (int i = 0; i < m_pPoint->getPointCount(); i++) {
            const char* name = m_pPoint->getPointName(i);
            pointMtx.mulSafe(m_pPoint->getPointTransform(i), mtx);
            setEfpMat(pointMtx, name, index);
            m_pPoint->setDirty(i, true);
            index++;
        }
    }
}

void EffectCaster::update(const fw::UpdateInfo&) {
    if (pad_8.get() != nullptr) {
        pad_8.get()->syncWorldMatrix();
        m_mtx = pad_8->m_worldMatrix;
        mm::Mat44 pointMtx(m_mtx);
        setScl(1.0f);
        setEfpMat(m_mtx, "root", 0);
        if (m_pPoint != nullptr) {
            int index = 1;
            for (int i = 0; i < m_pPoint->getPointCount(); i++) {
                const char* name = m_pPoint->getPointName(i);
                if (m_pPoint->isDirty(i)) {
                    pointMtx.mulSafe(m_pPoint->getPointTransform(i), m_mtx);
                    setEfpMat(pointMtx, name, index);
                    m_pPoint->setDirty(i, false);
                    index++;
                }
            }
        }
    }
}

}  // namespace gf

// effectStart's m_params.push_back and apply's m_params.erase (out of line in the original, their callers are
// not written yet)
template void mm::mtl::FixedVector<gf::GfComEffectCaster::Param, 256>::push_back(const gf::GfComEffectCaster::Param&);
template mm::mtl::FixedVector<gf::GfComEffectCaster::Param, 256>::iterator
mm::mtl::FixedVector<gf::GfComEffectCaster::Param, 256>::erase(iterator);

template void mm::mtl::Delegate<void(gf::GfComAsm*, const gf::CallBackCache&)>::memberFuncInvoker<gf::GfComEffectCaster>(const mm::mtl::Delegate<void(gf::GfComAsm*, const gf::CallBackCache&)>*, gf::GfComAsm*, const gf::CallBackCache&);

template void mm::mtl::Delegate<void(gf::GfComEvtAnim*, const gf::CallBackCache&)>::memberFuncInvoker<gf::GfComEffectCaster>(const mm::mtl::Delegate<void(gf::GfComEvtAnim*, const gf::CallBackCache&)>*, gf::GfComEvtAnim*, const gf::CallBackCache&);

namespace gf {

mm::mtl::RTTI GfComEffectCaster::m_rtti("GfComEffectCaster", &GfComEffect::m_rtti, nullptr);

}  // namespace gf
