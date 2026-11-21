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

bool DrCalcStmListObj::texstm_stmchk_topheader() {
    m_stateNo = 0;
    m_idleFrame[0] = 0;
    m_idleFrame[1] = 0;
    if (!(m_flags & FLAG_KEEPMEM)) {
        end();
    } else {
        DrCalcTexStreamMan* pMan = DrCalcTexStreamMan::get();
        if (pMan->pad_2498 >= 0) {
            pMan->pad_2498 = 0;
        }
        if (!(pMan->pad_2068 & 0x20)) {
            m_pMemObj = pMan->createReadFreeObj(0x1000);
            if (m_pMemObj == nullptr) {
                DrCalcTexStreamMan::get()->m_errReadSize += 0x1000;
            } else {
                DevFileParamTh param;
                param.m_offset = 0;
                param.m_readSize = 0x40;
                param.m_buffer = m_pMemObj->m_pMem;
                param.m_size = 0x1000;
                param.m_listener = this;
                param.m_path = m_name.m_str;
                m_pFile = DevFileTh::readFile(param);
                if (m_pFile == nullptr) {
                    if (m_pMemObj) {
                        DrCalcTexStreamMan::get()->clearMemObj(m_pMemObj);
                        m_pMemObj = nullptr;
                    }
                    m_func = &DrCalcStmListObj::texstm_notfileWait;
                    m_endFunc = &DrCalcStmListObj::texstm_notfileWait;
                } else {
                    m_pMemObj->m_flags |= 0x24;
                    m_func = &DrCalcStmListObj::texstm_stmchk_topWait;
                    m_flags |= FLAG_READ;
                    DrMan::get()->setAllMiddelTexStmChk(true);
                }
            }
        }
    }
    return false;
}

bool DrCalcStmListObj::isResSub() const { return (m_flags & (FLAG_RESSUB << DrMan::s_nDblStockIdx)) != 0; }

DrCalcStmListObj::ResTexObj* DrCalcStmListObj::getResVertexObj() {
    return &m_pResObj[DrMan::s_nDblStockIdx][m_vertexIdx];
}

DrCalcStmListObj::ResTexObj* DrCalcStmListObj::getResShaderObj() {
    return &m_pResObj[DrMan::s_nDblStockIdx][m_shaderIdx];
}

DrCalcStmListObj::ResTexObj* DrCalcStmListObj::getResLowTexObj() {
    return &m_pResObj[DrMan::s_nDblStockIdx][m_lowTexIdx];
}

}
