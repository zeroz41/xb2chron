#include "classes/effect/SystemManager.h"
#include "classes/fw/EffectManager.h"
#include "effect/SendParam.h"
#include "classes/fw/EffectCasterSend.h"
#include "classes/effect/SystemManager.h"
#include "classes/fw/EffectManager.h"
#include "classes/fw/EffectCasterBase.h"
#include "classes/fw/EffectPoint.h"
#include "classes/ml/DrMdoMat.h"
#include "classes/ml/DrMdlObj.h"
#include "classes/ml/ScnObjModelDrSys.h"
#include "classes/ml/DrMdoGrpObj.h"
#include "classes/ml/DrMan.h"
#include "ml/DrCreator.h"
#include "classes/fw/Framework.h"
#include "classes/fw/EffectPack.h"
#include "mtl/MemManager.h"
#include "ml/DrLightMan.h"
#include "classes/ml/DrLightObjPnt.h"
#include "classes/ml/DrLightObjSpt.h"
#include "ml/ScnObjAccVolumeFade.h"
#include "classes/fw/AssetManager.h"
#include "classes/fw/EffectData.h"
#include "classes/mm/mtl/IAllocator.h"
#include "ptlib/ParticleSystem.h"
#include "ml/DevFileParamTh.h"
#include "classes/ml/DevFileTh.h"
#include <string.h>
#include "classes/mm/mtl/PtrSingleton.h"
#include "grlib/CGLibTexture.h"
#include "grlib/CGLibTextureBuffer.h"
#include "classes/fw/RenderResource.h"
#include "classes/ml/WorkCpu.h"
#include "classes/ml/Scn.h"
#include "classes/ml/ScnRenderDrSys.h"
#include "classes/fw/EffectLodManager.h"
#include "classes/anm/ThreadPool.h"
#include "anm/JobQueue.h"
#include "classes/ml/DevGraph.h"
#include "ml/ScnObjAccResMdlInfo.h"
#include "gf/FileStaticVec3.h"   // Switch 2: these units construct its two constants

namespace fw {

EffectCasterSend::EffectCasterSend(mm::mtl::IAllocator* allocator) : m_caster(nullptr), m_mdl(nullptr) {
    m_values.m_state.m_flags |= 1;
    m_allocator = allocator;
}

// the original's new names effect_caster_impl.h: the EffectCasterSend members come from that header
EffectCasterSend* EffectCasterSend::create(EffectCasterBase* caster, mm::mtl::IAllocator* allocator,
                                           unsigned int count) {
#line 196 "D:/Monolithsoft/BF2/prog/application/BF2\\framework/effect/effect_caster_impl.h"
    EffectCasterSend* send = new (allocator, 16, MM_NEW_FILE, MM_NEW_LINE) EffectCasterSend(allocator);
#line 32 "D:/Monolithsoft/BF2/prog/application/BF2/framework/effect/effect_manager.cpp"
    if (send) {
        send->m_caster = caster;
        MtxAndName entry;
        for (int i = 0; i < 3; i++) {
            fn_710016A780(send->m_values.m_buf[0][i], count, entry);
        }
        MtxAndName entry2;
        for (int i = 0; i < 3; i++) {
            fn_710016A780(send->m_values.m_buf[1][i], count, entry2);
        }
    }
    return send;
}

void EffectCasterSend::fn_710016A780(ml::threadval<SendValue>::VALUE& value, unsigned int count,
                                     const MtxAndName& entry) {
    value.m_value.m_mtxAndNames.reserve(count);
    for (unsigned int n = count; n != 0; n--) {
        value.m_value.m_mtxAndNames.push_back(entry);
    }
}

EffectCasterSend::~EffectCasterSend() {}

void EffectCasterSend::sendData(mm::Mat44& mtx, const char* name, int index) {
    if (m_caster != nullptr && effect::SystemManager::getPtr() != nullptr) {
        MtxAndName* entries = &m_values.m_cpu->m_value.m_mtxAndNames[0];
        entries[index].m_mtx = mtx;
        if (name != nullptr) {
            strcpy(entries[index].m_name, name);
        } else {
            strcpy(entries[index].m_name, "root");
        }
        entries[index].m_hash = AssetManager::getHash(entries[index].m_name);
    }
}

void EffectCasterSend::sendDataStateName(const char* name) {
    if (m_caster != nullptr && effect::SystemManager::getPtr() != nullptr) {
        m_values.m_cpu->m_value.m_stateName = name;
    }
}

const char* EffectCasterSend::getStateName() {
    return m_values.m_render->m_value.m_stateName.m_str;
}

void* EffectCasterSend::getBindData(unsigned int& size) {
    if (m_caster == nullptr) {
        return nullptr;
    }
    void* data = m_caster->pad_20;
    size = m_caster->pad_28;
    return data;
}

float EffectCasterSend::getMdlFrame() {
    return m_values.m_render->m_value.m_frame;
}

float EffectCasterSend::getMdlScl() {
    return m_values.m_render->m_value.m_scl;
}

bool EffectCasterSend::getMdlMat(mm::Mat44& mtx) {
    if (effect::SystemManager::getPtr() == nullptr) {
        return true;
    }
    effect::SystemManager::getPtr();  // SW2 fetches the system again and reads nothing of it (the call stays)
    unsigned int hash = AssetManager::getHash("root");
    for (unsigned int i = 0; i < m_values.m_render->m_value.m_mtxAndNames.size(); i++) {
        const MtxAndName* entry = m_values.m_render->m_value.m_mtxAndNames.begin() + i;
        if (hash == entry->m_hash && strcmp(entry->m_name, "root") == 0) {
            mtx = entry->m_mtx;
            return true;
        }
    }
    return false;
}

bool EffectCasterSend::getEfpMat(mm::Mat44& mtx, const char* name) {
    if (effect::SystemManager::getPtr() != nullptr && name != nullptr) {
        effect::SystemManager::getPtr();  // as in getMdlMat
        unsigned int hash = AssetManager::getHash(name);
        for (unsigned int i = 0; i < m_values.m_render->m_value.m_mtxAndNames.size(); i++) {
            const MtxAndName* entry = m_values.m_render->m_value.m_mtxAndNames.begin() + i;
            if (hash == entry->m_hash && strcmp(entry->m_name, name) == 0) {
                mtx = entry->m_mtx;
                return true;
            }
        }
    }
    getMdlMat(mtx);
    return false;
}

void* EffectCasterSend::getMdl() {
    m_mdl = static_cast<ml::ScnObjModelDrSys*>(m_caster->m_pModel)->m_pMdlObj;
    return m_mdl;
}

// a counted object the destructor lets go of: released, the pointer cleared
template <typename T>
static inline void releaseObject(T*& object) {
    if (object != nullptr) {
        object->release();
        object = nullptr;
    }
}

const char* EffectUpdateJob::_TYPE_NAME = "EffectUpdateJob";

unsigned int EffectManager::fn_710016BA70(EffectManager* manager, void*) {
    const ml::IDrDrawWorkInfo* info = manager->m_updateJobInfo;
    if (info != nullptr && effect::SystemManager::getPtr() != nullptr) {
        effect::SystemManager::getPtr()->apply(reinterpret_cast<const ptlib::DrDrawWorkInfoEF*>(info));
    }
    return 0;
}

void EffectUpdateJob::fn_710016BAC0(anm::Job& job) {
    EffectUpdateJob& updateJob = static_cast<EffectUpdateJob&>(job);
    // the sends walked by pointer next to the count (an indexed loop compares the count in 64 bits)
    EffectCasterSend** sends = updateJob.m_sends;
    for (unsigned int i = 0; i < updateJob.m_count; ++sends, ++i) {
        EffectCasterSend* send = *sends;
        if (send != nullptr && send->m_caster != nullptr && !send->m_caster->m_isDead) {
            const UpdateInfo& info = *updateJob.m_info;
            if (send->m_point != nullptr) {
                send->m_point->update(info);
            }
            if (send->m_caster != nullptr) {
                send->m_caster->update(info);
            }
            if (send->m_point != nullptr) {
                for (int j = 0; j < send->m_point->getPointCount(); ++j) {
                    send->m_point->setDirty(j, true);
                }
            }
        }
    }
}

void EffectUpdateJob::fn_710016BBC0(anm::Job& job) {
    EffectUpdateJob& updateJob = static_cast<EffectUpdateJob&>(job);
    // the sends walked by pointer next to the count (an indexed loop compares the count in 64 bits)
    EffectCasterSend** sends = updateJob.m_sends;
    for (unsigned int i = 0; i < updateJob.m_count; ++i, ++sends) {
        EffectCasterSend* send = *sends;
        if (send != nullptr && send->m_caster != nullptr && !send->m_caster->m_isDead) {
            send->m_caster->postUpdate(*updateJob.m_info);
        }
    }
}

EffectManager::~EffectManager() {
    m_updateJobInfo = nullptr;
    if (m_updateJobRunning == 1) {
        ml::WorkCpu::sync(m_updateJobGroup, static_cast<ml::WKCPU_SYNC>(0));
        m_updateJobRunning = 0;
    }
    ml::WorkCpu::releaseGroupHandle(m_updateJobGroup);
    m_updateJobRunning = 0;
    m_updateJobGroup = -1;

    for (unsigned long i = 0; i < m_textureBuffers.size(); ++i) {
        delete m_textureBuffers[i];
    }
    m_textureBuffers.clear();
    for (unsigned int i = 0; i < m_commonPacks.size(); ++i) {
        releaseObject(m_commonPacks[i].m_pack);
        releaseObject(m_commonPacks[i].m_resource);
    }
    m_commonPacks.clear();
    for (unsigned int i = 0; i < m_kizunaLinkResources.size(); ++i) {
        releaseObject(m_kizunaLinkResources[i].m_object);
        releaseObject(m_kizunaLinkResources[i].m_resource);
    }
    m_kizunaLinkResources.clear();
    for (unsigned int i = 0; i < m_rimBloomResources.size(); ++i) {
        releaseObject(m_rimBloomResources[i].m_object);
        releaseObject(m_rimBloomResources[i].m_resource);
    }
    m_rimBloomResources.clear();
    for (unsigned int i = 0; i < m_volumeFadeResources.size(); ++i) {
        releaseObject(m_volumeFadeResources[i].m_object);
        releaseObject(m_volumeFadeResources[i].m_resource);
    }
    m_volumeFadeResources.clear();
    for (unsigned int i = 0; i < m_vtxParticleResources.size(); ++i) {
        releaseObject(m_vtxParticleResources[i].m_object);
        releaseObject(m_vtxParticleResources[i].m_resource);
    }
    m_vtxParticleResources.clear();

    if (m_packMap != nullptr) {
        delete m_packMap;
        m_packMap = nullptr;
    }
    if (m_dataMap != nullptr) {
        delete m_dataMap;
        m_dataMap = nullptr;
    }
    delete EffectLodManager::get();

    m_scn->m_renderDrSys->releaseCallBack(this);
    if (m_resHandle.m_handle != 0) {
        ml::DevGraph::releaseMemPoolMemHandle(m_resHandle);
        if (m_resHandle.m_handle != 0) {
            mtl::MemManager::erase(m_resHandle);
            m_resHandle = mtl::ALLOC_HANDLE();
        }
    }
    if (m_sysHandle.m_handle != 0) {
        mtl::MemManager::erase(m_sysHandle);
        m_sysHandle = mtl::ALLOC_HANDLE();
    }
    if (m_heapHandle.m_handle != 0) {
        mtl::MemManager::erase(m_heapHandle);
        m_heapHandle = mtl::ALLOC_HANDLE();
    }
    ml::Scn::removeRenderCB(this);

    for (unsigned int i = 0; i < 8; ++i) {
        KizunaWork& work = m_kizunaWorks[i];
        work.m_inUse = false;
        work.m_start = mm::Vec3::zero;
        work.m_end = mm::Vec3::zero;
        work.term();
    }
    for (unsigned int i = 0; i < 32; ++i) {
        m_volumeFadeParams[i] = nullptr;
    }
    EffectCasterBase::fn_7100168520();

    if (m_threadPool != nullptr) {
        m_threadPool->waitForCompletion();
        if (m_jobQueue != nullptr) {
            delete m_jobQueue;
            m_jobQueue = nullptr;
        }
        if (m_threadPool != nullptr) {
            delete m_threadPool;
            m_threadPool = nullptr;
        }
    }
}

bool EffectManager::initialize() {
    return true;
}

bool EffectManager::isCommonLoaded() {
    return commonLoaded();
}

void EffectManager::addPack(EffectPack* pack) {
    (*m_packMap)[std::string(pack->m_name.m_str)] = pack;
}

void EffectManager::removePack(EffectPack* pack) {
    PackMap::iterator it = m_packMap->find(std::string(pack->m_name.m_str));
    if (it != m_packMap->end()) {
        m_packMap->erase(it);
    }
}

EffectPack* EffectManager::findPack(const char* name) {
    PackMap::iterator it = m_packMap->find(std::string(name));
    if (it != m_packMap->end()) {
        return it->second;
    }
    return nullptr;
}

void EffectManager::addData(EffectData* data) {
    (*m_dataMap)[std::string(data->getName())] = data;
}

void EffectManager::removeData(EffectData* data) {
    DataMap::iterator it = m_dataMap->find(std::string(data->getName()));
    if (it != m_dataMap->end()) {
        m_dataMap->erase(it);
    }
}

void EffectManager::setMasterPause(bool pause) {
    if (m_masterPause != pause && effect::SystemManager::getPtr() != nullptr) {
        m_masterPause = pause;
        effect::SystemManager::getPtr()->es_pause(m_masterPause);
    }
}

void EffectManager::sendCaster(EffectCasterBase* caster, mm::Mat44& mtx, const char* name, int index) {
    for (unsigned long i = 0; i < 32; ++i) {
        for (CasterGroup::iterator it = m_casterGroups[i].begin(); it != m_casterGroups[i].end(); ++it) {
            if (it->m_caster == caster) {
                it->sendData(mtx, name, index);
                return;
            }
        }
    }
}

void EffectManager::sendCaster(EffectCasterBase* caster, float scl) {
    for (unsigned long i = 0; i < 32; ++i) {
        for (CasterGroup::iterator it = m_casterGroups[i].begin(); it != m_casterGroups[i].end(); ++it) {
            if (it->m_caster == caster) {
                if (caster != nullptr && effect::SystemManager::getPtr() != nullptr) {
                    it->m_values.m_cpu->m_value.m_scl = scl;
                }
                return;
            }
        }
    }
}

void EffectManager::sendCasterFrame(EffectCasterBase* caster, float frame) {
    for (unsigned long i = 0; i < 32; ++i) {
        for (CasterGroup::iterator it = m_casterGroups[i].begin(); it != m_casterGroups[i].end(); ++it) {
            if (it->m_caster == caster) {
                if (caster != nullptr && effect::SystemManager::getPtr() != nullptr) {
                    it->m_values.m_cpu->m_value.m_frame = frame;
                }
                return;
            }
        }
    }
}

void EffectManager::sendCasterStateName(EffectCasterBase* caster, const char* name) {
    for (unsigned long i = 0; i < 32; ++i) {
        for (CasterGroup::iterator it = m_casterGroups[i].begin(); it != m_casterGroups[i].end(); ++it) {
            if (it->m_caster == caster) {
                it->sendDataStateName(name);
                return;
            }
        }
    }
}

void EffectManager::kill(unsigned int handle) {
    if (handle != 0) {
        effect::SystemManager::getPtr()->es_fade_core(nullptr, handle, 1);
    }
}

void EffectManager::remove(unsigned int handle) {
    if (handle != 0) {
        effect::SystemManager::getPtr()->es_fade_core(nullptr, handle, -1);
    }
}

void EffectManager::dead(unsigned int handle) {
    effect::SystemManager::getPtr()->es_fade_core(nullptr, handle, 0);
}

void EffectManager::fadeOutDead(unsigned int handle) {
    if (handle != 0) {
        effect::SystemManager::getPtr()->es_fade_core(nullptr, handle, 1);
    }
}

void EffectManager::fadeOutDead(unsigned int handle, unsigned int frames) {
    if (handle != 0) {
        effect::SystemManager::getPtr()->es_fade_core(nullptr, handle, frames);
    }
}

void EffectManager::setDisp(unsigned int handle, bool disp) {
    if (handle != 0) {
        effect::SystemManager::getPtr()->es_set_disp(handle, disp);
    }
}

void EffectManager::setAlpha(unsigned int handle, float alpha) {
    if (handle != 0) {
        effect::SystemManager::getPtr()->es_set_alpha(handle, alpha);
    }
}

void EffectManager::setSpeed(unsigned int handle, float speed) {
    if (handle != 0) {
        effect::SystemManager::getPtr()->es_set_speed(handle, speed);
    }
}

void EffectManager::setCategory(unsigned int handle, EF_CATEGORY category) {
    if (handle != 0) {
        effect::SystemManager::getPtr()->es_set_category(handle, category);
    }
}

void EffectManager::setViewnum(unsigned int handle, unsigned int viewnum) {
    if (handle != 0) {
        effect::SystemManager::getPtr()->es_set_viewnum(handle, viewnum);
    }
}

// no handle test here (es_set_param gets every handle). The colour is set again after the scale: the original stores
// it after the matrix copy, where the default constructor's stores would sit before it.
void EffectManager::setParam(unsigned int handle, const mm::Mat44& mtx, const mm::Vec3& scale, unsigned char value) {
    effect::SendParam param;
    param.m_mtx = mtx;
    param.m_scale = scale;
    param.m_color[0] = 1.0f;
    param.m_color[1] = 1.0f;
    param.m_color[2] = 1.0f;
    param.m_color[3] = 1.0f;
    param.m_flagF = value;
    effect::SystemManager::getPtr()->es_set_param(handle, &param);
}

void EffectManager::setParam(unsigned int handle, const mm::Vec3& pos, const mm::Vec3& rot, const mm::Vec3& scale) {
    effect::SendParam param;
    // rot read one angle at a time (x first, then y, then z), the rows as Mat44::setRotXYZ writes them
    float ax = rot.x;
    float sx = ::sinf(ax);
    float cx = ::cosf(ax);
    float ay = rot.y;
    float sy = ::sinf(ay);
    float cy = ::cosf(ay);
    float az = rot.z;
    float sz = ::sinf(az);
    float cz = ::cosf(az);
    mm::Mat44& mtx = param.m_mtx;
    mtx.m[0][0] = cy * cz;
    mtx.m[0][1] = cy * sz;
    mtx.m[0][2] = -sy;
    mtx.m[0][3] = 0.0f;
    mtx.m[1][0] = sx * sy * cz - cx * sz;
    mtx.m[1][1] = sx * sy * sz + cx * cz;
    mtx.m[1][2] = sx * cy;
    mtx.m[1][3] = 0.0f;
    mtx.m[2][0] = cx * sy * cz + sx * sz;
    mtx.m[2][1] = cx * sy * sz - sx * cz;
    mtx.m[2][2] = cx * cy;
    mtx.m[2][3] = 0.0f;
    mtx.m[3][0] = pos.x;
    mtx.m[3][1] = pos.y;
    mtx.m[3][2] = pos.z;
    mtx.m[3][3] = 1.0f;
    param.m_scale = scale;
    param.m_color[0] = 1.0f;
    param.m_color[1] = 1.0f;
    param.m_color[2] = 1.0f;
    param.m_color[3] = 1.0f;
    effect::SystemManager::getPtr()->es_set_param(handle, &param);
}


// as above: the colour set again after the scale
void EffectManager::setParam(unsigned int handle, const mm::Vec3& pos, const mm::Vec3& scale) {
    effect::SendParam param;
    param.m_mtx.setTrans(pos);
    param.m_scale = scale;
    param.m_color[0] = 1.0f;
    param.m_color[1] = 1.0f;
    param.m_color[2] = 1.0f;
    param.m_color[3] = 1.0f;
    effect::SystemManager::getPtr()->es_set_param(handle, &param);
}

// hands the caster's send (the effect system's callback for its model) to the effect; a null caster gets its own
// call (the original's separate argument block for it)
void EffectManager::setParam(unsigned int handle, EffectCasterBase* caster, float rate) {
    if (handle != 0) {
        effect::SystemManager* mgr = effect::SystemManager::getPtr();
        if (caster != nullptr) {
            EffectCasterSend* send = nullptr;
            for (unsigned long i = 0; i < 32; ++i) {
                for (CasterGroup::iterator it = m_casterGroups[i].begin(); it != m_casterGroups[i].end(); ++it) {
                    if (it->m_caster == caster) {
                        send = &*it;
                        goto found;
                    }
                }
            }
        found:
            mgr->es_set_param_cas(handle, send, "", 2, rate, 0);
        } else {
            mgr->es_set_param_cas(handle, nullptr, "", 2, rate, 0);
        }
    }
}

void EffectManager::setMatrix(unsigned int handle, const mm::Mat44& mtx) {
    if (handle != 0) {
        effect::SendParam param;
        param.m_mtx = mtx;
        effect::SystemManager::getPtr()->es_set_param_pos_only(handle, &param);
    }
}

void EffectManager::setParamPosOnly(unsigned int handle, const effect::SendParam* param) {
    if (handle != 0) {
        effect::SystemManager::getPtr()->es_set_param_pos_only(handle, param);
    }
}

void EffectManager::setParamPosOnly2(unsigned int handle, const effect::SendParam* param) {
    if (handle != 0) {
        effect::SystemManager::getPtr()->es_set_param_pos_only2(handle, param);
    }
}

void EffectManager::setParam(unsigned int handle, const effect::SendParam* param) {
    if (handle != 0) {
        effect::SystemManager::getPtr()->es_set_param(handle, param);
    }
}

bool EffectManager::isExist(unsigned int handle) {
    return effect::SystemManager::getPtr()->es_isalive(handle) > 0;
}

int EffectManager::getDeadFlag(unsigned int handle) {
    return effect::SystemManager::getPtr()->es_getDeadFlag(handle);
}

bool EffectManager::isLoop(void* data) const {
    return effect::SystemManager::getPtr()->es_is_loop(data);
}

bool EffectManager::containsCamAxis(void* data) const {
    return effect::SystemManager::getPtr()->es_contais_cam_axis(data);
}

void EffectManager::efSystemStart(const ml::IDrDrawWorkInfo* info) {
    if (m_destroySystem != 0 || effect::SystemManager::getPtr() != nullptr) {
        return;
    }
    effect::SystemManager::setUserAllocFunc(effectAllocSys, effectFreeSys, effectAllocRes, effectFreeRes,
                                            effectSysHandle, effectResHandle);
    effect::SystemManager::setUserFileFunc(debugReadFile, debugReadFileEnd);
    effect::SystemManager::setUserOutputString(debugOutputString, warnOutputString);
    effect::SystemManager::setUserDrFunc(createMdl, deleteMdl, createLgt, deleteLgt, setMdlPos, setMdlMatrix,
                                         setMdlColor, setMdlAlpha, setMdlSpeed, setLgtPos, setLgtMatrix, setLgtParam,
                                         debugRenderer, createGroup, destroyGroup);
    effect::SystemManager::create(reinterpret_cast<const ptlib::DrDrawWorkInfoEF*>(info));
}

void* EffectManager::effectAllocSys(void* user, unsigned int size, unsigned int alignment, const char* name,
                                     unsigned int line) {
    return mtl::MemManager::allocate(get()->m_sysHandle, size, alignment, "no name", 0);
}

void EffectManager::effectFreeSys(void* user, void* p) {
    mtl::MemManager::deallocate(p, 0, false);
}

void* EffectManager::effectAllocRes(void* user, unsigned int size, unsigned int alignment, const char* name,
                                     unsigned int line) {
    return mtl::MemManager::allocate(get()->m_resHandle, size, alignment, "no name", 0);
}

void EffectManager::effectFreeRes(void* user, void* p) {
    mtl::MemManager::deallocate(p, 0, false);
}

mtl::ALLOC_HANDLE EffectManager::effectSysHandle() {
    return get()->m_sysHandle;
}

mtl::ALLOC_HANDLE EffectManager::effectResHandle() {
    return get()->m_resHandle;
}

void EffectManager::remove(EffectCasterBase* caster) {
    effect::SystemManager* mgr = effect::SystemManager::getPtr();
    EffectCasterSend* send = nullptr;
    for (unsigned long i = 0; i < 32; ++i) {
        for (CasterGroup::iterator it = m_casterGroups[i].begin(); it != m_casterGroups[i].end(); ++it) {
            if (it->m_caster == caster) {
                send = &*it;
                goto found;
            }
        }
    }
found:
    mgr->es_remove_cas(send);
}

unsigned int EffectManager::create(const char* name, EffectPack* pack, bool flag) {
    void* efb = search(name, pack);
    if (efb == nullptr) {
        return 0;
    }
    return create(efb, flag);
}

unsigned int EffectManager::create(void* efb, bool flag) {
    if (effect::SystemManager::getPtr() == nullptr) {
        return 0;
    }
    return effect::SystemManager::getPtr()->es_create(efb, flag);
}

unsigned int EffectManager::create(const char* name, EffectPack* pack, const effect::SendParam* param, bool flag) {
    void* efb = search(name, pack);
    if (efb == nullptr) {
        return 0;
    }
    return effect::SystemManager::getPtr()->es_create(efb, param, flag);
}

void* EffectManager::debugReadFile(const char* path, int& size) {
    ml::DevFileParamTh param;
    param.m_hMem = get()->m_resHandle;
    param.m_align = 0x1000;
    param.m_path = path;
    return ml::DevFileTh::readFileBlock(param, &size, nullptr);
}

void EffectManager::debugReadFileEnd(void* data) {
    if (data != nullptr) {
        mtl::MemManager::deallocate(data, 0, false);
    }
}

void EffectManager::debugOutputString(const char* text) {}

void EffectManager::warnOutputString(const char* text) {}

void EffectManager::setMdlPos(void* mdl, void* pos) {
    if (mdl != nullptr && pos != nullptr) {
        static_cast<ml::DrMdlObj*>(mdl)->setOffsetPos(*static_cast<const mm::Vec3*>(pos));
    }
}

void EffectManager::setMdlMatrix(void* mdl, void* matrix) {
    if (mdl != nullptr && matrix != nullptr) {
        static_cast<ml::DrMdlObj*>(mdl)->setMatrix(*static_cast<const mm::Mat44*>(matrix));
    }
}

void EffectManager::setMdlAlpha(void* mdl, float alpha) {
    if (mdl != nullptr) {
        static_cast<ml::DrMdlObj*>(mdl)->setAlpha(alpha);
    }
}

void* EffectManager::search(const char* name, EffectPack* pack) {
    if (pack != nullptr) {
        if (void* efb = pack->searchEfb(name)) {
            return efb;
        }
    }
    for (CommonPack& entry : m_commonPacks) {
        if (EffectPack* common = entry.m_pack) {
            if (void* efb = common->searchEfb(name)) {
                return efb;
            }
        }
    }
    return nullptr;
}

unsigned int EffectManager::createHateRing() {
    void* efb = nullptr;
    for (CommonPack& entry : m_commonPacks) {
        EffectPack* common = entry.m_pack;
        if (common != nullptr && (efb = common->searchEfb("cmn_000_000")) != nullptr) {
            break;
        }
    }
    if (efb == nullptr || effect::SystemManager::getPtr() == nullptr) {
        return 0;
    }
    return effect::SystemManager::getPtr()->es_create(efb, true);
}


unsigned int EffectManager::createHateRingVec() {
    void* efb = nullptr;
    for (CommonPack& entry : m_commonPacks) {
        EffectPack* common = entry.m_pack;
        if (common != nullptr && (efb = common->searchEfb("cmn_000_001")) != nullptr) {
            break;
        }
    }
    if (efb == nullptr || effect::SystemManager::getPtr() == nullptr) {
        return 0;
    }
    return effect::SystemManager::getPtr()->es_create(efb, true);
}

bool EffectManager::updateHateRingVec(unsigned int handle, const mm::Vec3& pos, const float& angle, const float& scale,
                                      const mm::Col4& color) {
    effect::SendParam param;
    memcpy(param.m_color, &color, sizeof(param.m_color));
    param.m_scale.x = scale;
    mm::Mat44 rot;
    rot.setRotY(angle);
    param.m_mtx = param.m_mtx * rot;
    param.m_mtx.setTransRow(pos);
    param.m_id = 4;
    setParam(handle, &param);
    return true;
}

unsigned int EffectManager::createHateArrow() {
    void* efb = nullptr;
    for (CommonPack& entry : m_commonPacks) {
        EffectPack* common = entry.m_pack;
        if (common != nullptr && (efb = common->searchEfb("cmn_000_002")) != nullptr) {
            break;
        }
    }
    if (efb == nullptr || effect::SystemManager::getPtr() == nullptr) {
        return 0;
    }
    return effect::SystemManager::getPtr()->es_create(efb, true);
}

bool EffectManager::updateHateArrow(unsigned int handle, const mm::Vec3& pos, const float& angle, const float& scale,
                                    const mm::Col4& color) {
    effect::SendParam param;
    memcpy(param.m_color, &color, sizeof(param.m_color));
    param.m_scale.x = scale;
    mm::Mat44 rot;
    rot.setRotY(angle);
    param.m_mtx = param.m_mtx * rot;
    param.m_mtx.setTransRow(pos);
    setParam(handle, &param);
    return true;
}

unsigned int EffectManager::createComboBall(unsigned int type) {
    if (type == 0) {
        return 0;
    }
    mm::mtl::FixStr<32> name;
    name.format("cmn_010_%03d", type - 1);
    void* efb = nullptr;
    for (CommonPack& entry : m_commonPacks) {
        EffectPack* common = entry.m_pack;
        if (common != nullptr && (efb = common->searchEfb(name.m_str)) != nullptr) {
            break;
        }
    }
    if (efb == nullptr || effect::SystemManager::getPtr() == nullptr) {
        return 0;
    }
    return effect::SystemManager::getPtr()->es_create(efb, true);
}

bool EffectManager::updateComboBall(unsigned int handle, const mm::Vec3& pos, const float& scale) {
    effect::SendParam param;
    param.m_scale.x = scale;
    param.m_mtx.setTrans(pos);
    setParam(handle, &param);
    return true;
}


EffectManager::KizunaWork::~KizunaWork() {
    term();
}

void EffectManager::KizunaWork::term() {
    if (m_model != nullptr) {
        m_model->setDisp(false);
        m_model->setDeleteCall(ml::DrMan::s_nTriStockIdx);
        m_model = nullptr;
    }
    for (int i = 0; i < 8; ++i) {
        unsigned int handle = m_effects[i];
        if (handle != 0) {
            effect::SystemManager::getPtr()->es_fade_core(nullptr, handle, -1);
            m_effects[i] = 0;
        }
    }
}

unsigned int EffectManager::createKizunaLine() {
    for (unsigned int i = 1; i < 8; ++i) {
        if (!m_kizunaWorks[i].m_inUse) {
            m_kizunaWorks[i].m_inUse = true;
            m_kizunaWorks[i].init();
            return i;
        }
    }
    return 0;
}

void EffectManager::destroyKizunaLine(unsigned int handle) {
    if (handle - 1 < 7) {
        KizunaWork& work = m_kizunaWorks[handle];
        work.m_inUse = false;
        work.m_start = mm::Vec3::zero;
        work.m_end = mm::Vec3::zero;
        if (work.m_model != nullptr) {
            work.m_model->setDisp(false);
        }
        for (int i = 0; i < 8; ++i) {
            unsigned int effect = work.m_effects[i];
            if (effect != 0) {
                effect::SystemManager::getPtr()->es_fade_core(nullptr, effect, -1);
                work.m_effects[i] = 0;
            }
        }
    }
}

void EffectManager::updateKizunaLine(unsigned int handle, const mm::Vec3& start, const mm::Vec3& end,
                                     unsigned int count) {
    if (handle - 1 < 7) {
        KizunaWork& work = m_kizunaWorks[handle];
        work.m_start = start;
        unsigned int n = count == 0 ? 1 : count;
        work.m_end = end;
        work.m_count = n < 7 ? n : 6;
    }
}

void EffectManager::destroyHateRing(unsigned int handle) {
    if (handle != 0) {
        effect::SystemManager::getPtr()->es_fade_core(nullptr, handle, -1);
    }
}

void EffectManager::destroyHateRingVec(unsigned int handle) {
    if (handle != 0) {
        effect::SystemManager::getPtr()->es_fade_core(nullptr, handle, -1);
    }
}

void EffectManager::destroyHateArrow(unsigned int handle) {
    if (handle != 0) {
        effect::SystemManager::getPtr()->es_fade_core(nullptr, handle, -1);
    }
}

void EffectManager::destroyComboBall(unsigned int handle) {
    if (handle != 0) {
        effect::SystemManager::getPtr()->es_fade_core(nullptr, handle, 1);
    }
}

void EffectManager::setMdlColor(void* mdl, void* param) {
    if (mdl == nullptr || param == nullptr) {
        return;
    }
    ml::DrMdlObj* obj = static_cast<ml::DrMdlObj*>(mdl);
    const MdlColorParam* prm = static_cast<const MdlColorParam*>(param);
    mm::Col3 color(prm->m_color.r, prm->m_color.g, prm->m_color.b);
    obj->setAceColor(0, color);
    obj->setAceVal(1, prm->m_aceVal[1]);
    obj->setAceVal(2, prm->m_aceVal[2]);
    obj->m_viewNum = prm->m_viewNum;
    if (prm->m_dispThreshold > 0.01f) {
        obj->setDisp(false);
    } else {
        obj->setDisp(true);
    }
    obj->setAceVal(0, prm->m_aceVal[0]);
}

void EffectManager::setMdlSpeed(void* mdl, void* speed) {
    if (mdl != nullptr && speed != nullptr) {
        static_cast<ml::DrMdlObj*>(mdl)->m_speed = *static_cast<const float*>(speed);
    }
}

void* EffectManager::createGroup(int arg, int viewNum) {
    if (mm::mtl::PtrSingleton<Framework>::sys() == nullptr) {
        return nullptr;
    }
    return ml::DrCreator().createInstantGrp(arg, viewNum);
}

void EffectManager::destroyGroup(void* grp) {
    if (grp != nullptr && mm::mtl::PtrSingleton<Framework>::sys() != nullptr) {
        ml::DrMdoGrpObj* group = static_cast<ml::DrMdoGrpObj*>(grp);
        group->setDeleteCall(ml::DrMan::s_nTriStockIdx);
    }
}

void* EffectManager::createMdl(const void* res, int value, const char* name, int index, const void* grp, int option) {
    ml::DrMdlObj* mdl = nullptr;
    if (grp != nullptr && mm::mtl::PtrSingleton<Framework>::sys() != nullptr) {
        mdl = const_cast<ml::DrMdoGrpObj*>(static_cast<const ml::DrMdoGrpObj*>(grp))->createInstantMdl(res, name, value, option);
        mdl->setMatrix(mm::Mat44::identity);
        mdl->setDisp(true);
        mdl->setOcclusionQuery(false);
    }
    return mdl;
}

void EffectManager::deleteMdl(void* mdl) {
    if (mdl != nullptr && mm::mtl::PtrSingleton<Framework>::sys() != nullptr) {
        ml::DrMdlObj* model = static_cast<ml::DrMdlObj*>(mdl);
        model->setDisp(false);
        model->setDeleteCall(ml::DrMan::s_nTriStockIdx);
    }
}

// the original reads the view's light manager before it tests DrMan for null (the order its code keeps)
void* EffectManager::createLgt(unsigned int type, int viewNum) {
    if (mm::mtl::PtrSingleton<Framework>::sys() == nullptr) {
        return nullptr;
    }
    ml::DrMan* dr = ml::DrMan::getIns();
    ml::DrLightMan* lightMan = dr->m_viewLightMan[viewNum];
    if (dr == nullptr || lightMan == nullptr) {
        return nullptr;
    }
    switch (type) {
    case 1:
        return lightMan->createInstantPntLight();
    case 2:
        return lightMan->createInstantSptLight();
    }
    return nullptr;
}

void EffectManager::deleteLgt(unsigned int type, void* lgt) {
    if (lgt == nullptr || mm::mtl::PtrSingleton<Framework>::sys() == nullptr) {
        return;
    }
    ml::DrMan* dr = ml::DrMan::getIns();
    if (dr->m_lightMan == nullptr) {  // SW2 tests the light manager only
        return;
    }
    switch (type) {
    case 1:
        dr->m_lightMan->releaseInstantPntLight(static_cast<ml::DrLightObjPnt*>(lgt));
        break;
    case 2:
        dr->m_lightMan->releaseInstantSptLight(static_cast<ml::DrLightObjSpt*>(lgt));
        break;
    }
}

// whether a light can be changed: deleteLgt's first test, shared by the setters (the helper and its name are
// inferred: the original tests the value pointer before the light, which only a separate test of the light gives)
static inline bool isLgtUsable(void* lgt) {
    return lgt != nullptr && mm::mtl::PtrSingleton<Framework>::sys() != nullptr;
}

void EffectManager::setLgtPos(unsigned int type, void* lgt, void* pos) {
    if (pos == nullptr || !isLgtUsable(lgt)) {
        return;
    }
    ml::DrMan* dr = ml::DrMan::getIns();
    if (dr->m_lightMan == nullptr) {  // SW2 tests the light manager only
        return;
    }
    const mm::Vec3& position = *static_cast<const mm::Vec3*>(pos);
    switch (type) {
    case 1:
        static_cast<ml::DrLightObjPnt*>(lgt)->setPos(position);
        break;
    case 2:
        static_cast<ml::DrLightObjSpt*>(lgt)->setPos(position);
        break;
    }
}

void EffectManager::setLgtMatrix(unsigned int type, void* lgt, void* matrix) {
    if (matrix == nullptr || !isLgtUsable(lgt)) {
        return;
    }
    ml::DrMan* dr = ml::DrMan::getIns();
    if (dr->m_lightMan == nullptr) {  // SW2 tests the light manager only
        return;
    }
    const mm::Mat44& mat = *static_cast<const mm::Mat44*>(matrix);
    switch (type) {
    case 1:
        static_cast<ml::DrLightObjPnt*>(lgt)->setMat(mat);
        break;
    case 2:
        static_cast<ml::DrLightObjSpt*>(lgt)->setMat(mat);
        break;
    }
}

void EffectManager::setLgtParam(unsigned int type, void* lgt, void* param) {
    if (param == nullptr || !isLgtUsable(lgt)) {
        return;
    }
    ml::DrMan* dr = ml::DrMan::getIns();
    if (dr->m_lightMan == nullptr) {  // SW2 tests the light manager only
        return;
    }
    const LgtParam* src = static_cast<const LgtParam*>(param);
    switch (type) {
    case 1: {
        ml::DrLightObjPnt* pnt = static_cast<ml::DrLightObjPnt*>(lgt);
        if (src->m_lightParam > -1.0f) {
            pnt->m_lightParam = src->m_lightParam;
        }
        const mm::Col3 color = src->m_color;
        pnt->m_color.r = color.r;
        pnt->m_color.g = color.g;
        pnt->m_color.b = color.b;
        if (src->m_size > -1.0f) {
            pnt->m_size = src->m_size;
        }
        pnt->m_lightParam2 = src->m_lightParam2;
        break;
    }
    case 2: {
        ml::DrLightObjSpt* spt = static_cast<ml::DrLightObjSpt*>(lgt);
        if (src->m_lightParam > -1.0f) {
            spt->m_lightParam = src->m_lightParam;
        }
        const mm::Col3 color = src->m_color;
        spt->m_color.r = color.r;
        spt->m_color.g = color.g;
        spt->m_color.b = color.b;
        if (src->m_size > -1.0f) {
            spt->m_size = src->m_size;
        }
        spt->m_angle = src->m_angle;
        spt->m_lightParam2 = src->m_lightParam2;
        spt->m_penumbraRate = src->m_param18;
        break;
    }
    default:
        return;
    }
    ml::DrLightObj* light = static_cast<ml::DrLightObj*>(lgt);
    if (src->m_subtract > 0.0f) {
        light->setSubtractOn(true);
    } else {
        light->setSubtractOn(false);
    }
}

void EffectManager::addCaster(EffectCasterBase* caster) {
    for (unsigned long i = 0; i < 32; ++i) {
        for (CasterGroup::iterator it = m_casterGroups[i].begin(); it != m_casterGroups[i].end(); ++it) {
            if (it->m_caster == caster) {
                return;
            }
        }
    }
    EffectCasterSend* send = EffectCasterSend::create(caster, caster->m_pAllocator, caster->m_pointCount);
    if (send != nullptr) {
        send->m_point = caster->m_pPoint;
        m_casterGroups[caster->m_layer].push_back(send);
    }
}

void EffectManager::removeCaster(EffectCasterBase* caster, bool destroy) {
    for (unsigned long i = 0; i < 32; ++i) {
        for (CasterGroup::iterator it = m_casterGroups[i].begin(); it != m_casterGroups[i].end(); ++it) {
            if (it->m_caster == caster) {
                goto found_check;
            }
        }
    }
found_check:;
    CasterGroup& group = m_casterGroups[caster->m_layer];
    for (CasterGroup::iterator it = group.begin(); it != group.end(); ++it) {
        if (it->m_caster == caster) {
            if (destroy) {
                EffectCasterSend* send = it.operator->();  // unchecked (operator* asserts m_node: the original does not)
                group.erase(it);
                delete send;
            } else {
                remove(caster);
            }
            return;
        }
    }
}

void EffectManager::changeLayerCaster(EffectCasterBase* caster, unsigned int index, unsigned int layer) {
    CasterGroup& group = m_casterGroups[index];
    for (CasterGroup::iterator it = group.begin(); it != group.end(); ++it) {
        if (it->m_caster == caster) {
            EffectCasterSend* send = it.operator->();  // unchecked, as in removeCaster
            group.erase(it);
            m_casterGroups[layer].push_back(send);
            return;
        }
    }
}

bool EffectManager::getVolumeFadeParam(unsigned int type, ml::VolumeFadeParams& params) {
    if (type < 32) {
        const VolumeFadeParams* src = m_volumeFadeParams[type];
        if (src != nullptr) {
            for (int i = 0; i < 5; ++i) {
                params.m_colors[i] = src->m_colors[i];
                params.m_values0[i] = src->m_values0[i];
                params.m_values1[i] = src->m_values1[i];
                params.m_values2[i] = src->m_values2[i];
            }
            params.m_color0 = mm::Vec3(src->m_color0.r, src->m_color0.g, src->m_color0.b);
            params.m_color1 = mm::Vec3(src->m_color1.r, src->m_color1.g, src->m_color1.b);
            params.m_value0 = src->m_value0;
            params.m_value1 = src->m_value1;
            params.m_value2 = src->m_value2;
            return true;
        }
    }
    return false;
}

void EffectManager::setDisableCollision(bool flag) {
    effect::SystemManager::getPtr()->setDisableCollision(flag);
}

void EffectManager::requestDestroy() {
    pad_2fdb = 1;
    pad_2fd7 = 1;
    m_destroySystem = 0;
}

bool EffectManager::isDestryed() {
    return pad_2fdb == 0;
}

void EffectManager::requestLoad() {
    pad_2fdc = 1;
}

bool EffectManager::isLoaded() {
    return pad_2fdc == 0;
}

bool EffectManager::finalize() {
    return commonDestryed();
}

// 2.0.0's symbols name it. getCommonFilePath's folder.
const char* EffectManager::s_commonFilePath = "effect/common";

bool EffectManager::getCommonFilePath(mm::mtl::FixStr<32>& path) {
    path = s_commonFilePath;
    if (m_gfManagerFlag) {
        path += "_dlc";
    }
    path += "/";
    return true;
}

void RimBloomCalc::calcEndFrame() {
    if (m_endFrame < m_curves[0].m_keys.back().m_frame) {
        m_endFrame = m_curves[0].m_keys.back().m_frame;
    }
    if (m_endFrame < m_curves[1].m_keys.back().m_frame) {
        m_endFrame = m_curves[1].m_keys.back().m_frame;
    }
    if (m_endFrame < m_curves[2].m_keys.back().m_frame) {
        m_endFrame = m_curves[2].m_keys.back().m_frame;
    }
}

void EffectManager::updateLayer(const UpdateInfo& info, unsigned int layers) {
    for (unsigned long i = 0; i < 32; ++i) {
        if (layers & (1 << i)) {
            for (CasterGroup::iterator it = m_casterGroups[i].begin(); it != m_casterGroups[i].end(); ++it) {
                if (it->m_caster != nullptr && !it->m_caster->m_isDead) {
                    if (it->m_point != nullptr) {
                        it->m_point->update(info);
                    }
                    if (it->m_caster != nullptr) {
                        it->m_caster->update(info);
                    }
                    if (it->m_point != nullptr) {
                        for (int j = 0; j < it->m_point->getPointCount(); ++j) {
                            it->m_point->setDirty(j, true);
                        }
                    }
                }
            }
        }
    }
}

void EffectManager::updateLayerPost(const UpdateInfo& info, unsigned int layers) {
    for (unsigned long i = 0; i < 32; ++i) {
        if (layers & (1 << i)) {
            for (CasterGroup::iterator it = m_casterGroups[i].begin(); it != m_casterGroups[i].end(); ++it) {
                if (it->m_caster != nullptr && !it->m_caster->m_isDead) {
                    it->m_caster->postUpdate(info);
                }
            }
        }
    }
}

void EffectManager::fn_710016E960(const UpdateInfo& info, unsigned int layers) {
    for (unsigned long i = 0; i < 32; ++i) {
        if (layers & (1 << i)) {
            CasterGroup& group = m_casterGroups[i];
            unsigned int count = group.m_size;
            CasterGroup::iterator it = group.begin();
            unsigned int numBatches = count / 4;
            unsigned int rem = count % 4;
            for (unsigned int b = 0; b < numBatches; ++b) {
                EffectUpdateJob job(4);
                job.m_info = &info;
                for (unsigned int k = 0; k < 4; ++k) {
                    job.m_sends[k] = &*it;
                    ++it;
                }
                m_jobQueue->push(job);
            }
            if (rem != 0) {
                EffectUpdateJob job(rem);
                job.m_info = &info;
                for (unsigned int k = 0; k < rem; ++k) {
                    job.m_sends[k] = &*it;
                    ++it;
                }
                m_jobQueue->push(job);
            }
        }
    }
    m_threadPool->processAllJob(*m_jobQueue);
    m_threadPool->waitForCompletion();
}

void EffectManager::tail(const UpdateInfo& info, bool flag) {
    if (m_destroySystem && effect::SystemManager::getPtr() != nullptr) {
        effect::SystemManager::destroy();
        effect::SystemManager::setUserFuncClear();
    }
    // SW2: no copy of the sends' halves any more (WorkCpu swaps their thread values)
    m_tailFlip = (m_tailFlip + 1) % 2;
    EffectCasterBase::tail();
    if (effect::SystemManager::getPtr() != nullptr) {
        effect::SystemManager::getPtr()->tail(flag);
    }
}

// Switch 2: Framework::tail's call on frames the DevGraph gate skips: tail's destruction of a pending effect system,
// then the system's buffer flip
void EffectManager::fn_7100170860(const UpdateInfo& info, bool pause) {
    if (m_destroySystem && effect::SystemManager::getPtr() != nullptr) {
        effect::SystemManager::destroy();
        effect::SystemManager::setUserFuncClear();
    }
    if (effect::SystemManager::getPtr() != nullptr) {
        effect::SystemManager::getPtr()->fn_71008AF390(pause);
    }
}

void EffectManager::setPerfLoggingCsv(bool enable) {}

void EffectManager::fn_7100174300(bool flag) {
    for (unsigned int i = 1; i < 8; ++i) {
        KizunaWork& work = m_kizunaWorks[i];
        if (work.m_inUse) {
            work.m_activeFlag = flag;
        }
    }
}

bool EffectManager::getAfterImageParams(unsigned int src, unsigned int dst, ml::DrMdlAfterImageParams& params) {
    // the colours are built from their components: a plain Col3 copy moves the third as an integer word, the
    // original moves it as a float
    const RimBloomCalc& first = m_rimBlooms[src];
    const RimBloomCalc& second = m_rimBlooms[dst];
    params.m_color0 = mm::Col3(first.m_color.r, first.m_color.g, first.m_color.b);
    params.m_params1[0] = first.m_params[0];
    params.m_params1[1] = first.m_params[1];
    params.m_params1[2] = first.m_params[2];
    params.m_color1 = mm::Col3(second.m_color.r, second.m_color.g, second.m_color.b);
    params.m_params2[0] = second.m_params[0];
    params.m_params2[1] = second.m_params[1];
    params.m_params2[2] = second.m_params[2];
    return true;
}

void EffectManager::setIra(bool flag) {
    m_gfManagerFlag = flag;
}

void EffectManager::fn_7100174460(const char* name) {
    effect::SystemManager::getPtr()->fn_71008AEEF0(name);
}

void EffectManager::fn_7100174490() {
    effect::SystemManager::getPtr()->fn_71008AEF20();
}

void EffectManager::fn_71001744B0(bool flag) {
    effect::SystemManager::getPtr()->fn_71008AEF40(flag);
    effect::SystemManager::getPtr()->fn_71008AEF70(flag);
}

void EffectManager::begin() {
    if (!isFinalized() && effect::SystemManager::getPtr() != nullptr) {
        effect::SystemManager::getPtr()->begin();
    }
}

void EffectManager::end() {
    if (!isFinalized() && effect::SystemManager::getPtr() != nullptr) {
        effect::SystemManager::getPtr()->end();
    }
}

void EffectManager::apply(ml::IDrDrawWorkInfo const* info) {
    efSystemStart(info);
    if (m_kizunaLoadState == 2) {
        m_kizunaLoadState = 3;
        for (unsigned int i = 0; i < m_kizunaLinkResources.size(); ++i) {
            ResourceEntry& entry = *m_kizunaLinkResources.at(i);
            if (entry.m_resource != nullptr && entry.m_resource->getAssetSize() != 0) {
#line 2704
                grlib::CGLibTextureBuffer* buffer = new (Framework::getAllocator(), 16, MM_NEW_FILE, MM_NEW_LINE) grlib::CGLibTextureBuffer();
                grlib::CGLibTexSwizzle swizzle;
                swizzle.r = 1;
                swizzle.g = 1;
                swizzle.b = 1;
                swizzle.a = 2;
                grlib::CGLibTexture::createTextureImagePtrs(*buffer, entry.m_resource->getAssetData(),
                                                            entry.m_resource->getAssetSize(), false, &swizzle, false);
                m_textureBuffers.push_back(buffer);
            }
        }
    }
    if (effect::SystemManager::getPtr() != nullptr) {
        for (unsigned int i = 0; i < 8; ++i) {
            effect::SystemManager::getPtr()->setCategorySpd(i, m_categorySpeed[i]);
        }
        // Switch 2: the effect update job applies it; wait for the last one before waking it again
        m_updateJobInfo = info;
        if (m_updateJobRunning == 1) {
            ml::WorkCpu::sync(m_updateJobGroup, static_cast<ml::WKCPU_SYNC>(0));
        }
        m_updateJobRunning = 1;
        ml::WorkCpu::wakeup(m_updateJobGroup);
    }
}

void EffectManager::fn_7100174870(ml::IDrDrawWorkInfo const* info) {
    if (m_updateJobRunning == 1) {
        ml::WorkCpu::sync(m_updateJobGroup, static_cast<ml::WKCPU_SYNC>(0));
        m_updateJobRunning = 0;
    }
}
}  // namespace fw


namespace fw {

#define FW_EFFECT_RENDER(NAME)                                                                                       \
    void EffectManager::NAME(ml::IDrDrawWorkInfo const* info) {                                                      \
        if (!isFinalized() && !m_inactive && effect::SystemManager::getPtr() != nullptr) {                           \
            effect::SystemManager::getPtr()->NAME(reinterpret_cast<const ptlib::DrDrawWorkInfoEF*>(info));           \
        }                                                                                                            \
    }
FW_EFFECT_RENDER(opacityRender)
FW_EFFECT_RENDER(alphaRender)
FW_EFFECT_RENDER(lastRender)
FW_EFFECT_RENDER(blurRender)
FW_EFFECT_RENDER(finalRender)

float RimBloomCalc::getVal(float frame, unsigned int index) const {
    const mm::mtl::FixedVector<Key, 64>& keys = m_curves[index].m_keys;
    if (frame <= keys.front().m_frame) {
        return keys.front().m_value;
    }
    if (keys.front().m_frame < frame && frame < keys.back().m_frame) {
        return calcValFromCurve(frame, index);
    }
    return keys.back().m_value;
}

EffectUpdateJob::EffectUpdateJob(unsigned int count)
    : anm::Job(_TYPE_NAME, sizeof(EffectUpdateJob), 0), m_count(count), m_info(nullptr) {}

}  // namespace fw

namespace ml {
template <>
void threadval<fw::EffectCasterSend::SendValue>::VALUE::fn_7100BBFCE0(VALUE* dst) const {
    // the size on the left: the original compares it with the index (cmp size, i; b.hi), not the index with it
    for (unsigned long i = 0; dst->m_value.m_mtxAndNames.size() > i; ++i) {
        dst->m_value.m_mtxAndNames[i] = m_value.m_mtxAndNames[i];
    }
    dst->m_value.m_scl = m_value.m_scl;
    dst->m_value.m_frame = m_value.m_frame;
    dst->m_value.m_stateName = m_value.m_stateName;
}

}  // namespace ml
