// Switch 2's third translation unit of the texture streamer (0x71007DEE90..): the shared textures' work and
// textures. The stream lists' unit calls their small members out of line (fn_71007DC820's
// DrCalcStmShareWork::fn_71007DEFE0, fn_71007DECF0's fn_71007DF200), so they are compiled apart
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

bool DrCalcStmShareWork::fn_71007DF0C0(bool mark) {
    bool ready = true;
    for (int i = 0; i < m_num; i++) {
        if (!(m_ppTex[i]->m_flags & 0xC0)) {
            ready = false;
        }
    }
    if (mark) {
        for (int i = 0; i < m_num; i++) {
            m_ppTex[i]->m_flags |= 0x400;
        }
    }
    return ready;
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

void DrCalcStmShareTex::fn_71007DF2B0() {
    if (m_useCount == 0) {
        return;
    }
    DrCalcTexStreamMan* pMan = DrCalcTexStreamMan::get();
    if (!pMan->fn_71007DB0A0((m_flags >> 10) & 1)) {
        return;
    }
    m_pMemObjs[0] = pMan->fn_71007DA0F0(m_size);
    if (m_pMemObjs[0] == nullptr) {
        pMan->callOptimization(m_size);
        return;
    }
    char path[128];
    snprintf(path, sizeof(path), "%snx/m/%08x.wismt", pMan->m_texDir.m_str, m_key);
    DevFileParamTh param;
    param.m_readSize = m_size;
    param.m_buffer = m_pMemObjs[0]->m_pMem;
    param.m_size = param.m_readSize;
    param.m_prio = (m_flags & 0x400) ? static_cast<FILE_PRIO>(1) : static_cast<FILE_PRIO>(DrMan::get()->fn_71007D2750());
    param.m_path = path;
    m_func = &DrCalcStmShareTex::fn_71007DF820;
    if (pMan->fn_71007DB180(this, param)) {
        m_flags |= 0x202;
        m_pMemObjs[0]->m_flags |= 0x24;
        DrMan::get()->setAllMiddelTexStmChk(true);
        pMan->fn_71007DA7F0(1);
    } else {
        m_flags |= 0x80;
        m_func = &DrCalcStmShareTex::fn_71007DF8F0;
        pMan->fn_71007DA420(m_pMemObjs[0]);
    }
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
