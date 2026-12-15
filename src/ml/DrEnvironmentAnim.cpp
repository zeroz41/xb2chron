// xbrd's library (its vector.h, algorithm.h and fixed_list.h assertions cite xbrd's mcl path)
#define MM_LIB_FROM_XBRD
#include "classes/ml/DrLightObj.h"
#include "classes/ml/DrLightObjDir.h"
#include "classes/ml/DrLightObjPnt.h"
#include "classes/ml/DrLightObjSpt.h"
#include "classes/ml/DrEnvironmentObj.h"
#include "classes/ml/DrEnvironmentObjLgt.h"
#include "ml/DrPixlMan.h"
#include "ml/DrPixlShadowMan.h"
#include "ml/DrAPGxType.h"
#include "ml/DrShdLgtGlobalIBL.h"
#include "ml/DrShdLgtMan.h"
#include "classes/ml/DrFogObjGbl.h"
#include "classes/ml/DrGlobalIBLPack.h"
#include "ml/DrFogMan.h"
#include "ml/DrLightMan.h"
#include "classes/ml/irrvol/MemHandlebaseAllocator.h"
#include "classes/ml/DrAPCache.h"
#include "classes/ml/DrEnvironmentObj.h"
#include "classes/ml/DrEnvironmentObjLgt.h"
#include "classes/ml/DrFogObjGbl.h"
#include "classes/ml/DrGlobalIBLPack.h"
#include "classes/ml/DrLightObj.h"
#include "classes/ml/DrLightObjAmb.h"
#include "classes/ml/DrLightObjDir.h"
#include "classes/ml/DrLightObjLocalIBL.h"
#include "classes/ml/DrLightObjPnt.h"
#include "classes/ml/DrLightObjSpt.h"
#include "classes/ml/DrMan.h"
#include "classes/ml/DrMdoCtlDammy.h"
#include "classes/ml/DrMdoCtlSeamAll.h"
#include "classes/ml/DrMdoMat.h"
#include "classes/ml/DrMdoZSortObj.h"
#include "classes/ml/DrShdLgtClustered.h"
#include "classes/ml/DrShdLgtHybrid.h"
#include "classes/ml/FileResTh.h"
#include "classes/ml/irrvol/MemHandlebaseAllocator.h"
#include "grlib/CGLibCtl.h"
#include "grlib/CGLibTexture.h"
#include "math.h"
#include "ml/CriticalSection.h"
#include "ml/DrAPGxType.h"
#include "ml/DrCalcMan.h"
#include "ml/DrCalcViewWork.h"
#include "ml/DrEnvColiMan.h"
#include "ml/DrEnvironmentAnim.h"
#include "ml/DrEnvironmentLgtList.h"
#include "ml/DrEnvironmentMan.h"
#include "ml/DrFogMan.h"
#include "ml/DrIBLColiAcc.h"
#include "ml/DrIBLMan.h"
#include "ml/DrIBLObj.h"
#include "ml/DrIniSys.h"
#include "ml/DrIrrVolMan.h"
#include "ml/irrvol/DrIrrVolCascade.h"
#include "ml/DrLightObjGlobalIBL.h"
#include "ml/DrLightMan.h"
#include "ml/DrMdoAnim.h"
#include "ml/DrMdoSetup.h"
#include "ml/DrPixlDeferred.h"
#include "ml/DrPixlMan.h"
#include "ml/DrPixlPostMan.h"
#include "ml/DrPixlPostObjCubeMapIBL.h"
#include "ml/DrPixlPostParm.h"
#include "ml/DrPixlShadowCacheMan.h"
#include "ml/DrPixlShadowMan.h"
#include "ml/DrResMdoMat.h"
#include "ml/DrResQueryObj.h"
#include "ml/DrResWrkClipList.h"
#include "ml/DrShdLgtGlobalIBL.h"
#include "ml/DrShdLgtMan.h"
#include "ml/DrShdMan.h"
#include "ml/MdoWrkMatRes.h"
#include "ml/MdsMatInfoHeader.h"
#include "ml/MlMem.h"
#include "mm/Math.h"
#include "mm/Vec3NA.h"
#include "mtl/MemManager.h"
#include "mm/mtl/Vector.h"
#include "mm/mtl/FixedList.h"

namespace ml {

void DrLightObjPnt::setMat(const mm::Mat44& mtx) {
    m_mat = mtx;
    m_pos = m_mat.getTrans();
}

void DrLightObjSpt::setMat(const mm::Mat44& mtx) {
    m_mat = mtx;
    float x = m_mat.m[0][0] * 0.0f + m_mat.m[1][0] * 0.0f - m_mat.m[2][0];
    float y = m_mat.m[0][1] * 0.0f + m_mat.m[1][1] * 0.0f - m_mat.m[2][1];
    float z = m_mat.m[0][2] * 0.0f + m_mat.m[1][2] * 0.0f - m_mat.m[2][2];
    m_dir.z = z;
    m_dir.y = y;
    m_dir.x = x;
    m_dir.normalizeEst();
    m_pos = m_mat.getTrans();
}

void DrLightObjPnt::setPos(const mm::Vec3& pos) {
    m_pos = pos;
    m_mat.setTransRow(pos);
}

void DrLightObjSpt::setPos(const mm::Vec3& pos) {
    m_pos = pos;
    m_mat.setTransRow(pos);
}

void DrEnvironmentAnim::envlgt_amb_color_R(const LgtAnimInf* info, float frame) {
    m_color[0] = getHermiteAttr(info, frame);
}

void DrEnvironmentAnim::envlgt_amb_color_G(const LgtAnimInf* info, float frame) {
    m_color[1] = getHermiteAttr(info, frame);
}

void DrEnvironmentAnim::envlgt_amb_color_B(const LgtAnimInf* info, float frame) {
    m_color[2] = getHermiteAttr(info, frame);
}

void DrEnvironmentAnim::envlgt_amb_color_Intensity(const LgtAnimInf* info, float frame) {
    m_intensity = getHermiteAttr(info, frame);
}

void DrEnvironmentAnim::envlgt_amb_non(const LgtAnimInf*, float) {}

// 1.0.0 keeps an out-of-line copy (0x71007DC7BC); 3.0.1's linker dropped it, every caller inlines it.
inline float DrEnvironmentAnim::getHermiteAttr(const LgtAnimInf* info, float frame) {
    if (info->m_startFrame >= frame) {
        return m_hermiteKeys[info->m_start].m_value;
    }
    if (info->m_endFrame <= frame) {
        return m_hermiteKeys[info->m_start + info->m_keyNum - 1].m_value;
    }
    const LgtAnimKey* key = &m_hermiteKeys[info->m_start + 1];
    for (int i = 1; i < info->m_keyNum; i++, key++) {
        float keyFrame = key->m_frame;
        if (keyFrame > frame) {
            const LgtAnimKey* prev = key - 1;
            float prevFrame = prev->m_frame;
            float range = keyFrame - prevFrame;
            float t = (frame - prevFrame) / range;
            float t2 = t * t;
            float t3 = t * t2;
            float t2x3 = 3.0f * t2;
            float h00 = 2.0f * t3 - t2x3 + 1.0f;
            float h10 = t3 - 2.0f * t2 + t;
            float h01 = t2x3 - 2.0f * t3;
            float h11 = t3 - t2;
            return prev->m_value * h00 + prev->m_outTangent * h10 + key->m_value * h01 + key->m_inTangent * h11;
        }
    }
    return 0.0f;
}

void DrEnvironmentAnim::envlgt_dir_color_R(DrLightObjDir* obj, const LgtAnimInf* info, float frame) {
    m_color[0] = getHermiteAttr(info, frame);
}

void DrEnvironmentAnim::envlgt_dir_color_G(DrLightObjDir* obj, const LgtAnimInf* info, float frame) {
    m_color[1] = getHermiteAttr(info, frame);
}

void DrEnvironmentAnim::envlgt_dir_color_B(DrLightObjDir* obj, const LgtAnimInf* info, float frame) {
    m_color[2] = getHermiteAttr(info, frame);
}

void DrEnvironmentAnim::envlgt_dir_color_Intensity(DrLightObjDir* obj, const LgtAnimInf* info, float frame) {
    m_intensity = getHermiteAttr(info, frame);
}

void DrEnvironmentAnim::envlgt_dir_spe_Intensity(DrLightObjDir*, const LgtAnimInf*, float) {}

void DrEnvironmentAnim::envlgt_dir_non(DrLightObjDir*, const LgtAnimInf*, float) {}

void DrEnvironmentAnim::envlgt_dir_texonoff(DrLightObjDir*, const LgtAnimInf*, float) {}

void DrEnvironmentAnim::envlgt_dir_texofsX(DrLightObjDir*, const LgtAnimInf*, float) {}

void DrEnvironmentAnim::envlgt_dir_texofsY(DrLightObjDir*, const LgtAnimInf*, float) {}

void DrEnvironmentAnim::envlgt_dir_size(DrLightObjDir*, const LgtAnimInf*, float) {}

void DrEnvironmentAnim::envlgt_dir_rotz(DrLightObjDir* obj, const LgtAnimInf* info, float frame) {
    m_anmVal[2] = getHermiteAttr(info, frame);
}

void DrEnvironmentAnim::envlgt_dir_roty(DrLightObjDir* obj, const LgtAnimInf* info, float frame) {
    m_anmVal[1] = getHermiteAttr(info, frame);
}

void DrEnvironmentAnim::envlgt_dir_rotx(DrLightObjDir* obj, const LgtAnimInf* info, float frame) {
    m_anmVal[0] = getHermiteAttr(info, frame);
}

void DrEnvironmentAnim::envlgt_pnt_color_R(DrLightObjPnt* obj, const LgtAnimInf* info, float frame) {
    m_color[0] = getHermiteAttr(info, frame);
}

void DrEnvironmentAnim::envlgt_pnt_color_G(DrLightObjPnt* obj, const LgtAnimInf* info, float frame) {
    m_color[1] = getHermiteAttr(info, frame);
}

void DrEnvironmentAnim::envlgt_pnt_color_B(DrLightObjPnt* obj, const LgtAnimInf* info, float frame) {
    m_color[2] = getHermiteAttr(info, frame);
}

void DrEnvironmentAnim::envlgt_pnt_color_Intensity(DrLightObjPnt* obj, const LgtAnimInf* info, float frame) {
    m_intensity = getHermiteAttr(info, frame);
}

void DrEnvironmentAnim::envlgt_pnt_spe_Intensity(DrLightObjPnt* obj, const LgtAnimInf* info, float frame) {
    obj->m_speIntensity = getHermiteAttr(info, frame);
}

void DrEnvironmentAnim::envlgt_pnt_non(DrLightObjPnt*, const LgtAnimInf*, float) {}

void DrEnvironmentAnim::envlgt_pnt_texonoff(DrLightObjPnt*, const LgtAnimInf*, float) {}

void DrEnvironmentAnim::envlgt_pnt_texofsX(DrLightObjPnt*, const LgtAnimInf*, float) {}

void DrEnvironmentAnim::envlgt_pnt_texofsY(DrLightObjPnt*, const LgtAnimInf*, float) {}

void DrEnvironmentAnim::envlgt_pnt_size(DrLightObjPnt* obj, const LgtAnimInf* info, float frame) {
    obj->m_size = getHermiteAttr(info, frame);
}

void DrEnvironmentAnim::envlgt_pnt_rotz(DrLightObjPnt* obj, const LgtAnimInf* info, float frame) {
    m_anmVal[2] = getHermiteAttr(info, frame);
}

void DrEnvironmentAnim::envlgt_pnt_roty(DrLightObjPnt* obj, const LgtAnimInf* info, float frame) {
    m_anmVal[1] = getHermiteAttr(info, frame);
}

void DrEnvironmentAnim::envlgt_pnt_rotx(DrLightObjPnt* obj, const LgtAnimInf* info, float frame) {
    m_anmVal[0] = getHermiteAttr(info, frame);
}

void DrEnvironmentAnim::envlgt_spt_color_R(DrLightObjSpt* obj, const LgtAnimInf* info, float frame) {
    m_color[0] = getHermiteAttr(info, frame);
}

void DrEnvironmentAnim::envlgt_spt_color_G(DrLightObjSpt* obj, const LgtAnimInf* info, float frame) {
    m_color[1] = getHermiteAttr(info, frame);
}

void DrEnvironmentAnim::envlgt_spt_color_B(DrLightObjSpt* obj, const LgtAnimInf* info, float frame) {
    m_color[2] = getHermiteAttr(info, frame);
}

void DrEnvironmentAnim::envlgt_spt_color_Intensity(DrLightObjSpt* obj, const LgtAnimInf* info, float frame) {
    m_intensity = getHermiteAttr(info, frame);
}

void DrEnvironmentAnim::envlgt_spt_spe_Intensity(DrLightObjSpt* obj, const LgtAnimInf* info, float frame) {
    obj->m_speIntensity = getHermiteAttr(info, frame);
}

void DrEnvironmentAnim::envlgt_spt_angle(DrLightObjSpt* obj, const LgtAnimInf* info, float frame) {
    obj->m_angle = getHermiteAttr(info, frame);
}

void DrEnvironmentAnim::envlgt_spt_texonoff(DrLightObjSpt*, const LgtAnimInf*, float) {}

void DrEnvironmentAnim::envlgt_spt_texofsX(DrLightObjSpt*, const LgtAnimInf*, float) {}

void DrEnvironmentAnim::envlgt_spt_texofsY(DrLightObjSpt*, const LgtAnimInf*, float) {}

void DrEnvironmentAnim::envlgt_spt_size(DrLightObjSpt* obj, const LgtAnimInf* info, float frame) {
    obj->m_size = getHermiteAttr(info, frame);
}

void DrEnvironmentAnim::envlgt_spt_rotz(DrLightObjSpt* obj, const LgtAnimInf* info, float frame) {
    m_anmVal[2] = getHermiteAttr(info, frame);
}

void DrEnvironmentAnim::envlgt_spt_roty(DrLightObjSpt* obj, const LgtAnimInf* info, float frame) {
    m_anmVal[1] = getHermiteAttr(info, frame);
}

void DrEnvironmentAnim::envlgt_spt_rotx(DrLightObjSpt* obj, const LgtAnimInf* info, float frame) {
    m_anmVal[0] = getHermiteAttr(info, frame);
}

void DrEnvironmentAnim::envlgt_trans_posx(const LgtAnimInf* info, float frame) {
    m_anmVal[0] = getHermiteAttr(info, frame);
}

void DrEnvironmentAnim::envlgt_trans_posy(const LgtAnimInf* info, float frame) {
    m_anmVal[1] = getHermiteAttr(info, frame);
}

void DrEnvironmentAnim::envlgt_trans_posz(const LgtAnimInf* info, float frame) {
    m_anmVal[2] = getHermiteAttr(info, frame);
}

void DrEnvironmentAnim::envfog_parm_color_R(DrFogObjGbl* obj, const LgtAnimInf* info, float frame) {
    m_color[0] = getHermiteAttr(info, frame);
}

void DrEnvironmentAnim::envfog_parm_color_G(DrFogObjGbl* obj, const LgtAnimInf* info, float frame) {
    m_color[1] = getHermiteAttr(info, frame);
}

void DrEnvironmentAnim::envfog_parm_color_B(DrFogObjGbl* obj, const LgtAnimInf* info, float frame) {
    m_color[2] = getHermiteAttr(info, frame);
}

void DrEnvironmentAnim::envfog_parm_color_sideR(DrFogObjGbl* obj, const LgtAnimInf* info, float frame) {
    m_sideColor[0] = getHermiteAttr(info, frame);
}

void DrEnvironmentAnim::envfog_parm_color_sideG(DrFogObjGbl* obj, const LgtAnimInf* info, float frame) {
    m_sideColor[1] = getHermiteAttr(info, frame);
}

void DrEnvironmentAnim::envfog_parm_color_sideB(DrFogObjGbl* obj, const LgtAnimInf* info, float frame) {
    m_sideColor[2] = getHermiteAttr(info, frame);
}

void DrEnvironmentAnim::envfog_parm_near(DrFogObjGbl* obj, const LgtAnimInf* info, float frame) {
    obj->m_near = getHermiteAttr(info, frame);
}

void DrEnvironmentAnim::envfog_parm_far(DrFogObjGbl* obj, const LgtAnimInf* info, float frame) {
    obj->m_far = getHermiteAttr(info, frame);
}

void DrEnvironmentAnim::envfog_parm_str(DrFogObjGbl* obj, const LgtAnimInf* info, float frame) {
    obj->m_str = getHermiteAttr(info, frame);
}

void DrEnvironmentAnim::envfog_parm_pow(DrFogObjGbl* obj, const LgtAnimInf* info, float frame) {
    obj->m_pow = getHermiteAttr(info, frame);
}

void DrEnvironmentAnim::envfog_parm_color_sunR(DrFogObjGbl* obj, const LgtAnimInf* info, float frame) {
    m_sunColor[0] = getHermiteAttr(info, frame);
}

void DrEnvironmentAnim::envfog_parm_color_sunG(DrFogObjGbl* obj, const LgtAnimInf* info, float frame) {
    m_sunColor[1] = getHermiteAttr(info, frame);
}

void DrEnvironmentAnim::envfog_parm_color_sunB(DrFogObjGbl* obj, const LgtAnimInf* info, float frame) {
    m_sunColor[2] = getHermiteAttr(info, frame);
}

void (DrEnvironmentAnim::*DrEnvironmentAnim::s_pCallAmb[13])(const LgtAnimInf*, float) = {
    &DrEnvironmentAnim::envlgt_amb_color_R,
    &DrEnvironmentAnim::envlgt_amb_color_G,
    &DrEnvironmentAnim::envlgt_amb_color_B,
    &DrEnvironmentAnim::envlgt_amb_color_Intensity,
    &DrEnvironmentAnim::envlgt_amb_non,
    &DrEnvironmentAnim::envlgt_amb_non,
    &DrEnvironmentAnim::envlgt_amb_non,
    &DrEnvironmentAnim::envlgt_amb_non,
    &DrEnvironmentAnim::envlgt_amb_non,
    &DrEnvironmentAnim::envlgt_amb_non,
    &DrEnvironmentAnim::envlgt_amb_non,
    &DrEnvironmentAnim::envlgt_amb_non,
    &DrEnvironmentAnim::envlgt_amb_non,
};

void (DrEnvironmentAnim::*DrEnvironmentAnim::s_pCallDir[13])(DrLightObjDir*, const LgtAnimInf*, float) = {
    &DrEnvironmentAnim::envlgt_dir_color_R,
    &DrEnvironmentAnim::envlgt_dir_color_G,
    &DrEnvironmentAnim::envlgt_dir_color_B,
    &DrEnvironmentAnim::envlgt_dir_color_Intensity,
    &DrEnvironmentAnim::envlgt_dir_spe_Intensity,
    &DrEnvironmentAnim::envlgt_dir_non,
    &DrEnvironmentAnim::envlgt_dir_texonoff,
    &DrEnvironmentAnim::envlgt_dir_texofsX,
    &DrEnvironmentAnim::envlgt_dir_texofsY,
    &DrEnvironmentAnim::envlgt_dir_size,
    &DrEnvironmentAnim::envlgt_dir_rotz,
    &DrEnvironmentAnim::envlgt_dir_roty,
    &DrEnvironmentAnim::envlgt_dir_rotx,
};

void (DrEnvironmentAnim::*DrEnvironmentAnim::s_pCallPnt[13])(DrLightObjPnt*, const LgtAnimInf*, float) = {
    &DrEnvironmentAnim::envlgt_pnt_color_R,
    &DrEnvironmentAnim::envlgt_pnt_color_G,
    &DrEnvironmentAnim::envlgt_pnt_color_B,
    &DrEnvironmentAnim::envlgt_pnt_color_Intensity,
    &DrEnvironmentAnim::envlgt_pnt_spe_Intensity,
    &DrEnvironmentAnim::envlgt_pnt_non,
    &DrEnvironmentAnim::envlgt_pnt_texonoff,
    &DrEnvironmentAnim::envlgt_pnt_texofsX,
    &DrEnvironmentAnim::envlgt_pnt_texofsY,
    &DrEnvironmentAnim::envlgt_pnt_size,
    &DrEnvironmentAnim::envlgt_pnt_rotz,
    &DrEnvironmentAnim::envlgt_pnt_roty,
    &DrEnvironmentAnim::envlgt_pnt_rotx,
};

void (DrEnvironmentAnim::*DrEnvironmentAnim::s_pCallSpt[13])(DrLightObjSpt*, const LgtAnimInf*, float) = {
    &DrEnvironmentAnim::envlgt_spt_color_R,
    &DrEnvironmentAnim::envlgt_spt_color_G,
    &DrEnvironmentAnim::envlgt_spt_color_B,
    &DrEnvironmentAnim::envlgt_spt_color_Intensity,
    &DrEnvironmentAnim::envlgt_spt_spe_Intensity,
    &DrEnvironmentAnim::envlgt_spt_angle,
    &DrEnvironmentAnim::envlgt_spt_texonoff,
    &DrEnvironmentAnim::envlgt_spt_texofsX,
    &DrEnvironmentAnim::envlgt_spt_texofsY,
    &DrEnvironmentAnim::envlgt_spt_size,
    &DrEnvironmentAnim::envlgt_spt_rotz,
    &DrEnvironmentAnim::envlgt_spt_roty,
    &DrEnvironmentAnim::envlgt_spt_rotx,
};

void (DrEnvironmentAnim::*DrEnvironmentAnim::s_pTransAnim[3])(const LgtAnimInf*, float) = {
    &DrEnvironmentAnim::envlgt_trans_posx,
    &DrEnvironmentAnim::envlgt_trans_posy,
    &DrEnvironmentAnim::envlgt_trans_posz,
};

void (DrEnvironmentAnim::*DrEnvironmentAnim::s_pFogAnim[13])(DrFogObjGbl*, const LgtAnimInf*, float) = {
    &DrEnvironmentAnim::envfog_parm_color_R,
    &DrEnvironmentAnim::envfog_parm_color_G,
    &DrEnvironmentAnim::envfog_parm_color_B,
    &DrEnvironmentAnim::envfog_parm_color_sideR,
    &DrEnvironmentAnim::envfog_parm_color_sideG,
    &DrEnvironmentAnim::envfog_parm_color_sideB,
    &DrEnvironmentAnim::envfog_parm_near,
    &DrEnvironmentAnim::envfog_parm_far,
    &DrEnvironmentAnim::envfog_parm_str,
    &DrEnvironmentAnim::envfog_parm_pow,
    &DrEnvironmentAnim::envfog_parm_color_sunR,
    &DrEnvironmentAnim::envfog_parm_color_sunG,
    &DrEnvironmentAnim::envfog_parm_color_sunB,
};

DrFogObjGbl::~DrFogObjGbl() {}

void DrFogObjGbl::update() {}

// --- DrEnvironmentObj ---
void DrEnvironmentObj::release() {
    m_flags |= FLAG_RELEASE << DrMan::s_nTriStockIdx;
}

float DrEnvironmentObj::getFrame() const {
    return m_frame;
}

float DrEnvironmentObj::getMaxFrame() const {
    return m_maxFrame;
}

void DrEnvironmentObj::setFrameSpd(float spd) {
    m_frameSpd = spd;
}

float DrEnvironmentObj::getFrameSpd() {
    return m_frameSpd;
}

// --- DrEnvironmentObjLgt ---
DrEnvironmentObjLgt::~DrEnvironmentObjLgt() {
    releaseLgt();
}

void DrEnvironmentObjLgt::releaseLgt() {
    if (m_lgtNum != 0) {
        if (m_lgtArrayNum[0] != 0 && m_ambLgt != nullptr) {
            for (int i = 0; i < m_lgtArrayNum[0]; i++) {
                m_ambLgt[i].~DrLightObjAmb();
            }
        }
        if (m_lgtArrayNum[1] != 0 && m_dirLgt != nullptr) {
            for (int i = 0; i < m_lgtArrayNum[1]; i++) {
                m_dirLgt[i].~DrLightObjDir();
            }
        }
        if (m_lgtArrayNum[2] != 0 && m_pntLgt != nullptr) {
            for (int i = 0; i < m_lgtArrayNum[2]; i++) {
                m_pntLgt[i].~DrLightObjPnt();
            }
        }
        if (m_lgtArrayNum[3] != 0 && m_sptLgt != nullptr) {
            for (int i = 0; i < m_lgtArrayNum[3]; i++) {
                m_sptLgt[i].~DrLightObjSpt();
            }
        }
        if (m_lgtArrayNum[4] != 0 && m_iblLgt != nullptr) {
            for (int i = 0; i < m_lgtArrayNum[4]; i++) {
                m_iblLgt[i].~DrLightObjLocalIBL();
            }
        }
        m_lgtNum = 0;
    }
    if (m_fogObjNum != 0) {
        for (int i = 0; i < m_fogObjNum; i++) {
            m_fogObj[i].~DrFogObjGbl();
        }
        m_fogObjNum = 0;
    }
    if (m_texBufNum != 0) {
        for (int i = 0; i < m_texBufNum; i++) {
            m_texBuf[i].release();
        }
        m_texBufNum = 0;
        m_texBuf = nullptr;
    }
    if (m_work4 != nullptr) {
        mtl::MemManager::deallocate(m_work4, 0, false);
        m_work4 = nullptr;
    }
}

void DrEnvironmentObjLgt::resourceInit() {
    setupLgt(m_lgtArg);
}

void DrEnvironmentObjLgt::setupPoint(DrEnvironmentLgtList* list, DrLightObjPnt* light, const LgtObjData* data,
                                     const LgtPosData* pos) {
    mm::Col3 col(data->m_color[0], data->m_color[1], data->m_color[2]);
    float r = col.r * data->m_intensity;
    float g = col.g * data->m_intensity;
    float b = col.b * data->m_intensity;
    const LgtParamData* param =
        reinterpret_cast<const LgtParamData*>(static_cast<const char*>(m_resource) + data->m_paramOfs);
    light->m_color.r = r;
    light->m_color.g = g;
    light->m_color.b = b;
    light->setMat(pos->m_mat);
    light->m_speIntensity = param->m_speIntensity;
    light->m_size = pos->m_range;
    light->m_paramC = param->m_paramC;
    light->m_lightParam = data->m_param == 0.0f ? 1.0f : data->m_param;
    if (data->m_flags & 0x10) {
        light->m_flags |= 0x800;
    }
    if (param->m_kind == 1) {
        light->m_flags |= 2;
    }
    if (data->m_flags2 & 0x10) {
        light->m_flags |= DrLightObj::FLAG_SUBTRACT;
    }
    list->m_light = light;
}

void DrEnvironmentObjLgt::setupSpot(DrEnvironmentLgtList* list, DrLightObjSpt* light, const LgtObjData* data,
                                    const LgtPosData* pos) {
    mm::Col3 col(data->m_color[0], data->m_color[1], data->m_color[2]);
    float g = col.g * data->m_intensity;
    float r = col.r * data->m_intensity;
    float b = col.b * data->m_intensity;
    const LgtParamData* param =
        reinterpret_cast<const LgtParamData*>(static_cast<const char*>(m_resource) + data->m_paramOfs);
    light->m_color.r = r;
    light->m_color.g = g;
    light->m_color.b = b;
    light->setMat(pos->m_mat);
    light->m_size = pos->m_range;
    light->m_angle = param->m_angle;
    light->m_paramC = param->m_paramC;
    float falloff = param->m_falloff;
    if (falloff <= 0.0f) {
        falloff = 4.0f;
    }
    light->m_falloff = falloff;
    light->m_lightParam = data->m_param == 0.0f ? 1.0f : data->m_param;
    if (data->m_flags & 0x10) {
        light->m_flags |= 0x800;
    }
    if (param->m_kind == 1) {
        light->m_flags |= 2;
    }
    if (data->m_flagBits & 0x1000) {
        light->m_flags |= DrLightObj::FLAG_CHAR_SHADOW;
    }
    if (data->m_flagBits & 0x2000) {
        light->m_flags |= DrLightObj::FLAG_BASE_MAP_SHADOW;
    }
    if (data->m_flagBits & 0x4000) {
        light->m_flags |= DrLightObj::FLAG_INST_MAP_SHADOW;
    }
    if (data->m_flagBits & 0x8000) {
        light->m_flags |= DrLightObj::FLAG_INST_SEL_MAP_SHADOW;
    }
    if (data->m_flagBits & 0x10000000) {
        light->m_flags |= DrLightObj::FLAG_SUBTRACT;
    }
    light->m_lightParam2 = param->m_lightParam2;
    light->m_penumbraRate = param->m_speIntensity;
    light->m_spotParam = param->m_spotParam;
    list->m_light = light;
}

void DrLightObjDir::setMat(const float* mtx) {
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            m_mat.m[i][j] = mtx[i * 4 + j];
        }
    }
    m_dir.x = m_mat.m[0][0] * 0.0f + m_mat.m[1][0] * 0.0f - m_mat.m[2][0];
    m_dir.y = m_mat.m[0][1] * 0.0f + m_mat.m[1][1] * 0.0f - m_mat.m[2][1];
    m_dir.z = m_mat.m[0][2] * 0.0f + m_mat.m[1][2] * 0.0f - m_mat.m[2][2];
    float length = m_dir.length();
    if (length <= 1e-6f) {
        m_dir = mm::Vec3::zero;
    } else {
        float scale = 1.0f / length;
        m_dir.x = scale * m_dir.x;
        m_dir.y = scale * m_dir.y;
        m_dir.z = scale * m_dir.z;
    }
}

void DrLightObjSpt::setMat(const float* mtx) {
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            m_mat.m[i][j] = mtx[i * 4 + j];
        }
    }
    m_dir.x = m_mat.m[0][0] * 0.0f + m_mat.m[1][0] * 0.0f - m_mat.m[2][0];
    m_dir.y = m_mat.m[0][1] * 0.0f + m_mat.m[1][1] * 0.0f - m_mat.m[2][1];
    m_dir.z = m_mat.m[0][2] * 0.0f + m_mat.m[1][2] * 0.0f - m_mat.m[2][2];
    float length = m_dir.length();
    if (length <= 1e-6f) {
        m_dir = mm::Vec3::zero;
    } else {
        float scale = 1.0f / length;
        m_dir.x = scale * m_dir.x;
        m_dir.y = scale * m_dir.y;
        m_dir.z = scale * m_dir.z;
    }
    m_pos = m_mat.getTrans();
}

void DrEnvironmentObjLgt::changeMemCall(const void* resource) {
    m_resource = resource;
    const char* res = static_cast<const char*>(resource);
    const LgtResHeader* header = static_cast<const LgtResHeader*>(resource);
    if (header->m_lgtOfs != 0) {
        const LgtResLgtSection* lgt = reinterpret_cast<const LgtResLgtSection*>(res + header->m_lgtOfs);
        const LgtObjData* data = reinterpret_cast<const LgtObjData*>(res + lgt->m_dataOfs);
        m_lgtData = data;
        auto setAnim = [&](const LgtResAnimSection* anim) {
            m_anim.m_frameRange = reinterpret_cast<const EnvFrameRange*>(res + anim->m_table[0].m_ofs);
            m_anim.m_animInf = reinterpret_cast<const LgtAnimInf*>(res + anim->m_table[1].m_ofs);
            m_anim.m_hermiteKeys = reinterpret_cast<const LgtAnimKey*>(res + anim->m_table[2].m_ofs);
            m_anim.m_animData3 = res + anim->m_table[3].m_ofs;
            m_anim.m_animData4 = res + anim->m_table[4].m_ofs;
        };
        if (header->m_animOfs != 0) {
            setAnim(reinterpret_cast<const LgtResAnimSection*>(res + header->m_animOfs));
        } else if (lgt->m_animOfs != 0) {
            setAnim(reinterpret_cast<const LgtResAnimSection*>(res + lgt->m_animOfs));
        }
        const LgtResPosSection* posSection = reinterpret_cast<const LgtResPosSection*>(res + header->m_posOfs);
        const LgtPosData* pos = reinterpret_cast<const LgtPosData*>(res + posSection->m_posOfs);
        m_posTree = reinterpret_cast<const LgtPosTreeRange*>(res + posSection->m_treeOfs);
        int num = posSection->m_num;
        for (int i = 0; i < num; i++, data++, pos++) {
            m_lgtList[i].m_data = data;
            m_lgtList[i].m_posData = pos;
        }
    }
    if (header->m_fogOfs != 0) {
        const char* base = static_cast<const char*>(m_resource);
        m_fogData = reinterpret_cast<const LgtGlbFogObj*>(
            base + *reinterpret_cast<const unsigned int*>(base + header->m_fogOfs));
    }
    if (header->m_flags & 1) {
        m_work2->changeMemCall(static_cast<const unsigned char*>(m_resource), header->m_clipNum);
    }
    if (header->m_timeOfs != 0) {
        const char* base = static_cast<const char*>(m_resource);
        const LgtResOfsSection* time = reinterpret_cast<const LgtResOfsSection*>(base + header->m_timeOfs);
        m_time.m_timeSection = time;
        m_time.m_timeData = reinterpret_cast<const char*>(time) + time->m_ofs;
    }
    if (header->m_ofs24 != 0) {
        const char* base = static_cast<const char*>(m_resource);
        m_work3 = base + reinterpret_cast<const LgtResOfsSection*>(base + header->m_ofs24)->m_ofs;
    }
}

void DrEnvironmentObjLgt::setFrame(float frame) {
    m_frame = frame;
    for (int i = 0; i < m_anim.m_rangeNum; i++) {
        float end = m_anim.m_frameRange[i].m_endFrame;
        m_anim.m_rangeFrame[i] = end < frame ? end : frame;
    }
}

void DrEnvironmentObjLgt::update() {
    if (!(m_flags & FLAG_HIDE)) {
        DrMan* drMan = m_drMan;
        DrPixlPostParm* postParm = drMan->m_postParm[drMan->m_postParmIdx];
        int weatherNum = m_weatherNum;
        m_time.m_hour = drMan->m_hour;
        m_weatherNum = postParm->m_weatherNum;
        m_time.setWeatherNum(drMan, weatherNum != m_weatherNum, m_lgtArg);
        m_updateReq = 0;
        if (m_lgtNum != 0) {
            updatePosLgt();
        }
        if (m_fogObjNum != 0) {
            DrCalcViewWork* work = m_drMan->m_calcMan->m_pViewWork;
            const char* res = static_cast<const char*>(m_resource);
            const LgtResHeader* header = static_cast<const LgtResHeader*>(m_resource);
            const LgtGlbFogObj* fog =
                reinterpret_cast<const LgtGlbFogObj*>(res + *reinterpret_cast<const unsigned int*>(res + header->m_fogOfs));
            for (int i = 0; i < m_fogObjNum; i++, fog++) {
                (this->*s_pCallFogCall[fog->m_type])(&m_fogObj[i], work, fog);
            }
            m_fogMan->m_fogOn = true;
        }
    } else {
        // hidden: every light of the previous frame is released
        DrEnvironmentLgtList** renderList = m_renderList;
        m_renderList = m_prevRenderList;
        m_prevRenderList = renderList;
        m_renderList[0] = nullptr;
        m_prevRenderLgtNum = m_renderLgtNum;
        m_renderLgtNum = 0;
        DrEnvironmentLgtList** prevList = m_prevRenderList;
        for (int i = 0; i < m_prevRenderLgtNum; i++, prevList++) {
            DrEnvironmentLgtList* list = *prevList;
            (this->*s_pCallEnvRelase[list->m_data->m_type])(list->m_light);
        }
    }
}

void DrEnvironmentObjLgt::updatePosLgt() {
    unsigned int bitsSize = (m_lgtNum / 32 + 1) * 4;
    memset(m_calcBits, 0, bitsSize + (-bitsSize & 0x1F));
    DrEnvironmentLgtList** renderList = m_renderList;
    m_renderList = m_prevRenderList;
    m_prevRenderList = renderList;
    m_renderList[0] = nullptr;
    m_prevRenderLgtNum = m_renderLgtNum;
    m_renderLgtNum = 0;
    if (m_work2 != nullptr) {
        m_work2->update(m_drMan->m_calcMan->m_pClipMan);
    }
    DrCalcViewWork* work = m_drMan->m_calcMan->m_pViewWork;
    m_frame += m_frameSpd;
    if (m_maxFrame < m_frame) {
        m_frame = 0.0f;
    }
    m_viewPos.x = work->m_viewPos.x - m_offsetPos.x;
    m_viewPos.y = work->m_viewPos.y - m_offsetPos.y;
    m_viewPos.z = work->m_viewPos.z - m_offsetPos.z;
    if (!(m_flags & FLAG_OFS_MATRIX)) {
        if (m_offsetPos.x != m_prevOfsPos.x || m_offsetPos.y != m_prevOfsPos.y || m_offsetPos.z != m_prevOfsPos.z) {
            m_prevOfsPos.x = m_offsetPos.x;
            m_prevOfsPos.y = m_offsetPos.y;
            m_prevOfsPos.z = m_offsetPos.z;
            setupOfsPos();
        }
        calcTreePos(m_posTree, work);
    } else {
        setupCalcMatrix();
        for (int i = 0; i < m_lgtNum; i++) {
            calcLgtObj(i, work);
        }
    }
    DrEnvironmentLgtList** prevList = m_prevRenderList;
    for (int i = 0; i < m_prevRenderLgtNum; i++, prevList++) {
        DrEnvironmentLgtList* list = *prevList;
        int idx = list->m_idx;
        if ((m_calcBits[idx >> 5] & (1 << (idx & 0x1F))) == 0) {
            (this->*s_pCallEnvRelase[list->m_data->m_type])(list->m_light);
        }
    }
    if (m_updateReq & 2) {
        m_lightMan->m_ambColor = m_ambColor;
    }
}

void DrEnvironmentObjLgt::calcTreePos(const LgtPosTreeRange* node, DrCalcViewWork* work) {
    int lgtNum = node->m_lgtNum;
    if (lgtNum != 0) {
        const int* lgt = reinterpret_cast<const int*>(static_cast<const char*>(m_resource) + node->m_lgtOfs);
        for (int i = 0; i < lgtNum; i++) {
            calcLgtObj(*lgt++, work);
        }
    }
    int childNum = node->m_childNum;
    if (childNum != 0) {
        const unsigned short* child =
            reinterpret_cast<const unsigned short*>(static_cast<const char*>(m_resource) + node->m_childOfs);
        for (int i = 0; i < childNum; i++, child++) {
            const LgtPosTreeRange* range = m_posTree + *child;
            if (range->m_max[0] < m_viewPos.x || range->m_min[0] > m_viewPos.x || range->m_max[1] < m_viewPos.y ||
                range->m_min[1] > m_viewPos.y || range->m_max[2] < m_viewPos.z || range->m_min[2] > m_viewPos.z) {
                continue;
            }
            calcTreePos(range, work);
        }
    }
}

void DrEnvironmentObjLgt::calcLgtObj(int idx, DrCalcViewWork* work) {
    DrEnvironmentLgtList* list = &m_lgtList[idx];
    const LgtObjData* data = list->m_data;
    if (data->m_animFlags & 1) {
        const EnvFrameRange* range = &m_anim.m_frameRange[data->m_animIdx];
        float* frame = &m_anim.m_rangeFrame[data->m_animIdx];
        *frame += m_frameSpd;
        if (*frame > range->m_endFrame) {
            *frame = (range->m_endFrame - *frame) + range->m_loopFrame;
        }
    }
    if (data->m_calcFlags & 4) {
        list->m_rate = 1.0f;
    } else if (!(this->*s_pCallEnvChk[data->m_type])(list, work, data)) {
        return;
    }
    if ((this->*s_pCallCalcEnv[data->m_type])(list, work)) {
        m_calcBits[idx >> 5] |= 1 << (idx & 0x1F);
        list->m_light->update(m_lightMan);
        m_renderList[m_renderLgtNum] = list;
        m_renderLgtNum++;
    }
}

void DrEnvironmentObjLgt::renderLgt() {
    if (!(m_flags & FLAG_HIDE) && m_lgtNum != 0 && m_renderLgtNum != 0) {
        DrShdLgtMan* shdLgtMan = m_drMan->m_shdMan->m_lgtMan;
        DrEnvironmentLgtList** list = m_renderList;
        for (int i = 0; i < m_renderLgtNum; ++i, ++list) {
            DrEnvironmentLgtList* lgt = *list;
            DrLightObj* light = lgt->m_light;
            (this->*s_pCallLgtRender[lgt->m_data->m_type])(light, shdLgtMan);
        }
    }
}

void DrEnvironmentObjLgt::debugRenderLgt() {
    if (m_lgtNum != 0 && m_renderLgtNum != 0) {
        renderLgt();
    }
}

void DrEnvironmentObjLgt::debugRenderLgt2D() {
    if (!(m_flags & FLAG_HIDE) && m_lgtNum != 0 && (m_flags & FLAG_DEBUG_DISP_2D)) {
        DrShdLgtMan* shdLgtMan = m_drMan->m_shdMan->m_lgtMan;
        for (int i = 0; i < m_lgtNum; ++i) {
            DrEnvironmentLgtList* lgt = &m_lgtList[i];
            DrLightObj* light = lgt->m_light;
            (this->*s_pCallLgtRender2D[lgt->m_data->m_type])(light, shdLgtMan);
        }
    }
}

bool DrEnvironmentObjLgt::callback_Chk_Ambinet_Directional(DrEnvironmentLgtList* list, DrCalcViewWork*,
                                                           const LgtObjData* data) {
    if (data->m_flags & 1) {
        const LgtPosData* pos = list->m_posData;
        // Switch 2 subtracts the light's position as one vector (its fourth lane is m_radius)
        mm::Vec3 d = m_viewPos - *reinterpret_cast<const mm::Vec3*>(pos->m_pos);
        if (d.dot(d) > pos->m_radius * pos->m_radius) {
            return false;
        }
    }
    if (data->m_group != 0 && (m_flags & 4) && m_group != data->m_group) {
        return false;
    }
    list->m_rate = 1.0f;
    return true;
}

bool DrEnvironmentObjLgt::callback_Chk_Point(DrEnvironmentLgtList* list, DrCalcViewWork* work, const LgtObjData* data) {
    const LgtPosData* pos = list->m_posData;
    if (pos->m_id != 0) {
        int idx = pos->m_id - 1;
        if ((m_work2->m_work[idx >> 5] & (1 << (idx & 0x1F))) != 0) {
            return false;
        }
    }
    unsigned int dispIdx = pos->m_dispIdx;
    if (dispIdx != 0 && (*(m_drMan->m_dispOff.m_render->m_value.m_bits + (dispIdx >> 5)) & (1 << (dispIdx & 0x1F))) != 0) {
        return false;
    }
    if (data->m_flags & 1) {
        float dx = m_viewPos.x - pos->m_pos[0];
        float dy = m_viewPos.y - pos->m_pos[1];
        float dz = m_viewPos.z - pos->m_pos[2];
        float dist2 = dx * dx + dy * dy + dz * dz;
        float range = pos->m_radius + pos->m_range;
        if (dist2 > range * range) {
            return false;
        }
        float inner = range * 0.75f;
        if (dist2 > inner * inner) {
            list->m_rate = 1.0f - (sqrtf(dist2) - inner) / (range - inner);
        } else {
            list->m_rate = 1.0f;
        }
    } else {
        list->m_rate = 1.0f;
    }
    if (data->m_group != 0 && (m_flags & 4) && m_group != data->m_group) {
        return false;
    }
    DrLightObjPnt* light = static_cast<DrLightObjPnt*>(list->m_light);
    if (data->m_animFlags & 4) {
        m_anim.calcAnimTransPnt(light, data, m_offsetPos);
    }
    float range = pos->m_range;
    const mm::Vec3& lightPos = light->m_pos;
    return work->m_clipPlane.clipTest(lightPos, range);
}

bool DrEnvironmentObjLgt::callback_Chk_Spot(DrEnvironmentLgtList* list, DrCalcViewWork* work, const LgtObjData* data) {
    const LgtPosData* pos = list->m_posData;
    if (pos->m_id != 0) {
        int idx = pos->m_id - 1;
        if ((m_work2->m_work[idx >> 5] & (1 << (idx & 0x1F))) != 0) {
            return false;
        }
    }
    unsigned int dispIdx = pos->m_dispIdx;
    if (dispIdx != 0 && (*(m_drMan->m_dispOff.m_render->m_value.m_bits + (dispIdx >> 5)) & (1 << (dispIdx & 0x1F))) != 0) {
        return false;
    }
    if (data->m_flags & 1) {
        float dx = m_viewPos.x - pos->m_pos[0];
        float dy = m_viewPos.y - pos->m_pos[1];
        float dz = m_viewPos.z - pos->m_pos[2];
        float dist2 = dx * dx + dy * dy + dz * dz;
        float range = pos->m_radius + pos->m_range;
        if (dist2 > range * range) {
            return false;
        }
        float inner = range * 0.75f;
        if (dist2 > inner * inner) {
            list->m_rate = 1.0f - (sqrtf(dist2) - inner) / (range - inner);
        } else {
            list->m_rate = 1.0f;
        }
    } else {
        list->m_rate = 1.0f;
    }
    if (data->m_group != 0 && (m_flags & 4) && m_group != data->m_group) {
        return false;
    }
    DrLightObjSpt* light = static_cast<DrLightObjSpt*>(list->m_light);
    if (data->m_animFlags & 4) {
        m_anim.calcAnimTransSpt(light, data, m_offsetPos);
    }
    float range = pos->m_range;
    const mm::Vec3& lightPos = light->m_pos;
    return work->m_clipPlane.clipTest(lightPos, range);
}

bool DrEnvironmentObjLgt::callback_Chk_non(DrEnvironmentLgtList*, DrCalcViewWork*, const LgtObjData*) {
    return false;
}

bool DrEnvironmentObjLgt::callback_Chk_LocalIBL(DrEnvironmentLgtList* list, DrCalcViewWork* work, const LgtObjData*) {
    const LgtPosData* pos = list->m_posData;
    DrLightObjLocalIBL* light = static_cast<DrLightObjLocalIBL*>(list->m_light);
    const mm::Vec3& lightPos = light->m_pos;
    list->m_rate = 1.0f;
    unsigned int dispIdx = pos->m_dispIdx;
    if (dispIdx != 0 && (*(m_drMan->m_dispOff.m_render->m_value.m_bits + (dispIdx >> 5)) & (1 << (dispIdx & 0x1F))) != 0) {
        return false;
    }
    return work->m_clipPlane.clipTest(lightPos, light->m_radius);
}

bool DrEnvironmentObjLgt::callback_Calc_Non(DrEnvironmentLgtList*, DrCalcViewWork*) {
    return true;
}

bool DrEnvironmentObjLgt::callback_Calc_LocalIBL(DrEnvironmentLgtList*, DrCalcViewWork*) {
    return true;
}

void DrEnvironmentObjLgt::callback_Ren_Non(DrLightObj*, DrShdLgtMan*) {}

void DrEnvironmentObjLgt::callback_Ren2D_Non(DrLightObj*, DrShdLgtMan*) {}

// draws the six faces of the light's cube texture along the bottom of the screen
void DrEnvironmentObjLgt::callback_Ren2D_LocalIBL(DrLightObj* light, DrShdLgtMan*) {
    int height = m_drMan->m_curViewInfo->m_height;
    float scale =
        m_drMan->m_postParm[m_drMan->m_postParmIdx]->getToneMapOn() ? m_drMan->m_pixlMan->m_objTbl->m_toneMapVal[0] : 1.0f;
    const grlib::CGLibTextureBuffer* tex = static_cast<DrLightObjLocalIBL*>(light)->m_cubeTex;
    if (tex != nullptr) {
        int y = height - 0x85;
        for (int i = 0; i < 6; i++) {
            m_drMan->m_pixlMan->debugRenderCube(*tex, i, 0, false, 5 + i * 0x81, y, 0x80, 0x80, false, scale);
        }
    }
}

void DrEnvironmentObjLgt::callback_Relase_Non(DrLightObj*) {}

// --- DrLightObj ---
void DrLightObj::setSubtractOn(bool on) {
    if (on) {
        m_flags |= FLAG_SUBTRACT;
    } else {
        m_flags &= ~FLAG_SUBTRACT;
    }
}

bool DrLightObj::isCullON() const {
    return (m_flags & FLAG_CULL) != 0;
}

DrLightObj::DrLightObj() : m_prev(nullptr), m_next(nullptr), m_flags(0), m_pixlMan(nullptr), m_shadowObj(nullptr) {}

bool DrLightObj::isPnt() const {
    return m_type == TYPE_PNT;
}

bool DrLightObj::isCharShadow() const {
    return (m_flags & FLAG_CHAR_SHADOW) != 0;
}

bool DrLightObj::isBaseMapShadow() const {
    return (m_flags & FLAG_BASE_MAP_SHADOW) != 0;
}

bool DrLightObj::isInstMapShadow() const {
    return (m_flags & FLAG_INST_MAP_SHADOW) != 0;
}

bool DrLightObj::isInstSelMapShadow() const {
    return (m_flags & FLAG_INST_SEL_MAP_SHADOW) != 0;
}

bool DrLightObj::isCacheShadow() const {
    return (m_flags & FLAG_CACHE_SHADOW) != 0;
}

DrLightObjAmb::DrLightObjAmb(DrPixlMan* pixlMan) : DrLightObj(pixlMan) {}

DrLightObjAmb::~DrLightObjAmb() {
    ;
}

DrLightObjDir::DrLightObjDir(DrPixlMan* pixlMan) : DrLightObj(pixlMan) {
    initDir();
}

void DrLightObjDir::deleteDirShadow() {
    if (m_shadowObj != nullptr) {
        DrPixlShadowMan* shadowMan = m_pixlMan->m_objTbl->m_shadowMan;
        m_flags &= ~FLAG_SHADOW;
        shadowMan->releaseShadow(m_shadowObj);
        m_shadowObj = nullptr;
    }
}

void DrLightObjDir::releaseDir() {
    deleteDirShadow();
}

DrLightObjDir::~DrLightObjDir() {
    releaseDir();
}

DrLightObjPnt::DrLightObjPnt(DrPixlMan* pixlMan) : DrLightObj(pixlMan) {
    initPnt();
}

void DrLightObjPnt::deletePntShadow() {
    if (m_shadowObj != nullptr) {
        DrPixlShadowMan* shadowMan = m_pixlMan->m_objTbl->m_shadowMan;
        m_flags &= ~FLAG_SHADOW;
        shadowMan->releaseShadow(m_shadowObj);
        m_shadowObj = nullptr;
    }
}

void DrLightObjPnt::releasePnt() {
    deletePntShadow();
}

DrLightObjPnt::~DrLightObjPnt() {
    releasePnt();
}

void DrLightObjSpt::deleteSptShadow() {
    if (m_shadowObj != nullptr) {
        DrPixlShadowMan* shadowMan = m_pixlMan->m_objTbl->m_shadowMan;
        m_flags &= ~FLAG_SHADOW;
        shadowMan->releaseShadow(m_shadowObj);
        m_shadowObj = nullptr;
    }
}

void DrLightObjSpt::releaseSpt() {
    deleteSptShadow();
}

DrLightObjSpt::~DrLightObjSpt() {
    releaseSpt();
}

// --- irrvol::convertSHMatrix ---
namespace irrvol {
void convertSHMatrix(mm::Mat44& mtx, const float* sh) {
    const float c1 = 0.429043f;
    const float c2 = 0.511664f;
    const float c3 = 0.743125f;
    const float c4 = 0.886227f;
    const float c5 = 0.247708f;
    mtx.m[0][0] = c1 * sh[8];
    mtx.m[0][1] = c1 * sh[4];
    mtx.m[0][2] = c1 * sh[7];
    mtx.m[0][3] = c2 * sh[3];
    mtx.m[1][0] = c1 * sh[4];
    mtx.m[1][1] = -c1 * sh[8];
    mtx.m[1][2] = c1 * sh[5];
    mtx.m[1][3] = c2 * sh[1];
    mtx.m[2][0] = c1 * sh[7];
    mtx.m[2][1] = c1 * sh[5];
    mtx.m[2][2] = c3 * sh[6];
    mtx.m[2][3] = c2 * sh[2];
    mtx.m[3][0] = c2 * sh[3];
    mtx.m[3][1] = c2 * sh[1];
    mtx.m[3][2] = c2 * sh[2];
    mtx.m[3][3] = c4 * sh[0] - c5 * sh[6];
}
}  // namespace irrvol

// --- irrvol::MemHandlebaseAllocator ---
namespace irrvol {
MemHandlebaseAllocator::MemHandlebaseAllocator(mtl::ALLOC_HANDLE handle) : m_handle(handle) {}

void* MemHandlebaseAllocator::allocate(unsigned long size, unsigned long alignment) {
    return mtl::MemManager::allocate(m_handle, size, alignment, "no name", 0);
}

void MemHandlebaseAllocator::deallocate(void* memory) {
    if (memory != nullptr) {
        mtl::MemManager::deallocate(memory, 0, false);
    }
}

DrIrrVolSector::~DrIrrVolSector() {}

DrIrrVolCascade::~DrIrrVolCascade() {
    for (int i = 0; i < BLOCK_NUM; ++i) {
        if (m_sectors[i] != nullptr) {
            delete m_sectors[i];
            m_sectors[i] = nullptr;
        }
    }
    memset(m_blockInfo, 0, sizeof(m_blockInfo));
    if (m_resMan != nullptr) {
        delete m_resMan;
        m_resMan = nullptr;
    }
}
}  // namespace irrvol

// --- DrIrrVolMan ---
DrIrrVolMan::DrIrrVolMan(DrMan* drMan)
    : m_drMan(drMan), m_globalInfo(nullptr), m_cascades(nullptr),
      m_allocator(MlMem::getProductMem()), m_time(0.0f), m_frameParity(0), m_enable(true), m_debugDraw(false) {
    const mm::Vec3 pos = mm::Vec3::zero;
    m_rate = 1.0f;
    m_state = 0;
    m_cascadeIdx = 2;
    m_pos = pos;
    m_prevPos = pos;
    m_prevRate = m_rate;
    m_prevState = m_state;
    m_prevCascadeIdx = m_cascadeIdx;
}

DrIrrVolMan::~DrIrrVolMan() {
    release();
}

void DrIrrVolMan::tail() {
    m_prevPos = m_pos;
    m_prevRate = m_rate;
    m_prevState = m_state;
    m_prevCascadeIdx = m_cascadeIdx;
    m_frameParity ^= 1;
}

void DrIrrVolMan::release() {
    if (m_globalInfo != nullptr) {
        for (unsigned int i = 0; i < m_globalInfo->m_cascadeNum; ++i) {
            if (m_cascades[i] != nullptr) {
                delete m_cascades[i];
                m_cascades[i] = nullptr;
            }
        }
        if (m_cascades != nullptr) {
            delete[] m_cascades;
            m_cascades = nullptr;
        }
        m_globalInfo = nullptr;
    }
}

// --- DrEnvironmentObjLgt render / release callbacks ---
DrEnvironmentMan::DrEnvironmentMan(DrMan* drMan, DrLightMan* lightMan, DrFogMan* fogMan, int lgtArg) {
    m_drMan = drMan;
    m_lightMan = lightMan;
    m_fogMan = fogMan;
    m_lgtArg = lgtArg;
    memset(m_objList, 0, sizeof(DrEnvironmentMan) - offsetof(DrEnvironmentMan, m_objList));
    m_envColiMan = new (drMan->m_workHandle, nullptr, 0) DrEnvColiMan(drMan);
}

DrEnvironmentMan::~DrEnvironmentMan() {
    if (m_camLightObj != nullptr) {
        FileResTh* camLight = m_drMan->m_iniSys->m_camLight;
        if (camLight != nullptr) {
            camLight->Release();
        }
    }
    if (m_envColiMan != nullptr) {
        delete m_envColiMan;
        m_envColiMan = nullptr;
    }
    for (int i = 0; i < 2; ++i) {
        m_objList[i].deleteAll();
    }
    m_subList[1].deleteAll();
    m_subList[0].deleteAll();
}

void DrEnvironmentMan::fn_71007EC770() {
    if (m_lgtArg != 0) {
        return;
    }
    DrEnvironmentObj* obj = m_camLightObj;
    if (m_drMan->m_cameraLight) {
        if (obj == nullptr) {
            FileResTh* camLight = m_drMan->m_iniSys->m_camLight;
            camLight->AddRef();
            obj = createObj(camLight->m_data);
            m_camLightObj = obj;
        }
        obj->m_flags &= ~DrEnvironmentObj::FLAG_HIDE;
    } else if (obj != nullptr) {
        obj->m_flags |= DrEnvironmentObj::FLAG_HIDE;
    }
}

DrEnvironmentObj* DrEnvironmentMan::createObj(const void* resource) {
    DrEnvironmentObjLgt* obj = new (m_drMan->m_resHandle, nullptr, 0)
        DrEnvironmentObjLgt(resource, m_drMan, m_lightMan, m_fogMan, m_lgtArg);
    ObjList& list = m_objList[DrMan::s_nDblStockIdx];
    if (list.m_tail != nullptr) {
        list.m_tail->m_next = obj;
        obj->m_prev = list.m_tail;
        list.m_tail = obj;
    } else {
        list.m_head = obj;
        list.m_tail = obj;
        obj->m_prev = nullptr;
    }
    obj->m_next = nullptr;
    m_lightMan->releaseFastLight();
    return obj;
}

void DrLightMan::releaseFastLight() {
    if (m_ambLight != nullptr) {
        releaseAmbLight(static_cast<DrLightObjAmb*>(m_ambLight));
        m_ambLight = nullptr;
    }
    if (m_dirLight != nullptr) {
        releaseDirLight(static_cast<DrLightObjDir*>(m_dirLight));
        m_dirLight = nullptr;
    }
}

DrEnvironmentObjLgt::DrEnvironmentObjLgt(const void* resource, DrMan* drMan, DrLightMan* lightMan, DrFogMan* fogMan,
                                         int lgtArg)
    : DrEnvironmentObj(drMan, lightMan, fogMan) {
    m_lgtArg = lgtArg;
    m_work2 = nullptr;
    m_captureMode = 0;
    m_ambLgt = nullptr;
    m_work3 = nullptr;
    m_work4 = nullptr;
    m_fogData = nullptr;
    m_posTree = nullptr;
    m_resource = resource;
    m_weatherNum = 0;
    m_lgtData = nullptr;
    memset(&m_dirLgt, 0, offsetof(DrEnvironmentObjLgt, m_fogObj) - offsetof(DrEnvironmentObjLgt, m_dirLgt));
    memset(m_lgtArrayNum, 0, offsetof(DrEnvironmentObjLgt, m_weatherNum) - offsetof(DrEnvironmentObjLgt, m_lgtArrayNum));
    m_updateReq = 1;
}

void DrEnvironmentObjLgt::callback_Ren_Point(DrLightObj* light, DrShdLgtMan* shdLgtMan) {
    DrAPGxType::setupCullingFront();
    DrAPGxType::setupDepthContl(1, 1, 3);
    DrAPGxType::setupBlend(0);
    shdLgtMan->renderDebugPnt(static_cast<DrLightObjPnt*>(light));
}

void DrEnvironmentObjLgt::callback_Ren_Spot(DrLightObj* light, DrShdLgtMan* shdLgtMan) {
    DrAPGxType::setupCullingFront();
    DrAPGxType::setupDepthContl(1, 1, 3);
    DrAPGxType::setupBlend(0);
    shdLgtMan->renderDebugSpt(static_cast<DrLightObjSpt*>(light));
}

void DrEnvironmentObjLgt::callback_Relase_Point(DrLightObj* light) {
    if (light->m_flags & DrLightObj::FLAG_SHADOW) {
        static_cast<DrLightObjPnt*>(light)->deletePntShadow();
    }
}

void DrEnvironmentObjLgt::callback_Relase_Spot(DrLightObj* light) {
    if (light->m_flags & DrLightObj::FLAG_SHADOW) {
        static_cast<DrLightObjSpt*>(light)->deleteSptShadow();
    }
}

void (DrEnvironmentObjLgt::*DrEnvironmentObjLgt::s_pCallEnvRelase[7])(DrLightObj*) = {
    &DrEnvironmentObjLgt::callback_Relase_Non,
    &DrEnvironmentObjLgt::callback_Relase_Non,
    &DrEnvironmentObjLgt::callback_Relase_Point,
    &DrEnvironmentObjLgt::callback_Relase_Spot,
    &DrEnvironmentObjLgt::callback_Relase_Non,
    &DrEnvironmentObjLgt::callback_Relase_Non,
    &DrEnvironmentObjLgt::callback_Relase_Non,
};

bool (DrEnvironmentObjLgt::*DrEnvironmentObjLgt::s_pCallEnvChk[7])(DrEnvironmentLgtList*, DrCalcViewWork*,
                                                                    const LgtObjData*) = {
    &DrEnvironmentObjLgt::callback_Chk_Ambinet_Directional,
    &DrEnvironmentObjLgt::callback_Chk_Ambinet_Directional,
    &DrEnvironmentObjLgt::callback_Chk_Point,
    &DrEnvironmentObjLgt::callback_Chk_Spot,
    &DrEnvironmentObjLgt::callback_Chk_non,
    &DrEnvironmentObjLgt::callback_Chk_non,
    &DrEnvironmentObjLgt::callback_Chk_LocalIBL,
};

bool (DrEnvironmentObjLgt::*DrEnvironmentObjLgt::s_pCallCalcEnv[7])(DrEnvironmentLgtList*, DrCalcViewWork*) = {
    &DrEnvironmentObjLgt::callback_Calc_Ambient,
    &DrEnvironmentObjLgt::callback_Calc_Directional,
    &DrEnvironmentObjLgt::callback_Calc_Point,
    &DrEnvironmentObjLgt::callback_Calc_Spot,
    &DrEnvironmentObjLgt::callback_Calc_Non,
    &DrEnvironmentObjLgt::callback_Calc_Non,
    &DrEnvironmentObjLgt::callback_Calc_LocalIBL,
};

void (DrEnvironmentObjLgt::*DrEnvironmentObjLgt::s_pCallLgtRender[7])(DrLightObj*, DrShdLgtMan*) = {
    &DrEnvironmentObjLgt::callback_Ren_Non,
    &DrEnvironmentObjLgt::callback_Ren_Non,
    &DrEnvironmentObjLgt::callback_Ren_Point,
    &DrEnvironmentObjLgt::callback_Ren_Spot,
    &DrEnvironmentObjLgt::callback_Ren_Non,
    &DrEnvironmentObjLgt::callback_Ren_Non,
    &DrEnvironmentObjLgt::callback_Ren_Non,
};

void (DrEnvironmentObjLgt::*DrEnvironmentObjLgt::s_pCallLgtRender2D[7])(DrLightObj*, DrShdLgtMan*) = {
    &DrEnvironmentObjLgt::callback_Ren2D_Non,
    &DrEnvironmentObjLgt::callback_Ren2D_Non,
    &DrEnvironmentObjLgt::callback_Ren2D_Non,
    &DrEnvironmentObjLgt::callback_Ren2D_Non,
    &DrEnvironmentObjLgt::callback_Ren2D_Non,
    &DrEnvironmentObjLgt::callback_Ren2D_Non,
    &DrEnvironmentObjLgt::callback_Ren2D_LocalIBL,
};

void (DrEnvironmentObjLgt::*DrEnvironmentObjLgt::s_pCallFogCall[1])(DrFogObjGbl*, DrCalcViewWork*, const LgtGlbFogObj*) = {
    &DrEnvironmentObjLgt::callback_Fog_Gbl,
};

// --- DrLightObjGlobalIBL ---
DrLightObjGlobalIBL::DrLightObjGlobalIBL()
    : pad_0(nullptr), m_version(0), pad_10(0), pad_18(0), pad_48(0), pad_50(mm::Vec3::zero), pad_60(mm::Vec3::zero),
      m_bindIndex(0) {
    m_position = mm::Vec3::zero;
    pad_3b8 = 0;
    pad_3c0 = 0;
    pad_3c4 = false;
    m_meshes.clear();
    for (int i = 0; i < 4; i++) {
        m_similarityVec[i] = mm::Vec4::zero;
    }
}

DrLightObjGlobalIBL::MeshData::MeshData(const MeshData& other) = default;

// bindVertex, drawVertex, getPriority, begin/endOccQuery and calcSimilarity: DrLightObjGlobalIBL.cpp on Switch 2

}  // namespace ml

// instantiated for ml::DrLightObjGlobalIBL::initializeFromBuffer, ml::DrLightObjGlobalIBL::~DrLightObjGlobalIBL (not written yet)
template void mm::mtl::Vector<ml::DrLightObjGlobalIBL::MeshData>::destroy();

namespace ml {

// --- DrFogMan ---
DrFogMan::DrFogMan(DrMan* drMan)
    : m_drMan(drMan), m_head(nullptr), m_tail(nullptr), m_color(0.5f, 0.5f, 0.5f), m_sideColor(0.0f, 0.0f, 0.0f),
      m_sunColor(0.0f, 0.0f, 0.0f), m_near(0.1f), m_far(10000.0f), m_str(1.0f), m_parmA(1.0f), m_pow(1.0f),
      m_parmB{1.0f, 1.0f, 0.0f, 1.0f}, m_fogOn(false), m_enable(true) {}

DrFogMan::~DrFogMan() {
    releaseAll();
}

void DrFogMan::releaseAll() {
    DrFogObjGbl* obj = m_head;
    while (obj != nullptr) {
        DrFogObjGbl* next = obj->m_next;
        delete obj;
        obj = next;
    }
    m_head = nullptr;
    m_tail = nullptr;
}

// the first fog's parameters, after every fog updates (the defaults when there is none)
void DrFogMan::update() {
    m_fogOn = false;
    m_color = mm::Col3(0.0f, 0.0f, 0.0f);
    m_sideColor = mm::Col3(0.0f, 0.0f, 0.0f);
    m_sunColor = mm::Col3(0.0f, 0.0f, 0.0f);
    m_near = 10000.0f;
    m_far = 1000000.0f;
    m_str = 1.0f;
    m_parmA = 1.0f;
    m_pow = 1.0f;
    m_parmB[0] = 1.0f;
    m_parmB[1] = 1.0f;
    m_parmB[2] = 0.0f;
    m_parmB[3] = 1.0f;
    DrFogObjGbl* obj = m_head;
    if (obj == nullptr) {
        return;
    }
    bool first = true;
    for (; obj != nullptr; obj = obj->m_next) {
        obj->update();
        if (first) {
            m_color = obj->m_color;
            m_sideColor = obj->m_sideColor;
            m_sunColor = obj->m_sunColor;
            m_near = obj->m_near;
            m_far = obj->m_far;
            m_str = obj->m_str;
            m_parmA = obj->m_parmA;
            m_pow = obj->m_pow;
            m_parmB[0] = obj->m_parmB[0];
            m_parmB[1] = obj->m_parmB[1];
            m_parmB[2] = obj->m_parmB[2];
            m_parmB[3] = obj->m_parmB[3];
        }
        first = false;
    }
    m_fogOn = true;
}

bool DrFogMan::isFogOn() const {
    return m_fogOn;
}

// --- DrLightMan ---
DrLightObjAmb* DrLightMan::createAmbLight() {
    CS lock(*DrMan::getCriticalSection());
    DrLightObjAmb* light = new (m_drMan->m_resHandle, nullptr, 0) DrLightObjAmb(m_drMan->m_pixlMan);
    m_stockList[DrLightObj::TYPE_AMB][DrMan::s_nDblStockIdx].append(light);
    m_ambNum++;
    return light;
}

DrLightObjDir* DrLightMan::createDirLight() {
    CS lock(*DrMan::getCriticalSection());
    DrLightObjDir* light = new (m_drMan->m_resHandle, nullptr, 0) DrLightObjDir(m_drMan->m_pixlMan);
    m_stockList[DrLightObj::TYPE_DIR][DrMan::s_nDblStockIdx].append(light);
    m_dirNum++;
    return light;
}

DrLightMan::~DrLightMan() {
    releaseAll();
}

void DrLightMan::releaseAll() {
    m_list[DrLightObj::TYPE_AMB].deleteAll();
    m_list[DrLightObj::TYPE_DIR].deleteAll();
    m_list[DrLightObj::TYPE_PNT].deleteAll();
    m_list[DrLightObj::TYPE_SPT].deleteAll();
    m_stockList[DrLightObj::TYPE_AMB][0].deleteAll();
    m_stockList[DrLightObj::TYPE_AMB][1].deleteAll();
    m_stockList[DrLightObj::TYPE_DIR][0].deleteAll();
    m_stockList[DrLightObj::TYPE_DIR][1].deleteAll();
    m_stockList[DrLightObj::TYPE_PNT][0].deleteAll();
    m_stockList[DrLightObj::TYPE_PNT][1].deleteAll();
    m_instantPntList.deleteAll();
    m_stockList[DrLightObj::TYPE_SPT][0].deleteAll();
    m_stockList[DrLightObj::TYPE_SPT][1].deleteAll();
    m_instantSptList.deleteAll();
    m_ambNum = 0;
    m_dirNum = 0;
    m_instantPntNum = 0;
    m_instantSptNum = 0;
    m_ambLight = nullptr;
    m_dirLight = nullptr;
}

void DrLightMan::stockBegin() {
    m_stockState = 0;
    m_shadowOn = false;
    m_stockCount = 0;
    m_drMan->m_shdMan->m_lgtMan->stockBegin();
}

void DrLightMan::update() {
    updateAmb();
    updateDir();
    LightList& pnt = m_stockList[DrLightObj::TYPE_PNT][DrMan::s_nDblIdx];
    for (DrLightObj* obj = pnt.m_head; obj != nullptr;) {
        DrLightObj* next = obj->m_next;
        m_list[DrLightObj::TYPE_PNT].append(obj);
        obj = next;
    }
    pnt.m_head = pnt.m_tail = nullptr;
    LightList& spt = m_stockList[DrLightObj::TYPE_SPT][DrMan::s_nDblIdx];
    for (DrLightObj* obj = spt.m_head; obj != nullptr;) {
        DrLightObj* next = obj->m_next;
        m_list[DrLightObj::TYPE_SPT].append(obj);
        obj = next;
    }
    spt.m_head = spt.m_tail = nullptr;
}

void DrLightMan::updateAmb() {
    int idx = DrMan::s_nDblIdx;
    LightList& stock = m_stockList[DrLightObj::TYPE_AMB][idx];
    for (DrLightObj* obj = stock.m_head; obj != nullptr;) {
        DrLightObj* next = obj->m_next;
        m_list[DrLightObj::TYPE_AMB].append(obj);
        obj = next;
    }
    stock.m_head = stock.m_tail = nullptr;
    m_ambColor = mm::Col3(0.2f, 0.2f, 0.2f);
    LightList& list = m_list[DrLightObj::TYPE_AMB];
    bool first = true;
    for (DrLightObj* obj = list.m_head; obj != nullptr;) {
        if (obj->m_flags & (DrLightObj::FLAG_RELEASE << idx)) {
            DrLightObj* next = obj->m_next;
            if (obj == m_ambLight) {
                m_ambLight = nullptr;
            }
            list.remove(obj);
            delete obj;
            obj = next;
            continue;
        }
        if (first) {
            m_ambColor = static_cast<DrLightObjAmb*>(obj)->m_color;
        }
        first = false;
        obj = obj->m_next;
    }
}

void DrLightMan::stockEnd() {
    updateAfterPnt();
    updateAfterSpt();
    m_drMan->m_shdMan->m_lgtMan->stockEnd();
}

void DrLightMan::updateAfterPnt() {
    LightList& stock = m_instantPntList;
    for (DrLightObj* obj = stock.m_head; obj != nullptr;) {
        DrLightObj* next = obj->m_next;
        m_list[DrLightObj::TYPE_PNT].append(obj);
        obj = next;
    }
    stock.m_head = stock.m_tail = nullptr;
    LightList& list = m_list[DrLightObj::TYPE_PNT];
    DrShdLgtHybrid* hybrid = m_drMan->m_shdMan->m_lgtMan->m_pHybrid;
    int idx = DrMan::s_nDblIdx;
    DrCalcViewWork* view = m_drMan->m_calcMan->m_pViewWork;
    DrLightObj* obj = list.m_head;
    if (obj == nullptr) {
        return;
    }
    do {
        DrLightObjPnt* light = static_cast<DrLightObjPnt*>(obj);
        if (light->m_flags & (DrLightObj::FLAG_RELEASE << idx)) {
            DrLightObj* next = light->m_next;
            list.remove(light);
            delete light;
            obj = next;
            continue;
        }
        light->update(this);
        light->m_flags &= ~DrLightObj::FLAG_CULL;
        if (light->m_flags & DrLightObj::FLAG_SUBTRACT) {
            if (light->m_color.r >= 1.0f && light->m_color.g >= 1.0f && light->m_color.b >= 1.0f) {
                light->m_flags |= DrLightObj::FLAG_CULL;
            }
        } else {
            if (light->m_color.r <= 0.0f && light->m_color.g <= 0.0f && light->m_color.b <= 0.0f) {
                light->m_flags |= DrLightObj::FLAG_CULL;
            }
        }
        if (!(light->m_flags & DrLightObj::FLAG_CULL)) {
            if (view->m_clipPlane.clipTest(light->m_pos, light->m_size)) {
                light->m_flags &= ~DrLightObj::FLAG_CULL;
                if (light->m_flags & DrLightObj::FLAG_SUBTRACT) {
                    m_drMan->m_shdMan->m_lgtMan->m_pClustered->stockPntList(light);
                } else if (!(light->m_flags & DrLightObj::FLAG_SHADOW)) {
                    hybrid->stockPntList(light);
                }
            } else {
                light->m_flags |= DrLightObj::FLAG_CULL;
            }
        }
        obj = light->m_next;
    } while (obj != nullptr);
}

void DrLightMan::updateAfterSpt() {
    LightList& stock = m_instantSptList;
    for (DrLightObj* obj = stock.m_head; obj != nullptr;) {
        DrLightObj* next = obj->m_next;
        m_list[DrLightObj::TYPE_SPT].append(obj);
        obj = next;
    }
    stock.m_head = stock.m_tail = nullptr;
    LightList& list = m_list[DrLightObj::TYPE_SPT];
    DrShdLgtHybrid* hybrid = m_drMan->m_shdMan->m_lgtMan->m_pHybrid;
    int idx = DrMan::s_nDblIdx;
    DrCalcViewWork* view = m_drMan->m_calcMan->m_pViewWork;
    DrLightObj* obj = list.m_head;
    if (obj == nullptr) {
        return;
    }
    do {
        DrLightObjSpt* light = static_cast<DrLightObjSpt*>(obj);
        if (light->m_flags & (DrLightObj::FLAG_RELEASE << idx)) {
            DrLightObj* next = light->m_next;
            list.remove(light);
            delete light;
            obj = next;
            continue;
        }
        light->update(this);
        light->m_flags &= ~DrLightObj::FLAG_CULL;
        if (light->m_flags & DrLightObj::FLAG_SUBTRACT) {
            if (light->m_color.r >= 1.0f && light->m_color.g >= 1.0f && light->m_color.b >= 1.0f) {
                light->m_flags |= DrLightObj::FLAG_CULL;
            }
        } else {
            if (light->m_color.r <= 0.0f && light->m_color.g <= 0.0f && light->m_color.b <= 0.0f) {
                light->m_flags |= DrLightObj::FLAG_CULL;
            }
        }
        if (!(light->m_flags & DrLightObj::FLAG_CULL)) {
            if (view->m_clipPlane.clipTest(light->m_pos, light->m_size)) {
                light->m_flags &= ~DrLightObj::FLAG_CULL;
                if (light->m_flags & DrLightObj::FLAG_SUBTRACT) {
                    m_drMan->m_shdMan->m_lgtMan->m_pClustered->stockSptList(light);
                } else if (!(light->m_flags & DrLightObj::FLAG_SHADOW)) {
                    hybrid->stockSptList(light);
                }
            } else {
                light->m_flags |= DrLightObj::FLAG_CULL;
            }
        }
        obj = light->m_next;
    } while (obj != nullptr);
}

DrLightObjPnt* DrLightMan::createInstantPntLight() {
    DrLightObjPnt* light = new (m_drMan->m_resHandle, nullptr, 0) DrLightObjPnt(m_drMan->m_pixlMan);
    m_instantPntList.append(light);
    m_instantPntNum++;
    return light;
}

DrLightObjSpt* DrLightMan::createInstantSptLight() {
    DrLightObjSpt* light = new (m_drMan->m_resHandle, nullptr, 0) DrLightObjSpt(m_drMan->m_pixlMan);
    m_instantSptList.append(light);
    m_instantSptNum++;
    return light;
}

void DrLightMan::releaseInstantPntLight(DrLightObjPnt* light) {
    // Switch 2 marks the light released in all three stocks at once (the original sets 0x70000)
    for (int i = 0; i < 3; i++) {
        light->m_flags |= DrLightObj::FLAG_RELEASE << i;
    }
    if (--m_instantPntNum < 0) {
        m_instantPntNum = 0;
    }
}

void DrLightMan::releaseInstantSptLight(DrLightObjSpt* light) {
    // Switch 2 marks the light released in all three stocks at once (the original sets 0x70000)
    for (int i = 0; i < 3; i++) {
        light->m_flags |= DrLightObj::FLAG_RELEASE << i;
    }
    if (--m_instantSptNum < 0) {
        m_instantSptNum = 0;
    }
}

void DrLightMan::releaseAmbLight(DrLightObjAmb* light) {
    CS lock(*DrMan::getCriticalSection());
    light->m_flags |= DrLightObj::FLAG_RELEASE << DrMan::s_nTriStockIdx;
    if (--m_ambNum < 0) {
        m_ambNum = 0;
    }
}

void DrLightMan::releaseDirLight(DrLightObjDir* light) {
    CS lock(*DrMan::getCriticalSection());
    light->m_flags |= DrLightObj::FLAG_RELEASE << DrMan::s_nTriStockIdx;
    if (--m_dirNum < 0) {
        m_dirNum = 0;
    }
}

void DrLightMan::releasePntLight(DrLightObjPnt* light) {
    CS lock(*DrMan::getCriticalSection());
    light->m_flags |= DrLightObj::FLAG_RELEASE << DrMan::s_nTriStockIdx;
    if (--m_instantPntNum < 0) {
        m_instantPntNum = 0;
    }
}

void DrLightMan::releaseSptLight(DrLightObjSpt* light) {
    CS lock(*DrMan::getCriticalSection());
    light->m_flags |= DrLightObj::FLAG_RELEASE << DrMan::s_nTriStockIdx;
    if (--m_instantSptNum < 0) {
        m_instantSptNum = 0;
    }
}

void DrLightMan::releaseAllAmbLight() {
    m_list[DrLightObj::TYPE_AMB].deleteAll();
    m_stockList[DrLightObj::TYPE_AMB][0].deleteAll();
    m_stockList[DrLightObj::TYPE_AMB][1].deleteAll();
    m_ambNum = 0;
    m_ambLight = nullptr;
}

void DrLightMan::releaseAllDirLight() {
    m_list[DrLightObj::TYPE_DIR].deleteAll();
    m_stockList[DrLightObj::TYPE_DIR][0].deleteAll();
    m_stockList[DrLightObj::TYPE_DIR][1].deleteAll();
    m_dirNum = 0;
    m_dirLight = nullptr;
}

float DrLightMan::getSkyLuminance() const {
    const DrPixlPostParm* parm = m_drMan->m_postParm[m_drMan->m_postParmIdx];
    float ambRate = parm->m_skyLumAmbRate;
    float colorRate = parm->m_skyLumColorRate;
    float r = m_ambColor.r * ambRate + m_lumColor[0] * colorRate;
    float g = m_ambColor.g * ambRate + m_lumColor[1] * colorRate;
    float b = m_ambColor.b * ambRate + m_lumColor[2] * colorRate;
    return r * 0.299f + g * 0.587f + b * 0.114f;
}

// --- DrLightObjDir ---
void DrLightObjDir::update(DrLightMan*) {
    if (m_flags & FLAG_SHADOW) {
        if (m_shadowRate > 0.0f) {
            m_pixlMan->m_shadowCacheMan->m_flags |= 0x4;
        } else {
            m_pixlMan->m_shadowCacheMan->m_flags |= 0x20;
        }
    }
}

// --- DrIBLColiAcc ---
DrIBLColiAcc::DrIBLColiAcc(const void* res, mtl::ALLOC_HANDLE handle) {
    const DrIBLObj::ResHeader* header = static_cast<const DrIBLObj::ResHeader*>(res);
    const unsigned char* data = static_cast<const unsigned char*>(res);
    m_res = data;
    m_prims = reinterpret_cast<const _IBLPrimHeader*>(data + header->primOfs);
    if (header->treeNum != 0) {
        m_tree = reinterpret_cast<const _EnvColiListTreeData*>(data + header->treeOfs);
    }
    if (header->invalidTreeNum != 0) {
        m_invalidTree = reinterpret_cast<const _EnvColiListTreeData*>(data + header->invalidTreeOfs);
    }
    m_bits.initialize(mtl::MemManager::getAllocator(handle), header->num);
    m_bits.clrLocal();
}

DrIBLColiAcc::~DrIBLColiAcc() {
    m_bits.destroy();
}

void DrIBLColiAcc::testTreeInvalidColi(const _EnvColiListTreeData* tree, const mm::Vec3& pos, float range) {
    if (tree->max[0] + range < pos.x || tree->min[0] - range > pos.x || tree->max[2] + range < pos.z ||
        tree->min[2] - range > pos.z || tree->max[1] + range < pos.y || tree->min[1] - range > pos.y) {
        return;
    }
    int childNum = tree->childNum;
    if (childNum != 0) {
        const unsigned short* children = reinterpret_cast<const unsigned short*>(m_res + tree->childOfs);
        for (int i = 0; i < childNum; i++, children++) {
            testTreeInvalidColi(m_invalidTree + *children, pos, range);
        }
    }
    int primNum = tree->primNum;
    if (primNum != 0) {
        const unsigned short* prims = reinterpret_cast<const unsigned short*>(m_res + tree->primOfs);
        for (int i = 0; i < primNum; i++, prims++) {
            const _IBLPrimHeader* prim = m_prims + *prims;
            if ((this->*s_pColiTest[prim->type])(m_res + prim->dataOfs, pos, range)) {
                m_bits.setLocal(prim->bit, true);
            }
        }
    }
}

bool DrIBLColiAcc::testTreeColi(const _EnvColiListTreeData* tree, const mm::Vec3& pos, float range,
                                const _IBLPrimHeader*& hit) {
    if (tree->max[0] + range < pos.x || tree->min[0] - range > pos.x || tree->max[2] + range < pos.z ||
        tree->min[2] - range > pos.z || tree->max[1] + range < pos.y || tree->min[1] - range > pos.y) {
        return false;
    }
    bool result = false;
    int childNum = tree->childNum;
    if (childNum != 0) {
        const unsigned short* children = reinterpret_cast<const unsigned short*>(m_res + tree->childOfs);
        for (int i = 0; i < childNum; i++) {
            result |= testTreeColi(m_tree + children[i], pos, range, hit);
        }
    }
    int primNum = tree->primNum;
    if (primNum != 0) {
        const unsigned short* prims = reinterpret_cast<const unsigned short*>(m_res + tree->primOfs);
        for (int i = 0; i < primNum; i++) {
            const _IBLPrimHeader* prim = m_prims + prims[i];
            if (!m_bits.getLocal(prim->bit) && m_priority < prim->priority) {
                if ((this->*s_pColiTest[prim->type])(m_res + prim->dataOfs, pos, range)) {
                    m_priority = prim->priority;
                    hit = prim;
                    result = true;
                }
            }
        }
    }
    return result;
}

bool DrIBLColiAcc::envcoli_box(const unsigned char* data, const mm::Vec3& pos, float range) {
    const float* d = reinterpret_cast<const float*>(data);
    float dx = pos.x - d[12];
    float dy = pos.y - d[13];
    float dz = pos.z - d[14];
    float r = d[15] + range;
    if (!(dx * dx + dy * dy + dz * dz <= r * r)) return false;
    float t = dx * d[0] + dy * d[4] + dz * d[8];
    if (!(d[16] + range >= t)) return false;
    if (!(-d[16] - range <= t)) return false;
    t = dx * d[2] + dy * d[6] + dz * d[10];
    if (!(d[18] + range >= t)) return false;
    if (!(-d[18] - range <= t)) return false;
    t = dx * d[1] + dy * d[5] + dz * d[9];
    if (!(d[17] + range >= t)) return false;
    return -d[17] - range <= t;
}

// Switch 2 subtracts each shape's centre from pos as one vector (DrCalcClipObj::clipcoli_notrot_box's form); the
// centre's fourth lane is the bounding radius
bool DrIBLColiAcc::envcoli_sphere(const unsigned char* data, const mm::Vec3& pos, float range) {
    const float* d = reinterpret_cast<const float*>(data);
    mm::Vec3 v = pos - *reinterpret_cast<const mm::Vec3*>(d);
    float r = d[3] + range;
    return v.dot(v) <= r * r;
}

bool DrIBLColiAcc::envcoli_cylinder(const unsigned char* data, const mm::Vec3& pos, float range) {
    const float* d = reinterpret_cast<const float*>(data);
    float dx = pos.x - d[12];
    float dy = pos.y - d[13];
    float dz = pos.z - d[14];
    float r = d[15] + range;
    if (!(dx * dx + dy * dy + dz * dz <= r * r)) return false;
    float t = dx * d[1] + dy * d[5] + dz * d[9];
    if (!(d[17] + range >= t)) return false;
    if (!(-d[17] - range <= t)) return false;
    float u = dx * d[0] + dy * d[4] + dz * d[8];
    float v = dx * d[2] + dy * d[6] + dz * d[10];
    float rr = d[16] + range;
    return u * u + v * v <= rr * rr;
}

bool DrIBLColiAcc::envcoli_notrot_box(const unsigned char* data, const mm::Vec3& pos, float range) {
    const float* d = reinterpret_cast<const float*>(data);
    mm::Vec3 v = pos - *reinterpret_cast<const mm::Vec3*>(d);
    float r = d[3] + range;
    if (!(v.dot(v) <= r * r)) return false;
    if (!(d[4] + range >= v.x)) return false;
    if (!(-d[4] - range <= v.x)) return false;
    if (!(d[6] + range >= v.z)) return false;
    if (!(-d[6] - range <= v.z)) return false;
    if (!(d[5] + range >= v.y)) return false;
    return -d[5] - range <= v.y;
}

bool DrIBLColiAcc::envcoli_notrot_cylinder(const unsigned char* data, const mm::Vec3& pos, float range) {
    const float* d = reinterpret_cast<const float*>(data);
    mm::Vec3 v = pos - *reinterpret_cast<const mm::Vec3*>(d);
    if (!(d[4] + range >= v.y)) return false;
    if (!(-d[4] - range <= v.y)) return false;
    float r = d[3] + range;
    return v.lengthSqXZ() <= r * r;
}

DrIBLMan::DrIBLMan(DrMan* drMan, int view) : m_drMan(drMan), m_view(view) {
    m_curObj = nullptr;
}

DrIBLMan::~DrIBLMan() {
    for (mm::mtl::FixedList<DrIBLObj*, 32>::iterator it = m_objList.begin(); it != m_objList.end(); ++it) {
        if (*it != nullptr) {
            delete *it;
            *it = nullptr;
        }
    }
    for (int i = 0; i < 2; i++) {
        for (mm::mtl::FixedList<DrIBLObj*, 32>::iterator it = m_stockList[i].begin(); it != m_stockList[i].end(); ++it) {
            if (*it != nullptr) {
                delete *it;
                *it = nullptr;
            }
        }
    }
}
}  // namespace ml

// instantiated for ml::DrIBLMan::update (not written yet)
template mm::mtl::FixedList<ml::DrIBLObj*, 32>::iterator mm::mtl::FixedList<ml::DrIBLObj*, 32>::erase(mm::mtl::FixedList<ml::DrIBLObj*, 32>::iterator);

namespace ml {

bool (DrIBLColiAcc::*DrIBLColiAcc::s_pColiTest[5])(const unsigned char*, const mm::Vec3&, float) = {
    &DrIBLColiAcc::envcoli_box,        &DrIBLColiAcc::envcoli_sphere,          &DrIBLColiAcc::envcoli_cylinder,
    &DrIBLColiAcc::envcoli_notrot_box, &DrIBLColiAcc::envcoli_notrot_cylinder,
};

void DrIBLObj::initialize(DrMan* drMan) {
    const ResHeader* header = static_cast<const ResHeader*>(m_data);
    if (header->magic != RES_MAGIC || header->version != RES_VERSION) {
        return;
    }
    const unsigned char* data = static_cast<const unsigned char*>(m_data);
    m_texEntry = reinterpret_cast<const TexEntry*>(data + header->texOfs);
    m_prims = reinterpret_cast<const _IBLPrimHeader*>(data + header->primOfs);
    m_tree = reinterpret_cast<const _EnvColiListTreeData*>(data + header->treeOfs);
    m_texNum = header->num;
    m_texA = new (drMan->m_resHandle, nullptr, 0) grlib::CGLibTextureBuffer[m_texNum];
    m_texB = new (drMan->m_resHandle, nullptr, 0) grlib::CGLibTextureBuffer[m_texNum];
    for (unsigned int i = 0; i < m_texNum; i++) {
        const TexEntry* tex = m_texEntry + i;
        grlib::CGLibTexture::createTextureImagePtrs(m_texA[i], static_cast<const unsigned char*>(m_data) + tex->ofsA,
                                                    tex->sizeA, true, nullptr, true);
        grlib::CGLibTexture::createTextureImagePtrs(m_texB[i], static_cast<const unsigned char*>(m_data) + tex->ofsB,
                                                    tex->sizeB, false, nullptr, true);
    }
    m_coliAcc = new (drMan->m_resHandle, nullptr, 0) DrIBLColiAcc(m_data, drMan->m_resHandle);
    m_flags |= 1;
}

DrIBLObj::~DrIBLObj() {
    if (m_coliAcc != nullptr) {
        delete m_coliAcc;
        m_coliAcc = nullptr;
    }
    for (unsigned int i = 0; i < m_texNum; ++i) {
        m_texA[i].release();
        m_texB[i].release();
    }
    if (m_texA != nullptr) {
        delete[] m_texA;
        m_texA = nullptr;
    }
    if (m_texB != nullptr) {
        delete[] m_texB;
        m_texB = nullptr;
    }
}

}  // namespace ml

// the IBL vectors' growth (their users are not written yet)
template void mm::mtl::Vector<ml::DrLightObjGlobalIBL*>::resize(size_t);
