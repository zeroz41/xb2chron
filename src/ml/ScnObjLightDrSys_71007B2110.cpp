#include "classes/ml/DrAPCache.h"
#include "classes/ml/DrCalcClipWorkCone.h"
#include "classes/ml/DrCalcClipWorkPlane.h"
#include "classes/ml/DrCalcClipWorkShadowPlane.h"
#include "classes/ml/DrEnvironmentObj.h"
#include "classes/ml/DrGlobalIBLPack.h"
#include "classes/ml/DrLightObjLocalIBL.h"
#include "classes/ml/DrMan.h"
#include "classes/ml/DrShdLgtClustered.h"
#include "classes/ml/DrShdLgtHybrid.h"
#include "classes/ml/DrShdLgtTileBasedDr.h"
#include "classes/ml/Scn.h"
#include "classes/ml/ScnObjEnvColi.h"
#include "classes/ml/ScnObjEnvColiDr.h"
#include "classes/ml/ScnObjIBL.h"
#include "classes/ml/ScnObjIBLDr.h"
#include "classes/ml/ScnObjLight.h"
#include "classes/ml/ScnObjLightDrSys.h"
#include "classes/ml/ScnObjModelDrSys.h"
#include "classes/ml/ScnPoolObj.h"
#include "classes/ml/ScnRenderDrSys.h"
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
#include "ml/CriticalSection.h"
#include "ml/DrAPGxType.h"
#include "ml/DrCalcClipMan.h"
#include "ml/DrCalcGpuCost.h"
#include "ml/DrCalcMan.h"
#include "ml/DrCalcViewWork.h"
#include "ml/DrCreator.h"
#include "ml/DrEnvColiObj.h"
#include "ml/DrGlobalIBLMan.h"
#include "ml/DrLightMan.h"
#include "ml/DrPixlPostObjExpStencil.h"
#include "ml/DrPixlPostObjUnbranchToDepth.h"
#include "ml/DrResMdoUniformBlock.h"
#include "ml/DrShdCubeCapFilter.h"
#include "ml/DrShdDataList.h"
#include "ml/DrShdDataObj.h"
#include "ml/DrShdLgtMan.h"
#include "mm/Vec3.h"
#include "navi/NvmshAcMan.h"

namespace ml {

// Switch 2 builds ScnObjIBLDr and ScnObjEnvColiDr here (Switch 1: ScnObjLightDrSys.cpp), constructors out of line
ScnObjIBLDr::ScnObjIBLDr(Scn* scn, const void* res, int view) : ScnObjIBL(scn), m_pPack(nullptr), m_view(view) {
    ScnRenderDrSys* render = m_scn->m_renderDrSys;
    if (render != nullptr && render->m_drMan != nullptr && render->m_drMan->m_iblMan[view] != nullptr) {
        m_pPack = render->m_drMan->m_iblMan[view]->createObj(res);
    }
}

ScnObjIBLDr::~ScnObjIBLDr() {
    if (m_pPack != nullptr) {
        ScnRenderDrSys* render = m_scn->m_renderDrSys;
        if (render != nullptr && render->m_drMan != nullptr && render->m_drMan->m_iblMan[m_view] != nullptr) {
            render->m_drMan->m_iblMan[m_view]->releaseObj(m_pPack);
        }
    }
}

ScnObjIBLDr* ScnObjIBLDr::create(Scn* scn, const void* res, int view) {
    if (!scn->m_pool->isValidInsert(5)) {
        return nullptr;
    }
    ScnObjIBLDr* obj = new (scn->m_allocHandle, nullptr, 0) ScnObjIBLDr(scn, res, view);
    scn->m_pool->insert(obj);
    return obj;
}

void ScnObjIBLDr::setReferencePos(const mm::Vec3&) {}

const mm::Vec3& ScnObjIBLDr::getReferencePos() const { return mm::Vec3::zero; }

void ScnObjIBLDr::setFromCaptureTool() { m_pPack->m_captureMode = 2; }

void ScnObjIBLDr::dispDebugWindow(bool, const char*, ml::WinProc*) {}

void ScnObjIBLDr::apply() {
    if (DrGlobalIBLPack* pack = m_pPack) {
        pack->m_flags = !isDisp() ? (pack->m_flags | DrGlobalIBLPack::FLAG_HIDE) : (pack->m_flags & ~DrGlobalIBLPack::FLAG_HIDE);
    }
}

void ScnObjIBLDr::setName(const char*) {}

const char* ScnObjIBLDr::getName() const { return "IBLList"; }

ScnObjEnvColiDr::ScnObjEnvColiDr(Scn* scn, const void* res, int view) : ScnObjEnvColi(scn) {
    DrCreator creator;
    m_pColiObj = creator.createEnvColi(res, view);
}

ScnObjEnvColiDr::~ScnObjEnvColiDr() {
    if (m_pColiObj != nullptr) {
        m_pColiObj->release();
    }
}

ScnObjEnvColiDr* ScnObjEnvColiDr::create(Scn* scn, const void* res, int view) {
    if (!scn->m_pool->isValidInsert(4)) {
        return nullptr;
    }
    ScnObjEnvColiDr* obj = new (scn->m_allocHandle, nullptr, 0) ScnObjEnvColiDr(scn, res, view);
    scn->m_pool->insert(obj);
    return obj;
}

}
