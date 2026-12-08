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

CriticalSection& DrCalcTexStreamMan::getCriticalSection() {
    static CriticalSection s_cs;
    return s_cs;
}

DrCalcTexStreamMan::~DrCalcTexStreamMan() { release(); }

void DrCalcTexStreamMan::update() {
    calcUpdateList();
    m_errReadSize = 0;
    m_prevStmLevel = m_stmLevel;
    m_stmLevel = 3;
    for (DrCalcStmListObj* p = m_stmLists[0].m_head; p != nullptr; p = p->m_next) {
        if (p->m_flags & (0x1000000 << DrMan::s_nDblIdx)) {
            p->m_curUseMode = p->m_useMode[DrMan::s_nDblIdx];
            p->m_flags &= ~(0x1000000 << DrMan::s_nDblIdx);
            p->m_useMode[DrMan::s_nDblIdx] = 0;
        }
        if (p->m_useCount == 0) {
            p->m_curUseMode = 0;
        }
        while ((p->*p->m_func)()) {
        }
    }
    calcMemOptimization();
    afterUpdate();
}

void DrCalcTexStreamMan::afterUpdate() {
    DrStmListAfterArg arg;
    arg.m_reserved0 = false;
    arg.m_memChk = false;
    arg.m_size = 0;
    if (m_flags & 2) {
        arg.m_memChk = true;
        arg.m_size = m_errReadSize;
    }
    for (DrCalcStmListObj* p = m_stmLists[0].m_head; p != nullptr; p = p->m_next) {
        p->afterUpdate(arg);
    }
    if (!(m_errReadSize == 0 || arg.m_size <= 0)) {
        arg.m_size = m_errReadSize;
        for (DrCalcStmListObj* p = m_stmLists[0].m_head; p != nullptr; p = p->m_next) {
            if (arg.m_memChk && !(p->m_flags & 2) && (p->m_useCount == 0 || p->m_curUseMode == 0)) {
                if (p->m_idleFrame[0] < 0x708) {
                    p->m_idleFrame[0] = 0x707;
                }
                if (p->m_idleFrame[1] < 0xE10) {
                    p->m_idleFrame[1] = 0xE0F;
                }
                arg.m_size -= p->m_filledSize;
                if (arg.m_size < 0) {
                    arg.m_size = 0;
                }
                arg.m_size -= p->m_readMemSize;
                if (arg.m_size < 0) {
                    arg.m_size = 0;
                }
            }
        }
    }
    int idx = DrMan::s_nDblIdx;
    DrCalcStmListObj** stock = m_stock[idx];
    unsigned int num = 0;
    for (DrCalcStmListObj* p = m_stmLists[0].m_head; p != nullptr; p = p->m_next) {
        if (!(p->m_flags & 2) && num < STOCK_MAX) {
            stock[num++] = p;
        }
    }
    m_stockNum[idx] = num;
}

void DrCalcTexStreamMan::entryJob() { WorkCpu::wakeup(m_jobGroup); }

void DrCalcTexStreamMan::jobWait() { WorkCpu::sync(m_jobGroup, static_cast<WKCPU_SYNC>(0)); }

void DrCalcTexStreamMan::apiUpdate() {
    unsigned int num = m_stockNum[DrMan::s_nDblStockIdx];
    DrCalcStmListObj** pList = m_stock[DrMan::s_nDblStockIdx];
    for (unsigned int i = 0; i < num; i++) {
        pList[i]->apiUpdate();
    }
    m_stockNum[DrMan::s_nDblStockIdx] = 0;
}

void DrCalcTexStreamMan::cntMemUpdate() {
    if (m_flags & 1) {
        if (m_memFreeFrame++ < 1) {
            int freeNum = 0;
            for (int i = 0; i < m_memCacheNum; i++) {
                DrCalcTexStmObj* pObj = m_memCache[i];
                if (pObj == nullptr) {
                    freeNum++;
                } else if (!(pObj->m_flags & 2)) {
                    clearMemObj(pObj);
                    m_memCache[i] = nullptr;
                    freeNum++;
                }
            }
            if (freeNum == m_memCacheNum) {
                m_memFreeFrame = 0;
                m_memCacheNum = 0;
                m_flags &= ~1;
            }
        } else {
            m_memFreeFrame = 0;
            m_flags &= ~1;
            for (int i = 0; i < m_memCacheNum; i++) {
                if (m_memCache[i] != nullptr) {
                    clearMemObj(m_memCache[i]);
                    m_memCache[i] = nullptr;
                }
            }
            m_memCacheNum = 0;
        }
    }
}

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

}
