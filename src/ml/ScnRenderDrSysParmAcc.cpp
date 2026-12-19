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
ScnObjAccResMdlInfo::ScnObjAccResMdlInfo(ScnObjModel* model) {
    m_drMdl = nullptr;
    m_drMdl = static_cast<ScnObjModelDrSys*>(model)->m_pMdlObj;
}

int ScnObjAccResMdlInfo::isGpuRender() const { return m_drMdl->isGpuRender(); }

void ScnObjAccResMdlInfo::setAlwaysMiddleTexStm(bool on) { m_drMdl->setAlwaysMiddleTexStm(on); }

void ScnObjAccResMdlInfo::setGpuClip(bool on) { m_drMdl->setGpuClip(on); }

void ScnObjAccResMdlInfo::setAlwaysTexStm(bool on) { m_drMdl->setAlwaysTexStm(on); }

void ScnObjAccResMdlInfo::setDblBuffAlpha(bool on) { m_drMdl->setDblBuffAlpha(on); }

void ScnObjAccResMdlInfo::setSpAlphaMode(bool on) { m_drMdl->setSpAlphaMode(on); }

void ScnObjAccResMdlInfo::setCamCheckMode(bool on) { m_drMdl->setCamCheckMode(on); }

bool ScnObjAccResMdlInfo::isCamCheckResl() const { return m_drMdl->isCamCheckResl(); }

void ScnObjAccResMdlInfo::createAfterImage(const DrMdlAfterImageParams& params) {
    if (m_drMdl->m_mdlType != 0) {
        return;
    }
    static_cast<DrMdoCtlNom*>(m_drMdl)->createAfterImage(
        params.m_params0[0], params.m_params0[1], params.m_params0[2], params.m_color0, params.m_params1[0],
        params.m_params1[1], params.m_params1[2], params.m_color1, params.m_params2[0], params.m_params2[1],
        params.m_params2[2]);
}

void ScnObjAccResMdlInfo::releaseAfterImage() {
    if (m_drMdl->m_mdlType != 0) {
        return;
    }
    static_cast<DrMdoCtlNom*>(m_drMdl)->releaseAfterImage();
}

bool ScnObjAccResMdlInfo::fn_71007AF2D0() {
    if (m_drMdl == nullptr) {
        return true;
    }
    return m_drMdl->fn_7100816340();
}

ScnObjAccResNode::ScnObjAccResNode() : m_drMdl(nullptr) {}

ScnObjAccResNode::ScnObjAccResNode(ScnObjModel* model) : m_drMdl(static_cast<ScnObjModelDrSys*>(model)->m_pMdlObj) {}

void ScnObjAccResNode::setDrMdl(DrMdlObj* mdl) { m_drMdl = mdl; }

int ScnObjAccResNode::getBoneMax() const { return m_drMdl->getNodeMax(); }

int ScnObjAccResNode::getBoneIndex(const char* name) const { return m_drMdl->getNodeIdx(name); }

const char* ScnObjAccResNode::getBoneName(int index) const {
    if (index < 0) {
        return nullptr;
    }
    return m_drMdl->getNodeName(index);
}

void ScnObjAccResNode::setBoneMat(int index, const mm::Mat44& mat) { m_drMdl->setResBoneMat(index, mat); }

const mm::Mat44& ScnObjAccResNode::getBoneMat(int index) const { return m_drMdl->getResBoneMat(index); }

mm::Mat44* ScnObjAccResNode::getBoneMatPtr(int index) { return m_drMdl->getResBoneMatPtr(index); }

MdoNodeWork* ScnObjAccResNode::fn_71007AF3B0(int index) { return m_drMdl->fn_71007D3DF0(index); }

void ScnObjAccResNode::fn_71007AF3C0(int index, const mm::Vec4& trans, const mm::Quat& rot, const mm::Vec4& scale) {
    m_drMdl->fn_71007D3E00(index, trans, rot, scale);
}

ScnObjAccEtcParams::ScnObjAccEtcParams(ScnObjModel* model) {
    DrMdlObj* mdl = static_cast<ScnObjModelDrSys*>(model)->m_pMdlObj;
    if (mdl->m_mdlType != 0) {
        m_table = nullptr;
    } else {
        m_table = static_cast<DrMdoCtlNom*>(mdl)->m_etcParams;
    }
}

unsigned int ScnObjAccEtcParams::getMax() const {
    if (m_table == nullptr) {
        return 0;
    }
    return m_table->m_paramNum;
}

const char* ScnObjAccEtcParams::getName(unsigned int index) const {
    if (m_table == nullptr) {
        return nullptr;
    }
    if (index >= m_table->m_paramNum) {
        return nullptr;
    }
    return reinterpret_cast<const char*>(m_table->m_pams) +
           static_cast<const DrResEtcPamObj::ParamName*>(m_table->m_data)[index].m_nameOfs;
}

int ScnObjAccEtcParams::getIndex(const char* name) const {
    if (m_table != nullptr) {
        for (unsigned long i = 0; i < m_table->m_paramNum; i++) {
            if (strcmp(name, reinterpret_cast<const char*>(m_table->m_pams) +
                                 static_cast<const DrResEtcPamObj::ParamName*>(m_table->m_data)[i].m_nameOfs) == 0) {
                return i;
            }
        }
    }
    return -1;
}

void ScnObjAccEtcParams::setParams(unsigned int index, float value) {
    if (m_table != nullptr && index < m_table->m_paramNum) {
        m_table->m_params[index].setParams(value);
    }
}

void ScnObjAccEtcParams::setPreParams(unsigned int index, float value) {
    if (m_table != nullptr && index < m_table->m_paramNum) {
        m_table->m_params[index].setPreParams(value);
    }
}

void ScnObjAccEtcParams::setInitParams(unsigned int index, float value) {
    if (m_table != nullptr && index < m_table->m_paramNum) {
        m_table->m_params[index].setInitParams(value);
    }
}

void ScnObjAccEtcParams::setRimBloom(bool on) {
    if (m_table != nullptr) {
        m_table->m_flags = !on ? (m_table->m_flags & ~1) : (m_table->m_flags | 1);
    }
}

ScnObjAccResSubMesh::ScnObjAccResSubMesh(ScnObjModel* model) {
    m_mesh = nullptr;
    DrMdlObj* mdl = static_cast<ScnObjModelDrSys*>(model)->m_pMdlObj;
    if (mdl->m_mdlType == 0 && mdl->m_pWrkMatRes != nullptr) {
        MdoWrkMatRes* res = mdl->m_pWrkMatRes;
        m_mesh = static_cast<DrMdoCtlNom*>(mdl)->m_mesh;
        const MdoMdlData* data = res->m_pMdlData;
        m_subMesh = reinterpret_cast<const char*>(data) + data->m_subMeshOfs;
    }
}

int ScnObjAccResSubMesh::getExtMax() const {
    if (m_mesh == nullptr) {
        return 0;
    }
    return m_mesh->m_num;
}

int ScnObjAccResSubMesh::getExtIdx(const char* name) const {
    if (m_mesh == nullptr) {
        return -1;
    }
    return m_mesh->getIdx(name);
}

const char* ScnObjAccResSubMesh::getExtName(int index) const {
    DrResMdoMeshParts* parts = m_mesh->m_parts;
    return parts[static_cast<unsigned int>(index)].m_name;
}

void ScnObjAccResSubMesh::setExtAlpha(int index, float alpha) {
    DrResMdoMeshParts* parts = m_mesh->m_parts;
    parts[static_cast<unsigned int>(index)].setDefAlpha(alpha);
}

ScnObjAccVolumeFade::ScnObjAccVolumeFade(ScnObjModel* model) : m_material(static_cast<ScnObjModelDrSys*>(model)->m_pMdlObj) {}

ScnObjAccVolumeFade::~ScnObjAccVolumeFade() {}

int ScnObjAccVolumeFade::getMax() const {
    if (m_material == nullptr) {
        return 0;
    }
    return m_material->getVanishEffectMax();
}

void ScnObjAccVolumeFade::setParams(const VolumeFadeParams& params, int index) {
    if (m_material == nullptr) {
        return;
    }
    if (index >= 0) {
        MdoVanishEffectWrk* wrk = m_material->getVanishEffectWrk(index, DrMan::s_nDblIdx);
        if (wrk != nullptr) {
            std::copy(params.m_colors, params.m_colors + 5, wrk->m_colors);
            wrk->m_color0 = params.m_color0;
            wrk->m_color1 = params.m_color1;
            std::copy(params.m_values0, params.m_values0 + 5, wrk->m_values0);
            std::copy(params.m_values1, params.m_values1 + 5, wrk->m_values1);
            std::copy(params.m_values2, params.m_values2 + 5, wrk->m_values2);
            wrk->m_value0 = params.m_value0;
            wrk->m_value1 = params.m_value1;
            wrk->m_volumeTexIdx = params.m_value2;
            wrk->m_flags |= 0xEFF;
        }
    } else {
        for (unsigned int i = 0; i < m_material->getVanishEffectMax(); i++) {
            MdoVanishEffectWrk* wrk = m_material->getVanishEffectWrk(i, DrMan::s_nDblIdx);
            std::copy(params.m_colors, params.m_colors + 5, wrk->m_colors);
            wrk->m_color0 = params.m_color0;
            wrk->m_color1 = params.m_color1;
            std::copy(params.m_values0, params.m_values0 + 5, wrk->m_values0);
            std::copy(params.m_values1, params.m_values1 + 5, wrk->m_values1);
            std::copy(params.m_values2, params.m_values2 + 5, wrk->m_values2);
            wrk->m_value0 = params.m_value0;
            wrk->m_value1 = params.m_value1;
            wrk->m_volumeTexIdx = params.m_value2;
            wrk->m_flags |= 0xEFF;
        }
    }
}

void ScnObjAccVolumeFade::setRatio(float ratio, int index) {
    if (m_material == nullptr) {
        return;
    }
    if (index >= 0) {
        MdoVanishEffectWrk* wrk = m_material->getVanishEffectWrk(index, DrMan::s_nTriStockIdx);
        if (wrk != nullptr) {
            wrk->m_ratio = ratio;
            wrk->m_flags |= 0x100;
        }
    } else {
        for (unsigned int i = 0; i < m_material->getVanishEffectMax(); i++) {
            MdoVanishEffectWrk* wrk = m_material->getVanishEffectWrk(i, DrMan::s_nTriStockIdx);
            wrk->m_ratio = ratio;
            wrk->m_flags |= 0x100;
        }
    }
}

float ScnObjAccVolumeFade::getRatio(unsigned int index) const {
    float ratio = 0.0f;
    if (m_material != nullptr) {
        MdoVanishEffectWrk* base = m_material->getVanishEffectWrk(index, 3);
        if (base != nullptr) {
            MdoVanishEffectWrk* wrk = m_material->getVanishEffectWrk(index, DrMan::s_nTriStockIdx);
            if (!(wrk->m_flags & 0x100)) {
                wrk = m_material->getVanishEffectWrk(index, DrMan::s_nTriIdx);
                if (!(wrk->m_flags & 0x100)) {
                    return base->m_ratio;
                }
            }
            ratio = wrk->m_ratio;
        }
    }
    return ratio;
}

ScnObjAccRimBloom::ScnObjAccRimBloom(ScnObjModel* model) : m_drMdl(static_cast<ScnObjModelDrSys*>(model)->m_pMdlObj) {}

ScnObjAccRimBloom::~ScnObjAccRimBloom() {}

void ScnObjAccRimBloom::setRimColor(const mm::Col3& color) {
    if (m_drMdl != nullptr) {
        MdoRimBloomWrk* wrk = m_drMdl->getRimBloomWrk(DrMan::s_nTriStockIdx);
        if (wrk != nullptr) {
            wrk->m_color = color;
            wrk->m_flags |= 1;
        }
    }
}

void ScnObjAccRimBloom::setRimEmissive(float emissive) {
    if (m_drMdl != nullptr) {
        MdoRimBloomWrk* wrk = m_drMdl->getRimBloomWrk(DrMan::s_nTriStockIdx);
        if (wrk != nullptr) {
            wrk->m_emissive = emissive;
            wrk->m_flags |= 8;
        }
    }
}

void ScnObjAccRimBloom::setRimPower(float power) {
    if (m_drMdl != nullptr) {
        MdoRimBloomWrk* wrk = m_drMdl->getRimBloomWrk(DrMan::s_nTriStockIdx);
        if (wrk != nullptr) {
            wrk->m_power = power;
            wrk->m_flags |= 2;
        }
    }
}

void ScnObjAccRimBloom::setBlackRatio(float ratio) {
    if (m_drMdl != nullptr) {
        MdoRimBloomWrk* wrk = m_drMdl->getRimBloomWrk(DrMan::s_nTriStockIdx);
        if (wrk != nullptr) {
            wrk->m_blackRatio = ratio;
            wrk->m_flags |= 4;
        }
    }
}

ScnObjAccMdlParticle::ScnObjAccMdlParticle(ScnObjModel* model) {
    DrMdlObj* mdl = static_cast<ScnObjModelDrSys*>(model)->m_pMdlObj;
    if (mdl->m_mdlType != 0) {
        m_vtxMesh = nullptr;
    } else {
        m_vtxMesh = static_cast<DrMdoCtlNom*>(mdl)->m_vtxMesh;
    }
}

void ScnObjAccMdlParticle::setActive(bool active, unsigned int index) {
    if (m_vtxMesh != nullptr) {
        m_vtxMesh->setActive(active, index);
    }
}

void ScnObjAccMdlParticle::setParams(const MdlVtxParticle& params) {
    DrResMdoVtxMeshObj* mesh = m_vtxMesh;
    if (mesh != nullptr) {
        mesh->m_val100 = params.m_val0;
        mesh->m_val104 = params.m_val4;
        mesh->m_val108 = params.m_val8;
        mesh->m_val10C = params.m_valC;
        mesh->m_val110 = params.m_val10;
        mesh->m_val114 = params.m_val14;
        mesh->m_val120 = params.m_val20;
        mesh->m_val124 = params.m_val24;
        mesh->m_val128 = params.m_val28;
        mesh->m_val12C = params.m_val2C;
        mesh->m_val130 = params.m_alpha;
        if (mesh->m_val124 > 1.0f) {
            mesh->m_val124 = 1.0f;
        } else if (mesh->m_val124 < 0.0f) {
            mesh->m_val124 = 0.0f;
        }
        if (mesh->m_val128 > 1.0f) {
            mesh->m_val128 = 1.0f;
        } else if (mesh->m_val128 < 0.0f) {
            mesh->m_val128 = 0.0f;
        }
    }
}

ScnObjAccSeamPos::ScnObjAccSeamPos(ScnObjModel* model) : m_anm(nullptr) {
    DrMdlObj* mdl = static_cast<ScnObjModelDrSys*>(model)->m_pMdlObj;
    if (mdl->m_mdlType == 3) {
        m_anm = &static_cast<DrMdoCtlSeam*>(mdl)->m_instAnm;
    } else if (mdl->m_mdlType == 1) {
        m_anm = &static_cast<DrMdoCtlPos*>(mdl)->m_instAnm;
    } else {
        m_anm = nullptr;
    }
}

unsigned int ScnObjAccSeamPos::getMax() const {
    if (m_anm == nullptr) {
        return 0;
    }
    if (m_anm->m_header == nullptr) {
        return 0;
    }
    return m_anm->m_header->partsMax;
}

ScnObjAccPartsPos ScnObjAccSeamPos::getObj(unsigned int index) {
    if (m_anm == nullptr) {
        return ScnObjAccPartsPos(nullptr);
    }
    DrResMdoInstPartsObj* obj;
    if (m_anm->m_header == nullptr) {
        obj = nullptr;
    } else {
        obj = m_anm->m_parts[index];
    }
    return ScnObjAccPartsPos(obj);
}

ScnObjAccPartsPos::ScnObjAccPartsPos(DrResMdoInstPartsObj* obj) : m_obj(obj) {}

void ScnObjAccPartsPos::setMatrix(const mm::Mat44& mat) { m_obj->setMatrix(mat); }
void ScnObjAccPartsPos::fn_71007AFDE0(const DrResMdoPosInstAnm::AnmPos& pos) { m_obj->fn_7100897320(pos); }
void ScnObjAccPartsPos::getMatrix(mm::Mat44& mat) { m_obj->getMatrix(mat); }
const char* ScnObjAccPartsPos::getName() const { return m_obj->m_names + m_obj->m_info->nameOfs; }
unsigned int ScnObjAccPartsPos::getID() const { return m_obj->m_info->id; }
bool ScnObjAccPartsPos::isPosAnm() const { return (m_obj->m_info->flags >> 4) & 1; }
bool ScnObjAccPartsPos::isNodeAnm() const { return (m_obj->m_info->flags >> 3) & 1; }
bool ScnObjAccPartsPos::isPosMatrix() const { return (m_obj->m_info->flags & 0x30) != 0; }
bool ScnObjAccPartsPos::isRandomStart() const { return (m_obj->m_info->flags >> 1) & 1; }
bool ScnObjAccPartsPos::isSwitch() const { return (m_obj->m_info->flags >> 7) & 1; }
bool ScnObjAccPartsPos::isColiOff() const { return (m_obj->m_flags >> DrResMdoInstPartsObj::FLAG_COLI_OFF) & 1; }
bool ScnObjAccPartsPos::isColiSkipData() const { return (m_obj->m_flags >> DrResMdoInstPartsObj::FLAG_COLI_SKIP_DATA) & 1; }
void ScnObjAccPartsPos::setAlpha(float alpha) { m_obj->m_alpha.m_cpu->m_value.m_alpha = alpha; }
bool ScnObjAccPartsPos::isLoop() const { return (m_obj->m_flags >> DrResMdoInstPartsObj::FLAG_LOOP) & 1; }
void ScnObjAccPartsPos::setPosFrame(float frame, bool apply) { m_obj->setPosFrame(frame, apply); }
float ScnObjAccPartsPos::getPosFrame() const { return m_obj->getPosFrame(); }
float ScnObjAccPartsPos::getPosMaxFrame() const { return m_obj->getPosMaxFrame(); }
float ScnObjAccPartsPos::getPosStartFrame() const { return m_obj->getPosStartFrame(); }
void ScnObjAccPartsPos::fn_71007AFF50(bool apply) { m_obj->fn_7100897240(apply); }
void ScnObjAccPartsPos::setNodeFrame(float frame, bool flag) { m_obj->setNodeFrame(frame, flag); }
float ScnObjAccPartsPos::getNodeFrame() const { return m_obj->getNodeFrame(); }
float ScnObjAccPartsPos::getNodeMaxFrame() const { return m_obj->getNodeMaxFrame(); }
float ScnObjAccPartsPos::getNodeStartFrame() const { return m_obj->getNodeStartFrame(); }
void ScnObjAccPartsPos::getAnmMatrix(DrResMdoPosInstAnm::AnmPos* pos) const { m_obj->getAnmMatrix(*pos); }
unsigned int ScnObjAccPartsPos::getSwitchID() const { return m_obj->getSwitchID(); }
void ScnObjAccPartsPos::setSwitchID(unsigned int id) { m_obj->setSwitchID(id); }

ScnObjAccSeamEtcPos::ScnObjAccSeamEtcPos(ScnObjModel* model) : m_list(nullptr) {
    DrMdlObj* mdl = static_cast<ScnObjModelDrSys*>(model)->m_pMdlObj;
    if (mdl->m_mdlType != 3) {
        m_list = nullptr;
    } else {
        m_list = &static_cast<DrMdoCtlSeam*>(mdl)->m_etcPos;
    }
}

unsigned int ScnObjAccSeamEtcPos::getObjMax() const {
    if (m_list == nullptr) {
        return 0;
    }
    return m_list->m_max;
}

ScnObjAccPartsEtcPos ScnObjAccSeamEtcPos::getObj(unsigned int index) {
    return ScnObjAccPartsEtcPos(&m_list->m_entries[index]);
}

const char* ScnObjAccPartsEtcPos::getObjName() const {
    const DrMdoCtlSeam::EtcPos::Data* data = m_entry->m_data;
    return reinterpret_cast<const char*>(data) + data->objNameOfs;
}
const char* ScnObjAccPartsEtcPos::getEffName() const {
    const DrMdoCtlSeam::EtcPos::Data* data = m_entry->m_data;
    return reinterpret_cast<const char*>(data) + data->effNameOfs;
}
float ScnObjAccPartsEtcPos::getRange() const { return m_entry->m_data->range; }
float ScnObjAccPartsEtcPos::getNearClip(unsigned int index) const { return m_entry->m_data->nearClip[index]; }
float ScnObjAccPartsEtcPos::getFarClip(unsigned int index) const { return m_entry->m_data->farClip[index]; }
unsigned int ScnObjAccPartsEtcPos::getMatrixMax() const { return m_entry->m_data->matrixMax; }
const mm::Mat44& ScnObjAccPartsEtcPos::getMatrix(unsigned int index) const {
    const DrMdoCtlSeam::EtcPos::Data* data = m_entry->m_data;
    const mm::Mat44* mats = reinterpret_cast<const mm::Mat44*>(reinterpret_cast<const char*>(data) + data->matrixOfs);
    return mats[index];
}
bool ScnObjAccPartsEtcPos::isDisp(unsigned int index) const {
    if (m_entry->m_dispOn) {
        return true;
    }
    const DrMdoCtlSeam::EtcPos::Data* data = m_entry->m_data;
    unsigned short dispIdx =
        reinterpret_cast<const unsigned short*>(reinterpret_cast<const char*>(data) + data->dispIdxOfs)[index];
    if (dispIdx != 0 && (DrMan::getIns()->m_dispOff.m_render->m_value.m_bits[dispIdx >> 5] & (1 << (dispIdx & 0x1F))) != 0) {
        return false;
    }
    return true;
}

ScnObjAccGpuCheck::ScnObjAccGpuCheck(DrGpuCheckBase* check) : m_check(check) {}

void ScnObjAccGpuCheck::setPos(const mm::Vec3& pos, float radius) { m_check->setPos(pos, radius); }

bool ScnObjAccGpuCheck::isRender() const { return m_check->isRender(); }

DrGpuCheckBase* ScnObjAccGpuCheck::create(unsigned int arg) {
    DrCreator creator;
    return creator.createGpuCheckObj(arg);
}

ScnObjAccStmReadObj::ScnObjAccStmReadObj(DrStmReadObj* obj) : m_obj(obj) {}

void ScnObjAccStmReadObj::readType(ReadType type) {
    switch (type) {
    case READ_TYPE_0:
        m_obj->m_readType = 0;
        break;
    case READ_TYPE_1:
        m_obj->m_readType = 1;
        break;
    case READ_TYPE_2:
        m_obj->m_readType = 2;
        break;
    }
}

DrStmReadCheck* ScnObjAccStmReadObj::create(const char* name) {
    DrCreator creator;
    return creator.createStmLoadObj(name);
}


void ScnRenderDrSys::setDefaultEvn() {}

void ScnRenderDrSys::applyCamera(ml::ScnObjCam*) {}

void ScnRenderDrSys::update() {}

void ScnRenderDrSys::setup(const ml::ScnSetup*) {}

ScnRenderDrSys::~ScnRenderDrSys() {
    if (m_drMan != nullptr) {
        delete m_drMan;
        m_drMan = nullptr;
    }
}

void ScnRenderDrSys::applyBegin() { m_drMan->begin(); }

void ScnRenderDrSys::applyEnd() { m_drMan->end(); }

bool ScnRenderDrSys::applyLoopCnt() { return m_drMan->loopCnt(); }

void ScnRenderDrSys::applyUpdate(int arg) { m_drMan->apply(arg); }

void ScnRenderDrSys::applyRender(int arg) { m_drMan->render(arg); }

void ScnRenderDrSys::fn_71007B02E0() { m_drMan->fn_71007D2220(); }

void ScnRenderDrSys::tail() { m_drMan->tail(); }

void ScnRenderDrSys::setMdlDblPause(bool pause) { m_drMan->m_mdlDblPause = pause; }

void ScnRenderDrSys::setGlbSpd(float speed) { m_drMan->m_glbSpd = speed; }

void ScnRenderDrSys::setCallBack(IDrDrawCallback* callback) { m_drMan->setCallBack(callback); }

void ScnRenderDrSys::releaseCallBack(IDrDrawCallback* callback) { m_drMan->releaseCallBack(callback); }

void ScnRenderDrSys::openPixelDebugWindow(WinProc* proc) { m_drMan->openPixelDebugWindow(proc); }

void ScnRenderDrSys::openHisgtramDebugWindow(WinProc* proc) { m_drMan->openHistgramDebugWindow(proc); }

ScnObjModel* ScnRenderDrSys::createMdl(Scn* scn, const void* res, const char* name, int view) {
    if (res == nullptr) {
        return nullptr;
    }
    return ScnObjModelDrSysStandard::create(scn, res, name, view);
}

ScnObj* ScnRenderDrSys::createLgt(Scn* scn, const void* res, int view) { return ScnObjLightDrSys::create(scn, res, view); }

void ScnRenderDrSys::createClip(Scn* scn, const void* res, int view) { ScnObjClipDySys::create(scn, res, view); }

ScnObjIBL* ScnRenderDrSys::createIBL(Scn* scn, const void* res, int view) { return ScnObjIBLDr::create(scn, res, view); }

void ScnRenderDrSys::createEnvColi(Scn* scn, const void* res, int view) { ScnObjEnvColiDr::create(scn, res, view); }

ScnRenderDrSys::ScnRenderDrSys(Scn* scn) : ScnRender(scn) {
    m_drMan = new (scn->m_allocHandle, nullptr, 0) DrMan(scn);
}

void ScnRenderDrSys::createDrRender(Scn* scn) {
    WorkCpu::runThread(WorkCpu::getRenderCPUID(), thDrSysInitialize, scn, nullptr, nullptr, true);
}

unsigned int ScnRenderDrSys::thDrSysInitialize(void* arg, void*) {
    Scn* scn = static_cast<Scn*>(arg);
    if (scn->m_renderDrSys == nullptr) {
        scn->m_renderDrSys = new (scn->m_allocHandle, nullptr, 0) ScnRenderDrSys(scn);
    }
    return 0;
}

void ScnRenderDrSysParmAcc::setSelectIdDisp(int index, bool off) {
    if (off) {
        m_drMan->offGblIdx(index, true);
    } else {
        m_drMan->setGblIdx(index, true);
    }
}

void ScnRenderDrSysParmAcc::setRenderTexMode(bool flag) {
    DrMan* drMan = DrMan::get();
    drMan->m_commonFlag = flag;
}

}  // namespace ml
