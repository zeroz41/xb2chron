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
#include "classes/ml/ScnObjCam.h"
#include "classes/ml/Scn.h"
#include "classes/ml/DevGraph.h"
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
#include "ml/DrGpuCheckRender.h"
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

void DrCalcClipWorkCone::debugDraw() {}

void DrCalcViewWork::GenerateBayerDitherMatrix(unsigned int* pDst, unsigned int size) {
    // the 2x2 Bayer matrix it grows from (Switch 2 stores the values as constants; the name is not the original's)
    const unsigned int base[4] = {0, 3, 2, 1};
    double level = log2(size);
    pDst[0] = base[0];
    pDst[1] = base[1];
    pDst[size] = base[2];
    pDst[size + 1] = base[3];
    unsigned int n = 2;
    for (unsigned int i = 1; i < (unsigned int)level; i++) {
        for (unsigned int y = 0; y < n; y++) {
            for (unsigned int x = 0; x < n; x++) {
                pDst[y * size + (x + n)] = pDst[y * size + x] * 4 + 3;
            }
        }
        for (unsigned int y = 0; y < n; y++) {
            for (unsigned int x = 0; x < n; x++) {
                pDst[(y + n) * size + x] = pDst[y * size + x] * 4 + 2;
            }
        }
        for (unsigned int y = 0; y < n; y++) {
            for (unsigned int x = 0; x < n; x++) {
                pDst[(y + n) * size + (x + n)] = pDst[y * size + x] * 4 + 1;
            }
        }
        for (unsigned int y = 0; y < n; y++) {
            for (unsigned int x = 0; x < n; x++) {
                pDst[y * size + x] *= 4;
            }
        }
        n *= 2;
    }
}

int DrCalcViewWork::unistatic_view(float* pDst, bool) {
    grlib::ShdMat44TransposeMat34(pDst, m_view);
    return DrResMdoUniformBlock::s_nVarSizeTbl[2];
}

int DrCalcViewWork::unistatic_proj(float* pDst, bool bJitter) {
    grlib::ShdMat44TransposeMat44(pDst, bJitter ? m_proj : m_projNonJitter);
    return DrResMdoUniformBlock::s_nVarSizeTbl[3];
}

int DrCalcViewWork::unistatic_viewproj(float* pDst, bool bJitter) {
    grlib::ShdMat44TransposeMat44(pDst, bJitter ? m_viewProj : m_viewProjNonJitter);
    return DrResMdoUniformBlock::s_nVarSizeTbl[4];
}

int DrCalcViewWork::unistatic_invview(float* pDst, bool) {
    grlib::ShdMat44TransposeMat34(pDst, m_invView);
    return DrResMdoUniformBlock::s_nVarSizeTbl[6];
}

int DrCalcViewWork::unistatic_billborad_Def(float* pDst, bool) {
    grlib::ShdMat44TransposeMat34(pDst, m_billboard);
    return DrResMdoUniformBlock::s_nVarSizeTbl[45];
}

int DrCalcViewWork::unistatic_billborad_YVec(float* pDst, bool) {
    grlib::ShdMat44TransposeMat34(pDst, m_billboardYVec);
    return DrResMdoUniformBlock::s_nVarSizeTbl[46];
}

int DrCalcViewWork::unistatic_etcParm(float* pDst, bool) {
    const wkPixlManRes* res = m_pDrMan->m_pixlMan->m_objTbl;
    const DrPixlPostParm* parm = m_pDrMan->m_postParm[m_pDrMan->m_postParmIdx];
    float scale = parm->m_etcParmScale * -0.001f;
    float adapt = res->m_toneMapAdapt;
    pDst[0] = adapt;
    pDst[1] = scale;
    pDst[2] = m_viewPos.y;
    pDst[3] = 1.0f / m_pDrMan->m_pixlMan->m_objTbl->m_toneMapVal[0];
    return DrResMdoUniformBlock::s_nVarSizeTbl[7];
}

int DrCalcViewWork::unistatic_viewYvec(float* pDst, bool) {
    pDst[0] = m_viewYVec.x;
    pDst[1] = m_viewYVec.y;
    pDst[2] = m_viewYVec.z;
    return DrResMdoUniformBlock::s_nVarSizeTbl[8];
}

int DrCalcViewWork::unistatic_jitter(float* pDst, bool) {
    pDst[0] = m_jitter[0];
    pDst[1] = m_jitter[1];
    pDst[2] = m_oldJitter[0];
    pDst[3] = m_oldJitter[1];
    return DrResMdoUniformBlock::s_nVarSizeTbl[73];
}

int DrCalcViewWork::unistatic_dither_tmaa_val(float* pDst, bool) {
    grlib::ShdF32SetVec4(pDst, m_ditherTmaaVal);
    return DrResMdoUniformBlock::s_nVarSizeTbl[93];
}

int DrCalcViewWork::unistatic_proj_non_jitter(float* pDst, bool) {
    grlib::ShdMat44TransposeMat44(pDst, m_projNonJitter);
    return DrResMdoUniformBlock::s_nVarSizeTbl[115];
}

int DrCalcViewWork::unistatic_diff_pre_orijmat(float* pDst, bool) {
    grlib::ShdMat44TransposeMat44(pDst, m_diffPreOrijMat);
    return DrResMdoUniformBlock::s_nVarSizeTbl[120];
}

int DrCalcViewWork::unitoon_rim_lgt(float* pDst) {
    const DrPixlPostParm* parm = m_pDrMan->m_postParm[m_pDrMan->m_postParmIdx];
    mm::Vec4 col(parm->m_toonRimColor.x, parm->m_toonRimColor.y, parm->m_toonRimColor.z, 0.0f);
    col *= parm->m_toonRimColor.w * (parm->m_toonRimOn ? 1.0f : 0.0f);
    grlib::ShdF32SetVec4(pDst, &col.x);
    return DrResMdoUniformBlock::s_nVarSizeTbl[65];
}

int DrCalcViewWork::unitoon_rim_mat(float* pDst) {
    const DrPixlPostParm* parm = m_pDrMan->m_postParm[m_pDrMan->m_postParmIdx];
    mm::Mat44 mtx;
    mtx.setRotXYZ(mm::Vec3(parm->m_toonRimAngle[0] * 0.0174532924f, parm->m_toonRimAngle[1] * 0.0174532924f, 0.0f));
    grlib::ShdMat44TransposeMat34(pDst, mtx);
    return DrResMdoUniformBlock::s_nVarSizeTbl[66];
}

int DrCalcViewWork::unistatic_lightNotUse(float* pDst) {
    pDst[0] = 0.0f;
    pDst[1] = 0.0f;
    pDst[2] = 0.0f;
    pDst[3] = 0.0f;
    return DrResMdoUniformBlock::s_nVarSizeTbl[77];
}

int DrCalcViewWork::unistatic_mpf_ViewProj(float* pDst) {
    grlib::ShdMat44TransposeMat44(pDst, m_viewProj);
    return 16;
}

int DrCalcViewWork::unistatic_mpf_OldViewProj(float* pDst) {
    grlib::ShdMat44TransposeMat44(pDst, m_oldViewProj);
    return 16;
}

int DrCalcViewWork::unistatic_mpf_View(float* pDst) {
    grlib::ShdMat44TransposeMat34(pDst, m_view);
    return 12;
}

int DrCalcViewWork::unistatic_mpf_BiiMat(float* pDst) {
    grlib::ShdMat44TransposeMat34(pDst, m_billboard);
    return 12;
}

int DrCalcViewWork::unistatic_mpf_OldBiiMat(float* pDst) {
    grlib::ShdMat44TransposeMat34(pDst, m_oldBillboard);
    return 12;
}

int DrCalcViewWork::unistatic_mpf_DepthParm(float* pDst) {
    pDst[0] = m_depthParm.x;
    pDst[1] = m_depthParm.y;
    pDst[2] = m_depthParm.z;
    pDst[3] = 0.0f;
    return 4;
}

int DrCalcViewWork::unistatic_mpf_ViewYVec(float* pDst) {
    pDst[0] = m_viewYVec.x;
    pDst[1] = m_viewYVec.y;
    pDst[2] = m_viewYVec.z;
    pDst[3] = 0.0f;
    return 4;
}

int DrCalcViewWork::unistatic_mpf_ViewPos(float* pDst) {
    pDst[0] = m_viewPos.x;
    pDst[1] = m_viewPos.y;
    pDst[2] = m_viewPos.z;
    pDst[3] = 1.0f;
    return 4;
}

int DrCalcViewWork::unistatic_mpf_OldViewPos(float* pDst) {
    pDst[0] = m_oldViewPos.x;
    pDst[1] = m_oldViewPos.y;
    pDst[2] = m_oldViewPos.z;
    pDst[3] = 1.0f;
    return 4;
}

int DrCalcViewWork::unistatic_mpf_Fade(float* pDst) {
    grlib::ShdF32SetF32Array(pDst, m_fade, 12);
    return 0x30;
}

int DrCalcViewWork::unistatic_dither_matrix(float* pDst) {
    mm::Mat44 mtx[4];
    for (int y = 0; y < 8; y++) {
        for (int x = 0; x < 8; x++) {
            float v = m_ditherMatrix[y][x];
            mtx[(y / 4) * 2 + x / 4].m[y % 4][x % 4] = (v + 1.0f) / 65.0f;
        }
    }
    grlib::ShdMat44SetMat44Array(pDst, mtx, 4);
    return 0x40;
}

int DrCalcViewWork::unistatic_dither_param(float* pDst) {
    mm::Vec4 v;
    v.x = 1.0f;
    v.y = 0.0f;
    v.z = m_ditherParam[0];
    v.w = m_ditherParam[1];
    grlib::ShdVec4SetVec4(pDst, v);
    return 4;
}

int DrCalcViewWork::unistatic_inv_dither_matrix(float* pDst) {
    mm::Mat44 mtx[4];
    for (int y = 0; y < 8; y++) {
        for (int x = 0; x < 8; x++) {
            float v = 63 - m_ditherMatrix[y][x];
            mtx[(y / 4) * 2 + x / 4].m[y % 4][x % 4] = (v + 1.0f) / 65.0f;
        }
    }
    grlib::ShdMat44SetMat44Array(pDst, mtx, 4);
    return 0x40;
}

int DrCalcViewWork::unistatic_inv_dither_param(float* pDst) {
    mm::Vec4 v;
    v.x = -1.0f;
    v.y = 1.0f;
    v.z = m_ditherParam[0];
    v.w = m_ditherParam[1];
    grlib::ShdVec4SetVec4(pDst, v);
    return 4;
}

DrCalcClipWorkCone::~DrCalcClipWorkCone() {}

DrCalcClipWorkPlane::~DrCalcClipWorkPlane() {}

DrCalcGpuCost::~DrCalcGpuCost() {}

DrCalcClipWorkViewPlane::~DrCalcClipWorkViewPlane() {}

DrCalcClipWorkViewPoli::DrCalcClipWorkViewPoli() { m_type = 3; }

DrCalcClipWorkViewPoli::~DrCalcClipWorkViewPoli() {}

DrCalcViewWork::~DrCalcViewWork() {}

DrCalcMan::DrCalcMan(DrMan* drMan, int viewIdx) {
    m_pDrMan = drMan;
    m_viewIdx = viewIdx;
    m_pViewWork = new (drMan->m_workHandle, nullptr, 0) DrCalcViewWork(drMan);
    m_pClipMan = new (m_pDrMan->m_workHandle, nullptr, 0) DrCalcClipMan(drMan, m_pViewWork);
}

DrCalcMan::~DrCalcMan() {
    if (m_pViewWork != nullptr) {
        delete m_pViewWork;
        m_pViewWork = nullptr;
    }
    if (m_pClipMan != nullptr) {
        delete m_pClipMan;
        m_pClipMan = nullptr;
    }
    // SW2: the GPU check renderer drops its view work with the manager
    DrMdlMan* mdlMan = m_pDrMan->m_mdlMan;
    if (mdlMan != nullptr && mdlMan->m_gpuCheckRender != nullptr) {
        mdlMan->m_gpuCheckRender->m_viewWork = nullptr;
    }
}

void DrCalcViewWork::shadowBegin(const mm::Mat44& mtx) {
    m_billboard = mtx;
    m_billboard.m[3][1] = 0.0f;
    m_billboard.m[3][0] = 0.0f;
    m_billboard.m[3][2] = 0.0f;
}

int DrCalcViewWork::unistatic_depth_change(float* pDst, bool) {
    pDst[0] = m_depthParm.x;
    pDst[1] = m_depthParm.y;
    pDst[2] = m_depthParm.z;
    pDst[3] = m_pDrMan->m_pixlMan->m_rate;
    return DrResMdoUniformBlock::s_nVarSizeTbl[25];
}

int DrCalcViewWork::unistatic_digher_val(float* pDst, bool) {
    grlib::CGLibTextureBuffer* pTex = &m_pDrMan->m_iniSys->m_texture[1];
    float w = static_cast<unsigned short>(pTex->getWidth());
    float h = static_cast<unsigned short>(pTex->getHeight());
    pDst[0] = m_pDrMan->m_curViewInfo->m_width * 0.25f;
    pDst[1] = m_pDrMan->m_curViewInfo->m_height * (1.0f / h);
    pDst[2] = 4.0f / w;
    pDst[3] = w * 0.25f;
    return DrResMdoUniformBlock::s_nVarSizeTbl[26];
}

int DrCalcViewWork::unistatic_screenSize(float* pDst, bool) {
    mm::Vec4 size = mm::Vec4::unit;
    grlib::CGLibRenderTarget* pObj = m_pDrMan->m_pixlMan->getPixlObj(5);
    if (pObj != nullptr) {
        size = mm::Vec4(1.0f / pObj->m_width, 1.0f / pObj->m_height, 0.0f, 0.0f);
    }
    grlib::ShdF32SetVec4(pDst, &size.x);
    return DrResMdoUniformBlock::s_nVarSizeTbl[62];
}

int DrCalcViewWork::unistatic_specularIBL(float* pDst) {
    DrPixlPostObjCubeMapMultiIBL* pIBL = m_pDrMan->m_pixlMan->m_objTbl->m_postMan->m_cubeMapMultiIBL;
    if (pIBL != nullptr) {
        bool bSkip = m_pDrMan->isIBLSkip();
        mm::Vec4 parm = mm::Vec4::zero;
        if (!bSkip) {
            parm.x = pIBL->getPremMipCount();
        }
        grlib::ShdF32SetVec4(pDst, &parm.x);
    }
    return DrResMdoUniformBlock::s_nVarSizeTbl[59];
}

// DrCalcClipWork's own virtuals: the base tests nothing (its derived classes' tables share these slots)
bool DrCalcClipWork::clipLineTest(mm::Vec3 const&, mm::Vec3 const&, float) const { return false; }
bool DrCalcClipWork::clipTest(float const*, float const*) const { return false; }
bool DrCalcClipWork::clipTest(mm::Vec3 const*, int) const { return false; }
void DrCalcClipWork::debugDraw() {}
bool DrCalcClipWork::clipTest(mm::Vec3 const&, float) const { return false; }
int DrCalcClipWork::clipTypeTest(mm::Vec3 const&, float) const { return 0; }

void DrCalcMan::begin() {
    m_pViewWork->begin(m_viewIdx);
    m_pClipMan->update();
}

void DrCalcMan::end() { m_pViewWork->end(); }

DrCalcClipMan::DrCalcClipMan(DrMan* drMan, DrCalcViewWork* viewWork)
    : m_pDrMan(drMan), m_pViewWork(viewWork), m_clipList(), m_clipStockLists(), m_cpPlaneList(), m_cpPlaneStockLists(), m_pBitTbl(), m_bitTblSize(), m_flags() {}

DrCalcClipMan::~DrCalcClipMan() { release(); }

void DrCalcClipMan::release() {
    DrCalcClipObj* pObj = m_clipList.m_head;
    while (pObj != nullptr) {
        DrCalcClipObj* pNext = pObj->m_next;
        delete pObj;
        pObj = pNext;
    }
    m_clipList.m_head = nullptr;
    m_clipList.m_tail = nullptr;
    for (int i = 0; i < 2; i++) {
        pObj = m_clipStockLists[i].m_head;
        while (pObj != nullptr) {
            DrCalcClipObj* pNext = pObj->m_next;
            delete pObj;
            pObj = pNext;
        }
        m_clipStockLists[i].m_head = nullptr;
        m_clipStockLists[i].m_tail = nullptr;
    }
    DrCalcCpPlaneObj* pPlaneObj = m_cpPlaneList.m_head;
    while (pPlaneObj != nullptr) {
        DrCalcCpPlaneObj* pNext = pPlaneObj->m_next;
        delete pPlaneObj;
        pPlaneObj = pNext;
    }
    m_cpPlaneList.m_head = nullptr;
    m_cpPlaneList.m_tail = nullptr;
    for (int i = 0; i < 2; i++) {
        pPlaneObj = m_cpPlaneStockLists[i].m_head;
        while (pPlaneObj != nullptr) {
            DrCalcCpPlaneObj* pNext = pPlaneObj->m_next;
            delete pPlaneObj;
            pPlaneObj = pNext;
        }
        m_cpPlaneStockLists[i].m_head = nullptr;
        m_cpPlaneStockLists[i].m_tail = nullptr;
    }
    if (m_pBitTbl != nullptr) {
        mtl::MemManager::deallocate(m_pBitTbl, 0, false);
        m_pBitTbl = nullptr;
    }
}

void DrCalcClipMan::update() {
    int idx = DrMan::s_nDblIdx;
    m_flags &= ~6;
    DrResChankList<DrCalcClipObj>& stock = m_clipStockLists[idx];
    DrCalcClipObj* pObj = stock.m_head;
    while (pObj != nullptr) {
        DrCalcClipObj* pNext = pObj->m_next;
        m_clipList.pushBack(pObj);
        m_flags |= 1;
        pObj = pNext;
    }
    stock.m_head = nullptr;
    stock.m_tail = nullptr;
    if (m_flags & 1) {
        calcBitTbl();
    }
    if (m_bitTblSize != 0) {
        memset(m_pBitTbl, 0, m_bitTblSize);
        pObj = m_clipList.m_head;
        while (pObj != nullptr) {
            DrCalcClipObj* pNext;
            if (pObj->m_relFlag & (1 << idx)) {
                pNext = pObj->m_next;
                m_clipList.remove(pObj);
                delete pObj;
                m_flags |= 1;
            } else {
                const mm::Vec3& viewPos = m_pViewWork->m_viewPos;
                pObj->m_pBitTbl = m_pBitTbl;
                pObj->m_relFlag &= ~0xC;
                pObj->seachTree(pObj->m_pTree, viewPos);
                if (pObj->m_relFlag & 4) {
                    m_flags |= 2;
                }
                if (pObj->m_relFlag & 8) {
                    m_flags |= 4;
                }
                pNext = pObj->m_next;
            }
            pObj = pNext;
        }
    }
    DrResChankList<DrCalcCpPlaneObj>& planeStock = m_cpPlaneStockLists[idx];
    DrCalcCpPlaneObj* pPlaneObj = planeStock.m_head;
    while (pPlaneObj != nullptr) {
        DrCalcCpPlaneObj* pNext = pPlaneObj->m_next;
        m_cpPlaneList.pushBack(pPlaneObj);
        pPlaneObj = pNext;
    }
    planeStock.m_head = nullptr;
    planeStock.m_tail = nullptr;
    pPlaneObj = m_cpPlaneList.m_head;
    while (pPlaneObj != nullptr) {
        DrCalcCpPlaneObj* pNext;
        if (!(pPlaneObj->m_relFlag & (1 << idx))) {
            pPlaneObj->update(m_pViewWork);
            pNext = pPlaneObj->m_next;
        } else {
            pNext = pPlaneObj->m_next;
            m_cpPlaneList.remove(pPlaneObj);
            delete pPlaneObj;
        }
        pPlaneObj = pNext;
    }
}

void DrCalcClipMan::calcBitTbl() {
    m_flags &= ~1;
    int bitNum = 0;
    for (DrCalcClipObj* pObj = m_clipList.m_head; pObj != nullptr; pObj = pObj->m_next) {
        if (bitNum < pObj->m_bitNum) {
            bitNum = pObj->m_bitNum;
        }
    }
    if (bitNum != 0) {
        int size = bitNum / 32 * 4 + 4;
        size += (32 - size % 32) % 32;
        if (m_bitTblSize != size) {
            if (m_pBitTbl != nullptr) {
                mtl::MemManager::deallocate(m_pBitTbl, 0, false);
                m_pBitTbl = nullptr;
            }
            m_bitTblSize = size;
            m_pBitTbl = static_cast<unsigned int*>(
                mtl::MemManager::allocate(m_pDrMan->m_allocHandle, size, 0x20, "no name", 0));
        }
    } else {
        if (m_pBitTbl != nullptr) {
            mtl::MemManager::deallocate(m_pBitTbl, 0, false);
            m_pBitTbl = nullptr;
        }
        m_bitTblSize = 0;
    }
}

bool DrCalcClipMan::testObjectClip(const mm::Vec3& pos, float radius) {
    for (DrCalcClipObj* pObj = m_clipList.m_head; pObj != nullptr; pObj = pObj->m_next) {
        if (pObj->testObjectClip(pos, radius, m_pBitTbl)) {
            return true;
        }
    }
    return false;
}

bool DrCalcClipMan::testPlaneClip(const mm::Vec3& pos, float radius) {
    for (DrCalcCpPlaneObj* pObj = m_cpPlaneList.m_head; pObj != nullptr; pObj = pObj->m_next) {
        if (!pObj->testClip(pos, radius)) {
            return false;
        }
    }
    return true;
}

DrCalcClipObj* DrCalcClipMan::createClipObj(const void* resource) {
    CS lock(*DrMan::getCriticalSection());
    DrCalcClipObj* pObj = new (m_pDrMan->m_workHandle, nullptr, 0)
        DrCalcClipObj(static_cast<const unsigned char*>(resource), m_pDrMan);
    m_clipStockLists[DrMan::s_nDblStockIdx].pushBack(pObj);
    return pObj;
}

DrCalcCpPlaneObj* DrCalcClipMan::createCpPlaneObj(const void* resource) {
    CS lock(*DrMan::getCriticalSection());
    DrCalcCpPlaneObj* pObj = new (m_pDrMan->m_workHandle, nullptr, 0) DrCalcCpPlaneObj(resource);
    m_cpPlaneStockLists[DrMan::s_nDblStockIdx].pushBack(pObj);
    return pObj;
}

DrCalcClipObj::DrCalcClipObj(const unsigned char* pRes, DrMan* drMan)
    : m_pBitData(), m_relFlag(), m_bitWorkSize(), m_hitPriority(), m_hitNum(), m_pBitWork(), m_pBitTbl() {
    setupClip(pRes, drMan);
}

DrCalcClipObj::~DrCalcClipObj() {
    if (m_pBitWork != nullptr) {
        mtl::MemManager::deallocate(m_pBitWork, 0, false);
        m_pBitWork = nullptr;  // (Switch 2 clears it)
    }
}

bool DrCalcClipObj::testObjectClip(const mm::Vec3& pos, float radius, unsigned int* pBitTbl) {
    if (m_pBitData == nullptr) {
        return false;
    }
    m_pBitTbl = pBitTbl;
    memset(m_pBitWork, 0, m_bitWorkSize);
    m_hitPriority = -1;
    m_hitNum = 0;
    const ResHeader* pRes = m_pRes;
    seachCheckTree(getTree(pRes->checkTreeOfs), pos, radius);
    seachOffTree(reinterpret_cast<const MdsClipListTreeData*>(getResData(m_pRes, pRes->offTreeOfs)), pos, radius);
    bool clip = false;
    for (int i = 0; i < m_hitNum; i++) {
        unsigned short bit = m_hits[i];
        if (m_pBitWork[bit >> 5] & (1 << (bit & 31))) {
            clip = !(m_pBitData[bit].flags & 1);
        }
    }
    return clip;
}

// (Switch 2 has no copy of its own: inline, only the out-of-line constructor calls it; Switch 1 kept one)
inline void DrCalcClipObj::setupClip(const unsigned char* pRes, DrMan* drMan) {
    const ResHeader* pHeader = reinterpret_cast<const ResHeader*>(pRes);
    m_pRes = pHeader;
    m_pShapeData = reinterpret_cast<const ShapeEntry*>(getResData(pHeader->shapeOfs));
    m_pTree = getTree(pHeader->treeOfs);
    m_bitNum = pHeader->bitNum;
    m_pCheckData = reinterpret_cast<const CheckEntry*>(getResData(pHeader->checkDataOfs));
    if (m_pBitWork != nullptr) {
        mtl::MemManager::deallocate(m_pBitWork, 0, false);
        m_pBitWork = nullptr;
    }
    if (pHeader->bitDataNum != 0) {
        m_pBitData = reinterpret_cast<const BitInfo*>(getResData(pHeader->bitDataOfs));
        short size = pHeader->bitDataNum / 32 * 4 + 4;
        size += (32 - size % 32) % 32;
        m_bitWorkSize = size;
        m_pBitWork = static_cast<unsigned int*>(
            mtl::MemManager::allocate(drMan->m_allocHandle, m_bitWorkSize, 0x20, "no name", 0));
    } else {
        m_pBitData = nullptr;
    }
}

// Switch 2 marks the release by the triple-buffered stock index (Switch 1: s_nDblStockIdx)
void DrCalcClipObj::release() { m_relFlag |= 1 << DrMan::s_nTriStockIdx; }

bool DrCalcClipObj::clipcoli_sphere(const unsigned char* pData, const mm::Vec3& pos) {
    const ShapeData* pShape = reinterpret_cast<const ShapeData*>(pData);
    float dx = pos.x - pShape->pos[0];
    float dy = pos.y - pShape->pos[1];
    float dz = pos.z - pShape->pos[2];
    return dx * dx + dy * dy + dz * dz <= pShape->radiusSq;
}

void DrCalcClipObj::seachTree(const MdsClipListTreeData* pTree, const mm::Vec3& pos) {
    if (pTree->max[0] < pos.x || pTree->min[0] > pos.x || pTree->max[2] < pos.z || pTree->min[2] > pos.z ||
        pTree->max[1] < pos.y || pTree->min[1] > pos.y) {
        return;
    }
    int childNum = pTree->childNum;
    if (childNum != 0) {
        const unsigned short* pChildren = reinterpret_cast<const unsigned short*>(getResData(m_pRes, pTree->childOfs));
        for (int i = 0; i < childNum; i++, pChildren++) {
            seachTree(m_pTree + *pChildren, pos);
        }
    }
    int leafNum = pTree->leafNum;
    if (leafNum != 0) {
        const unsigned short* pLeaves = reinterpret_cast<const unsigned short*>(getResData(m_pRes, pTree->leafOfs));
        for (int i = 0; i < leafNum; i++, pLeaves++) {
            const ShapeEntry* pShape = m_pShapeData + *pLeaves;
            if (!(m_pBitTbl[pShape->bit >> 5] & (1 << (pShape->bit & 31)))) {
                const CheckEntry* pCheck = m_pCheckData + *pLeaves;
                if (pCheck->dispBit == 0 ||
                    !(DrMan::getIns()->m_dispOff.m_render->m_value.m_bits[pCheck->dispBit >> 5] & (1 << (pCheck->dispBit & 31)))) {
                    if ((this->*s_pColiCheck[pShape->type])(reinterpret_cast<const unsigned char*>(m_pRes) + pShape->dataOfs, pos)) {
                        m_pBitTbl[pShape->bit >> 5] |= 1 << (pShape->bit & 31);
                        if (m_pBitData != nullptr) {
                            const BitInfo* pBit = m_pBitData + pShape->bit;
                            if (pBit->flags & 8) {
                                m_relFlag |= 8;
                            }
                            if (pBit->flags & 4) {
                                m_relFlag |= 0x10;
                            }
                        }
                    }
                }
            }
        }
    }
}

// SW2 only: the view position `frame` calculation banks away (the camera's global position in that bank of its
// threadval), m_viewPos for frame 0 or no camera
const mm::Vec3& DrCalcViewWork::fn_71007B4740(short frame) {
    if (frame) {
        ScnObjCam* cam = DrMan::getIns()->m_scn->getCam(m_camIdx);
        if (cam != nullptr) {
            // the original calls it twice and drops the first result (the frame-rate query has no side effect we
            // know of; the call stays for the bytes)
            DevGraph::fn_7100B871A0();
            int ofs = frame;
            const threadval<ScnObjCam::RENDER_INFO>::COPY* buf = cam->m_info.m_buf[0];
            int fps = DevGraph::fn_7100B871A0();
            WorkCpu* cpu = WorkCpu::sys();
            unsigned char bank = cpu != nullptr ? cpu->m_cpuBank : 0;
            int count = fps == 30 ? 2 : 3;
            int index = (ofs + bank + count) % count;
            return buf[index].m_value.m_transform.m_posGbl;
        }
    }
    return m_viewPos;
}

void DrCalcClipObj::seachCheckTree(const MdsClipListTreeData* pTree, const mm::Vec3& pos, float radius) {
    if (pTree->max[0] < pos.x || pTree->min[0] > pos.x || pTree->max[2] < pos.z || pTree->min[2] > pos.z ||
        pTree->max[1] < pos.y || pTree->min[1] > pos.y) {
        return;
    }
    int childNum = pTree->childNum;
    if (childNum != 0) {
        const unsigned short* pChildren = reinterpret_cast<const unsigned short*>(getResData(m_pRes, pTree->childOfs));
        for (int i = 0; i < childNum; i++, pChildren++) {
            seachCheckTree(m_pTree + *pChildren, pos, radius);
        }
    }
    int leafNum = pTree->leafNum;
    if (leafNum != 0) {
        const unsigned short* pLeaves = reinterpret_cast<const unsigned short*>(getResData(m_pRes, pTree->leafOfs));
        for (int i = 0; i < leafNum; i++, pLeaves++) {
            const ShapeEntry* pShape = m_pShapeData + *pLeaves;
            const BitInfo* pBit = m_pBitData + pShape->bit;
            if (!(pBit->flags & 2) && (m_pBitTbl[pShape->bit >> 5] & (1 << (pShape->bit & 31)))) {
                const CheckEntry* pCheck = m_pCheckData + *pLeaves;
                if ((pCheck->dispBit == 0 ||
                     !(DrMan::getIns()->m_dispOff.m_render->m_value.m_bits[pCheck->dispBit >> 5] & (1 << (pCheck->dispBit & 31)))) &&
                    !(pBit->range < radius) && pBit->priority >= m_hitPriority &&
                    !(m_pBitWork[pShape->bit >> 5] & (1 << (pShape->bit & 31)))) {
                    if ((this->*s_pColiCheck[pShape->type])(reinterpret_cast<const unsigned char*>(m_pRes) + pShape->dataOfs,
                                                            pos) &&
                        m_hitNum < 8) {
                        if (pBit->priority > m_hitPriority) {
                            m_hitNum = 0;
                            m_hitPriority = pBit->priority;
                        }
                        m_hits[m_hitNum++] = pShape->bit;
                        m_pBitWork[pShape->bit >> 5] |= 1 << (pShape->bit & 31);
                    }
                }
            }
        }
    }
}

void DrCalcClipObj::seachOffTree(const MdsClipListTreeData* pTree, const mm::Vec3& pos, float radius) {
    if (pTree->max[0] < pos.x || pTree->min[0] > pos.x || pTree->max[2] < pos.z || pTree->min[2] > pos.z ||
        pTree->max[1] < pos.y || pTree->min[1] > pos.y) {
        return;
    }
    int childNum = pTree->childNum;
    if (childNum != 0) {
        const unsigned short* pChildren = reinterpret_cast<const unsigned short*>(getResData(m_pRes, pTree->childOfs));
        for (int i = 0; i < childNum; i++, pChildren++) {
            seachOffTree(m_pTree + *pChildren, pos, radius);
        }
    }
    int leafNum = pTree->leafNum;
    if (leafNum != 0) {
        const unsigned short* pLeaves = reinterpret_cast<const unsigned short*>(getResData(m_pRes, pTree->leafOfs));
        for (int i = 0; i < leafNum; i++, pLeaves++) {
            const ShapeEntry* pShape = m_pShapeData + *pLeaves;
            if (m_pBitWork[pShape->bit >> 5] & (1 << (pShape->bit & 31))) {
                const CheckEntry* pCheck = m_pCheckData + *pLeaves;
                if (pCheck->dispBit == 0 ||
                    !(DrMan::getIns()->m_dispOff.m_render->m_value.m_bits[pCheck->dispBit >> 5] & (1 << (pCheck->dispBit & 31)))) {
                    const BitInfo* pBit = m_pBitData + pShape->bit;
                    if (!(pBit->range < radius) && pBit->priority >= m_hitPriority) {
                        if ((this->*s_pColiCheck[pShape->type])(
                                reinterpret_cast<const unsigned char*>(m_pRes) + pShape->dataOfs, pos)) {
                            for (int j = 0; j < m_hitNum; j++) {
                                if (m_hits[j] == pShape->bit) {
                                    m_pBitWork[pShape->bit >> 5] &= ~(1 << (pShape->bit & 31));
                                    break;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

bool DrCalcClipObj::clipcoli_box(const unsigned char* pData, const mm::Vec3& pos) {
    const RotShapeData* pShape = reinterpret_cast<const RotShapeData*>(pData);
    float dx = pos.x - pShape->pos[0];
    float dy = pos.y - pShape->pos[1];
    float dz = pos.z - pShape->pos[2];
    if (!(dx * dx + dy * dy + dz * dz <= pShape->radiusSq)) {
        return false;
    }
    float lx = dx * pShape->mtx[0][0] + dy * pShape->mtx[1][0] + dz * pShape->mtx[2][0];
    if (!(pShape->size[0] >= lx && lx >= -pShape->size[0])) {
        return false;
    }
    float lz = dx * pShape->mtx[0][2] + dy * pShape->mtx[1][2] + dz * pShape->mtx[2][2];
    if (!(pShape->size[2] >= lz && lz >= -pShape->size[2])) {
        return false;
    }
    float ly = dx * pShape->mtx[0][1] + dy * pShape->mtx[1][1] + dz * pShape->mtx[2][1];
    if (!(pShape->size[1] >= ly)) {
        return false;
    }
    if (!(ly >= -pShape->size[1])) {
        return false;
    }
    return true;
}


bool DrCalcClipObj::clipcoli_cylinder(const unsigned char* pData, const mm::Vec3& pos) {
    const RotShapeData* pShape = reinterpret_cast<const RotShapeData*>(pData);
    float dx = pos.x - pShape->pos[0];
    float dy = pos.y - pShape->pos[1];
    float dz = pos.z - pShape->pos[2];
    if (!(dx * dx + dy * dy + dz * dz <= pShape->radiusSq)) {
        return false;
    }
    float ly = dx * pShape->mtx[0][1] + dy * pShape->mtx[1][1] + dz * pShape->mtx[2][1];
    if (!(pShape->size[1] >= ly && ly >= -pShape->size[1])) {
        return false;
    }
    float lx = dx * pShape->mtx[0][0] + dy * pShape->mtx[1][0] + dz * pShape->mtx[2][0];
    float lz = dx * pShape->mtx[0][2] + dy * pShape->mtx[1][2] + dz * pShape->mtx[2][2];
    return lx * lx + lz * lz <= pShape->size[0];
}

bool DrCalcClipObj::clipcoli_notrot_box(const unsigned char* pData, const mm::Vec3& pos) {
    const ShapeData* pShape = reinterpret_cast<const ShapeData*>(pData);
    // Switch 2 subtracts the centre as one vector (its fourth lane is radiusSq) and tests the axes by the lanes
    mm::Vec3 d = pos - *reinterpret_cast<const mm::Vec3*>(pShape->pos);
    if (!(d.dot(d) <= pShape->radiusSq)) {
        return false;
    }
    if (!(pShape->size[0] >= d.x && d.x >= -pShape->size[0])) {
        return false;
    }
    if (!(pShape->size[2] >= d.z && d.z >= -pShape->size[2])) {
        return false;
    }
    if (pShape->size[1] >= d.y) {
        return d.y >= -pShape->size[1];
    }
    return false;
}

bool DrCalcClipObj::clipcoli_notrot_cylinder(const unsigned char* pData, const mm::Vec3& pos) {
    const ShapeData* pShape = reinterpret_cast<const ShapeData*>(pData);
    // Switch 2: one vector subtraction as in clipcoli_notrot_box, then x * x + z * z of it
    mm::Vec3 d = pos - *reinterpret_cast<const mm::Vec3*>(pShape->pos);
    if (!(pShape->size[0] >= d.y && d.y >= -pShape->size[0])) {
        return false;
    }
    return d.lengthSqXZ() <= pShape->radiusSq;
}

DrCalcCpPlaneObj::DrCalcCpPlaneObj(const void* resource) : m_pPlaneWork(), m_planeNum(), m_relFlag() {
    const unsigned char* pRes = static_cast<const unsigned char*>(resource);
    const unsigned int* pWords = static_cast<const unsigned int*>(resource);
    m_planeIdx = pWords[2];
    m_pData0 = pRes + pWords[0];
    m_pData1 = pRes + pWords[1];
    m_pPlaneWork = mtl::MemManager::allocate(DrMan::get()->m_allocHandle, m_planeIdx * 0x20, 0x10, "no name", 0);
}

DrCalcCpPlaneObj::~DrCalcCpPlaneObj() {
    if (m_pPlaneWork != nullptr) {
        mtl::MemManager::deallocate(m_pPlaneWork, 0, false);
        m_pPlaneWork = nullptr;  // (Switch 2 clears it)
    }
}

void DrCalcCpPlaneObj::release() {
    m_relFlag |= 1 << DrMan::s_nTriStockIdx;
    m_planeIdx = 0;
}

DrCalcClipWorkCone::DrCalcClipWorkCone() { m_type = 2; }

void DrCalcClipWorkCone::setConeWork(const mm::Vec3& pos, const mm::Vec3& dir, float angle, float length) {
    m_pos = pos;
    m_dir = dir;
    m_axis = dir * length;
    m_dirDotPos = m_dir.dot(m_pos);
    m_angle = angle;
    m_sin = sinf(angle);
    m_cosHalf = cosf(angle * 0.5f);
    m_length = length;
}

bool DrCalcClipWorkCone::clipTest(const mm::Vec3& pos, float radius) const {
    mm::Vec3 v = pos - m_pos;
    float range = m_length + radius;
    float lenSq = v.dot(v);
    if (lenSq > range * range) {
        return false;
    }
    if (-(pos.dot(m_dir) - m_dirDotPos) > radius) {
        return false;
    }
    mm::Vec3 n = v;
    n.normalizeEst();
    if (n.dot(m_dir) - m_cosHalf > 0.0f) {
        return true;
    }
    mm::Vec3 side = v.cross(m_dir);
    mm::Vec3 out = m_dir.cross(side);
    out.normalizeEst();
    mm::Vec3 edge = m_dir + out * m_sin;
    mm::Vec3 normal = edge.cross(side);
    normal.normalizeEst();
    return normal.dot(pos) - normal.dot(m_pos) <= radius;
}

// the same test as clipTest: 0 outside, 1 touching or inside
int DrCalcClipWorkCone::clipTypeTest(const mm::Vec3& pos, float radius) const {
    mm::Vec3 v = pos - m_pos;
    float range = m_length + radius;
    float lenSq = v.dot(v);
    if (lenSq > range * range) {
        return 0;
    }
    if (-(pos.dot(m_dir) - m_dirDotPos) > radius) {
        return 0;
    }
    mm::Vec3 n = v;
    n.normalizeEst();
    if (n.dot(m_dir) - m_cosHalf > 0.0f) {
        return 1;
    }
    mm::Vec3 side = v.cross(m_dir);
    mm::Vec3 out = m_dir.cross(side);
    out.normalizeEst();
    mm::Vec3 edge = m_dir + out * m_sin;
    mm::Vec3 normal = edge.cross(side);
    normal.normalizeEst();
    return normal.dot(pos) - normal.dot(m_pos) <= radius;
}

DrCalcClipWorkPlane::DrCalcClipWorkPlane() {}

DrCalcClipWorkShadowPlane::DrCalcClipWorkShadowPlane() {}

bool DrCalcClipWorkPlane::clipTest(const mm::Vec3& pos, float radius) const {
    for (int i = 0; i < 6; i++) {
        if (pos.dot(m_planes[i].normal) + m_planes[i].d > radius) {
            return false;
        }
    }
    return true;
}

int DrCalcClipWorkPlane::clipTypeTest(const mm::Vec3& pos, float radius) const {
    int type = 1;
    for (int i = 0; i < 6; i++) {
        float dist = pos.dot(m_planes[i].normal) + m_planes[i].d;
        if (dist > radius) {
            return 0;
        }
        if (radius - dist < radius + radius) {
            type = 2;
        }
    }
    return type;
}

bool DrCalcClipWorkViewPlane::clipTest(const mm::Vec3& pos, float radius) const {
    for (int i = 0; i < 5; i++) {
        if (pos.dot(m_planes[i].normal) + m_planes[i].d > radius) {
            return false;
        }
    }
    return true;
}

// an axis-aligned box (center, half size) is out when all eight corners lie on the outer side of one plane
bool DrCalcClipWorkViewPlane::clipTest(const float* center, const float* size) const {
    float maxX = center[0] + size[0];
    float maxY = center[1] + size[1];
    float maxZ = center[2] + size[2];
    float minX = center[0] - size[0];
    float minY = center[1] - size[1];
    float minZ = center[2] - size[2];
    for (int i = 0; i < 5; i++) {
        const mm::Plane& plane = m_planes[i];
        if (mm::Vec3(maxX, maxY, maxZ).dot(plane.normal) + plane.d < 0.0f) continue;
        if (mm::Vec3(maxX, maxY, minZ).dot(plane.normal) + plane.d < 0.0f) continue;
        if (mm::Vec3(minX, maxY, maxZ).dot(plane.normal) + plane.d < 0.0f) continue;
        if (mm::Vec3(minX, maxY, minZ).dot(plane.normal) + plane.d < 0.0f) continue;
        if (mm::Vec3(maxX, minY, maxZ).dot(plane.normal) + plane.d < 0.0f) continue;
        if (mm::Vec3(maxX, minY, minZ).dot(plane.normal) + plane.d < 0.0f) continue;
        if (mm::Vec3(minX, minY, maxZ).dot(plane.normal) + plane.d < 0.0f) continue;
        if (mm::Vec3(minX, minY, minZ).dot(plane.normal) + plane.d < 0.0f) continue;
        return false;
    }
    return true;
}

// points are out when all of them lie on the outer side of one plane
bool DrCalcClipWorkViewPlane::clipTest(const mm::Vec3* points, int num) const {
    for (int i = 0; i < 5; i++) {
        int j;
        for (j = 0; j < num; j++) {
            if (points[j].dot(m_planes[i].normal) + m_planes[i].d < 0.0f) {
                break;
            }
        }
        if (j >= num) {
            return false;
        }
    }
    return true;
}

int DrCalcClipWorkViewPlane::clipTypeTest(const mm::Vec3& pos, float radius) const {
    int type = 1;
    for (int i = 0; i < 5; i++) {
        float dist = pos.dot(m_planes[i].normal) + m_planes[i].d;
        if (dist > radius) {
            return 0;
        }
        if (radius - dist < radius + radius) {
            type = 2;
        }
    }
    return type;
}

bool DrCalcClipWorkShadowPlane::clipTest(const mm::Vec3& pos, float radius) const {
    for (int i = 0; i < 4; i++) {
        if (pos.dot(m_planes[i].normal) + m_planes[i].d > radius) {
            return false;
        }
    }
    return true;
}

int DrCalcClipWorkShadowPlane::clipTypeTest(const mm::Vec3& pos, float radius) const {
    int type = 1;
    for (int i = 0; i < 4; i++) {
        float dist = pos.dot(m_planes[i].normal) + m_planes[i].d;
        if (dist > radius) {
            return 0;
        }
        if (radius - dist < radius + radius) {
            type = 2;
        }
    }
    return type;
}

void DrCalcClipWorkViewPoli::createLineNormal(mm::Vec3& out, const mm::Vec3& origin, const mm::Vec3& dir,
                                              const mm::Vec3& point) const {
    float lenSq = dir.dot(dir);
    float t = dir.dot(point - origin) / lenSq;
    mm::Vec3 pos = origin + dir * t;
    out.x = point.x - pos.x;
    out.y = point.y - pos.y;
    out.z = point.z - pos.z;
    float len = out.length();
    if (len <= 1e-6f) {
        out = mm::Vec3::zero;
    } else {
        float scale = 1.0f / len;
        out.x = scale * out.x;
        out.y = scale * out.y;
        out.z = scale * out.z;
    }
}

void DrCalcMan::renderEnd() {
    DrCalcViewWork* pWork = m_pViewWork;
    if (pWork->m_renderReq) {
        pWork->m_renderReq = false;
    }
    pWork->m_oldView = pWork->m_view;
    pWork->m_oldBillboard = pWork->m_billboard;
}

void DrCalcMan::shadowEnd() { m_pViewWork->m_billboard = m_pViewWork->m_saveBillboard; }

int DrCalcViewWork::unistatic_lightDir(float* pDst) {
    DrLightMan* pLightMan = m_pDrMan->m_lightMan;
    int num = pLightMan->m_stockCount;
    int n = num > 2 ? 2 : num;
    const mm::Vec3* pDir = pLightMan->m_stockDir;
    for (int i = 0; i < n; i++, pDir++) {
        float x = -pDir->x;
        float y = -pDir->y;
        float z = -pDir->z;
        mm::Vec3 dir(m_view.m[0][0] * x + m_view.m[1][0] * y + m_view.m[2][0] * z,
                     m_view.m[0][1] * x + m_view.m[1][1] * y + m_view.m[2][1] * z,
                     m_view.m[0][2] * x + m_view.m[1][2] * y + m_view.m[2][2] * z);
        float len = dir.length();
        if (len <= 1e-6f) {
            dir = mm::Vec3::zero;
        } else {
            float scale = 1.0f / len;
            dir.x = dir.x * scale;
            dir.y = dir.y * scale;
            dir.z = scale * dir.z;
        }
        pDst[i * 4 + 0] = dir.x;
        pDst[i * 4 + 1] = dir.y;
        pDst[i * 4 + 2] = dir.z;
    }
    for (int i = n; i < 2; i++) {
        pDst[i * 4 + 0] = 0.0f;
        pDst[i * 4 + 1] = 0.0f;
        pDst[i * 4 + 2] = 1.0f;
    }
    pDst[3] = 1.0f / m_pDrMan->m_pixlMan->m_objTbl->m_toneMapVal[0];
    return DrResMdoUniformBlock::s_nVarSizeTbl[28];
}

int DrCalcViewWork::unistatic_lightCol(float* pDst) {
    DrLightMan* pLightMan = m_pDrMan->m_lightMan;
    int num = pLightMan->m_stockCount;
    int n = num > 2 ? 2 : num;
    const mm::Col3* pCol = pLightMan->m_stockColor;
    for (int i = 0; i < n; i++, pCol++) {
        pDst[i * 4 + 0] = pCol->r;
        pDst[i * 4 + 1] = pCol->g;
        pDst[i * 4 + 2] = pCol->b;
    }
    for (int i = n; i < 2; i++) {
        pDst[i * 4 + 0] = 0.0f;
        pDst[i * 4 + 1] = 0.0f;
        pDst[i * 4 + 2] = 0.0f;
    }
    return DrResMdoUniformBlock::s_nVarSizeTbl[29];
}

int DrCalcViewWork::unistatic_lightAmb(float* pDst) {
    DrLightMan* pLightMan = m_pDrMan->m_lightMan;
    pDst[0] = pLightMan->m_ambColor.r;
    pDst[1] = pLightMan->m_ambColor.g;
    pDst[2] = pLightMan->m_ambColor.b;
    pDst[3] = 1.0f;
    return DrResMdoUniformBlock::s_nVarSizeTbl[30];
}

int DrCalcViewWork::unistatic_diffuseIBL(float* pDst) {
    mm::Mat44 mtx[3];
    memset(mtx, 0, sizeof(mtx));
    grlib::ShdMat44TransposeMat44Array(pDst, mtx, 3);
    return DrResMdoUniformBlock::s_nVarSizeTbl[58];
}

}  // namespace ml
