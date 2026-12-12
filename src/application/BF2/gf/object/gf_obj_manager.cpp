#include "classes/ml/fixed_size_alloc_inside.h"
#include "classes/gf/GfObjManager.h"
#include "classes/gf/GfObj.h"
#include "classes/gf/GfAllocator.h"
#include "classes/gf/GfGameManager.h"
#include "gf/GfObjAcc.h"
#include "gf/GfObjUtil.h"
#include "fw/UpdateInfo.h"
#include "classes/gf/GfAssetMultiBind.h"
#include "classes/gf/GfObjProperty.h"
#include "classes/gf/GfAssetManager.h"
#include "classes/ml/Thread.h"
#include "classes/ml/WorkCpu.h"
#include "classes/anm/ASMControl.h"
#include "gf/FileStaticVec3.h"
#include <string.h>

namespace gf {

// each object type's capacity (getGfObjCapacity); -1 for the types without one
// Proposed name, not the original's: the symbols leave it unnamed (lbl_71009C5F48)
static const int s_objCapacity[16] = {-1, -1, -1, -1, -1, 0x28, 0x20, 0x40, -1, -1, -1, -1, -1, -1, -1, -1};

GfObjManager* GfObjManager::s_pThis;
mm::mtl::FixedList<GfObjManager::ObjListener, 256> GfObjManager::m_aListenerObj;

// what the constructor does (the name is not the original's: 1.0.0 keeps finalize, which undoes it; the
// constructor hands it the setup parameters, which build passes on although nothing reads them)
inline void GfObjManager::initialize(const GfSetupParam& param) {
    m_suspendUpdate = false;
    m_mapjumpValue = 1;
    m_reserved0 = -1;
    m_reserved1 = 0;
    m_capacityOutOfEvent = 0x28;
    s_pThis = this;
    memset(pad_4849C0, 0xFF, sizeof(pad_4849C0));
    memset(m_objectNum, 0, sizeof(m_objectNum));
    m_releaseThread = ml::Thread::create("GfAsmReleaseThread", false, fn_710062A260, this, 0x10000,
                                         ml::WorkCpu::getSubWorkCPUID(), 0);
    if (m_releaseThread != nullptr) {
        m_releaseThread->resume();
    }
    GfEvent::addEventCallback(this);
    GfObjLayerSpeed::initialize();
    m_initialized = true;
}

GfObjManager::GfObjManager(const GfSetupParam& param)
    : m_initialized(false), pad_14(0), m_releaseThread(nullptr), m_releaseEvent(false, true), m_releasing(nullptr),
      m_exitReleaseThread(false), m_releaseBusy(false) {
    initialize(param);
}

void GfObjManager::build(const GfSetupParam& param) {
#line 81
    new (getAllocator(ALLOCATOR(1)), GF_NEW_FILE, GF_NEW_LINE, 8) GfObjManager(param);
}

void GfObjManager::destroy() {
    GfObjManager* objMgr = s_pThis;
    objMgr->finalize();
    if (s_pThis != nullptr) {
        delete s_pThis;
        s_pThis = nullptr;
    }
    GfSleep(10);
}

void GfObjManager::fn_71006288C0() {
    {
        mm::threading::CS cs(m_releaseCs);
        if (m_releasing != nullptr) {
            m_releasing->release();
            m_releasing = nullptr;
        }
    }
    while (!m_releaseList.empty()) {
        anm::ASMControl* control = m_releaseList.front();
        m_releaseList.pop_front();
        if (control != nullptr) {
            control->release();
        }
    }
}

void GfObjManager::fn_7100628A40() {
    if (m_releaseThread != nullptr) {
        m_exitReleaseThread = true;
        while (!m_releaseThread->isTerminated()) {
            m_releaseEvent.setSignal(true);
            GfSleep(1);
        }
        if (m_releaseThread != nullptr) {
            m_releaseThread->release();
            m_releaseThread = nullptr;
        }
        mm::threading::CS cs(m_releaseCs);
        if (m_releasing != nullptr) {
            m_releasing->release();
            m_releasing = nullptr;
        }
        m_releaseBusy = false;
    }
}

void GfObjManager::update(const fw::UpdateInfo& info) {
    fn_71006288C0();
    checkLoadingAndCreate(reinterpret_cast<GF_OBJ_HANDLE*>(-1));
    checkTerminate();
    applyModelLayerPauseSpeed();
}

void GfObjManager::applyModelLayerPauseSpeed() {
    bool request = false;
    for (unsigned int layer = 0; layer < 32; ++layer) {
        if (GfObjLayerSpeed::isRequest(layer)) {
            request = true;
            break;
        }
    }
    if (!request) {
        return;
    }
    for (HandleList2048::iterator it = m_updateObj.begin(); it != m_updateObj.end(); ++it) {
        GfObjAcc acc(*it);
        if (GfObjLayerSpeed::isRequest(acc.getLayer())) {
            acc.setFrameSpeed(GfObjLayerSpeed::getSpeed(acc.getLayer()));
        }
    }
}

void GfObjManager::postUpdate(const fw::UpdateInfo& info) {
    updateLayerPauseObjects(info);
    updateFirstObjects(info);
    updateChangeParamObjects(info);
    GfObjLayerSpeed::cleanup();
}

void GfObjManager::updateLayerPauseObjects(const fw::UpdateInfo&) {
    for (HandleList::iterator it = m_layerPauseObj.begin(); it != m_layerPauseObj.end(); ) {
        GfObjAcc acc(*it);
        if (acc.m_obj != nullptr) {
            if (acc.hasParent() || acc.isLayerPause()) {
                ++it;
                continue;
            }
            acc.setDisp(static_cast<OBJDISP>(4), true);
            acc.applyDisp();
        }
        it = m_layerPauseObj.erase(it);
    }
    for (HandleList::iterator it = m_layerPauseObj.begin(); it != m_layerPauseObj.end(); ) {
        GfObjAcc acc(*it);
        if (acc.hasParent() && !acc.isLayerPause()) {
            acc.setDisp(static_cast<OBJDISP>(4), true);
            acc.applyDisp();
            it = m_layerPauseObj.erase(it);
        } else {
            ++it;
        }
    }
}

void GfObjManager::updateFirstObjects(const fw::UpdateInfo&) {
    for (HandleList::iterator it = m_firstObj.begin(); it != m_firstObj.end(); ++it) {
        GFOBJ_INFO* info = getObjInfo(*it);
        if (info != nullptr) {
            info->m_flags.set(19, true);
        }
    }
    m_firstObj.clear();
}

GFOBJ_INFO* GfObjManager::getObjInfo(GF_OBJ_HANDLE* handle) {
    GFOBJ_INFO* info = nullptr;
    if (handle != reinterpret_cast<GF_OBJ_HANDLE*>(-1) && s_pThis != nullptr) {
        unsigned int slot = static_cast<unsigned int>(reinterpret_cast<unsigned long>(handle)) & 0xFFF;
        GFOBJ_INFO* slotInfo = &s_pThis->m_objInfo[slot];
        if (s_pThis->m_objInfo.isUsed(slot)) {
            info = slotInfo->m_handle == handle ? slotInfo : nullptr;
        }
    }
    return info;
}
}  // namespace gf

// instantiated for gf::GfObjManager::checkLoadingAndCreate, gf::GfObjManager::updateLayerPauseObjects (not written yet)
template mm::mtl::FixedList<gf::GF_OBJ_HANDLE*, 4096>::iterator mm::mtl::FixedList<gf::GF_OBJ_HANDLE*, 4096>::erase(mm::mtl::FixedList<gf::GF_OBJ_HANDLE*, 4096>::iterator);

namespace gf {

void GfObjManager::fn_710062A170(anm::ASMControl* control) {
    if (control == nullptr) {
        return;
    }
    if (m_releaseList.size() >= 2048) {
        control->release();
    } else {
        m_releaseList.push_back(control);
    }
}

unsigned int GfObjManager::fn_710062A260(void* argument) {
    GfObjManager* manager = static_cast<GfObjManager*>(argument);
    manager->m_releaseBusy = true;
    while (!manager->m_exitReleaseThread) {
        anm::ASMControl* control;
        {
            mm::threading::CS cs(manager->m_releaseCs);
            control = manager->m_releasing;
            manager->m_releasing = nullptr;
        }
        if (control != nullptr) {
            control->release();
        }
        manager->m_releaseBusy = false;
        manager->m_releaseEvent.waitSignal(0);
        manager->m_releaseBusy = true;
    }
    return 0;
}

int GfObjManager::getGfObjCapacity(unsigned int type) {
    unsigned long index = type;
    if (index > 15) {
        return -1;
    }
    if (index == 7 && get() != nullptr && !GfGameManager::isPlayEvent()) {
        return get()->m_capacityOutOfEvent;
    }
    return s_objCapacity[index];
}

int GfObjManager::getObjectNum(unsigned int type) {
    return s_pThis->m_objectNum[type];
}

void GfObjManager::createGfObjProperty(GF_OBJ_HANDLE* handle) {
    GFOBJ_INFO* info = getObjInfo(handle);
    if (info != nullptr && info->m_property == nullptr) {
        info->m_property = GfObjProperty::create(handle);
    }
}

void GfObjManager::addHandle(GF_OBJ_HANDLE* handle) {
    setStateLoading(handle);
}

void GfObjManager::setStateLoading(GF_OBJ_HANDLE* handle) {
    setObjState(handle, 1);
    if (m_loadingObj.find(handle) != m_loadingObj.end()) {
        return;
    }
    m_loadingObj.push_back(handle);
    GfAssetManager::setupLoadStart(GfObjUtil::getAssetHandle(handle));
}

bool GfObjManager::isFinishLoadState(GfObjAcc& acc, bool flag) {
    GF_OBJ_HANDLE* handle = acc.getHandle();
    unsigned int id = acc.getMultiBindUniqId();
    if (id != 0) {
        for (mm::mtl::FixedList<GfAssetMultiBind*, 64>::iterator it = m_multiBind.begin(); it != m_multiBind.end(); ++it) {
            if ((*it)->m_id == id) {
                (*it)->loadedAsset(handle);
                break;
            }
        }
    }
    if (!isValidMultiBind(acc.getHandle(), acc.getMultiBindUniqId()) && !flag) {
        return false;
    }
    if (!acc.isLoadedWaitOK()) {
        return false;
    }
    if (acc.isLayerPause()) {
        acc.setDisp(OBJDISP(4), false);
        acc.applyDisp();
    }
    return true;
}

const GfObjManager::HandleList& GfObjManager::getLoadingObj() const {
    return m_loadingObj;
}

const GfObjManager::HandleList& GfObjManager::getDestroyObj() const {
    return m_destroyObj;
}

bool GfObjManager::hasReloadObjForDebug() {
    return false;
}

bool GfObjManager::getWaitingMultiBindObj(ResultList& list, unsigned int id) const {
    for (mm::mtl::FixedList<GfAssetMultiBind*, 64>::const_iterator it = m_multiBind.begin(); it != m_multiBind.end(); ++it) {
        GfAssetMultiBind* bind = *it;
        if (bind->m_id == id) {
            for (mm::mtl::FixedList<GF_OBJ_HANDLE*, 32>::iterator obj = bind->m_bindObj.begin(); obj != bind->m_bindObj.end(); ++obj) {
                list.push_back(*obj);
            }
            return !list.empty();
        }
    }
    return false;
}

void GfObjManager::addApplyParamObj(GfObj* obj) {
    if (obj == nullptr) {
        return;
    }
    if (m_applyParamObj.find(obj->m_info->m_handle) != m_applyParamObj.end()) {
        return;
    }
    m_applyParamObj.push_back(obj->m_info->m_handle);
    mm::mtl::IntrusiveList<fw::UpdatableObject>& children = obj->m_children;
    for (mm::mtl::IntrusiveList<fw::UpdatableObject>::iterator it = children.begin(); it != children.end(); ++it) {
        fw::UpdatableObject* child = (*it).m_handle.get();
        if (child != nullptr && child->getRTTI()->isKindOf(&GfObj::m_rtti)) {
            addApplyParamObj(static_cast<GfObj*>(child));
        }
    }
}

void GfObjManager::addApplyParam(GF_OBJ_HANDLE* handle) {
    addApplyParamObj(GfObjUtil::getObj(handle));
}

bool GfObjManager::isSuspendUpdate() const {
    return m_suspendUpdate;
}

void GfObjManager::fn_710062CC80(int value) {
    m_mapjumpValue = value < 0 ? 0 : value;
}

void GfObjManager::gevMapjump(GEV gev, const MapjumpCallbackInfo&) {
    if (gev == 2) {
        m_suspendUpdate = true;
        for (HandleList::iterator it = m_loadingObj.begin(); it != m_loadingObj.end(); ++it) {
            GfObjUtil::applyExecUpdate(*it);
        }
        for (HandleList2048::iterator it = m_updateObj.begin(); it != m_updateObj.end(); ++it) {
            GfObjUtil::applyExecUpdate(*it);
        }
    } else if (gev == 6) {
        m_suspendUpdate = false;
        for (HandleList::iterator it = m_loadingObj.begin(); it != m_loadingObj.end(); ++it) {
            GfObjUtil::applyExecUpdate(*it);
        }
        for (HandleList2048::iterator it = m_updateObj.begin(); it != m_updateObj.end(); ++it) {
            GfObjUtil::applyExecUpdate(*it);
        }
    }
}

void GfObjManager::enterStayObject(GF_OBJ_HANDLE* handle) {
    if (handle == reinterpret_cast<GF_OBJ_HANDLE*>(-1)) {
        return;
    }
    GfObjAcc acc(handle);
    if (acc.testFlag(8)) {
        acc.setFlag(9, true);
        s_pThis->checkLoadingAndCreate(handle);
    }
}

GfObjManager::~GfObjManager() {
    s_pThis = nullptr;
}

void GfObjManager::requestDestroyAll() {
    for (HandleList::iterator it = m_loadingObj.begin(); it != m_loadingObj.end(); ++it) {
        GfObjUtil::destroy(*it);
    }
    for (HandleList2048::iterator it = m_updateObj.begin(); it != m_updateObj.end(); ++it) {
        GfObjUtil::destroy(*it);
    }
}

bool GfObjManager::isValidMultiBind(GF_OBJ_HANDLE*, unsigned int id) const {
    if (id == 0) {
        return true;
    }
    for (mm::mtl::FixedList<GfAssetMultiBind*, 64>::const_iterator it = m_multiBind.begin(); it != m_multiBind.end(); ++it) {
        if ((*it)->m_id == id) {
            return (*it)->isValid();
        }
    }
    return false;
}

void GfObjManager::setStateDestroy(GF_OBJ_HANDLE* handle) {
    setObjState(handle, 3);
    m_destroyObj.push_back(handle);
}

void GfObjManager::callGfObjListener(IGfObjListener::OBJEVT evt, GF_OBJ_HANDLE* handle) {
    unsigned int objType = GfObjUtil::getObjType(handle);
    for (mm::mtl::FixedList<ObjListener, 256>::iterator it = m_aListenerObj.begin(); it != m_aListenerObj.end(); ++it) {
        if ((*it).m_evt == 0 || (*it).m_evt == evt) {
            (*it).m_listener->listenerGfObj(evt, handle, objType);
        }
    }
}

void GfObjManager::addListener(IGfObjListener* listener, IGfObjListener::OBJEVT evt) {
    ObjListener entry;
    entry.m_listener = listener;
    entry.m_evt = evt;
    m_aListenerObj.push_back(entry);
}

void GfObjManager::removeListener(IGfObjListener* listener) {
    for (mm::mtl::FixedList<ObjListener, 256>::iterator it = m_aListenerObj.begin(); it != m_aListenerObj.end(); ++it) {
        if ((*it).m_listener == listener) {
            m_aListenerObj.erase(it);
            return;
        }
    }
}

GF_OBJ_HANDLE* GfObjManager::getExistFixedObj(int index) const {
    if (static_cast<unsigned int>(index) < 0x100 && m_objInfo.isUsed(index)) {
        return m_objInfo[index].m_handle;
    }
    return reinterpret_cast<GF_OBJ_HANDLE*>(-1);
}
}  // namespace gf

// instantiated for gf::GfObjManager::removeListener (not written yet)
template mm::mtl::FixedList<gf::GfObjManager::ObjListener, 256>::iterator mm::mtl::FixedList<gf::GfObjManager::ObjListener, 256>::erase(mm::mtl::FixedList<gf::GfObjManager::ObjListener, 256>::iterator);

namespace gf {

void GfObjManager::destroyAllObj(bool flag) {
    for (HandleList::iterator it = m_loadingObj.begin(); it != m_loadingObj.end(); ++it) {
        GfObjAcc acc(*it);
        if (!flag || acc.getType() != 1) {
            GfObjUtil::destroy(*it);
        }
    }
    for (HandleList2048::iterator it = m_updateObj.begin(); it != m_updateObj.end(); ++it) {
        GfObjAcc acc(*it);
        if (!flag || acc.getType() != 1) {
            GfObjUtil::destroy(*it);
        }
    }
}

void GfObjManager::destroyLayerObj(unsigned int layer) {
    for (HandleList::iterator it = m_loadingObj.begin(); it != m_loadingObj.end(); ++it) {
        if (GfObjUtil::getObjLayer(*it) == layer) {
            GfObjUtil::destroy(*it);
        }
    }
    for (HandleList2048::iterator it = m_updateObj.begin(); it != m_updateObj.end(); ++it) {
        if (GfObjUtil::getObjLayer(*it) == layer) {
            GfObjUtil::destroy(*it);
        }
    }
}

GfAssetMultiBind* GfObjManager::getAssetMultiBind(unsigned int id) const {
    for (mm::mtl::FixedList<GfAssetMultiBind*, 64>::const_iterator it = m_multiBind.begin(); it != m_multiBind.end(); ++it) {
        if ((*it)->m_id == id) {
            return *it;
        }
    }
    return nullptr;
}

void GfObjManager::setMultiBind(GF_OBJ_HANDLE* handle, unsigned int id, unsigned int objNum, bool flag) {
    GFOBJ_INFO* info = getObjInfo(handle);
    GfAssetMultiBind* bind = getAssetMultiBind(id);
    if (bind == nullptr) {
#line 1235
        bind = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfAssetMultiBind(id, flag);
        m_multiBind.push_back(bind);
    }
    bind->m_objNum = objNum;
    bind->bind(handle);
    info->m_multiBindUniqId = id;
}

const mm::mtl::FixedList<GF_OBJ_HANDLE*, 32>* GfObjManager::getMultiBindList(GF_OBJ_HANDLE* handle) const {
    GFOBJ_INFO* info = getObjInfo(handle);
    if (info->m_multiBindUniqId != 0) {
        for (mm::mtl::FixedList<GfAssetMultiBind*, 64>::const_iterator it = m_multiBind.begin(); it != m_multiBind.end(); ++it) {
            GfAssetMultiBind* bind = *it;
            if (bind->m_id == info->m_multiBindUniqId) {
                return bind->m_flag ? nullptr : &bind->m_bindObj;
            }
        }
    }
    return nullptr;
}
}  // namespace gf

// instantiated for gf::GfObjManager::checkTerminate (not written yet)
template mm::mtl::FixedList<gf::GfAssetMultiBind*, 64>::iterator mm::mtl::FixedList<gf::GfAssetMultiBind*, 64>::erase(mm::mtl::FixedList<gf::GfAssetMultiBind*, 64>::iterator);

namespace gf {

void GfObjManager::addFollowObj(GF_OBJ_HANDLE* handle) {
    if (m_followObj.find(handle) == m_followObj.end()) {
        m_followObj.push_back(handle);
    }
}

void GfObjManager::addDestroyObj(GF_OBJ_HANDLE* handle, bool flag) {
    GfObjAcc acc(handle);
    if (acc.m_obj == nullptr) {
        return;
    }
    if (m_destroyRequestObj.find(handle) != m_destroyRequestObj.end()) {
        return;
    }
    if (m_destroyObj.find(handle) != m_destroyObj.end()) {
        return;
    }
    m_destroyRequestObj.push_back(handle);
    GfAssetManager::isReload(acc.getAssetHandle());
    if (!acc.isRebuild()) {
        checkDeleteFollowObj(handle);
    }
    if (flag) {
        GfObjAcc bound(handle);
        if (bound.m_obj != nullptr) {
            for (mm::mtl::FixedList<GfAssetMultiBind*, 64>::iterator it = m_multiBind.begin(); it != m_multiBind.end(); ++it) {
                GfAssetMultiBind* bind = *it;
                if (bind->m_id == bound.getMultiBindUniqId()) {
                    if (bind != nullptr && !bind->m_flag) {
                        for (mm::mtl::FixedList<GF_OBJ_HANDLE*, 32>::iterator obj = bind->m_bindObj.begin(); obj != bind->m_bindObj.end(); ++obj) {
                            GfObjUtil::destroy(*obj);
                        }
                    }
                    return;
                }
            }
        }
    }
}

void GfObjManager::checkDeleteFollowObj(GF_OBJ_HANDLE* handle) {
    GfObjAcc acc(handle);
    GFOBJ_INFO* info = getObjInfo(handle);
    bool reload = GfAssetManager::isReload(acc.getAssetHandle());
    for (mm::mtl::FixedList<GF_OBJ_HANDLE*, 256>::iterator it = m_followObj.begin(); it != m_followObj.end(); ++it) {
        GFOBJ_INFO* follow = getObjInfo(*it);
        if (follow->m_subHandle == handle && info->m_obj != GfObjUtil::getParentObj(follow->m_obj) && !reload) {
            GfObjUtil::destroy(*it);
        }
    }
}

bool GfObjManager::getFollowObj(ResultList& list, GF_OBJ_HANDLE* handle) {
    for (mm::mtl::FixedList<GF_OBJ_HANDLE*, 256>::iterator it = m_followObj.begin(); it != m_followObj.end(); ++it) {
        GFOBJ_INFO* info = getObjInfo(*it);
        if (info->m_subHandle == handle) {
            list.push_back(*it);
        }
    }
    return static_cast<int>(list.size()) > 0;
}

void GfObjManager::setStateUpdate(GF_OBJ_HANDLE* handle) {
    setObjState(handle, 2);
    m_updateObj.push_back(handle);
    m_firstObj.push_back(handle);
}
}  // namespace gf

// instantiated for gf::GfObjManager::checkTerminate (not written yet)
template mm::mtl::FixedList<gf::GF_OBJ_HANDLE*, 2048>::iterator mm::mtl::FixedList<gf::GF_OBJ_HANDLE*, 2048>::erase(mm::mtl::FixedList<gf::GF_OBJ_HANDLE*, 2048>::iterator);

namespace gf {

bool GfObjManager::isExistLayerObj(unsigned int layer) const {
    for (HandleList::const_iterator it = m_loadingObj.begin(); it != m_loadingObj.end(); ++it) {
        if (GfObjUtil::getObjLayer(*it) == layer) {
            return true;
        }
    }
    for (HandleList2048::const_iterator it = m_updateObj.begin(); it != m_updateObj.end(); ++it) {
        if (GfObjUtil::getObjLayer(*it) == layer) {
            return true;
        }
    }
    for (HandleList::const_iterator it = m_destroyObj.begin(); it != m_destroyObj.end(); ++it) {
        if (GfObjUtil::getObjLayer(*it) == layer) {
            return true;
        }
    }
    return false;
}

bool GfObjManager::isExistGfObj(bool flag) const {
    if (!flag) {
        return !m_destroyObj.empty() || !m_loadingObj.empty() || !m_updateObj.empty();
    }
    for (HandleList::const_iterator it = m_loadingObj.begin(); it != m_loadingObj.end(); ++it) {
        GfObjAcc acc(*it);
        if (acc.getType() != 1) {
            return true;
        }
    }
    for (HandleList2048::const_iterator it = m_updateObj.begin(); it != m_updateObj.end(); ++it) {
        GfObjAcc acc(*it);
        if (acc.getType() != 1) {
            return true;
        }
    }
    for (HandleList::const_iterator it = m_destroyObj.begin(); it != m_destroyObj.end(); ++it) {
        GfObjAcc acc(*it);
        if (acc.getType() != 1) {
            return true;
        }
    }
    return false;
}

}  // namespace gf
