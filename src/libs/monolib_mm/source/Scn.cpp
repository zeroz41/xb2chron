#define MM_LIB_FROM_MONOLIB_MM
#include "math.h"
#include "classes/ml/WorkCpu.h"
#include "classes/ml/ScnRender.h"
#include "classes/ml/ScnRenderDrSys.h"
#include "classes/ml/Scn.h"
#include "classes/ml/ScnObjModel.h"
#include "classes/ml/ScnObjCam.h"
#include "classes/ml/DevGraph.h"
#include "classes/ml/ScnRenderDrSys.h"
#include "classes/ml/FileResTh.h"
#include <math.h>
#include "mm/Mat44.h"
#include "ml/AttrTransform.h"
#include "classes/ml/Scn.h"
#include "classes/ml/ScnPoolObj.h"
#include "classes/ml/ScnObjModel.h"
#include "ml/AttrTransform.h"
#include "classes/ml/threadval.h"
#include "classes/ml/ScnDebugManipuObj.h"
#include "classes/ml/ScnDebugManipuRot.h"
#include "classes/ml/ScnDebugManipuTrans.h"
#include "classes/ml/ScnDebugManipu.h"
#include "classes/ml/ScnDebug.h"
#include "classes/ml/ScnObjModel.h"
#include "classes/ml/ScnObjLight.h"
#include "classes/ml/ScnObjCam.h"
#include "classes/ml/ScnObjIBL.h"
#include "classes/ml/Scn.h"
#include "ml/ScnCamUtil.h"
#include "ml/ScnUtil.h"
#include "classes/ml/ScnDebug.h"
#include "classes/ml/ScnDebugManipu.h"
#include "classes/ml/ScnObj.h"
#include "classes/ml/ScnObjClip.h"
#include "classes/ml/ScnObjEnvColi.h"
#include "classes/ml/ScnObjLight.h"
#include "classes/ml/ScnObjCam.h"
#include "classes/ml/ScnObjModel.h"
#include "classes/ml/ScnObjIBLDr.h"
#include "classes/ml/ScnRender.h"
#include "classes/ml/ScnRenderDrSys.h"
#include "classes/ml/Scn.h"
#include "classes/ml/ScnPoolObj.h"
#include "classes/ml/ScnCamMan.h"
#include "classes/ml/WinViewRoot.h"
#include "classes/ml/DebDraw.h"
#include "nn/os.h"
#include "ml/CriticalSection.h"
#include "classes/ml/Thread.h"
#include "classes/ml/ThreadNx.h"
#include "classes/ml/WorkCpu.h"
#include "classes/ml/threadval.h"
#include "classes/ml/ScnDebugManipuObj.h"
#include "classes/ml/ScnObjIBL.h"
#include "classes/ml/ScnDebugManipuRot.h"
#include "classes/ml/ScnDebugManipuTrans.h"
#include "classes/ml/DevClock.h"
#include "ml/EdianUtil.h"
#include "ml/TimeCount.h"
#include "ml/WorkUtil.h"
#include "mtl/MemManager.h"
#include "mm/mtl/FixStr.h"
#include <string.h>
#include "ml/ScnSetup.h"
#include "ml/MlMem.h"
#include "ml/PathUtil.h"
#include "classes/ml/IScnRender.h"
#include "ml/CamUtil.h"
#include "classes/mm/Sphere.h"

namespace ml {

void ScnDebugManipuRot::update() {}

void ScnDebugManipuTrans::setRadius(float) {}

void ScnDebugManipuTrans::update() {}

void ScnObjCam::renderDebug(ml::DebDraw*) {}

bool ScnObjLight::isDisp() const {
    return m_disp;
}

bool ScnObjLight::isOfsMatrix() const {
    return m_ofsMatrix;
}

ScnObjClip::~ScnObjClip() {}

ScnObjEnvColi::~ScnObjEnvColi() {}

void ScnObjModel::setDelete() {
    m_delete = true;
}

void ScnObjModel::setFrameSpd(float spd) {
    m_frameSpd = spd;
}

// Switch 2's read the render thread's copy (0x7100BBDA20, 0x7100BBDA30)
bool ScnObjModel::isDisp() const {
    return m_info.m_render->m_value.m_flags.m_disp;
}

bool ScnObjModel::isClip() const {
    return m_info.m_render->m_value.m_flags.m_clip;
}

ScnObjModel::FLAGS* ScnObjModel::fn_7100BBD8E0(bool cpu) {
    return &(cpu ? m_info.m_cpu : m_info.m_render)->m_value.m_flags;
}

ScnObjIBL::~ScnObjIBL() {}

bool ScnObjIBL::isDisp() const {
    return m_disp;
}

AttrTransform* ScnObjIBL::fn_7100BBDD60(bool cpu) {
    return &(cpu ? m_info.m_cpu : m_info.m_render)->m_value.m_trans;
}

void ScnObjModel::renderDebug(ml::DebDraw*) {}

ScnPoolObj::ScnPoolObj(Scn* scn) : m_scn(scn), pad_228(0) {
    m_cam.create(10, scn->m_allocHandle);
    m_mdl.create(0x200, scn->m_allocHandle);
    m_list3.create(0x200, scn->m_allocHandle);
    m_lgt.create(16, scn->m_allocHandle);
    m_ibl.create(64, scn->m_allocHandle);
    m_list6.create(8, scn->m_allocHandle);
    m_all.create(0x200, scn->m_allocHandle);
}

ScnPoolObj::~ScnPoolObj() {
    m_cs0.lock();
    m_cs0.unlock();
    release(1);
    release(2);
    release(3);
    release(4);
    release(5);
    release(6);
    for (reslist<ScnObj*>::iterator it = m_all.begin(); it != m_all.end(); ++it) {
        delete *it;
    }
}

template <>
threadval<ScnDebugManipuObj::RENDER_INFO>::threadval() {
    initialize(1);
}

ScnDebugManipuObj::~ScnDebugManipuObj() {}

ScnRender::~ScnRender() {}

Scn::Scn(const ScnSetup* setup)
    : m_pool(nullptr), m_camMan(nullptr), m_debug(nullptr), m_renderDrSys(nullptr), pad_40(false), pad_60(0),
      m_moved(false), m_grpHandle(-1), m_renderCBNum(0), pad_DF8(false), m_renderStop(false) {
    m_allocHandle = mtl::ALLOC_HANDLE();
    mtl::ALLOC_HANDLE parent = setup->pad_c;
    if (parent.m_handle == 0) {
        parent = MlMem::getProductMem();
    }
    mm::mtl::FixStr<64> name;
    name.format("Scn(%s)", setup->m_name.m_str);
    if (name.length() >= 32) {
        name = "Scn";
    }
    // Switch 2 passes "" (lbl_7100C0A041) where 2.0.0 passed the heap name built above
    m_allocHandle = mtl::MemManager::create(parent, setup->pad_8, "", true, "no name", 0);
    m_cs = new (m_allocHandle, nullptr, 0) CriticalSection;
    m_entryResCs = new (m_allocHandle, nullptr, 0) CriticalSection;
    m_setup = *setup;
    for (int i = 0; i < 10; i++) {
        m_debDraw[i].pad_0 = i;
        m_debDraw[i].m_prio = static_cast<SCNPRIO_CB>(-1);
    }
    m_grpHandle = WorkCpu::createGroupHandle(1);
    WorkCpu::entryJobThread(m_grpHandle, thUpAfter, 0xF, this, nullptr, static_cast<CPUID>(1), true, false);
    WorkCpu::entryAutoExecGrp(m_grpHandle, static_cast<CPUID>(1), 0xF);
    init();
}

// defined after Scn::Scn: the original's string section for this unit starts with "Scn(%s)" (Scn::Scn loads it
// with nop; adr), which needs Scn::Scn to emit its strings before this constructor's ".wismt"
// SW2 (0x7100BBD400): the flags are the calculation copy's; it sets bit 8 first, clears them with the transform
// and ends with bits 0, 1, 4 and 6
ScnObjModel::ScnObjModel(Scn* scn, const char* name) : ScnObj(scn, 1), m_frameSpd(1.0f), m_unkValue(1.0f) {
    m_info.m_cpu->m_value.m_flags.pad_bit8 = true;
    if (name != nullptr) {
        m_mdlName = name;
        int dot = m_mdlName.findLast('.');
        if (dot != -1 && m_mdlName.m_nLen > dot) {
            m_mdlName.m_str[dot] = '\0';
            m_mdlName.m_nLen = dot;
        }
        m_mdlName += ".wismt";
    }
    m_info.m_cpu->m_value.m_trans.clear();
    m_info.m_cpu->m_value.m_flags = FLAGS();
    m_info.setCopy();
    mm::Vec3& ofs = m_offsetInfo.m_cpu->m_value.m_ofs;
    ofs.x = 0.0f;
    ofs.y = 0.0f;
    ofs.z = 0.0f;
    m_offsetInfo.setCopy();
    FLAGS& flags = m_info.m_cpu->m_value.m_flags;
    flags.m_disp = true;
    flags.m_clip = true;
    flags.m_warp = true;
    flags.m_unkFlag6 = true;
}

unsigned int Scn::thUpAfter(void* scn, void*) {
    Scn* pScn = static_cast<Scn*>(scn);
    for (int i = 0; i < pScn->m_renderCBNum; i++) {
        RENDER_CB& cb = pScn->m_renderCB[i];
        if (cb.m_after) {
            DebDraw::setCurrentPrio(cb.m_prio);
            cb.m_render->cbRenderAfter(pScn, cb.m_prio);
            DebDraw::setCurrentPrio(-1);
        }
    }
    return 0;
}

void Scn::init() {
    mtl::ALLOC_HANDLE mem = m_allocHandle;
    m_debug = new (mem, nullptr, 0) ScnDebug(this, mem);
    m_pool = new (mem, nullptr, 0) ScnPoolObj(this);
    m_camMan = new (mem, nullptr, 0) ScnCamMan(this);
}

Scn::~Scn() {
    term();
}

void Scn::term() {
    if (m_grpHandle != -1) {
        WorkCpu::removeAutoExecGrp(m_grpHandle);
        WorkCpu::releaseGroupHandle(m_grpHandle);
        m_grpHandle = -1;
    }
    if (m_pool != nullptr) {
        delete m_pool;
        m_pool = nullptr;
    }
    WorkCpu::runThread(WorkCpu::getRenderCPUID(), thRenderKillTerminate, this, nullptr, nullptr, true);
    if (m_camMan != nullptr) {
        delete m_camMan;
        m_camMan = nullptr;
    }
    if (m_debug != nullptr) {
        delete m_debug;
        m_debug = nullptr;
    }
    for (FileResTh** it = m_entryRes.begin(); it != m_entryRes.end(); ++it) {
        if (*it != nullptr) {
            (*it)->Release();
            *it = nullptr;
        }
    }
    m_entryRes.clear();
    if (m_cs != nullptr) {
        delete m_cs;
        m_cs = nullptr;
    }
    if (m_entryResCs != nullptr) {
        delete m_entryResCs;
        m_entryResCs = nullptr;
    }
    if (m_allocHandle.m_handle != 0) {
        mtl::MemManager::erase(m_allocHandle);
        m_allocHandle = mtl::ALLOC_HANDLE();
    }
}

FileResTh* Scn::allocEntryRes(const char* path) {
    CS cs(*m_entryResCs);
    for (FileResTh** it = m_entryRes.begin(); it != m_entryRes.end(); ++it) {
        mm::mtl::FixStr<128> name;
        (*it)->GetName(name);
        if (strcmp(name.m_str, PathUtil::getFilePtrFromPath(path)) == 0) {
            (*it)->AddRef();
            return *it;
        }
    }
    return nullptr;
}

void Scn::addRenderCB(IScnRender* render, SCNPRIO_CB prio, bool after, bool flag) {
    RENDER_CB cb;
    cb.m_render = render;
    cb.m_prio = prio;
    cb.pad_c = flag;
    cb.m_after = after;
    cb.m_removed = false;
    m_addRenderCB.push_back(cb);
}

void Scn::removeRenderCB(IScnRender* render) {
    Scn* scn = PtrSingleton<Scn>::sys();
    if (scn == nullptr) {
        return;
    }
    RENDER_CB cb;
    cb.m_render = render;
    scn->m_removeRenderCB.push_back(cb);
    for (int i = 0; i < scn->m_renderCBNum; i++) {
        if (scn->m_renderCB[i].m_render == render) {
            scn->m_renderCB[i].m_removed = true;
            break;
        }
    }
}

ScnObjModel* Scn::createMdl(const void* resource, const char* name, int arg) {
    ScnObjModel* mdl = m_renderDrSys->createMdl(this, resource, name, arg);
    if (mdl != nullptr) {
        mdl->setAlwaysTexStm(!m_setup.pad_44);
    }
    return mdl;
}

ScnObj* Scn::createLgt(const void* resource, int arg) {
    return m_renderDrSys->createLgt(this, resource, arg);
}

ScnObjIBL* Scn::createIBL(const void* resource, int arg) {
    return m_renderDrSys->createIBL(this, resource, arg);
}

void Scn::releaseItem(ScnObj* item) {
    if (item != nullptr) {
        m_pool->release(item);
    }
}

// inline: SW2 keeps no copy of its own, Scn::setView (0x7100BB1650) inlines it
inline void ScnCamMan::setView(WinView* view, int index) {
    if (m_views[index] != -1 && m_views[index] != view->m_wid) {
        WinView* old = WinViewRoot::getView(m_views[index]);
        if (old != nullptr) {
            old->detachWorkEvent(m_scn);
        }
    }
    view->attachWorkEvent(m_scn, false);
    m_views[index] = view->m_wid;
}

void Scn::setView(WinView* view, int index) {
    m_camMan->setView(view, index);
}

WinView* Scn::getView(int index) {
    return m_camMan->getView(index);
}

void Scn::move() {
    for (int i = 0; i < m_renderCBNum; i++) {
        RENDER_CB& cb = m_renderCB[i];
        if (!cb.m_removed) {
            cb.m_render->cbPreUpdate(this, cb.m_prio);
        }
    }
    m_camMan->update();
    m_pool->update();
    if (!m_moved) {
        m_moved = true;
        if (m_renderDrSys != nullptr) {
            m_renderDrSys->update();
        }
    }
}

void Scn::callbackToListener(SCNCB type) {
    for (int i = 0; i < m_renderCBNum; i++) {
        RENDER_CB& cb = m_renderCB[i];
        if (cb.m_removed) {
            continue;
        }
        switch (type) {
        case 0:
            cb.m_render->cbPreUpdate(this, cb.m_prio);
            break;
        case 1:
            DevGraph::cmdOpenDisplayList(0);
            if (!cb.m_after) {
                cb.m_render->cbRenderAfter(this, cb.m_prio);
            }
            if (m_debDraw[0].m_prio == cb.m_prio) {
                DebDraw::flushPrio(-2, getCam(-1)->m_info.m_render->m_value.m_proj,
                                   getCam(-1)->m_info.m_render->m_value.m_transform.m_worldMat);
            }
            DevGraph::cmdCloseDisplayList();
            break;
        case 2:
            cb.m_render->cbManipuPickOn(this, cb.m_prio);
            break;
        case 3:
            cb.m_render->cbManipuPickOff(this, cb.m_prio);
            break;
        case 4:
            cb.m_render->cbManipuPickMove(this, cb.m_prio);
            break;
        }
    }
}

void ScnCamMan::update() {
    WinView* view = getView(-1);
    if (view != nullptr) {
        ScnObjCam* cam = getCam(-1);
        mm::Pnt<int> size = view->getClientSize(false);
        ScnObjCam::RENDER_INFO* info = &cam->m_info.m_cpu->m_value;
        if (info->m_size != size) {
            info->m_size.x = size.x;
            info->m_size.y = size.y;
            float aspect = 1.0f;
            if (size.x != 0 && size.y != 0) {
                aspect = static_cast<float>(size.x) / static_cast<float>(size.y);
            }
            info->m_aspect = aspect;
            cam->updateViewMatrix(false);
        }
    }
}

ScnCamMan::ScnCamMan(Scn* scn) : m_scn(scn), m_curCam(0), m_useFixedSize(false) {
    for (int i = 0; i < 10; i++) {
        m_views.push_back(-1);
    }
    for (int i = 0; i < 10; i++) {
        ScnObjCam::create(m_scn, i);
    }
    m_fixedSize = mm::Pnt<int>(1280, 720);
}

void ScnPoolObj::apply() {
    CS cs(m_cs0);
    for (reslist<ScnObj*>::iterator it = m_cam.begin(); it != m_cam.end(); ++it) {
        (*it)->apply();
    }
    for (reslist<ScnObj*>::iterator it = m_lgt.begin(); it != m_lgt.end(); ++it) {
        (*it)->apply();
    }
    for (reslist<ScnObj*>::iterator it = m_ibl.begin(); it != m_ibl.end(); ++it) {
        (*it)->apply();
    }
    for (reslist<ScnObj*>::iterator it = m_mdl.begin(); it != m_mdl.end();) {
        ScnObj* obj = *it++;
        if (!obj->m_delete) {
            obj->apply();
        }
    }
}

ScnCamMan::~ScnCamMan() {
    for (unsigned int i = 0; i < m_views.size(); i++) {
        WinView* view = WinViewRoot::getView(*m_views.at(i));
        if (view != nullptr) {
            view->detachWorkEvent(m_scn);
        }
    }
}

ScnObjCam* ScnPoolObj::getCam(const WinView* view) {
    if (view != nullptr) {
        for (reslist<ScnObj*>::iterator it = m_cam.begin(); it != m_cam.end(); ++it) {
            ScnObjCam* cam = static_cast<ScnObjCam*>(*it);
            if (m_scn->getView(cam->m_index) == view) {
                return cam;
            }
        }
    }
    return nullptr;
}

Scn* Scn::create(const ScnSetup* setup) {
    ScnSetup defaultSetup;
    if (setup == nullptr) {
        setup = &defaultSetup;
    }
    Scn* scn = new (WorkUtil::getWorkMem(), nullptr, 0) Scn(setup);
    if (scn != nullptr) {
        scn->addRef();
    }
    return scn;
}

ScnObjCam* ScnObjCam::create(Scn* scn, int index) {
    if (!scn->m_pool->isValidInsert(2)) {
        return nullptr;
    }
    mm::mtl::FixStr<32> name;
    name.format("Camera%d", index);
    ScnObjCam* cam = new (scn->m_allocHandle, nullptr, 0) ScnObjCam(scn, name.m_str);
    cam->m_index = index;
    cam->setDefault();
    scn->m_pool->insert(cam);
    return cam;
}

bool ScnPoolObj::isValidInsert(unsigned short type) const {
    CS cs(m_cs);
    const reslist<ScnObj*>* list = getList(type);
    return list->m_capacity > list->size();
}

bool ScnPoolObj::isExistLgtEnv() const {
    CS cs(m_cs);
    bool exist = false;
    for (reslist<ScnObj*>::iterator it = m_lgt.begin(); it != m_lgt.end(); ++it) {
        exist |= static_cast<ScnObjLight*>(*it)->isEnv();
    }
    return exist;
}

bool ScnPoolObj::insert(ScnObj* item) {
    CS cs(m_cs0);
    if (!isValidInsert(item->m_type)) {
        return false;
    }
    CS listCs(m_cs);
    getList(item->m_type)->push_back(item);
    return true;
}

ScnObjClip::ScnObjClip(Scn* scn) : ScnObj(scn, 6), m_name("clipList") {}

ScnObjEnvColi::ScnObjEnvColi(Scn* scn) : ScnObj(scn, 6), m_name("envColi") {}

ScnRender::ScnRender(Scn* scn) : m_scn(scn) {}

const char* ScnObjCam::getName() const {
    return m_name.m_str;
}

const char* ScnObjClip::getName() const {
    return m_name.m_str;
}

bool ScnRender::attachModel(ScnObjModel*) {
    return false;
}

ScnObjModel* ScnRender::createMdl(Scn*, const void*, const char*, int) {
    return nullptr;
}

ScnObj* ScnRender::createLgt(Scn*, const void*, int) {
    return nullptr;
}

// the base renderer has no loop count to wait for (ScnRenderDrSys asks DrMan::loopCnt)
bool ScnRender::applyLoopCnt() {
    return true;
}

ScnDebug::ScnDebug(Scn* scn, mtl::ALLOC_HANDLE mem) : m_scn(scn), m_manipu(nullptr), pad_20(-1), pad_28(0), pad_30(true) {
    m_manipu = new (mem, nullptr, 0) ScnDebugManipu(scn);
}

ScnDebugManipu::ScnDebugManipu(Scn* scn) : m_scn(scn), m_obj(nullptr), m_disp(true) {}

ScnDebugManipu* ScnDebug::getManipulator() {
    return m_manipu;
}

void ScnDebug::setManipulatorTrans(const mm::Mat44* mtx, const mm::Vec3* pos) {
    m_manipu->createTrans(mtx, pos);
}

void ScnDebugManipu::createTrans(const mm::Mat44* mtx, const mm::Vec3* pos) {
    CS cs(m_cs);
    clear();
    m_obj = new (MlMem::getProductMem(), nullptr, 0) ScnDebugManipuTrans(m_scn, mtx, pos);
    setDisp(m_disp);
}

void ScnDebug::setManipulatorRot(const mm::Mat44* mtx, const mm::Vec3* pos) {
    m_manipu->createRot(mtx, pos);
}

void ScnDebugManipu::createRot(const mm::Mat44* mtx, const mm::Vec3* pos) {
    CS cs(m_cs);
    clear();
    m_obj = new (MlMem::getProductMem(), nullptr, 0) ScnDebugManipuRot(m_scn, mtx, pos);
    setDisp(m_disp);
}

AttrTransform* ScnObjModel::getTrans(bool cpu) {
    return &(cpu ? m_info.m_cpu : m_info.m_render)->m_value.m_trans;
}

const AttrTransform* ScnObjModel::getTrans(bool cpu) const {
    return &(cpu ? m_info.m_cpu : m_info.m_render)->m_value.m_trans;
}

const ScnObjModel::FLAGS* ScnObjModel::fn_7100BBD9C0(bool cpu) const {
    return &(cpu ? m_info.m_cpu : m_info.m_render)->m_value.m_flags;
}

void ScnObjModel::fn_7100BBDA00(bool on) {
    if (on) {
        m_info.m_state.m_flags |= 2;
    } else {
        m_info.m_state.m_flags &= ~2;
    }
}

void ScnObjModel::tail() {
    FLAGS& flags = m_info.m_cpu->m_value.m_flags;
    const FLAGS& render = m_info.m_render->m_value.m_flags;
    if (flags.m_disp != render.m_dispReq) {
        flags.m_disp = render.m_dispReq;
    }
}

template <>
void threadval<ScnObjModel::RENDER_INFO>::VALUE::fn_7100BBFCE0(VALUE* dst) const {
    memcpy(&dst->m_value.m_trans, &m_value.m_trans, sizeof(AttrTransform));
    dst->m_value.m_flags = m_value.m_flags;
    dst->m_value.m_reserved144 = m_value.m_reserved144;
}

template <>
void threadval<ScnObjModel::RENDER_INFO>::VALUE::fn_7100147910() {
    m_value.m_flags.m_warp = false;
    if (m_value.m_reserved144) {
        m_value.m_reserved144 = false;
        m_value.m_flags.m_unkFlag9 = false;
    }
}

mm::Vec3& ScnObjModel::getOffsetInfo(bool cpu) {
    return (cpu ? m_offsetInfo.m_cpu : m_offsetInfo.m_render)->m_value.m_ofs;
}

void ScnObjModel::setDisp(bool on) {
    FLAGS& flags = m_info.m_cpu->m_value.m_flags;
    if (on) {
        flags.m_dispReq = true;
    } else {
        flags.m_dispReq = false;
    }
}

void ScnObjModel::setClip(bool on) {
    FLAGS& flags = m_info.m_cpu->m_value.m_flags;
    if (on) {
        flags.m_clip = true;
    } else {
        flags.m_clip = false;
    }
}

ScnObjLight::ScnObjLight(Scn* scn) : ScnObj(scn, 4) {
    m_disp = false;
    m_ofsMatrix = false;
    pad_bits = 0;
    m_info.m_cpu->m_value.m_trans.clear();
    m_info.setCopy();
    m_disp = true;
}

AttrTransform* ScnObjLight::getTrans(bool cpu) {
    return &(cpu ? m_info.m_cpu : m_info.m_render)->m_value.m_trans;
}

const mm::Plane& ScnObjCam::getPlaneGbl(unsigned int index, bool cpu) const {
    // the bank's copy as threadval keeps it (a RENDER_INFO pointer would add a null test SW2 does not have)
    const RENDER_INFO* info = &(cpu ? m_info.m_cpu : m_info.m_render)->m_value;
    return info->m_planeGbl[index];
}

void ScnObjCam::setCopydataCam(bool) {}

// Proposed names, not the original's: the symbols leave them unnamed (lbl_71009C7E40, lbl_71009C7E50)
static const mm::Vec3 s_defaultEye(0.0f, 5.0f, 20.0f);
static const mm::Vec3 s_defaultTarget(0.0f, 0.0f, 0.0f);

inline void ScnObjCam::RENDER_INFO::initialize() {
    m_fov = 40.0f;
    m_near = 0.1f;
    m_far = 80000.0f;
    m_dist = 4.0f;
    m_invTan = 1.0f;
    m_target = s_defaultTarget;
    m_nearExtent[0] = 0.0f;
    m_nearExtent[1] = 0.0f;
    m_nearExtent[2] = 0.0f;
    m_nearExtent[3] = 0.0f;
    m_aspect = static_cast<float>(DevGraph::getRootWidth()) / static_cast<float>(DevGraph::getRootHeight());
    m_transform.clear();
    m_transform.m_flags |= 0x18;
    int width = DevGraph::getRootWidth();
    int height = DevGraph::getRootHeight();
    m_size.x = width;
    m_size.y = height;
    m_reserved38D = false;
}

ScnObjCam::ScnObjCam(Scn* scn, const char* name)
    : ScnObj(scn, 2), m_index(-1), m_name(name), m_changed(false), m_controller(nullptr) {
    m_info.m_cpu->m_value.initialize();
    m_info.m_render->m_value.initialize();
    updateViewMatrix(false);
    DevGraph::getPers(m_info.m_cpu->m_value.m_proj, m_info.m_render->m_value.m_fov, m_info.m_render->m_value.m_near, m_info.m_render->m_value.m_far);
    setDefault();
    m_info.setCopy();
    m_reservedTransform.clear();
    m_reserved17CC = 0;
}

void ScnObjCam::setDefault() {
    setLookAt(s_defaultEye, s_defaultTarget, 0.0f);
    m_info.m_cpu->m_value.m_fov = 40.0f;
    updateViewMatrix(false);
}

ScnObjCam::~ScnObjCam() {
    if (m_controller != nullptr) {
        delete m_controller;
        m_controller = nullptr;
    }
}

void ScnObjCam::updateFovNearFar() {
    RENDER_INFO& info = m_info.m_cpu->m_value;
    info.m_invTan = 1.0f / tanf(info.m_fov * 0.0174532924f * 0.5f);
    float extent = -info.m_near / info.m_invTan;
    info.m_nearExtent[0] = extent;
    info.m_nearExtent[1] = -extent;
    info.m_nearExtent[2] = extent * info.m_aspect;
    info.m_nearExtent[3] = info.m_aspect * -extent;
}

void ScnObjCam::setDist(const float& dist) {
    RENDER_INFO* info = &m_info.m_cpu->m_value;
    info->m_dist = dist;
    const mm::Mat44& rot = info->m_transform.m_worldMat;
    mm::Vec3 offset(0.0f, 0.0f, dist);
    info->m_transform.m_pos =
        mm::Vec3(offset.x * rot.m[0][0] + offset.y * rot.m[1][0] + offset.z * rot.m[2][0],
                 offset.x * rot.m[0][1] + offset.y * rot.m[1][1] + offset.z * rot.m[2][1],
                 offset.x * rot.m[0][2] + offset.y * rot.m[1][2] + offset.z * rot.m[2][2]) +
        info->m_target;
    info->m_transform.m_flags |= 0x10;  // Switch 2 marks the moved position (the bit setDefault sets with 0x8)
    updateViewMatrix(true);
}

void ScnObjCam::apply() {
    RENDER_INFO* info = &m_info.m_render->m_value;
    const mm::Rect<int>& viewport = DevGraph::getViewport();
    if (viewport.w != 0 && viewport.h != 0) {
        info->m_aspect = static_cast<float>(viewport.w) / static_cast<float>(viewport.h);
    } else {
        info->m_aspect = 1.0f;
    }
    if (m_scn->m_renderDrSys != nullptr) {
        m_scn->m_renderDrSys->applyCamera(this);
    }
}

void Scn::setDebDraw(SCNCAM cam, SCNPRIO_CB prio) {
    m_debDraw[cam].m_prio = prio;
}

void Scn::renderStop() {
    m_renderStop = true;
}

bool ScnCamUtil::getScreenPos(mm::Vec3& out, const ScnObjCam* cam, const mm::Vec3& pos) {
    return getScreenPos(out, cam, false, pos);
}

// the result is false when pos is behind the near plane; out stays unwritten when it is on the camera's plane
bool ScnCamUtil::getScreenPos(mm::Vec3& out, const ScnObjCam* cam, bool cpu, const mm::Vec3& pos) {
    bool result = false;
    if (cam == nullptr) {
        return false;
    }
    const mm::Mat44& view = (cpu ? cam->m_info.m_cpu : cam->m_info.m_render)->m_value.m_transform.m_viewMat;
    mm::Vec3 p = pos;
    float z = p.x * view.m[0][2] + p.y * view.m[1][2] + p.z * view.m[2][2] + view.m[3][2];
    if (::fabsf(z) < 1e-6f) {
        out.x = static_cast<float>((cpu ? cam->m_info.m_cpu : cam->m_info.m_render)->m_value.m_size.x) * 0.5f;
        out.y = static_cast<float>((cpu ? cam->m_info.m_cpu : cam->m_info.m_render)->m_value.m_size.y) * 0.5f;
        out.z = 0.0f;
        return false;
    }
    float y = p.x * view.m[0][1] + p.y * view.m[1][1] + p.z * view.m[2][1] + view.m[3][1];
    float x = p.x * view.m[0][0] + p.y * view.m[1][0] + p.z * view.m[2][0] + view.m[3][0];
    if (z >= -(cpu ? cam->m_info.m_cpu : cam->m_info.m_render)->m_value.m_near) {
        result = false;
    } else {
        result = true;
    }
    const mm::Mat44& proj = (cpu ? cam->m_info.m_cpu : cam->m_info.m_render)->m_value.m_frustum;
    float px = x * proj.m[0][0] + y * proj.m[1][0] + z * proj.m[2][0] + proj.m[3][0];
    float py = x * proj.m[0][1] + y * proj.m[1][1] + z * proj.m[2][1] + proj.m[3][1];
    float pz = x * proj.m[0][2] + y * proj.m[1][2] + z * proj.m[2][2] + proj.m[3][2];
    float pw = x * proj.m[0][3] + y * proj.m[1][3] + z * proj.m[2][3] + proj.m[3][3];
    out.x = px / pw / (cpu ? cam->m_info.m_cpu : cam->m_info.m_render)->m_value.m_aspect;
    out.y = py / pw * (cpu ? cam->m_info.m_cpu : cam->m_info.m_render)->m_value.m_aspect;
    out.z = pz / pw;
    out.x = (1.0f - out.x) * (static_cast<float>((cpu ? cam->m_info.m_cpu : cam->m_info.m_render)->m_value.m_size.x) * 0.5f);
    out.y = (out.y + 1.0f) * (static_cast<float>((cpu ? cam->m_info.m_cpu : cam->m_info.m_render)->m_value.m_size.y) * 0.5f);
    return result;
}

bool ScnCamUtil::fn_7100BB2ED0(mm::Vec3& out, const ScnObjCam* cam, bool cpu, const mm::Vec3& pos,
                              const mm::Pnt<int>& size) {
    bool result = false;
    if (cam == nullptr) {
        return false;
    }
    const mm::Mat44& view = (cpu ? cam->m_info.m_cpu : cam->m_info.m_render)->m_value.m_transform.m_viewMat;
    mm::Vec3 p = pos;
    float z = p.x * view.m[0][2] + p.y * view.m[1][2] + p.z * view.m[2][2] + view.m[3][2];
    if (::fabsf(z) < 1e-6f) {
        out.x = static_cast<float>(size.x) * 0.5f;
        out.y = static_cast<float>(size.y) * 0.5f;
        out.z = 0.0f;
        return false;
    }
    float y = p.x * view.m[0][1] + p.y * view.m[1][1] + p.z * view.m[2][1] + view.m[3][1];
    float x = p.x * view.m[0][0] + p.y * view.m[1][0] + p.z * view.m[2][0] + view.m[3][0];
    if (z >= -(cpu ? cam->m_info.m_cpu : cam->m_info.m_render)->m_value.m_near) {
        result = false;
    } else {
        result = true;
    }
    const mm::Mat44& proj = (cpu ? cam->m_info.m_cpu : cam->m_info.m_render)->m_value.m_frustum;
    float px = x * proj.m[0][0] + y * proj.m[1][0] + z * proj.m[2][0] + proj.m[3][0];
    float py = x * proj.m[0][1] + y * proj.m[1][1] + z * proj.m[2][1] + proj.m[3][1];
    float pz = x * proj.m[0][2] + y * proj.m[1][2] + z * proj.m[2][2] + proj.m[3][2];
    float pw = x * proj.m[0][3] + y * proj.m[1][3] + z * proj.m[2][3] + proj.m[3][3];
    out.x = px / pw / (cpu ? cam->m_info.m_cpu : cam->m_info.m_render)->m_value.m_aspect;
    out.y = py / pw * (cpu ? cam->m_info.m_cpu : cam->m_info.m_render)->m_value.m_aspect;
    out.z = pz / pw;
    out.x = (1.0f - out.x) * (static_cast<float>(size.x) * 0.5f);
    out.y = (out.y + 1.0f) * (static_cast<float>(size.y) * 0.5f);
    return result;
}

// whether the screen line from start to end touches the rectangle: an end inside it, else a crossing with its top,
// right, bottom or left edge
bool ScnUtil::checkLineRect(const mm::Vec3& start, const mm::Vec3& end, const mm::Rect<int>& rect) {
    mm::Pnt<int> p0(static_cast<int>(start.x), static_cast<int>(start.y));
    mm::Pnt<int> p1(static_cast<int>(end.x), static_cast<int>(end.y));
    if (p0.x >= rect.x && p0.x < rect.x + rect.w && p0.y >= rect.y && p0.y < rect.y + rect.h) {
        return true;
    }
    if (p1.x >= rect.x && p1.x < rect.x + rect.w && p1.y >= rect.y && p1.y < rect.y + rect.h) {
        return true;
    }
    {
        mm::Pnt<int> e0(rect.x, rect.y);
        mm::Pnt<int> e1(rect.x + rect.w, rect.y);
        if (isCrossLine(p0, p1, e0, e1)) {
            return true;
        }
    }
    {
        mm::Pnt<int> e0(rect.x + rect.w, rect.y);
        mm::Pnt<int> e1(rect.x + rect.w, rect.y + rect.h);
        if (isCrossLine(p0, p1, e0, e1)) {
            return true;
        }
    }
    {
        mm::Pnt<int> e0(rect.x, rect.y + rect.h);
        mm::Pnt<int> e1(rect.x + rect.w, rect.y + rect.h);
        if (isCrossLine(p0, p1, e0, e1)) {
            return true;
        }
    }
    mm::Pnt<int> e0(rect.x, rect.y);
    mm::Pnt<int> e1(rect.x, rect.y + rect.h);
    return isCrossLine(p0, p1, e0, e1);
}

void ScnDebugManipu::clear() {
    CS cs(m_cs);
    if (m_obj != nullptr) {
        delete m_obj;
        m_obj = nullptr;
    }
}

bool ScnDebugManipu::isPick() const {
    CS cs(m_cs);
    if (m_obj != nullptr) {
        return m_obj->m_pick != 0;
    }
    return false;
}

const AttrTransform* ScnDebugManipu::getTrans(bool cpu) const {
    CS cs(m_cs);
    if (m_obj != nullptr) {
        return &(cpu ? m_obj->m_info.m_cpu : m_obj->m_info.m_render)->m_value.m_trans;
    }
    return nullptr;
}

void ScnDebugManipu::setTrans(const AttrTransform& trans) {
    CS cs(m_cs);
    if (m_obj != nullptr) {
        m_obj->m_info.m_cpu->m_value.m_trans = trans;
        m_obj->m_info.m_cpu->m_value.m_trans.update();
    }
}

ScnDebugManipu::~ScnDebugManipu() {
    clear();
}

ScnDebugManipuRot::ScnDebugManipuRot(Scn* scn, const mm::Mat44* mtx, const mm::Vec3* pos)
    : ScnDebugManipuObj(SCNMANIPU_ROT, scn, mtx, pos), pad_970(0), m_radius(70.0f), m_radiusOuter(80.0f) {}

ScnDebug::~ScnDebug() {
    if (m_manipu != nullptr) {
        delete m_manipu;
        m_manipu = nullptr;
    }
}

bool ScnDebug::isPickManipu() const {
    if (m_manipu != nullptr) {
        return m_manipu->isPick();
    }
    return false;
}

void ScnDebug::clrManipulator() {
    m_manipu->clear();
}

void ScnDebug::cbRenderAfter(Scn*, SCNPRIO_CB) {
    render(DebDraw::get(-1));
}

// not an alias of ScnDebugManipuObj's: the original has its own copy (an empty statement keeps it)
ScnDebugManipuRot::~ScnDebugManipuRot() {
    ;
}

bool ScnDebugManipuRot::checkMouseButtonUp(EventView*) {
    if (!m_disp) {
        return false;
    }
    if (m_pick == 0) {
        return false;
    }
    m_pick = 0;
    return true;
}

void ScnDebugManipuRot::setRadius(float radius) {
    if (radius > 0.0f) {
        m_radius = radius;
        m_radiusOuter = radius + 10.0f;
    } else {
        m_radius = 70.0f;
        m_radiusOuter = 80.0f;
    }
}

bool ScnDebugManipuRot::fn_7100BB6FF0(const mm::Pnt<int>& pos) {
    return fn_7100BB7040(m_scn->getCam(-1), pos) != 0;
}

ScnDebugManipuTrans::ScnDebugManipuTrans(Scn* scn, const mm::Mat44* mtx, const mm::Vec3* pos)
    : ScnDebugManipuObj(SCNMANIPU_TRANS, scn, mtx, pos), m_pickOfs(0, 0), m_axis(7) {}

// not an alias of ScnDebugManipuObj's: the original has its own copy (an empty statement keeps it)
ScnDebugManipuTrans::~ScnDebugManipuTrans() {
    ;
}

bool ScnDebugManipuTrans::checkMouseButtonUp(EventView*) {
    if (!m_disp) {
        return false;
    }
    m_axis = 7;
    if (m_pick == 0) {
        return false;
    }
    m_pick = 0;
    return true;
}

ScnObjIBL::ScnObjIBL(Scn* scn) : ScnObj(scn, 5), m_disp(false), m_reservedBits(0) {
    m_info.m_cpu->m_value.m_trans.clear();
    m_info.setCopy();
    m_disp = true;
}

unsigned int Scn::thRenderKillTerminate(void* scn, void*) {
    Scn* pScn = static_cast<Scn*>(scn);
    if (pScn->m_renderDrSys != nullptr) {
        delete pScn->m_renderDrSys;
        pScn->m_renderDrSys = nullptr;
    }
    return 0;
}

bool ScnUtil::setPerspective(const Scn* scn, DebDraw* draw, const WinView* view) {
    if (WorkCpu::getCurrentCPUID() == WorkCpu::getRenderCPUID()) {
        if (view == nullptr) {
            view = WinView::getView(true);
        }
    } else if (view == nullptr) {
        view = scn->m_camMan->getView(-1);
    }
    ScnObjCam* cam = scn->m_camMan->getCam(view);
    const ScnObjCam::RENDER_INFO& info =
        (WorkCpu::getCurrentCPUID() == WorkCpu::getRenderCPUID() ? cam->m_info.m_render : cam->m_info.m_cpu)->m_value;
    draw->setPerspective(info.m_fov * 0.0174532924f, info.m_near, info.m_far, info.m_transform.m_worldMat, nullptr);
    return true;
}

ScnObjCam* Scn::getCam(int index) {
    if (index == -1 && WorkCpu::getCurrentCPUID() == WorkCpu::getRenderCPUID()) {
        ScnObjCam* cam = m_camMan->getCam(WinView::getView(true));
        if (cam != nullptr) {
            return cam;
        }
    }
    return m_camMan->getCam(index);
}

void Scn::tail() {
    while (!m_addRenderCB.empty()) {
        m_renderCB[m_renderCBNum] = m_addRenderCB.pop_front();
        m_renderCBNum++;
        for (int i = m_renderCBNum - 1; i > 0; i--) {
            if (m_renderCB[i - 1].m_prio > m_renderCB[i].m_prio) {
                RENDER_CB tmp = m_renderCB[i - 1];
                m_renderCB[i - 1] = m_renderCB[i];
                m_renderCB[i] = tmp;
            }
        }
    }
    while (!m_removeRenderCB.empty()) {
        if (m_renderCBNum > 0) {
            IScnRender* render = m_removeRenderCB.front().m_render;
            for (int i = 0; i < m_renderCBNum; i++) {
                if (m_renderCB[i].m_render == render) {
                    for (int j = i; j < m_renderCBNum - 1; j++) {
                        m_renderCB[j] = m_renderCB[j + 1];
                    }
                    m_renderCBNum--;
                    break;
                }
            }
        }
        m_removeRenderCB.pop();
    }
    m_pool->tail();
    if (m_renderDrSys != nullptr) {
        m_renderDrSys->tail();
    }
    m_moved = false;
}

}  // namespace ml
