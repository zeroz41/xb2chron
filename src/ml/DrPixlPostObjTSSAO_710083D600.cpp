#define MM_LIB_FROM_XBRD
#include "classes/grlib/CGLibUniformEtcUtility.h"
#include "classes/ml/DrAPCache.h"
#include "classes/ml/DrCalcClipWorkCone.h"
#include "classes/ml/DrCalcClipWorkPlane.h"
#include "classes/ml/DrCalcClipWorkShadowPlane.h"
#include "classes/ml/DrLightObjLocalIBL.h"
#include "classes/ml/DrMan.h"
#include "classes/ml/DrPixlMemMan.h"
#include "classes/ml/DrShdLgtClustered.h"
#include "classes/ml/DrShdLgtHybrid.h"
#include "classes/ml/DrShdLgtTileBasedDr.h"
#include "classes/ml/ScnObjIBLDr.h"
#include "classes/ml/Scn.h"
#include "classes/ml/ScnObjLightDrSys.h"
#include "classes/ml/ScnObjModelDrSys.h"
#include "classes/ml/ScnRenderDrSys.h"
#include "classes/navi/NvmshAcObj.h"
#include "classes/navi/NvmshManager.h"
#include "classes/navi/NvmshResMan.h"
#include "classes/grlib/context/CGLibSystemContext.h"
#include "grlib/CGLibCtl.h"
#include "grlib/CGLibState.h"
#include "mm/Math.h"
#include "mtl/MemManager.h"
#include "grlib/CGLibUniBaseUtility.h"
#include "grlib/CGLibVtxIndex.h"
#include "grlib/CGLibVtxVertex.h"
#include "idcoli/IDColiGrandObj.h"
#include "idcoli/IDColiInput.h"
#include "idcoli/IDColiTreeTop.h"
#include "idcoli/IDColiUtilColi.h"
#include "ml/CriticalSection.h"
#include "ml/DrAPGxType.h"
#include "ml/DrCalcClipMan.h"
#include "ml/DrCalcGpuCost.h"
#include "ml/DrCalcMan.h"
#include "ml/DrCalcViewWork.h"
#include "ml/DrIniSys.h"
#include "ml/DrLightObjGlobalIBL.h"
#include "ml/DrPixlFormat.h"
#include "ml/DrPixlMan.h"
#include "ml/DrPixlPostMan.h"
#include "ml/DrPixlPostParm.h"
#include "ml/DrPixlPostObjCapture.h"
#include "ml/DrPixlPostObjCubeMapMultiIBL.h"
#include "ml/DrPixlPostObjExpStencil.h"
#include "ml/DrPixlPostObjGlassBr.h"
#include "ml/DrPixlPostObjMotionBlur2.h"
#include "ml/DrPixlPostObjSSR.h"
#include "ml/DrPixlPostObjTMAA.h"
#include "ml/DrPixlPostObjTSSAO.h"
#include "ml/DrPixlPostObjUnbranchToDepth.h"
#include "ml/DrPixlShadowRaytrace.h"
#include "ml/DrRequetIBL.h"
#include "ml/DrResMdoUniformBlock.h"
#include "ml/DrShdCubeCapFilter.h"
#include "ml/DrShdDataList.h"
#include "ml/DrShdDataObj.h"
#include "ml/DrShdLgtMan.h"
#include "ml/DrShdMan.h"
#include "ml/MTRand.h"
#include "navi/NvmshAcMan.h"

namespace ml {

DrPixlPostObjCubeMapMultiIBL::~DrPixlPostObjCubeMapMultiIBL() {
    if (m_capFilter != nullptr) {
        delete m_capFilter;
        m_capFilter = nullptr;
    }
    m_stmOut[0].release();
    m_stmOut[1].release();
    m_fetch.release();
    m_vertex.release();
    for (int i = 0; i < 2; i++) {
        if (m_cubeMap[i] != nullptr) {
            delete m_cubeMap[i];
            m_cubeMap[i] = nullptr;
        }
    }
}

unsigned int DrPixlPostObjCubeMapMultiIBL::getPremMipCount() const { return m_premMipCount; }

bool DrPixlPostObjCubeMapMultiIBL::requestIBL(DrRequetIBL& request) {
    DrPixlPostParm* parm = m_drMan->m_postParm[m_drMan->m_postParmIdx];
    if (!parm->m_multiIBL || m_requests.full()) {
        return false;
    }
    int count = 0;
    for (mm::mtl::FixedQueue<DrRequetIBL, 30>::iterator it = m_requests.begin(); it != m_requests.end(); ++it) {
        if ((*it).m_id == request.m_id) {
            if (*(*it).m_pState == 1) {
                return false;
            }
            if (++count == 4) {
                return false;
            }
        }
    }
    *request.m_pState = 1;
    m_requests.push_back(request);
    return true;
}

void DrPixlPostObjCubeMapMultiIBL::cancelIBL(unsigned long id) {
    const mm::mtl::FixedQueue<DrRequetIBL, 30>& requests = m_requests;
    for (mm::mtl::FixedQueue<DrRequetIBL, 30>::const_iterator it = requests.begin(); it != requests.end(); ++it) {
        if ((*it).m_id == id) {
            *(*it).m_pState = 3;
        }
    }
}

unsigned int DrPixlPostObjUpscale::s_initWidth = grlib::context::CGLibSystemContext::DLSS_OUTPUT_WIDTH;
unsigned int DrPixlPostObjUpscale::s_initHeight = grlib::context::CGLibSystemContext::DLSS_OUTPUT_HEIGHT;

DrPixlPostObjUpscale::DrPixlPostObjUpscale(DrMan* drMan, DrPixlMan* pixlMan, DrPixlPostMan* postMan)
    : DrPixlPostObj(drMan, pixlMan, postMan), m_srcWidth(s_initWidth), m_srcHeight(s_initHeight),
      m_dstWidth(s_initWidth), m_dstHeight(s_initHeight), m_resized(true), m_jitterIdx(0), m_jitterNum(8) {
    m_reserved44[0] = 0;
    m_reserved44[1] = 0;
    m_target = new (m_drMan->m_workHandle, nullptr, 0) DrPixlRenderTarget(m_drMan);
    m_reserved18 = 0;
    m_mode = 0;
    m_reserved20 = 0;
    m_requested = false;
    m_jitterNum = 16;
    fn_710083F280(0);
}

DrPixlPostObjUpscale::~DrPixlPostObjUpscale() {
    if (m_target != nullptr) {
        delete m_target;
        m_target = nullptr;
    }
}

void DrPixlPostObjUpscale::fn_710083F450() { m_requested = true; }

void DrPixlPostObjUpscale::fn_710083F710(unsigned int value) {
    m_reserved18 = value;
    if (value < 2) {
        grlib::context::CGLibSystemContext::sys()->fn_71008EAC00(value);
    }
    m_resized = true;
}

void DrPixlPostObjUpscale::fn_710083F760(unsigned int value) {
    grlib::context::CGLibSystemContext::sys()->fn_71008EAC10(value - 1 < 5 ? value : 0);
    m_resized = true;
}

void DrPixlPostObjUpscale::fn_710083F7B0(int mode) {
    m_mode = mode;
    m_resized = true;
}

void DrPixlPostObjUpscale::fn_710083F7C0(int value) { m_reserved20 = value; }

}
