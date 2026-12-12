// Switch 2's second translation unit of the texture streamer (0x71007DB940..): its code calls the
// manager's small members (getCriticalSection, fn_71007DA420, fn_71007DA7F0, callOptimization) out of line where
// the manager's own unit inlines them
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

bool DrCalcStmListObj::fn_71007DCCD0() const { return (m_flags & 0x10000001) != 0; }

// Switch 2: the memory goes back through fn_71007DA420
inline void DrCalcStmListObj::end() {
    if (!(m_flags & FLAG_KEEPMEM)) {
        DrCalcTexStreamMan::get()->fn_71007DA420(m_pMemObj);
        m_func = m_endFunc;
        m_flags |= FLAG_END;
    }
}

// Switch 2: the manager's callOptimization, and 10 frames
inline bool DrCalcStmListObj::errWait(DrCalcTexStreamMan* pMan, StmFunc retry) {
    pMan->callOptimization(m_readSize);
    if (++m_errWait >= 10) {
        m_errWait = 0;
        m_func = retry;
        return true;
    }
    return false;
}

bool DrCalcStmListObj::fn_71007DDB40() {
    m_stateNo = 22;
    m_flags |= 0x800;
    end();
    return false;
}

bool DrCalcStmListObj::fn_71007DDE90() {
    m_stateNo = 3;
    end();
    return false;
}

bool DrCalcStmListObj::fn_71007DE370() {
    m_stateNo = 7;
    DrCalcTexStreamMan* pMan = DrCalcTexStreamMan::get();
    pMan->fn_71007DA7F0(0);
    return errWait(pMan, &DrCalcStmListObj::fn_71007DC660);
}

bool DrCalcStmListObj::fn_71007DE3F0() {
    m_stateNo = 22;
    if (--m_reqWait <= 0) {
        m_func = m_reqFunc;
    }
    return false;
}

bool DrCalcStmListObj::fn_71007DE5F0() {
    m_stateNo = 10;
    return errWait(DrCalcTexStreamMan::get(), &DrCalcStmListObj::fn_71007DC930);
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
    return (tex->m_flags & 0x40) ? &tex->m_tex : nullptr;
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
            tex->m_flags |= 1;
        }
    }
}

DrCalcStmShareTex::DrCalcStmShareTex() {
    m_pMemObjs[0] = nullptr;
    m_pMemObjs[1] = nullptr;
    m_key = 0;
    m_size = 0;
    m_size2 = 0;
    m_flags = 0;
    m_useCount = 0;
    m_waitFrame = 0;
    m_retry = 0;
    m_pData = nullptr;
    m_dataSize = 0;
    m_reserved5c = 0;
    m_reserved5d = 0;
    m_func = &DrCalcStmShareTex::fn_71007DF2B0;
}

DrCalcStmShareTex::~DrCalcStmShareTex() {
    DrCalcTexStreamMan* pMan = DrCalcTexStreamMan::get();
    m_tex.release();
    pMan->fn_71007DB280(this);
    pMan->fn_71007DB5A0(this);
    pMan->fn_71007DA420(m_pMemObjs[0]);
    pMan->fn_71007DA420(m_pMemObjs[1]);
}

void DrCalcStmShareTex::fn_71007DF500() {
    if (!(m_flags & 0x100)) {
        (this->*m_func)();
    }
}

void DrCalcStmShareTex::fn_71007DF820() {
    DrMan::get()->setAllMiddelTexStmChk(true);
    DrCalcTexStreamMan* pMan = DrCalcTexStreamMan::get();
    pMan->fn_71007DA7F0(1);
    m_waitFrame = 0;
    if (m_flags & 0x10) {
        m_flags &= ~0x216;
        m_flags |= 0x80;
        m_func = &DrCalcStmShareTex::fn_71007DF8F0;
        pMan->fn_71007DA420(m_pMemObjs[0]);
    } else if (m_flags & 0x8) {
        m_flags &= ~0x21E;
        m_pMemObjs[0]->m_flags &= ~0x4;
        m_pData = m_pMemObjs[0]->m_pMem;
        m_dataSize = m_pMemObjs[0]->m_size;
        m_flags |= 0x20;
        m_func = &DrCalcStmShareTex::fn_71007DF900;
    }
}

void DrCalcStmShareTex::fn_71007DF8F0() { m_flags |= 0x80; }

void DrCalcStmShareTex::fn_71007DF900() {
    m_waitFrame = 0;
    m_pMemObjs[0]->m_flags &= ~0x20;
    if (!(m_flags & 0x20)) {
        m_func = &DrCalcStmShareTex::fn_71007DF930;
    }
}

void DrCalcStmShareTex::fn_71007DFC70() {
    if (++m_retry >= 3) {
        DrCalcTexStreamMan::get()->fn_71007DA420(m_pMemObjs[1]);
        m_func = &DrCalcStmShareTex::fn_71007DF930;
    }
}

void DrCalcStmShareTex::fn_71007DFD90() {
    if (++m_retry >= 3) {
        m_retry = 0;
        if (m_pMemObjs[1] != nullptr) {
            DrCalcTexStreamMan::get()->fn_71007DA420(m_pMemObjs[1]);
        }
        m_func = &DrCalcStmShareTex::fn_71007DF930;
    }
}

void DrCalcStmShareWork::fn_71007DBBC0() { m_flags |= 2; }

}
