// Switch 2's translation unit of the texture streamer's stream lists (0x71007DBBF0..): setupInfo calls
// DrCalcStmWork::fn_71007DBA30 out of line where the work's own unit (createWork) inlines it, so the lists are
// compiled apart from DrCalcTexStmObj and DrCalcStmWork. Its code calls the manager's small members
// (getCriticalSection, fn_71007DA420, fn_71007DA7F0, callOptimization) out of line where the manager's own unit
// inlines them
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

DrCalcStmListObj::DrCalcStmListObj(const char* name, const unsigned char* data, unsigned int param)
    : m_pWorkTex(nullptr) {
    m_name = name;
    m_param = param;
    m_readState = READ_NONE;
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


// the stream's info read again from data once the top header asked for it (2.0.0's setHeaderInfo: the same test and
// clear, its flags 0x2000/0x6000 are Switch 2's 0x1000/0x3000)
// Not identical (2 words: the scheduler places `ldr x0, [x19, #0xb8]` before the mask's `mov`; reordering the source
// does not move it). Kept because it is the only emitter of the deleting destructor 0x71007DC3D0, which is identical.
DrCalcStmListObj::~DrCalcStmListObj() {
    {
        DrCalcTexStreamMan* pMan = DrCalcTexStreamMan::get();
        for (unsigned int i = m_heightBegin; i < m_heightEnd; i++) {
            if (m_texObjs[i] != nullptr) {
                pMan->fn_71007DA420(m_texObjs[i]);
            }
        }
    }
    m_pWorkTex->fn_71007DBB40();
    m_flags &= ~0x4001C;
    m_texMemSize = 0;
    if (m_pWorkTex != nullptr) {
        delete m_pWorkTex;
        m_pWorkTex = nullptr;
    }
    {
        DrCalcTexStreamMan* pMan = DrCalcTexStreamMan::get();
        for (int i = 0; i < m_resNum; i++) {
            if (m_texObjs[i] != nullptr) {
                pMan->fn_71007DA420(m_texObjs[i]);
            }
        }
    }
    m_flags &= ~0x2;
    m_filledSize = 0;
    DrCalcTexStreamMan* pMan = DrCalcTexStreamMan::get();
    pMan->fn_71007DA420(m_pAddMemObj);
    pMan->fn_71007DA420(m_pMemObj);
    pMan->fn_71007DAF40(this);
    m_entryNum = 0;
    if (m_pWork != nullptr) {
        mtl::MemManager::deallocate(m_pWork, 0, 0);
        m_pWork = nullptr;
    }
}

void DrCalcStmListObj::setHeaderInfo(const unsigned char* data) {
    if (m_flags & FLAG_KEEPMEM) {
        setupInfo(data, true);
        m_flags &= ~(FLAG_KEEPMEM | FLAG_HEADER);
    }
}

// the thread's step 0 calls it on every list (2.0.0's updateHeaderInfo: the stocked header bit with no users marks
// the list, else setHeaderInfo with the kept memory)
void DrCalcStmListObj::updateHeaderInfo() {
    if ((m_stockFlags[DrMan::s_nDblStockIdx] & STOCK_HEADER) && m_useCount == 0) {
        // bit 28: the bit fn_71007DCCD0 tests with bit 0
        m_flags |= 0x10000000 | FLAG_UNUSED;
    } else {
        if (m_useCount == 0) {
            m_flags |= FLAG_UNUSED;
        } else {
            m_flags &= ~FLAG_UNUSED;
        }
        if (!fn_71007DCCD0() && (m_flags & FLAG_HEADER)) {
            setHeaderInfo(static_cast<const unsigned char*>(m_pMemObj->m_pMem));
        }
    }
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

bool DrCalcStmListObj::texstm_defRead() {
    m_stateNo = 5;
    m_idleFrame[0] = 0;
    m_idleFrame[1] = 0;
    DrCalcTexStreamMan* pMan = DrCalcTexStreamMan::get();
    pMan->fn_71007DA7F0(0);
    if (pMan->fn_71007DA7E0()) {
        return false;
    }
    if (!pMan->fn_71007DAD70((m_flags >> 19) & 1)) {
        return false;
    }
    if (m_flags & 0x400) {
        if (!pMan->fn_71007DAD00(m_readInfo[m_readIdx].m_size)) {
            return false;
        }
        m_pAddMemObj = pMan->fn_71007DA3F0(m_readInfo[m_readIdx].m_size);
    } else {
        m_pAddMemObj = pMan->fn_71007DA0F0(m_readInfo[m_readIdx].m_size);
    }
    if (m_pAddMemObj == nullptr) {
        m_func = &DrCalcStmListObj::fn_71007DE370;
        m_errWait = 0;
        m_readSize = m_readInfo[m_readIdx].m_size;
        return false;
    }
    DevFileParamTh param;
    param.m_offset = m_readInfo[m_readIdx].m_offset;
    param.m_readSize = m_readInfo[m_readIdx].m_size;
    param.m_buffer = m_pAddMemObj->m_pMem;
    param.m_size = param.m_readSize;
    param.m_prio = (m_flags & 0x80000) ? static_cast<FILE_PRIO>(1) : static_cast<FILE_PRIO>(DrMan::get()->fn_71007D2750());
    param.m_listener = pMan;
    param.m_path = m_name.m_str;
    if (pMan->fn_71007DAE50(this, param)) {
        m_pAddMemObj->m_flags |= 0x24;
        m_func = &DrCalcStmListObj::texstm_defReadWait;
        m_readState = READ_WAIT;
        DrMan::get()->setAllMiddelTexStmChk(true);
    }
    return false;
}

bool DrCalcStmListObj::fn_71007DC820() {
    m_stateNo = 14;
    if (m_curUseMode < 2) {
        return false;
    }
    m_idleFrame[0] = 0;
    m_idleFrame[1] = 0;
    DrCalcTexStreamMan* pMan = DrCalcTexStreamMan::get();
    if (!pMan->fn_71007DA7F0(1) && !(m_flags & 0x80000)) {
        return false;
    }
    if (pMan->fn_71007DA7E0()) {
        return false;
    }
    DrCalcStmShareWork* work = static_cast<DrCalcStmShareWork*>(m_pWorkTex);
    ShareInfo* info = m_shareInfo;
    for (unsigned int i = 0; i < m_reserved7e; i++, info++) {
        work->fn_71007DEFE0(pMan->fn_71007DA6C0(info->m_key, info->m_size, info->m_size2), i);
    }
    work->fn_71007DBBC0();
    m_func = &DrCalcStmListObj::fn_71007DEC50;
    return true;
}

bool DrCalcStmListObj::texstm_deTexCheck() {
    m_stateNo = 8;
    if (!(m_flags & 0x200) || m_curUseMode < 2) {
        return false;
    }
    m_idleFrame[0] = 0;
    m_idleFrame[1] = 0;
    DrCalcTexStreamMan* pMan = DrCalcTexStreamMan::get();
    if (!pMan->fn_71007DA7F0(1) || pMan->fn_71007DA7E0()) {
        return false;
    }
    if (!pMan->fn_71007DAD70((m_flags >> 19) & 1)) {
        return false;
    }
    m_pAddMemObj = pMan->fn_71007DA0F0(m_readInfo[m_midTexIdx].m_size);
    if (m_pAddMemObj == nullptr) {
        m_func = &DrCalcStmListObj::fn_71007DE5F0;
        m_errWait = 0;
        m_readSize = m_readInfo[m_midTexIdx].m_size;
        return true;
    }
    DevFileParamTh param;
    param.m_offset = m_readInfo[m_midTexIdx].m_offset;
    param.m_readSize = m_readInfo[m_midTexIdx].m_size;
    param.m_buffer = m_pAddMemObj->m_pMem;
    param.m_size = param.m_readSize;
    param.m_prio = (m_flags & 0x80000) ? static_cast<FILE_PRIO>(1) : static_cast<FILE_PRIO>(DrMan::get()->fn_71007D2750());
    param.m_path = m_name.m_str;
    if (pMan->fn_71007DAE50(this, param)) {
        m_pAddMemObj->m_flags |= 0x24;
        m_func = &DrCalcStmListObj::texstm_defMidTexWait;
        m_readState = READ_WAIT;
        DrMan::get()->setAllMiddelTexStmChk(true);
    }
    return false;
}

void DrCalcStmListObj::release() {
    CS cs(DrCalcTexStreamMan::getCriticalSection());
    if (--m_useCount < 0) {
        m_useCount = 0;
    }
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

bool DrCalcStmListObj::fn_71007DCCD0() const { return (m_flags & 0x10000001) != 0; }

// the stream thread's step 2 (2.0.0's update: the stocked use mode taken, then the states run)
void DrCalcStmListObj::update() {
    if (m_stockFlags[DrMan::s_nDblIdx] & STOCK_USEMODE) {
        int mode = m_useMode[DrMan::s_nDblIdx];
        if (mode != 2) {
            m_curUseMode = mode;
        } else if (m_curUseMode == 4) {
            m_curUseMode = 3;
        } else if (m_curUseMode == 0) {
            m_curUseMode = 1;
        }
        m_stockFlags[DrMan::s_nDblIdx] &= ~STOCK_USEMODE;
        m_useMode[DrMan::s_nDblIdx] = 0;
    }
    if (m_flags & FLAG_UNUSED) {
        m_curUseMode = 1;
    }
    while ((this->*m_func)()) {
    }
}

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

// Switch 2: the stream level lowered to 0 first, the read state instead of FLAG_READ / FLAG_READERR, no header magic
// test, the manager's read gate and request (0x71007DDBB0: Switch 1's and 2.0.0's texstm_stmchk_topWait at the same
// place in the file, the same states around it)
bool DrCalcStmListObj::texstm_stmchk_topWait() {
    m_stateNo = 1;
    m_idleFrame[0] = 0;
    m_idleFrame[1] = 0;
    DrCalcTexStreamMan* pMan = DrCalcTexStreamMan::get();
    pMan->fn_71007DA7F0(0);
    if (m_readState == READ_WAIT) {
        DrMan::get()->setAllMiddelTexStmChk(true);
    } else if (!(m_flags & FLAG_KEEPMEM)) {
        m_readState = READ_NONE;
        end();
    } else if (m_readState == READ_ERROR) {
        m_readState = READ_NONE;
        pMan->fn_71007DA420(m_pMemObj);
        m_func = &DrCalcStmListObj::fn_71007DDB40;
    } else {
        if (pMan->fn_71007DA7E0()) {
            return false;
        }
        if (!pMan->fn_71007DAD70(false)) {
            return false;
        }
        DrCalcTexStmObj* pObj = m_pMemObj;
        const unsigned int* pHead = static_cast<const unsigned int*>(pObj->m_pMem);
        unsigned int size = pHead[2];
        unsigned int readSize;
        if (size > 0x1000) {
            unsigned int align = DrCalcTexStreamMan::MEM_4K_ALIGNMENT;
            readSize = (align - size % align) % align + size;
            pObj = pMan->fn_71007DA0F0(readSize);
            if (pObj == nullptr) {
                pMan->callOptimization(readSize);
                return false;
            }
            pMan->fn_71007DA420(m_pMemObj);
            m_pMemObj = pObj;
        } else {
            readSize = 0x1000;
        }
        DevFileParamTh param;
        param.m_offset = pHead[3];
        param.m_readSize = pHead[2];
        param.m_buffer = pObj->m_pMem;
        param.m_size = readSize;
        param.m_prio = FILE_PRIO(10);
        param.m_path = m_name.m_str;
        if (!pMan->fn_71007DAE50(this, param)) {
            return false;
        }
        m_pMemObj->m_flags |= 0x24;
        m_func = &DrCalcStmListObj::texstm_stmchk_topLast;
        m_readState = READ_WAIT;
        DrMan::get()->setAllMiddelTexStmChk(true);
    }
    return false;
}

// Switch 2: the stream level lowered to 0 first, the read state instead of FLAG_READ / FLAG_READERR, FLAG_HEADER
// instead of 0x4000 (0x71007DDDA0: Switch 1's and 2.0.0's texstm_stmchk_topLast at the same place in the file, with
// the same branches and targets)
bool DrCalcStmListObj::texstm_stmchk_topLast() {
    m_stateNo = 2;
    m_idleFrame[0] = 0;
    m_idleFrame[1] = 0;
    DrCalcTexStreamMan* pMan = DrCalcTexStreamMan::get();
    pMan->fn_71007DA7F0(0);
    if (m_readState == READ_WAIT) {
        DrMan::get()->setAllMiddelTexStmChk(true);
    } else if (!(m_flags & FLAG_KEEPMEM)) {
        end();
    } else if (m_readState == READ_ERROR) {
        m_readState = READ_NONE;
        DrCalcTexStreamMan::get()->fn_71007DA420(m_pMemObj);
        m_func = &DrCalcStmListObj::fn_71007DDB40;
    } else {
        m_func = &DrCalcStmListObj::fn_71007DDE90;
        m_flags |= FLAG_HEADER;
    }
    return false;
}

bool DrCalcStmListObj::fn_71007DDE90() {
    m_stateNo = 3;
    end();
    return false;
}

bool DrCalcStmListObj::texstm_defReadWait() {
    m_stateNo = 6;
    m_idleFrame[0] = 0;
    m_idleFrame[1] = 0;
    DrCalcTexStreamMan* pMan = DrCalcTexStreamMan::get();
    pMan->fn_71007DA7F0(0);
    if (m_readState == READ_WAIT) {
        DrMan::get()->setAllMiddelTexStmChk(true);
        return false;
    }
    if (m_readState == READ_ERROR) {
        m_readState = READ_NONE;
        pMan->fn_71007DA420(m_pAddMemObj);
        m_reqFunc = &DrCalcStmListObj::texstm_defRead;
        m_reqWait = 90;
        m_func = &DrCalcStmListObj::fn_71007DE3F0;
        return false;
    }
    DrCalcTexStmObj* pObj = m_pAddMemObj;
    m_filledSize = pObj->m_size;
    pObj->m_flags &= ~0x24;
    unsigned int size = m_pAddMemObj->m_size;
    if (!(m_flags & 0x400) || DrCalcTexStreamMan::MEM_LARGE_SIZE > size) {
        int num = 0;
        if (m_flags & 0x40) {
            m_texObjs[0] = m_pAddMemObj;
            num = 1;
        }
        unsigned int prev = 0;
        if (m_flags & 0x80) {
            if (num == 0) {
                m_texObjs[0] = m_pAddMemObj;
            } else {
                m_texObjs[num] = pMan->createChildObj(m_texObjs[num - 1], m_texInfo[m_shaderIdx].m_offset);
                prev = m_texInfo[m_shaderIdx].m_offset;
            }
            num++;
        }
        if (m_flags & 0x100) {
            if (num == 0) {
                m_texObjs[0] = m_pAddMemObj;
            } else {
                m_texObjs[num] = pMan->createChildObj(m_texObjs[num - 1], m_texInfo[m_lowTexIdx].m_offset - prev);
            }
            num++;
        }
        m_pAddMemObj = nullptr;
        m_resNum = num;
        for (int i = 0; i < num; i++) {
            ResTexObj* pRes0 = &m_pResObj[0][i];
            ResTexObj* pRes1 = &m_pResObj[1][i];
            pRes0->m_pData = pRes1->m_pData = static_cast<const unsigned char*>(m_texObjs[i]->m_pMem);
            pRes0->m_size = pRes1->m_size = m_texObjs[i]->m_size;
            pRes0->m_flags = pRes1->m_flags = 0;
            pRes0->m_subFlags = pRes1->m_subFlags = 0;
            m_texObjs[i]->m_flags |= 8;
        }
    } else {
        // Switch 2: a large read stays one memory object, the resources point into it
        m_flags |= 0x100000;
        short num = 0;
        if (m_flags & 0x40) {
            unsigned int idx = m_vertexIdx;
            ResTexObj* pRes0 = &m_pResObj[0][idx];
            ResTexObj* pRes1 = &m_pResObj[1][idx];
            pRes0->m_pData = pRes1->m_pData =
                static_cast<const unsigned char*>(m_pAddMemObj->m_pMem) + m_texInfo[idx].m_offset;
            pRes0->m_size = pRes1->m_size = m_texInfo[idx].m_size;
            pRes0->m_flags = pRes1->m_flags = 0;
            pRes0->m_subFlags = pRes1->m_subFlags = 0;
            num++;
        }
        if (m_flags & 0x80) {
            unsigned int idx = m_shaderIdx;
            ResTexObj* pRes0 = &m_pResObj[0][idx];
            ResTexObj* pRes1 = &m_pResObj[1][idx];
            pRes0->m_pData = pRes1->m_pData =
                static_cast<const unsigned char*>(m_pAddMemObj->m_pMem) + m_texInfo[idx].m_offset;
            pRes0->m_size = pRes1->m_size = m_texInfo[idx].m_size;
            pRes0->m_flags = pRes1->m_flags = 0;
            pRes0->m_subFlags = pRes1->m_subFlags = 0;
            num++;
        }
        if (m_flags & 0x100) {
            unsigned int idx = m_lowTexIdx;
            ResTexObj* pRes0 = &m_pResObj[0][idx];
            ResTexObj* pRes1 = &m_pResObj[1][idx];
            pRes0->m_pData = pRes1->m_pData =
                static_cast<const unsigned char*>(m_pAddMemObj->m_pMem) + m_texInfo[idx].m_offset;
            pRes0->m_size = pRes1->m_size = m_texInfo[idx].m_size;
            pRes0->m_flags = pRes1->m_flags = 0;
            pRes0->m_subFlags = pRes1->m_subFlags = 0;
            num++;
        }
        m_resNum = num;
        m_texObjs[0] = m_pAddMemObj;
        m_texObjs[0]->m_flags |= 8;
        m_pAddMemObj = nullptr;
    }
    unsigned int flags = m_flags;
    m_flags |= 2;
    if (flags & 0x400) {
        m_func = &DrCalcStmListObj::fn_71007DC820;
    } else {
        m_func = &DrCalcStmListObj::texstm_deTexCheck;
    }
    return false;
}

bool DrCalcStmListObj::fn_71007DE370() {
    m_stateNo = 7;
    DrCalcTexStreamMan* pMan = DrCalcTexStreamMan::get();
    pMan->fn_71007DA7F0(0);
    return errWait(pMan, &DrCalcStmListObj::texstm_defRead);
}

bool DrCalcStmListObj::fn_71007DE3F0() {
    m_stateNo = 22;
    if (--m_reqWait <= 0) {
        m_func = m_reqFunc;
    }
    return false;
}

bool DrCalcStmListObj::texstm_defMidTexWait() {
    m_stateNo = 9;
    m_idleFrame[0] = 0;
    m_idleFrame[1] = 0;
    DrCalcTexStreamMan* pMan = DrCalcTexStreamMan::get();
    pMan->fn_71007DA7F0(1);
    if (m_readState == READ_WAIT) {
        DrMan::get()->setAllMiddelTexStmChk(true);
        return false;
    }
    DrCalcTexStmObj* pObj = m_pAddMemObj;
    m_texMemSize = pObj->m_size;
    pObj->m_flags &= ~0x24;
    m_texObjs[m_heightBegin] = m_pAddMemObj;
    unsigned int prev = 0;
    for (unsigned int i = m_heightBegin + 1; i < m_heightEnd; i++) {
        m_texObjs[i] = pMan->createChildObj(m_texObjs[i - 1], m_texInfo[i].m_offset - prev);
        prev = m_texInfo[i].m_offset;
    }
    m_pAddMemObj = nullptr;
    for (unsigned int i = m_heightBegin; i < m_heightEnd; i++) {
        ResTexObj* pRes0 = &m_pResObj[0][i];
        ResTexObj* pRes1 = &m_pResObj[1][i];
        pRes0->m_pData = pRes1->m_pData = static_cast<const unsigned char*>(m_texObjs[i]->m_pMem);
        pRes0->m_size = pRes1->m_size = m_texObjs[i]->m_size;
        pRes0->m_flags = pRes1->m_flags = 0;
        pRes0->m_subFlags = pRes1->m_subFlags = 0;
    }
    m_readMemSize = 0;
    m_func = &DrCalcStmListObj::fn_71007DE660;
    m_flags &= ~0x40000;
    m_flags |= 0x4;
    return false;
}

bool DrCalcStmListObj::fn_71007DE5F0() {
    m_stateNo = 10;
    return errWait(DrCalcTexStreamMan::get(), &DrCalcStmListObj::texstm_deTexCheck);
}

bool DrCalcStmListObj::fn_71007DEC50() {
    m_stateNo = 15;
    m_idleFrame[0] = 0;
    m_idleFrame[1] = 0;
    DrCalcTexStreamMan::get()->fn_71007DA7F0(1);
    bool ready = static_cast<DrCalcStmShareWork*>(m_pWorkTex)->fn_71007DF0C0((m_flags >> 19) & 1);
    if (!ready) {
        DrMan::get()->setAllMiddelTexStmChk(true);
        return ready;
    }
    m_texMemSize = 0;
    m_flags &= ~0x40004;
    m_flags |= 4;
    m_func = &DrCalcStmListObj::fn_71007DECF0;
    m_readMemSize = 1800;
    return ready;
}

// Switch 2: the stream level lowered to 2 first, m_readMemSize where Switch 1 cleared its 0x90, the next state
// fn_71007DE660 (0x71007DEA50: 2.0.0's texstm_defHeightWait at the same place in the file, state 12)
bool DrCalcStmListObj::texstm_defHeightWait() {
    m_stateNo = 12;
    m_idleFrame[0] = 0;
    m_idleFrame[1] = 0;
    DrCalcTexStreamMan* pMan = DrCalcTexStreamMan::get();
    pMan->fn_71007DA7F0(2);
    if (++m_heightWait >= 2) {
        m_heightWait = 3;
        DrCalcTexStreamMan::get()->fn_71007DA420(m_pAddMemObj);
    }
    if (m_readState != READ_WAIT && m_heightWait >= 2) {
        m_heightWait = 0;
        m_texObjs[m_heightIdx]->m_flags &= ~0xA4;
        m_texObjs[m_heightIdx]->m_flags |= 0x310;
        m_func = &DrCalcStmListObj::fn_71007DE660;
        m_readMemSize = 0;
        return true;
    }
    return false;
}


}
