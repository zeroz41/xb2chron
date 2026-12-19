#define MM_LIB_FROM_XBRD
#include "classes/ml/DrResMdoInstPartsAnm.h"
#include "classes/ml/DrResMdoInstPartsGlbID.h"
#include "classes/ml/DrResMdoSeamColi.h"
#include "classes/ml/DrResMdoSortMpf.h"
#include "classes/ml/DrResMdoSortPos.h"
#include "classes/ml/DrResMdoSortSeamAll.h"
#include "classes/ml/DrResMdoSortNom.h"
#include "classes/ml/DrResMdoSortNomLastApha.h"
#include "classes/ml/DrResMdoSortNomFastApha.h"
#include "classes/ml/DrResMdoSortNomCldBackApha.h"
#include "classes/ml/DrResMdoSortGrp.h"
#include "classes/ml/DrMdoGrpList.h"
#include "classes/ml/DrResMdoSortSeamEnvMap.h"
#include "classes/ml/DrResMdoSortCloud.h"
#include "classes/ml/DrMdlBase.h"
#include "classes/cloud/CloudMan.h"
#include "classes/ml/DrShdLgtClustered.h"
#include "classes/navi/NvmshAcObjBaseGbl.h"
#include "ml/DrResEtcParams.h"
#include "ml/DrResMdoMat.h"
#include "ml/DrResQueryObj.h"
#include "ml/DrPixlOccQuery.h"
#include "ml/DrResOccUniformObj.h"
#include "ml/DrResEtcUniformObj.h"
#include "ml/DrResClip.h"
#include "ml/DrResMpfSampler.h"
#include "ml/DrResEtcTexList.h"
#include "classes/ml/DrGpuCheckObj.h"
#include "ml/DrGpuCheckRender.h"
#include "ml/DrMdlMan.h"
#include "ml/DrMdoVertexMan.h"
#include "ml/ScnObjAccGpuCheck.h"
#include "ml/DrShdDataList.h"
#include "ml/DrShdDataObj.h"
#include "grlib/CGLibCtl.h"
#include "grlib/CGLibUniformArray.h"
#include "grlib/CGLibVtxInstans.h"
#include "ml/DrPixlMan.h"
#include "ml/DrCalcMan.h"
#include "ml/DrCalcClipMan.h"
#include "ml/DrLightMan.h"
#include "classes/ml/DrLightObjPnt.h"
#include "classes/ml/DrLightObjSpt.h"
#include <new>
#include "classes/ml/DrStmReadCheck.h"
#include "ml/DrResMdoVertex.h"
#include "grlib/CGLibVtxVertex.h"
#include "grlib/CGLibVtxIndex.h"
#include "classes/ml/DrResMdoSeamRead.h"
#include "classes/ml/DevFileTh.h"
#include "ml/DevFileParamTh.h"
#include "ml/EventFileTh.h"
#include "classes/ml/DrResMdoSeamTexture.h"
#include "classes/ml/DrResMdoSeamVertex.h"
#include "classes/ml/DrResMdoSeamTexList.h"
#include "classes/ml/DrResMdoSeamMemObj.h"
#include "grlib/CGLibTexture.h"
#include "grlib/CGLibTextureBuffer.h"
#include "classes/ml/DrResMdoSeamWrkLight.h"
#include "classes/ml/DrEnvironmentObj.h"
#include "ml/DrEnvironmentMan.h"
#include "classes/ml/DrMan.h"
#include "ml/DrResMdoSeamMemMan.h"
#include "classes/ml/DrResMdoSeamWrkLow.h"
#include "classes/ml/DrResMdoSeamWrkInst.h"
#include "classes/ml/DrResMdoSeamWrkBase.h"
#include "ml/DrResMdoSeamWrkPosInst.h"
#include "ml/DrMdoCtlSeamInstMap.h"
#include "ml/DrPixlShadowCacheMan.h"
#include "classes/ml/DrCalcStmListObj.h"
#include "classes/ml/DrCalcTexStreamMan.h"
#include "ml/MdoWrkVanishEffect.h"
#include "ml/MdsMatVertexInfo.h"
#include "ml/MdsMpfMatInfoHeader.h"
#include "ml/DrCalcViewWork.h"
#include "mm/Math.h"
#include "mtl/MemManager.h"
#include "ml/DrResFetch.h"
#include "ml/DrResMdoLight.h"
#include "ml/DrResMdoPosInstAnm.h"
#include "ml/DrResMdoUniformBlock.h"
#include "ml/DrResEtcPamObj.h"
#include "ml/DrResMdoLodObj.h"
#include "ml/DrResMdoAlpTbl.h"
#include "ml/DrResMdoSeamWrkPosMpf.h"
#include "ml/DrResMdoMeshObj.h"
#include "ml/DrResMdoShdObj.h"
#include "ml/DrShdMdoDecExtTbl.h"
#include "ml/DrResMdoMorpObj.h"
#include "classes/ml/DrMan.h"
#include "classes/ml/DrResMdoInstPartsObj.h"
#include "ml/DrResShdPrePass.h"
#include "ml/DrResShdShw.h"
#include "ml/DrResShdStreamOut.h"
#include "ml/DrResShdObjMot.h"
#include "ml/DrResShdMpf.h"
#include "ml/DrShdDataObj.h"
#include "ml/DrResMdoPos.h"
#include "ml/DrResMdoSeamParmRead.h"
#include "classes/ml/DrResMdoSeamWrkEnv.h"
#include "ml/MdoWrkMatRes.h"
#include <string.h>
#include "ml/DrResMdoInstAnmObj.h"
#include "ml/MdsPosKeepData.h"
#include "ml/DrPixlToonGrad.h"
#include "ml/DrPixlRenderTarget.h"
#include "ml/DrResWrkClipList.h"
#include "ml/DrResMdoSampler.h"
#include "ml/DrPixlMdlSampler.h"
#include "grlib/CGLibSampler.h"
#include "grlib/CGLibUniBaseUtility.h"
#include "ml/DrResFilterData.h"
#include "ml/DrResMdoTexSimple.h"
#include "classes/ml/DrResMdoSeamWrkMpf.h"
#include "ml/DrMdoCtlMpfAuto.h"
#include "ml/DrMdoCtlSeamMpfMap.h"
#include "ml/DrMdoCtlMpfWork.h"
#include "ml/DrMdoCtlMpfInst.h"
#include "ml/DrResMdoInstMdlInfo.h"
#include "ml/DrResMdoVtxMeshObj.h"
#include "ml/DrResMdoTexList.h"
#include "ml/DrResMdoPntAlphaMan.h"
#include "ml/DrMdoMorphing.h"
#include "ml/DrShdMan.h"
#include "classes/ml/DrAPCache.h"

namespace ml {

DrResMdoInstPartsObj::DrResMdoInstPartsObj(const char* names, const Info* info) {
    m_names = names;
    m_info = info;
    m_matrix = nullptr;
    m_alpha.m_cpu->m_value.m_alpha = 1.0f;
    m_alpha.setCopy();
    m_flags = 0;
    m_flags = (m_info->flags & 1) << FLAG_LOOP;
    if ((m_info->flags & 0x200) && m_info->id != 0) {
        DrMan::getIns()->setGblIdx(m_info->id, true);
    }
}

DrResMdoInstPartsAnm::DrResMdoInstPartsAnm(const char* names, const Info* info)
    : DrResMdoInstPartsObj(names, info), m_nodeFrameStock(8) {
    m_posAnm = nullptr;
    m_posFrame = 0.0f;
    m_applyPosFrame = false;
    m_nodeFrame = 0.0f;
    m_oldNodeFrame = 0.0f;
    m_nodeFrameStock.m_cpu->m_value.m_frame = 0.0f;
    m_nodeFrameStock.m_cpu->m_value.m_flag = false;
    m_nodeFrameStock.copyCpu();
    m_frameScale = 1.0f;
    m_nodeFrameRate = 1.0f;
    m_nodeFrameBase = 0;
    m_nodeFrameMax = 0;
    m_visAnm = nullptr;
    m_switches = nullptr;
    m_switchID = 1;
    m_switchMax = 0;
    if (info->frameScale != 0) {
        float scale = info->frameScale * (1.0f / 255.0f);
        m_frameScale = scale + scale;
        m_nodeFrameRate = 1.0f / m_frameScale;
    }
}

DrResMdoInstPartsAnm::~DrResMdoInstPartsAnm() {}

DrResMdoInstPartsGlbID::DrResMdoInstPartsGlbID(const char* names, const Info* info) : DrResMdoInstPartsObj(names, info) {}

DrResMdoInstPartsGlbID::~DrResMdoInstPartsGlbID() {}

DrResMdoSeamColi::DrResMdoSeamColi(int no)
    : m_memObj(nullptr), m_data(nullptr), m_coliInfo(0), m_no(no), m_cnt(0),
      m_dataIdx(0), m_flags(0) {}

DrResMdoSeamColi::~DrResMdoSeamColi() {}

DrResMdoLodParts::DrResMdoLodParts() : m_rate(1.0f), m_flags(0), m_data(nullptr) {
    m_pos.x = 0.0f;
    m_pos.y = 0.0f;
    m_pos.z = 0.0f;
}

bool DrResMdoLodParts::update(int& cnt, DrResMdlLodArg& arg) {
    bool chg = false;
    bool fadeIn;
    if (m_flags & 2) {
        fadeIn = (m_flags & 4) != 0;
    } else if (m_flags & 0x20) {
        if (!(m_flags & 1)) {
            m_flags |= 6;
            chg = true;
        }
        fadeIn = true;
    } else {
        if (m_flags & 1) {
            m_flags |= 0xA;
            chg = true;
        }
        fadeIn = false;
    }
    if (fadeIn) {
        if (arg.m_skip) {
            m_rate = 1.0f;
        } else {
            m_rate += DrMan::get()->m_mpfWindPower * 0.1f;
            if (m_rate > 1.0f) {
                m_rate = 1.0f;
            }
        }
    } else {
        if (arg.m_skip) {
            m_rate = 0.0f;
        } else {
            m_rate += DrMan::get()->m_mpfWindPower * -0.1f;
            if (m_rate < 0.0f) {
                m_rate = 0.0f;
            }
        }
    }
    if (arg.m_skip) {
        m_flags &= ~0xE;
        chg = true;
    } else if (m_flags & 2) {
        if (m_rate <= 0.0f || m_rate >= 1.0f) {
            m_flags &= ~0xE;
            chg = true;
        } else {
            cnt++;
        }
    }
    if (m_rate > 0.0f) {
        m_flags |= 1;
    } else {
        m_flags &= ~1;
    }
    return chg;
}

DrResMdoLodGrp::DrResMdoLodGrp() : m_parts(nullptr), m_num(0), m_curIdx(0), m_state(0) {}

unsigned int DrResMdoLodObj::calcWorkSize(const unsigned char* data) {
    const MdoHeader* header = reinterpret_cast<const MdoHeader*>(data);
    if (!(header->m_flags & MdoHeader::FLAG_LOD)) {
        return sizeof(DrResMdoLodObj) + sizeof(DrResMdoLodParts) + sizeof(DrResMdoLodGrp);
    }
    const MdoLod* lod = reinterpret_cast<const MdoLod*>(data + header->m_lodOfs);
    return sizeof(DrResMdoLodObj) + (lod->m_partsNum + 1) * sizeof(DrResMdoLodParts) +
           (lod->m_grpNum + 1) * sizeof(DrResMdoLodGrp);
}

DrResMdoAlpTbl::DrResMdoAlpTbl() {}

DrResMdoAlpTbl::~DrResMdoAlpTbl() {
    m_inst.release();
}

unsigned int DrResMdoAlpTbl::calcWorkSize(const unsigned char* data) {
    const MdoHeader* header = reinterpret_cast<const MdoHeader*>(data);
    if (!(header->m_flags & MdoHeader::FLAG_ALPTBL)) {
        return 0;
    }
    const AlpHeader* alp = reinterpret_cast<const AlpHeader*>(data + header->m_alpOfs);
    int num = alp->m_num;
    int pad = (4 - num % 4) % 4;
    int bitNum = num / 32 + (num % 32 != 0 ? 1 : 0);
    return sizeof(DrResMdoAlpTbl) + (pad + num + bitNum) * 4;
}

unsigned int DrResMdoAlpTbl::create(unsigned char* work, const unsigned char* data) {
    DrResMdoAlpTbl* obj = new (work) DrResMdoAlpTbl;
    const MdoHeader* header = reinterpret_cast<const MdoHeader*>(data);
    if (!(header->m_flags & MdoHeader::FLAG_ALPTBL)) {
        return 0;
    }
    float* alpha = reinterpret_cast<float*>(work + sizeof(DrResMdoAlpTbl));
    obj->m_alpha = alpha;
    const AlpHeader* alp = reinterpret_cast<const AlpHeader*>(data + header->m_alpOfs);
    obj->m_data = reinterpret_cast<const unsigned char*>(alp) + alp->m_dataOfs;
    obj->m_num = alp->m_num;
    int num = alp->m_num;
    unsigned int alphaNum = (4 - num % 4) % 4 + num;
    obj->m_inst.createInstansBuffer(alphaNum * 8);
    for (unsigned int i = 0; i < obj->m_num; i++) {
        obj->m_alpha[i] = 1.0f;
    }
    unsigned int bitNum = obj->m_num / 32 + ((obj->m_num & 0x1F) != 0 ? 1 : 0);
    unsigned long alphaSize = alphaNum * sizeof(float);
    obj->m_bits = reinterpret_cast<unsigned int*>(work + sizeof(DrResMdoAlpTbl) + alphaSize);
    memset(obj->m_bits, 0, bitNum * sizeof(unsigned int));
    return alphaSize + bitNum * sizeof(unsigned int) + sizeof(DrResMdoAlpTbl);
}

void DrResMdoAlpTbl::release(DrResMdoAlpTbl*& obj) {
    DrResMdoAlpTbl* p = obj;
    if (p != nullptr) {
        p->~DrResMdoAlpTbl();
        obj = nullptr;
    }
}

unsigned int DrResMdoLodObj::create(unsigned char* work, const unsigned char* data) {
    return reinterpret_cast<DrResMdoLodObj*>(work)->setup(data, work + sizeof(DrResMdoLodObj));
}

void DrResMdoLodObj::release(DrResMdoLodObj*& obj) {
    if (obj != nullptr) {
        obj = nullptr;
    }
}

DrResEtcParams::DrResEtcParams() : m_flags(0), m_value(), m_preValue(), m_params(0.0f) {}

DrResEtcPamObj::DrResEtcPamObj() : m_pams(nullptr), m_params(nullptr), m_paramNum(0), m_flags(1) {}

DrResEtcPamObj::~DrResEtcPamObj() {}

void DrResEtcPamObj::mdonode_etcpam_etcmesh_disp(const MdsEtcParamsCallBack* cb, DrResEtcParams* params, wrkCallbackArg& arg) {
    float value = params->getParams();
    DrResMdoMeshParts* parts = arg.m_mesh->m_parts + cb->m_meshNo;
    parts->m_flags &= ~6;
    if (value <= 0.5f) {
        memset(parts->m_alpha, 0, sizeof(parts->m_alpha));
    } else {
        parts->m_alpha[0] = parts->m_alpha[1] = parts->m_alpha[2] = parts->m_alpha[3] = 1.0f;
    }
}

void DrResEtcPamObj::mdonode_etcpam_volfadeanm(const MdsEtcParamsCallBack* cb, DrResEtcParams* params, wrkCallbackArg& arg) {
    if (m_flags & 1) {
        unsigned int idx = arg.m_mesh->m_parts[cb->m_meshNo].m_vanishNo * 4 + 3;
        float value = params->getParams();
        if (value <= 0.01f) {
            arg.m_vanishEffect[idx].m_alpha = arg.m_vanishEffect[idx].m_baseAlpha;
        } else if (value > 1.0f) {
            arg.m_vanishEffect[idx].m_alpha = arg.m_vanishEffect[idx].m_baseAlpha + 1.0f;
        } else {
            arg.m_vanishEffect[idx].m_alpha = value + arg.m_vanishEffect[idx].m_baseAlpha;
        }
        float& alpha = arg.m_vanishEffect[idx].m_alpha;
        if (alpha > 1.0f) {
            alpha = 1.0f;
        } else if (alpha < 0.0f) {
            alpha = 0.0f;
        }
    }
}

DrResEtcPamObj::NodeFunc DrResEtcPamObj::s_pMdoNodeEtcParm[2] = {
    &DrResEtcPamObj::mdonode_etcpam_etcmesh_disp,
    &DrResEtcPamObj::mdonode_etcpam_volfadeanm,
};

void DrResEtcPamObj::callback(DrResMdoMeshObj* mesh, MdoWrkVanishEffect* vanishEffect) {
    if (m_pams->m_cbNum != 0) {
        wrkCallbackArg arg;
        arg.m_mesh = mesh;
        arg.m_vanishEffect = vanishEffect;
        const MdsEtcParamsCallBack* cb = reinterpret_cast<const MdsEtcParamsCallBack*>(
            reinterpret_cast<const unsigned char*>(m_pams) + m_pams->m_cbOfs);
        if (m_pams->m_flags & 1) {
            for (int i = 0; i < m_pams->m_cbNum; i++) {
                (this->*s_pMdoNodeEtcParm[cb[i].m_type])(&cb[i], &m_params[cb[i].m_paramNo], arg);
            }
        } else {
            for (int i = 0; i < m_pams->m_cbNum; i++) {
                (this->*s_pMdoNodeEtcParm[cb[i].m_type])(&cb[i], &m_params[i], arg);
            }
        }
    }
}

void DrResEtcPamObj::update() {
    for (unsigned int i = 0; i < m_paramNum; i++) {
        DrResEtcParams& params = m_params[i];
        if (params.m_flags & (1 << DrMan::s_nDblMemIdx)) {
            params.m_flags &= ~(1 << DrMan::s_nDblMemIdx);
            params.m_params = params.m_value[DrMan::s_nDblMemIdx];
        }
        if ((4 << DrMan::s_nDblMemIdx) & params.m_flags) {
            params.m_flags &= ~(4 << DrMan::s_nDblMemIdx);
            params.m_params = params.m_preValue[DrMan::s_nDblMemIdx];
        }
    }
}

unsigned int DrResEtcPamObj::calcWorkSize(const unsigned char* mdo) {
    const MdoHeader* header = reinterpret_cast<const MdoHeader*>(mdo);
    const MdoEtcPams* pams = reinterpret_cast<const MdoEtcPams*>(mdo + header->m_etcPamOfs);
    return sizeof(DrResEtcPamObj) + pams->m_num * sizeof(DrResEtcParams);
}

void DrResEtcPamObj::release(DrResEtcPamObj*& obj) {
    DrResEtcPamObj* p = obj;
    if (p != nullptr) {
        p->~DrResEtcPamObj();  // Switch 2 calls the out-of-line destructor
        obj = nullptr;
    }
}

void DrResMdoMeshParts::setDefAlpha(float alpha) {
    m_alpha[DrMan::s_nTriStockIdx] = alpha;
    m_flags |= 2 << DrMan::s_nTriStockIdx;
    m_alpha[DrMan::s_nTriIdx] = alpha;
}

unsigned int DrResMdoMeshObj::setup(const unsigned char* mdo, unsigned char* work) {
    // The original sets the part fields through inline setters: each part's address is computed before the value.
    auto setData = [](DrResMdoMeshParts& part, const unsigned char* data) { part.m_data = data; };
    auto setVanishNo = [](DrResMdoMeshParts& part, unsigned char no) { part.m_vanishNo = no; };
    auto setWork = [](DrResMdoMeshParts& part, unsigned char* buf, const unsigned char* src, short idx) {
        const unsigned char* tail = src + 0x40;
        part.m_work = buf;
        part.m_ext = src;
        part.m_extTail = tail;
        memcpy(buf, src, 0x40);
        part.m_triIdx = idx;
    };
    auto setAlpha = [](DrResMdoMeshParts& part, float alpha) {
        part.m_flags &= ~6;
        part.m_alpha[0] = part.m_alpha[1] = part.m_alpha[2] = part.m_alpha[3] = alpha;
    };
    const MdoHeader* header = reinterpret_cast<const MdoHeader*>(mdo);
    if (header->m_partsNum == 0) {
        return 0;
    }
    const MdoParts* parts = reinterpret_cast<const MdoParts*>(mdo + header->m_partsOfs);
    const unsigned char* ext = mdo + header->m_extOfs;
    m_parts = reinterpret_cast<DrResMdoMeshParts*>(work + sizeof(DrResMdoMeshObj));
    m_num = header->m_partsNum;
    unsigned int partsSize = sizeof(DrResMdoMeshObj) + m_num * sizeof(DrResMdoMeshParts);
    unsigned int size = partsSize + header->m_extNum * 0x40;
    unsigned char* extWork = work + partsSize;
    short triIdx = 1;
    for (unsigned int i = 0; i < m_num; i++) {
        const MdoParts* rec = &parts[i];
        m_parts[i].m_name = reinterpret_cast<const char*>(mdo + rec->m_nameOfs);
        setData(m_parts[i], mdo + rec->m_dataOfs);
        m_parts[i].m_flags = 0;
        setAlpha(m_parts[i], 1.0f);
        setVanishNo(m_parts[i], (rec->m_flags >> 20) & 7);
        if (rec->m_flags & 0x10) {
            m_parts[i].m_flags |= 0x20;  // Switch 2 (Switch 1: 0x10)
        }
        if (rec->m_flags & 2) {
            setWork(m_parts[i], extWork, ext, triIdx);
            m_parts[i].m_flags |= DrResMdoMeshParts::FLAG_WORK;
            if (rec->m_flags & 4) {
                m_parts[i].m_flags |= 0x4000000;
            }
            if (rec->m_flags & 0x400) {
                m_parts[i].m_flags |= 0x10000000;
            }
            triIdx++;
            if (rec->m_flags & 0x800) {
                m_parts[i].m_flags |= 0x20000000;
            }
            ext += 0x80;
            extWork += 0x40;
        }
        if (rec->m_flags & 8) {
            setAlpha(m_parts[i], 0.0f);
        }
    }
    return size;
}

bool DrResMdoMeshObj::updateDisplayCheck(bool disp) {
    bool changed = false;
    for (unsigned int i = 0; i < m_num; i++) {
        DrResMdoMeshParts& part = m_parts[i];
        if (part.m_flags & 0x100) {
            part.m_flags &= ~0x100;
            part.m_flags |= 1;
            changed = true;
        }
        if (part.m_flags & 0x200) {
            part.m_flags &= ~0x200;
            part.m_flags &= ~1;
            changed = true;
        }
        // Switch 2 moved the hidden bit from 8 to 0x10 and the bit allowing it from 0x10 to 0x20 (the alpha slots by
        // the triple buffer index take bits 1-3) and keeps the current alpha in m_alpha[3]
        if (m_parts[i].m_flags & 0x20) {
            if (disp) {
                m_parts[i].m_flags |= 0x10;
            } else {
                m_parts[i].m_flags &= ~0x10;
            }
        }
        int idx = DrMan::s_nTriIdx;
        if (part.m_flags & (2 << idx)) {
            part.m_flags &= ~(2 << idx);
            part.m_alpha[3] = part.m_alpha[idx];
        }
        float alpha = part.m_alpha[3];
        if (part.m_flags & 0x10) {
            alpha = 0.0f;
        }
        if (alpha <= 0.02f) {
            if (part.m_flags & 0x8000) {
                part.m_flags &= ~0x8000;
                changed = true;
            }
        } else {
            if (!(part.m_flags & 0x8000)) {
                part.m_flags |= 0x8000;
                changed = true;
            }
        }
        if (alpha < 0.98f) {
            if (part.m_flags & 0x10000) {
                part.m_flags &= ~0x10000;
                changed = true;
            }
        } else {
            if (!(part.m_flags & 0x10000)) {
                part.m_flags |= 0x10000;
                changed = true;
            }
        }
    }
    return changed;
}

int DrResMdoMeshObj::getIdx(const char* name) const {
    for (unsigned int i = 0; i < m_num; i++) {
        if (strcmp(m_parts[i].m_name, name) == 0) {
            return i;
        }
    }
    return -1;
}

unsigned int DrResMdoMeshObj::calcWorkSize(const unsigned char* mdo) {
    const MdoHeader* header = reinterpret_cast<const MdoHeader*>(mdo);
    unsigned int size = 0;
    if (header->m_partsNum != 0) {
        size = sizeof(DrResMdoMeshObj) + header->m_partsNum * sizeof(DrResMdoMeshParts);
        if (header->m_extNum != 0) {
            size += header->m_extNum * 0x40;
        }
    }
    return size;
}

// The original builds a grlib::CGLibVtxInstans at the work start before setup fills the object.
unsigned int DrResMdoMeshObj::create(unsigned char* work, const unsigned char* mdo) {
    // the original constructs a DrResMdoAlpTbl here: Switch 2 calls its out-of-line constructor, which Switch 1's
    // 2.0.0 and 3.0.1 inline to the same CGLibVtxInstans constructor call
    new (work) DrResMdoAlpTbl;
    return reinterpret_cast<DrResMdoMeshObj*>(work)->setup(mdo, work);
}

DrResMdoMeshObj& DrResMdoMeshObj::operator=(const DrResMdoMeshObj& other) {
    for (unsigned int i = 0; i < m_num; i++) {
        DrResMdoMeshParts* dst = m_parts;
        const DrResMdoMeshParts* src = other.m_parts;
        if (dst[i].m_flags & DrResMdoMeshParts::FLAG_WORK) {
            memcpy(dst[i].m_work, src[i].m_work, 0x40);
        }
        dst[i].m_alpha[0] = src[i].m_alpha[0];
        dst[i].m_alpha[1] = src[i].m_alpha[1];
        dst[i].m_alpha[2] = src[i].m_alpha[2];
        dst[i].m_alpha[3] = src[i].m_alpha[3];
        dst[i].m_flags = src[i].m_flags;
        dst[i].m_vanishNo = src[i].m_vanishNo;
    }
    return *this;
}

DrResMdoMeshObj::~DrResMdoMeshObj() {}

void DrResMdoMeshObj::release(DrResMdoMeshObj*& obj) {
    DrResMdoMeshObj* p = obj;
    if (p != nullptr) {
        p->~DrResMdoMeshObj();  // Switch 2 calls the out-of-line destructor
        obj = nullptr;
    }
}

void DrResMdoShdObj::bindShader(DrShdMdoExtTblObj* tbl) {
    const ShdHeader* header = m_header;
    const ShdData* data =
        reinterpret_cast<const ShdData*>(reinterpret_cast<const unsigned char*>(header) + header->m_dataOfs);
    for (int i = 0; i < header->m_num; i++, data++) {
        const unsigned char* base = reinterpret_cast<const unsigned char*>(m_header);
        const char* name = reinterpret_cast<const char*>(base) + data->m_nameOfs;
        unsigned char* work = m_entries[i].m_work;
        unsigned int extIdxOfs = data->m_extIdxOfs;
        for (int j = 0; j < data->m_workNum; j++) {
            const unsigned short* extIdx = reinterpret_cast<const unsigned short*>(base + extIdxOfs);
            unsigned short idx = extIdx[j];
            work[j] = tbl->m_pExtTbl[idx].m_pDecShader->getDeclarationOfs(name);
        }
    }
}

bool DrResMdoShdObj::update(DrShdMdoExtTblObj* tbl) {
    bool changed = false;
    const ShdData* data =
        reinterpret_cast<const ShdData*>(reinterpret_cast<const unsigned char*>(m_header) + m_header->m_dataOfs);
    for (unsigned int i = 0; i < m_num; i++, data++) {
        Entry& entry = m_entries[i];
        unsigned int parm = entry.m_decShdParm;
        if (parm != entry.m_curDecShdParm) {
            entry.m_curDecShdParm = parm;
            const unsigned char* base = reinterpret_cast<const unsigned char*>(m_header);
            unsigned char* work = m_entries[i].m_work;
            unsigned int extIdxOfs = data->m_extIdxOfs;
            for (int j = 0; j < data->m_workNum; j++) {
                const unsigned short* extIdx = reinterpret_cast<const unsigned short*>(base + extIdxOfs);
                unsigned short idx = extIdx[j];
                tbl->m_pExtTbl[idx].setDeclarationIdx(work[j], parm);
            }
            changed = true;
        }
    }
    return changed;
}

int DrResMdoShdObj::getDecShdIdx(const char* name) const {
    const Entry* entries = m_entries;
    const char* base = reinterpret_cast<const char*>(m_header);
    for (unsigned int i = 0; i < m_num; i++) {
        if (strcmp(base + entries[i].m_data->m_nameOfs, name) == 0) {
            return i;
        }
    }
    return -1;
}

void DrResMdoShdObj::setDecShdParm(unsigned int idx, unsigned int parm) {
    if (idx < m_num) {
        m_entries[idx].m_decShdParm = parm;
    }
}

unsigned int DrResMdoShdObj::calcWorkSize(const unsigned char* mdo) {
    const ShdHeader* header =
        reinterpret_cast<const ShdHeader*>(mdo + reinterpret_cast<const MdoHeader*>(mdo)->m_shdOfs);
    const ShdData* data =
        reinterpret_cast<const ShdData*>(reinterpret_cast<const unsigned char*>(header) + header->m_dataOfs);
    unsigned int size = 0;
    for (int i = 0; i < header->m_num; i++, data++) {
        size += data->m_workNum;
    }
    size += -size & 3;
    return size + header->m_num * sizeof(Entry) + sizeof(DrResMdoShdObj);
}

unsigned int DrResMdoShdObj::create(unsigned char* work, const unsigned char* mdo) {
    DrResMdoShdObj* obj = new (work) DrResMdoShdObj();
    const ShdHeader* header =
        reinterpret_cast<const ShdHeader*>(mdo + reinterpret_cast<const MdoHeader*>(mdo)->m_shdOfs);
    Entry* entries = reinterpret_cast<Entry*>(work + sizeof(DrResMdoShdObj));
    obj->m_header = header;
    const ShdData* data =
        reinterpret_cast<const ShdData*>(reinterpret_cast<const unsigned char*>(header) + header->m_dataOfs);
    obj->m_entries = entries;
    obj->m_num = header->m_num;
    unsigned char* shdWork = reinterpret_cast<unsigned char*>(obj->m_entries + header->m_num);
    unsigned int size = 0;
    for (int i = 0; i < header->m_num; i++, data++) {
        new (&obj->m_entries[i]) Entry();
        Entry& entry = obj->m_entries[i];
        entry.m_data = data;
        entry.m_work = shdWork + size;
        entry.m_decShdParm = 1;
        entry.m_curDecShdParm = 1;
        size += data->m_workNum;
    }
    size += -size & 3;
    return size + header->m_num * sizeof(Entry) + sizeof(DrResMdoShdObj);
}

DrResMdoShdObj::DrResMdoShdObj() : m_header(nullptr), m_entries(nullptr), m_num(0) {}

void DrResMdoMorpObj::update(MdoWrkMatRes* wrkMatRes, DrResEtcPamObj* pamObj) {
    DrMdoMorphing morphing(wrkMatRes, this, pamObj);
    morphing.updateParms();
    int blend = morphing.isBlendCheck();
    if (blend != 0) {
        morphing.resetDefVertex();
        if (blend != 1) {
            morphing.blendVertex();
        }
        m_blended = true;
        morphing.parmsUpdate();
    } else if (m_blended) {
        if (m_oldPos) {
            morphing.oldPosVertex();
        }
        m_blended = false;
    }
}

unsigned int DrResMdoMorpObj::calcWorkSize(const unsigned char* mdo) {
    const MdoHeader* header = reinterpret_cast<const MdoHeader*>(mdo);
    const MdoMorphs* morphs = reinterpret_cast<const MdoMorphs*>(mdo + header->m_morphOfs);
    return morphs->m_num * sizeof(Target) + sizeof(DrResMdoMorpObj);
}

unsigned int DrResMdoMorpObj::create(unsigned char* work, const unsigned char* mdo) {
    // The original sets the target pointers through an inline setter: the target's address comes before the value.
    auto setData0 = [](Target& target, const void* data) { target.m_data0 = data; };
    auto setData1 = [](Target& target, const void* data) { target.m_data1 = data; };
    const MdoHeader* header = reinterpret_cast<const MdoHeader*>(mdo);
    const unsigned char* res = mdo + header->m_morphOfs;
    const MdoMorphs* morphs = reinterpret_cast<const MdoMorphs*>(res);
    DrResMdoMorpObj* obj = reinterpret_cast<DrResMdoMorpObj*>(work);
    unsigned int flags = morphs->m_flags;
    const MdoMorphData* data = reinterpret_cast<const MdoMorphData*>(res + morphs->m_dataOfs);
    obj->m_flag0 = 0;
    obj->m_blended = false;
    obj->m_pTarget = reinterpret_cast<Target*>(work + sizeof(DrResMdoMorpObj));
    obj->m_oldPos = flags & 1;
    obj->m_targetNum = morphs->m_num;
    for (int i = 0; i < static_cast<int>(morphs->m_num); i++, data++) {
        new (&obj->m_pTarget[i]) Target;
        setData0(obj->m_pTarget[i], res + data->m_ofs0);
        setData1(obj->m_pTarget[i], res + data->m_ofs1);
        obj->m_pTarget[i].m_data = data;
    }
    return morphs->m_num * sizeof(Target) + sizeof(DrResMdoMorpObj);
}

DrResMdoMorpObj::~DrResMdoMorpObj() {}

void DrResMdoMorpObj::release(DrResMdoMorpObj*& obj) {
    DrResMdoMorpObj* p = obj;
    if (p != nullptr) {
        p->~DrResMdoMorpObj();  // Switch 2 calls the out-of-line destructor
        obj = nullptr;
    }
}

DrResMdoSortNom::DrResMdoSortNom(DrMdoCtlNom* owner) : DrMdoZSortObj(owner) {}

void DrResMdoSortNom::SetupRender() {
    static_cast<DrMdoCtlNom*>(m_owner)->callNomSetupRender();
}

void DrResMdoSortNom::ZPrepassRender() {
    static_cast<DrMdoCtlNom*>(m_owner)->callZSortNomZpreePassRender();
}

void DrResMdoSortNom::ThicknessRenderFirst() {
    static_cast<DrMdoCtlNom*>(m_owner)->callZSortThicknessRenderFirst();
}

void DrResMdoSortNom::ThicknessRenderSecond() {
    static_cast<DrMdoCtlNom*>(m_owner)->callZSortThicknessRenderSecond();
}

void DrResMdoSortNom::render() {
    static_cast<DrMdoCtlNom*>(m_owner)->callZSortNomRender();
}

void DrResMdoSortNom::GBuffRender() {
    static_cast<DrMdoCtlNom*>(m_owner)->callZSortGBuffRender();
}

void DrResMdoSortNom::lightPrePassRender() {
    static_cast<DrMdoCtlNom*>(m_owner)->callZSortLightPrePassRender();
}

void DrResMdoSortNom::alphaRender() {
    static_cast<DrMdoCtlNom*>(m_owner)->callZSortNomAlphaRender();
}

void DrResMdoSortNom::spAlphaRender() {
    static_cast<DrMdoCtlNom*>(m_owner)->callZSortNomSpAlphaRender();
}

void DrResMdoSortNom::refractionRender() {
    static_cast<DrMdoCtlNom*>(m_owner)->callZSortNomRefractionRender();
}

DrResMdoSortNomLastApha::DrResMdoSortNomLastApha(DrMdoCtlNom* owner) : DrMdoZSortObj(owner) {}

void DrResMdoSortNomLastApha::alphaRender() {
    static_cast<DrMdoCtlNom*>(m_owner)->callLastAlphaNomRender();
}

DrResMdoSortNomFastApha::DrResMdoSortNomFastApha(DrMdoCtlNom* owner) : DrMdoZSortObj(owner) {}

void DrResMdoSortNomFastApha::alphaRender() {
    static_cast<DrMdoCtlNom*>(m_owner)->callFastAlphaNomRender();
}

DrResMdoSortNomCldBackApha::DrResMdoSortNomCldBackApha(DrMdoCtlNom* owner) : DrMdoZSortObj(owner) {}

void DrResMdoSortNomCldBackApha::alphaRender() {
    static_cast<DrMdoCtlNom*>(m_owner)->callCldBackAlphaNomRender();
}

DrResMdoSortPos::DrResMdoSortPos(DrMdoCtlPos* owner) : DrMdoZSortObj(owner) {}

DrResMdoSortPos::~DrResMdoSortPos() {}

void DrResMdoSortPos::ZPrepassRender() {
    static_cast<DrMdoCtlPos*>(m_owner)->callZpreePassRenderPosAll();
}

void DrResMdoSortPos::ThicknessRenderFirst() {
    static_cast<DrMdoCtlPos*>(m_owner)->callThicknessRenderFirstPosAll();
}

void DrResMdoSortPos::ThicknessRenderSecond() {
    static_cast<DrMdoCtlPos*>(m_owner)->callThicknessRenderSecondPosAll();
}

void DrResMdoSortPos::render() {
    static_cast<DrMdoCtlPos*>(m_owner)->callRenderPosAll();
}

void DrResMdoSortPos::GBuffRender() {
    static_cast<DrMdoCtlPos*>(m_owner)->callGBuffRenderPosAll();
}

void DrResMdoSortPos::alphaRender() {
    static_cast<DrMdoCtlPos*>(m_owner)->callAlphaRenderPosAll();
}

void DrResMdoSortPos::spAlphaRender() {
    static_cast<DrMdoCtlPos*>(m_owner)->callSpAlphaRenderPosAll();
}

void DrResMdoSortPos::lightPrePassRender() {
    static_cast<DrMdoCtlPos*>(m_owner)->callLightPrePassRenderPosAll();
}

void DrResMdoSortPos::refractionRender() {
    static_cast<DrMdoCtlPos*>(m_owner)->callRefractionRenderPosAll();
}

DrResMdoSortMpf::DrResMdoSortMpf(DrMdoCtlMpf* owner) : DrMdoZSortObj(owner) {}

DrResMdoSortMpf::~DrResMdoSortMpf() {}

void DrResMdoSortMpf::ZPrepassRender() {
    static_cast<DrMdoCtlMpf*>(m_owner)->callZPrepassRender();
}

void DrResMdoSortMpf::render() {
    static_cast<DrMdoCtlMpf*>(m_owner)->callRenderMpf();
}

DrResMdoSortGrp::DrResMdoSortGrp(DrMdoGrpObj* owner) : DrMdoZSortObj(owner) {}

void DrResMdoSortGrp::SetupRender() {
    static_cast<DrMdoGrpObj*>(m_owner)->callNomSetupRender();
}

void DrResMdoSortGrp::ZPrepassRender() {
    static_cast<DrMdoGrpObj*>(m_owner)->callZSortNomZpreePassRender();
}

void DrResMdoSortGrp::ThicknessRenderFirst() {
    static_cast<DrMdoGrpObj*>(m_owner)->callZSortThicknessRenderFirst();
}

void DrResMdoSortGrp::ThicknessRenderSecond() {
    static_cast<DrMdoGrpObj*>(m_owner)->callZSortThicknessRenderSecond();
}

void DrResMdoSortGrp::render() {
    static_cast<DrMdoGrpObj*>(m_owner)->callZSortNomRender();
}

void DrResMdoSortGrp::GBuffRender() {
    static_cast<DrMdoGrpObj*>(m_owner)->callZSortGBuffRender();
}

void DrResMdoSortGrp::lightPrePassRender() {
    static_cast<DrMdoGrpObj*>(m_owner)->callZSortLightPrePassRender();
}

void DrResMdoSortGrp::alphaRender() {
    static_cast<DrMdoGrpObj*>(m_owner)->callZSortNomAlphaRender();
}

void DrResMdoSortGrp::spAlphaRender() {
    static_cast<DrMdoGrpObj*>(m_owner)->callZSortNomSpAlphaRender();
}

void DrResMdoSortGrp::refractionRender() {
    static_cast<DrMdoGrpObj*>(m_owner)->callZSortNomRefractionRender();
}

DrResMdoSortSeamAll::DrResMdoSortSeamAll(void* owner) : DrMdoZSortObj(owner) {}

DrResMdoSortSeamAll::~DrResMdoSortSeamAll() {}

void DrResMdoSortSeamAll::ZPrepassRender() {
    static_cast<DrMdoCtlSeamAll*>(m_owner)->callZPrePassSeamAll();
}

void DrResMdoSortSeamAll::ThicknessRenderFirst() {
    static_cast<DrMdoCtlSeamAll*>(m_owner)->callThicknessFirstSeamAll();
}

void DrResMdoSortSeamAll::ThicknessRenderSecond() {
    static_cast<DrMdoCtlSeamAll*>(m_owner)->callThicknessSecondSeamAll();
}

void DrResMdoSortSeamAll::render() {
    static_cast<DrMdoCtlSeamAll*>(m_owner)->callRenderSeamAll();
}

void DrResMdoSortSeamAll::GBuffRender() {
    static_cast<DrMdoCtlSeamAll*>(m_owner)->callGBuffRenderSeamAll();
}

void DrResMdoSortSeamAll::lightPrePassRender() {
    static_cast<DrMdoCtlSeamAll*>(m_owner)->callLightPrePassRenderSeamAll();
}

void DrResMdoSortSeamAll::alphaRender() {
    static_cast<DrMdoCtlSeamAll*>(m_owner)->callAlphaRenderSeamAll();
}

void DrResMdoSortSeamAll::spAlphaRender() {
    static_cast<DrMdoCtlSeamAll*>(m_owner)->callSpAlphaRenderSeamAll();
}

void DrResMdoSortSeamAll::refractionRender() {
    static_cast<DrMdoCtlSeamAll*>(m_owner)->callRefractionRenderSeamAll();
}

DrResMdoSortSeamEnvMap::DrResMdoSortSeamEnvMap(void* owner) : DrMdoZSortObj(owner) {}

DrResMdoSortSeamEnvMap::~DrResMdoSortSeamEnvMap() {}

void DrResMdoSortSeamEnvMap::render() {
    static_cast<DrMdoCtlSeamAll*>(m_owner)->callRenderSeamEnvMap();
}

void DrResMdoSortSeamEnvMap::GBuffRender() {
    static_cast<DrMdoCtlSeamAll*>(m_owner)->callGBuffRenderSeamEnvMap();
}

void DrResMdoSortSeamEnvMap::lightPrePassRender() {
    static_cast<DrMdoCtlSeamAll*>(m_owner)->callLightPrePassRenderSeamEnvMap();
}

void DrResMdoSortSeamEnvMap::alphaRender() {
    static_cast<DrMdoCtlSeamAll*>(m_owner)->callAlphaRenderSeamEnvMap();
}

void DrResMdoSortSeamEnvMap::spAlphaRender() {
    static_cast<DrMdoCtlSeamAll*>(m_owner)->callSpAlphaRenderSeamEnvMap();
}

void DrResMdoSortSeamEnvMap::refractionRender() {
    static_cast<DrMdoCtlSeamAll*>(m_owner)->callRefractionRenderSeamEnvMap();
}

DrResMdoSortCloud::DrResMdoSortCloud(void* owner) : DrMdoZSortObj(owner) {}

DrResMdoSortCloud::~DrResMdoSortCloud() {}

void DrResMdoSortCloud::alphaRender() {
    cloud::CloudMan* cloudMan = static_cast<cloud::CloudMan*>(m_owner);
    DrMan* man = DrMan::getIns();
    cloudMan->alphaRender(&man->m_drawWorkInfo[man->m_postParmIdx]);
}

float DrResEtcParams::getParams() const {
    return m_params;
}

void DrResMdoLight::lgtCall_col_r(float* value, DrResEtcParams* params) {
    value[0] = params->getParams();
}

void DrResMdoLight::lgtCall_col_g(float* value, DrResEtcParams* params) {
    value[1] = params->getParams();
}

void DrResMdoLight::lgtCall_col_b(float* value, DrResEtcParams* params) {
    value[2] = params->getParams();
}

void DrResMdoLight::lgtCall_col_inv(float* value, DrResEtcParams* params) {
    value[3] = params->getParams();
}

DrResMdoLight::LgtValFunc DrResMdoLight::s_pCallLgtVal[4] = {
    &DrResMdoLight::lgtCall_col_r,
    &DrResMdoLight::lgtCall_col_g,
    &DrResMdoLight::lgtCall_col_b,
    &DrResMdoLight::lgtCall_col_inv,
};

void DrResMdoPosInstAnm::anmInsPosParm_TranX(mm::Vec3* pos, float value) {
    pos[0].x = value;
}

void DrResMdoPosInstAnm::anmInsPosParm_TranY(mm::Vec3* pos, float value) {
    pos[0].y = value;
}

void DrResMdoPosInstAnm::anmInsPosParm_TranZ(mm::Vec3* pos, float value) {
    pos[0].z = value;
}

void DrResMdoPosInstAnm::anmInsPosParm_RotX(mm::Vec3* pos, float value) {
    pos[1].x = value;
}

void DrResMdoPosInstAnm::anmInsPosParm_RotY(mm::Vec3* pos, float value) {
    pos[1].y = value;
}

void DrResMdoPosInstAnm::anmInsPosParm_RotZ(mm::Vec3* pos, float value) {
    pos[1].z = value;
}

void DrResMdoPosInstAnm::anmInsPosParm_SclX(mm::Vec3* pos, float value) {
    pos[2].x = value;
}

void DrResMdoPosInstAnm::anmInsPosParm_SclY(mm::Vec3* pos, float value) {
    pos[2].y = value;
}

void DrResMdoPosInstAnm::anmInsPosParm_SclZ(mm::Vec3* pos, float value) {
    pos[2].z = value;
}

DrResMdoPosInstAnm::AnmInsPosFunc DrResMdoPosInstAnm::s_pCallAnmInsPos[9] = {
    &DrResMdoPosInstAnm::anmInsPosParm_TranX,
    &DrResMdoPosInstAnm::anmInsPosParm_TranY,
    &DrResMdoPosInstAnm::anmInsPosParm_TranZ,
    &DrResMdoPosInstAnm::anmInsPosParm_RotX,
    &DrResMdoPosInstAnm::anmInsPosParm_RotY,
    &DrResMdoPosInstAnm::anmInsPosParm_RotZ,
    &DrResMdoPosInstAnm::anmInsPosParm_SclX,
    &DrResMdoPosInstAnm::anmInsPosParm_SclY,
    &DrResMdoPosInstAnm::anmInsPosParm_SclZ,
};


DrResMdoSeamWrkMpf::DrResMdoSeamWrkMpf()
    : m_memObj(nullptr), m_dataIdx(0), m_dispNum(0), m_readCnt(0),
      m_poliNum(0), m_cacheFlags(0), m_renderNum(), m_matRes(nullptr), m_workBuf(nullptr), m_mpfWork(nullptr),
      m_mpfAuto(nullptr), m_mpfInst(nullptr), m_etcWork(nullptr), m_readSize(0) {}

DrResMdoSeamWrkMpf::~DrResMdoSeamWrkMpf() {
    if (m_matRes != nullptr) {
        m_mpfAuto->autoMpfRelease();
        m_mpfAuto->~DrMdoCtlMpfAuto();
        m_mpfAuto = nullptr;
        m_mpfInst = nullptr;
        m_mpfWork = nullptr;
        if (m_matRes != nullptr) {
            mtl::MemManager::deallocate(m_matRes, 0, false);
            m_matRes = nullptr;
        }
        if (m_workBuf != nullptr) {
            mtl::MemManager::deallocate(m_workBuf, 0, false);
            m_workBuf = nullptr;
        }
    }
    m_memObj = nullptr;
    m_dispNum = 0;
}

void DrResMdoSeamWrkMpf::releaseCache(DrMdoCtlSeamMpfMap* ctl) {
    for (int i = 0; i < m_etcNum; i++) {
        if ((m_etcBits[i >> 5] & (1 << (i & 0x1F))) && m_etcWork[i].m_work != nullptr) {
            ctl->releaseFreeSeamMemObj(m_etcWork[i].m_work);
            m_etcWork[i].m_work = nullptr;
        }
    }
    for (int i = 0; i < m_poliNum; i++) {
        ctl->releaseFreeSeamMemObj(m_poliMemTbl[i]);
    }
    m_poliNum = 0;
    if (m_matRes != nullptr) {
        m_mpfAuto->autoMpfRelease();
        m_mpfAuto->~DrMdoCtlMpfAuto();
        m_mpfAuto = nullptr;
        m_mpfInst = nullptr;
        m_mpfWork = nullptr;
        if (m_matRes != nullptr) {
            mtl::MemManager::deallocate(m_matRes, 0, false);
            m_matRes = nullptr;
        }
        if (m_workBuf != nullptr) {
            mtl::MemManager::deallocate(m_workBuf, 0, false);
            m_workBuf = nullptr;
        }
    }
    m_memObj = nullptr;
    m_dispNum = 0;
}

void DrResMdoSeamWrkMpf::setEtcMpfCache(int id, DrResMdoSeamMemObj* mem) {
    const EtcEntry* entry = m_etcEntry;
    for (int i = 0; i < m_etcNum; i++, entry++) {
        if (entry->m_id == id) {
            m_etcBits[i >> 5] |= 1 << (i & 0x1F);
            DrResMdoSeamWrkPosMpf* work = &m_etcWork[i];
            work->m_work = mem;
            work->m_workNum = i;
            const unsigned char* data = mem->m_pData;
            const EtcData* head = reinterpret_cast<const EtcData*>(data);
            work->m_data = data;
            work->m_pos = data + head->m_posOfs;
            work->m_info = data + head->m_infoOfs;
            work->m_posNum = head->m_posNum;
            m_etcWorkTbl[m_dispNum] = &m_etcWork[i];
            m_dispNum++;
            return;
        }
    }
}

void DrResMdoSeamWrkMpf::setMpfPoliCache(int id, DrResMdoSeamMemObj* mem) {
    const unsigned char* data = reinterpret_cast<const unsigned char*>(m_mpfAuto->m_pHeader);
    const PoliHead* head = reinterpret_cast<const PoliHead*>(data + m_mpfAuto->m_pHeader->m_poliOfs);
    const PoliEntry* entry = reinterpret_cast<const PoliEntry*>(reinterpret_cast<const unsigned char*>(head) + head->m_entryOfs);
    for (int i = 0; i < head->m_entryNum; i++, entry++) {
        if (entry->m_id == id) {
            m_poliBits[i >> 5] |= 1 << (i & 0x1F);
            m_poliMemTbl[m_poliNum] = mem;
            m_poliIdx[m_poliNum] = i;
            setupMpfPoliWork(m_poliNum);
            m_poliNum++;
            return;
        }
    }
}

inline void DrResMdoSeamWrkMpf::setupMpfPoliWork(int idx) {
    _wkMpfAutoBuff* buff = m_buffTbl[idx];
    const unsigned char* data = m_poliMemTbl[idx]->m_pData;
    const PoliData* head = reinterpret_cast<const PoliData*>(data);
    buff->m_max[0] = head->m_max[0];
    buff->m_min[0] = head->m_min[0];
    buff->m_max[1] = head->m_max[1];
    buff->m_min[1] = head->m_min[1];
    buff->m_pPoli = reinterpret_cast<const MdsMpfAutoPoli*>(data + head->m_poliOfs);
    buff->m_pTbl[0] = data + head->m_tblOfs[0];
    buff->m_pTbl[1] = data + head->m_tblOfs[1];
    buff->m_pTbl[2] = data + head->m_tblOfs[2];
    buff->m_pTbl[3] = data + head->m_tblOfs[3];
    if (head->m_treeOfs != 0) {
        buff->m_pTree = reinterpret_cast<const MdsMpfAutoTree*>(data + head->m_treeOfs);
    } else {
        buff->m_pTree = nullptr;
    }
    buff->m_pPoliList = reinterpret_cast<const unsigned int*>(data + head->m_poliListOfs);
    buff->m_pCell = reinterpret_cast<const unsigned int*>(data + head->m_cellOfs);
    buff->m_pGrid = reinterpret_cast<const float(*)[2]>(data + head->m_gridOfs);
    if (head->m_instOfs != 0) {
        buff->m_pInstData = reinterpret_cast<const _wkMpfAutoBuff::Inst*>(data + head->m_instOfs);
        buff->m_pPosTree = reinterpret_cast<const MdsMpfAutoPosTree*>(data + head->m_posTreeOfs);
        buff->m_pIdxTbl = reinterpret_cast<const unsigned int*>(data + head->m_idxTblOfs);
    } else {
        buff->m_pInstData = nullptr;
    }
}

void DrResMdoSeamWrkMpf::calcCacheInfo() {
    for (int i = 0; i < m_dispNum; i++) {
        DrResMdoSeamWrkPosMpf* work = m_etcWorkTbl[i];
        if (work->m_work->m_flags & 2) {
            const unsigned char* data = work->m_work->m_pData;
            const EtcData* head = reinterpret_cast<const EtcData*>(data);
            work->m_data = data;
            work->m_pos = data + head->m_posOfs;
            work->m_info = data + head->m_infoOfs;
        }
    }
    for (int i = 0; i < m_poliNum; i++) {
        if (m_poliMemTbl[i]->m_flags & 2) {
            setupMpfPoliWork(i);
        }
    }
}


inline void DrResMdoTexList::releaseTexInfo() {
    if (m_texNum != 0) {
        for (int i = 0; i < m_texNum; i++) {
            m_texBuf[i].~CGLibTextureBuffer();
        }
        m_texBuf = nullptr;
        m_texNum = 0;
    }
    if (m_texAlloc != nullptr) {
        mtl::MemManager::deallocate(m_texAlloc, 0, false);
        m_texAlloc = nullptr;
    }
}

int DrResWrkClipList::calcWorkSize(const unsigned char* data, unsigned int ofs) {
    const ListHead* head = reinterpret_cast<const ListHead*>(data + ofs);
    int size = (head->m_num / 32) * 4 + 4;
    return size + (0x20 - size % 0x20) % 0x20;
}

int DrResWrkClipList::setupWork(unsigned char* work, const unsigned char* data, unsigned int ofs) {
    const ListHead* head = reinterpret_cast<const ListHead*>(data + ofs);
    m_data = data;
    m_num = head->m_num;
    m_list = data + head->m_ofs;
    m_work = reinterpret_cast<unsigned int*>(work);
    int size = (m_num / 32) * 4 + 4;
    m_workSize = size + (0x20 - size % 0x20) % 0x20;
    return m_workSize;
}

void DrResWrkClipList::changeMemCall(const unsigned char* data, unsigned int ofs) {
    m_data = data;
    m_list = data + reinterpret_cast<const ListHead*>(data + ofs)->m_ofs;
}

void DrResWrkClipList::update(DrCalcClipMan* clipMan) {
    memset(m_work, 0, m_workSize);
    if (clipMan->m_pBitTbl == nullptr) {
        return;
    }
    const ListHead* head = reinterpret_cast<const ListHead*>(m_list);
    for (int i = 0; i < m_num; i++, head++) {
        const ClipEntry* entry = reinterpret_cast<const ClipEntry*>(m_data + head->m_ofs);
        int level = 0;
        bool visible = false;
        for (int j = 0; j < head->m_num; j++, entry++) {
            if (level > entry->m_level) {
                break;
            }
            if (clipMan->m_pBitTbl[entry->m_bitNo >> 5] & (1 << (entry->m_bitNo & 0x1F))) {
                visible = entry->m_type == 0;
                level = entry->m_level;
            } else if (entry->m_type == 1) {
                visible = true;
            }
        }
        if (visible) {
            m_work[i >> 5] |= 1 << (i & 0x1F);
        }
    }
}

unsigned short* DrResMdoSeamWrkPosInst::s_pVertexTbl;
unsigned short* DrResMdoSeamWrkPosInst::s_pTextureTbl;
DrResMdoSeamVertex* DrResMdoSeamWrkPosInst::s_pSeamVertex;
DrResMdoSeamTexture* DrResMdoSeamWrkPosInst::s_pSeamTexture;
DrResMdoSeamParmRead* DrResMdoSeamWrkPosInst::s_pParmRead;

DrResMdoSeamWrkPosInst::DrResMdoSeamWrkPosInst()
    : m_sub(nullptr), m_clipList(nullptr), m_memObj(nullptr), m_shadowCacheBufSize(0), m_entryNum(0), m_flags(0),
      m_buf(nullptr) {}

DrResMdoSeamWrkPosInst::~DrResMdoSeamWrkPosInst() {
    if (m_entryNum != 0) {
        for (int i = 0; i < m_entryNum; i++) {
            m_entries[i].~DrResMdoPos();
        }
        m_entryNum = 0;
    }
    m_memObj = nullptr;
    if (m_buf != nullptr) {
        mtl::MemManager::deallocate(m_buf, 0, false);
        m_buf = nullptr;
    }
}

DrResMdoSeamWrkPosMpf::DrResMdoSeamWrkPosMpf() : m_work(nullptr) {}

void DrResMdoSeamWrkPosMpf::setupMpfBasePos(const unsigned char* data) {
    const MpfHeader* header = reinterpret_cast<const MpfHeader*>(data);
    m_data = data;
    m_work = nullptr;
    m_workNum = 0;
    m_pos = data + header->m_posOfs;
    m_info = data + header->m_infoOfs;
    m_posNum = header->m_posNum;
}

DrResMdoTexList::DrResMdoTexList(const unsigned char* data)
    : m_pPrev(nullptr), m_pNext(nullptr), m_res(data), m_refCount(1), m_texBuf(nullptr), m_stmList(nullptr),
      m_texAlloc(nullptr), m_texNum(0), m_flags(0), m_dataCopy(nullptr), m_data(data), m_reserved90(data), m_mem(data)
{
    createTexInfoList();
    createTexList(m_data, m_mem);
}

void DrResMdoTexList::createTexInfoList() {
    releaseTexInfo();
    m_pool.release();
    m_flags = 0;
    m_texNum = calcTextureMax(m_data);
    unsigned int size = calcTextureMax(m_data) * sizeof(grlib::CGLibTextureBuffer);
    m_texAlloc = mtl::MemManager::allocate(DrMan::get()->m_allocHandle, size, 0x10, "no name", 0);
    m_texBuf = static_cast<grlib::CGLibTextureBuffer*>(m_texAlloc);
    for (int i = 0; i < m_texNum; i++) {
        new (&m_texBuf[i]) grlib::CGLibTextureBuffer();
    }
}

void DrResMdoTexList::createTexList(const unsigned char* data, const unsigned char* mem) {
    m_flags |= FLAG_CREATED;
    const MdsTexInfo* info = reinterpret_cast<const MdsTexInfo*>(data + reinterpret_cast<const MdsTexHeader*>(data)->m_infoOfs);
    if (!(m_flags & FLAG_MEM)) {
        m_flags |= FLAG_MEM;
        const MdsTexInfo* last = (info + m_texNum) - 1;
        int size = last->m_ofs - info[0].m_ofs + last->m_size;
        size += -size & 0xFFF;
        m_pool.setupBuffer(const_cast<unsigned char*>(mem) + info[0].m_ofs, size);
    }
    int base = info[0].m_ofs;
    for (int i = 0; i < m_texNum; i++) {
        grlib::CGLibTexture::createTextureImagePtrs(m_texBuf[i], info[i].m_size, m_pool, info[i].m_ofs - base, false,
                                                    nullptr, true);
    }
}

// Switch 2 keeps byName (its caller passes false) but has only the by-index path.
void DrResMdoTexList::createStmTexInfoList(DrCalcStmListObj* stm, const unsigned char* stmTex, bool byName) {
    releaseTexInfo();
    m_pool.release();
    m_flags = 0;
    unsigned int num = calcTextureMax(m_data);
    m_texNum = num;
    unsigned long texSize = calcTextureMax(m_data) * 0x78;  // the buffers (0x78 bytes each), counted in 32 bits
    unsigned int size = texSize + num * 2;
    if (num & 1) {
        size += 2;
    }
    m_texAlloc = mtl::MemManager::allocate(DrMan::get()->m_allocHandle, size, 0x10, "no name", 0);
    m_texBuf = static_cast<grlib::CGLibTextureBuffer*>(m_texAlloc);
    for (int i = 0; i < m_texNum; i++) {
        new (&m_texBuf[i]) grlib::CGLibTextureBuffer();
    }
    m_flags |= FLAG_STM;
    m_stmIdx = reinterpret_cast<unsigned short*>(static_cast<unsigned char*>(m_texAlloc) + texSize);
    m_stmList = stm;
    for (int i = 0; i < m_texNum; i++) {
        m_stmIdx[i] = 0;
    }
    const unsigned short* idx = reinterpret_cast<const unsigned short*>(stmTex);
    for (int j = 0; j < m_stmList->m_texNum; j++) {
        m_stmIdx[idx[j]] = j + 1;
    }
}

// Switch 2: m_res takes stm, and the texture data is first copied to m_dataCopy (its size from its header).
DrResMdoTexList::DrResMdoTexList(const unsigned char* data, DrCalcStmListObj* stm, const unsigned char* mem,
                                 const unsigned short* stmIdx)
    : m_pPrev(nullptr), m_pNext(nullptr), m_res(stm), m_refCount(1), m_texBuf(nullptr), m_stmList(stm),
      m_texAlloc(nullptr), m_texNum(0), m_flags(0), m_dataCopy(nullptr), m_data(data), m_reserved90(data), m_mem(mem)
{
    unsigned int size = getHeader()->m_size;
    size += -size & 0xF;
    size += 0x10;
    m_dataCopy = static_cast<unsigned char*>(mtl::MemManager::allocate(DrMan::get()->m_allocHandle, size, 0x10, "no name", 0));
    memcpy(m_dataCopy, m_data, size);
    m_data = m_dataCopy;
    createStmTexInfoList(stm, reinterpret_cast<const unsigned char*>(stmIdx), false);
    createTexList(m_data, m_mem);
}

DrResMdoTexList::~DrResMdoTexList() {
    releaseTexInfo();
    m_pool.release();
    m_flags = 0;
    if (m_dataCopy != nullptr) {
        mtl::MemManager::deallocate(m_dataCopy, 0, false);
        m_dataCopy = nullptr;
    }
}

void DrResMdoTexList::update() {
    texStmUpdate();
    m_flags &= ~(FLAG_STM_READ | FLAG_STM_READ_ALL | FLAG_UNK_40000);
}

void DrResMdoTexList::callStmRead(int mode) {
    if (mode != 0) {
        m_flags |= FLAG_STM_READ;
        if (mode == 2) {
            m_flags |= FLAG_STM_READ_ALL;
        }
    }
}

grlib::CGLibTextureBuffer* DrResMdoTexList::getTexObj(unsigned int idx) {
    return &m_texBuf[idx];
}

// Switch 2 falls back to the list's own buffer when the stream has no texture yet
grlib::CGLibTextureBuffer* DrResMdoTexList::getStmTexObj(unsigned int idx) {
    if (m_stmIdx[idx] != 0) {
        grlib::CGLibTextureBuffer* tex = m_stmList->getTexObj(m_stmIdx[idx] - 1);
        if (tex != nullptr) {
            return tex;
        }
    }
    return getTexObj(idx);
}

void DrResMdoTexList::changeMemTexList(const unsigned char* mem) {
    m_data = mem;
    m_reserved90 = mem;
    m_mem = mem;
    const MdsTexInfo* info = getInfo();
    int base = info[0].m_ofs;
    m_flags |= FLAG_MEM;
    const MdsTexInfo* last = (info + m_texNum) - 1;
    int size = last->m_ofs - info[0].m_ofs + last->m_size;
    size += -size & 0xFFF;
    m_pool.setupBuffer(const_cast<unsigned char*>(m_mem) + info[0].m_ofs, size);
    for (int i = 0; i < m_texNum; i++) {
        grlib::CGLibTexture::changeTextureImagePtrs(m_texBuf[i], info[i].m_size, m_pool, info[i].m_ofs - base,
                                                    nullptr);
    }
}

unsigned int DrResMdoTexList::calcTextureMax(const unsigned char* data) {
    return *reinterpret_cast<const unsigned int*>(data);
}

DrResMdoTexSimple::~DrResMdoTexSimple() {
    m_tex.release();
    m_flags &= ~FLAG_CLEAR_MASK;
}

void DrResMdoTexSimple::createTex() {
    grlib::CGLibTexture::createTextureImagePtrs(m_tex, m_image, m_imageSize, false, nullptr, false);
    m_flags |= FLAG_CREATED;
}

int DrResMdoUniformBlock::getStaticUniformBlockSize() {
    return 0x290;
}

int DrResMdoUniformBlock::getMdlUniformBlockSize() {
    return 0xF0;
}

int DrResMdoUniformBlock::getAVACharUniformBlockSize() {
    return 0xE0;
}

int DrResMdoUniformBlock::getToonUniformBlockSize() {
    return 0x70;
}

int DrResMdoUniformBlock::getToon2UniformBlockSize() {
    return 0x40;
}

int DrResMdoUniformBlock::getLightUniformBlockSize() {
    return 0x130;
}

int DrResMdoUniformBlock::getVolTexCalcUniformBlockSize() {
    return 0xA0;
}

int DrResMdoUniformBlock::getRimBloomCalcUniformBlockSize() {
    return 0x20;
}

int DrResMdoUniformBlock::getMpfMaterialUniformBlockSize() {
    return 0x30;
}

int DrResMdoUniformBlock::getValWork(int type, int num) {
    int size = s_nVarSizeTbl[type];
    if (num == 0) {
        num = 1;
    }
    return size * num * 4;
}

void DrResFetch::vert_set_VEC3(int offset, unsigned int location, grlib::CGLibVtxAttr& attr) {
    attr.format = 34;
    attr.location = location;
    attr.offset = offset;
    attr.stream = 0;
}

void DrResFetch::vert_set_BYTE(int offset, unsigned int location, grlib::CGLibVtxAttr& attr) {
    attr.format = 39;
    attr.location = location;
    attr.offset = offset;
    attr.stream = 0;
}

void DrResFetch::vert_set_USHORT2(int offset, unsigned int location, grlib::CGLibVtxAttr& attr) {
    attr.format = 20;
    attr.location = location;
    attr.offset = offset;
    attr.stream = 0;
}

void DrResFetch::vert_set_VEC2(int offset, unsigned int location, grlib::CGLibVtxAttr& attr) {
    attr.format = 22;
    attr.location = location;
    attr.offset = offset;
    attr.stream = 0;
}

void DrResFetch::vert_set_U32(int offset, unsigned int location, grlib::CGLibVtxAttr& attr) {
    attr.format = 37;
    attr.location = location;
    attr.offset = offset;
    attr.stream = 0;
}

void DrResFetch::vert_set_SHORT4(int offset, unsigned int location, grlib::CGLibVtxAttr& attr) {
    attr.format = 43;
    attr.location = location;
    attr.offset = offset;
    attr.stream = 0;
}

void DrResFetch::vert_set_GmPos4(int offset, unsigned int location, grlib::CGLibVtxAttr& attr) {
    attr.format = 34;
    attr.location = location;
    attr.offset = offset;
    attr.stream = 1;
}

void DrResFetch::vert_set_GmScl2(int offset, unsigned int location, grlib::CGLibVtxAttr& attr) {
    attr.format = 22;
    attr.location = location;
    attr.offset = offset;
    attr.stream = 1;
}

void DrResFetch::vert_set_GmCol4(int offset, unsigned int location, grlib::CGLibVtxAttr& attr) {
    attr.format = 37;
    attr.location = location;
    attr.offset = offset;
    attr.stream = 1;
}

void DrResFetch::vert_set_GmCal1(int offset, unsigned int location, grlib::CGLibVtxAttr& attr) {
    attr.format = 46;
    attr.location = location;
    attr.offset = offset;
    attr.stream = 1;
}

void DrResFetch::vert_set_GmCal2(int offset, unsigned int location, grlib::CGLibVtxAttr& attr) {
    attr.format = 46;
    attr.location = location;
    attr.offset = offset;
    attr.stream = 1;
}

void DrResFetch::vert_set_GmCal3(int offset, unsigned int location, grlib::CGLibVtxAttr& attr) {
    attr.format = 46;
    attr.location = location;
    attr.offset = offset;
    attr.stream = 1;
}

void DrResFetch::vert_set_GmInt(int offset, unsigned int location, grlib::CGLibVtxAttr& attr) {
    attr.format = 11;
    attr.location = location;
    attr.offset = offset;
    attr.stream = 1;
}

void DrResFetch::vert_set_S32(int offset, unsigned int location, grlib::CGLibVtxAttr& attr) {
    attr.format = 38;
    attr.location = location;
    attr.offset = offset;
    attr.stream = 0;
}

void DrResFetch::vert_set_GmFloat(int offset, unsigned int location, grlib::CGLibVtxAttr& attr) {
    attr.format = 10;
    attr.location = location;
    attr.offset = offset;
    attr.stream = 1;
}

void DrResFetch::vert_set_OutLineNom(int offset, unsigned int location, grlib::CGLibVtxAttr& attr) {
    attr.format = 38;
    attr.location = location;
    attr.offset = offset;
    attr.stream = 1;
}

void DrResFetch::vert_set_OutLineCol(int offset, unsigned int location, grlib::CGLibVtxAttr& attr) {
    attr.format = 37;
    attr.location = location;
    attr.offset = offset;
    attr.stream = 1;
}

void DrResFetch::vert_set_MofPos(int offset, unsigned int location, grlib::CGLibVtxAttr& attr) {
    attr.format = 34;
    attr.location = location;
    attr.offset = offset;
    attr.stream = 2;
}

void DrResFetch::vert_set_MofNom(int offset, unsigned int location, grlib::CGLibVtxAttr& attr) {
    attr.format = 37;
    attr.location = location;
    attr.offset = offset;
    attr.stream = 2;
}

void DrResFetch::vert_set_MofTan(int offset, unsigned int location, grlib::CGLibVtxAttr& attr) {
    attr.format = 46;
    attr.location = location;
    attr.offset = offset;
    attr.stream = 2;
}

void DrResFetch::vert_set_MofNewTan(int offset, unsigned int location, grlib::CGLibVtxAttr& attr) {
    attr.format = 37;
    attr.location = location;
    attr.offset = offset;
    attr.stream = 2;
}

void DrResFetch::vert_set_SHORT2(int offset, unsigned int location, grlib::CGLibVtxAttr& attr) {
    attr.format = 19;
    attr.location = location;
    attr.offset = offset;
    attr.stream = 0;
}

void DrResFetch::fn_7100875EF0(int offset, unsigned int location, grlib::CGLibVtxAttr& attr) {
    attr.format = 10;
    attr.location = location;
    attr.offset = 0;
    attr.stream = 3;
}

DrResFetch::SetVertFunc DrResFetch::s_callSetVert[53] = {
    &DrResFetch::vert_set_VEC3,
    &DrResFetch::vert_set_VEC3,
    &DrResFetch::vert_set_BYTE,
    &DrResFetch::vert_set_USHORT2,
    &DrResFetch::vert_set_USHORT2,
    &DrResFetch::vert_set_VEC2,
    &DrResFetch::vert_set_VEC2,
    &DrResFetch::vert_set_VEC2,
    &DrResFetch::vert_set_VEC2,
    &DrResFetch::vert_set_VEC2,
    &DrResFetch::vert_set_VEC2,
    &DrResFetch::vert_set_VEC2,
    &DrResFetch::vert_set_VEC2,
    &DrResFetch::vert_set_VEC2,
    &DrResFetch::vert_set_U32,
    &DrResFetch::vert_set_VEC3,
    &DrResFetch::vert_set_SHORT4,
    &DrResFetch::vert_set_U32,
    &DrResFetch::vert_set_VEC3,
    &DrResFetch::vert_set_SHORT4,
    &DrResFetch::vert_set_SHORT4,
    &DrResFetch::vert_set_GmPos4,
    &DrResFetch::vert_set_GmScl2,
    &DrResFetch::vert_set_GmCol4,
    &DrResFetch::vert_set_GmCal1,
    &DrResFetch::vert_set_GmCal2,
    &DrResFetch::vert_set_GmCal3,
    &DrResFetch::vert_set_GmInt,
    &DrResFetch::vert_set_S32,
    &DrResFetch::vert_set_S32,
    &DrResFetch::vert_set_GmFloat,
    &DrResFetch::vert_set_BYTE,
    &DrResFetch::vert_set_S32,
    &DrResFetch::vert_set_S32,
    &DrResFetch::vert_set_OutLineNom,
    &DrResFetch::vert_set_OutLineCol,
    &DrResFetch::vert_set_MofPos,
    &DrResFetch::vert_set_MofNom,
    &DrResFetch::vert_set_MofTan,
    &DrResFetch::vert_set_MofPos,
    &DrResFetch::vert_set_MofNewTan,
    &DrResFetch::vert_set_SHORT2,
    &DrResFetch::vert_set_SHORT2,
    &DrResFetch::vert_set_SHORT2,
    &DrResFetch::vert_set_SHORT2,
    &DrResFetch::vert_set_SHORT2,
    &DrResFetch::vert_set_SHORT2,
    &DrResFetch::vert_set_SHORT2,
    &DrResFetch::vert_set_SHORT2,
    &DrResFetch::vert_set_SHORT2,
    &DrResFetch::vert_set_SHORT2,
    &DrResFetch::vert_set_SHORT2,
    &DrResFetch::fn_7100875EF0,
};

DrResMdoPosInstAnm::DrResMdoPosInstAnm(const MdsInstAnmObj* obj, const unsigned char* names,
                                       const MdsPosKeepData* res)
    : m_value(8) {
    m_obj = obj;
    m_names = names;
    m_res = res;
    for (int i = 0; i < 3; i++) {
        m_value.m_buf[0][i].m_value.m_res = *res;
    }
    m_setMatrixFlags = 0;
    m_frameStart = 0;
    m_frameMax = obj->frameMax;
}

// SW2: three calculation copies; a set matrix is read from the copy that set it (the newest at 30/60 frames a
// second checks the stock bit, then the one or two before), else from the render copy
void DrResMdoPosInstAnm::getMatrix(mm::Mat44& mtx) const {
    if (DevGraph::fn_7100B871A0() >= 60) {
        int idx = DrMan::s_nTriStockIdx;
        if (m_setMatrixFlags & (1 << idx)) {
            mtx = getCpuBefore(0).m_setPos.matrix;
            return;
        }
        if (m_setMatrixFlags & (1 << (idx + 2) % 3)) {
            mtx = getCpuBefore(1).m_setPos.matrix;
            return;
        }
        if (m_setMatrixFlags & (1 << (idx + 1) % 3)) {
            mtx = getCpuBefore(2).m_setPos.matrix;
            return;
        }
    } else {
        if (m_setMatrixFlags & (1 << DrMan::s_nTriStockIdx)) {
            mtx = getCpuBefore(0).m_setPos.matrix;
            return;
        }
        if (m_setMatrixFlags & (1 << DrMan::s_nTriIdx)) {
            mtx = getCpuBefore(1).m_setPos.matrix;
            return;
        }
    }
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            mtx.m[i][j] = m_value.m_render->m_value.m_data.matrix.m[i][j];
        }
    }
}

void DrResMdoInstPartsObj::getMatrix(mm::Mat44& m) const {
    if (m_info->flags & 0x20) {
        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < 4; j++) {
                m.m[i][j] = m_matrix->m[i][j];
            }
        }
    }
}

int DrResMdoPntAlphaMan::getWrkSize(int num) { return num * 0x18 + 0x18; }

int DrResMdoPntAlphaMan::setWrk(DrResMdoPntAlphaMan*& man, int num, unsigned char* work) {
    DrResMdoPntAlphaMan* p = reinterpret_cast<DrResMdoPntAlphaMan*>(work);
    man = p;
    p->m_entryNum = num;
    p->m_activeNum = 0;
    unsigned long size = sizeof(DrResMdoPntAlphaMan) + num * sizeof(Entry);
    p->m_entry = reinterpret_cast<Entry*>(work + sizeof(DrResMdoPntAlphaMan));
    p->m_active = reinterpret_cast<Entry**>(work + size);
    for (int i = 0; i < p->m_entryNum; i++) {
        Entry& entry = p->m_entry[i];
        entry.m_flags = 0;
        entry.m_alpha = 1.0f;
        entry.m_obj = nullptr;
    }
    return size + num * sizeof(Entry*);
}

void DrResMdoPntAlphaMan::update(float delta) {
    int num = 0;
    for (int i = 0; i < m_activeNum; i++) {
        m_active[num] = m_active[i];
        Entry* entry = m_active[i];
        if (entry->m_touched) {
            entry->m_flags &= ~FLAG_TOUCHED;
            if (entry->m_flags & FLAG_FADEIN) {
                entry->m_alpha += delta * 0.1f;
                if (entry->m_alpha > 1.0f) {
                    entry->m_alpha = 1.0f;
                }
            } else {
                entry->m_alpha -= delta * 0.1f;
                if (entry->m_alpha < 0.0f) {
                    entry->m_alpha = 0.0f;
                }
            }
            num++;
        } else {
            entry->m_flags = 0;
            entry->m_alpha = 1.0f;
        }
    }
    m_activeNum = num;
}

float DrResMdoPntAlphaMan::getAlphaObj(const void* obj, bool fadeIn) {
    for (int i = 0; i < m_activeNum; i++) {
        Entry* entry = m_active[i];
        if (entry->m_obj == obj) {
            entry->m_flags |= FLAG_TOUCHED;
            if (fadeIn) {
                entry->m_flags |= FLAG_FADEIN;
            } else {
                entry->m_flags &= ~FLAG_FADEIN;
            }
            return entry->m_alpha;
        }
    }
    for (int i = 0; i < m_entryNum; i++) {
        if (!m_entry[i].m_used) {
            m_active[m_activeNum] = &m_entry[i];
            Entry* claimed = m_active[m_activeNum];
            claimed->m_obj = obj;
            claimed->m_flags = FLAG_USED;
            Entry* entry = m_active[m_activeNum++];
            entry->m_flags |= FLAG_TOUCHED;
            if (fadeIn) {
                entry->m_flags |= FLAG_FADEIN;
            } else {
                entry->m_flags &= ~FLAG_FADEIN;
            }
            return entry->m_alpha;
        }
    }
    return 1.0f;
}

void DrResMdoPntAlphaMan::setAlphaReset(const void* obj, bool fadeIn) {
    for (int i = 0; i < m_activeNum; i++) {
        Entry* entry = m_active[i];
        if (entry->m_obj == obj) {
            entry->m_flags |= FLAG_TOUCHED;
            if (fadeIn) {
                entry->m_flags |= FLAG_FADEIN;
            } else {
                entry->m_flags &= ~FLAG_FADEIN;
            }
            entry->m_alpha = fadeIn ? 1.0f : 0.0f;
            return;
        }
    }
    for (int i = 0; i < m_entryNum; i++) {
        if (!m_entry[i].m_used) {
            m_active[m_activeNum] = &m_entry[i];
            Entry* claimed = m_active[m_activeNum];
            claimed->m_obj = obj;
            claimed->m_flags = FLAG_USED;
            Entry* entry = m_active[m_activeNum++];
            entry->m_flags |= FLAG_TOUCHED;
            if (fadeIn) {
                entry->m_flags |= FLAG_FADEIN;
            } else {
                entry->m_flags &= ~FLAG_FADEIN;
            }
            entry->m_alpha = fadeIn ? 1.0f : 0.0f;
        }
    }
}

// SW2 (0x710087BB30) also writes all three calculation copies and sets bits 0-2 below 60 fps unless the flag is
// set (the frame rate getter 0x7100B871A0 is not declared yet): not identical
void DrResMdoInstPartsAnm::setNodeFrame(float frame, bool flag) {
    m_nodeFrameStock.m_cpu->m_value.m_frame = frame;
    m_nodeFrameStock.m_cpu->m_value.m_flag = flag;
    m_flags |= 1 << DrMan::s_nTriStockIdx;
}

// SW2 (0x710087BBD0) picks the copy by the frame rate and the three-slot index: not identical
float DrResMdoInstPartsAnm::getNodeFrame() const {
    if (m_flags & (1 << DrMan::s_nTriStockIdx)) {
        return m_nodeFrameStock.m_cpu->m_value.m_frame;
    }
    if (m_flags & (1 << DrMan::s_nTriIdx)) {
        return m_nodeFrameStock.m_render->m_value.m_frame;
    }
    return m_nodeFrame;
}

void DrResMdoInstPartsAnm::setSwitchID(unsigned char id) {
    if ((m_info->flags & 0x80) && m_switchID != id) {
        m_switchID = id;
        updateSwitch();
    }
}

void DrResMdoInstPartsAnm::updateSwitch() {
    int switchMax = m_switchMax;
    int no = -1;
    for (int i = 0; i < switchMax; i++) {
        if (m_switches[i].index == m_switchID) {
            no = i;
            break;
        }
    }
    const Switch& sw = m_switches[no == -1 ? 0 : no];
    if (sw.flags & 0x2) {
        m_flags |= 0x8;
    } else {
        m_flags &= ~0x8;
    }
    if (!(sw.flags & 0x1)) {
        return;
    }
    unsigned short start = sw.startFrame;
    unsigned short num = sw.endFrame - sw.startFrame;
    if (m_info->flags & 0x8) {
        m_nodeFrameBase = start;
        m_nodeFrameMax = num;
        bool stocked = m_flags & (1 << DrMan::s_nTriStockIdx);
        float maxFrame = getNodeMaxFrame();
        if (stocked) {
            if (maxFrame < m_nodeFrameStock.m_cpu->m_value.m_frame) {
                m_nodeFrameStock.m_cpu->m_value.m_frame = getNodeMaxFrame();
            }
            if (m_nodeFrameStock.m_cpu->m_value.m_frame < 0.0f) {
                m_nodeFrameStock.m_cpu->m_value.m_frame = 0.0f;
            }
            m_oldNodeFrame = m_nodeFrameStock.m_cpu->m_value.m_frame;
        } else {
            if (maxFrame < m_nodeFrame) {
                m_nodeFrame = getNodeMaxFrame();
            }
            if (m_nodeFrame < 0.0f) {
                m_nodeFrame = 0.0f;
            }
            m_oldNodeFrame = m_nodeFrame;
        }
    }
    if (m_info->flags & 0x10) {
        DrResMdoPosInstAnm* anm = m_posAnm;
        anm->m_frameStart = start;
        anm->m_frameMax = num;
    }
}

unsigned char DrResMdoInstPartsAnm::getSwitchIndex(unsigned int idx) const {
    if (idx < m_switchMax) {
        return m_switches[idx].index;
    }
    return 0;
}

// SW2 (0x710087BF40) first applies m_posFrame to the position animation when m_applyPosFrame is set and clears
// the bit through a frame-rate check (0x7100B86C10): not identical
void DrResMdoInstPartsAnm::update() {
    if (m_info->flags & 0x10) {
        m_posAnm->update();
    }
    if (m_info->flags & 0x8) {
        m_oldNodeFrame = m_nodeFrame;
        if (m_flags & (1 << DrMan::s_nTriIdx)) {
            m_nodeFrame = m_nodeFrameStock.m_render->m_value.m_frame;
            const VisAnm* anm = m_visAnm;
            if (anm != nullptr) {
                float frame = getCalcNodeFrame();
                const VisKey* keys = reinterpret_cast<const VisKey*>(m_names + anm->keyOffset);
                const VisKey* key;
                bool found = true;
                if (anm->getStartFrame() >= frame) {
                    key = &keys[0];
                } else if (anm->getEndFrame() <= frame) {
                    key = &keys[anm->keyNum - 1];
                } else {
                    found = false;
                    for (unsigned int i = 1; i < anm->keyNum; i++) {
                        if (keys[i].frame > frame) {
                            key = &keys[i - 1];
                            found = true;
                            break;
                        }
                    }
                }
                if (found) {
                    if (key->value <= 0.001f) {
                        m_flags &= ~0x10;
                    } else {
                        m_flags |= 0x10;
                    }
                } else {
                    m_flags &= ~0x10;
                }
            }
        }
    }
}

void DrResMdoInstPartsAnm::getMatrix(mm::Mat44& mtx) const {
    if (m_info->flags & 0x10) {
        m_posAnm->getMatrix(mtx);
    } else if (m_info->flags & 0x20) {
        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < 4; j++) {
                mtx.m[i][j] = m_matrix->m[i][j];
            }
        }
    }
}

void DrResMdoInstPartsAnm::getAnmMatrix(DrResMdoPosInstAnm::AnmPos& pos) const {
    if (m_info->flags & 0x10) {
        m_posAnm->getAnmMatrix(&pos, m_posFrame * m_nodeFrameRate);
    } else if (m_info->flags & 0x20) {
        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < 4; j++) {
                pos.matrix.m[i][j] = m_matrix->m[i][j];
            }
        }
    }
}

void DrResMdoInstPartsAnm::setMatrix(const mm::Mat44& mtx) {
    if (m_info->flags & 0x10) {
        DrResMdoPosInstAnm* anm = m_posAnm;
        anm->m_setMatrixFlags |= 1 << DrMan::s_nTriStockIdx;
        anm->m_value.m_cpu->m_value.m_setPos.matrix = mtx;
    }
}

void DrResMdoInstPartsAnm::fn_7100897320(const DrResMdoPosInstAnm::AnmPos& pos) {
    if (m_info->flags & 0x10) {
        DrResMdoPosInstAnm* anm = m_posAnm;
        anm->m_setMatrixFlags |= 1 << DrMan::s_nTriStockIdx;
        anm->m_value.m_cpu->m_value.m_setPos.matrix = pos.matrix;
        anm->m_value.m_cpu->m_value.m_setPos.trans = pos.trans;
        anm->m_value.m_cpu->m_value.m_setPos.rot = pos.rot;
        anm->m_value.m_cpu->m_value.m_setPos.scale = pos.scale;
    }
}

void DrResShdStreamOut::setupStreamShader(unsigned int idx) {
    m_data->setupShader(idx);
}

void (DrResShdShw::*DrResShdShw::s_callShwSet[5])() = {
    &DrResShdShw::shwShdset_DefObj, &DrResShdShw::shwShdset_Inst, &DrResShdShw::shwShdset_Mot,
    &DrResShdShw::shwShdset_InstMot, &DrResShdShw::shwShdset_Fw,
};

void (DrResShdStreamOut::*DrResShdStreamOut::s_callStmOuSet[9])() = {
    &DrResShdStreamOut::stmShdset_Weight, &DrResShdStreamOut::stmShdset_Weight,
    &DrResShdStreamOut::stmShdset_Weight, &DrResShdStreamOut::stmShdset_Weight,
    &DrResShdStreamOut::stmShdset_WetVtx, &DrResShdStreamOut::stmShdset_MofSet,
    &DrResShdStreamOut::stmShdset_MofSet, &DrResShdStreamOut::stmShdset_MeshVtxSet,
    &DrResShdStreamOut::stmShdset_MofSet,
};

DrResShdShw::DrResShdShw(DrShdDataObj* data, int type) {
    m_data = data;
    for (int i = 0; i < 7; i++) {
        m_shaderSel[i] = -1;
    }
    m_flags = 1;
    m_type = type;
    m_texTypeOfs = data->getDeclarationOfs("TEX_TYPE");
    m_sptTypeOfs = m_data->getDeclarationOfs("SPT_TYPE");
    (this->*s_callShwSet[m_type])();
    m_flags &= ~1;
}

void DrResShdShw::setupShader(DrResFetch* fetch) {
    m_data->setupShader(fetch);
}

void DrResShdShw::setDecAType(unsigned int idx) {
    m_data->setDeclarationIdx(m_texTypeOfs, idx);
}

void DrResShdShw::setDecBType(unsigned int idx) {
    m_data->setDeclarationIdx(m_sptTypeOfs, idx);
}

void DrResShdStreamOut::setDecNum(unsigned int idx) {
    m_data->setDeclarationIdx(m_wetNumOfs, idx);
}

void DrResShdStreamOut::stmShdset_Weight() {
    m_shaderSel[0] = 1;
    m_shaderSel[1] = 0;
}

void DrResShdStreamOut::stmShdset_WetVtx() {
    m_shaderSel[0] = 1;
    m_shaderSel[1] = 0;
    m_shaderSel[2] = 2;
    m_wetNumOfs = m_data->getDeclarationOfs("WET_NUM");
}

void DrResShdStreamOut::stmShdset_MofSet() {
    m_shaderSel[0] = 0;
    m_shaderSel[1] = 0;
}

void DrResShdStreamOut::stmShdset_MeshVtxSet() {
    m_shaderSel[0] = 0;
    m_shaderSel[1] = 1;
}


DrResFetch::DrResFetch() {}

DrResFetch::~DrResFetch() {
    release();
}

void DrResFetch::clearWork() {
    release();
}

void DrResFetch::setMdlVertexParam(int num, const MdsMatVertexInfo* info) {
    grlib::CGLibVtxAttr attr[53];  // Switch 2 reserves 53 (0x350 bytes of stack; Switch 1: 52)
    for (int i = 0; i < num; i++, info++) {
        s_callSetVert[info->m_attr](info->m_size, i, attr[i]);
    }
    createFetchObj(attr, num);
}

void DrResFetch::setDefVertexParam(int type) {
    (this->*s_callDefVertex[type])();
}

DrResShdPrePass::DrResShdPrePass(DrShdDataObj* data, int type) {
    m_data = data;
    for (int i = 0; i < 11; i++) {
        m_shaderSel[i] = -1;
    }
    m_flags = 1;
    m_type = type;
    m_passTypeOfs = data->getDeclarationOfs("DECL_PASS_TYPE");
    (this->*s_callShdSet[m_type])();
    m_flags &= ~1;
}

void DrResShdPrePass::setupShader(unsigned int fetch, unsigned int passType) {
    m_data->setDeclarationIdx(m_passTypeOfs, passType);
    m_data->setupShader(fetch);
}

void DrResShdPrePass::preshdset_Obj() {
    m_shaderSel[5] = 2;
}

void DrResShdPrePass::preshdset_ObjT() {
    m_shaderSel[5] = 2;
    m_shaderSel[8] = 1;
    m_shaderSel[0] = 0;
}

void DrResShdPrePass::preshdset_ObjT_Al() {
    m_shaderSel[5] = 2;
    m_shaderSel[6] = 0;
    m_shaderSel[9] = 4;
    m_shaderSel[8] = 1;
    m_shaderSel[0] = 0;
    m_shaderSel[1] = 1;
}

void DrResShdPrePass::preshdset_Mot() {
    m_shaderSel[6] = 0;
}

void DrResShdPrePass::preshdset_MotT() {
    m_shaderSel[6] = 0;
    m_shaderSel[8] = 1;
    m_shaderSel[0] = 0;
}

void DrResShdPrePass::preshdset_MotT_Al() {
    m_shaderSel[5] = 2;
    m_shaderSel[6] = 0;
    m_shaderSel[9] = 4;
    m_shaderSel[8] = 1;
    m_shaderSel[0] = 0;
    m_shaderSel[1] = 1;
}

void DrResShdPrePass::preshdset_Inst() {
    m_shaderSel[6] = 0;
}

void DrResShdPrePass::preshdset_InstT() {
    m_shaderSel[6] = 0;
    m_shaderSel[8] = 1;
    m_shaderSel[0] = 0;
}

void DrResShdPrePass::preshdset_Obj_Al() {
    m_shaderSel[5] = 2;
    m_shaderSel[6] = 0;
    m_shaderSel[9] = 4;
    m_shaderSel[8] = 1;
    m_shaderSel[1] = 1;
}

void DrResShdPrePass::preshdset_ObjT_Al_Fs() {
    m_shaderSel[5] = 2;
    m_shaderSel[6] = 0;
    m_shaderSel[9] = 4;
    m_shaderSel[8] = 1;
    // The original stores entries 0 and 1 as one 64-bit write: it copies them from a two-entry table (form
    // inferred from the code; the table's name is not the original's).
    const int texAlphaSel[2] = {0, 1};
    for (int i = 0; i < 2; i++) {
        m_shaderSel[i] = texAlphaSel[i];
    }
    m_shaderSel[2] = 5;
}

void DrResShdPrePass::preshdset_Mot_Al() {
    m_shaderSel[5] = 2;
    m_shaderSel[6] = 0;
    m_shaderSel[9] = 4;
    m_shaderSel[8] = 1;
    m_shaderSel[1] = 1;
}

void DrResShdPrePass::preshdset_MotT_Al_Fs() {
    m_shaderSel[5] = 2;
    m_shaderSel[6] = 0;
    m_shaderSel[9] = 4;
    m_shaderSel[8] = 1;
    // The original stores entries 0 and 1 as one 64-bit write: it copies them from a two-entry table (form
    // inferred from the code; the table's name is not the original's).
    const int texAlphaSel[2] = {0, 1};
    for (int i = 0; i < 2; i++) {
        m_shaderSel[i] = texAlphaSel[i];
    }
    m_shaderSel[2] = 5;
}

void DrResShdPrePass::preshdset_Inst_Al() {
    m_shaderSel[6] = 0;
    m_shaderSel[9] = 4;
    m_shaderSel[8] = 1;
    m_shaderSel[1] = 1;
}

void DrResShdPrePass::preshdset_InstT_Al() {
    m_shaderSel[6] = 0;
    m_shaderSel[9] = 4;
    m_shaderSel[8] = 1;
    m_shaderSel[0] = 0;
    m_shaderSel[1] = 1;
}

void DrResShdPrePass::preshdset_Inst_Bill_Al() {
    m_shaderSel[5] = 3;
    m_shaderSel[6] = 0;
    m_shaderSel[9] = 4;
    m_shaderSel[8] = 1;
    m_shaderSel[1] = 1;
}

void DrResShdPrePass::preshdset_InstT_Bill_Al() {
    m_shaderSel[5] = 3;
    m_shaderSel[6] = 0;
    m_shaderSel[9] = 4;
    m_shaderSel[8] = 1;
    m_shaderSel[0] = 0;
    m_shaderSel[1] = 1;
}

void DrResShdPrePass::preshdset_Fw() {
    m_shaderSel[5] = 2;
    m_shaderSel[10] = 3;
    m_shaderSel[3] = 3;
    m_shaderSel[4] = 4;
}

void DrResShdPrePass::preshdset_FwT() {
    m_shaderSel[5] = 2;
    m_shaderSel[8] = 1;
    m_shaderSel[0] = 0;
    m_shaderSel[10] = 3;
    m_shaderSel[3] = 3;
    m_shaderSel[4] = 4;
}

void DrResShdPrePass::preshdset_FwT_Al() {
    m_shaderSel[5] = 2;
    m_shaderSel[6] = 0;
    m_shaderSel[9] = 4;
    m_shaderSel[8] = 1;
    m_shaderSel[10] = 3;
    // The original stores entries 0 and 1 as one 64-bit write: it copies them from a two-entry table (form
    // inferred from the code; the table's name is not the original's).
    const int texAlphaSel[2] = {0, 1};
    for (int i = 0; i < 2; i++) {
        m_shaderSel[i] = texAlphaSel[i];
    }
    m_shaderSel[3] = 3;
    m_shaderSel[4] = 4;
}

void DrResShdPrePass::preshdset_Fw_Al() {
    m_shaderSel[5] = 2;
    m_shaderSel[6] = 0;
    m_shaderSel[9] = 4;
    m_shaderSel[8] = 1;
    m_shaderSel[10] = 3;
    m_shaderSel[1] = 1;
    m_shaderSel[3] = 3;
    m_shaderSel[4] = 4;
}

void DrResShdPrePass::preshdset_FwT_Al_Fs() {
    m_shaderSel[5] = 2;
    m_shaderSel[6] = 0;
    m_shaderSel[9] = 4;
    m_shaderSel[8] = 1;
    m_shaderSel[10] = 3;
    // The original stores entries 0 and 1 as one 64-bit write: it copies them from a two-entry table (form
    // inferred from the code; the table's name is not the original's).
    const int texAlphaSel[2] = {0, 1};
    for (int i = 0; i < 2; i++) {
        m_shaderSel[i] = texAlphaSel[i];
    }
    m_shaderSel[2] = 5;
    m_shaderSel[3] = 3;
    m_shaderSel[4] = 4;
}

void (DrResShdPrePass::*DrResShdPrePass::s_callShdSet[42])() = {
    &DrResShdPrePass::preshdset_Obj,
    &DrResShdPrePass::preshdset_ObjT,
    &DrResShdPrePass::preshdset_ObjT,
    &DrResShdPrePass::preshdset_ObjT_Al,
    &DrResShdPrePass::preshdset_ObjT_Al,
    &DrResShdPrePass::preshdset_Mot,
    &DrResShdPrePass::preshdset_MotT,
    &DrResShdPrePass::preshdset_MotT,
    &DrResShdPrePass::preshdset_MotT_Al,
    &DrResShdPrePass::preshdset_MotT_Al,
    &DrResShdPrePass::preshdset_Inst,
    &DrResShdPrePass::preshdset_InstT,
    &DrResShdPrePass::preshdset_InstT,
    &DrResShdPrePass::preshdset_Obj_Al,
    &DrResShdPrePass::preshdset_ObjT_Al,
    &DrResShdPrePass::preshdset_ObjT_Al,
    &DrResShdPrePass::preshdset_ObjT_Al_Fs,
    &DrResShdPrePass::preshdset_ObjT_Al_Fs,
    &DrResShdPrePass::preshdset_Mot_Al,
    &DrResShdPrePass::preshdset_MotT_Al,
    &DrResShdPrePass::preshdset_MotT_Al,
    &DrResShdPrePass::preshdset_MotT_Al_Fs,
    &DrResShdPrePass::preshdset_MotT_Al_Fs,
    &DrResShdPrePass::preshdset_Inst_Al,
    &DrResShdPrePass::preshdset_InstT_Al,
    &DrResShdPrePass::preshdset_InstT_Al,
    &DrResShdPrePass::preshdset_Inst_Bill_Al,
    &DrResShdPrePass::preshdset_InstT_Bill_Al,
    &DrResShdPrePass::preshdset_InstT_Bill_Al,
    &DrResShdPrePass::preshdset_Inst_Bill_Al,
    &DrResShdPrePass::preshdset_InstT_Bill_Al,
    &DrResShdPrePass::preshdset_InstT_Bill_Al,
    &DrResShdPrePass::preshdset_Fw,
    &DrResShdPrePass::preshdset_FwT,
    &DrResShdPrePass::preshdset_FwT,
    &DrResShdPrePass::preshdset_FwT_Al,
    &DrResShdPrePass::preshdset_FwT_Al,
    &DrResShdPrePass::preshdset_Fw_Al,
    &DrResShdPrePass::preshdset_FwT_Al,
    &DrResShdPrePass::preshdset_FwT_Al,
    &DrResShdPrePass::preshdset_FwT_Al_Fs,
    &DrResShdPrePass::preshdset_FwT_Al_Fs,
};

void DrResFetch::setupTexture2D() {
    grlib::CGLibVtxAttr attrs[2];
    attrs[0].format = 34;
    attrs[0].location = 0;
    attrs[0].offset = 0;
    attrs[0].stream = 0;
    attrs[1].format = 22;
    attrs[1].location = 1;
    attrs[1].offset = 12;
    attrs[1].stream = 0;
    createFetchObj(attrs, 2);
}

void DrResFetch::setupPositionOnly() {
    grlib::CGLibVtxAttr attrs[1];
    attrs[0].format = 34;
    attrs[0].location = 0;
    attrs[0].offset = 0;
    attrs[0].stream = 0;
    createFetchObj(attrs, 1);
}

void DrResFetch::setupSkinWeightCalc() {
    grlib::CGLibVtxAttr attrs[2];
    attrs[0].format = 34;
    attrs[0].location = 0;
    attrs[0].offset = 0;
    attrs[0].stream = 0;
    attrs[1].format = 39;
    attrs[1].location = 1;
    attrs[1].offset = 12;
    attrs[1].stream = 0;
    createFetchObj(attrs, 2);
}

void DrResFetch::setupZBuffObj() {
    grlib::CGLibVtxAttr attrs[1];
    attrs[0].format = 34;
    attrs[0].location = 0;
    attrs[0].offset = 0;
    attrs[0].stream = 0;
    createFetchObj(attrs, 1);
}

void DrResFetch::setupZBuffObjTex() {
    grlib::CGLibVtxAttr attrs[2];
    attrs[0].format = 34;
    attrs[0].location = 0;
    attrs[0].offset = 0;
    attrs[0].stream = 0;
    attrs[1].format = 22;
    attrs[1].location = 1;
    attrs[1].offset = 12;
    attrs[1].stream = 0;
    createFetchObj(attrs, 2);
}

void DrResFetch::setupZBuffMot() {
    grlib::CGLibVtxAttr attrs[2];
    attrs[0].format = 34;
    attrs[0].location = 0;
    attrs[0].offset = 0;
    attrs[0].stream = 0;
    attrs[1].format = 20;
    attrs[1].location = 1;
    attrs[1].offset = 12;
    attrs[1].stream = 0;
    createFetchObj(attrs, 2);
}

void DrResFetch::setupZBuffMotTex() {
    grlib::CGLibVtxAttr attrs[3];
    attrs[0].format = 34;
    attrs[0].location = 0;
    attrs[0].offset = 0;
    attrs[0].stream = 0;
    attrs[1].format = 20;
    attrs[1].location = 1;
    attrs[1].offset = 12;
    attrs[1].stream = 0;
    attrs[2].format = 22;
    attrs[2].location = 2;
    attrs[2].offset = 16;
    attrs[2].stream = 0;
    createFetchObj(attrs, 3);
}

void DrResFetch::setupZBuffInst() {
    grlib::CGLibVtxAttr attrs[4];
    attrs[0].format = 34;
    attrs[0].location = 0;
    attrs[0].offset = 0;
    attrs[0].stream = 0;
    attrs[1].format = 46;
    attrs[1].location = 1;
    attrs[1].offset = 0;
    attrs[1].stream = 1;
    attrs[2].format = 46;
    attrs[2].location = 2;
    attrs[2].offset = 16;
    attrs[2].stream = 1;
    attrs[3].format = 46;
    attrs[3].location = 3;
    attrs[3].offset = 32;
    attrs[3].stream = 1;
    createFetchObj(attrs, 4);
}

void DrResFetch::setupZBuffInstTex() {
    grlib::CGLibVtxAttr attrs[5];
    attrs[0].format = 34;
    attrs[0].location = 0;
    attrs[0].offset = 0;
    attrs[0].stream = 0;
    attrs[1].format = 22;
    attrs[1].location = 1;
    attrs[1].offset = 12;
    attrs[1].stream = 0;
    attrs[2].format = 46;
    attrs[2].location = 2;
    attrs[2].offset = 0;
    attrs[2].stream = 1;
    attrs[3].format = 46;
    attrs[3].location = 3;
    attrs[3].offset = 16;
    attrs[3].stream = 1;
    attrs[4].format = 46;
    attrs[4].location = 4;
    attrs[4].offset = 32;
    attrs[4].stream = 1;
    createFetchObj(attrs, 5);
}

void DrResFetch::setupZBuffObjAL() {
    grlib::CGLibVtxAttr attrs[2];
    attrs[0].format = 34;
    attrs[0].location = 0;
    attrs[0].offset = 0;
    attrs[0].stream = 0;
    attrs[1].format = 10;
    attrs[1].location = 1;
    attrs[1].offset = 0;
    attrs[1].stream = 1;
    createFetchObj(attrs, 2);
}

void DrResFetch::setupZBuffObjTexAL() {
    grlib::CGLibVtxAttr attrs[3];
    attrs[0].format = 34;
    attrs[0].location = 0;
    attrs[0].offset = 0;
    attrs[0].stream = 0;
    attrs[1].format = 22;
    attrs[1].location = 1;
    attrs[1].offset = 12;
    attrs[1].stream = 0;
    attrs[2].format = 10;
    attrs[2].location = 2;
    attrs[2].offset = 0;
    attrs[2].stream = 1;
    createFetchObj(attrs, 3);
}

void DrResFetch::setupZBuffMotAL() {
    grlib::CGLibVtxAttr attrs[3];
    attrs[0].format = 34;
    attrs[0].location = 0;
    attrs[0].offset = 0;
    attrs[0].stream = 0;
    attrs[1].format = 20;
    attrs[1].location = 1;
    attrs[1].offset = 12;
    attrs[1].stream = 0;
    attrs[2].format = 10;
    attrs[2].location = 2;
    attrs[2].offset = 0;
    attrs[2].stream = 1;
    createFetchObj(attrs, 3);
}

void DrResFetch::setupZBuffMotTexAL() {
    grlib::CGLibVtxAttr attrs[4];
    attrs[0].format = 34;
    attrs[0].location = 0;
    attrs[0].offset = 0;
    attrs[0].stream = 0;
    attrs[1].format = 20;
    attrs[1].location = 1;
    attrs[1].offset = 12;
    attrs[1].stream = 0;
    attrs[2].format = 22;
    attrs[2].location = 2;
    attrs[2].offset = 16;
    attrs[2].stream = 0;
    attrs[3].format = 10;
    attrs[3].location = 3;
    attrs[3].offset = 0;
    attrs[3].stream = 1;
    createFetchObj(attrs, 4);
}

void DrResFetch::setupShadowObj() {
    grlib::CGLibVtxAttr attrs[1];
    attrs[0].format = 34;
    attrs[0].location = 0;
    attrs[0].offset = 0;
    attrs[0].stream = 0;
    createFetchObj(attrs, 1);
}

void DrResFetch::setupShadowObjTex() {
    grlib::CGLibVtxAttr attrs[2];
    attrs[0].format = 34;
    attrs[0].location = 0;
    attrs[0].offset = 0;
    attrs[0].stream = 0;
    attrs[1].format = 22;
    attrs[1].location = 1;
    attrs[1].offset = 12;
    attrs[1].stream = 0;
    createFetchObj(attrs, 2);
}

void DrResFetch::setupShadowMot() {
    grlib::CGLibVtxAttr attrs[2];
    attrs[0].format = 34;
    attrs[0].location = 0;
    attrs[0].offset = 0;
    attrs[0].stream = 0;
    attrs[1].format = 20;
    attrs[1].location = 1;
    attrs[1].offset = 12;
    attrs[1].stream = 0;
    createFetchObj(attrs, 2);
}

void DrResFetch::setupShadowMotTex() {
    grlib::CGLibVtxAttr attrs[3];
    attrs[0].format = 34;
    attrs[0].location = 0;
    attrs[0].offset = 0;
    attrs[0].stream = 0;
    attrs[1].format = 20;
    attrs[1].location = 1;
    attrs[1].offset = 12;
    attrs[1].stream = 0;
    attrs[2].format = 22;
    attrs[2].location = 2;
    attrs[2].offset = 16;
    attrs[2].stream = 0;
    createFetchObj(attrs, 3);
}

void DrResFetch::setupShadowMotInst() {
    grlib::CGLibVtxAttr attrs[5];
    attrs[0].format = 34;
    attrs[0].location = 0;
    attrs[0].offset = 0;
    attrs[0].stream = 0;
    attrs[1].format = 20;
    attrs[1].location = 1;
    attrs[1].offset = 12;
    attrs[1].stream = 0;
    attrs[2].format = 46;
    attrs[2].location = 2;
    attrs[2].offset = 0;
    attrs[2].stream = 1;
    attrs[3].format = 46;
    attrs[3].location = 3;
    attrs[3].offset = 16;
    attrs[3].stream = 1;
    attrs[4].format = 46;
    attrs[4].location = 4;
    attrs[4].offset = 32;
    attrs[4].stream = 1;
    createFetchObj(attrs, 5);
}

void DrResFetch::setupShadowMotInstTex() {
    grlib::CGLibVtxAttr attrs[6];
    attrs[0].format = 34;
    attrs[0].location = 0;
    attrs[0].offset = 0;
    attrs[0].stream = 0;
    attrs[1].format = 20;
    attrs[1].location = 1;
    attrs[1].offset = 12;
    attrs[1].stream = 0;
    attrs[2].format = 22;
    attrs[2].location = 2;
    attrs[2].offset = 16;
    attrs[2].stream = 0;
    attrs[3].format = 46;
    attrs[3].location = 3;
    attrs[3].offset = 0;
    attrs[3].stream = 1;
    attrs[4].format = 46;
    attrs[4].location = 4;
    attrs[4].offset = 16;
    attrs[4].stream = 1;
    attrs[5].format = 46;
    attrs[5].location = 5;
    attrs[5].offset = 32;
    attrs[5].stream = 1;
    createFetchObj(attrs, 6);
}

void DrResFetch::setupMpf_Stm_Bill() {
    grlib::CGLibVtxAttr attrs[3];
    attrs[0].format = 34;
    attrs[0].location = 0;
    attrs[0].offset = 0;
    attrs[0].stream = 0;
    attrs[1].format = 22;
    attrs[1].location = 1;
    attrs[1].offset = 0;
    attrs[1].stream = 1;
    attrs[2].format = 12;
    attrs[2].location = 2;
    attrs[2].offset = 0;
    attrs[2].stream = 2;
    createFetchObj(attrs, 3);
}

void DrResFetch::setupMpf_Stm_Bill_Wind() {
    grlib::CGLibVtxAttr attrs[5];
    attrs[0].format = 34;
    attrs[0].location = 0;
    attrs[0].offset = 0;
    attrs[0].stream = 0;
    attrs[1].format = 34;
    attrs[1].location = 1;
    attrs[1].offset = 20;
    attrs[1].stream = 0;
    attrs[2].format = 22;
    attrs[2].location = 2;
    attrs[2].offset = 0;
    attrs[2].stream = 1;
    attrs[3].format = 12;
    attrs[3].location = 3;
    attrs[3].offset = 8;
    attrs[3].stream = 1;
    attrs[4].format = 12;
    attrs[4].location = 4;
    attrs[4].offset = 0;
    attrs[4].stream = 2;
    createFetchObj(attrs, 5);
}

void DrResFetch::setupMpf_Stm_Mdl_Wind() {
    grlib::CGLibVtxAttr attrs[4];
    attrs[0].format = 34;
    attrs[0].location = 0;
    attrs[0].offset = 0;
    attrs[0].stream = 0;
    attrs[1].format = 34;
    attrs[1].location = 1;
    attrs[1].offset = 36;
    attrs[1].stream = 0;
    attrs[2].format = 12;
    attrs[2].location = 2;
    attrs[2].offset = 0;
    attrs[2].stream = 1;
    attrs[3].format = 12;
    attrs[3].location = 3;
    attrs[3].offset = 0;
    attrs[3].stream = 2;
    createFetchObj(attrs, 4);
}

void DrResFetch::setupMpf_Stm_Mdl_Wind_NoNom() {
    grlib::CGLibVtxAttr attrs[4];
    attrs[0].format = 34;
    attrs[0].location = 0;
    attrs[0].offset = 0;
    attrs[0].stream = 0;
    attrs[1].format = 34;
    attrs[1].location = 1;
    attrs[1].offset = 24;
    attrs[1].stream = 0;
    attrs[2].format = 12;
    attrs[2].location = 2;
    attrs[2].offset = 0;
    attrs[2].stream = 1;
    attrs[3].format = 12;
    attrs[3].location = 3;
    attrs[3].offset = 0;
    attrs[3].stream = 2;
    createFetchObj(attrs, 4);
}

void DrResFetch::setupMpf_Stm_Mdl_NormalMap_Wind() {
    grlib::CGLibVtxAttr attrs[4];
    attrs[0].format = 34;
    attrs[0].location = 0;
    attrs[0].offset = 0;
    attrs[0].stream = 0;
    attrs[1].format = 34;
    attrs[1].location = 1;
    attrs[1].offset = 44;
    attrs[1].stream = 0;
    attrs[2].format = 12;
    attrs[2].location = 2;
    attrs[2].offset = 0;
    attrs[2].stream = 1;
    attrs[3].format = 12;
    attrs[3].location = 3;
    attrs[3].offset = 0;
    attrs[3].stream = 2;
    createFetchObj(attrs, 4);
}

void DrResFetch::setupMpf_Stm_Mdl_NormalMap_Wind_VNom() {
    grlib::CGLibVtxAttr attrs[6];
    attrs[0].format = 34;
    attrs[0].location = 0;
    attrs[0].offset = 0;
    attrs[0].stream = 0;
    attrs[1].format = 34;
    attrs[1].location = 1;
    attrs[1].offset = 20;
    attrs[1].stream = 0;
    attrs[2].format = 43;
    attrs[2].location = 2;
    attrs[2].offset = 32;
    attrs[2].stream = 0;
    attrs[3].format = 34;
    attrs[3].location = 3;
    attrs[3].offset = 44;
    attrs[3].stream = 0;
    attrs[4].format = 12;
    attrs[4].location = 4;
    attrs[4].offset = 0;
    attrs[4].stream = 1;
    attrs[5].format = 12;
    attrs[5].location = 5;
    attrs[5].offset = 0;
    attrs[5].stream = 2;
    createFetchObj(attrs, 6);
}

void DrResFetch::setupMpf_Pre_Bill() {
    grlib::CGLibVtxAttr attrs[2];
    attrs[0].format = 34;
    attrs[0].location = 0;
    attrs[0].offset = 0;
    attrs[0].stream = 1;
    attrs[1].format = 34;
    attrs[1].location = 1;
    attrs[1].offset = 0;
    attrs[1].stream = 2;
    createFetchObj(attrs, 2);
}

void DrResFetch::setupMpf_Pre_Bill_Nuki() {
    grlib::CGLibVtxAttr attrs[3];
    attrs[0].format = 22;
    attrs[0].location = 0;
    attrs[0].offset = 12;
    attrs[0].stream = 0;
    attrs[1].format = 34;
    attrs[1].location = 1;
    attrs[1].offset = 0;
    attrs[1].stream = 1;
    attrs[2].format = 34;
    attrs[2].location = 2;
    attrs[2].offset = 0;
    attrs[2].stream = 2;
    createFetchObj(attrs, 3);
}

void DrResFetch::setupMpf_Pre_Bill_Nuki_Layer() {
    grlib::CGLibVtxAttr attrs[4];
    attrs[0].format = 22;
    attrs[0].location = 0;
    attrs[0].offset = 12;
    attrs[0].stream = 0;
    attrs[1].format = 34;
    attrs[1].location = 1;
    attrs[1].offset = 0;
    attrs[1].stream = 1;
    attrs[2].format = 34;
    attrs[2].location = 2;
    attrs[2].offset = 0;
    attrs[2].stream = 2;
    attrs[3].format = 17;
    attrs[3].location = 3;
    attrs[3].offset = 16;
    attrs[3].stream = 2;
    createFetchObj(attrs, 4);
}

void DrResFetch::setupMpf_Pre_Mdl() {
    grlib::CGLibVtxAttr attrs[4];
    attrs[0].format = 34;
    attrs[0].location = 0;
    attrs[0].offset = 0;
    attrs[0].stream = 1;
    attrs[1].format = 46;
    attrs[1].location = 1;
    attrs[1].offset = 0;
    attrs[1].stream = 2;
    attrs[2].format = 46;
    attrs[2].location = 2;
    attrs[2].offset = 16;
    attrs[2].stream = 2;
    attrs[3].format = 46;
    attrs[3].location = 3;
    attrs[3].offset = 32;
    attrs[3].stream = 2;
    createFetchObj(attrs, 4);
}

void DrResFetch::setupMpf_Pre_Mdl_Nuki() {
    grlib::CGLibVtxAttr attrs[5];
    attrs[0].format = 22;
    attrs[0].location = 0;
    attrs[0].offset = 12;
    attrs[0].stream = 0;
    attrs[1].format = 34;
    attrs[1].location = 1;
    attrs[1].offset = 0;
    attrs[1].stream = 1;
    attrs[2].format = 46;
    attrs[2].location = 2;
    attrs[2].offset = 0;
    attrs[2].stream = 2;
    attrs[3].format = 46;
    attrs[3].location = 3;
    attrs[3].offset = 16;
    attrs[3].stream = 2;
    attrs[4].format = 46;
    attrs[4].location = 4;
    attrs[4].offset = 32;
    attrs[4].stream = 2;
    createFetchObj(attrs, 5);
}

void DrResFetch::setupMpf_Pre_Mdl_Nuki_Layer() {
    grlib::CGLibVtxAttr attrs[6];
    attrs[0].format = 22;
    attrs[0].location = 0;
    attrs[0].offset = 12;
    attrs[0].stream = 0;
    attrs[1].format = 34;
    attrs[1].location = 1;
    attrs[1].offset = 0;
    attrs[1].stream = 1;
    attrs[2].format = 46;
    attrs[2].location = 2;
    attrs[2].offset = 0;
    attrs[2].stream = 2;
    attrs[3].format = 46;
    attrs[3].location = 3;
    attrs[3].offset = 16;
    attrs[3].stream = 2;
    attrs[4].format = 46;
    attrs[4].location = 4;
    attrs[4].offset = 32;
    attrs[4].stream = 2;
    attrs[5].format = 17;
    attrs[5].location = 5;
    attrs[5].offset = 52;
    attrs[5].stream = 2;
    createFetchObj(attrs, 6);
}

void DrResFetch::setupMpf_Pre_Mdl_Def() {
    grlib::CGLibVtxAttr attrs[4];
    attrs[0].format = 34;
    attrs[0].location = 0;
    attrs[0].offset = 0;
    attrs[0].stream = 0;
    attrs[1].format = 46;
    attrs[1].location = 1;
    attrs[1].offset = 0;
    attrs[1].stream = 1;
    attrs[2].format = 46;
    attrs[2].location = 2;
    attrs[2].offset = 16;
    attrs[2].stream = 1;
    attrs[3].format = 46;
    attrs[3].location = 3;
    attrs[3].offset = 32;
    attrs[3].stream = 1;
    createFetchObj(attrs, 4);
}

void DrResFetch::setupMpf_Pre_Mdl_Def_Nuki() {
    grlib::CGLibVtxAttr attrs[5];
    attrs[0].format = 34;
    attrs[0].location = 0;
    attrs[0].offset = 0;
    attrs[0].stream = 0;
    attrs[1].format = 22;
    attrs[1].location = 1;
    attrs[1].offset = 12;
    attrs[1].stream = 0;
    attrs[2].format = 46;
    attrs[2].location = 2;
    attrs[2].offset = 0;
    attrs[2].stream = 1;
    attrs[3].format = 46;
    attrs[3].location = 3;
    attrs[3].offset = 16;
    attrs[3].stream = 1;
    attrs[4].format = 46;
    attrs[4].location = 4;
    attrs[4].offset = 32;
    attrs[4].stream = 1;
    createFetchObj(attrs, 5);
}

void DrResFetch::setupMpf_Pre_Mdl_Def_Nuki_Layer() {
    grlib::CGLibVtxAttr attrs[6];
    attrs[0].format = 22;
    attrs[0].location = 0;
    attrs[0].offset = 12;
    attrs[0].stream = 0;
    attrs[1].format = 34;
    attrs[1].location = 1;
    attrs[1].offset = 0;
    attrs[1].stream = 0;
    attrs[2].format = 46;
    attrs[2].location = 2;
    attrs[2].offset = 0;
    attrs[2].stream = 1;
    attrs[3].format = 46;
    attrs[3].location = 3;
    attrs[3].offset = 16;
    attrs[3].stream = 1;
    attrs[4].format = 46;
    attrs[4].location = 4;
    attrs[4].offset = 32;
    attrs[4].stream = 1;
    attrs[5].format = 17;
    attrs[5].location = 5;
    attrs[5].offset = 52;
    attrs[5].stream = 1;
    createFetchObj(attrs, 6);
}

void DrResFetch::setupMpf_Pre_Dithe_Bill() {
    grlib::CGLibVtxAttr attrs[3];
    attrs[0].format = 34;
    attrs[0].location = 0;
    attrs[0].offset = 0;
    attrs[0].stream = 1;
    attrs[1].format = 34;
    attrs[1].location = 1;
    attrs[1].offset = 0;
    attrs[1].stream = 2;
    attrs[2].format = 37;
    attrs[2].location = 2;
    attrs[2].offset = 12;
    attrs[2].stream = 2;
    createFetchObj(attrs, 3);
}

void DrResFetch::setupMpf_Pre_Dithe_Bill_Nuki() {
    grlib::CGLibVtxAttr attrs[4];
    attrs[0].format = 22;
    attrs[0].location = 0;
    attrs[0].offset = 12;
    attrs[0].stream = 0;
    attrs[1].format = 34;
    attrs[1].location = 1;
    attrs[1].offset = 0;
    attrs[1].stream = 1;
    attrs[2].format = 34;
    attrs[2].location = 2;
    attrs[2].offset = 0;
    attrs[2].stream = 2;
    attrs[3].format = 37;
    attrs[3].location = 3;
    attrs[3].offset = 12;
    attrs[3].stream = 2;
    createFetchObj(attrs, 4);
}

void DrResFetch::setupMpf_Pre_Dithe_Bill_Nuki_Layer() {
    grlib::CGLibVtxAttr attrs[5];
    attrs[0].format = 22;
    attrs[0].location = 0;
    attrs[0].offset = 12;
    attrs[0].stream = 0;
    attrs[1].format = 34;
    attrs[1].location = 1;
    attrs[1].offset = 0;
    attrs[1].stream = 1;
    attrs[2].format = 34;
    attrs[2].location = 2;
    attrs[2].offset = 0;
    attrs[2].stream = 2;
    attrs[3].format = 17;
    attrs[3].location = 3;
    attrs[3].offset = 16;
    attrs[3].stream = 2;
    attrs[4].format = 37;
    attrs[4].location = 4;
    attrs[4].offset = 12;
    attrs[4].stream = 2;
    createFetchObj(attrs, 5);
}

void DrResFetch::setupMpf_Pre_Dithe_Mdl() {
    grlib::CGLibVtxAttr attrs[5];
    attrs[0].format = 34;
    attrs[0].location = 0;
    attrs[0].offset = 0;
    attrs[0].stream = 1;
    attrs[1].format = 46;
    attrs[1].location = 1;
    attrs[1].offset = 0;
    attrs[1].stream = 2;
    attrs[2].format = 46;
    attrs[2].location = 2;
    attrs[2].offset = 16;
    attrs[2].stream = 2;
    attrs[3].format = 46;
    attrs[3].location = 3;
    attrs[3].offset = 32;
    attrs[3].stream = 2;
    attrs[4].format = 37;
    attrs[4].location = 4;
    attrs[4].offset = 48;
    attrs[4].stream = 2;
    createFetchObj(attrs, 5);
}

void DrResFetch::setupMpf_Pre_Dithe_Mdl_Nuki() {
    grlib::CGLibVtxAttr attrs[6];
    attrs[0].format = 22;
    attrs[0].location = 0;
    attrs[0].offset = 12;
    attrs[0].stream = 0;
    attrs[1].format = 34;
    attrs[1].location = 1;
    attrs[1].offset = 0;
    attrs[1].stream = 1;
    attrs[2].format = 46;
    attrs[2].location = 2;
    attrs[2].offset = 0;
    attrs[2].stream = 2;
    attrs[3].format = 46;
    attrs[3].location = 3;
    attrs[3].offset = 16;
    attrs[3].stream = 2;
    attrs[4].format = 46;
    attrs[4].location = 4;
    attrs[4].offset = 32;
    attrs[4].stream = 2;
    attrs[5].format = 37;
    attrs[5].location = 5;
    attrs[5].offset = 48;
    attrs[5].stream = 2;
    createFetchObj(attrs, 6);
}

void DrResFetch::setupMpf_Pre_Dithe_Mdl_Nuki_Layer() {
    grlib::CGLibVtxAttr attrs[7];
    attrs[0].format = 22;
    attrs[0].location = 0;
    attrs[0].offset = 12;
    attrs[0].stream = 0;
    attrs[1].format = 34;
    attrs[1].location = 1;
    attrs[1].offset = 0;
    attrs[1].stream = 1;
    attrs[2].format = 46;
    attrs[2].location = 2;
    attrs[2].offset = 0;
    attrs[2].stream = 2;
    attrs[3].format = 46;
    attrs[3].location = 3;
    attrs[3].offset = 16;
    attrs[3].stream = 2;
    attrs[4].format = 46;
    attrs[4].location = 4;
    attrs[4].offset = 32;
    attrs[4].stream = 2;
    attrs[5].format = 17;
    attrs[5].location = 5;
    attrs[5].offset = 52;
    attrs[5].stream = 2;
    attrs[6].format = 37;
    attrs[6].location = 6;
    attrs[6].offset = 48;
    attrs[6].stream = 2;
    createFetchObj(attrs, 7);
}

void DrResFetch::setupMpf_Pre_Dithe_Mdl_Def() {
    grlib::CGLibVtxAttr attrs[5];
    attrs[0].format = 34;
    attrs[0].location = 0;
    attrs[0].offset = 0;
    attrs[0].stream = 0;
    attrs[1].format = 46;
    attrs[1].location = 1;
    attrs[1].offset = 0;
    attrs[1].stream = 1;
    attrs[2].format = 46;
    attrs[2].location = 2;
    attrs[2].offset = 16;
    attrs[2].stream = 1;
    attrs[3].format = 46;
    attrs[3].location = 3;
    attrs[3].offset = 32;
    attrs[3].stream = 1;
    attrs[4].format = 37;
    attrs[4].location = 4;
    attrs[4].offset = 48;
    attrs[4].stream = 1;
    createFetchObj(attrs, 5);
}

void DrResFetch::setupMpf_Pre_Dithe_Mdl_Def_Nuki() {
    grlib::CGLibVtxAttr attrs[6];
    attrs[0].format = 34;
    attrs[0].location = 0;
    attrs[0].offset = 0;
    attrs[0].stream = 0;
    attrs[1].format = 22;
    attrs[1].location = 1;
    attrs[1].offset = 12;
    attrs[1].stream = 0;
    attrs[2].format = 46;
    attrs[2].location = 2;
    attrs[2].offset = 0;
    attrs[2].stream = 1;
    attrs[3].format = 46;
    attrs[3].location = 3;
    attrs[3].offset = 16;
    attrs[3].stream = 1;
    attrs[4].format = 46;
    attrs[4].location = 4;
    attrs[4].offset = 32;
    attrs[4].stream = 1;
    attrs[5].format = 37;
    attrs[5].location = 5;
    attrs[5].offset = 48;
    attrs[5].stream = 1;
    createFetchObj(attrs, 6);
}

void DrResFetch::setupMpf_Pre_Dithe_Mdl_Def_Nuki_Layer() {
    grlib::CGLibVtxAttr attrs[7];
    attrs[0].format = 22;
    attrs[0].location = 0;
    attrs[0].offset = 12;
    attrs[0].stream = 0;
    attrs[1].format = 34;
    attrs[1].location = 1;
    attrs[1].offset = 0;
    attrs[1].stream = 0;
    attrs[2].format = 46;
    attrs[2].location = 2;
    attrs[2].offset = 0;
    attrs[2].stream = 1;
    attrs[3].format = 46;
    attrs[3].location = 3;
    attrs[3].offset = 16;
    attrs[3].stream = 1;
    attrs[4].format = 46;
    attrs[4].location = 4;
    attrs[4].offset = 32;
    attrs[4].stream = 1;
    attrs[5].format = 17;
    attrs[5].location = 5;
    attrs[5].offset = 52;
    attrs[5].stream = 1;
    attrs[6].format = 37;
    attrs[6].location = 6;
    attrs[6].offset = 48;
    attrs[6].stream = 1;
    createFetchObj(attrs, 7);
}

void DrResFetch::setupMpf_Drw_Bill() {
    grlib::CGLibVtxAttr attrs[5];
    attrs[0].format = 22;
    attrs[0].location = 0;
    attrs[0].offset = 12;
    attrs[0].stream = 0;
    attrs[1].format = 34;
    attrs[1].location = 1;
    attrs[1].offset = 0;
    attrs[1].stream = 1;
    attrs[2].format = 34;
    attrs[2].location = 2;
    attrs[2].offset = 12;
    attrs[2].stream = 1;
    attrs[3].format = 34;
    attrs[3].location = 3;
    attrs[3].offset = 0;
    attrs[3].stream = 2;
    attrs[4].format = 37;
    attrs[4].location = 4;
    attrs[4].offset = 12;
    attrs[4].stream = 2;
    createFetchObj(attrs, 5);
}

void DrResFetch::setupMpf_Drw_Bill_Layer() {
    grlib::CGLibVtxAttr attrs[7];
    attrs[0].format = 22;
    attrs[0].location = 0;
    attrs[0].offset = 12;
    attrs[0].stream = 0;
    attrs[1].format = 34;
    attrs[1].location = 1;
    attrs[1].offset = 0;
    attrs[1].stream = 1;
    attrs[2].format = 34;
    attrs[2].location = 2;
    attrs[2].offset = 12;
    attrs[2].stream = 1;
    attrs[3].format = 34;
    attrs[3].location = 3;
    attrs[3].offset = 0;
    attrs[3].stream = 2;
    attrs[4].format = 37;
    attrs[4].location = 4;
    attrs[4].offset = 12;
    attrs[4].stream = 2;
    attrs[5].format = 17;
    attrs[5].location = 5;
    attrs[5].offset = 16;
    attrs[5].stream = 2;
    attrs[6].format = 38;
    attrs[6].location = 6;
    attrs[6].offset = 20;
    attrs[6].stream = 2;
    createFetchObj(attrs, 7);
}

void DrResFetch::setupMpf_Drw_Mdl() {
    grlib::CGLibVtxAttr attrs[9];
    attrs[0].format = 22;
    attrs[0].location = 0;
    attrs[0].offset = 12;
    attrs[0].stream = 0;
    attrs[1].format = 34;
    attrs[1].location = 1;
    attrs[1].offset = 20;
    attrs[1].stream = 0;
    attrs[2].format = 37;
    attrs[2].location = 2;
    attrs[2].offset = 32;
    attrs[2].stream = 0;
    attrs[3].format = 34;
    attrs[3].location = 3;
    attrs[3].offset = 0;
    attrs[3].stream = 1;
    attrs[4].format = 34;
    attrs[4].location = 4;
    attrs[4].offset = 12;
    attrs[4].stream = 1;
    attrs[5].format = 46;
    attrs[5].location = 5;
    attrs[5].offset = 0;
    attrs[5].stream = 2;
    attrs[6].format = 46;
    attrs[6].location = 6;
    attrs[6].offset = 16;
    attrs[6].stream = 2;
    attrs[7].format = 46;
    attrs[7].location = 7;
    attrs[7].offset = 32;
    attrs[7].stream = 2;
    attrs[8].format = 37;
    attrs[8].location = 8;
    attrs[8].offset = 48;
    attrs[8].stream = 2;
    createFetchObj(attrs, 9);
}

void DrResFetch::setupMpf_Drw_Mdl_Layer() {
    grlib::CGLibVtxAttr attrs[10];
    attrs[0].format = 22;
    attrs[0].location = 0;
    attrs[0].offset = 12;
    attrs[0].stream = 0;
    attrs[1].format = 34;
    attrs[1].location = 1;
    attrs[1].offset = 20;
    attrs[1].stream = 0;
    attrs[2].format = 37;
    attrs[2].location = 2;
    attrs[2].offset = 32;
    attrs[2].stream = 0;
    attrs[3].format = 34;
    attrs[3].location = 3;
    attrs[3].offset = 0;
    attrs[3].stream = 1;
    attrs[4].format = 34;
    attrs[4].location = 4;
    attrs[4].offset = 12;
    attrs[4].stream = 1;
    attrs[5].format = 46;
    attrs[5].location = 5;
    attrs[5].offset = 0;
    attrs[5].stream = 2;
    attrs[6].format = 46;
    attrs[6].location = 6;
    attrs[6].offset = 16;
    attrs[6].stream = 2;
    attrs[7].format = 46;
    attrs[7].location = 7;
    attrs[7].offset = 32;
    attrs[7].stream = 2;
    attrs[8].format = 37;
    attrs[8].location = 8;
    attrs[8].offset = 48;
    attrs[8].stream = 2;
    attrs[9].format = 17;
    attrs[9].location = 9;
    attrs[9].offset = 52;
    attrs[9].stream = 2;
    createFetchObj(attrs, 10);
}

void DrResFetch::setupMpf_Drw_Mdl_NoNom() {
    grlib::CGLibVtxAttr attrs[8];
    attrs[0].format = 22;
    attrs[0].location = 0;
    attrs[0].offset = 12;
    attrs[0].stream = 0;
    attrs[1].format = 37;
    attrs[1].location = 1;
    attrs[1].offset = 20;
    attrs[1].stream = 0;
    attrs[2].format = 34;
    attrs[2].location = 2;
    attrs[2].offset = 0;
    attrs[2].stream = 1;
    attrs[3].format = 34;
    attrs[3].location = 3;
    attrs[3].offset = 12;
    attrs[3].stream = 1;
    attrs[4].format = 46;
    attrs[4].location = 4;
    attrs[4].offset = 0;
    attrs[4].stream = 2;
    attrs[5].format = 46;
    attrs[5].location = 5;
    attrs[5].offset = 16;
    attrs[5].stream = 2;
    attrs[6].format = 46;
    attrs[6].location = 6;
    attrs[6].offset = 32;
    attrs[6].stream = 2;
    attrs[7].format = 37;
    attrs[7].location = 7;
    attrs[7].offset = 48;
    attrs[7].stream = 2;
    createFetchObj(attrs, 8);
}

void DrResFetch::setupMpf_Drw_Mdl_NoNom_Layer() {
    grlib::CGLibVtxAttr attrs[9];
    attrs[0].format = 22;
    attrs[0].location = 0;
    attrs[0].offset = 12;
    attrs[0].stream = 0;
    attrs[1].format = 37;
    attrs[1].location = 1;
    attrs[1].offset = 20;
    attrs[1].stream = 0;
    attrs[2].format = 34;
    attrs[2].location = 2;
    attrs[2].offset = 0;
    attrs[2].stream = 1;
    attrs[3].format = 34;
    attrs[3].location = 3;
    attrs[3].offset = 12;
    attrs[3].stream = 1;
    attrs[4].format = 46;
    attrs[4].location = 4;
    attrs[4].offset = 0;
    attrs[4].stream = 2;
    attrs[5].format = 46;
    attrs[5].location = 5;
    attrs[5].offset = 16;
    attrs[5].stream = 2;
    attrs[6].format = 46;
    attrs[6].location = 6;
    attrs[6].offset = 32;
    attrs[6].stream = 2;
    attrs[7].format = 37;
    attrs[7].location = 7;
    attrs[7].offset = 48;
    attrs[7].stream = 2;
    attrs[8].format = 17;
    attrs[8].location = 8;
    attrs[8].offset = 52;
    attrs[8].stream = 2;
    createFetchObj(attrs, 9);
}

void DrResFetch::setupMpf_Drw_Mdl_Def() {
    grlib::CGLibVtxAttr attrs[8];
    attrs[0].format = 34;
    attrs[0].location = 0;
    attrs[0].offset = 0;
    attrs[0].stream = 0;
    attrs[1].format = 22;
    attrs[1].location = 1;
    attrs[1].offset = 12;
    attrs[1].stream = 0;
    attrs[2].format = 34;
    attrs[2].location = 2;
    attrs[2].offset = 20;
    attrs[2].stream = 0;
    attrs[3].format = 37;
    attrs[3].location = 3;
    attrs[3].offset = 32;
    attrs[3].stream = 0;
    attrs[4].format = 46;
    attrs[4].location = 4;
    attrs[4].offset = 0;
    attrs[4].stream = 1;
    attrs[5].format = 46;
    attrs[5].location = 5;
    attrs[5].offset = 16;
    attrs[5].stream = 1;
    attrs[6].format = 46;
    attrs[6].location = 6;
    attrs[6].offset = 32;
    attrs[6].stream = 1;
    attrs[7].format = 37;
    attrs[7].location = 7;
    attrs[7].offset = 48;
    attrs[7].stream = 1;
    createFetchObj(attrs, 8);
}

void DrResFetch::setupMpf_Drw_Mdl_Def_Layer() {
    grlib::CGLibVtxAttr attrs[9];
    attrs[0].format = 34;
    attrs[0].location = 0;
    attrs[0].offset = 0;
    attrs[0].stream = 0;
    attrs[1].format = 22;
    attrs[1].location = 1;
    attrs[1].offset = 12;
    attrs[1].stream = 0;
    attrs[2].format = 34;
    attrs[2].location = 2;
    attrs[2].offset = 20;
    attrs[2].stream = 0;
    attrs[3].format = 37;
    attrs[3].location = 3;
    attrs[3].offset = 32;
    attrs[3].stream = 0;
    attrs[4].format = 46;
    attrs[4].location = 4;
    attrs[4].offset = 0;
    attrs[4].stream = 1;
    attrs[5].format = 46;
    attrs[5].location = 5;
    attrs[5].offset = 16;
    attrs[5].stream = 1;
    attrs[6].format = 46;
    attrs[6].location = 6;
    attrs[6].offset = 32;
    attrs[6].stream = 1;
    attrs[7].format = 37;
    attrs[7].location = 7;
    attrs[7].offset = 48;
    attrs[7].stream = 1;
    attrs[8].format = 17;
    attrs[8].location = 8;
    attrs[8].offset = 52;
    attrs[8].stream = 1;
    createFetchObj(attrs, 9);
}

void DrResFetch::setupMpf_Drw_Mdl_Def_NoNom() {
    grlib::CGLibVtxAttr attrs[7];
    attrs[0].format = 34;
    attrs[0].location = 0;
    attrs[0].offset = 0;
    attrs[0].stream = 0;
    attrs[1].format = 22;
    attrs[1].location = 1;
    attrs[1].offset = 12;
    attrs[1].stream = 0;
    attrs[2].format = 37;
    attrs[2].location = 2;
    attrs[2].offset = 20;
    attrs[2].stream = 0;
    attrs[3].format = 46;
    attrs[3].location = 3;
    attrs[3].offset = 0;
    attrs[3].stream = 1;
    attrs[4].format = 46;
    attrs[4].location = 4;
    attrs[4].offset = 16;
    attrs[4].stream = 1;
    attrs[5].format = 46;
    attrs[5].location = 5;
    attrs[5].offset = 32;
    attrs[5].stream = 1;
    attrs[6].format = 37;
    attrs[6].location = 6;
    attrs[6].offset = 48;
    attrs[6].stream = 1;
    createFetchObj(attrs, 7);
}

void DrResFetch::setupMpf_Drw_Mdl_Def_NoNom_Layer() {
    grlib::CGLibVtxAttr attrs[8];
    attrs[0].format = 34;
    attrs[0].location = 0;
    attrs[0].offset = 0;
    attrs[0].stream = 0;
    attrs[1].format = 22;
    attrs[1].location = 1;
    attrs[1].offset = 12;
    attrs[1].stream = 0;
    attrs[2].format = 37;
    attrs[2].location = 2;
    attrs[2].offset = 20;
    attrs[2].stream = 0;
    attrs[3].format = 46;
    attrs[3].location = 3;
    attrs[3].offset = 0;
    attrs[3].stream = 1;
    attrs[4].format = 46;
    attrs[4].location = 4;
    attrs[4].offset = 16;
    attrs[4].stream = 1;
    attrs[5].format = 46;
    attrs[5].location = 5;
    attrs[5].offset = 32;
    attrs[5].stream = 1;
    attrs[6].format = 37;
    attrs[6].location = 6;
    attrs[6].offset = 48;
    attrs[6].stream = 1;
    attrs[7].format = 17;
    attrs[7].location = 7;
    attrs[7].offset = 52;
    attrs[7].stream = 1;
    createFetchObj(attrs, 8);
}

void DrResFetch::setupMpf_Drw_Mdl_NormalMap() {
    grlib::CGLibVtxAttr attrs[9];
    attrs[0].format = 34;
    attrs[0].location = 0;
    attrs[0].offset = 0;
    attrs[0].stream = 0;
    attrs[1].format = 22;
    attrs[1].location = 1;
    attrs[1].offset = 12;
    attrs[1].stream = 0;
    attrs[2].format = 34;
    attrs[2].location = 2;
    attrs[2].offset = 20;
    attrs[2].stream = 0;
    attrs[3].format = 43;
    attrs[3].location = 3;
    attrs[3].offset = 32;
    attrs[3].stream = 0;
    attrs[4].format = 37;
    attrs[4].location = 4;
    attrs[4].offset = 40;
    attrs[4].stream = 0;
    attrs[5].format = 46;
    attrs[5].location = 5;
    attrs[5].offset = 0;
    attrs[5].stream = 1;
    attrs[6].format = 46;
    attrs[6].location = 6;
    attrs[6].offset = 16;
    attrs[6].stream = 1;
    attrs[7].format = 46;
    attrs[7].location = 7;
    attrs[7].offset = 32;
    attrs[7].stream = 1;
    attrs[8].format = 37;
    attrs[8].location = 8;
    attrs[8].offset = 48;
    attrs[8].stream = 1;
    createFetchObj(attrs, 9);
}

void DrResFetch::setupMpf_Drw_Mdl_NormalMap_Wind() {
    grlib::CGLibVtxAttr attrs[10];
    attrs[0].format = 22;
    attrs[0].location = 0;
    attrs[0].offset = 12;
    attrs[0].stream = 0;
    attrs[1].format = 34;
    attrs[1].location = 1;
    attrs[1].offset = 20;
    attrs[1].stream = 0;
    attrs[2].format = 43;
    attrs[2].location = 2;
    attrs[2].offset = 32;
    attrs[2].stream = 0;
    attrs[3].format = 37;
    attrs[3].location = 3;
    attrs[3].offset = 40;
    attrs[3].stream = 0;
    attrs[4].format = 34;
    attrs[4].location = 4;
    attrs[4].offset = 0;
    attrs[4].stream = 1;
    attrs[5].format = 34;
    attrs[5].location = 5;
    attrs[5].offset = 12;
    attrs[5].stream = 1;
    attrs[6].format = 46;
    attrs[6].location = 6;
    attrs[6].offset = 0;
    attrs[6].stream = 2;
    attrs[7].format = 46;
    attrs[7].location = 7;
    attrs[7].offset = 16;
    attrs[7].stream = 2;
    attrs[8].format = 46;
    attrs[8].location = 8;
    attrs[8].offset = 32;
    attrs[8].stream = 2;
    attrs[9].format = 37;
    attrs[9].location = 9;
    attrs[9].offset = 48;
    attrs[9].stream = 2;
    createFetchObj(attrs, 10);
}

void DrResFetch::setupMpf_Drw_Mdl_NormalMap_Wind_Layer() {
    grlib::CGLibVtxAttr attrs[11];
    attrs[0].format = 22;
    attrs[0].location = 0;
    attrs[0].offset = 12;
    attrs[0].stream = 0;
    attrs[1].format = 34;
    attrs[1].location = 1;
    attrs[1].offset = 20;
    attrs[1].stream = 0;
    attrs[2].format = 43;
    attrs[2].location = 2;
    attrs[2].offset = 32;
    attrs[2].stream = 0;
    attrs[3].format = 37;
    attrs[3].location = 3;
    attrs[3].offset = 40;
    attrs[3].stream = 0;
    attrs[4].format = 34;
    attrs[4].location = 4;
    attrs[4].offset = 0;
    attrs[4].stream = 1;
    attrs[5].format = 34;
    attrs[5].location = 5;
    attrs[5].offset = 12;
    attrs[5].stream = 1;
    attrs[6].format = 46;
    attrs[6].location = 6;
    attrs[6].offset = 0;
    attrs[6].stream = 2;
    attrs[7].format = 46;
    attrs[7].location = 7;
    attrs[7].offset = 16;
    attrs[7].stream = 2;
    attrs[8].format = 46;
    attrs[8].location = 8;
    attrs[8].offset = 32;
    attrs[8].stream = 2;
    attrs[9].format = 37;
    attrs[9].location = 9;
    attrs[9].offset = 48;
    attrs[9].stream = 2;
    attrs[10].format = 17;
    attrs[10].location = 10;
    attrs[10].offset = 52;
    attrs[10].stream = 2;
    createFetchObj(attrs, 11);
}

void DrResFetch::setupMpf_Drw_Mdl_NormalMap_Wind_VNom() {
    grlib::CGLibVtxAttr attrs[10];
    attrs[0].format = 22;
    attrs[0].location = 0;
    attrs[0].offset = 12;
    attrs[0].stream = 0;
    attrs[1].format = 34;
    attrs[1].location = 1;
    attrs[1].offset = 24;
    attrs[1].stream = 1;
    attrs[2].format = 46;
    attrs[2].location = 2;
    attrs[2].offset = 36;
    attrs[2].stream = 1;
    attrs[3].format = 37;
    attrs[3].location = 3;
    attrs[3].offset = 40;
    attrs[3].stream = 0;
    attrs[4].format = 34;
    attrs[4].location = 4;
    attrs[4].offset = 0;
    attrs[4].stream = 1;
    attrs[5].format = 34;
    attrs[5].location = 5;
    attrs[5].offset = 12;
    attrs[5].stream = 1;
    attrs[6].format = 46;
    attrs[6].location = 6;
    attrs[6].offset = 0;
    attrs[6].stream = 2;
    attrs[7].format = 46;
    attrs[7].location = 7;
    attrs[7].offset = 16;
    attrs[7].stream = 2;
    attrs[8].format = 46;
    attrs[8].location = 8;
    attrs[8].offset = 32;
    attrs[8].stream = 2;
    attrs[9].format = 37;
    attrs[9].location = 9;
    attrs[9].offset = 48;
    attrs[9].stream = 2;
    createFetchObj(attrs, 10);
}

void DrResFetch::setupMpf_Drw_Mdl_NormalMap_Layer() {
    grlib::CGLibVtxAttr attrs[10];
    attrs[0].format = 22;
    attrs[0].location = 0;
    attrs[0].offset = 12;
    attrs[0].stream = 0;
    attrs[1].format = 34;
    attrs[1].location = 1;
    attrs[1].offset = 20;
    attrs[1].stream = 0;
    attrs[2].format = 43;
    attrs[2].location = 2;
    attrs[2].offset = 32;
    attrs[2].stream = 0;
    attrs[3].format = 37;
    attrs[3].location = 3;
    attrs[3].offset = 40;
    attrs[3].stream = 0;
    attrs[4].format = 34;
    attrs[4].location = 4;
    attrs[4].offset = 0;
    attrs[4].stream = 0;
    attrs[5].format = 46;
    attrs[5].location = 5;
    attrs[5].offset = 0;
    attrs[5].stream = 1;
    attrs[6].format = 46;
    attrs[6].location = 6;
    attrs[6].offset = 16;
    attrs[6].stream = 1;
    attrs[7].format = 46;
    attrs[7].location = 7;
    attrs[7].offset = 32;
    attrs[7].stream = 1;
    attrs[8].format = 37;
    attrs[8].location = 8;
    attrs[8].offset = 48;
    attrs[8].stream = 1;
    attrs[9].format = 17;
    attrs[9].location = 9;
    attrs[9].offset = 52;
    attrs[9].stream = 1;
    createFetchObj(attrs, 10);
}

void DrResFetch::setupZBuffInstDith() {
    grlib::CGLibVtxAttr attrs[5];
    attrs[0].format = 34;
    attrs[0].location = 0;
    attrs[0].offset = 0;
    attrs[0].stream = 0;
    attrs[1].format = 46;
    attrs[1].location = 1;
    attrs[1].offset = 0;
    attrs[1].stream = 1;
    attrs[2].format = 46;
    attrs[2].location = 2;
    attrs[2].offset = 16;
    attrs[2].stream = 1;
    attrs[3].format = 46;
    attrs[3].location = 3;
    attrs[3].offset = 32;
    attrs[3].stream = 1;
    attrs[4].format = 10;
    attrs[4].location = 4;
    attrs[4].offset = 48;
    attrs[4].stream = 1;
    createFetchObj(attrs, 5);
}

void DrResFetch::setupZBuffInstDithTex() {
    grlib::CGLibVtxAttr attrs[6];
    attrs[0].format = 34;
    attrs[0].location = 0;
    attrs[0].offset = 0;
    attrs[0].stream = 0;
    attrs[1].format = 22;
    attrs[1].location = 1;
    attrs[1].offset = 12;
    attrs[1].stream = 0;
    attrs[2].format = 46;
    attrs[2].location = 2;
    attrs[2].offset = 0;
    attrs[2].stream = 1;
    attrs[3].format = 46;
    attrs[3].location = 3;
    attrs[3].offset = 16;
    attrs[3].stream = 1;
    attrs[4].format = 46;
    attrs[4].location = 4;
    attrs[4].offset = 32;
    attrs[4].stream = 1;
    attrs[5].format = 10;
    attrs[5].location = 5;
    attrs[5].offset = 48;
    attrs[5].stream = 1;
    createFetchObj(attrs, 6);
}

void DrResFetch::setupZBuffInstBillDith() {
    grlib::CGLibVtxAttr attrs[6];
    attrs[0].format = 34;
    attrs[0].location = 0;
    attrs[0].offset = 0;
    attrs[0].stream = 0;
    attrs[1].format = 20;
    attrs[1].location = 1;
    attrs[1].offset = 12;
    attrs[1].stream = 0;
    attrs[2].format = 46;
    attrs[2].location = 2;
    attrs[2].offset = 0;
    attrs[2].stream = 1;
    attrs[3].format = 46;
    attrs[3].location = 3;
    attrs[3].offset = 16;
    attrs[3].stream = 1;
    attrs[4].format = 46;
    attrs[4].location = 4;
    attrs[4].offset = 32;
    attrs[4].stream = 1;
    attrs[5].format = 10;
    attrs[5].location = 5;
    attrs[5].offset = 48;
    attrs[5].stream = 1;
    createFetchObj(attrs, 6);
}

void DrResFetch::setupZBuffInstBillDithTex() {
    grlib::CGLibVtxAttr attrs[7];
    attrs[0].format = 34;
    attrs[0].location = 0;
    attrs[0].offset = 0;
    attrs[0].stream = 0;
    attrs[1].format = 20;
    attrs[1].location = 1;
    attrs[1].offset = 12;
    attrs[1].stream = 0;
    attrs[2].format = 22;
    attrs[2].location = 2;
    attrs[2].offset = 16;
    attrs[2].stream = 0;
    attrs[3].format = 46;
    attrs[3].location = 3;
    attrs[3].offset = 0;
    attrs[3].stream = 1;
    attrs[4].format = 46;
    attrs[4].location = 4;
    attrs[4].offset = 16;
    attrs[4].stream = 1;
    attrs[5].format = 46;
    attrs[5].location = 5;
    attrs[5].offset = 32;
    attrs[5].stream = 1;
    attrs[6].format = 10;
    attrs[6].location = 6;
    attrs[6].offset = 52;
    attrs[6].stream = 1;
    createFetchObj(attrs, 7);
}

void DrResFetch::setupDebugPosColor() {
    grlib::CGLibVtxAttr attrs[2];
    attrs[0].format = 34;
    attrs[0].location = 0;
    attrs[0].offset = 0;
    attrs[0].stream = 0;
    attrs[1].format = 37;
    attrs[1].location = 1;
    attrs[1].offset = 12;
    attrs[1].stream = 0;
    createFetchObj(attrs, 2);
}

void DrResFetch::setupXYZW() {
    grlib::CGLibVtxAttr attrs[1];
    attrs[0].format = 46;
    attrs[0].location = 0;
    attrs[0].offset = 0;
    attrs[0].stream = 0;
    createFetchObj(attrs, 1);
}

void DrResFetch::setupOutLineObj() {
    grlib::CGLibVtxAttr attrs[3];
    attrs[0].format = 34;
    attrs[0].location = 0;
    attrs[0].offset = 0;
    attrs[0].stream = 0;
    attrs[1].format = 38;
    attrs[1].location = 1;
    attrs[1].offset = 0;
    attrs[1].stream = 1;
    attrs[2].format = 37;
    attrs[2].location = 2;
    attrs[2].offset = 4;
    attrs[2].stream = 1;
    createFetchObj(attrs, 3);
}

void DrResFetch::setupGlassBrObj() {
    grlib::CGLibVtxAttr attrs[2];
    attrs[0].format = 45;
    attrs[0].location = 0;
    attrs[0].offset = 0;
    attrs[0].stream = 0;
    attrs[1].format = 38;
    attrs[1].location = 1;
    attrs[1].offset = 8;
    attrs[1].stream = 0;
    createFetchObj(attrs, 2);
}

void DrResFetch::setupMofSetObj() {
    grlib::CGLibVtxAttr attrs[2];
    attrs[0].format = 46;
    attrs[0].location = 0;
    attrs[0].offset = 0;
    attrs[0].stream = 0;
    attrs[1].format = 47;
    attrs[1].location = 1;
    attrs[1].offset = 16;
    attrs[1].stream = 0;
    createFetchObj(attrs, 2);
}

void DrResFetch::setupMeshVtxObj() {
    grlib::CGLibVtxAttr attrs[2];
    attrs[0].format = 45;
    attrs[0].location = 0;
    attrs[0].offset = 0;
    attrs[0].stream = 0;
    attrs[1].format = 38;
    attrs[1].location = 1;
    attrs[1].offset = 8;
    attrs[1].stream = 0;
    createFetchObj(attrs, 2);
}

void DrResFetch::setupOutMeshVtx() {
    grlib::CGLibVtxAttr attrs[4];
    attrs[0].format = 22;
    attrs[0].location = 0;
    attrs[0].offset = 0;
    attrs[0].stream = 0;
    attrs[1].format = 37;
    attrs[1].location = 1;
    attrs[1].offset = 8;
    attrs[1].stream = 0;
    attrs[2].format = 34;
    attrs[2].location = 2;
    attrs[2].offset = 0;
    attrs[2].stream = 1;
    attrs[3].format = 37;
    attrs[3].location = 3;
    attrs[3].offset = 12;
    attrs[3].stream = 1;
    createFetchObj(attrs, 4);
}

void DrResFetch::setupMpf_Cull_Fade_Mdl() {
    grlib::CGLibVtxAttr attrs[4];
    attrs[0].format = 46;
    attrs[0].location = 0;
    attrs[0].offset = 0;
    attrs[0].stream = 0;
    attrs[1].format = 46;
    attrs[1].location = 1;
    attrs[1].offset = 16;
    attrs[1].stream = 0;
    attrs[2].format = 46;
    attrs[2].location = 2;
    attrs[2].offset = 32;
    attrs[2].stream = 0;
    attrs[3].format = 47;
    attrs[3].location = 3;
    attrs[3].offset = 48;
    attrs[3].stream = 0;
    createFetchObj(attrs, 4);
}

void DrResFetch::setupMpf_Pre_Mdl_Layer() {
    grlib::CGLibVtxAttr attrs[5];
    attrs[0].format = 34;
    attrs[0].location = 0;
    attrs[0].offset = 0;
    attrs[0].stream = 1;
    attrs[1].format = 46;
    attrs[1].location = 1;
    attrs[1].offset = 0;
    attrs[1].stream = 2;
    attrs[2].format = 46;
    attrs[2].location = 2;
    attrs[2].offset = 16;
    attrs[2].stream = 2;
    attrs[3].format = 46;
    attrs[3].location = 3;
    attrs[3].offset = 32;
    attrs[3].stream = 2;
    attrs[4].format = 17;
    attrs[4].location = 4;
    attrs[4].offset = 52;
    attrs[4].stream = 2;
    createFetchObj(attrs, 5);
}

void DrResFetch::setupMpf_Pre_Dithe_Mdl_Layer() {
    grlib::CGLibVtxAttr attrs[6];
    attrs[0].format = 34;
    attrs[0].location = 0;
    attrs[0].offset = 0;
    attrs[0].stream = 1;
    attrs[1].format = 46;
    attrs[1].location = 1;
    attrs[1].offset = 0;
    attrs[1].stream = 2;
    attrs[2].format = 46;
    attrs[2].location = 2;
    attrs[2].offset = 16;
    attrs[2].stream = 2;
    attrs[3].format = 46;
    attrs[3].location = 3;
    attrs[3].offset = 32;
    attrs[3].stream = 2;
    attrs[4].format = 17;
    attrs[4].location = 4;
    attrs[4].offset = 52;
    attrs[4].stream = 2;
    attrs[5].format = 37;
    attrs[5].location = 5;
    attrs[5].offset = 48;
    attrs[5].stream = 2;
    createFetchObj(attrs, 6);
}

void DrResFetch::setupWeightVtx() {
    grlib::CGLibVtxAttr attrs[2];
    attrs[0].format = 42;
    attrs[0].location = 0;
    attrs[0].offset = 0;
    attrs[0].stream = 0;
    attrs[1].format = 39;
    attrs[1].location = 1;
    attrs[1].offset = 8;
    attrs[1].stream = 0;
    createFetchObj(attrs, 2);
}

void DrResFetch::setupShadowFw() {
    grlib::CGLibVtxAttr attrs[4];
    attrs[0].format = 34;
    attrs[0].location = 0;
    attrs[0].offset = 0;
    attrs[0].stream = 0;
    attrs[1].format = 22;
    attrs[1].location = 1;
    attrs[1].offset = 12;
    attrs[1].stream = 0;
    attrs[2].format = 37;
    attrs[2].location = 2;
    attrs[2].offset = 20;
    attrs[2].stream = 0;
    attrs[3].format = 38;
    attrs[3].location = 3;
    attrs[3].offset = 24;
    attrs[3].stream = 0;
    createFetchObj(attrs, 4);
}

void DrResFetch::setupDepthCheck() {
    grlib::CGLibVtxAttr attrs[2];
    attrs[0].format = 34;
    attrs[0].location = 0;
    attrs[0].offset = 0;
    attrs[0].stream = 0;
    attrs[1].format = 46;
    attrs[1].location = 1;
    attrs[1].offset = 0;
    attrs[1].stream = 1;
    createFetchObj(attrs, 2);
}

void DrResFetch::setupDebTexStm() {
    grlib::CGLibVtxAttr attrs[3];
    attrs[0].format = 22;
    attrs[0].location = 0;
    attrs[0].offset = 0;
    attrs[0].stream = 0;
    attrs[1].format = 46;
    attrs[1].location = 1;
    attrs[1].offset = 0;
    attrs[1].stream = 1;
    attrs[2].format = 37;
    attrs[2].location = 2;
    attrs[2].offset = 16;
    attrs[2].stream = 1;
    createFetchObj(attrs, 3);
}

void DrResFetch::setupZBuffFw() {
    grlib::CGLibVtxAttr attrs[4];
    attrs[0].format = 34;
    attrs[0].location = 0;
    attrs[0].offset = 0;
    attrs[0].stream = 0;
    attrs[1].format = 22;
    attrs[1].location = 1;
    attrs[1].offset = 12;
    attrs[1].stream = 0;
    attrs[2].format = 37;
    attrs[2].location = 2;
    attrs[2].offset = 20;
    attrs[2].stream = 0;
    attrs[3].format = 38;
    attrs[3].location = 3;
    attrs[3].offset = 24;
    attrs[3].stream = 0;
    createFetchObj(attrs, 4);
}

void DrResFetch::setupZBuffFwAL() {
    grlib::CGLibVtxAttr attrs[5];
    attrs[0].format = 34;
    attrs[0].location = 0;
    attrs[0].offset = 0;
    attrs[0].stream = 0;
    attrs[1].format = 22;
    attrs[1].location = 1;
    attrs[1].offset = 12;
    attrs[1].stream = 0;
    attrs[2].format = 37;
    attrs[2].location = 2;
    attrs[2].offset = 20;
    attrs[2].stream = 0;
    attrs[3].format = 38;
    attrs[3].location = 3;
    attrs[3].offset = 24;
    attrs[3].stream = 0;
    attrs[4].format = 10;
    attrs[4].location = 4;
    attrs[4].offset = 0;
    attrs[4].stream = 1;
    createFetchObj(attrs, 5);
}

void DrResFetch::setupMofZBuffObj() {
    grlib::CGLibVtxAttr attrs[1];
    attrs[0].format = 34;
    attrs[0].location = 0;
    attrs[0].offset = 0;
    attrs[0].stream = 2;
    createFetchObj(attrs, 1);
}

void DrResFetch::setupMofZBuffObjTex() {
    grlib::CGLibVtxAttr attrs[2];
    attrs[0].format = 34;
    attrs[0].location = 0;
    attrs[0].offset = 0;
    attrs[0].stream = 2;
    attrs[1].format = 22;
    attrs[1].location = 1;
    attrs[1].offset = 0;
    attrs[1].stream = 0;
    createFetchObj(attrs, 2);
}

void DrResFetch::setupMofZBuffMot() {
    grlib::CGLibVtxAttr attrs[2];
    attrs[0].format = 34;
    attrs[0].location = 0;
    attrs[0].offset = 0;
    attrs[0].stream = 2;
    attrs[1].format = 20;
    attrs[1].location = 1;
    attrs[1].offset = 0;
    attrs[1].stream = 0;
    createFetchObj(attrs, 2);
}

void DrResFetch::setupMofZBuffMotTex() {
    grlib::CGLibVtxAttr attrs[3];
    attrs[0].format = 34;
    attrs[0].location = 0;
    attrs[0].offset = 0;
    attrs[0].stream = 2;
    attrs[1].format = 20;
    attrs[1].location = 1;
    attrs[1].offset = 0;
    attrs[1].stream = 0;
    attrs[2].format = 22;
    attrs[2].location = 2;
    attrs[2].offset = 4;
    attrs[2].stream = 0;
    createFetchObj(attrs, 3);
}

void DrResFetch::setupMofZBuffObjAL() {
    grlib::CGLibVtxAttr attrs[2];
    attrs[0].format = 34;
    attrs[0].location = 0;
    attrs[0].offset = 0;
    attrs[0].stream = 2;
    attrs[1].format = 10;
    attrs[1].location = 1;
    attrs[1].offset = 0;
    attrs[1].stream = 1;
    createFetchObj(attrs, 2);
}

void DrResFetch::setupMofZBuffObjTexAL() {
    grlib::CGLibVtxAttr attrs[3];
    attrs[0].format = 34;
    attrs[0].location = 0;
    attrs[0].offset = 0;
    attrs[0].stream = 2;
    attrs[1].format = 22;
    attrs[1].location = 1;
    attrs[1].offset = 0;
    attrs[1].stream = 0;
    attrs[2].format = 10;
    attrs[2].location = 2;
    attrs[2].offset = 0;
    attrs[2].stream = 1;
    createFetchObj(attrs, 3);
}

void DrResFetch::setupMofZBuffMotAL() {
    grlib::CGLibVtxAttr attrs[3];
    attrs[0].format = 34;
    attrs[0].location = 0;
    attrs[0].offset = 0;
    attrs[0].stream = 2;
    attrs[1].format = 20;
    attrs[1].location = 1;
    attrs[1].offset = 0;
    attrs[1].stream = 0;
    attrs[2].format = 10;
    attrs[2].location = 2;
    attrs[2].offset = 0;
    attrs[2].stream = 1;
    createFetchObj(attrs, 3);
}

void DrResFetch::setupMofZBuffMotTexAL() {
    grlib::CGLibVtxAttr attrs[4];
    attrs[0].format = 34;
    attrs[0].location = 0;
    attrs[0].offset = 0;
    attrs[0].stream = 2;
    attrs[1].format = 20;
    attrs[1].location = 1;
    attrs[1].offset = 0;
    attrs[1].stream = 0;
    attrs[2].format = 22;
    attrs[2].location = 2;
    attrs[2].offset = 4;
    attrs[2].stream = 0;
    attrs[3].format = 10;
    attrs[3].location = 3;
    attrs[3].offset = 0;
    attrs[3].stream = 1;
    createFetchObj(attrs, 4);
}

void DrResFetch::setupMofShadowObj() {
    grlib::CGLibVtxAttr attrs[1];
    attrs[0].format = 34;
    attrs[0].location = 0;
    attrs[0].offset = 0;
    attrs[0].stream = 2;
    createFetchObj(attrs, 1);
}

void DrResFetch::setupMofShadowObjTex() {
    grlib::CGLibVtxAttr attrs[2];
    attrs[0].format = 34;
    attrs[0].location = 0;
    attrs[0].offset = 0;
    attrs[0].stream = 2;
    attrs[1].format = 22;
    attrs[1].location = 1;
    attrs[1].offset = 0;
    attrs[1].stream = 0;
    createFetchObj(attrs, 2);
}

void DrResFetch::setupMofShadowMot() {
    grlib::CGLibVtxAttr attrs[2];
    attrs[0].format = 34;
    attrs[0].location = 0;
    attrs[0].offset = 0;
    attrs[0].stream = 2;
    attrs[1].format = 20;
    attrs[1].location = 1;
    attrs[1].offset = 0;
    attrs[1].stream = 0;
    createFetchObj(attrs, 2);
}

void DrResFetch::setupMofShadowMotTex() {
    grlib::CGLibVtxAttr attrs[3];
    attrs[0].format = 34;
    attrs[0].location = 0;
    attrs[0].offset = 0;
    attrs[0].stream = 2;
    attrs[1].format = 20;
    attrs[1].location = 1;
    attrs[1].offset = 0;
    attrs[1].stream = 0;
    attrs[2].format = 22;
    attrs[2].location = 2;
    attrs[2].offset = 4;
    attrs[2].stream = 0;
    createFetchObj(attrs, 3);
}

void DrResFetch::setupMeshVtxAdd() {
    grlib::CGLibVtxAttr attrs[3];
    attrs[0].format = 34;
    attrs[0].location = 0;
    attrs[0].offset = 0;
    attrs[0].stream = 0;
    attrs[1].format = 37;
    attrs[1].location = 1;
    attrs[1].offset = 12;
    attrs[1].stream = 0;
    attrs[2].format = 46;
    attrs[2].location = 2;
    attrs[2].offset = 16;
    attrs[2].stream = 0;
    createFetchObj(attrs, 3);
}

void DrResFetch::setLgtVertexParam() {
    grlib::CGLibVtxAttr attrs[2];
    attrs[0].format = 34;
    attrs[0].location = 0;
    attrs[0].offset = 0;
    attrs[0].stream = 0;
    attrs[1].format = 22;
    attrs[1].location = 1;
    attrs[1].offset = 12;
    attrs[1].stream = 0;
    createFetchObj(attrs, 2);
}

DrResFetch::DefVertexFunc DrResFetch::s_callDefVertex[91] = {
    &DrResFetch::setupTexture2D,
    &DrResFetch::setupPositionOnly,
    &DrResFetch::setupSkinWeightCalc,
    &DrResFetch::setupZBuffObj,
    &DrResFetch::setupZBuffObjTex,
    &DrResFetch::setupZBuffMot,
    &DrResFetch::setupZBuffMotTex,
    &DrResFetch::setupZBuffInst,
    &DrResFetch::setupZBuffInstTex,
    &DrResFetch::setupZBuffObjAL,
    &DrResFetch::setupZBuffObjTexAL,
    &DrResFetch::setupZBuffMotAL,
    &DrResFetch::setupZBuffMotTexAL,
    &DrResFetch::setupShadowObj,
    &DrResFetch::setupShadowObjTex,
    &DrResFetch::setupShadowMot,
    &DrResFetch::setupShadowMotTex,
    &DrResFetch::setupShadowMotInst,
    &DrResFetch::setupShadowMotInstTex,
    &DrResFetch::setupMpf_Stm_Bill,
    &DrResFetch::setupMpf_Stm_Bill_Wind,
    &DrResFetch::setupMpf_Stm_Mdl_Wind,
    &DrResFetch::setupMpf_Stm_Mdl_Wind_NoNom,
    &DrResFetch::setupMpf_Stm_Mdl_NormalMap_Wind,
    &DrResFetch::setupMpf_Stm_Mdl_NormalMap_Wind_VNom,
    &DrResFetch::setupMpf_Pre_Bill,
    &DrResFetch::setupMpf_Pre_Bill_Nuki,
    &DrResFetch::setupMpf_Pre_Bill_Nuki_Layer,
    &DrResFetch::setupMpf_Pre_Mdl,
    &DrResFetch::setupMpf_Pre_Mdl_Nuki,
    &DrResFetch::setupMpf_Pre_Mdl_Nuki_Layer,
    &DrResFetch::setupMpf_Pre_Mdl_Def,
    &DrResFetch::setupMpf_Pre_Mdl_Def_Nuki,
    &DrResFetch::setupMpf_Pre_Mdl_Def_Nuki_Layer,
    &DrResFetch::setupMpf_Pre_Dithe_Bill,
    &DrResFetch::setupMpf_Pre_Dithe_Bill_Nuki,
    &DrResFetch::setupMpf_Pre_Dithe_Bill_Nuki_Layer,
    &DrResFetch::setupMpf_Pre_Dithe_Mdl,
    &DrResFetch::setupMpf_Pre_Dithe_Mdl_Nuki,
    &DrResFetch::setupMpf_Pre_Dithe_Mdl_Nuki_Layer,
    &DrResFetch::setupMpf_Pre_Dithe_Mdl_Def,
    &DrResFetch::setupMpf_Pre_Dithe_Mdl_Def_Nuki,
    &DrResFetch::setupMpf_Pre_Dithe_Mdl_Def_Nuki_Layer,
    &DrResFetch::setupMpf_Drw_Bill,
    &DrResFetch::setupMpf_Drw_Bill_Layer,
    &DrResFetch::setupMpf_Drw_Mdl,
    &DrResFetch::setupMpf_Drw_Mdl_Layer,
    &DrResFetch::setupMpf_Drw_Mdl_NoNom,
    &DrResFetch::setupMpf_Drw_Mdl_NoNom_Layer,
    &DrResFetch::setupMpf_Drw_Mdl_Def,
    &DrResFetch::setupMpf_Drw_Mdl_Def_Layer,
    &DrResFetch::setupMpf_Drw_Mdl_Def_NoNom,
    &DrResFetch::setupMpf_Drw_Mdl_Def_NoNom_Layer,
    &DrResFetch::setupMpf_Drw_Mdl_NormalMap,
    &DrResFetch::setupMpf_Drw_Mdl_NormalMap_Wind,
    &DrResFetch::setupMpf_Drw_Mdl_NormalMap_Wind_Layer,
    &DrResFetch::setupMpf_Drw_Mdl_NormalMap_Wind_VNom,
    &DrResFetch::setupMpf_Drw_Mdl_NormalMap_Layer,
    &DrResFetch::setupZBuffInstDith,
    &DrResFetch::setupZBuffInstDithTex,
    &DrResFetch::setupZBuffInstBillDith,
    &DrResFetch::setupZBuffInstBillDithTex,
    &DrResFetch::setupDebugPosColor,
    &DrResFetch::setupXYZW,
    &DrResFetch::setupOutLineObj,
    &DrResFetch::setupGlassBrObj,
    &DrResFetch::setupMofSetObj,
    &DrResFetch::setupMeshVtxObj,
    &DrResFetch::setupOutMeshVtx,
    &DrResFetch::setupMpf_Cull_Fade_Mdl,
    &DrResFetch::setupMpf_Pre_Mdl_Layer,
    &DrResFetch::setupMpf_Pre_Dithe_Mdl_Layer,
    &DrResFetch::setupWeightVtx,
    &DrResFetch::setupShadowFw,
    &DrResFetch::setupDepthCheck,
    &DrResFetch::setupDebTexStm,
    &DrResFetch::setupZBuffFw,
    &DrResFetch::setupZBuffFwAL,
    &DrResFetch::setupMofZBuffObj,
    &DrResFetch::setupMofZBuffObjTex,
    &DrResFetch::setupMofZBuffMot,
    &DrResFetch::setupMofZBuffMotTex,
    &DrResFetch::setupMofZBuffObjAL,
    &DrResFetch::setupMofZBuffObjTexAL,
    &DrResFetch::setupMofZBuffMotAL,
    &DrResFetch::setupMofZBuffMotTexAL,
    &DrResFetch::setupMofShadowObj,
    &DrResFetch::setupMofShadowObjTex,
    &DrResFetch::setupMofShadowMot,
    &DrResFetch::setupMofShadowMotTex,
    &DrResFetch::setupMeshVtxAdd,
};


namespace _drrsm {
const char* c_DeclOfsNames[2] = {"MODE_UMATE_ON", "DECL_DITHER"};
}  // namespace _drrsm

DrResShdMpf::DrResShdMpf(DrShdDataObj* data, int type) {
    m_data = data;
    for (int i = 0; i < 8; i++) {
        m_shaderSel[i] = -1;
    }
    m_flags = 1;
    m_type = type;
    for (int i = 0; i < 2; i++) {
        m_declOfs[i] = m_data->getDeclarationOfs(_drrsm::c_DeclOfsNames[i]);
    }
    m_shaderSel[2] = 1;
    m_shaderSel[0] = 0;
    m_shaderSel[1] = 1;
    m_shaderSel[3] = m_data->getCurrentShader().getUniformBlockOfs("U_MpfWet");
    m_shaderSel[4] = m_data->getCurrentShader().getUniformBlockOfs("U_MpfOld");
    m_shaderSel[5] = 1;
    m_shaderSel[6] = 0;
    m_shaderSel[7] = 2;
    m_flags &= ~1;
}

void DrResShdMpf::setupShader(unsigned int idx) {
    m_data->setDeclarationIdx(m_declOfs[0], (idx & 1) ? 1 : 2);
    m_data->setDeclarationIdx(m_declOfs[1], (idx & 2) ? 1 : 2);
    m_data->setupShader((idx >> 1) & 1);
}

void DrResShdShw::shwShdset_DefObj() {
    m_shaderSel[2] = 1;
    m_shaderSel[3] = 2;
    m_shaderSel[1] = 0;
    m_shaderSel[0] = 0;
}

void DrResShdShw::shwShdset_Inst() {
    m_shaderSel[2] = 1;
    m_shaderSel[3] = 2;
    m_shaderSel[1] = 0;
    m_shaderSel[0] = 0;
}

void DrResShdShw::shwShdset_Mot() {
    m_shaderSel[2] = 1;
    m_shaderSel[3] = 2;
    m_shaderSel[1] = 0;
    m_shaderSel[0] = 0;
}

void DrResShdShw::shwShdset_InstMot() {
    m_shaderSel[2] = 1;
    m_shaderSel[3] = 2;
    m_shaderSel[1] = 0;
    m_shaderSel[0] = 0;
}

void DrResShdShw::shwShdset_Fw() {
    m_shaderSel[2] = 1;
    m_shaderSel[3] = 2;
    m_shaderSel[1] = 0;
    m_shaderSel[0] = 0;
    m_shaderSel[4] = 3;
    m_shaderSel[5] = 1;
    m_shaderSel[6] = 2;
}

DrResShdStreamOut::DrResShdStreamOut(DrShdDataObj* data, int type) {
    m_data = data;
    m_shaderSel[0] = -1;
    m_shaderSel[1] = -1;
    m_shaderSel[2] = -1;
    m_type = type;
    m_wetNumOfs = 0;
    (this->*s_callStmOuSet[m_type])();
}


void (DrResShdObjMot::*DrResShdObjMot::s_callMotObjSet[6])() = {
    &DrResShdObjMot::motblur_motObj, &DrResShdObjMot::motblur_motObjTex, &DrResShdObjMot::motblur_motObjTex,
    &DrResShdObjMot::motblur_notObj, &DrResShdObjMot::motblur_notObjTex, &DrResShdObjMot::motblur_notObjTex,
};

DrResShdObjMot::DrResShdObjMot(DrShdDataObj* data, int type) {
    m_data = data;
    for (int i = 0; i < 5; i++) {
        m_shaderSel[i] = -1;
    }
    m_flags = 1;
    m_type = type;
    (this->*s_callMotObjSet[m_type])();
    m_flags &= ~1;
}

void DrResShdObjMot::motblur_motObj() {
    m_shaderSel[0] = 0;
    m_shaderSel[1] = 1;
    m_shaderSel[2] = m_data->getCurrentShader().getUniformBlockOfs("U_VPam");
    m_shaderSel[3] = m_data->getCurrentShader().getUniformBlockOfs("U_VPam");
}

void DrResShdObjMot::motblur_motObjTex() {
    m_shaderSel[0] = 0;
    m_shaderSel[1] = 1;
    m_shaderSel[2] = m_data->getCurrentShader().getUniformBlockOfs("U_VPam");
    m_shaderSel[3] = m_data->getCurrentShader().getUniformBlockOfs("U_VPam");
    m_shaderSel[4] = m_data->getCurrentShader().getTextureLocation("tex");
}

void DrResShdObjMot::motblur_notObj() {
    m_shaderSel[0] = m_data->getCurrentShader().getUniformBlockOfs("U_MDL1");
    m_shaderSel[1] = m_data->getCurrentShader().getUniformBlockOfs("U_MDL2");
    m_shaderSel[2] = m_data->getCurrentShader().getUniformBlockOfs("U_VPam");
    m_shaderSel[3] = m_data->getCurrentShader().getUniformBlockOfs("U_VPam");
}

void DrResShdObjMot::motblur_notObjTex() {
    m_shaderSel[0] = m_data->getCurrentShader().getUniformBlockOfs("U_MDL1");
    m_shaderSel[1] = m_data->getCurrentShader().getUniformBlockOfs("U_MDL2");
    m_shaderSel[2] = m_data->getCurrentShader().getUniformBlockOfs("U_VPam");
    m_shaderSel[3] = m_data->getCurrentShader().getUniformBlockOfs("U_VPam");
    m_shaderSel[4] = m_data->getCurrentShader().getTextureLocation("tex");
}

void DrResEtcParams::setParams(float value) {
    m_flags |= 1 << DrMan::s_nTriStockIdx;
    m_value[DrMan::s_nTriStockIdx] = value;
}

void DrResEtcParams::setPreParams(float value) {
    m_flags |= FLAG_PRE << DrMan::s_nTriStockIdx;
    m_preValue[DrMan::s_nTriStockIdx] = value;
}

void DrResEtcParams::setInitParams(float value) {
    m_preValue[2] = value;  // the Switch 2 build's third slot
    m_preValue[1] = value;
    m_preValue[0] = value;
    m_value[2] = value;
    m_value[1] = value;
    m_value[0] = value;
    m_params = value;
}

DrResMdoMat& DrResMdoMat::operator=(const DrResMdoMat& other) {
    m_color = other.m_color;
    m_alphaParam = other.m_alphaParam;
    pad_1C = other.pad_1C;
    return *this;
}

void DrResMdoMat::setColor(float r, float g, float b, float a) {
    m_color.r = r;
    m_color.g = g;
    m_color.b = b;
    m_color.a = a;
}

void DrResMdoMat::setAlpha(float alpha) {
    m_color.a = alpha;
}

void DrResMdoMat::setName(const char* name) {
    m_name = name;
}

DrResQueryAcc::DrResQueryAcc() : m_query(nullptr) {}

void DrResQueryAcc::releaseQuery() {
    if (m_query != nullptr) {
        m_query->m_user = nullptr;
        m_query = nullptr;
    }
}

int DrResQueryObj::getOccZPassCount() {
    if (m_flags & (4 << DrMan::s_nTriIdx)) {
        return m_query.getQueryPixel();
    }
    return 0;
}

DrResQueryObj::DrResQueryObj() : m_next(nullptr), m_prev(nullptr), m_user(nullptr), m_userWork(nullptr), m_flags(0) {}

DrResQueryObj::~DrResQueryObj() {
    m_query.release();
}

bool DrResQueryObj::update() {
    if (m_user != nullptr) {
        if (m_flags & 2) {
            if (m_flags & 1) {
                m_flags &= ~1;
                return false;
            }
            m_user->m_query = nullptr;
        } else {
            if (m_flags & 1) {
                m_flags &= ~1;
                return false;
            }
            m_flags = 2;
            return false;
        }
    } else if (m_flags & 1) {
        m_flags &= ~3;
        return false;
    }
    m_flags = 0;
    m_user = nullptr;
    m_userWork = nullptr;
    return true;
}

void DrResQueryObj::begin() {
    m_query.beginQuery();
    m_flags |= 4 << DrMan::s_nTriIdx;
}

void DrResQueryObj::end() {
    m_query.endQuery();
}

DrResUseQueryObj::DrResUseQueryObj() : m_pixel(0) {}

DrResUseQueryObj::~DrResUseQueryObj() {
    if (m_query != nullptr) {
        m_query->m_user = nullptr;
        m_query = nullptr;
    }
}

void DrResUseQueryObj::update() {
    if (m_query != nullptr) {
        m_pixel = m_query->getOccZPassCount();
    } else {
        m_pixel = 0;
    }
}

void DrResUseQueryObj::end() {
    if (m_query != nullptr) {
        m_query->end();
    }
}

void DrResUseQueryObj::begin(DrPixlOccQuery* occ) {
    DrResQueryObj* query = m_query;
    if (query == nullptr) {
        query = occ->createObj();
        if (query == nullptr) {
            return;
        }
        m_query = query;
        query->m_user = this;
    }
    query->m_flags |= 1;
    query->begin();
}

// Proposed name, not the original's: the symbols leave it unnamed (lbl_71009B5700). The min filter of each
// DrPixlMdlSampler setting (setupSampler and setup).
static const unsigned char s_mdlMinFilter[4] = {2, 3, 4, 5};

DrResMdoSampler::DrResMdoSampler(const unsigned char* data)
    : m_pPrev(nullptr), m_pNext(nullptr), m_data(data), pad_18(1), m_samplerBuf(nullptr), m_samplerNum(0) {
    setupSampler(data);
}

void DrResMdoSampler::setupSampler(const unsigned char* data) {
    if (m_samplerBuf != nullptr) {
        for (int i = 0; i < m_samplerNum; i++) {
            m_samplers[i].~CGLibSampler();
        }
        if (m_samplerBuf != nullptr) {
            mtl::MemManager::deallocate(m_samplerBuf, 0, false);
            m_samplerBuf = nullptr;
        }
    }
    DrPixlMdlSampler* mdl = DrMan::get()->m_pMdlSampler;
    const Data* head = reinterpret_cast<const Data*>(data);
    const Entry* entry = reinterpret_cast<const Entry*>(data + head->m_ofs);
    m_samplerNum = head->m_num;
    void* buf = mtl::MemManager::allocate(DrMan::getIns()->m_resHandle,
                                          m_samplerNum * (sizeof(grlib::CGLibSampler) + sizeof(float)), 4, "no name", 0);
    m_samplerBuf = buf;
    m_samplers = static_cast<grlib::CGLibSampler*>(buf);
    m_lods = reinterpret_cast<float*>(m_samplers + m_samplerNum);
    for (int i = 0; i < m_samplerNum; i++, entry++) {
        new (&m_samplers[i]) grlib::CGLibSampler();
        unsigned int flags = entry->m_flags;
        if (flags & 0x80) {
            m_samplers[i].initSampler(static_cast<GrlTexClamp>(2), static_cast<GrlTexMagFilterType>(1));
            m_samplers[i].setClamp(static_cast<GrlTexClamp>(0), static_cast<GrlTexClamp>(0), static_cast<GrlTexClamp>(0));
        } else if (flags & 0x20) {
            m_samplers[i].initSampler(static_cast<GrlTexClamp>(2), static_cast<GrlTexMagFilterType>(1));
            m_samplers[i].setClamp(static_cast<GrlTexClamp>(2), static_cast<GrlTexClamp>(2), static_cast<GrlTexClamp>(2));
        } else {
            m_samplers[i].initSampler(static_cast<GrlTexClamp>(2), static_cast<GrlTexMagFilterType>(1));
            GrlTexClamp clampS;
            if (entry->m_flags & 1) {
                clampS = static_cast<GrlTexClamp>(0);
            } else if (entry->m_flags & 4) {
                clampS = static_cast<GrlTexClamp>(1);
            } else {
                clampS = static_cast<GrlTexClamp>(2);
            }
            GrlTexClamp clampT;
            if (entry->m_flags & 2) {
                clampT = static_cast<GrlTexClamp>(0);
            } else if (entry->m_flags & 8) {
                clampT = static_cast<GrlTexClamp>(1);
            } else {
                clampT = static_cast<GrlTexClamp>(2);
            }
            m_samplers[i].setClamp(clampS, clampT, static_cast<GrlTexClamp>(2));
            m_lods[i] = entry->m_lod;
            if (entry->m_flags & 0x40) {
                if (entry->m_flags & 0x10) {
                    m_samplers[i].setFilter(static_cast<GrlTexMagFilterType>(0), static_cast<GrlTexMinFilterType>(0),
                                            static_cast<GrlTexTexAnisoRatio>(0));
                } else {
                    m_samplers[i].setFilter(static_cast<GrlTexMagFilterType>(1), static_cast<GrlTexMinFilterType>(1),
                                            static_cast<GrlTexTexAnisoRatio>(0));
                }
            } else {
                if (entry->m_flags & 0x10) {
                    m_samplers[i].setFilter(static_cast<GrlTexMagFilterType>(0), static_cast<GrlTexMinFilterType>(2),
                                            static_cast<GrlTexTexAnisoRatio>(0));
                } else {
                    m_samplers[i].setFilter(static_cast<GrlTexMagFilterType>(1),
                                            static_cast<GrlTexMinFilterType>(s_mdlMinFilter[mdl->m_cur.m_value1]),
                                            static_cast<GrlTexTexAnisoRatio>(mdl->m_cur.m_value0));
                }
                if (m_lodBias != 0.0f) {
                    m_samplers[i].setLOD(m_lodBias);
                } else if (mdl->m_cur.m_flag) {
                    int lod = m_lods[i] * 2.001f;
                    m_samplers[i].setLOD(lod * 0.5f);
                }
            }
        }
        m_samplers[i].updateData();
    }
}

DrResMdoSampler::~DrResMdoSampler() {
    if (m_samplerBuf != nullptr) {
        for (int i = 0; i < m_samplerNum; i++) {
            m_samplers[i].~CGLibSampler();
        }
        if (m_samplerBuf != nullptr) {
            mtl::MemManager::deallocate(m_samplerBuf, 0, false);
            m_samplerBuf = nullptr;
        }
    }
}

void DrResMdoSampler::setup() {
    DrPixlMdlSampler* mdl = DrMan::get()->m_pMdlSampler;
    for (int i = 0; i < m_samplerNum; i++) {
        if (!m_samplers[i].m_params.m_magFilter || m_samplers[i].m_params.m_minFilter < 2) {
            continue;
        }
        bool lod = false;
        if (!mdl->m_cur.m_flag && m_samplers[i].m_params.m_lod != 0.0f) {
            lod = true;
        }
        int aniso = mdl->m_cur.m_value0;
        unsigned int minFilter = s_mdlMinFilter[mdl->m_cur.m_value1];
        if (minFilter != m_samplers[i].m_params.m_minFilter || aniso != m_samplers[i].m_params.m_aniso || lod) {
            m_samplers[i].setFilter(static_cast<GrlTexMagFilterType>(1), static_cast<GrlTexMinFilterType>(minFilter),
                                    static_cast<GrlTexTexAnisoRatio>(aniso));
            if (!mdl->m_cur.m_flag) {
                m_samplers[i].setLOD(0.0f);
            }
            m_samplers[i].updateData();
        }
    }
}

float DrResMdoSampler::fn_7100895C50() const {
    return m_lodBias;
}

DrResOccUniformObj::DrResOccUniformObj(DrMan* man, int max) : m_max(max), m_cnt(0), m_buf(nullptr) {
    int size = m_max * 0x40;
    m_buf = m_matTbl = static_cast<mm::Mat44*>(mtl::MemManager::allocate(man->m_allocHandle, size, 0x10, "no name", 0));
}

DrResOccUniformObj::~DrResOccUniformObj() {
    if (m_buf != nullptr) {
        mtl::MemManager::deallocate(m_buf, 0, false);
        m_buf = nullptr;
    }
}

void DrResOccUniformObj::begin() {
    m_cnt = 0;
}

void DrResOccUniformObj::end() {}

mm::Mat44* DrResOccUniformObj::getMatTbl() {
    if (m_max <= m_cnt) {
        return nullptr;
    }
    // Switch 2 stores the count before it reads m_matTbl (Switch 1: &m_matTbl[m_cnt++])
    int idx = m_cnt;
    m_cnt++;
    return &m_matTbl[idx];
}

DrResMdoSeamWrkInst::MdlInfo* DrResMdoSeamWrkInst::getMdlInfo() {
    if (m_mdlCnt < m_mdlNum) {
        return &m_mdlInfo[m_mdlCnt++];
    }
    return nullptr;
}

void DrResMdoSeamWrkInst::callShadowCacheInstUpdate(unsigned long mask) {
    for (unsigned long i = 0; i < 36; i++) {
        if ((1UL << i) & mask) {
            for (int j = 0; j < m_posInstNum; j++) {
                DrResMdoSeamWrkPosInst* pos = m_posInstList[j];
                if (pos->m_shadowCacheBufSize != 0) {
                    memset(pos->m_shadowCacheBuf[i], 0, pos->m_shadowCacheBufSize);
                }
            }
        }
    }
    m_shadowCacheDone &= ~mask;
}

bool DrResMdoSeamWrkInst::seachShadowInstMapRender(DrPixlShadowCacheObj& cache, DrMdoCtlSeamInstMap* ctl) {
    if ((m_mapEntry->m_flags & 1) || (m_shadowCacheDone & cache.m_cacheBit)) {
        return false;
    }
    if (!(m_header->m_flags & 4)) {
        m_shadowRange = DrPixlShadowCacheMan::SHADOW_CHECK_RANGE_TBL[static_cast<unsigned int>(cache.m_level)];
        bool hit = false;
        if (cache.m_level != 0 && (cache.m_flags & 8)) {
            m_shadowRange = 2.0f;
            hit = true;
        }
        m_curPosInst = m_posInstList[0];
        m_curShadowCacheBuf = m_curPosInst->m_shadowCacheBufSize != 0
                                  ? m_curPosInst->m_shadowCacheBuf[static_cast<unsigned int>(cache.m_cacheIdx)]
                                  : nullptr;
        const DrResMdoSeamWrkPosInst::BaseData* base = m_baseData;
        for (int i = 0; i < base->m_treeNum; i++) {
            hit |= seachShadowInstMapRenderChild(
                cache, ctl, reinterpret_cast<const MdsPosRangeTreeData*>(m_curPosInst->m_tbl18) + i);
        }
        for (int j = 1; j < m_posInstNum; j++) {
            m_curPosInst = m_posInstList[j];
            m_curShadowCacheBuf = m_curPosInst->m_shadowCacheBufSize != 0
                                      ? m_curPosInst->m_shadowCacheBuf[static_cast<unsigned int>(cache.m_cacheIdx)]
                                      : nullptr;
            const DrResMdoSeamWrkPosInst::EtcData* data =
                reinterpret_cast<const DrResMdoSeamWrkPosInst::EtcData*>(m_curPosInst->m_data);
            for (int i = 0; i < data->m_treeNum; i++) {
                hit |= seachShadowInstMapRenderChild(
                    cache, ctl, reinterpret_cast<const MdsPosRangeTreeData*>(m_curPosInst->m_tbl18) + i);
            }
        }
        if (hit) {
            return true;
        }
    }
    m_shadowCacheDone |= cache.m_cacheBit;
    return false;
}

bool DrResMdoSeamWrkInst::chankRenderMdl(const MdsPosRangeTreeData* tree, MdoArgSeamInst& arg) {
    mm::Vec3 d = const_cast<DrCalcViewWork*>(m_viewWork)->fn_71007B4740(0) - tree->center();
    if (d.dot(d) > tree->m_distSq) {
        return false;
    }
    if (!m_viewWork->m_clipPlane.clipTest(tree->center(), tree->m_radius)) {
        return false;
    }
    bool rendered = false;
    unsigned int childNum = tree->m_childNum;
    if (childNum != 0) {
        const unsigned short* child = tree->childTbl(m_curPosInst->m_data);
        for (unsigned int i = childNum; i != 0;) {
            bool hit = chankRenderMdl(
                reinterpret_cast<const MdsPosRangeTreeData*>(m_curPosInst->m_tbl18) + *child++, arg);
            i--;
            rendered |= hit;
        }
    }
    if (tree->m_mdlNum != 0) {
        rendered |= clipRenderMdl(tree, arg);
    }
    return rendered;
}

void DrResMdoSeamWrkInst::seachDefShadowInstMapRender(DrPixlShadowObj* shadow, DrMdoCtlSeamInstMap* ctl) {
    if ((m_mapEntry->m_flags & 1) || (m_header->m_flags & 4)) {
        return;
    }
    m_curPosInst = m_posInstList[0];
    const DrResMdoSeamWrkPosInst::BaseData* base = m_baseData;
    for (int i = 0; i < base->m_treeNum; i++) {
        seachDefShadowInstMapRenderChild(shadow, ctl,
                                         reinterpret_cast<const MdsPosRangeTreeData*>(m_curPosInst->m_tbl18) + i);
    }
    for (int j = 1; j < m_posInstNum; j++) {
        m_curPosInst = m_posInstList[j];
        const DrResMdoSeamWrkPosInst::EtcData* data =
            reinterpret_cast<const DrResMdoSeamWrkPosInst::EtcData*>(m_curPosInst->m_data);
        for (int i = 0; i < data->m_treeNum; i++) {
            seachDefShadowInstMapRenderChild(shadow, ctl,
                                             reinterpret_cast<const MdsPosRangeTreeData*>(m_curPosInst->m_tbl18) + i);
        }
    }
}

mm::Mat44* DrResOccUniformObj::getMatTbl(int idx) {
    return m_matTbl + idx;
}


DrResEtcUniformObj::DrResEtcUniformObj(DrMan* man, int entryMax, int size, int matMax)
    : m_entryMax(entryMax), m_entryCnt(0), m_used(0), m_matMax(matMax), m_buf(nullptr) {
    int allocSize = (m_entryMax << 3) + (m_matMax << 6);
    void* buf = mtl::MemManager::allocate(man->m_allocHandle, allocSize, 0x10, "no name", 0);
    m_buf = buf;
    m_entry = static_cast<Entry*>(buf);
    m_matTbl = reinterpret_cast<mm::Mat44*>(static_cast<unsigned char*>(buf) + (m_entryMax << 3));
    m_size = size;
    m_block.setup(size);
}

DrResEtcUniformObj::~DrResEtcUniformObj() {
    m_block.release();
    if (m_buf != nullptr) {
        mtl::MemManager::deallocate(m_buf, 0, false);
        m_buf = nullptr;
    }
}

void DrResEtcUniformObj::begin() {
    m_entryCnt = 0;
    m_used = 0;
}

void DrResEtcUniformObj::end() {
    if (m_used != 0) {
        m_block.updateData(0, m_used);
    }
}

void DrResEtcUniformObj::setUniformBlock(short idx, unsigned int location) {
    m_block.setUniformBlock(location, m_entry[idx].ofs, m_entry[idx].size);
}

void DrResEtcUniformObj::setStorageBuffer(short idx, unsigned int location, unsigned int ofs) {
    m_block.setStorageBuffer(location, m_entry[idx].ofs + ofs, m_entry[idx].size - ofs);
}

unsigned char* DrResEtcUniformObj::createUniformBuff(int size) {
    int alignedSize = size + (0x100 - size % 0x100) % 0x100;
    unsigned char* buf = m_block.getBuff() + m_used;
    m_entry[m_entryCnt].ofs = m_used;
    m_entry[m_entryCnt].size = size;
    m_used += alignedSize;
    m_entryCnt++;
    return buf;
}

// the pixel count m_pixel is forced to while the camera is inside the box (the name is not the original's)
static const unsigned int c_fullPixel = 800000;

DrResClip::DrResClip() : m_flags(FLAG_INIT0 | FLAG_INIT1), m_holdCnt(0), m_pixel(0) {}

DrResClip::~DrResClip() {
    if (m_query != nullptr) {
        m_query->m_user = nullptr;
        m_query = nullptr;
    }
}

bool DrResClip::clipChk(DrCalcViewWork* view, const mm::Vec3& pos, const mm::Vec3& size, float radius, bool noOcc) {
    m_flags &= ~(FLAG_IN_FRUSTUM | FLAG_OUT_FRUSTUM);
    mm::Vec3 d = view->fn_71007B4740(0) - pos;
    float margin = view->m_near + 0.2f;
    if (size.x + margin >= mm::fabs(d.x) && margin + size.y >= mm::fabs(d.y) && margin + size.z >= mm::fabs(d.z)) {
        m_flags = (m_flags & ~(FLAG_INIT0 | FLAG_INIT1)) | FLAG_SKIP0 | FLAG_SKIP1 | FLAG_SKIP2 | FLAG_VISIBLE |
                  FLAG_FULL_PIXEL;
        m_pixel = c_fullPixel;
        m_holdCnt = 4;
        return false;
    }
    if (!view->m_clipPlane.clipTest(&pos.x, &size.x)) {
        m_pixel = 0;
        m_flags = (m_flags & ~(FLAG_VISIBLE | FLAG_INIT0 | FLAG_INIT1 | FLAG_FULL_PIXEL)) | FLAG_SKIP0 | FLAG_SKIP1 |
                  FLAG_SKIP2 | FLAG_OUT_FRUSTUM;
        return true;
    }
    m_flags |= FLAG_IN_FRUSTUM;
    if (noOcc) {
        if (m_flags & FLAG_FULL_PIXEL) {
            m_pixel = c_fullPixel;
        }
        m_flags = (m_flags & ~(FLAG_INIT0 | FLAG_INIT1)) | FLAG_SKIP0 | FLAG_SKIP1 | FLAG_SKIP2 | FLAG_VISIBLE;
        m_holdCnt = 3;
        return false;
    }
    if (m_flags & (FLAG_SKIP0 | FLAG_SKIP1 | FLAG_SKIP2)) {
        if (m_flags & FLAG_FULL_PIXEL) {
            m_pixel = c_fullPixel;
        }
        if (m_flags & FLAG_SKIP0) {
            m_flags &= ~FLAG_SKIP0;
        } else if (m_flags & FLAG_SKIP1) {
            m_flags &= ~FLAG_SKIP1;
        } else if (m_flags & FLAG_SKIP2) {
            m_flags &= ~(FLAG_SKIP2 | FLAG_FULL_PIXEL);
        }
        return false;
    }
    if (m_flags & (FLAG_INIT0 | FLAG_INIT1)) {
        if (m_flags & FLAG_INIT0) {
            m_flags &= ~FLAG_INIT0;
        } else {
            m_flags &= ~FLAG_INIT1;
        }
        m_flags &= ~(FLAG_VISIBLE | FLAG_FULL_PIXEL);
        m_pixel = 0;
        return false;
    }
    if (m_query != nullptr && (m_query->m_flags & (4 << DrMan::s_nTriIdx))) {
        m_pixel = m_query->m_query.getQueryPixel();
    } else {
        m_pixel = 0;
    }
    if (m_pixel == 0) {
        if (!(m_flags & FLAG_VISIBLE)) {
            return true;
        }
        if (m_holdCnt-- < 0) {
            m_flags &= ~FLAG_VISIBLE;
            m_holdCnt = 0;
            return true;
        }
        return false;
    }
    m_flags |= FLAG_VISIBLE;
    m_holdCnt = 5;
    return false;
}

bool DrResClip::clipChkOccOff(DrCalcViewWork* view, const mm::Vec3& pos, float radius) {
    m_flags &= ~(FLAG_IN_FRUSTUM | FLAG_INIT0 | FLAG_INIT1 | FLAG_OUT_FRUSTUM);
    m_pixel = 0;
    mm::Vec3 d = view->fn_71007B4740(0) - pos;
    if (d.dot(d) <= radius * radius) {
        m_flags = (m_flags & ~FLAG_VISIBLE) | FLAG_SKIP0 | FLAG_SKIP1 | FLAG_SKIP2;
        return false;
    }
    if (view->m_clipPlane.clipTest(pos, radius)) {
        return false;
    }
    m_flags = 0;
    return true;
}

DrResMpfSampler::DrResMpfSampler(const MdsMpfMatInfoHeader* header) : m_sampler() {
    setupSampler(header);
}

// Switch 2 keeps samplerRelease out of line: the destructor is one branch to it
DrResMpfSampler::~DrResMpfSampler() {
    samplerRelease();
}

void DrResMpfSampler::setupSampler(const MdsMpfMatInfoHeader* header) {
    samplerRelease();
    for (int i = 0; i < 3; i++) {
        m_sampler[i] = new (DrMan::getIns()->m_resHandle, nullptr, 0) grlib::CGLibSampler;
        unsigned short flags;
        switch (i) {
        case 0:
            flags = header->m_samplerFlags0;
            break;
        case 1:
            flags = header->m_samplerFlags1;
            break;
        case 2:
            flags = header->m_samplerFlags2;
            break;
        default:
            flags = 0;
            break;
        }
        m_sampler[i]->initSampler(static_cast<GrlTexClamp>(2), static_cast<GrlTexMagFilterType>(1));
        // bit 0/1: s/t clamp 0, else 2 (1 with bit 2/3)
        GrlTexClamp clampS = static_cast<GrlTexClamp>((flags & 1) ? 0 : 2 - ((flags >> 2) & 1));
        GrlTexClamp clampT = static_cast<GrlTexClamp>((flags & 2) ? 0 : 2 - ((flags >> 3) & 1));
        m_sampler[i]->setClamp(clampS, clampT, static_cast<GrlTexClamp>(2));
        if (flags & 0x10) {
            m_sampler[i]->setFilter(static_cast<GrlTexMagFilterType>(0), static_cast<GrlTexMinFilterType>(2),
                                    static_cast<GrlTexTexAnisoRatio>(0));
        } else {
            m_sampler[i]->setFilter(static_cast<GrlTexMagFilterType>(1), static_cast<GrlTexMinFilterType>(5),
                                    static_cast<GrlTexTexAnisoRatio>(0));
        }
        m_sampler[i]->updateData();
    }
}

void DrResMpfSampler::samplerRelease() {
    for (int i = 0; i < 3; i++) {
        if (m_sampler[i] != nullptr) {
            delete m_sampler[i];
            m_sampler[i] = nullptr;
        }
    }
}

DrPixlToonGrad::DrPixlToonGrad(DrMan* drMan) {
    m_update = true;
    m_drMan = drMan;
    for (int i = 0; i < 2; i++) {
        m_gradTarget[i] = new (m_drMan->m_workHandle, nullptr, 0) DrPixlRenderTarget(m_drMan);
        m_gradTarget[i]->setTextureInfo(512.0f, 256.0f, static_cast<GrlSurfaceFormat>(0x25), false, 0);
        m_darkGradTarget[i] = new (m_drMan->m_workHandle, nullptr, 0) DrPixlRenderTarget(m_drMan);
        m_darkGradTarget[i]->setTextureInfo(512.0f, 256.0f, static_cast<GrlSurfaceFormat>(0x25), false, 0);
    }
}

DrPixlToonGrad::~DrPixlToonGrad() {
    for (int i = 0; i < 2; i++) {
        if (m_gradTarget[i] != nullptr) {
            delete m_gradTarget[i];
            m_gradTarget[i] = nullptr;
        }
        if (m_darkGradTarget[i] != nullptr) {
            delete m_darkGradTarget[i];
            m_darkGradTarget[i] = nullptr;
        }
    }
}

grlib::CGLibTextureBuffer& DrPixlToonGrad::getGradTex() const {
    return *m_gradTarget[DrMan::s_nDblIdx]->m_pTexture;
}

grlib::CGLibTextureBuffer& DrPixlToonGrad::getDarkGradTex() const {
    return *m_darkGradTarget[DrMan::s_nDblIdx]->m_pTexture;
}

DrResEtcTexList::~DrResEtcTexList() {
    releaseTexture();
}

// 1.0.0 has it out of line (0x7100868D70); 3.0.1 keeps only the copy inlined into the destructor
void DrResEtcTexList::releaseTexture() {
    if (m_buf != nullptr) {
        for (int i = 0; i < m_num; i++) {
            m_texture[i].~CGLibTextureBuffer();
        }
        if (m_buf != nullptr) {
            mtl::MemManager::deallocate(m_buf, 0, false);
            m_buf = nullptr;
        }
        m_texture = nullptr;
        m_num = 0;
    }
}

void DrResEtcTexList::release() {
    m_flags |= 1;
}

grlib::CGLibTextureBuffer* DrResEtcTexList::getTextureID(unsigned int id) {
    if (m_flags & 1) {
        return nullptr;
    }
    const Entry* entry =
        reinterpret_cast<const Entry*>(reinterpret_cast<const unsigned char*>(m_header) + m_header->m_entryOfs);
    for (int i = 0; i < m_num; i++, entry++) {
        if (entry->m_id == id) {
            return &m_texture[i];
        }
    }
    return nullptr;
}

DrMdoGrpList::DrMdoGrpList()
    : m_addLists(), m_entryList(), m_createList(), m_delList(), m_reservedList(), m_listMax(0), m_pListBuf(nullptr) {}

DrMdoGrpList::~DrMdoGrpList() { fn_7100871320(); }

void DrMdoGrpList::fn_7100871780(unsigned int listNum) {
    fn_7100871320();
    int num = listNum;
    if (num < 0) {
        num = 1;
    }
    if (num > 0xFF) {
        num = 0xFF;
    }
    m_listMax = num;
    m_listNum = 0;
    m_pListBuf = mtl::MemManager::allocate(DrMan::getIns()->m_resHandle, m_listMax * sizeof(MdlList) + m_listMax * sizeof(MdlList*),
                                           0x10, "no name", 0);
    m_pLists = static_cast<MdlList*>(m_pListBuf);
    m_ppList = reinterpret_cast<MdlList**>(m_pLists + m_listMax);
    for (long i = 0; i < m_listMax; i++) {
        m_pLists[i] = MdlList();
    }
    m_delList = MdlList();
    m_createList = MdlList();
    m_entryList = MdlList();
    m_addLists[1] = MdlList();
    m_addLists[0] = MdlList();
}

void DrMdoGrpList::fn_7100871320() {
    for (long i = 0; i < m_listMax; i++) {
        MdlList& list = m_pLists[i];
        DrMdlBase* obj = list.m_pTop;
        while (obj != nullptr) {
            DrMdlBase* next = list.erase(obj);
            if (obj->m_dispFlags & 0x2000) {
                DrMan::get()->m_mdlMan->fn_71007D3980(obj);
            } else {
                m_delList.pushBack(obj);
            }
            obj = next;
        }
    }
    DrMdlBase* obj = m_entryList.m_pTop;
    while (obj != nullptr) {
        DrMdlBase* next = m_entryList.erase(obj);
        if (obj->m_dispFlags & 0x2000) {
            DrMan::get()->m_mdlMan->fn_71007D3980(obj);
        } else {
            m_delList.pushBack(obj);
        }
        obj = next;
    }
    obj = m_createList.m_pTop;
    while (obj != nullptr) {
        DrMdlBase* next = m_createList.erase(obj);
        if (obj->m_dispFlags & 0x2000) {
            DrMan::get()->m_mdlMan->fn_71007D3980(obj);
        } else {
            m_delList.pushBack(obj);
        }
        obj = next;
    }
    for (long i = 0; i < m_listMax; i++) {
        m_pLists[i].deleteAll();
    }
    m_entryList.deleteAll();
    m_createList.deleteAll();
    m_addLists[0].deleteAll();
    m_addLists[1].deleteAll();
    m_delList.deleteAll();
    if (m_pListBuf != nullptr) {
        mtl::MemManager::deallocate(m_pListBuf, 0, false);
        m_pListBuf = nullptr;
    }
    m_listMax = 0;
    m_listNum = 0;
}

void DrMdoGrpList::fn_7100871850(DrMdlBase* obj, int listIdx) {
    obj->m_listIdx = listIdx < m_listMax ? listIdx : m_listMax - 1;
    m_entryList.pushBack(obj);
}

DrMdlObj* DrMdoGrpList::fn_7100871890(const void* res, const char* name, int value, int listIdx) {
    DrMdlBase* obj = DrMan::get()->m_mdlMan->fn_71007D38C0(res, name, value);
    if (obj != nullptr) {
        obj->m_listIdx = listIdx < m_listMax ? listIdx : m_listMax - 1;
        obj->fn_71007D4920(nullptr, 0);
        m_createList.pushBack(obj);
    }
    return static_cast<DrMdlObj*>(obj);
}

void DrMdoGrpList::fn_7100871FA0() {
    fn_7100871B20();
    for (long i = 0; i < m_listNum; i++) {
        for (DrMdlBase* obj = m_ppList[i]->m_pTop; obj != nullptr; obj = obj->m_pNext) {
            obj->dispOffUpdate();
        }
    }
}

void DrMdoGrpList::fn_7100872040(unsigned int mask) {
    for (long i = 0; i < m_listNum; i++) {
        for (DrMdlBase* obj = m_ppList[i]->m_pTop; obj != nullptr; obj = obj->m_pNext) {
            if ((obj->m_dispFlags & 1) && ((1 << obj->m_groups) & mask)) {
                obj->shadowRender();
            }
        }
    }
}

bool DrMdoGrpList::fn_7100872100(DrPixlShadowCacheObj& cacheObj, unsigned int mask) {
    for (long i = 0; i < m_listNum; i++) {
        for (DrMdlBase* obj = m_ppList[i]->m_pTop; obj != nullptr; obj = obj->m_pNext) {
            if ((obj->m_dispFlags & 1) && ((1 << obj->m_groups) & mask)) {
                if (!obj->shadowCacheRender(cacheObj)) {
                    return false;
                }
            }
        }
    }
    return true;
}

void DrMdoGrpList::fn_71008721E0(unsigned int mask) {
    for (long i = 0; i < m_listNum; i++) {
        for (DrMdlBase* obj = m_ppList[i]->m_pTop; obj != nullptr; obj = obj->m_pNext) {
            if ((1 << obj->m_groups) & mask) {
                obj->shadowCacheOnlyRender();
            }
        }
    }
}

void DrMdoGrpList::fn_7100872280(unsigned int mask) {
    for (long i = 0; i < m_listNum; i++) {
        for (DrMdlBase* obj = m_ppList[i]->m_pTop; obj != nullptr; obj = obj->m_pNext) {
            if ((obj->m_dispFlags & 1) && ((1 << obj->m_groups) & mask)) {
                obj->occRender();
            }
        }
    }
}

void DrMdoGrpList::fn_7100872340(unsigned long value) {
    for (long i = 0; i < m_listNum; i++) {
        for (DrMdlBase* obj = m_ppList[i]->m_pTop; obj != nullptr; obj = obj->m_pNext) {
            obj->callShadowCacheUpdate(value);
        }
    }
}

void DrMdoGrpList::fn_71008723E0(unsigned int) {
    for (long i = 0; i < m_listNum; i++) {
        for (DrMdlBase* obj = m_ppList[i]->m_pTop; obj != nullptr; obj = obj->m_pNext) {
            DrMdoCtlNom* nom = static_cast<DrMdoCtlNom*>(obj);
            if (nom->m_stateFlags & 0x80) {
                nom->callNomSetupRender();
            }
        }
    }
}

void DrMdoGrpList::fn_7100872480(unsigned int) {
    for (long i = 0; i < m_listNum; i++) {
        for (DrMdlBase* obj = m_ppList[i]->m_pTop; obj != nullptr; obj = obj->m_pNext) {
            DrMdoCtlNom* nom = static_cast<DrMdoCtlNom*>(obj);
            if (nom->m_stateFlags & 0x80) {
                nom->callZSortNomZpreePassRender();
            }
        }
    }
}

void DrMdoGrpList::fn_7100872520(unsigned int) {
    for (long i = 0; i < m_listNum; i++) {
        for (DrMdlBase* obj = m_ppList[i]->m_pTop; obj != nullptr; obj = obj->m_pNext) {
            DrMdoCtlNom* nom = static_cast<DrMdoCtlNom*>(obj);
            if (nom->m_stateFlags & 0x80) {
                nom->callZSortThicknessRenderFirst();
            }
        }
    }
}

void DrMdoGrpList::fn_71008725C0(unsigned int) {
    for (long i = 0; i < m_listNum; i++) {
        for (DrMdlBase* obj = m_ppList[i]->m_pTop; obj != nullptr; obj = obj->m_pNext) {
            DrMdoCtlNom* nom = static_cast<DrMdoCtlNom*>(obj);
            if (nom->m_stateFlags & 0x80) {
                nom->callZSortThicknessRenderSecond();
            }
        }
    }
}

void DrMdoGrpList::fn_7100872660(unsigned int) {
    for (long i = 0; i < m_listNum; i++) {
        for (DrMdlBase* obj = m_ppList[i]->m_pTop; obj != nullptr; obj = obj->m_pNext) {
            DrMdoCtlNom* nom = static_cast<DrMdoCtlNom*>(obj);
            if (nom->m_stateFlags & 0x80) {
                nom->callZSortNomRender();
            }
        }
    }
}

void DrMdoGrpList::fn_7100872700(unsigned int) {
    for (long i = 0; i < m_listNum; i++) {
        for (DrMdlBase* obj = m_ppList[i]->m_pTop; obj != nullptr; obj = obj->m_pNext) {
            DrMdoCtlNom* nom = static_cast<DrMdoCtlNom*>(obj);
            if (nom->m_stateFlags & 0x80) {
                nom->callZSortGBuffRender();
            }
        }
    }
}

void DrMdoGrpList::fn_71008727A0(unsigned int) {
    for (long i = 0; i < m_listNum; i++) {
        for (DrMdlBase* obj = m_ppList[i]->m_pTop; obj != nullptr; obj = obj->m_pNext) {
            DrMdoCtlNom* nom = static_cast<DrMdoCtlNom*>(obj);
            if (nom->m_stateFlags & 0x80) {
                nom->callZSortLightPrePassRender();
            }
        }
    }
}

void DrMdoGrpList::fn_7100872840(unsigned int) {
    for (long i = 0; i < m_listNum; i++) {
        for (DrMdlBase* obj = m_ppList[i]->m_pTop; obj != nullptr; obj = obj->m_pNext) {
            DrMdoCtlNom* nom = static_cast<DrMdoCtlNom*>(obj);
            if (nom->m_stateFlags & 0x80) {
                nom->callZSortNomAlphaRender();
            }
        }
    }
}

void DrMdoGrpList::fn_71008728E0(unsigned int) {
    for (long i = 0; i < m_listNum; i++) {
        for (DrMdlBase* obj = m_ppList[i]->m_pTop; obj != nullptr; obj = obj->m_pNext) {
            DrMdoCtlNom* nom = static_cast<DrMdoCtlNom*>(obj);
            if (nom->m_stateFlags & 0x80) {
                nom->callZSortNomSpAlphaRender();
            }
        }
    }
}

void DrMdoGrpList::fn_7100872980(unsigned int) {
    for (long i = 0; i < m_listNum; i++) {
        for (DrMdlBase* obj = m_ppList[i]->m_pTop; obj != nullptr; obj = obj->m_pNext) {
            DrMdoCtlNom* nom = static_cast<DrMdoCtlNom*>(obj);
            if (nom->m_stateFlags & 0x80) {
                nom->callZSortNomRefractionRender();
            }
        }
    }
}

DrGpuCheckObj::~DrGpuCheckObj() {
    m_query.release();
}

void DrGpuCheckObj::setPause(bool pause) {
    if (pause) {
        m_flags |= FLAG_PAUSE;
    } else {
        m_flags &= ~FLAG_PAUSE;
    }
}

void DrGpuCheckObj::release() {
    m_slotFlags[DrMan::s_nTriStockIdx] |= SLOT_RELEASE;
}

unsigned int DrGpuCheckObj::isDeleteCall() const {
    return (m_slotFlags[DrMan::s_nTriIdx] & SLOT_RELEASE) | (m_flags & FLAG_RELEASE);
}

void DrGpuCheckObj::render() {
    if (m_flags & FLAG_QUERY) {
        DrGpuCheckRender* check = DrMan::get()->m_mdlMan->m_gpuCheckRender;
        m_query.beginQuery();
        if (m_flags & FLAG_CREATE) {
            check->render(m_instansOfs, 2);
        } else {
            check->render(m_instansOfs, 1);
        }
        m_query.endQuery();
        m_flags |= FLAG_QUERIED << DrMan::s_nDblStockIdx;
    }
}

bool DrGpuCheckObj::isRender() const {
    return (m_flags & FLAG_RENDER) != 0;
}



DrResFilterData::DrResFilterData(DrMan* drMan) : m_drMan(drMan) {
    m_curFilter = 0;
    m_texture = nullptr;
    m_texNum = 0;
    for (int i = 0; i < 4; i++) {
        m_filter[i].reset();
    }
}

DrResFilterData::~DrResFilterData() {
    if (m_texNum != 0) {
        for (int i = 0; i < m_texNum; i++) {
            m_texture[i].~CGLibTextureBuffer();
        }
        if (m_texture != nullptr) {
            mtl::MemManager::deallocate(m_texture, 0, false);
            m_texture = nullptr;
        }
        m_texNum = 0;
    }
}

void DrResFilterData::setFilterData(const void* data) {
    if (m_texNum != 0) {
        for (int i = 0; i < m_texNum; i++) {
            m_texture[i].~CGLibTextureBuffer();
        }
        if (m_texture != nullptr) {
            mtl::MemManager::deallocate(m_texture, 0, false);
            m_texture = nullptr;
        }
        m_texNum = 0;
    }
    const Data* head = static_cast<const Data*>(data);
    unsigned int size = head->m_texNum * sizeof(grlib::CGLibTextureBuffer);
    m_texture = static_cast<grlib::CGLibTextureBuffer*>(
        mtl::MemManager::allocate(m_drMan->m_allocHandle, size, 0x10, "no name", 0));
    m_texNum = head->m_texNum;
    const Entry* entry = reinterpret_cast<const Entry*>(static_cast<const unsigned char*>(data) + head->m_texOfs);
    m_entries = entry;
    for (int i = 0; i < head->m_texNum; i++) {
        new (&m_texture[i]) grlib::CGLibTextureBuffer();
        grlib::CGLibTexture::createTextureImagePtrs(m_texture[i], static_cast<const unsigned char*>(data) + entry->m_imageOfs,
                                                    entry->m_imageSize, false, nullptr, true);
        entry++;
    }
    for (int i = 0; i < 4; i++) {
        m_filter[i].reset();
        for (int j = 0; j < 4; j++) {
            m_filter[i].m_tex[j] = m_texture;
        }
    }
}

grlib::CGLibTextureBuffer* DrResFilterData::findFilterTexture(unsigned int id) const {
    for (int i = 0; i < m_texNum; i++) {
        if (m_entries[i].m_id == id) {
            return &m_texture[i];
        }
    }
    return m_texture;
}

DrGpuCheckBase* DrGpuCheckBase::createEffGpuCheckObj(int type) {
    return DrMan::get()->m_mdlMan->createEffGpuCheckObj(type);
}

DrGpuCheckRender::DrGpuCheckRender() {
    m_uniform.setup(0x80);
}

DrGpuCheckRender::~DrGpuCheckRender() {}

void DrGpuCheckRender::beginUpdate() {
    m_viewWork = DrMan::get()->m_calcMan->m_pViewWork;
    m_instans = DrMan::get()->m_mdlMan->m_vertexMan->m_instans;
    m_instansBuff = static_cast<mm::Vec4*>(m_instans->getNextInstansBuff());
    m_instansOfs = m_instansStart = m_instans->m_offset;
    m_mode = 1;
}

void DrGpuCheckRender::endUpdate() {
    if (m_instansStart != m_instansOfs) {
        m_instans->m_offset += m_instansOfs - m_instansStart;
    }
}

void DrGpuCheckRender::beginRender(bool clear) {
    DrMan::get()->m_pixlMan->depCheckBegin(clear);
    m_viewWork = DrMan::get()->m_calcMan->m_pViewWork;
    m_shdList = DrMan::get()->m_shdMan->m_dataList;
    DrShdDataObj* shd = m_shdList->getSelectShdObj(8);
    m_declOfs = shd->getDeclarationOfs("EFFMODE");
    m_shdList->bindShdDepthCheck();
    shd->setDeclarationIdx(m_declOfs, 1);
    m_mode = 1;
    shd->setupShader(0u);
    unsigned int staticOfs = shd->getCurrentShader().getUniformBlockOfs("U_Static");
    m_viewWork->m_staticBlock.setUniformBlock(staticOfs);
    float* buf = reinterpret_cast<float*>(m_uniform.getBuff());
    grlib::ShdMat44TransposeMat34(buf, m_viewWork->m_view);
    grlib::ShdMat44TransposeMat44(buf + 12, m_viewWork->m_proj);
    float width = static_cast<float>(DrMan::get()->m_curViewInfo->m_captureWidth);
    float height = static_cast<float>(DrMan::get()->m_curViewInfo->m_captureHeight);
    float invX = 1.0f / m_viewWork->m_proj.m[0][0];
    float invY = 1.0f / m_viewWork->m_proj.m[1][1];
    buf[30] = 0.0f;
    buf[31] = 0.0f;
    buf[28] = (invX / width) * 0.5f;
    buf[29] = (invY / height) * 0.5f;
    m_uniform.updateData();
    m_uniform.setUniformBlock(shd->getCurrentShader().getUniformBlockOfs("U_Sub"));
}

void DrGpuCheckRender::endRender() {
    DrMan::get()->m_pixlMan->depCheckEnd();
}

void DrGpuCheckRender::render(unsigned int ofs, int mode) {
    if (m_mode != mode) {
        DrShdDataObj* shd = m_shdList->getSelectShdObj(8);
        shd->setDeclarationIdx(m_declOfs, mode);
        shd->setupShader(0u);
        if (mode == 1) {
            m_shdList->bindShdDepthCheck();
        } else {
            m_shdList->bindShdBoxVertex();
        }
        m_mode = mode;
    }
    grlib::CGLibCtlVertex::setInstanceVertex(*m_instans, 0x10, ofs, 1, 1);
    if (mode == 1) {
        m_shdList->renderQuads();
    } else {
        m_shdList->renderBox();
    }
}

// 0x3DCCCCCE: three frames of 1/30 s (3 * (1/30) rounds up from 0.1)
DrGpuCheckObj::DrGpuCheckObj(int type, bool eff)
    : m_type(type), m_query(), m_instansOfs(0), m_flags(0),
      m_pos{mm::Vec4(0.0f, 0.0f, 0.0f, 1.0f), mm::Vec4(0.0f, 0.0f, 0.0f, 1.0f), mm::Vec4(0.0f, 0.0f, 0.0f, 1.0f)},
      m_worldPos(0.0f, 0.0f, 0.0f, 1.0f), m_slotFlags(), m_holdTime(3 * (1.0f / 30.0f)), m_waitTime(0.0f) {
    if (eff) {
        m_flags = FLAG_CREATE;
    }
}

void DrGpuCheckObj::setPos(const mm::Vec3& pos, float radius) {
    // the index is read again after the flag byte's store (the original's reload)
    m_slotFlags[DrMan::s_nTriStockIdx] |= SLOT_POS;
    mm::Vec3 p(pos);
    mm::Vec4& dst = m_pos[DrMan::s_nTriStockIdx];
    dst.x = p.x;
    dst.y = p.y;
    dst.z = p.z;
    dst.w = radius;
}

void DrGpuCheckObj::setWorldPos(const mm::Vec3& pos, float radius) {
    mm::Vec3 p(pos);
    m_worldPos.x = p.x;
    m_worldPos.y = p.y;
    m_worldPos.z = p.z;
    m_worldPos.w = radius;
    // Switch 2 takes the current view work here when beginUpdate has not set it yet
    DrGpuCheckRender* check = DrMan::get()->m_mdlMan->m_gpuCheckRender;
    if (check->m_viewWork == nullptr) {
        check->m_viewWork = DrMan::get()->m_calcMan->m_pViewWork;
    }
    if (check->m_viewWork->m_gpuCheckAllVisible) {
        m_holdTime = 3 * (1.0f / 30.0f);
        m_flags |= FLAG_RENDER;
    }
}



DrStmReadCheck::DrStmReadCheck(const char* name) : m_mode(0), m_flags(0) {
    m_list = DrMan::get()->m_texStreamMan->createTexStmListObj(name);
}

DrStmReadCheck::~DrStmReadCheck() {
    if (m_list != nullptr) {
        m_list->release();
        m_list = nullptr;
    }
}

void DrStmReadCheck::release() {
    m_flags |= FLAG_RELEASE << DrMan::s_nDblStockIdx;
}

void* DrStmReadCheck::getAdder() {
    if ((m_flags & FLAG_READY) && m_list != nullptr) {
        m_list->getAdder();
    }
    return nullptr;
}

bool DrStmReadCheck::update() {
    if (m_flags & (FLAG_RELEASE << DrMan::s_nDblIdx)) {
        return true;
    }
    if (!(m_flags & FLAG_READY)) {
        // Switch 2 numbers the use modes 1, 3 and 4 (setUseMode's values have no recovered names)
        if (m_mode == 2) {
            m_list->setUseMode(static_cast<DrCalcStmListObj::DrTexUseMode>(4));
        } else if (m_mode == 1) {
            m_list->setUseMode(static_cast<DrCalcStmListObj::DrTexUseMode>(3));
        } else {
            m_list->setUseMode(static_cast<DrCalcStmListObj::DrTexUseMode>(1));
        }
    }
    return false;
}


DrResMdoLight::DrResMdoLight() : m_lights(nullptr), m_num(0), m_flags(FLAG_DISP) {}

DrResMdoLight::~DrResMdoLight() { release(); }

void DrResMdoLight::lgtCreate() {
    if (m_flags & FLAG_CREATED) {
        return;
    }
    DrLightMan* man = DrMan::getIns()->m_lightMan;
    if (man == nullptr) {
        return;
    }
    const EtcLights* res = m_etcLights;
    m_flags |= FLAG_CREATED;
    unsigned long lgtOfs = res->m_lightOfs;
    unsigned long matOfs = res->m_matOfs;
    m_num = res->m_num;
    for (int i = 0; i < res->m_num; i++, lgtOfs += sizeof(EtcLight), matOfs += sizeof(mm::Mat44)) {
        const EtcLight* lgt = reinterpret_cast<const EtcLight*>(reinterpret_cast<const unsigned char*>(res) + lgtOfs);
        DrLightObj* light;
        if (lgt->m_type == 0) {
            DrLightObjPnt* pnt = man->createInstantPntLight();
            mm::Col3 col(lgt->m_color[0], lgt->m_color[1], lgt->m_color[2]);
            float intensity = lgt->m_intensity;
            pnt->m_color = mm::Col3(col.r * intensity, col.g * intensity, col.b * intensity);
            pnt->m_lightParam = lgt->m_param == 0.0f ? 1.0f : lgt->m_param;
            if (lgt->m_flags & 2) {
                pnt->setSubtractOn(true);
            }
            if (lgt->m_size != 0.0f) {
                pnt->m_size = lgt->m_size;
            }
            pnt->m_lightParam2 = lgt->m_param2;
            pnt->m_lightRate = lgt->m_rate;
            pnt->setMat(*reinterpret_cast<const mm::Mat44*>(reinterpret_cast<const unsigned char*>(res) + matOfs));
            light = pnt;
        } else {
            DrLightObjSpt* spt = man->createInstantSptLight();
            mm::Col3 col(lgt->m_color[0], lgt->m_color[1], lgt->m_color[2]);
            float intensity = lgt->m_intensity;
            spt->m_color = mm::Col3(col.r * intensity, col.g * intensity, col.b * intensity);
            spt->m_lightParam = lgt->m_param == 0.0f ? 1.0f : lgt->m_param;
            if (lgt->m_size != 0.0f) {
                spt->m_size = lgt->m_size;
            }
            if (lgt->m_flags & 2) {
                spt->setSubtractOn(true);
            }
            spt->m_lightParam2 = lgt->m_param2;
            spt->m_spotParam = lgt->m_rate;
            spt->m_penumbraRate = lgt->m_spotPadE0;
            spt->m_angle = lgt->m_angle;
            spt->setMat(*reinterpret_cast<const mm::Mat44*>(reinterpret_cast<const unsigned char*>(res) + matOfs));
            light = spt;
        }
        m_lights[i] = light;
    }
}

void DrResMdoLight::setDisp(bool disp) {
    if (disp) {
        m_flags |= FLAG_DISP;
    } else {
        m_flags &= ~FLAG_DISP;
    }
}

unsigned int DrResMdoLight::calcWorkSize(const unsigned char* mdo) {
    const MdoHeader* header = reinterpret_cast<const MdoHeader*>(mdo);
    const MdoLights* lights = reinterpret_cast<const MdoLights*>(mdo + header->m_lightOfs);
    return lights->m_num * sizeof(DrLightObj*) + sizeof(DrResMdoLight);
}

unsigned int DrResMdoLight::create(unsigned char* work, const unsigned char* mdo, const unsigned char* etc) {
    DrResMdoLight* obj = new (work) DrResMdoLight();
    DrLightObj** list = reinterpret_cast<DrLightObj**>(work + sizeof(DrResMdoLight));
    const MdoHeader* header = reinterpret_cast<const MdoHeader*>(mdo);
    const MdoLights* lights = reinterpret_cast<const MdoLights*>(mdo + header->m_lightOfs);
    obj->m_mdoLights = lights;
    const EtcHeader* etcHeader = reinterpret_cast<const EtcHeader*>(etc);
    const EtcLights* etcLights = reinterpret_cast<const EtcLights*>(etc + etcHeader->m_lightOfs);
    obj->m_lights = list;
    obj->m_etcLights = etcLights;
    obj->m_num = 0;
    return lights->m_num * sizeof(DrLightObj*) + sizeof(DrResMdoLight);
}


void DrResMdoLight::release() {
    if (m_lights != nullptr) {
        DrLightMan* man = DrMan::getIns()->m_lightMan;
        for (int i = 0; i < m_num; i++) {
            if (m_lights[i] != nullptr) {
                if (m_lights[i]->isPnt()) {
                    man->releasePntLight(static_cast<DrLightObjPnt*>(m_lights[i]));
                } else {
                    man->releaseSptLight(static_cast<DrLightObjSpt*>(m_lights[i]));
                }
            }
        }
        m_num = 0;
        m_lights = nullptr;
    }
}

void DrResMdoLight::release(DrResMdoLight*& obj) {
    if (obj != nullptr) {
        obj->~DrResMdoLight();
        obj = nullptr;
    }
}

DrResMdoPos::DrResMdoPos() : m_owner(0), m_data(0), m_frame(0), m_alphaCnt(0), m_alphaMax(0xFF) {}

DrResMdoPos::DrResMdoPos(const MdsPosKeepData* data) : m_owner(0), m_data(data), m_frame(0), m_alphaCnt(0), m_alphaMax(0xFF) {}

DrResMdoPos::~DrResMdoPos() { release(); }

void DrResMdoPos::copy(DrResMdoPos* src) {
    m_frame = 0;
    m_id = src->m_id;
    m_data = src->m_data;
    m_alphaCnt = src->m_alphaCnt;
    m_alphaMax = src->m_alphaMax;
}

bool DrResMdoPos::clipTest(DrCalcViewWork* view, const mm::Vec3& pos, float radius) {
    mm::Vec3 d = view->fn_71007B4740(0) - pos;
    if (d.dot(d) > radius * radius && !view->m_clipPlane.clipTest(pos, radius)) {
        return false;
    }
    return true;
}

void DrResMdoPos::setAddAlphaCnt(int cnt) {
    int alpha = m_alphaCnt + cnt;
    if (alpha > 0xFF) {
        m_alphaCnt = 0xFF;
        return;
    }
    m_alphaCnt = alpha;
}

bool DrResMdoPos::setSubAlphaCnt(int cnt) {
    int alpha = m_alphaCnt - cnt;
    if (alpha < 0) {
        m_alphaCnt = 0;
        return false;
    }
    m_alphaCnt = alpha;
    return true;
}

int DrResMdoPosAddList::createBuffSize() { return ADD_MAX * sizeof(DrResMdoPos); }

int DrResMdoPosAddList::setupBuff(unsigned char* buff) {
    m_buff = reinterpret_cast<DrResMdoPos*>(buff);
    m_cnt = 0;
    for (int i = 0; i < ADD_MAX; i++) {
        new (&m_buff[i]) DrResMdoPos();
    }
    return createBuffSize();
}

void DrResMdoPosAddList::release() {
    for (int i = 0; i < ADD_MAX; i++) {
        m_buff[i].~DrResMdoPos();
    }
}

void DrResMdoPosAddList::begin() { m_cnt = 0; }

DrResMdoPos* DrResMdoPosAddList::createAdd() {
    if (m_cnt >= ADD_MAX) {
        return 0;
    }
    return &m_buff[m_cnt++];
}

DrResMdoInstAnmObj::DrResMdoInstAnmObj() : m_partsAnmNum(0), m_posAnmNum(0), m_glbIDNumA(0), m_glbIDNumB(0) {
    release();
}

void DrResMdoInstAnmObj::release() {
    m_header = nullptr;
    m_parts = nullptr;
    for (int i = 0; i < m_partsAnmNum; i++) {
        m_partsAnm[i].~DrResMdoInstPartsAnm();
    }
    m_partsAnmNum = 0;
    m_partsAnm = nullptr;
    for (int i = 0; i < m_glbIDNumA; i++) {
        m_glbID[i].~DrResMdoInstPartsGlbID();
    }
    for (int i = m_glbIDNumA; i < m_glbIDNumA + m_glbIDNumB; i++) {
        m_glbID[i].~DrResMdoInstPartsGlbID();
    }
    m_glbIDNumA = 0;
    m_glbIDNumB = 0;
    m_glbID = nullptr;
    m_pos = nullptr;
    for (int i = 0; i < m_posAnmNum; i++) {
        m_posAnm[i].~DrResMdoPosInstAnm();
    }
    m_posAnmNum = 0;
    m_posAnm = nullptr;
}

DrResMdoInstAnmObj::~DrResMdoInstAnmObj() {
    release();
}

void DrResMdoInstAnmObj::update() {
    if (m_header) {
        for (int i = 0; i < m_header->linkTopB; i++) {
            m_partsAnm[i].update();
        }
    }
}

unsigned int DrResMdoInstAnmObj::getWorkSize(const unsigned char* data) {
    const Header* header = reinterpret_cast<const Header*>(data);
    unsigned int size = header->partsMax * sizeof(DrResMdoInstPartsObj*);
    size += header->linkTopB * sizeof(DrResMdoInstPartsAnm);
    size += (header->linkNumB + header->num34) * 0xC8;  // SW2: 0xC8-byte objects (0x30 on Switch 1), as release steps them
    size += header->linkTopA * 0x28;
    size += (0x10 - size % 0x10) % 0x10;
    size += header->linkTopA * 0xD90;  // SW2: 0xD90-byte objects (0x160 on Switch 1), as release steps them
    return size;
}

void DrResMdoInstAnmObj::setupLink(DrResMdoPos* pos) const {
    if (m_header) {
        for (int i = 0, idx = m_header->linkTopA; i < m_header->linkNumA; i++, idx++) {
            pos[m_parts[idx]->m_info->posNo].m_id = idx;
        }
        for (int i = 0, idx = m_header->linkTopB; i < m_header->linkNumB; i++, idx++) {
            pos[m_parts[idx]->m_info->posNo].m_id = idx;
        }
    }
}

DrResMdoSeamParmRead::DrResMdoSeamParmRead() : m_flags(0), m_readPos(0.0f, 0.0f, 0.0f), pad_62C() { m_posCnt = 0; }

DrResMdoSeamParmRead::~DrResMdoSeamParmRead() {}

void DrResMdoSeamParmRead::begin(wkSeamReadPacDataInf* pac) {
    m_stockEnvMdl = 0;
    m_stockBaseMapCnt = 0;
    m_stockInstMapCnt = 0;
    m_stockLowMdlCnt = 0;
    m_stockMpfMdlCnt = 0;
    m_stockLightCnt = 0;
    pad_5DA[0] = 0;
    pad_5DA[1] = 0;
    pad_5DA[2] = 0;
    pad_5DA[3] = 0;
    pad_5DA[4] = 0;
    pad_5DA[5] = 0;
    pad_5DA[6] = 0;
    m_heightLvTexCnt = 0;
    pad_5FE[0] = 0;
    m_mpfPoliMaxId = 0;
    pad_5F2[2] = 0;
    pad_5F2[0] = 0;
    m_texMaxId = 0;
    m_vtxMaxId = 0;
    pad_5FE[2] = 0;
    pad_5FE[3] = 0;
    pad_5FE[4] = 0;
    m_stockMpfPoliCnt = 0;
    pad_5FE[1] = 0xFFFF;
    m_mpfPoliMinId = 0xFFFF;
    pad_5F2[3] = 0xFFFF;
    pad_5F2[1] = 0xFFFF;
    m_texMinId = 0xFFFF;
    m_vtxMinId = 0xFFFF;
    m_pacData = pac;
    memset(pac->m_buf, 0, pac->m_bufSize);
    m_posCnt = 0;
    pad_62C[0] = 0;
    m_flags &= ~0xD;
}

void DrResMdoSeamParmRead::setStockBaseMap(int no) {
    if (m_stockBaseMapCnt < STOCK_BASE_MAP_MAX) {
        m_stockBaseMap[m_stockBaseMapCnt++] = no;
    }
}

void DrResMdoSeamParmRead::setStockInstMap(int no, DrResMdoSeamWrkInst* wrk) {
    if (m_stockInstMapCnt < STOCK_INST_MAP_MAX) {
        StockInst& stock = m_stockInstMap[m_stockInstMapCnt++];
        stock.wrk = wrk;
        stock.no = no;
        stock.type = STOCK_TYPE_INST;
    }
}

void DrResMdoSeamParmRead::setStockMpfMdl(int no) {
    if (m_stockMpfMdlCnt < STOCK_MPF_MDL_MAX) {
        m_stockMpfMdl[m_stockMpfMdlCnt++] = no;
    }
}

void DrResMdoSeamParmRead::setStockEnvMdl(int no) { m_stockEnvMdl = no; }

void DrResMdoSeamParmRead::setStockLowMdl(int no) {
    if (m_stockLowMdlCnt < STOCK_LOW_MDL_MAX) {
        m_stockLowMdl[m_stockLowMdlCnt++] = no;
    }
}

void DrResMdoSeamParmRead::setStockLight(int no) {
    if (m_stockLightCnt < STOCK_LIGHT_MAX) {
        m_stockLight[m_stockLightCnt++] = no;
    }
}

void DrResMdoSeamParmRead::resetHeightLvTexture() { m_heightLvTexCnt = 0; }

void DrResMdoSeamParmRead::addPos(const mm::Vec3& pos) {
    m_flags |= FLAG_POS;
    m_pos[m_posCnt] = pos;
    m_posCnt++;
}

bool DrResMdoSeamParmRead::fn_710087FD00(const _wkSeamReadWait& wait) const {
    for (int i = 0; i < m_callNum; i++) {
        if (m_calls[i].m_type == wait.m_type && m_calls[i].m_cacheIdx == wait.m_idx) {
            return false;
        }
    }
    return true;
}

DrResMdoSeamWrkEnv::DrResMdoSeamWrkEnv()
    : m_matBits(nullptr), m_work0(nullptr), m_work1(nullptr), m_work2(nullptr), m_matRes(nullptr), m_memObj(nullptr),
      m_flags(0), m_dispNum(0) {}

DrResMdoSeamWrkEnv::~DrResMdoSeamWrkEnv() { release(); }

void DrResMdoSeamWrkEnv::release() {
    if (m_matRes) {
        mtl::MemManager::deallocate(m_matRes, 0, false);
        m_matRes = 0;
    }
    if (m_work0) {
        mtl::MemManager::deallocate(m_work0, 0, false);
        m_work0 = 0;
    }
    if (m_work1) {
        mtl::MemManager::deallocate(m_work1, 0, false);
        m_work1 = 0;
    }
    if (m_matBits) {
        mtl::MemManager::deallocate(m_matBits, 0, false);
        m_matBits = 0;
    }
    m_work2 = 0;
    m_flags = 0;
    m_memObj = 0;
}

void DrResMdoSeamWrkEnv::setupWork(MdoWrkMatRes* matRes, grlib::CGLibTriUniformArray* triArray, mtl::ALLOC_HANDLE handle,
                                   const MdsSeamEnvMapHead* head, const MdsSeamEnvMapData* data) {
    m_matRes = matRes;
    m_head = head;
    m_data = data;
    m_flags = 0;
    m_dispNum = data->dispNum;
    m_work0 = 0;
    m_work1 = 0;
    m_work2 = 0;
    matRes->m_pTriUniformArray = triArray;
    // one bit per material, rounded up to 0x20 bytes
    unsigned int size = (matRes->m_matNum / 32) * 4 + 4;
    size = size + ((0x20 - (size & 0x1F)) & 0x1F);
    m_matBits = m_matBitsTop = mtl::MemManager::allocate(handle, size, 0x20, "no name", 0);
    memset(m_matBits, 0, size);
}

void DrResMdoSeamWrkEnv::changeMemCall(const MdsSeamEnvMapHead* head) {
    m_head = head;
    m_flags &= ~FLAG_MEM_MASK;
}

void DrResMdoSeamWrkEnv::setInfo(const mm::Vec3& pos0, const mm::Vec3& pos1, bool flag, unsigned int type) {
    m_type = type;
    m_infoFlag = flag;
    m_pos0 = pos0;
    m_pos1 = pos1;
}

unsigned int DrResMdoSeamWrkEnv::chkDispState() { return m_flags & (1 << DrMan::s_nTriIdx); }

void DrResMdoSeamWrkEnv::setDispState() { m_flags |= 1 << DrMan::s_nTriIdx; }



DrResMdoInstMdlObj::DrResMdoInstMdlObj() : m_mdl(nullptr), pad_8(0) {}

void DrResMdoInstMdlInfo::update(DrResMdlInstMdlArg& arg) {
    if ((m_deleteFlags & ((2 << DrMan::s_nTriIdx) | 1)) != 0) {
        m_deleteFlags |= 1;
        return;
    }
    const Data* data = reinterpret_cast<const Data*>(m_data);
    arg.m_name = &m_name;
    arg.m_data = m_data;
    arg.m_group = reinterpret_cast<const DrResMdoInstMdlGroup*>(m_data + data->m_groupOfs);
    for (int i = 0; i < data->m_groupNum; i++) {
        arg.m_groupData4 = m_data + arg.m_group->m_ofs4;
        arg.m_groupData0 = m_data + arg.m_group->m_ofs0;
        arg.m_pos = reinterpret_cast<const mm::Vec3NA*>(m_data + data->m_posOfs) + arg.m_group->m_top;
        arg.m_mtx = reinterpret_cast<const mm::Mat44*>(m_data + data->m_mtxOfs) + arg.m_group->m_top;
        for (int j = 0; j < arg.m_group->m_num; j++) {
            m_list[j + arg.m_group->m_top].update(arg);
            arg.m_mtx++;
            arg.m_pos++;
        }
        arg.m_group++;
    }
}

unsigned int DrResMdoInstMdlInfo::setup(unsigned char* work, const unsigned char* data, const char* name) {
    m_data = data;
    m_num = reinterpret_cast<const Data*>(data)->m_num;
    m_name = name;
    int pos = m_name.findLast('/');
    if (pos == -1) {
        pos = m_name.findLast('\\');
        if (pos != -1 && m_name.m_nLen > pos) {
            m_name.m_str[pos] = '\0';
            m_name.m_nLen = pos;
        }
    } else if (m_name.m_nLen > pos) {
        m_name.m_str[pos] = '\0';
        m_name.m_nLen = pos;
    }
    m_name += "/";
    m_list = reinterpret_cast<DrResMdoInstMdlObj*>(work);
    unsigned int size = m_num * sizeof(DrResMdoInstMdlObj);
    for (int i = 0; i < m_num; i++) {
        new (&m_list[i]) DrResMdoInstMdlObj();
    }
    return size + sizeof(DrResMdoInstMdlInfo);
}

unsigned int DrResMdoInstMdlInfo::calcWorkSize(const unsigned char* data) {
    return reinterpret_cast<const Data*>(data)->m_num * 0x10 + sizeof(DrResMdoInstMdlInfo);
}

DrResMdoInstMdlInfo::DrResMdoInstMdlInfo() {
    m_deleteFlags = 0;
    m_num = 0;
    m_list = nullptr;
}

unsigned int DrResMdoInstMdlInfo::create(unsigned char* work, DrResMdoInstMdlInfo*& out, const unsigned char* data,
                                         const char* name) {
    out = reinterpret_cast<DrResMdoInstMdlInfo*>(work);
    new (work) DrResMdoInstMdlInfo();
    return out->setup(work + sizeof(DrResMdoInstMdlInfo), data, name);
}

void DrResMdoInstMdlInfo::releaseCall() {
    for (int i = 0; i < m_num; i++) {
        DrMdlBase* mdl = m_list[i].m_mdl;
        if (mdl != nullptr) {
            mdl->setDeleteCall(DrMan::s_nTriStockIdx);
        }
    }
    m_num = 0;
    m_deleteFlags |= 2 << DrMan::s_nTriStockIdx;
}

void DrResMdoInstMdlInfo::release(DrResMdoInstMdlInfo*& info) {
    DrResMdoInstMdlInfo* obj = info;
    for (int i = 0; i < obj->m_num; i++) {
        DrResMdoInstMdlObj& entry = obj->m_list[i];
        if (entry.m_mdl != nullptr) {
            entry.m_mdl->setDeleteCall(DrMan::s_nTriStockIdx);
            entry.m_mdl = nullptr;
        }
    }
    obj->m_num = 0;
    info = nullptr;
}

// Switch 2 builds it out of line (fn_710087D830, called by DrMdoCtlSeam's constructor); m_memList is zeroed before
// m_releasedObjs takes its allocator.
DrResMdoSeamMemMan::DrResMdoSeamMemMan()
    : m_memList(), m_spareList(), m_memLimit(0), m_memLimitMax(0), m_flags(0), m_objNum(0), m_objs(nullptr) {}

DrResMdoSeamMemMan::~DrResMdoSeamMemMan() { releaseMem(); }

void DrResMdoSeamMemMan::releaseMem() {
    for (unsigned int i = 0; i < m_objNum; i++) {
        m_objs[i].~DrResMdoSeamMemObj();
    }
    m_objNum = 0;
    if (m_objs != nullptr) {
        mtl::MemManager::deallocate(m_objs, 0, false);
        m_objs = nullptr;
    }
    m_memList.m_head = nullptr;
    m_memList.m_tail = nullptr;
    m_spareList.m_head = nullptr;
    m_spareList.m_tail = nullptr;
    m_flags = 0;
    m_releasedObjs.clear();
}

void DrResMdoSeamMemMan::fn_710087E000() {
    for (mm::mtl::Map<DrResMdoSeamMemObj*, unsigned int>::iterator it = m_releasedObjs.begin();
         it != m_releasedObjs.end();) {
        if (++it->second >= 4) {
            clearMemObj(it->first, m_memList);
            if (m_flags & 2) {
                for (int i = 0; i < m_cacheNum; i++) {
                    if (m_cache[i] == it->first) {
                        m_cache[i] = nullptr;
                    }
                }
            }
            it = m_releasedObjs.erase(it);
        } else {
            ++it;
        }
    }
}

DrResMdoSeamMemObj* DrResMdoSeamMemMan::createFreeObj(unsigned int size) {
    for (DrResMdoSeamMemObj* obj = m_memList.m_head; obj != nullptr; obj = obj->m_next) {
        if (!(obj->m_flags & 1) && size <= obj->m_size) {
            unsigned int rest = obj->m_size - size;
            if (rest == 0) {
                obj->m_flags = 0;
            } else {
                DrResMdoSeamMemObj* spare = m_spareList.m_head;
                if (spare == nullptr) return nullptr;
                obj->m_size = size;
                spare->m_pData = obj->m_pData + size;
                spare->m_size = rest;
                m_spareList.remove(spare);
                spare->m_flags = 0;
                m_memList.insertNext(obj, spare);
            }
            obj->m_flags |= 1;
            return obj;
        }
    }
    return nullptr;
}

DrResMdoSeamMemObj* DrResMdoSeamMemMan::createBackFreeObj(unsigned int size) {
    DrResMdoSeamMemObj* ret = nullptr;
    for (DrResMdoSeamMemObj* obj = m_memList.m_tail; obj != nullptr; obj = obj->m_prev) {
        if (!(obj->m_flags & 1) && size <= obj->m_size) {
            unsigned int rest = obj->m_size - size;
            if (rest != 0) {
                ret = m_spareList.m_head;
                if (ret == nullptr) break;
                obj->m_size = rest;
                ret->m_size = size;
                ret->m_pData = obj->m_pData + rest;
                m_spareList.remove(ret);
                ret->m_flags = 0;
                m_memList.insertNext(obj, ret);
            } else {
                ret = obj;
                obj->m_flags = 0;
            }
            ret->m_flags |= 1;
            break;
        }
    }
    return ret;
}

DrResMdoSeamMemObj* DrResMdoSeamMemMan::createParentFreeObj(DrResMdoSeamMemObj* parent, unsigned int size) {
    if (parent->m_size < size) return nullptr;
    DrResMdoSeamMemObj* obj = m_spareList.m_head;
    if (obj != nullptr) {
        m_spareList.remove(obj);
        unsigned int rest = parent->m_size - size;
        parent->m_size = size;
        obj->m_size = rest;
        obj->m_pData = parent->m_pData + size;
        obj->m_flags = 1;
        DrResMdoSeamMemObj* next = parent->m_next;
        parent->m_next = obj;
        obj->m_prev = parent;
        if (next != nullptr) {
            obj->m_next = next;
            next->m_prev = obj;
        } else {
            obj->m_next = nullptr;
            m_memList.m_tail = obj;
        }
    }
    return obj;
}

// Switch 2 only records the block (Switch 1 cleared it from m_memList and m_cache here).
void DrResMdoSeamMemMan::releaseFreeObj(DrResMdoSeamMemObj* obj) {
    m_releasedObjs.insert(mm::mtl::MapPair<DrResMdoSeamMemObj*, unsigned int>(obj, 0));
}

// SW2 0x710087E520 (SW1 order: right after releaseFreeObj; DrCalcTexStreamMan::clearMemObj's body on the given list)
void DrResMdoSeamMemMan::clearMemObj(DrResMdoSeamMemObj* obj, DrResChankList<DrResMdoSeamMemObj>& list) {
    DrResMdoSeamMemObj* prev = obj->m_prev;
    obj->m_flags = 0;
    if (prev != nullptr && !(prev->m_flags & 1)) {
        prev->m_size = prev->m_size + obj->m_size;
        list.remove(obj);
        m_spareList.pushBack(obj);
        obj = prev;
    }
    DrResMdoSeamMemObj* next = obj->m_next;
    if (next != nullptr && !(next->m_flags & 1)) {
        obj->m_size += next->m_size;
        list.remove(next);
        next->m_flags = 0;
        m_spareList.pushBack(next);
    }
}

DrResMdoSeamMemObj* DrResMdoSeamMemMan::copyTempBuff(DrResMdoSeamMemObj* src) {
    unsigned int size = src->m_size;
    for (DrResMdoSeamMemObj* obj = m_memList.m_head; obj != nullptr; obj = obj->m_next) {
        if (!(obj->m_flags & 1)) {
            if (obj->m_size < size) {
                break;
            }
            unsigned int rest = obj->m_size - size;
            if (rest != 0) {
                DrResMdoSeamMemObj* spare = m_spareList.m_head;
                if (spare == nullptr) {
                    break;
                }
                obj->m_size = size;
                spare->m_pData = obj->m_pData + size;
                spare->m_size = rest;
                m_spareList.remove(spare);
                spare->m_flags = 0;
                m_memList.insertNext(obj, spare);
            } else {
                obj->m_flags = 0;
            }
            obj->m_flags |= 1;
            changeListAndCopyMemObj(obj, src, m_memList);
            src->m_flags |= 2;
            return obj;
        }
    }
    DrResMdoSeamMemObj* obj = copyMemObj(src, m_memList);
    if (obj != nullptr) {
        src->m_flags |= 2;
    }
    return obj;
}

DrResMdoSeamMemObj* DrResMdoSeamMemMan::copyMemObj(DrResMdoSeamMemObj* src, DrResChankList<DrResMdoSeamMemObj>& list) {
    unsigned int size = src->m_size;
    for (DrResMdoSeamMemObj* obj = list.m_tail; obj != nullptr; obj = obj->m_prev) {
        if (!(obj->m_flags & 1) && size <= obj->m_size) {
            DrResMdoSeamMemObj* ret;
            unsigned int rest = obj->m_size - size;
            if (rest != 0) {
                ret = m_spareList.m_head;
                if (ret == nullptr) {
                    return nullptr;
                }
                obj->m_size = rest;
                ret->m_size = size;
                ret->m_pData = obj->m_pData + rest;
                m_spareList.remove(ret);
                ret->m_flags = 0;
                list.insertNext(obj, ret);
            } else {
                ret = obj;
                obj->m_flags = 0;
            }
            ret->m_flags |= 1;
            changeListAndCopyMemObj(ret, src, list);
            return ret;
        }
    }
    return nullptr;
}

// Zeroes 0x8-0x58 as one block, then sets the flags.
DrResMdoSeamRead::DrResMdoSeamRead() : m_handles(), m_readWaitBits(0), m_readDoneBits(0), m_flags(0), m_path(nullptr) {
    m_flags = FLAG_READ_SYNC;  // Switch 2 starts in the sync mode
}

DrResMdoSeamRead::~DrResMdoSeamRead() { release(); }

void DrResMdoSeamRead::release() {
    m_readWaitBits = 0;
    m_readDoneBits = 0;
    if (m_flags & FLAG_OPEN) {
        for (int i = 0; i < READ_NUM; i++) {
            if (m_handles[i] != nullptr) {
                DevFileTh::rfClose(m_handles[i]);
                m_handles[i] = nullptr;
            }
        }
        m_flags &= ~FLAG_OPEN;
    }
    if (m_flags & FLAG_READ_FILE) {
        for (int i = 0; i < READ_NUM; i++) {
            if (m_handles[i] != nullptr) {
                DevFileTh::cancel(m_handles[i], false);
                m_handles[i] = nullptr;
            }
        }
        m_flags &= ~FLAG_READ_FILE;
    }
}

void DrResMdoSeamRead::setup(bool async) {
    m_flags = (m_flags & ~(FLAG_READ_ASYNC | FLAG_READ_SYNC)) | (async ? FLAG_READ_ASYNC : FLAG_READ_SYNC);
}

void DrResMdoSeamRead::setOpenInit() {
    release();
    if (!(m_flags & FLAG_READ_ASYNC)) return;
    DevFileParamTh param;
    param.m_listener = this;
    param.m_path = m_path;
    for (int i = 0; i < READ_NUM; i++) {
        if (m_handles[i] == nullptr) {
            m_handles[i] = DevFileTh::rfOpen(param);
            if (m_handles[i] == nullptr) {
                m_flags |= FLAG_OPEN_ERR;
                return;
            }
        }
    }
    m_flags |= FLAG_OPEN;
}

void DrResMdoSeamRead::update(const char* path, bool async) {
    m_path = path;
    m_flags &= ~FLAG_OPEN_ERR;
    if (async) {
        if (m_flags & FLAG_READ_SYNC) m_flags |= FLAG_WANT_ASYNC;
    } else {
        if (m_flags & FLAG_READ_ASYNC) m_flags |= FLAG_WANT_SYNC;
    }
    if ((m_flags & (FLAG_WANT_ASYNC | FLAG_READ_SYNC)) == (FLAG_WANT_ASYNC | FLAG_READ_SYNC)) m_flags |= FLAG_MODE_CHANGE;
    if ((m_flags & (FLAG_WANT_SYNC | FLAG_READ_ASYNC)) == (FLAG_WANT_SYNC | FLAG_READ_ASYNC)) m_flags |= FLAG_MODE_CHANGE;
    if (m_flags & FLAG_MODE_CHANGE) {
        if (!isRead()) {
            if (m_flags & FLAG_MODE_WAIT) {
                release();
                m_flags = (m_flags & ~0xFF) | ((m_flags & FLAG_WANT_ASYNC) ? FLAG_READ_ASYNC : FLAG_READ_SYNC);
            } else {
                m_flags |= FLAG_MODE_WAIT;
            }
        }
    }
    if ((m_flags & (FLAG_OPEN | FLAG_READ_ASYNC)) == FLAG_READ_ASYNC) setOpenInit();
    if ((m_flags & (FLAG_READ_FILE | FLAG_READ_SYNC)) == FLAG_READ_SYNC) {
        release();
        if (m_flags & FLAG_READ_SYNC) m_flags |= FLAG_READ_FILE;
    }
}

bool DrResMdoSeamRead::isRead() {
    if (m_flags & FLAG_READ_ASYNC) {
        for (int i = 0; i < READ_NUM; i++) {
            if (DevFileTh::rfIsBusy(m_handles[i])) return true;
        }
        return false;
    }
    if (m_flags & FLAG_READ_SYNC) {
        for (int i = 0; i < READ_NUM; i++) {
            if (m_handles[i] != nullptr) return true;
        }
    }
    return false;
}

void DrResMdoSeamRead::readCancel() {}

bool DrResMdoSeamRead::read(int& idx, unsigned int ofs, unsigned int size, DrResMdoSeamMemObj* obj) {
    int no = getFileHandleNum();
    if (no == -1) return false;
    ReadBits bit = 1 << no;
    m_readDoneBits &= ~bit;
    m_readWaitBits |= bit;
    int readSize = (int)size + ((int)size % 0x40 != 0 ? 0x40 - (int)size % 0x40 : 0);
    DevFileParamTh param;
    param.m_offset = ofs;
    param.m_readSize = readSize;
    param.m_buffer = obj->m_pData;
    param.m_size = obj->m_size;
    param.m_prio = DrMan::get()->m_seamReadPrio;
    if (!(m_flags & FLAG_READ_ASYNC)) {
        param.m_path = m_path;
        param.m_listener = this;
        m_handles[no] = DevFileTh::readFile(param);
    } else {
        DevFileTh::rfRead(m_handles[no], param);
    }
    idx = no;
    return true;
}

int DrResMdoSeamRead::getFileHandleNum() {
    if (m_flags & FLAG_READ_SYNC) {
        for (int i = 0; i < READ_NUM; i++) {
            if (!(m_readWaitBits & (1 << i)) && m_handles[i] == nullptr) return i;
        }
    } else if (m_flags & FLAG_READ_ASYNC) {
        for (int i = 0; i < READ_NUM; i++) {
            if (!(m_readWaitBits & (1 << i)) && !DevFileTh::rfIsBusy(m_handles[i])) return i;
        }
    }
    return -1;
}

bool DrResMdoSeamRead::OnFileEvent(EventFileTh* event) {
    for (int i = 0; i < READ_NUM; i++) {
        if (m_handles[i] == event->m_handle && event->m_kind == 2) {
            m_readDoneBits |= 1 << i;
            if (m_flags & FLAG_READ_SYNC) m_handles[i] = nullptr;
            return true;
        }
    }
    return false;
}

int DrResMdoSeamRead::getReadMax() {
    int num = 0;
    if (m_flags & FLAG_READ_SYNC) {
        for (int i = 0; i < READ_NUM; i++) {
            if (!(m_readWaitBits & (1 << i)) && m_handles[i] == nullptr) num++;
        }
    } else if (m_flags & FLAG_READ_ASYNC) {
        for (int i = 0; i < READ_NUM; i++) {
            if (!(m_readWaitBits & (1 << i)) && !DevFileTh::rfIsBusy(m_handles[i])) num++;
        }
    }
    return num;
}

int DrResMdoSeamTexList::SEAMRES_TEXLIST_CNTMAX = 0x3C;

DrResMdoSeamTexList::DrResMdoSeamTexList(int no)
    : m_prev(nullptr), m_next(nullptr), m_memObj(nullptr), m_texture(nullptr), m_data(nullptr), m_buf(nullptr),
      m_no(no), m_cnt(0), m_readIn(0), m_dataIdx(0), m_num(0) {}

DrResMdoSeamTexList::~DrResMdoSeamTexList() {
    release();
    m_memObj = nullptr;
}

bool DrResMdoSeamTexList::update(DrResMdoSeamParmRead*) {
    if (++m_cnt >= SEAMRES_TEXLIST_CNTMAX) {
        return true;
    }
    m_readIn = 0;
    if (m_data != nullptr && (m_memObj->m_flags & 2)) {
        m_data = m_memObj->m_pData;
        const Table* table = reinterpret_cast<const Table*>(m_data + reinterpret_cast<const DataHead*>(m_data)->tableOfs);
        const Entry* entry = table->entries;
        for (int i = 0; i < m_num; i++, entry++) {
            grlib::CGLibTexture::changeTextureImagePtrs(m_texture[i], m_data + entry->imageOfs, entry->size, nullptr);
        }
        m_readIn = 1;
    }
    return false;
}

void DrResMdoSeamTexList::release() {
    if (m_buf != nullptr) {
        for (int i = 0; i < m_num; i++) {
            m_texture[i].release();
        }
        if (m_buf != nullptr) {
            mtl::MemManager::deallocate(m_buf, 0, false);
            m_buf = nullptr;
        }
    }
    m_data = nullptr;
    m_num = 0;
}

void DrResMdoSeamTexList::createTextureList(mtl::ALLOC_HANDLE handle) {
    release();
    m_data = m_memObj->m_pData;
    const DataHead* head = reinterpret_cast<const DataHead*>(m_data);
    int size = head->num * sizeof(grlib::CGLibTextureBuffer);
    void* buf = mtl::MemManager::allocate(handle, size, 0x40, "no name", 0);
    m_buf = buf;
    m_texture = static_cast<grlib::CGLibTextureBuffer*>(buf);
    m_num = head->num;
    const Table* table = reinterpret_cast<const Table*>(m_data + head->tableOfs);
    const Entry* entry = table->entries;
    for (int i = 0; i < m_num; i++, entry++) {
        new (&m_texture[i]) grlib::CGLibTextureBuffer();
        grlib::CGLibTexture::createTextureImagePtrs(m_texture[i], m_data + entry->imageOfs, entry->size, false,
                                                    nullptr, false);
    }
}

void DrResMdoSeamTexList::setListCnt(int cnt) { SEAMRES_TEXLIST_CNTMAX = cnt; }

int DrResMdoSeamTexture::SEAMRES_NOM_CNTMAX = 0x78;
int DrResMdoSeamTexture::SEAMRES_HEIGHT_CNTMAX = 0x3C;

DrResMdoSeamTexture::DrResMdoSeamTexture(int no)
    : m_memObj(nullptr), m_heightMemObj(nullptr), m_heightOffset(0), m_no(no),
      m_dataIdx(0), m_cnt(0), m_readIn(0), m_heightCnt(0), m_heightReady(0) {}

DrResMdoSeamTexture::~DrResMdoSeamTexture() {
    release();
    m_memObj = nullptr;
}

void DrResMdoSeamTexture::release() {
    m_texture.release();
    m_heightMemObj = nullptr;
    m_heightReady = 0;
}

bool DrResMdoSeamTexture::update() {
    m_readIn = 0;
    if (++m_cnt >= SEAMRES_NOM_CNTMAX) return true;
    if (m_memObj->m_flags & 2) m_readIn = 1;
    return false;
}

bool DrResMdoSeamTexture::updateHeight() { return ++m_heightCnt >= SEAMRES_HEIGHT_CNTMAX; }

void DrResMdoSeamTexture::createTexture(int size) {
    m_heightMemObj = nullptr;
    grlib::CGLibTexture::createTextureImagePtrs(m_texture, m_memObj->m_pData, size, false, nullptr, false);
    m_cnt = 0;
    m_heightCnt = 0;
    m_heightReady = 0;
}

void DrResMdoSeamTexture::createHeightMoveTexture(int offset, unsigned int size) {
    grlib::CGLibTexture::changeTextureImagePtrs(m_texture, m_heightMemObj->m_pData + offset, size, nullptr);
    m_cnt = 0;
    m_heightCnt = 0;
    m_heightOffset = offset;
}

void DrResMdoSeamTexture::createHeightTexture(int size, int size2) {
    grlib::CGLibTexture::createMixTextureImagePtrs(m_texture, m_memObj->m_pData, size, size2, false, nullptr, false);
}

void DrResMdoSeamTexture::resetTexture(int size) {
    m_heightReady = 0;
    m_heightMemObj = nullptr;
    grlib::CGLibTexture::createTextureImagePtrs(m_texture, m_memObj->m_pData, size, false, nullptr, false);
}

void DrResMdoSeamTexture::changeMemTexture(int size) {
    grlib::CGLibTexture::changeTextureImagePtrs(m_texture, m_memObj->m_pData, size, nullptr);
}

void DrResMdoSeamTexture::changeMemTexture(int size, int size2) {
    grlib::CGLibTexture::changeMixTextureImagePtrs(m_texture, m_memObj->m_pData, size, size2);
}

DrResMdoSeamVertex::DrResMdoSeamVertex(int no)
    : m_prev(nullptr), m_next(nullptr), m_memObj(nullptr), m_vertex(nullptr), m_no(no), m_cnt(0), m_dataIdx(0),
      m_readIn(0) {}

DrResMdoSeamVertex::~DrResMdoSeamVertex() { release(); }

void DrResMdoSeamVertex::release() {
    if (m_vertex != nullptr) {
        delete m_vertex;
        m_vertex = nullptr;
    }
}

bool DrResMdoSeamVertex::update() {
    m_readIn = 0;
    if (++m_cnt >= SEAMRES_CNTMAX) return true;
    if (m_memObj->m_flags & 2) m_readIn = 1;
    return false;
}

void DrResMdoSeamVertex::createVertex() {
    release();
    m_vertex = new (DrMan::getIns()->m_resHandle, nullptr, 0) DrResMdoVertex(m_memObj->m_pData);
    m_cnt = 0;
    m_readIn = 0;
}

void DrResMdoSeamVertex::changeMemVertex() {
    if (m_vertex != nullptr) m_vertex->changeMemVertex(m_memObj->m_pData);
}

int DrResMdoSeamVertex::SEAMRES_CNTMAX = 0x3C;

DrResMdoSeamWrkBase::DrResMdoSeamWrkBase()
    : m_matRes(nullptr), m_matWork(nullptr), m_vertexList(nullptr), m_shadowCacheDone(0), m_cacheFlags(0),
      m_bufNum(0), m_readSize(0), m_nodeBits(nullptr), m_nodeWork(nullptr), m_memObj(nullptr), m_instans(nullptr),
      m_outFrame(0), m_fadeAlpha(0), m_vertexNum(0) {}

DrResMdoSeamWrkBaseVertex::DrResMdoSeamWrkBaseVertex() : m_memObj(nullptr), m_vertex(nullptr) {}

DrResMdoSeamWrkBase::~DrResMdoSeamWrkBase() { release(); }

void DrResMdoSeamWrkBase::release() {
    if (m_vertexList != nullptr) {
        for (int i = 0; i < m_vertexNum; i++) {
            m_vertexList[i].release();
        }
    }
    if (m_instans != nullptr) {
        m_instans->~DrResMdoAlpTbl();  // Switch 2 calls the out-of-line destructor (Switch 1 inlined it)
        m_instans = nullptr;
    }
    m_vertexList = nullptr;
    m_vertexNum = 0;
    m_nodeBits = nullptr;
    m_nodeWork = nullptr;
    for (int i = 0; i < m_bufNum; i++) {
        if (m_bufList[i] != nullptr) {
            mtl::MemManager::deallocate(m_bufList[i], 0, false);
            m_bufList[i] = nullptr;
        }
    }
    m_bufNum = 0;
    if (m_matRes != nullptr) {
        mtl::MemManager::deallocate(m_matRes, 0, false);
        m_matRes = nullptr;
    }
    if (m_matWork != nullptr) {
        mtl::MemManager::deallocate(m_matWork, 0, false);
        m_matWork = nullptr;
    }
    m_memObj = nullptr;
}

void DrResMdoSeamWrkBase::releaseCache(DrMdoCtlSeamBaseMap* ctl) {
    if (m_vertexList != nullptr) {
        for (int i = 0; i < m_vertexNum; i++) {
            DrResMdoSeamWrkBaseVertex& vertex = m_vertexList[i];
            DrResMdoSeamMemObj* memObj = vertex.m_memObj;
            if (vertex.m_vertex != nullptr) {
                delete vertex.m_vertex;
                vertex.m_vertex = nullptr;
            }
            vertex.m_memObj = nullptr;
            if (memObj != nullptr) {
                ctl->releaseFreeSeamMemObj(memObj);
            }
        }
    }
    m_vertexList = nullptr;
    m_nodeBits = nullptr;
    m_nodeWork = nullptr;
    m_vertexNum = 0;
    release();
}

void DrResMdoSeamWrkBase::calcCacheInfo() {
    for (int i = 0; i < m_vertexNum; i++) {
        if (isVertexReady(i)) {
            DrResMdoSeamWrkBaseVertex& vertex = m_vertexList[i];
            if (vertex.m_memObj->m_flags & 2) {
                const unsigned char* data = vertex.m_memObj->m_pData;
                vertex.m_vertex->changeMemVertex(data);
            }
        }
    }
    if (!(m_cacheFlags & 0x200)) {
        for (int i = 0; i < m_vertexNum; i++) {
            if (isVertexReady(i)) {
                m_nodeWork[i >> 5] |= 1 << (i & 31);
            } else {
                m_nodeWork[i >> 5] &= ~(1 << (i & 31));
            }
        }
    } else {
        const MdlCount* count = m_mdlCount;
        for (int i = 0; i < count->m_num; i++) {
            if (isVertexReady(i) || isVertexReady(i + count->m_num)) {
                m_nodeWork[i >> 5] |= 1 << (i & 31);
            } else {
                m_nodeWork[i >> 5] &= ~(1 << (i & 31));
            }
        }
    }
}

bool DrResMdoSeamWrkEnv::update(const mm::Vec3&, bool force) {
    m_flags &= ~FLAG_READ;
    if (m_matRes == nullptr) {
        return false;
    }
    if (force) {
        return true;
    }
    if (m_memObj->m_flags & 2) {
        m_flags |= FLAG_READ;
    }
    return false;
}

DrResMdoSeamWrkInst::~DrResMdoSeamWrkInst() { release(); }

void DrResMdoSeamWrkInst::release() {
    if (m_posInsts != nullptr) {
        int num = m_header->m_etcNum;
        for (int i = 0; i <= num; i++) {
            m_posInsts[i].~DrResMdoSeamWrkPosInst();
        }
        m_posInsts = nullptr;
        m_posInstNum = 0;
    }
    if (m_pPair != nullptr) {
        m_pPair->m_pPair = nullptr;
    }
    m_pPair = nullptr;
    for (int i = 0; i < m_bufNum; i++) {
        if (m_bufList[i] != nullptr) {
            mtl::MemManager::deallocate(m_bufList[i], 0, false);
            m_bufList[i] = nullptr;
        }
    }
    m_bufNum = 0;
    if (m_pWrkMatRes != nullptr) {
        mtl::MemManager::deallocate(m_pWrkMatRes, 0, false);
        m_pWrkMatRes = nullptr;
    }
    if (pad_58 != nullptr) {
        mtl::MemManager::deallocate(pad_58, 0, false);
        pad_58 = nullptr;
    }
    if (m_vertex != nullptr) {
        delete m_vertex;
        m_vertex = nullptr;
    }
    m_memObj = nullptr;
    m_shadowCacheDone = 0;
}

void DrResMdoSeamWrkInst::releaseCache(DrMdoCtlSeamInstMap* ctl) {
    int num = m_header->m_etcNum;
    for (int i = 0; i < num; i++) {
        if (m_etcBits[i >> 5] & (1 << (i & 0x1F))) {
            DrResMdoSeamMemObj* memObj = m_posInsts[i + 1].m_memObj;
            if (memObj != nullptr) {
                ctl->releaseFreeSeamMemObj(memObj);
            }
            DrResMdoSeamWrkPosInst& pos = m_posInsts[i + 1];
            if (pos.m_entryNum != 0) {
                for (int j = 0; j < pos.m_entryNum; j++) {
                    pos.m_entries[j].~DrResMdoPos();
                }
                pos.m_entryNum = 0;
            }
            pos.m_memObj = nullptr;
            if (pos.m_buf != nullptr) {
                mtl::MemManager::deallocate(pos.m_buf, 0, false);
                pos.m_buf = nullptr;
            }
        }
    }
    release();
}

void DrResMdoSeamWrkInst::changeMemCall() {
    const MdsSeamInstMapHead* header = reinterpret_cast<const MdsSeamInstMapHead*>(m_memObj->m_pData);
    m_header = header;
    const unsigned char* top = reinterpret_cast<const unsigned char*>(header);
    m_baseData = reinterpret_cast<const DrResMdoSeamWrkPosInst::BaseData*>(top + header->m_baseOfs);
    const unsigned char* base = reinterpret_cast<const unsigned char*>(m_baseData);
    pad_30 = base + *reinterpret_cast<const unsigned int*>(base + 0x8);
    pad_38 = base + *reinterpret_cast<const unsigned int*>(base + 0x10);
    if (header->m_vertexOfs != 0 && m_vertex != nullptr) {
        m_vertex->changeMemVertex(top + header->m_vertexOfs);
    }
    DrResMdoSeamWrkPosInst* pos = m_posInsts;
    const DrResMdoSeamWrkPosInst::BaseData* data = m_baseData;
    const unsigned char* p = reinterpret_cast<const unsigned char*>(data);
    pos->m_data = p;
    pos->m_posTbl = reinterpret_cast<const MdsPosKeepData*>(p + data->m_posOfs);
    pos->m_tbl18 = p + data->m_ofs28;
    pos->m_tbl10 = p + data->m_ofs20;
    if (data->m_subOfs != 0) {
        const DrResMdoSeamWrkPosInst::SubTbl* sub = reinterpret_cast<const DrResMdoSeamWrkPosInst::SubTbl*>(p + data->m_subOfs);
        pos->m_sub = sub;
        pos->m_subTbl10 = reinterpret_cast<const MdsPosReadTreeData*>(p + sub->m_ofs10);
        pos->m_subTbl0 = reinterpret_cast<const unsigned short*>(p + sub->m_ofs0);
        pos->m_subTbl8 = reinterpret_cast<const unsigned short*>(p + sub->m_ofs8);
    }
    [](DrResMdoSeamWrkPosInst* p) {
        for (int j = 0; j < p->m_entryNum; j++) {
            p->m_entries[j].m_data = &p->m_posTbl[j];
        }
    }(pos);
    unsigned int headOfs = data->m_headOfs;
    if (headOfs != 0) {
        DrResWrkClipList* clipList = pos->m_clipList;
        const unsigned char* posData = pos->m_data;
        clipList->m_data = posData;
        clipList->m_list = posData + *reinterpret_cast<const unsigned int*>(posData + headOfs);
    }
}

bool DrResMdoSeamWrkInst::callReadOffColiTest(const mm::Vec3& pos, const DrResMdoSeamParmRead* parm) {
    const MdsSeamInstMapHead* head = m_header;
    if (head->m_offColiOfs == 0) {
        return false;
    }
    const unsigned char* top = reinterpret_cast<const unsigned char*>(head);
    const OffColiTbl* tbl = reinterpret_cast<const OffColiTbl*>(top + head->m_offColiOfs);
    int num = tbl->m_num;
    const OffColiBox* box = reinterpret_cast<const OffColiBox*>(top + tbl->m_boxOfs);
    const OffColiBox* hit = nullptr;
    for (int i = 0; i < num; i++, box++) {
        if (parm->m_mpfBits[box->m_skipBit >> 5] & (1 << (box->m_skipBit & 0x1F))) {
            continue;
        }
        float dx = pos.x - box->m_center[0];
        float dy = pos.y - box->m_center[1];
        float dz = pos.z - box->m_center[2];
        float x = dx * box->m_axis[0][0] + dy * box->m_axis[1][0] + dz * box->m_axis[2][0];
        if (box->m_extent[0] >= mm::fabs(x)) {
            float z = dx * box->m_axis[0][2] + dy * box->m_axis[1][2] + dz * box->m_axis[2][2];
            if (box->m_extent[2] >= mm::fabs(z)) {
                float y = dx * box->m_axis[0][1] + dy * box->m_axis[1][1] + dz * box->m_axis[2][1];
                if (box->m_extent[1] >= mm::fabs(y)) {
                    hit = box;
                    break;
                }
            }
        }
    }
    if (hit == nullptr) {
        return true;
    }
    m_readOff |= 0x80 << hit->m_readBit;
    return false;
}

void DrResMdoSeamWrkInst::calcCacheInfo() {
    for (int i = 1; i < m_posInstNum; i++) {
        DrResMdoSeamWrkPosInst* pos = m_posInstList[i];
        if (pos->m_memObj->m_flags & 2) {
            const unsigned char* p = pos->m_memObj->m_pData;
            const DrResMdoSeamWrkPosInst::EtcData* data = reinterpret_cast<const DrResMdoSeamWrkPosInst::EtcData*>(p);
            pos->m_data = p;
            pos->m_posTbl = reinterpret_cast<const MdsPosKeepData*>(p + data->m_posOfs);
            pos->m_tbl18 = p + data->m_ofs14;
            pos->m_tbl10 = p + data->m_ofsC;
            if (data->m_subOfs != 0) {
                const DrResMdoSeamWrkPosInst::SubTbl* sub = reinterpret_cast<const DrResMdoSeamWrkPosInst::SubTbl*>(p + data->m_subOfs);
                pos->m_sub = sub;
                pos->m_subTbl10 = reinterpret_cast<const MdsPosReadTreeData*>(p + sub->m_ofs10);
                pos->m_subTbl0 = reinterpret_cast<const unsigned short*>(p + sub->m_ofs0);
                pos->m_subTbl8 = reinterpret_cast<const unsigned short*>(p + sub->m_ofs8);
            }
            [](DrResMdoSeamWrkPosInst* p) {
                for (int j = 0; j < p->m_entryNum; j++) {
                    p->m_entries[j].m_data = &p->m_posTbl[j];
                }
            }(pos);
            unsigned int headOfs = data->m_headOfs;
            if (headOfs != 0) {
                DrResWrkClipList* clipList = pos->m_clipList;
                const unsigned char* top = pos->m_data;
                clipList->m_data = top;
                clipList->m_list = top + *reinterpret_cast<const unsigned int*>(top + headOfs);
            }
        }
    }
}

bool DrResMdoSeamWrkInst::setEtcPosCache(mtl::ALLOC_HANDLE handle, int cacheIdx, DrResMdoSeamMemObj* memObj,
                                         const DrResMdoInstAnmObj* anm) {
    if (m_cacheFlags & 5) {
        return false;
    }
    const MdsSeamInstMapHead* header = m_header;
    const EtcInfo* info = reinterpret_cast<const EtcInfo*>(reinterpret_cast<const unsigned char*>(header) + header->m_etcOfs);
    for (int i = 0; i < header->m_etcNum; i++, info++) {
        if (info->m_cacheIdx == cacheIdx) {
            m_etcBits[i >> 5] |= 1 << (i & 0x1F);
            m_posInsts[i + 1].setupEtcInstPos(i, memObj, handle, anm);
            m_posInstList[m_posInstNum] = &m_posInsts[i + 1];
            m_posInstNum++;
            m_shadowCacheDone = 0;
            return true;
        }
    }
    return false;
}

void DrResMdoSeamWrkInst::seachCheckStreamList(unsigned short* texNo, DrResMdoSeamTexture* textures) {
    int num = m_header->m_matArg;
    int size = (num / 32) * 4 + 4;
    size = size + (0x20 - size % 0x20) % 0x20;
    memset(m_streamBits, 0, size);
    const StreamEntry* entry = reinterpret_cast<const StreamEntry*>(reinterpret_cast<const unsigned char*>(m_header) +
                                                                    m_header->m_streamOfs);
    for (int i = 0; i < num; i++, entry++) {
        unsigned short no;
        if ((entry->m_flags & 2) && (no = texNo[entry->m_texIdx]) != 0) {
            if (textures[no - 1].m_readIn) {
                m_streamBits[i >> 5] |= 1 << (i & 0x1F);
            }
        } else if (entry->m_flags & 1) {
            if (m_texLists[entry->m_listIdx]->m_readIn) {
                m_streamBits[i >> 5] |= 1 << (i & 0x1F);
            }
        }
    }
}

DrResMdoSeamWrkLight::DrResMdoSeamWrkLight()
    : m_envObj(nullptr), m_memObj(nullptr), m_dataIdx(0), m_id(0), pad_38(0),
      pad_3A(0), m_releaseWait(0) {}

DrResMdoSeamWrkLight::~DrResMdoSeamWrkLight() { release(); }

void DrResMdoSeamWrkInst::beginMdl() { m_mdlCnt = 0; }

void DrResMdoSeamWrkLight::release() {
    if (m_envObj != nullptr) {
        m_envObj->release();
        m_envObj = nullptr;
    }
    m_memObj = nullptr;
    pad_3A = 0;
}

void DrResMdoSeamWrkLight::setupWork(const MdsSeamLgtMapData* data) {
    m_envObj = DrMan::getIns()->m_curEnvMan->createObj(m_memObj->m_pData);
    m_data = data;
    pad_38 = 0;
    pad_3A = 0;
    m_id = data->id;
}

DrResMdoSeamWrkLow::DrResMdoSeamWrkLow() {
    m_instans = nullptr;
    m_buf2 = nullptr;
    m_matRes = nullptr;
    m_memObj = nullptr;
    pad_B4 = 0;
    pad_AC = 0;
    m_readSize = 0;
    m_renderCnt = 0;
    pad_A8 = 0;
    m_cacheFlags = 0;
    m_dataIdx = 0;
}

DrResMdoSeamWrkLow::~DrResMdoSeamWrkLow() { release(); }

void DrResMdoSeamWrkLow::release() {
    if (m_instans != nullptr) {
        m_instans->~DrResMdoAlpTbl();  // Switch 2 calls the out-of-line destructor (Switch 1 inlined it)
        m_instans = nullptr;
    }
    if (m_matRes != nullptr) {
        mtl::MemManager::deallocate(m_matRes, 0, false);
        m_matRes = nullptr;
    }
    if (m_buf2 != nullptr) {
        mtl::MemManager::deallocate(m_buf2, 0, false);
        m_buf2 = nullptr;
    }
    m_cacheFlags = 0;
    m_memObj = nullptr;
}

void DrResMdoSeamWrkLow::stockRenderListLowMap(int base, unsigned int pass, unsigned int infoOfs, int alpIdx,
                                               bool zPrePass) {
    long idx = m_renderCnt;
    RenderEntry* entries = m_renderEntries;
    RenderEntry* entry = &entries[idx];
    int list = base + pass;
    if (!zPrePass) {
        if (m_drawLast[list] != nullptr) {
            m_drawLast[list]->m_next = idx + 1;
        } else {
            m_drawList[m_drawNum[pass] + m_matRes->m_matNum * pass] = entry;
            m_drawNum[pass]++;
        }
        m_drawLast[list] = entry;
        entries[idx].m_flags &= ~2;
    } else {
        if (m_renderLast[list] != nullptr) {
            m_renderLast[list]->m_next = idx + 1;
        } else {
            m_renderList[m_renderNum[pass] + m_matRes->m_matNum * pass] = entry;
            m_renderNum[pass]++;
        }
        m_renderLast[list] = entry;
        if (m_cacheFlags & 8) {
            entries[idx].m_flags |= 2;
        } else {
            entries[idx].m_flags &= ~2;
        }
    }
    entries[idx].m_alpIdx = alpIdx;
    entry->m_infoOfs = infoOfs;
    entries[idx].m_next = 0;
    entries[idx].pad_6 = 0;
    m_renderCnt++;
}


DrResMdoVtxMeshObj::DrResMdoVtxMeshObj()
    : m_buf(nullptr), m_vtxNum(0), m_countMax(0), m_count0(0), m_count1(0), m_count2(0), m_count3(0) {
    m_val104 = 60.0f;
    m_val110 = 30;
    m_val108 = 1.2f;
    m_val10C = -0.05f;
    m_val114.m_first = 0.18f;
    m_val114.m_second = 0.12f;
    m_val114.m_third = 0.09f;
    m_val120 = 0.998f;
    m_val124 = 0.3f;
    m_valE0 = 0.0f;
    m_valE4 = 1.0f;
    m_valF0 = 0.0f;
    m_valF4 = 1.0f;
    m_val100 = 1.0f;
    m_val12C = 1.0f;
    m_val130 = 1.0f;
    m_time = 0;
    m_valE8 = 0.0f;
    m_valF8 = 0.0f;
    m_val128 = 0.6f;
    m_flags = 0;
    m_active = false;
    m_countMax = 40000;
}

DrResMdoVtxMeshObj::~DrResMdoVtxMeshObj() {
    m_oneBlock.release();
    m_dblBlock.release();
    if (m_buf != nullptr) {
        mtl::MemManager::deallocate(m_buf, 0, false);
        m_buf = nullptr;
    }
}

void DrResMdoVtxMeshObj::setActive(bool active, unsigned int count) {
    if (active) {
        if (!m_active) {
            m_flags |= FLAG_ACTIVATE << DrMan::s_nTriStockIdx;
            m_flags &= ~(FLAG_DEACTIVATE << DrMan::s_nTriIdx);
            m_countMax = count;
        }
    } else {
        m_flags |= FLAG_DEACTIVATE << DrMan::s_nTriStockIdx;
        m_flags &= ~(FLAG_ACTIVATE << DrMan::s_nTriIdx);
    }
}

void DrResMdoVtxMeshObj::resourceInit(DrResMdoVertex* vertex) {
    DrResMdoVertex::EtcBlock* etc = vertex->m_etc;
    unsigned int num = 0;
    if (etc != nullptr) {
        m_vertex = etc->vertex;
        m_uniform = etc->uniform;
        num = m_vertex->m_num;
    }
    m_vtxNum = num;
}

void DrResMdoVtxMeshObj::update(const mm::Mat44& mtx, float length, float step, float scale) {
    updateInit(mtx, scale);
    if ((m_flags & 1) && m_vtxNum != 0) {
        updateCount(step);
        updateUniform(mtx, length, step, scale);
        m_mtx = mtx;
    }
}

void DrResMdoVtxMeshObj::updateInit(const mm::Mat44& mtx, float scale) {
    if (m_flags & (FLAG_ACTIVATE << DrMan::s_nTriIdx)) {
        m_flags &= ~(FLAG_ACTIVATE << DrMan::s_nTriIdx);
        m_active = true;
    }
    if (m_flags & (FLAG_DEACTIVATE << DrMan::s_nTriIdx)) {
        m_flags &= ~(FLAG_DEACTIVATE << DrMan::s_nTriIdx);
        m_active = false;
    }
    if (m_vtxNum == 0) {
        m_active = false;
    }
    if (m_vtxNum != 0 && m_active && m_val130 * scale > 0.01f) {
        m_flags = (m_flags & ~0xD) | 1;
    } else if (m_flags & 1) {
        m_flags |= 8;
        if (m_flags & 4) {
            m_flags &= ~1;
        }
    }
    if (m_flags & 1) {
        if (!(m_flags & 2)) {
            m_oneBlock.setup(m_countMax * 0x20);
            m_oneBlock.updateData();
            m_dblBlock.setup(0x130);
            m_buf = static_cast<float*>(
                mtl::MemManager::allocate(DrMan::get()->m_allocHandle, m_countMax * 8UL, 4, "no name", 0));
            m_flags |= 2;
            m_mtx = mtx;
        }
    } else {
        if (m_flags & 2) {
            m_oneBlock.release();
            m_dblBlock.release();
            if (m_buf != nullptr) {
                mtl::MemManager::deallocate(m_buf, 0, false);
                m_buf = nullptr;
            }
        }
        m_flags &= ~0xF;
    }
}

void DrResMdoVtxMeshObj::stmRender(bool hasNode) {
    if (!(m_flags & 1) || (m_count1 == 0 && m_count3 == 0)) {
        return;
    }
    DrShdDataList* list = DrMan::getIns()->m_shdMan->m_dataList;
    DrResShdStreamOut* stm = list->getStmOutObj(7);
    grlib::CGLibPolygon::setRasterizer(1);
    unsigned int num = m_vtxNum < m_val110 ? m_vtxNum : m_val110;
    if (m_count3 != 0) {
        m_count3 = 0;
        DrShdDataObj* data = stm->m_data;
        unsigned int mode = hasNode ? 2 : 1;
        data->setDeclarationIdx(data->getDeclarationOfs("CALC_MODE"), mode);
        stm->m_data->setupShader(0u);
        if (hasNode) {
            list->m_boneStmOut.setStorageBuffer(1);
            list->m_oldBoneStmOut.setStorageBuffer(2);
        }
        m_uniform->setUniformBlock(stm->m_shaderSel[1]);
        m_dblBlock.setUniformBlock(stm->m_shaderSel[0]);
        if (m_count2 + num > m_vtxNum) {
            unsigned int count = m_vtxNum - m_count2;
            m_oneBlock.setStorageBuffer(0);
            grlib::CGLibCtlVertex::setVertex(*m_vertex, m_vertex->m_stride * m_count2);
            grlib::CGLibCtlVertex::renderVertex(static_cast<GrlPrimitiveType>(0), count);
            count = m_count2 + num - m_vtxNum;
            m_oneBlock.setStorageBuffer(0);
            grlib::CGLibCtlVertex::setVertex(*m_vertex);
            grlib::CGLibCtlVertex::renderVertex(static_cast<GrlPrimitiveType>(0), count);
        } else {
            m_oneBlock.setStorageBuffer(0);
            grlib::CGLibCtlVertex::setVertex(*m_vertex, m_vertex->m_stride * m_count2);
            grlib::CGLibCtlVertex::renderVertex(static_cast<GrlPrimitiveType>(0), num);
        }
        m_count2 = (m_count2 + num) % m_vtxNum;
        grlib::CGLibCtlShader::setMemoryBarrierBit(1);
    }
    if (m_count1 != 0) {
        DrShdDataObj* data = stm->m_data;
        data->setDeclarationIdx(data->getDeclarationOfs("CALC_MODE"), 3);
        stm->m_data->setupShader(1u);
        m_dblBlock.setUniformBlock(stm->m_shaderSel[0]);
        if (m_count0 + m_count1 > m_countMax) {
            unsigned int count = m_countMax - m_count0;
            m_oneBlock.setStorageBuffer(0, m_count0 * 0x20, count * 0x20);
            grlib::CGLibCtlVertex::setUniformVertex(m_oneBlock, 0x20, m_count0 * 0x20, 0, 0);
            grlib::CGLibCtlVertex::renderVertex(static_cast<GrlPrimitiveType>(0), count);
            count = m_count0 + m_count1 - m_countMax;
            m_oneBlock.setStorageBuffer(0);
            grlib::CGLibCtlVertex::setUniformVertex(m_oneBlock, 0x20, 0, 0, 0);
            grlib::CGLibCtlVertex::renderVertex(static_cast<GrlPrimitiveType>(0), count);
        } else {
            m_oneBlock.setStorageBuffer(0, m_count0 * 0x20, m_count1 * 0x20);
            grlib::CGLibCtlVertex::setUniformVertex(m_oneBlock, 0x20, m_count0 * 0x20, 0, 0);
            grlib::CGLibCtlVertex::renderVertex(static_cast<GrlPrimitiveType>(0), m_count1);
        }
        grlib::CGLibCtlShader::setMemoryBarrierBit(1);
    }
    grlib::CGLibPolygon::setRasterizer(0);
}

bool DrResMdoVtxMeshObj::isRender() const {
    if (!(m_flags & 1)) {
        return false;
    }
    if (m_count1 == 0 && m_count3 == 0) {
        return false;
    }
    return true;
}

void DrResMdoVtxMeshObj::alpRender() {
    if (!(m_flags & 1) || m_count1 == 0) {
        return;
    }
    DrAPCache* cache = DrMan::get()->m_apCache;
    DrShdDataList* list = DrMan::get()->m_shdMan->m_dataList;
    DrShdDataObj* shader = list->getPostShdObj(0x3F);
    cache->setupCulling(static_cast<DrApCullType>(2));
    cache->setupDepthStencil(0, 0, 0, 2);
    cache->setupAlphaBlend(2);
    DrMan::get()->m_pixlMan->selectGBuffRenderTarget(0xC0);
    list->bindShdEffVtx();
    shader->setupShader(0u);
    DrCalcViewWork* view = DrMan::get()->m_calcMan->m_pViewWork;
    unsigned int ofs = shader->getCurrentShader().getUniformBlockOfs("U_Static");
    view->m_staticBlock.setUniformBlock(ofs);
    ofs = shader->getCurrentShader().getUniformBlockOfs("U_Pam");
    m_dblBlock.setUniformBlock(ofs);
    if (m_count0 + m_count1 > m_countMax) {
        unsigned int num = m_countMax - m_count0;
        grlib::CGLibCtlVertex::setUniformVertex(m_oneBlock, 0x20, m_count0 * 0x20, 1, 1);
        list->renderEffVtx(num);
        num = m_count0 + m_count1 - m_countMax;
        grlib::CGLibCtlVertex::setUniformVertex(m_oneBlock, 0x20, 0, 1, 1);
        list->renderEffVtx(num);
    } else {
        grlib::CGLibCtlVertex::setUniformVertex(m_oneBlock, 0x20, m_count0 * 0x20, 1, 1);
        list->renderEffVtx(m_count1);
    }
}

unsigned int DrResMdoVtxMeshObj::calcWorkSize(const unsigned char*) { return 0x140; }

unsigned int DrResMdoVtxMeshObj::create(unsigned char* work, const unsigned char*) {
    new (work) DrResMdoVtxMeshObj();
    return sizeof(DrResMdoVtxMeshObj);
}

void DrResMdoVtxMeshObj::release(DrResMdoVtxMeshObj*& obj) {
    if (obj != nullptr) {
        obj->~DrResMdoVtxMeshObj();
        obj = nullptr;
    }
}

void DrResMdoSeamWrkBase::beginRender() {
    m_selectVertex = -1;
    m_matRes->m_pVertex = nullptr;
}

void DrResMdoSeamWrkBase::endRender() { m_matRes->m_pVertex = nullptr; }

void DrResMdoSeamWrkBase::selectVertex(int index) {
    if (m_selectVertex != index) {
        m_matRes->m_pVertex = m_vertexList[index].m_vertex;
        m_matRes->m_pVertex->beginVertexSetup();
        m_selectVertex = index;
    }
}

void DrResMdoSeamWrkBase::callShadowCacheBaseUpdate(unsigned long mask) {
    for (unsigned long i = 0; i < 36; i++) {
        if ((1UL << i) & mask) {
            memset(m_shadowCacheBuf[i], 0, m_shadowCacheBufSize);
        }
    }
    m_shadowCacheDone &= ~mask;
}

bool DrResMdoSeamWrkBase::seachShadowBaseMapRender(DrPixlShadowCacheObj& cache, DrMdoCtlSeamBaseMap* ctl) {
    if (m_shadowCacheDone & cache.m_cacheBit) {
        return false;
    }
    if (!(m_header->m_flags & 4)) {
        m_curShadowCacheBuf = m_shadowCacheBuf[static_cast<unsigned int>(cache.m_cacheIdx)];
        beginRender();
        bool hit = seachShadowBaseMapRenderChild(cache, ctl, m_baseMapTree);
        endRender();
        if (hit) {
            return true;
        }
    }
    m_shadowCacheDone |= cache.m_cacheBit;
    return false;
}

void DrResMdoSeamWrkBase::seachDefShadowBaseMapRender(DrPixlShadowObj* shadow, DrMdoCtlSeamBaseMap* ctl) {
    if (!(m_header->m_flags & 4)) {
        beginRender();
        seachDefShadowBaseMapRenderChild(shadow, ctl, m_baseMapTree);
        endRender();
    }
}

void DrResMdoVertex::beginVertexSetup() { m_bindVertex = -1; }

DrResMdoVertex::DrResMdoVertex(const unsigned char* data)
    : m_pPrev(nullptr), m_pNext(nullptr), m_resData(data), m_state(1), m_work(nullptr), m_stream(nullptr) {
    setupVertex(data);
}

DrResMdoVertex::~DrResMdoVertex() { vertexRelease(); }

void DrResMdoVertex::vertexRelease() {
    if (m_work == nullptr) {
        return;
    }
    for (int i = 0; i < m_vertexNum; i++) {
        m_vertex[i].~CGLibVtxVertex();
    }
    for (int i = 0; i < m_etcVertexNum; i++) {
        m_etcVertex[i].~CGLibVtxVertex();
    }
    for (int i = 0; i < m_indexNum; i++) {
        m_index[i].~CGLibVtxIndex();
    }
    if (m_etc != nullptr) {
        m_etc->vertex->~CGLibVtxVertex();
        m_etc->uniform->~CGLibOneUniformBlock();
        m_etc = nullptr;
    }
    m_memPool->~CGLibVtlMemPool();
    if (m_work != nullptr) {
        mtl::MemManager::deallocate(m_work, 0, false);
        m_work = nullptr;
    }
}

void DrResMdoVertex::update() {
    if (m_stream != nullptr) {
        DrCalcStmListObj::ResTexObj* res = m_stream->getResVertexObj();
        if (res->m_flags & 1) {
            changeMemVertex(res->m_pData);
        }
    }
}

int DrResMdoVertex::getVertexMax(int index) const { return m_vertex[index].m_num; }

void DrResMdoVertex::render(int index) { m_index[index].drawIndex(); }

void DrResMdoVertex::renderIns(int index, int instances) { m_index[index].drawInsIndex(instances); }

grlib::CGLibVtxVertex* DrResMdoVertex::getWeightVertex() { return &m_vertex[m_weight->vertexNo]; }

int DrResMdoVertex::setWeightVertexBind(int index) {
    const VertexHead* head = reinterpret_cast<const VertexHead*>(m_vtxData);
    if (head->weightVertexNo[index] == 0) {
        return 0;
    }
    grlib::CGLibCtlVertex::setVertex(m_vertex[head->weightVertexNo[index]]);
    m_bindVertex = head->weightVertexNo[index];
    return m_vertex[head->weightVertexNo[index]].m_num;
}

const DrResMdoVertex::WeightInfo* DrResMdoVertex::getWeightVertexInfo(int no, int lv) {
    const unsigned short* table = reinterpret_cast<const unsigned short*>(m_vtxData + m_weight->tableOffset);
    unsigned int info = table[lv * 9 + no];
    if (info == 0) return nullptr;
    return reinterpret_cast<const WeightInfo*>(m_vtxData + m_weight->infoOffset + (info - 1) * sizeof(WeightInfo));
}

void DrResMdoVertex::setEtcVertexBind(int index, int slot) {
    m_bindVertex = -1;
    grlib::CGLibCtlVertex::setAddVertex(m_etcVertex[m_bindTbl[index].vertexNo], 0, slot, 0);
}

void DrResMdoVertex::setMofBlendVertexBind(grlib::CGLibOneUniformArray* array, int index, int slot) {
    m_bindVertex = -1;
    unsigned int no = m_bindTbl[index].uniformNo;
    grlib::CGLibCtlVertex::setUniformVertex(array->m_pArray[no], m_etcData[no].stride, 0, slot, 0);
}

void DrResMdoVertex::setVertexBind(int index) {
    if (m_bindVertex != index) {
        grlib::CGLibCtlVertex::setVertex(m_vertex[index]);
        m_bindVertex = index;
    }
}

// SW2 inlines DrResWrkClipList::update here.
void DrResMdoSeamWrkPosInst::update() {
    if (!(m_flags & 2) && m_clipList != nullptr) {
        m_clipList->update(DrMan::getIns()->m_calcMan->m_pClipMan);
    }
}

void DrResMdoSeamWrkPosInst::seachReadTreeMdl(unsigned int mask) {
    m_flags &= ~1;
    if (m_sub == nullptr) {
        return;
    }
    for (int i = 0; i < m_sub->m_treeNum; i++) {
        if ((m_subTbl10[i].m_mask & mask) == 0) {
            chankReadTreeMdl(&m_subTbl10[i], s_pParmRead->m_readPos);
        }
    }
    for (int j = 0; j < s_pParmRead->m_posCnt; j++) {
        for (int i = 0; i < m_sub->m_treeNum; i++) {
            if ((m_subTbl10[i].m_mask & mask) == 0) {
                chankReadTreeMdl(&m_subTbl10[i], s_pParmRead->m_pos[j]);
            }
        }
    }
}

}  // namespace ml

