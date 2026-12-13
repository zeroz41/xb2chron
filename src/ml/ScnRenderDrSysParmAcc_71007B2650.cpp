#include "nvn/nvn.h"
#include "nn/diag.h"
#include "grlib/CGLibTexDescriptor.h"
#include "grlib/CGLibSamplerDescriptor.h"
#include "grlib/CGLibTextureBuffer.h"
#include "nn/vi.h"
#include "nv/nv_MemoryManagement.h"
#include <stdlib.h>
#include <algorithm>
#include "grlib/CGLibVtlMemPool.h"
#include "grlib/CGLibMemHandle.h"
#include "grlib/CGLibBuffReleaseTbl.h"
#include "nvn/nvn_FuncPtrInline.h"
#include "mtl/MemManager.h"
#include "ml/MlMem.h"
#include "grlib/CGLibDeviceObj.h"
#include "grlib/CGLibBuffFixAlloc.h"
#include "grlib/CGLibMemPoolAdder.h"
#include "grlib/CGLibMemPool.h"
#include "grlib/CGLibCmdBuffer.h"
#include "classes/grlib/context/CGLibSystemContext.h"
#include "classes/ml/DrMdoMat.h"
#include "classes/ml/ScnRender.h"
#include "classes/ml/ScnRenderDrSys.h"
#include "classes/ml/DrMan.h"
#include "classes/ml/Scn.h"
#include "classes/ml/WorkCpu.h"
#include "classes/cloud/CloudMan.h"
#include "ml/DrIniSys.h"
#include "ml/DrPixlPostParm.h"
#include "ml/ScnRenderDrSysParmAcc.h"
#include "ml/ScnRenderDrViewCtrl.h"
#include "classes/ml/ScnObjModelDrSys.h"
#include "ml/MdoWrkMatRes.h"
#include "classes/ml/DrMdlObj.h"
#include "classes/ml/DrMdoCtlNom.h"
#include "ml/DrResEtcParams.h"
#include "ml/DrResEtcPamObj.h"
#include "ml/DrResMdoMeshObj.h"
#include "ml/DrResMdoVtxMeshObj.h"
#include "ml/DrCreator.h"
#include "ml/DrEnvColiMan.h"
#include "ml/DrEnvironmentMan.h"
#include "ml/ScnObjAccResMdlInfo.h"
#include "ml/ScnObjAccResNode.h"
#include "ml/ScnObjAccEtcParams.h"
#include "ml/ScnObjAccResSubMesh.h"
#include "ml/ScnObjAccVolumeFade.h"
#include "ml/ScnObjAccMdlParticle.h"
#include "ml/MdlVtxParticle.h"
#include "ml/ScnObjAccGpuCheck.h"
#include "ml/ScnObjAccStmReadObj.h"
#include "ml/ScnRenderDrEnvColi.h"
#include "ml/ScnObjAccRimBloom.h"
#include "ml/DrStmReadObj.h"
#include "classes/ml/ScnObjModelDrSysStandard.h"
#include "classes/ml/ScnObjLightDrSys.h"
#include "classes/ml/ScnObjClipDySys.h"
#include "classes/ml/ScnObjIBLDr.h"
#include "classes/ml/ScnObjEnvColiDr.h"
#include "ml/ScnObjAccSeamPos.h"
#include "ml/ScnObjAccSeamEtcPos.h"
#include "classes/ml/DrMdoCtlPos.h"
#include "nn/os.h"
#include "classes/grlib/CGLibManager.h"
#include "grlib/CGLibVtxInstans.h"
#include "grlib/CGLibVtxOneInstans.h"
#include "grlib/CGLibVtxVertex.h"
#include "grlib/CGLibVtxStmOut.h"
#include <string.h>
#include <new>

namespace ml {

ScnRenderDrEnvColi::ScnRenderDrEnvColi(int view) { m_envColi = DrMan::getIns()->m_envMan[view]->m_envColiMan; }

ScnRenderDrEnvColi::~ScnRenderDrEnvColi() {}

bool ScnRenderDrEnvColi::testEnvColi(const mm::Vec3& pos, float range) {
    return m_envColi->testEnvColi(nullptr, pos, range);
}

int ScnRenderDrEnvColi::getWindId() const { return m_envColi->m_result.m_windId; }

bool ScnRenderDrEnvColi::isRoom() const { return (m_envColi->m_result.m_flags >> 2) & 1; }

ScnRenderDrSysParmAcc::ScnRenderDrSysParmAcc() : m_drMan(nullptr), m_postParm(nullptr), m_view(0) {
    m_drMan = DrMan::get();
    m_postParm = m_drMan->m_postParm[m_view];
}

ScnRenderDrSysParmAcc::ScnRenderDrSysParmAcc(ScnRenderDrSys* render, int view)
    : m_drMan(nullptr), m_postParm(nullptr) {
    m_drMan = render->m_drMan;
    m_postParm = m_drMan->m_postParm[view];
    m_view = view;
}

void ScnRenderDrSysParmAcc::setDOFOverride(bool enable) { m_postParm->setOverrideDOF(enable); }

void ScnRenderDrSysParmAcc::setGlbSpd(float speed) { m_drMan->m_glbSpd = speed; }

void ScnRenderDrSysParmAcc::setMdlSpd(float speed) { m_drMan->m_mdlSpd = speed; }

void ScnRenderDrSysParmAcc::setToneMap(bool enable) { m_postParm->m_toneMap = enable; }

void ScnRenderDrSysParmAcc::setOverrideToneMap(float value) { m_postParm->setOverrideToneMap(value); }

void ScnRenderDrSysParmAcc::fn_71007B2780(bool enable) { m_drMan->m_launchFlag400Off = enable; }

void ScnRenderDrSysParmAcc::setMotBlurOverride(bool enable) { m_postParm->setOverrideMotBlur(enable); }

void ScnRenderDrSysParmAcc::setMotBlur(bool enable) { m_postParm->m_motBlur = enable; }

void ScnRenderDrSysParmAcc::setMotBlurDefault(bool enable) { m_drMan->m_iniSys->m_postParm.m_motBlurDefault = enable; }

void ScnRenderDrSysParmAcc::setDOF(bool enable) { m_postParm->setDOF(enable); }

bool ScnRenderDrSysParmAcc::isDOF() const { return m_postParm->m_dofOverride || m_postParm->m_dof; }

void ScnRenderDrSysParmAcc::setDoFPixlRatio(float ratio) { m_postParm->setDoFPixlRatio(ratio); }

void ScnRenderDrSysParmAcc::setDoFDistance(float distance) { m_postParm->setDoFDistance(distance); }

void ScnRenderDrSysParmAcc::setDoFRange(float range) { m_postParm->setDoFRange(range); }

void ScnRenderDrSysParmAcc::setDoFStrength(float strength) { m_postParm->setDoFStrength(strength); }

void ScnRenderDrSysParmAcc::setDoFLens(float lens) { m_postParm->setDoFLens(lens); }

void ScnRenderDrSysParmAcc::setDoFBlend(float blend) { m_postParm->setDoFBlend(blend); }

void ScnRenderDrSysParmAcc::setDofHLvMode(bool enable) { m_postParm->setDOFHlv(enable); }

void ScnRenderDrSysParmAcc::setDofPixlLv(int level) {
    DrPixlPostParm* postParm = m_postParm;
    if (level < 0 || level >= 3) {
        postParm->setDoFPixlLv(0);
        return;
    }
    postParm->setDoFPixlLv(level);
}

void ScnRenderDrSysParmAcc::setDOFAutoFocus(bool enable) { m_postParm->setDOFAutoFocus(enable); }

void ScnRenderDrSysParmAcc::setDOFFocusNum(int num) {
    if (num > 11U) {
        num = 0;
    }
    m_postParm->setDoFocusNum(num);
}

void ScnRenderDrSysParmAcc::setDOFFocusMin(float min) { m_postParm->setDofFocusMin(min); }

float ScnRenderDrSysParmAcc::getDoFPixlRatio() const { return m_postParm->m_dofPixlRatio; }

float ScnRenderDrSysParmAcc::getDoFDistance() const { return m_postParm->m_dofDistance; }

float ScnRenderDrSysParmAcc::getDoFRange() const { return m_postParm->m_dofRange; }

float ScnRenderDrSysParmAcc::getDoFStrength() const { return m_postParm->m_dofStrength; }

float ScnRenderDrSysParmAcc::getDoFLens() const { return m_postParm->m_dofLens; }

float ScnRenderDrSysParmAcc::getDoFBlend() const { return m_postParm->m_dofBlend; }

bool ScnRenderDrSysParmAcc::isDofHLvMode() const { return m_postParm->m_dofHLvMode; }

int ScnRenderDrSysParmAcc::getDofPixlLv() const { return m_postParm->m_dofPixlLv; }

bool ScnRenderDrSysParmAcc::isDOFAutoFocus() const { return m_postParm->m_dofAutoFocus; }

int ScnRenderDrSysParmAcc::getDOFFocusNum() const { return m_postParm->m_dofFocusNum; }

float ScnRenderDrSysParmAcc::getDOFFocusMin() const { return m_postParm->m_dofFocusMin; }

void ScnRenderDrSysParmAcc::setPlaneCloudNum(unsigned int num) {
    cloud::CloudMan* cloudMan = DrMan::getIns()->m_cloudMan;
    if (cloudMan != nullptr) {
        cloudMan->setCldNum(num);
    }
}

void ScnRenderDrSysParmAcc::setGlobalWind(const mm::Vec3& power) { m_drMan->setGlobalWind(power); }

void ScnRenderDrSysParmAcc::setAutoReduction(bool enable) { m_drMan->setAutoReduction(enable); }

void ScnRenderDrSysParmAcc::setColorFilterOverride(bool enable) { m_postParm->setOverrideColorFilter(enable); }

void ScnRenderDrSysParmAcc::setColorFilterNum(int num) { m_postParm->setColorFilterNum(num); }

void ScnRenderDrSysParmAcc::setColorFilterFarNum(int num) { m_postParm->setColorFilterFarNum(num); }

void ScnRenderDrSysParmAcc::setColorFilterFrm(float frame) { m_postParm->setColorFilterFrm(frame); }

void ScnRenderDrSysParmAcc::setRainDrop(bool enable) { m_postParm->m_rainDrop = enable; }

void ScnRenderDrSysParmAcc::setTimeVal(float time) { m_drMan->setTimeVal(time); }

void ScnRenderDrSysParmAcc::setWeather(int weather) { m_postParm->m_weather = weather; }

void ScnRenderDrSysParmAcc::setWeatherFrame(float frame) { m_postParm->setWeatherFrame(frame); }

void ScnRenderDrSysParmAcc::weatherFrmEnd() { m_drMan->weatherFrmEnd(); }

void ScnRenderDrSysParmAcc::setSeamMapAddPosMode(bool enable) { m_drMan->m_seamMapAddPosMode = enable; }

void ScnRenderDrSysParmAcc::setSeamMapReadPos(const mm::Vec3& pos) {
    m_drMan->m_seamMapReadPos = pos;
}

void ScnRenderDrSysParmAcc::setSelectIdDisp(int index, bool off) {
    if (off) {
        m_drMan->offGblIdx(index, true);
    } else {
        m_drMan->setGblIdx(index, true);
    }
}

void ScnRenderDrSysParmAcc::fn_71007B2AB0(int mode) {
    if (mode < 0) {
        m_drMan->m_seamReadErrMode = 0;
    } else if (mode >= 5) {
        m_drMan->m_seamReadErrMode = 5;
    } else {
        m_drMan->m_seamReadErrMode = mode;
    }
}

bool ScnRenderDrSysParmAcc::isMdlAllMiddleTexStm() const { return m_drMan->isAllMiddelTexStmChk(); }

bool ScnRenderDrSysParmAcc::isSeamMapRead() const { return m_drMan->isSeamMapStmOk(); }

bool ScnRenderDrSysParmAcc::isSeamMapOn() const { return m_drMan->isSeamMapOn(); }

void ScnRenderDrSysParmAcc::setToonDirLightScale(bool enable) { m_drMan->m_toonDirLightScale = enable; }

void ScnRenderDrSysParmAcc::setToonAmbient(bool enable) {
    if (enable) {
        m_drMan->m_toonAmbient = 3;
    } else {
        m_drMan->m_toonAmbient = 0;
    }
}

void ScnRenderDrSysParmAcc::setPlayerPos(const mm::Vec3& pos) {}

void ScnRenderDrSysParmAcc::setCameraLight(bool enable) { m_drMan->m_cameraLight = enable; }

void ScnRenderDrSysParmAcc::createAddRenderView(ScnRenderDrViewCtrl* view) {
    DR_VIEW_PARAM param;
    param.m_width = view->m_width;
    param.m_height = view->m_height;
    param.m_viewNo = view->m_viewIndex + 1;
    param.m_clear = view->m_clear;
    param.m_flagA = view->m_flagA;
    param.m_flagB = view->m_flagB;
    param.m_texture = &view->m_texture;
    param.m_isReady = &view->m_isReady;
    param.m_color = view->m_color;
    param.m_scaleX = &view->m_scaleX;
    param.m_scaleY = &view->m_scaleY;
    m_drMan->createAddRenderSystem(&param);
}

void ScnRenderDrSysParmAcc::deleteAddRenderView(ScnRenderDrViewCtrl* view) {
    m_drMan->deleteAddRenderSystem(view->m_viewIndex + 1);
}

void ScnRenderDrSysParmAcc::setModelTexture(const ScnRenderDrMdlTexture& texture) {
    DR_MODEL_TEXTURE modelTexture;
    modelTexture.m_texture = texture.m_texture;
    modelTexture.m_enable = texture.m_enable;
    m_drMan->setModelTexture(&modelTexture, texture.m_slot);
}

void ScnRenderDrSysParmAcc::resetModelTexture(unsigned int slot) { m_drMan->resetModelTexture(slot); }

void ScnRenderDrSysParmAcc::setGlassBr(bool enable, unsigned int arg) { m_postParm->setGlassBrk(enable, arg); }

bool ScnRenderDrSysParmAcc::isGlassBr() { return m_postParm->m_glassBr; }

void ScnRenderDrSysParmAcc::setViewRenderSkip(unsigned int view, bool skip) {
    DrMan* drMan = DrMan::get();
    if (skip) {
        drMan->m_viewRenderSkip |= 1 << view;
    } else {
        drMan->m_viewRenderSkip &= ~(1 << view);
    }
}

void ScnRenderDrSysParmAcc::resetScene() { m_postParm->resetScene(); }

void ScnRenderDrSysParmAcc::setAutoResetScene(bool enable) { DrMan::get()->m_autoResetScene = enable; }

void ScnRenderDrSysParmAcc::setGamma(float gamma) { DrMan::get()->m_gamma = gamma; }

void ScnRenderDrSysParmAcc::setCaptureMode(bool enable) {
    DrMan* drMan = DrMan::get();
    if (enable) {
        drMan->m_captureMode[DrMan::s_nDblStockIdx] = 1;
    } else {
        drMan->m_captureMode[DrMan::s_nDblStockIdx] = 2;
    }
}

}
