#define MM_LIB_FROM_XBRD
#include "classes/ml/DrAPCache.h"
#include "classes/ml/DrCalcClipWorkCone.h"
#include "classes/ml/DrCalcClipWorkPlane.h"
#include "classes/ml/DrCalcClipWorkShadowPlane.h"
#include "classes/ml/DrLightObjLocalIBL.h"
#include "classes/ml/DrShdLgtClustered.h"
#include "classes/ml/DrShdLgtHybrid.h"
#include "classes/ml/DrShdLgtTileBasedDr.h"
#include "classes/ml/ScnObjIBLDr.h"
#include "classes/ml/ScnObjLightDrSys.h"
#include "classes/ml/ScnObjModelDrSys.h"
#include "classes/navi/NvmshAcObj.h"
#include "classes/navi/NvmshManager.h"
#include "classes/navi/NvmshResMan.h"
#include "grlib/CGLibCtl.h"
#include "grlib/CGLibUniBaseUtility.h"
#include "grlib/CGLibVtxIndex.h"
#include "idcoli/IDColiGrandObj.h"
#include "idcoli/IDColiInput.h"
#include "idcoli/IDColiTreeTop.h"
#include "idcoli/IDColiUtilColi.h"
#include "classes/ml/DrCalcStmListObj.h"
#include "classes/ml/DrCalcTexStmObj.h"
#include "grlib/CGLibTextureBuffer.h"
#include "grlib/CGLibRenderTarget.h"
#include "ml/MlMem.h"
#include "ml/DrIniSys.h"
#include "classes/ml/DrCalcTexStreamMan.h"
#include "classes/ml/DrMan.h"
#include "classes/ml/WorkCpu.h"
#include "ml/DrLightMan.h"
#include "ml/DrCalcClipObj.h"
#include "ml/DrCalcCpPlaneObj.h"
#include "ml/CriticalSection.h"
#include "ml/EventFileTh.h"
#include "ml/DevFileParamTh.h"
#include "classes/ml/DevFileTh.h"
#include "classes/ml/DevGraph.h"
#include "classes/mm/threading/Thread.h"
#include "mtl/MemManager.h"
#include "ml/DrAPGxType.h"
#include "ml/DrCalcClipMan.h"
#include "ml/DrCalcGpuCost.h"
#include "ml/DrCalcMan.h"
#include "ml/DrCalcViewWork.h"
#include "ml/DrMdlMan.h"
#include "ml/DrMdoVertexMan.h"
#include "ml/DrPixlMan.h"
#include <math.h>
#include "ml/DrPixlPostMan.h"
#include "ml/DrPixlPostObjCubeMapMultiIBL.h"
#include "ml/DrPixlPostObjExpStencil.h"
#include "ml/DrPixlPostObjUnbranchToDepth.h"
#include "ml/DrResMdoUniformBlock.h"
#include "ml/DrShdCubeCapFilter.h"
#include "ml/DrShdDataList.h"
#include "ml/DrShdDataObj.h"
#include "ml/DrShdLgtMan.h"
#include "navi/NvmshAcMan.h"

namespace ml {

bool (DrCalcClipObj::*DrCalcClipObj::s_pColiCheck[5])(const unsigned char*, const mm::Vec3&) = {
    &DrCalcClipObj::clipcoli_box,        &DrCalcClipObj::clipcoli_sphere,
    &DrCalcClipObj::clipcoli_cylinder,   &DrCalcClipObj::clipcoli_notrot_box,
    &DrCalcClipObj::clipcoli_notrot_cylinder,
};

DrCalcClipWorkShadowPlane::~DrCalcClipWorkShadowPlane() {}

bool DrCalcStmListObj::isResSub() const { return (m_stockFlags[DrMan::s_nDblStockIdx] & STOCK_RESSUB) != 0; }

DrCalcStmListObj::ResTexObj* DrCalcStmListObj::getResVertexObj() {
    return &m_pResObj[DrMan::s_nDblStockIdx][m_vertexIdx];
}

DrCalcStmListObj::ResTexObj* DrCalcStmListObj::getResShaderObj() {
    return &m_pResObj[DrMan::s_nDblStockIdx][m_shaderIdx];
}

DrCalcStmListObj::ResTexObj* DrCalcStmListObj::getResLowTexObj() {
    return &m_pResObj[DrMan::s_nDblStockIdx][m_lowTexIdx];
}


unsigned int DrCalcTexStreamMan::MEM_4K_ALIGNMENT = 0x1000;
unsigned int DrCalcTexStreamMan::MEM_LARGE_SIZE = 0x800000;

CriticalSection& DrCalcTexStreamMan::getCriticalSection() {
    static CriticalSection s_cs;
    return s_cs;
}

// the lock of the pending reads (release, OnFileEvent and the read steps take it; inlined into each of them, so its
// name is not the original's; its static is lbl_71011C4158)
static CriticalSection& getReadCriticalSection() {
    static CriticalSection s_cs;
    return s_cs;
}

DrCalcTexStreamMan::DrCalcTexStreamMan()
    : m_memList(), m_spareList(), m_stmList(), m_stmSubLists(), m_shareLists(), m_reqLimitMax(0), m_reqLimit(0),
      m_flags(0), m_memObjNum(0), m_memObjs(nullptr), m_mem(nullptr), m_errReadSize(0), m_reserved1014(0),
      m_event(false, true) {
    m_reserved3f4 = 0;
    m_requestNum = 0;
    m_reservedC04 = 0;
    m_maxFreeSize = 0;
    m_waitSize = 0;
    m_reserved408 = 0;
    m_step = 0;
    for (int i = 0; i < 2; i++) {
        m_stmSubLists[i].m_head = nullptr;
        m_stmSubLists[i].m_tail = nullptr;
    }
    for (int i = 0; i < 16; i++) {
        m_shareLists[i].m_head = nullptr;
        m_shareLists[i].m_tail = nullptr;
    }
    m_stmLevel = 3;
    m_prevStmLevel = 3;
    m_listReads.clear();
    m_texReads.clear();
    m_subReads.clear();
    m_reserved1018 = 0;
    m_reserved101a = 0;
    m_reserved101c = 0;
    __atomic_store_n(&m_threadFlags, 0, __ATOMIC_SEQ_CST);
    m_texDir = "chr/tex/";
}

DrCalcTexStreamMan::~DrCalcTexStreamMan() { release(); }

void DrCalcTexStreamMan::release() {
    {
        CS cs(getReadCriticalSection());
        FileRead* listRead = m_listReads.begin();
        for (int i = 0; i < m_listReads.size(); i++, listRead++) {
            if (listRead->m_handle != nullptr) {
                DevFileTh::cancel(listRead->m_handle, false);
            }
        }
        FileRead* texRead = m_texReads.begin();
        for (int i = 0; i < m_texReads.size(); i++, texRead++) {
            if (texRead->m_handle != nullptr) {
                DevFileTh::cancel(texRead->m_handle, false);
            }
        }
        FileRead* subRead = m_subReads.begin();
        for (int i = 0; i < m_subReads.size(); i++, subRead++) {
            if (subRead->m_handle != nullptr) {
                DevFileTh::cancel(subRead->m_handle, false);
            }
        }
        m_listReads.clear();
        m_texReads.clear();
        m_subReads.clear();
    }
    __atomic_fetch_or(&m_threadFlags, 4, __ATOMIC_SEQ_CST);
    if (m_thread != nullptr) {
        fn_71007D8420();
        m_event.setSignal(true);
        while (!m_thread->isTerminated()) {
            nn::os::SleepThread(nn::TimeSpan::FromMilliSeconds(1));
        }
        if (m_thread != nullptr) {
            m_thread->release();
            m_thread = nullptr;
        }
    }
    if (m_mem != nullptr) {
        m_stmSubLists[0].deleteAll();
        m_stmSubLists[1].deleteAll();
        m_stmList.deleteAll();
        m_reserved3f4 = 0;
        for (int i = 0; i < 16; i++) {
            m_shareLists[i].deleteAll();
        }
        for (unsigned int i = 0; i < m_memObjNum; i++) {
            m_memObjs[i].~DrCalcTexStmObj();
        }
        m_memObjNum = 0;
        if (m_memObjs != nullptr) {
            mtl::MemManager::deallocate(m_memObjs, 0, 0);
            m_memObjs = nullptr;
        }
        m_spareList.m_head = nullptr;
        m_spareList.m_tail = nullptr;
        m_memList.m_head = nullptr;
        m_memList.m_tail = nullptr;
        DevGraph::releaseMemPoolBuffer(m_mem);
        if (m_mem != nullptr) {
            mtl::MemManager::deallocate(m_mem, 0, 0);
            m_mem = nullptr;
        }
    }
    m_flags = 0;
}

void DrCalcTexStreamMan::setupMem(int num, unsigned int size, unsigned int reqLimit) {
    m_mem = mtl::MemManager::allocate(MlMem::getProductMem(), size, 0x1000, "no name", 0);
    m_memObjNum = num;
    unsigned int objSize = sizeof(DrCalcTexStmObj) * num;
    DrCalcTexStmObj* objs = static_cast<DrCalcTexStmObj*>(
        mtl::MemManager::allocate(DrMan::getIns()->m_subHandle, objSize, 0x10, "no name", 0));
    m_memObjs = objs;
    m_memSize = size;
    m_reqLimitMax = reqLimit;
    m_reqLimit = reqLimit;
    m_reqSize = 0;
    m_copyOffset = 0;
    m_waitSize = 0;
    for (int i = 0; i < num; i++) {
        new (&objs[i]) DrCalcTexStmObj();
    }
    objs[0].m_pMem = m_mem;
    objs[0].m_size = size;
    m_memList.pushBack(&objs[0]);
    for (int i = 1; i < num; i++) {
        m_spareList.pushBack(&objs[i]);
    }
    memset(m_reservedC08, 0, sizeof(m_reservedC08));
    m_reserved1008 = 0;
    m_reqSize = 0;
    m_reserved1016 = 0;
    m_reserved3f4 = 0;
    DevGraph::setMemPoolBuffer(m_mem, size);
    // the thread's function gets the manager as Thread::create's void* argument
    m_thread = ::mm::threading::Thread::create(&DrMan::getIns()->m_memAllocator[0], "testure stream",
                                               &fn_71007D80C0, this,
                                               0x20000, static_cast<::mm::threading::CPUID>(WorkCpu::getSubWorkCPUID()), 0);
    m_thread->resume();
    m_event.setSignal(false);
    __atomic_store_n(&m_threadFlags, 0, __ATOMIC_SEQ_CST);
}

unsigned int DrCalcTexStreamMan::fn_71007D80C0(void* arg) {
    static_cast<DrCalcTexStreamMan*>(arg)->fn_71007D80E0();
    return 0;
}

void DrCalcTexStreamMan::entryJob() {
    m_step = 0;
    __atomic_fetch_or(&m_threadFlags, 2, __ATOMIC_SEQ_CST);
    m_event.setSignal(true);
}

void DrCalcTexStreamMan::fn_71007D8420() {
    while (__atomic_load_n(&m_threadFlags, __ATOMIC_SEQ_CST) & 2) {
        nn::os::SleepThread(nn::TimeSpan::FromMilliSeconds(0));
    }
}

DrCalcTexStmObj* DrCalcTexStreamMan::fn_71007DA0F0(unsigned int size) {
    if (m_flags & 0x801) {
        return fn_71007DA120(size, nullptr);
    }
    return fn_71007DA2A0(size);
}

DrCalcTexStmObj* DrCalcTexStreamMan::fn_71007DA3F0(unsigned int size) {
    if (size < MEM_LARGE_SIZE && (m_flags & 0x801)) {
        return fn_71007DA120(size, nullptr);
    }
    return fn_71007DA2A0(size);
}

void DrCalcTexStreamMan::fn_71007DA420(DrCalcTexStmObj*& obj) {
    if (obj != nullptr) {
        if (!(obj->m_flags & 0x800)) {
            clearMemObj(obj);
        }
        obj = nullptr;
    }
}

void DrCalcTexStreamMan::clearMemObj(DrCalcTexStmObj* obj) {
    DrCalcTexStmObj* prev = obj->m_prev;
    obj->m_flags = 0;
    if (prev != nullptr && !(prev->m_flags & 1)) {
        prev->m_size = prev->m_size + obj->m_size;
        m_memList.remove(obj);
        m_spareList.pushBack(obj);
        obj = prev;
    }
    DrCalcTexStmObj* next = obj->m_next;
    if (next != nullptr && !(next->m_flags & 1)) {
        obj->m_size += next->m_size;
        m_memList.remove(next);
        next->m_flags = 0;
        m_spareList.pushBack(next);
    }
}

DrCalcTexStmObj* DrCalcTexStreamMan::createChildObj(DrCalcTexStmObj* obj, unsigned int size) {
    if (static_cast<unsigned int>(obj->m_size) < size) {
        return nullptr;
    }
    DrCalcTexStmObj* child = m_spareList.m_head;
    if (child == nullptr) {
        return nullptr;
    }
    m_spareList.remove(child);
    int oldSize = obj->m_size;
    obj->m_size = size;
    child->m_size = oldSize - size;
    child->m_pMem = static_cast<unsigned char*>(obj->m_pMem) + size;
    child->m_flags = 1;
    m_memList.insertNext(obj, child);
    return child;
}

void DrCalcTexStreamMan::callOptimization(unsigned int size) { m_errReadSize += size; }

void DrCalcTexStreamMan::fn_71007DA7D0() { m_reserved1018 = 0xA0; }

bool DrCalcTexStreamMan::fn_71007DA7E0() const { return (m_flags >> 9) & 1; }

bool DrCalcTexStreamMan::fn_71007DA7F0(int level) {
    if (m_stmLevel < level) {
        return false;
    }
    m_stmLevel = level;
    return level <= m_prevStmLevel;
}

bool DrCalcTexStreamMan::fn_71007DA820() const { return m_reqSize <= m_reqLimit; }

void DrCalcTexStreamMan::fn_71007DACC0(void* target, void* param, int size) {
    m_requests[m_requestNum].m_target = target;
    m_requests[m_requestNum].m_param = param;
    m_requests[m_requestNum].m_size = size;
    m_requestNum++;
    m_reqSize += size;
}

bool DrCalcTexStreamMan::fn_71007DAD60() const { return m_requestNum < 0x40; }

template <class T>
void DrResChankList<T>::changeList(T* obj, T* other) {
    T* prev = obj->m_prev;
    T* otherPrev = other->m_prev;
    if (prev == other) {
        T* next = obj->m_next;
        if (otherPrev == nullptr) {
            m_head = obj;
        } else {
            otherPrev->m_next = obj;
        }
        obj->m_prev = otherPrev;
        if (next == nullptr) {
            m_tail = other;
        } else {
            next->m_prev = other;
        }
        other->m_prev = obj;
        other->m_next = next;
        obj->m_next = other;
    } else if (otherPrev == obj) {
        T* next = other->m_next;
        if (prev == nullptr) {
            m_head = other;
        } else {
            prev->m_next = other;
        }
        other->m_prev = prev;
        if (next == nullptr) {
            m_tail = obj;
        } else {
            next->m_prev = obj;
        }
        obj->m_prev = other;
        obj->m_next = next;
        other->m_next = obj;
    } else {
        remove(obj);
        remove(other);
        if (prev == nullptr) {
            pushFront(other);
        } else {
            insertNext(prev, other);
        }
        if (otherPrev == nullptr) {
            pushFront(obj);
        } else {
            insertNext(otherPrev, obj);
        }
    }
}

// copyTempBuff and copyMemObj call it (not written yet)
template void DrResChankList<DrCalcTexStmObj>::changeList(DrCalcTexStmObj*, DrCalcTexStmObj*);

DrCalcStmListObj::DrCalcStmListObj(const char* name, const unsigned char* data, unsigned int param)
    : m_pWorkTex(nullptr) {
    m_name = name;
    m_param = param;
    m_reading = false;
    m_reserved18 = nullptr;
    m_pWork = nullptr;
    m_pAddMemObj = nullptr;
    m_pMemObj = nullptr;
    m_heightWait = 0;
    m_readIdx = 0;
    m_midTexIdx = 0;
    m_vertexIdx = 0;
    m_shaderIdx = 0;
    m_lowTexIdx = 0;
    m_heightBegin = 0;
    m_heightEnd = 0;
    m_reserved7e = 0;
    m_flags = 0;
    m_stockFlags[0] = 0;
    m_stockFlags[1] = 0;
    m_reservedA0 = 0;
    m_entryNum = 0;
    m_resNum = 0;
    m_texNum = 0;
    m_useCount = 0;
    m_curUseMode = 0;
    m_useMode[0] = 0;
    m_useMode[1] = 0;
    m_reqWait = 0;
    m_func = nullptr;
    m_endFunc = nullptr;
    m_reqFunc = nullptr;
    setupInfo(data, false);
}

bool DrCalcStmListObj::isResSafe() const {
    if (m_resNum != 0 && !(m_flags & 0x2)) {
        return false;
    }
    if (m_flags & 0x600) {
        if (m_curUseMode == 0) {
            return false;
        }
        if (m_curUseMode != 1 && !(m_flags & 0x4)) {
            return false;
        }
    }
    return true;
}

bool DrCalcStmListObj::isResTex() const { return (m_stockFlags[DrMan::s_nDblStockIdx] & STOCK_RESTEX) != 0; }

void DrCalcStmListObj::setUseMode(DrTexUseMode mode) {
    if (m_useMode[DrMan::s_nDblStockIdx] <= mode) {
        m_stockFlags[DrMan::s_nDblStockIdx] |= STOCK_USEMODE;
        m_useMode[DrMan::s_nDblStockIdx] = mode;
    }
}

grlib::CGLibTextureBuffer* DrCalcStmListObj::getTexObj(unsigned int idx) {
    return m_pWorkTex->fn_71007DBBA0(idx);
}

void* DrCalcStmListObj::getAdder() {
    if ((m_flags & FLAG_ADDMEM) && m_pAddMemObj != nullptr) {
        return m_pAddMemObj->m_pMem;
    }
    return nullptr;
}

// the memory object cut from obj's end after size bytes: a spare object takes the rest and is linked after obj;
// null when obj is smaller or no spare is left (inline in the reads' waits; the name is not the original's)
inline DrCalcTexStmObj* DrCalcTexStreamMan::splitMemObj(DrCalcTexStmObj* obj, unsigned int size) {
    if (static_cast<unsigned int>(obj->m_size) < size) {
        return nullptr;
    }
    DrCalcTexStreamMan* pMan = get();
    DrCalcTexStmObj* pSpare = pMan->m_spareList.m_head;
    if (pSpare != nullptr) {
        pMan->m_spareList.remove(pSpare);
        int total = obj->m_size;
        obj->m_size = size;
        pSpare->m_size = total - size;
        pSpare->m_pMem = static_cast<unsigned char*>(obj->m_pMem) + size;
        pSpare->m_flags = 1;
        pMan->m_memList.insertNext(obj, pSpare);
    }
    return pSpare;
}

void DrCalcStmListObj::release() {
    CS cs(DrCalcTexStreamMan::getCriticalSection());
    if (--m_useCount < 0) {
        m_useCount = 0;
    }
}


DrCalcTexStmObj::DrCalcTexStmObj() : m_pMem(), m_size(), m_flags(), m_reserved28() {}

DrCalcStmWork::DrCalcStmWork() {
    m_pTex = nullptr;
    m_ready = false;
    m_num = 0;
}

DrCalcStmWork::~DrCalcStmWork() { fn_71007DBAC0(); }

void DrCalcStmWork::fn_71007DBAC0() {
    for (int i = 0; i < m_num; i++) {
        m_pTex[i].release();
    }
    m_num = 0;
    m_ready = false;
}

int DrCalcStmWork::fn_71007DBA30(unsigned int num) { return num * sizeof(grlib::CGLibTextureBuffer); }

int DrCalcStmWork::createWork(unsigned char* buf, unsigned int num) {
    m_num = num;
    m_pTex = reinterpret_cast<grlib::CGLibTextureBuffer*>(buf);
    for (int i = 0; i < m_num; i++) {
        new (&m_pTex[i]) grlib::CGLibTextureBuffer();
    }
    return fn_71007DBA30(num);
}

void DrCalcStmWork::fn_71007DBB40() {
    for (int i = 0; i < m_num; i++) {
        m_pTex[i].release();
    }
    m_ready = false;
}

grlib::CGLibTextureBuffer* DrCalcStmWork::fn_71007DBBA0(unsigned int idx) {
    return m_ready ? &m_pTex[idx] : nullptr;
}

void DrCalcStmWork::fn_71007DBBC0() { m_ready = true; }

DrCalcStmShareWork::DrCalcStmShareWork() : m_flags() {}

DrCalcStmShareWork::~DrCalcStmShareWork() { fn_71007DBAC0(); }

int DrCalcStmShareWork::fn_71007DEF70(unsigned int num) { return num * sizeof(DrCalcStmShareTex*); }

int DrCalcStmShareWork::createWork(unsigned char* buf, unsigned int num) {
    m_num = num;
    m_flags = 0;
    m_ppTex = reinterpret_cast<DrCalcStmShareTex**>(buf);
    for (int i = 0; i < m_num; i++) {
        m_ppTex[i] = nullptr;
    }
    return fn_71007DEF70(num);
}

grlib::CGLibTextureBuffer* DrCalcStmShareWork::fn_71007DBBA0(unsigned int idx) {
    DrCalcStmShareTex* tex = m_ppTex[idx];
    return tex->m_ready ? &tex->m_tex : nullptr;
}

void DrCalcStmShareWork::fn_71007DEFE0(DrCalcStmShareTex* tex, unsigned int idx) { m_ppTex[idx] = tex; }

void DrCalcStmShareWork::fn_71007DBAC0() {
    fn_71007DBB40();
    m_ppTex = nullptr;
    m_num = 0;
    m_flags = 0;
}

void DrCalcStmShareWork::fn_71007DBB40() {
    if (m_flags & 2) {
        for (int i = 0; i < m_num; i++) {
            DrCalcStmShareTex* tex = m_ppTex[i];
            if (tex != nullptr) {
                if (--tex->m_useCount < 0) {
                    tex->m_useCount = 0;
                }
                m_ppTex[i] = nullptr;
            }
        }
    }
    m_flags = 0;
}

void DrCalcStmShareWork::fn_71007DF200() {
    for (int i = 0; i < m_num; i++) {
        DrCalcStmShareTex* tex = m_ppTex[i];
        if (tex != nullptr) {
            tex->m_marked = true;
        }
    }
}

void DrCalcStmShareWork::fn_71007DBBC0() { m_flags |= 2; }

}
