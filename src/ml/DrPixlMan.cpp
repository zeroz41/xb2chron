#define MM_LIB_FROM_XBRD
#include "classes/ml/DrPixlShadowObj.h"
#include "classes/ml/DrAPCache.h"
#include "grlib/CGLibRenderTarget.h"
#include "ml/DrPixlPostParm.h"
#include "ml/DrPixlMan.h"
#include "ml/DrPixlPostMan.h"
#include "ml/DrPixlDeferred.h"
#include "ml/DrPixlSkyDome.h"
#include "ml/DrPixlToonGrad.h"
#include "ml/DrPixlPostObjCapture.h"
#include "ml/DrPixlPostObj.h"
#include "ml/DrPixlTileParm.h"
#include "ml/DrPixlShadowMan.h"
#include "ml/DrPixlShadowCacheMan.h"
#include "ml/DrPixlPostObjCubeMapMultiIBL.h"
#include "ml/DrPixlPostObjCubeMapIBL.h"
#include "ml/DrPixlPostObjVolume.h"
#include "ml/DrPixlPostObjMotionBlur.h"
#include "ml/DrPixlPostObjBloom.h"
#include "ml/DrPixlMdlSampler.h"
#include "ml/DrCalcMan.h"
#include "ml/DrPixlRenderTarget.h"
#include "ml/DrPixlFormat.h"
#include "ml/DrFogMan.h"
#include "ml/DrLightMan.h"
#include "ml/DrMdlMan.h"
#include "classes/ml/DrPixlShadowObjDir.h"
#include "classes/ml/DrPixlMemMan.h"
#include "classes/ml/DrPixlShadowObjSpt.h"
#include "classes/ml/DrMan.h"
#include "ml/DrAPGxType.h"
#include "grlib/CGLibCtl.h"
#include "ml/DrResQueryObj.h"
#include "ml/DrIniSys.h"
#include "mm/Col4.h"
#include "grlib/CGLibState.h"
#include "grlib/CGLibTexture.h"
#include "ml/DrCalcViewWork.h"
#include "ml/DrShdDataObj.h"
#include "ml/DrShdDataList.h"
#include "ml/DrPixlOccQuery.h"
#include "ml/DrShdMan.h"
#include "ml/DrShdLgtMan.h"
#include "ml/DrShdLgtGlobalIBL.h"
#include "classes/ml/DrShdLgtHybrid.h"
#include "classes/ml/DrShdLgtClustered.h"
#include "classes/ml/DrLightObjSpt.h"
#include "classes/ml/DrCalcClipWorkViewPoli.h"
#include "classes/grlib/CGLibUniformEtcUtility.h"
#include "mtl/MemManager.h"
#include "ml/DrPixlPostObjDepthofField.h"
#include "ml/DrResFilterData.h"
#include "ml/DrPixlPostObjMotionBlur2.h"
#include "ml/DrPixlPostObjUnbranchToDepth.h"
#include "ml/DrPixlPostObjExpStencil.h"
#include "ml/DrPixlPostObjTSSAO.h"
#include "ml/DrPixlPostObjSSR.h"
#include "ml/DrPixlShadowRaytrace.h"
#include "ml/DrPixlPostObjFxAA.h"
#include "ml/DrPixlPostObjTMAA.h"
#include "ml/DrPixlPostObjRainDrop.h"
#include "ml/DrPixlPostObjToneMap.h"
#include "ml/DrPixlPostObjHistgram.h"
#include "ml/DrPixlPostObjGlassBr.h"
#include "ml/DrCalcGpuCost.h"
#include <math.h>
#include <string.h>

namespace ml {

GrlSurfaceFormat DrPixlFormat::s_MrtFormat[19] = {
    static_cast<GrlSurfaceFormat>(DrAPCache::TEXTYPE_RGBA_8),        static_cast<GrlSurfaceFormat>(DrAPCache::TEXTYPE_RGBA_8),
    static_cast<GrlSurfaceFormat>(DrAPCache::TEXTYPE_RGB10A2_UNORM), static_cast<GrlSurfaceFormat>(DrAPCache::TEXTYPE_RGB10A2_UNORM),
    static_cast<GrlSurfaceFormat>(DrAPCache::TEXTYPE_RGBA_8),        static_cast<GrlSurfaceFormat>(DrAPCache::TEXTYPE_RGB_11),
    static_cast<GrlSurfaceFormat>(DrAPCache::TEXTYPE_RGB_11),        static_cast<GrlSurfaceFormat>(DrAPCache::TEXTYPE_RGBA_8),
    static_cast<GrlSurfaceFormat>(DrAPCache::TEXTYPE_RGBA_8),        static_cast<GrlSurfaceFormat>(DrAPCache::TEXTYPE_RGB_11),
    static_cast<GrlSurfaceFormat>(DrAPCache::TEXTYPE_RGB_11),        static_cast<GrlSurfaceFormat>(DrAPCache::TEXTYPE_RGB_11),
    static_cast<GrlSurfaceFormat>(DrAPCache::TEXTYPE_R_UI8),         static_cast<GrlSurfaceFormat>(DrAPCache::TEXTYPE_RGBA_8),
    static_cast<GrlSurfaceFormat>(DrAPCache::TEXTYPE_RGB_11),        static_cast<GrlSurfaceFormat>(DrAPCache::TEXTYPE_RGB_11),
    static_cast<GrlSurfaceFormat>(DrAPCache::TEXTYPE_RGBA_8),        static_cast<GrlSurfaceFormat>(DrAPCache::TEXTYPE_HALF_X1),
    static_cast<GrlSurfaceFormat>(DrAPCache::TEXTYPE_R_8),
};
GrlSurfaceFormat DrPixlFormat::s_SeparateCol = static_cast<GrlSurfaceFormat>(DrAPCache::TEXTYPE_HALF_X4);
GrlSurfaceFormat DrPixlFormat::s_ResponsiveAAMask = static_cast<GrlSurfaceFormat>(DrAPCache::TEXTYPE_R_8);
GrlSurfaceFormat DrPixlFormat::s_BackFaceDepth = static_cast<GrlSurfaceFormat>(DrAPCache::TEXTYPE_FLOAT_X1);
GrlSurfaceFormat DrPixlFormat::s_LgtLinkGIBFadeList = static_cast<GrlSurfaceFormat>(DrAPCache::TEXTYPE_RG_UI32);
GrlSurfaceFormat DrPixlFormat::s_LgtLinkGIBIndexMask = static_cast<GrlSurfaceFormat>(DrAPCache::TEXTYPE_R_UI32);
GrlSurfaceFormat DrPixlFormat::s_DirShadowFormat = static_cast<GrlSurfaceFormat>(DrAPCache::TEXTYPE_RGB_5);
GrlSurfaceFormat DrPixlFormat::s_QuaterNormalFormat = static_cast<GrlSurfaceFormat>(DrAPCache::TEXTYPE_RGB10A2_UNORM);
GrlSurfaceFormat DrPixlFormat::s_DepthBufferFormat = static_cast<GrlSurfaceFormat>(DrAPCache::TEXTYPE_FLOAT_X1);
GrlSurfaceFormat DrPixlFormat::s_BloomFormat = static_cast<GrlSurfaceFormat>(DrAPCache::TEXTYPE_RGB_11);
GrlSurfaceFormat DrPixlFormat::s_VolumeFormat = static_cast<GrlSurfaceFormat>(DrAPCache::TEXTYPE_RGB_11);
GrlSurfaceFormat DrPixlFormat::s_TMAAFormat = static_cast<GrlSurfaceFormat>(DrAPCache::TEXTYPE_RGB_11);
GrlSurfaceFormat DrPixlFormat::s_DofCalcFormat = static_cast<GrlSurfaceFormat>(DrAPCache::TEXTYPE_HALF_X4);
GrlSurfaceFormat DrPixlFormat::s_DofLastFormat = static_cast<GrlSurfaceFormat>(DrAPCache::TEXTYPE_RGB_11);
GrlSurfaceFormat DrPixlFormat::s_DofCalcSampFormat = static_cast<GrlSurfaceFormat>(DrAPCache::TEXTYPE_FLOAT_X2);
GrlSurfaceFormat DrPixlFormat::s_DofAutoFormat = static_cast<GrlSurfaceFormat>(DrAPCache::TEXTYPE_FLOAT_X1);
GrlSurfaceFormat DrPixlFormat::s_SimilarityFormat = static_cast<GrlSurfaceFormat>(DrAPCache::TEXTYPE_R_8);
GrlSurfaceFormat DrPixlFormat::s_BlurVelFormat = static_cast<GrlSurfaceFormat>(DrAPCache::TEXTYPE_RGBA_8);
GrlSurfaceFormat DrPixlFormat::s_BlurOutFormat = static_cast<GrlSurfaceFormat>(DrAPCache::TEXTYPE_HALF_X4);
GrlSurfaceFormat DrPixlFormat::s_BlurMaskFormat = static_cast<GrlSurfaceFormat>(DrAPCache::TEXTYPE_R_8);
GrlSurfaceFormat DrPixlFormat::s_SsrFormat = static_cast<GrlSurfaceFormat>(DrAPCache::TEXTYPE_HALF_X4);
GrlSurfaceFormat DrPixlFormat::s_ToneMapFormat = static_cast<GrlSurfaceFormat>(DrAPCache::TEXTYPE_HALF_X1);
GrlSurfaceFormat DrPixlFormat::s_SSAOOutFormat = static_cast<GrlSurfaceFormat>(DrAPCache::TEXTYPE_R_8);
GrlSurfaceFormat DrPixlFormat::s_SSAOWorkFormat = static_cast<GrlSurfaceFormat>(DrAPCache::TEXTYPE_R_8);
GrlSurfaceFormat DrPixlFormat::s_SSAOHistory = static_cast<GrlSurfaceFormat>(DrAPCache::TEXTYPE_R_8);
GrlSurfaceFormat DrPixlFormat::s_SSAOMaskFormat = static_cast<GrlSurfaceFormat>(DrAPCache::TEXTYPE_R_8);
GrlSurfaceFormat DrPixlFormat::s_ShwRayFormat = static_cast<GrlSurfaceFormat>(DrAPCache::TEXTYPE_R_8);
GrlSurfaceFormat DrPixlFormat::s_ShwRaytraceFormat = static_cast<GrlSurfaceFormat>(DrAPCache::TEXTYPE_R_8);


DrPixlDeferred::DrPixlDeferred(DrMan* drMan, DrPixlMan* pixlMan)
    : pad_0(), m_drMan(drMan), m_pixlMan(pixlMan), m_shadowTarget(nullptr) {
    m_shdMan = drMan->m_shdMan;
    m_shadowTarget = new (drMan->m_workHandle, nullptr, 0) DrPixlRenderTarget(m_drMan);
    m_shadowTarget->setTextureInfo(1.0f, 1.0f, DrPixlFormat::s_DirShadowFormat, true,
                                   (DrPixlMemMan::get()->m_viewMem + DrMan::getIns()->m_postParmIdx)->m_dirShadowOfs[0]);
    for (int i = 0; i < 2; i++) {
        m_shadowTargetDbl[i] = new (m_drMan->m_workHandle, nullptr, 0) DrPixlRenderTarget(m_drMan);
    }
    m_shadowWidth = 1;
    m_shadowHeight = 1;
}


DrPixlDeferred::~DrPixlDeferred() {
    if (m_shadowTarget != nullptr) {
        delete m_shadowTarget;
        m_shadowTarget = nullptr;
    }
    for (int i = 0; i < 2; i++) {
        if (m_shadowTargetDbl[i] != nullptr) {
            delete m_shadowTargetDbl[i];
            m_shadowTargetDbl[i] = nullptr;
        }
    }
}

void DrPixlDeferred::debugRender() {
    DrMan::ViewInfo* info = m_drMan->m_curViewInfo;
    int w = static_cast<int>(info->m_captureWidth * 0.25f);
    int h = static_cast<int>(info->m_captureHeight * 0.25f);
    int y = h * 2;
    m_shadowTarget->m_drMan->m_pixlMan->debugRender(*m_shadowTarget->m_pTexture, 0, y, w, h, false, false, 1.0f, true);
    DrPixlPostParm* parm = m_drMan->m_postParm[m_drMan->m_postParmIdx];
    if (parm->m_shadowMapDbl[0] == true && parm->m_shadowMapDbl[1] == true) {
        int x = w + 1;
        DrPixlRenderTarget* stock = m_shadowTargetDbl[DrMan::s_nDblStockIdx];
        stock->m_drMan->m_pixlMan->debugRender(*stock->m_pTexture, x, y, w, h, false, false, 1.0f, true);
        DrPixlRenderTarget* cur = m_shadowTargetDbl[DrMan::s_nDblIdx];
        cur->m_drMan->m_pixlMan->debugRender(*cur->m_pTexture, x * 2, y, w, h, false, false, 1.0f, true);
    }
}

void DrPixlDeferred::displayUpdate() {
    DrPixlPostParm* parm = m_drMan->m_postParm[m_drMan->m_postParmIdx];
    int width;
    int height;
    if (parm->m_shadowMapDbl[0]) {
        m_pixlMan->m_objTbl->m_postMan->setDownDepth();
        float scale = parm->m_shadowMapScale;
        width = (int)(scale * m_drMan->m_curViewInfo->m_width);
        height = (int)(scale * m_drMan->m_curViewInfo->m_height);
    } else {
        width = m_drMan->m_curViewInfo->m_width;
        height = m_drMan->m_curViewInfo->m_height;
    }
    if ((m_shadowWidth != 0 || m_shadowHeight != 0) && (width != m_shadowWidth || height != m_shadowHeight)) {
        m_shadowTarget->setTextureInfo(width, height, DrPixlFormat::s_DirShadowFormat, true,
                                       (DrPixlMemMan::get()->m_viewMem + DrMan::getIns()->m_postParmIdx)->m_dirShadowOfs[0]);
        if (m_drMan->m_postParm[m_drMan->m_postParmIdx]->m_shadowMapDbl[0]) {
            m_shadowTargetDbl[0]->setTextureInfo(width, height, DrPixlFormat::s_DirShadowFormat, true,
                                                 (DrPixlMemMan::get()->m_viewMem + DrMan::getIns()->m_postParmIdx)->m_dirShadowOfs[1]);
            m_shadowTargetDbl[1]->setTextureInfo(width, height, DrPixlFormat::s_DirShadowFormat, true,
                                                 (DrPixlMemMan::get()->m_viewMem + DrMan::getIns()->m_postParmIdx)->m_dirShadowOfs[2]);
        }
        m_shadowWidth = width;
        m_shadowHeight = height;
    }
}

grlib::CGLibTextureBuffer* DrPixlDeferred::getShadowMapTexture() const {
    DrLightMan* lightMan = m_drMan->m_lightMan;
    if (m_drMan->m_shadowRenderOff || !lightMan->m_shadowOn || lightMan->m_shadowRate <= 0.0f) {
        return m_drMan->m_pixlMan->getDammyWhiteTexObj();
    }
    DrPixlPostParm* postParm = m_drMan->m_postParm[m_drMan->m_postParmIdx];
    if (postParm->m_shadowMapDbl[0] == true && postParm->m_shadowMapDbl[1] == true) {
        return m_shadowTargetDbl[DrMan::s_nDblIdx]->m_pTexture;
    }
    return m_shadowTarget->m_pTexture;
}

// the shadow and light passes of the fast path; the int is not read (DrPixlMan::fastDeferredRender passes none)
void DrPixlDeferred::fastDeferredRender(int) {
    DrLightMan* lightMan = m_drMan->m_lightMan;
    DrShdLgtMan* lgtMan = m_drMan->m_shdMan->m_lgtMan;
    lgtMan->renderBegin();
    if (!m_drMan->m_reserved1EEA[1]) {
        // written as "not at or below 0": the pass runs for a NaN rate too
        if (!m_drMan->m_shadowRenderOff && !(m_drMan->m_lightMan->m_shadowRate <= 0.0f)) {
            DrPixlShadowMan* shadowMan = m_pixlMan->m_objTbl->m_shadowMan;
            DrMdlMan* mdlMan = shadowMan->m_drMan->m_mdlMan;
            for (int i = 0; i < shadowMan->m_objNum; i++) {
                if (shadowMan->m_objs[i]->dispChk() && shadowMan->m_objs[i]->m_active != 0) {
                    if (mdlMan->shadowRender(shadowMan->m_objs[i])) {
                        shadowMan->m_objs[i]->renderLight();
                    } else {
                        shadowMan->m_objs[i]->stockTile();
                    }
                }
            }
        }
        if (!m_drMan->m_reserved1EF4[1]) {
            lgtMan->m_pClustered->render(lgtMan, lightMan);
        }
        lgtMan->setupLgtBuff();
        lgtMan->m_pHybrid->render(lgtMan, lightMan);
        m_pixlMan->m_objTbl->m_obj[5][0]->setColorInvalidate();
    }
    DrAPGxType::setupBlend(0);
    m_pixlMan->setMainViewPort();
    m_pixlMan->m_renderTarget = 0;
}

void DrPixlDeferred::lastDeferredRender() {
    lgtCalcRender();
    if (m_pixlMan->m_drMan->m_postParm[m_pixlMan->m_drMan->m_postParmIdx]->m_toneMap) {
        m_pixlMan->m_objTbl->m_obj[6][0]->setColorInvalidate();
    }
    m_pixlMan->m_objTbl->m_postMan->fn_7100841560();
    DrAPGxType::setupBlend(0);
    m_pixlMan->setMainViewPort();
    m_pixlMan->m_renderTarget = 0;
    if (m_pixlMan->m_objTbl->m_flags & 2) {
        DrAPGxType::setupScreenQuads(false);
        m_pixlMan->setMainRenderTarget();
        m_pixlMan->toneMapRender(false);
    }
}

void DrPixlDeferred::lgtCalcRender() {
    DrPixlMan* pixlMan = m_pixlMan;
    pixlMan->m_renderTarget = 6;
    grlib::CGLibState::beginRegisterRenderTarget();
    grlib::CGLibState::setRegisterRenderTarget(*pixlMan->m_objTbl->m_obj[5][0], (grlib::GrlMrtType)0);
    grlib::CGLibState::setRegisterRenderTarget(*pixlMan->m_objTbl->m_obj[6][0], (grlib::GrlMrtType)1);
    grlib::CGLibState::setRegisterRenderTarget(**(pixlMan->m_objTbl->m_obj[9] + DrMan::s_nDblIdx), (grlib::GrlMrtType)2);
    grlib::CGLibState::setRegisterDepthTarget(*pixlMan->getDepthObj()->m_pDepthBuffer);
    grlib::CGLibState::endRegisterRenderTarget();
    DrAPGxType::setupCullingOff();
    DrAPGxType::setupBlend(7);
    pixlMan = m_pixlMan;
    grlib::CGLibState::beginRegisterRenderTarget();
    grlib::CGLibState::setRegisterRenderTarget(*pixlMan->m_objTbl->m_obj[5][0], (grlib::GrlMrtType)0);
    grlib::CGLibState::setRegisterDepthTarget(*pixlMan->getDepthObj()->m_pDepthBuffer);
    grlib::CGLibState::endRegisterRenderTarget();
}

// lbl_71015E9690: the pixel manager the constructor registers (name inferred); used keeps get()
// from folding to null while the constructor is not written
__attribute__((used)) static DrPixlMan* s_pInstance;

void DrPixlMan::toneMapRender(bool depth) {
    DrShdDataList* list = m_drMan->m_shdMan->m_dataList;
    grlib::CGLibRenderTarget* downDepth = *(m_objTbl->m_postMan->m_downDepth + DrMan::s_nDblIdx);
    DrCalcViewWork* viewWork = m_drMan->m_calcMan->m_pViewWork;
    DrPixlPostParm* parm = m_drMan->m_postParm[m_drMan->m_postParmIdx];
    DrAPCache* cache = m_drMan->m_apCache;
    DrAPGxType::setupScreenQuads(false);
    DrShdDataObj* obj = list->getPostShdObj(2);
    bool useDepth = downDepth != nullptr && depth;
    if (useDepth) {
        DrAPGxType::setupDepthContl(1, 1, 7);
        obj->setDeclarationIdx(obj->getDeclarationOfs("PIXL_TYPE"), 2);
    } else {
        obj->setDeclarationIdx(obj->getDeclarationOfs("PIXL_TYPE"), 1);
    }
    list->bindQuadsTex();
    obj->setupShader(0u);
    grlib::CGLibUniformEtcUtility uniform(obj);
    uniform.setUseUniformBlock("U_POST");
    unsigned int location = obj->getCurrentShader().getTextureLocation("s0");
    float val[4];
    val[0] = m_objTbl->m_toneMapVal[0];
    val[1] = viewWork->m_proj.m[2][2];
    val[2] = viewWork->m_proj.m[3][2];
    val[3] = 0.0f;
    uniform.setF32SetVec4(0, val);
    float scale[4];
    if (parm->m_hdrFilter && depth) {
        DrPixlRenderTarget* hdrBuff = m_objTbl->m_hdrBuff[0];
        float width = hdrBuff->m_width;
        float height = hdrBuff->m_height;
        scale[0] = (width - 1.0f) / width;
        scale[1] = (height - 1.0f) / height;
        scale[2] = 1.0f / (width + width);
        scale[3] = 1.0f / (height + height);
        cache->beginTexSampling(2, 1);
    } else {
        scale[0] = 1.0f;
        scale[1] = 1.0f;
        scale[2] = 0.0f;
        scale[3] = 0.0f;
        cache->beginTexSampling(2, 0);
    }
    cache->setTexture(*m_objTbl->m_hdrBuff[0]->m_pTexture, location);
    uniform.setF32SetVec4(0x10, scale);
    if (useDepth) {
        float width = downDepth->m_width;
        float height = downDepth->m_height;
        val[0] = (width - 1.0f) / width;
        val[1] = (height - 1.0f) / height;
        val[2] = 1.0f / (width + width);
        val[3] = 1.0f / (height + height);
        uniform.setF32SetVec4(0x20, val);
        unsigned int depLocation = obj->getCurrentShader().getTextureLocation("dep");
        cache->beginTexSampling(2, 1);
        cache->setTexture(*downDepth->m_pTexture, depLocation);
        uniform.updateData();
        uniform.setUniformBlock();
        list->renderQuads();
        DrAPGxType::setupDepthContl(0, 0, 7);
    } else {
        uniform.updateData();
        uniform.setUniformBlock();
        list->renderQuads();
    }
    grlib::CGLibCtlShader::setMemoryBarrierBit(0x14);
}

bool DrPixlDeferred::shadowTexRender(int mode) {
    if (m_drMan->m_shadowRenderOff) {
        return false;
    }
    DrLightMan* lightMan = m_drMan->m_lightMan;
    if (lightMan->m_shadowRate <= 0.0f || !lightMan->m_shadowOn) {
        return false;
    }
    DrPixlShadowMan* shadowMan = m_pixlMan->m_objTbl->m_shadowMan;
    DrMdlMan* mdlMan = shadowMan->m_drMan->m_mdlMan;
    for (int i = 0; i < shadowMan->m_objNum; i++) {
        if (shadowMan->m_objs[i]->dispChk() && shadowMan->m_objs[i]->m_active == 0) {
            mdlMan->shadowRender(shadowMan->m_objs[i]);
        }
    }
    DrAPGxType::setupStencilTest(0, 0, 7, 0, 0, 0, 2, 0, 0, 0);
    if (((m_pixlMan->m_shadowCacheMan->m_flags >> 3) & 1) && mode == 0) {
        shadowBuffCacheRender();
    } else if (!shadowBuffDefRender()) {
        m_shadowTarget->clearTexture(mm::Col4::white, static_cast<GrlClaerMask>(0xF));
    }
    m_shadowTarget->setColorInvalidate();
    return true;
}

DrPixlMan* DrPixlMan::get() { return s_pInstance; }

DrPixlMan::~DrPixlMan() { releaseColorBuffer(); }

void DrPixlMan::resetColorBuff(bool capture) {
    if (m_cateIdx == 0 && m_upscale != nullptr) {
        m_upscale->fn_710083F280(0);
    }
    calcColorBuffer(m_objTbl, m_drMan->m_curViewInfo->m_width, m_drMan->m_curViewInfo->m_height,
                    m_drMan->m_curViewInfo->m_renderWidth, m_drMan->m_curViewInfo->m_renderHeight);
    m_objTbl->m_postMan->resetColorBuff();
    m_objTbl->m_deferred->resetColorBuff();
    if (m_drMan->m_postParm[m_drMan->m_postParmIdx]->m_iblColorMode == 2) {
        return;
    }
    if (m_objTbl->m_flags & 4) {
        if (capture) {
            m_objTbl->m_flags |= 0x10;
            if (m_objTbl->m_capture == nullptr) {
                m_objTbl->m_capture = new (m_drMan->m_workHandle, nullptr, 0) DrPixlRenderTarget(m_drMan);
            }
        } else {
            m_objTbl->m_flags &= ~0x10;
            if (m_objTbl->m_capture != nullptr) {
                delete m_objTbl->m_capture;
                m_objTbl->m_capture = nullptr;
            }
        }
    }
    m_objTbl->m_flags |= 0x40;  // SW2 moved this bit from 0x20 (updateShadowDisplayList clears it)
    DrPixlRenderTarget* captureObj = m_objTbl->m_capture;
    if (captureObj != nullptr && (captureObj->m_width != m_drMan->m_curViewInfo->m_renderWidth ||
                                  captureObj->m_height != m_drMan->m_curViewInfo->m_renderHeight)) {
        captureObj->setTextureInfo(m_drMan->m_curViewInfo->m_renderWidth, m_drMan->m_curViewInfo->m_renderHeight,
                                static_cast<GrlSurfaceFormat>(DrAPCache::TEXTYPE_RGBA_8), false, 0);
    }
}

void DrPixlMan::setMainViewPort() {
    float width = m_drMan->m_curViewInfo->m_width;
    float height = m_drMan->m_curViewInfo->m_height;
    grlib::LibMainStateViewPort viewport;
    viewport.x = 0.0f;
    viewport.y = 0.0f;
    viewport.width = width;
    viewport.height = height;
    viewport.minDepth = 0.0f;
    viewport.maxDepth = 1.0f;
    grlib::CGLibState::setViewport(viewport);
}

void DrPixlMan::setMainRenderTarget() {
    if (m_objTbl->m_capture != nullptr) {
        grlib::CGLibState::beginRegisterRenderTarget();
        grlib::CGLibState::setRegisterRenderTarget(*m_objTbl->m_capture, (grlib::GrlMrtType)0);
        grlib::CGLibState::endRegisterRenderTarget();
    } else {
        grlib::CGLibState::setMainFrameBuffer();
    }
    float width = m_drMan->m_curViewInfo->m_renderWidth;
    float height = m_drMan->m_curViewInfo->m_renderHeight;
    grlib::LibMainStateViewPort viewport;
    viewport.x = 0.0f;
    viewport.y = 0.0f;
    viewport.width = width;
    viewport.height = height;
    viewport.minDepth = 0.0f;
    viewport.maxDepth = 1.0f;
    grlib::CGLibState::setViewport(viewport);
}

void DrPixlMan::resetRenderTarget() { m_renderTarget = 0; }

grlib::CGLibDepthTarget* DrPixlMan::getDepthObj() {
    return DrMan::get()->m_dblDepth ? m_objTbl->m_depth[DrMan::s_nDblIdx] : m_objTbl->m_depth[0];
}

grlib::CGLibTextureBuffer* DrPixlMan::getDammyWhiteTexObj() { return m_dammyWhiteObj->m_pTexture; }

grlib::CGLibRenderTarget* DrPixlMan::getResponsiveAAMask() { return m_objTbl->m_responsiveAAMask; }

void DrPixlMan::displayUpdate() { m_objTbl->m_deferred->displayUpdate(); }

void DrPixlMan::updateShadowDisplayList() {
    // SW2 moved this m_flags bit (resetColorBuff sets it) from 0x20 to 0x40
    if (m_objTbl->m_flags & 0x40) {
        m_objTbl->m_flags &= ~0x40;
    }
}

void DrPixlMan::afterUpdate(int mode) {
    m_objTbl->m_postMan->update();
    if (mode == 0) {
        if (m_upscale != nullptr) {
            m_upscale->fn_710083F450();
        }
        m_objTbl->m_postMan->setDownDepth();
    }
    if (m_drMan->m_mdlMan->m_pPassReq[4]) {
        m_objTbl->m_postMan->m_flags |= 0x200000;
    }
    DrPixlShadowMan* shadowMan = m_objTbl->m_shadowMan;
    if (shadowMan->m_dirShadow != nullptr) {
        shadowMan->m_dirShadow->calcLgtMat();
    }
    for (int i = 0; i < shadowMan->m_objNum; i++) {
        shadowMan->m_objs[i]->afterUpdate();
    }
}

void DrPixlMan::renderEnd(int) {
    if (m_objTbl->m_capture != nullptr) {
        m_objTbl->m_capture->setColorInvalidate();
    }
}

void DrPixlMan::selectZprepassRenderTarget() {
    m_renderTarget = 1;
    m_renderTargetSub = 0;
    grlib::CGLibState::beginRegisterRenderTarget();
    grlib::CGLibState::setRegisterDepthTarget(*getDepthObj()->m_pDepthBuffer);
    grlib::CGLibState::endRegisterRenderTarget();
}

void DrPixlMan::thicknessFirstBegin() {
    m_renderTarget = 13;
    grlib::CGLibState::beginRegisterRenderTarget();
    grlib::CGLibState::setRegisterRenderTarget(*m_objTbl->m_backFaceDepth, (grlib::GrlMrtType)0);
    grlib::CGLibState::setRegisterDepthTarget(*getDepthObj()->m_pDepthBuffer);
    grlib::CGLibState::endRegisterRenderTarget();
}

bool DrPixlMan::selectGBuffRenderTarget(unsigned int target) {
    if (m_renderTarget == 2 && m_renderTargetSub == (int)target) {
        return false;
    }
    m_renderTarget = 2;
    m_renderTargetSub = target;
    grlib::CGLibState::beginRegisterRenderTarget();
    // the pixel object entry of each target bit (name inferred)
    const int objIdx[11] = {0, 1, 2, 3, 4, 8, 5, 6, 7, 15, 18};
    int mrt = 0;
    for (int i = 0; i < 11; i++) {
        if ((1 << i) & target) {
            grlib::CGLibState::setRegisterRenderTarget(*getPixlObj(objIdx[i]), (grlib::GrlMrtType)mrt);
            mrt++;
        }
    }
    grlib::CGLibState::setRegisterDepthTarget(*getDepthObj()->m_pDepthBuffer);
    grlib::CGLibState::endRegisterRenderTarget();
    return true;
}

void DrPixlMan::selectLightRenderTarget() {
    if (m_renderTarget != 14) {
        m_renderTarget = 14;
        grlib::CGLibState::beginRegisterRenderTarget();
        grlib::CGLibState::setRegisterRenderTarget(*m_objTbl->m_obj[5][0], (grlib::GrlMrtType)0);
        grlib::CGLibState::setRegisterRenderTarget(*m_objTbl->m_obj[6][0], (grlib::GrlMrtType)1);
        grlib::CGLibState::setRegisterDepthTarget(*m_objTbl->m_lightDepth->m_pDepthBuffer);
        grlib::CGLibState::endRegisterRenderTarget();
        grlib::CGLibColorCtl::setMrtBlendControl((grlib::GrlMrtType)0, (GrlBlendFunc)2, (GrlBlendFunc)2, (GrlBlendCombine)1);
        grlib::CGLibColorCtl::setMrtBlendControl((grlib::GrlMrtType)1, (GrlBlendFunc)2, (GrlBlendFunc)2, (GrlBlendCombine)1);
    }
    setMainViewPort();
    DrAPGxType::setupDepthContl(1, 0, 2);
}

void DrPixlMan::selectSubtractLightRenderTarget() {
    if (m_renderTarget != 16) {
        m_renderTarget = 16;
        grlib::CGLibState::beginRegisterRenderTarget();
        grlib::CGLibState::setRegisterRenderTarget(*m_objTbl->m_gBuff[2][0], (grlib::GrlMrtType)0);
        grlib::CGLibState::setRegisterDepthTarget(*getDepthObj()->m_pDepthBuffer);
        grlib::CGLibState::endRegisterRenderTarget();
        grlib::CGLibColorCtl::setBlendControl((GrlBlendFunc)2, (GrlBlendFunc)2, (GrlBlendCombine)4, (GrlLogicType)3);
    }
    setMainViewPort();
    DrAPGxType::setupStencilTest(0, 0, 7, 1, 0, 8, 5, 0, 0, 0);
}

void DrPixlMan::skyRenderTarget() {
    if (m_renderTarget != 12) {
        m_renderTarget = 12;
        grlib::CGLibState::beginRegisterRenderTarget();
        grlib::CGLibState::setRegisterRenderTarget(*m_objTbl->m_obj[5][0], (grlib::GrlMrtType)0);
        grlib::CGLibState::setRegisterRenderTarget(*m_objTbl->m_gBuff[3][0], (grlib::GrlMrtType)1);
        grlib::CGLibState::setRegisterDepthTarget(*getDepthObj()->m_pDepthBuffer);
        grlib::CGLibState::endRegisterRenderTarget();
        grlib::CGLibColorCtl::setColorChannelMask((grlib::GrlMrtType)1, 1, 1, 0, 1);
        setMainViewPort();
    }
}

void DrPixlMan::selectGBuffRenderTarget() { selectGBuffRenderTarget(0xFF); }

void DrPixlMan::endGBuffRenderTarget() {
    m_objTbl->m_gBuff[0][0]->setColorInvalidate();
    m_objTbl->m_gBuff[1][0]->setColorInvalidate();
    m_objTbl->m_gBuff[2][0]->setColorInvalidate();
    m_objTbl->m_gBuff[3][0]->setColorInvalidate();
    m_objTbl->m_gBuff[4][0]->setColorInvalidate();
    m_objTbl->m_obj[8][0]->setColorInvalidate();
    m_objTbl->m_obj[5][0]->setColorInvalidate();
    m_objTbl->m_obj[6][0]->setColorInvalidate();
}

void DrPixlMan::setupGodRay() {
    if (m_drMan->m_postParm[m_drMan->m_postParmIdx]->m_godRay && (m_objTbl->m_postMan->m_flags & 0x10000)) {
        m_objTbl->m_obj[7][0]->clearTexture(mm::Col4(0.0f, 0.0f, 0.0f, 0.0f), (GrlClaerMask)0xF);
    }
}

void DrPixlMan::alphaRenderTarget() {
    if (selectGBuffRenderTarget(0x1C0)) {
        setMainViewPort();
    }
}

void DrPixlMan::skyGodRayRenderTarget() {
    if (selectGBuffRenderTarget(0x100)) {
        setMainViewPort();
    }
}

void DrPixlMan::renderDownBaseColor() {
    DrAPGxType::setupScreenQuads(false);
    grlib::CGLibRenderTarget* target = m_objTbl->m_obj[16][0];
    grlib::CGLibRenderTarget* src = m_objTbl->m_gBuff[0][0];
    target->setRenderTarget();
    DrAPCache* cache = m_drMan->m_apCache;
    DrShdDataList* list = m_drMan->m_shdMan->m_dataList;
    DrShdDataObj* obj = list->getPostShdObj(5);
    obj->setDeclarationIdx(obj->getDeclarationOfs("OUTPUT_NUM"), 1);
    list->bindQuadsTex();
    obj->setupShader(0u);
    grlib::CGLibUniformEtcUtility uniform(obj);
    uniform.setUseUniformBlock("U_POST");
    unsigned int location = obj->getCurrentShader().getTextureLocation("s0");
    unsigned int ofs = uniform.m_pDecShader->getCurrentShader().getUniformBlockValOfs(uniform.m_location, "gScal");
    float width = m_drMan->m_curViewInfo->m_width;
    float height = m_drMan->m_curViewInfo->m_height;
    float val[8];
    val[0] = (width - 1.0f) / width;
    val[1] = (height - 1.0f) / height;
    val[2] = 1.0f / (width + width);
    val[3] = 1.0f / (height + height);
    uniform.setF32SetVec4(ofs, val);
    cache->beginTexSampling(2, 1);
    cache->setTexture(*src->m_pTexture, location);
    uniform.updateData();
    uniform.setUniformBlock();
    list->renderQuads();
    target->setColorInvalidate();
    setMainViewPort();
    resetRenderTarget();
}

void DrPixlMan::refractionGBuffInvalidate() {
    m_objTbl->m_gBuff[0][0]->setColorInvalidate();
    m_objTbl->m_gBuff[1][0]->setColorInvalidate();
    m_objTbl->m_gBuff[2][0]->setColorInvalidate();
    m_objTbl->m_gBuff[3][0]->setColorInvalidate();
    m_objTbl->m_gBuff[4][0]->setColorInvalidate();
}

bool DrPixlMan::renderRefractionBegin() {
    m_drMan->m_apCache->begin();
    m_renderTarget = 5;
    grlib::CGLibState::beginRegisterRenderTarget();
    grlib::CGLibState::setRegisterDepthTarget(*getDepthObj()->m_pDepthBuffer);
    grlib::CGLibState::endRegisterRenderTarget();
    m_drMan->m_tileParm->begin((DrPixlTileParm::TileType)2);
    DrPixlPostMan* postMan = m_objTbl->m_postMan;
    if (!(postMan->m_flags & 0x200000)) {
        return false;
    }
    if (postMan->m_refractionQuery != nullptr) {
        postMan->m_refractionQuery->begin(postMan->m_pixlMan->m_occQuery);
    }
    return true;
}

// the deferred passes: the post manager's fast pass, the global IBL, the shadow texture, the temporal pass (then the
// TSSAO's after-temporal pass) and the deferred light pass
void DrPixlMan::fastDeferredRender() {
    if (m_drMan->m_postParm[m_drMan->m_postParmIdx]->m_dbgGBuff == true) {
        debugGBuffRender();
    }
    m_objTbl->m_postMan->renderDeferredFast();
    DrShdLgtMan* lgtMan = m_objTbl->m_deferred->m_drMan->m_shdMan->m_lgtMan;
    lgtMan->m_pGlobalIBL->render(lgtMan);
    m_objTbl->m_deferred->shadowTexRender(m_cateIdx);
    m_objTbl->m_postMan->renderDeferredTemporal();
    if (m_objTbl->m_postMan->m_tssao != nullptr) {
        m_objTbl->m_postMan->m_tssao->render_afterTemporal();
    }
    // the argument is dead in the callee (the original passes no value either)
    m_objTbl->m_deferred->fastDeferredRender(m_cateIdx);
}

void DrPixlMan::renderRefractionMap(bool useTarget, bool useHalfTarget) { m_objTbl->m_postMan->renderRefractionMap(useTarget, useHalfTarget); }

void DrPixlTileParm::begin(TileType type) {
    if (m_work[m_idx][0].m_on) {
        if (type != 0) {
            return;
        }
    } else if (!m_work[m_idx][type].m_on) {
        return;
    }
    grlib::CGLibGPUCache::setTiledCacheSize(m_work[m_idx][type].m_width, m_work[m_idx][type].m_height);
    grlib::CGLibGPUCache::setTiledCacheAction((GrlTiledCacheAction)1);
}

void DrPixlMan::renderRefractionEnd() {
    m_drMan->m_tileParm->end((DrPixlTileParm::TileType)2);
    if (m_objTbl->m_postMan->m_refractionQuery != nullptr) {
        m_objTbl->m_postMan->m_refractionQuery->end();
    }
}

void DrPixlTileParm::end(TileType type) {
    if (m_work[m_idx][0].m_on) {
        if (type != 0) {
            return;
        }
    } else if (!m_work[m_idx][type].m_on) {
        return;
    }
    grlib::CGLibGPUCache::setTiledCacheAction((GrlTiledCacheAction)3);
    grlib::CGLibGPUCache::setTiledCacheAction((GrlTiledCacheAction)2);
}

void DrPixlMan::renderSkyDome() {
    if (m_objTbl->m_postMan->m_skyDome != nullptr) {
        m_objTbl->m_postMan->m_skyDome->baseRender();
    }
}

void DrPixlMan::renderSkyGodRay() {
    if (m_objTbl->m_postMan->m_skyDome != nullptr) {
        m_objTbl->m_postMan->m_skyDome->godRayRender();
    }
}

bool DrPixlMan::isRefractionMap() { return m_objTbl->m_postMan->m_refraction != nullptr; }

grlib::CGLibRenderTarget* DrPixlMan::getBackFaceDepthTexture() { return m_objTbl->m_backFaceDepth; }

void DrPixlMan::thicknessFirstEnd() { m_objTbl->m_backFaceDepth->setColorInvalidate(); }

void DrPixlMan::endGlobalIBLIndexRenderTarget() { m_objTbl->m_backFaceDepth->setColorInvalidate(); }

void DrPixlMan::lastDeferredRender() { m_objTbl->m_deferred->lastDeferredRender(); }

void DrPixlMan::occRenderEnd() { DrAPGxType::endOccQuery(); }

void DrPixlMan::depCheckEnd() { grlib::CGLibColorCtl::setColorBufferOn(); }

void DrPixlMan::shadowDirBegin() {
    m_drMan->m_apCache->shadowBegin();
    DrAPGxType::beginShadow();
}

void DrPixlMan::setShadowDirRenderTarget(int index) {
    m_shadowCacheMan->m_workTbl[index].m_dirDepth.setRenderTarget();
}

void DrPixlMan::depCheckBegin(bool useDepth) {
    m_renderTarget = 0;
    if (useDepth) {
        grlib::CGLibState::beginRegisterRenderTarget();
        grlib::CGLibState::setRegisterDepthTarget(*getDepthObj()->m_pDepthBuffer);
        grlib::CGLibState::endRegisterRenderTarget();
    } else {
        m_objTbl->m_depthCheck->setRenderTarget();
    }
    grlib::CGLibPolygon::setCullingOff();
    grlib::CGLibColorCtl::setColorBufferOff();
    grlib::CGLibDepthCtl::setDepthControl(1, 0, (GrlCompare)3);
}

void DrPixlMan::occRenderBegin(bool useDepth) {
    m_renderTarget = 0;
    if (useDepth) {
        grlib::CGLibState::beginRegisterRenderTarget();
        grlib::CGLibState::setRegisterDepthTarget(*getDepthObj()->m_pDepthBuffer);
        grlib::CGLibState::endRegisterRenderTarget();
    } else {
        m_objTbl->m_depthCheck->setRenderTarget();
    }
    DrPixlOccQuery* occQuery = m_occQuery;
    DrAPGxType::beginOccQuery();
    occQuery->m_shdList->bindShdBoxVertex();
    occQuery->m_renderCount = 0;
    occQuery->m_shader->setupShader(0u);
    occQuery->m_uniformOfs = occQuery->m_shader->getCurrentShader().getUniformBlockOfs("U_POST");
}

void DrPixlMan::lastUpdate() {
    DrPixlOccQuery* occQuery = m_occQuery;
    DrResQueryObj* obj = occQuery->m_useHead;
    while (obj != nullptr) {
        bool done = obj->update();
        DrResQueryObj* next = obj->m_next;
        if (done) {
            occQuery->releaseObj(obj);
        }
        obj = next;
    }
}

void DrPixlMan::shadowDirEnd() {
    DrAPGxType::endShadow();
    m_renderTarget = 0;
    selectGBuffRenderTarget();
    setMainViewPort();
}

void DrPixlMan::fastRender() {
    DrPixlPostMan* postMan = m_objTbl->m_postMan;
    if (postMan->m_cubeMapMultiIBL) {
        postMan->m_cubeMapMultiIBL->render();
    }
    if (postMan->m_cubeMapIBL) {
        postMan->m_cubeMapIBL->render();
    }
    if (postMan->m_toonGrad) {
        postMan->m_toonGrad->render();
    }
    if (m_cateIdx == 0) {
        m_shadowCacheMan->shadowCacheRender();
        m_shadowCacheMan->fastRender();
    }
}

void DrPixlShadowCacheMan::fastRender() {
    if (m_flags & 0x28) {
        if ((m_flags & 0x8) && m_updateCount != 0 && !DrMan::get()->m_shadowRenderOff) {
            shadowmapRender(0);
            shadowmapRender(1);
            shadowmapRender(2);
        } else {
            m_workTbl[0].m_dirDepth.clearDepth(false);
            m_workTbl[1].m_dirDepth.clearDepth(false);
            m_workTbl[2].m_dirDepth.clearDepth(false);
            m_workTbl[3].m_dirDepth.clearDepth(false);
        }
        shadowmapRender(3);
        m_flags &= ~0x20;
    }
}

void DrPixlMan::lastRender() {
    m_objTbl->m_postMan->render();
    if (m_drMan->m_postParm[m_drMan->m_postParmIdx]->m_dbgShadow) {
        m_objTbl->m_shadowMan->shadowRender();
    } else if (m_drMan->m_postParm[m_drMan->m_postParmIdx]->m_dbgShadowCache) {
        m_shadowCacheMan->debugShadowCacheRender();
    }
    if (m_drMan->m_postParm[m_drMan->m_postParmIdx]->m_dbgDeferred) {
        m_objTbl->m_deferred->debugRender();
    }
    if (m_drMan->m_postParm[m_drMan->m_postParmIdx]->m_dbgReduction) {
        debugReductionRender();
    }
}

void DrPixlShadowMan::shadowRender() {
    int size = m_drMan->m_curViewInfo->m_captureWidth / 5;
    int y = 0;
    int x = 0;
    int count = 0;
    for (int i = 0; i < m_objNum; i++) {
        if (m_objs[i]->dispChk()) {
            m_pixlMan->debugRender(*m_objs[i]->m_depthTarget->m_pSubTexture, x, y, size, size, false, false, 1.0f,
                                   true);
            if (count > 2) {
                x = 0;
                y += size;
                count = 0;
            } else {
                x += size;
                count++;
            }
            for (DrPixlShadowObj* obj = m_objs[i]->m_next; obj != nullptr; obj = obj->m_next) {
                m_pixlMan->debugRender(*obj->m_depthTarget->m_pSubTexture, x, y, size, size, false, false, 1.0f, true);
                if (count > 2) {
                    x = 0;
                    y += size;
                    count = 0;
                } else {
                    x += size;
                    count++;
                }
            }
        }
    }
}

void DrPixlShadowCacheMan::debugShadowCacheRender() {
    DrMan* drMan = DrMan::get();
    int level = (int)(drMan->m_postParm[drMan->m_postParmIdx]->m_dbgShadowCacheLevel - 1.0f);
    if (level < 0) {
        level = 0;
    }
    if (level > 3) {
        level = 3;
    }
    int size = DrMan::get()->m_curViewInfo->m_width / 8;
    int x = 0;
    int y = 0;
    int col = 0;
    for (int i = 0; i < m_cacheNum; i++) {
        DrMan::get()->m_pixlMan->debugRender(*m_workTbl[level].m_cacheObj[i].m_depth.m_pSubTexture, x, y, size, size, false, false,
                                             1.0f, true);
        col++;
        if (col < m_cacheCols) {
            x += size;
        } else {
            x = 0;
            y += size;
            col = 0;
        }
    }
    m_pixlMan->debugRender(*m_workTbl[level].m_dirDepth.m_pSubTexture, x, y, size, size, false, false, 1.0f, true);
}

void DrPixlMan::gammaRender(bool depth) {
    DrShdDataList* list = m_drMan->m_shdMan->m_dataList;
    grlib::CGLibRenderTarget* downDepth = *(m_objTbl->m_postMan->m_downDepth + DrMan::s_nDblIdx);
    DrCalcViewWork* viewWork = m_drMan->m_calcMan->m_pViewWork;
    DrPixlPostParm* parm = m_drMan->m_postParm[m_drMan->m_postParmIdx];
    DrAPCache* cache = m_drMan->m_apCache;
    DrAPGxType::setupScreenQuads(false);
    DrShdDataObj* obj = list->getSelectShdObj(5);
    bool useDepth = downDepth != nullptr && depth;
    if (useDepth) {
        DrAPGxType::setupDepthContl(1, 1, 7);
        obj->setDeclarationIdx(obj->getDeclarationOfs("PIXL_TYPE"), 2);
    } else {
        obj->setDeclarationIdx(obj->getDeclarationOfs("PIXL_TYPE"), 1);
    }
    list->bindQuadsTex();
    obj->setupShader(0u);
    grlib::CGLibUniformEtcUtility uniform(obj);
    uniform.setUseUniformBlock("U_POST");
    float val[4];
    val[0] = m_objTbl->m_toneMapVal[0];
    val[1] = viewWork->m_proj.m[2][2];
    val[2] = viewWork->m_proj.m[3][2];
    val[3] = 0.0f;
    uniform.setF32SetVec4(0, val);
    float scale[4];
    if (parm->m_hdrFilter && depth) {
        scale[0] = 1.0f;
        scale[1] = 1.0f;
        scale[2] = 0.0f;
        scale[3] = 0.0f;
        cache->beginTexSampling(2, 1);
    } else {
        scale[0] = 1.0f;
        scale[1] = 1.0f;
        scale[2] = 0.0f;
        scale[3] = 0.0f;
        cache->beginTexSampling(2, 0);
    }
    unsigned int location = obj->getCurrentShader().getTextureLocation("s0");
    cache->setTexture(*m_objTbl->m_hdrBuff[0]->m_pTexture, location);
    uniform.setF32SetVec4(0x10, scale);
    if (useDepth) {
        unsigned int depLocation = obj->getCurrentShader().getTextureLocation("dep");
        float width = downDepth->m_width;
        float height = downDepth->m_height;
        val[0] = (width - 1.0f) / width;
        val[1] = (height - 1.0f) / height;
        val[2] = 1.0f / (width + width);
        val[3] = 1.0f / (height + height);
        uniform.setF32SetVec4(0x20, val);
        cache->beginTexSampling(2, 1);
        cache->setTexture(*downDepth->m_pTexture, depLocation);
        uniform.updateData();
        uniform.setUniformBlock();
        list->renderQuads();
        DrAPGxType::setupDepthContl(0, 0, 7);
    } else {
        uniform.updateData();
        uniform.setUniformBlock();
        list->renderQuads();
    }
    grlib::CGLibCtlShader::setMemoryBarrierBit(0x14);
}

void DrPixlMan::offScreenAlphaRender() {
    DrAPGxType::setupScreenQuads(false);
    m_objTbl->m_capture->setRenderTarget();
    DrAPGxType::setupStencilTest(0, 0, 7, 0, 0, 0, 7, 0, 0, 0);
    DrShdDataList* list = m_drMan->m_shdMan->m_dataList;
    DrShdDataObj* obj = list->getPostShdObj(19);
    list->bindQuadsTex();
    obj->setupShader(0u);
    unsigned int location0 = obj->getCurrentShader().getTextureLocation("s0");
    unsigned int location1 = obj->getCurrentShader().getTextureLocation("s1");
    grlib::CGLibUniformEtcUtility uniform(obj);
    uniform.setUseUniformBlock("U_POST");
    float val[4] = {m_objTbl->m_toneMapVal[0], 0.0f, 0.0f, 0.0f};
    uniform.setF32SetVec4(0, val);
    uniform.updateData();
    uniform.setUniformBlock();
    DrAPCache* cache = m_drMan->m_apCache;
    cache->beginTexSampling(2, 0);
    cache->setTexture(*m_objTbl->m_hdrBuff[0]->m_pTexture, location0);
    cache->setTexture(*m_objTbl->m_capture->m_pTexture, location1);
    list->renderQuads();
    grlib::CGLibCtlShader::setMemoryBarrierBit(0x14);
    DrAPGxType::setupAlphaChanel(false);
}

void DrPixlMan::captureMainFrameBuffer(grlib::CGLibTextureBuffer* tex, unsigned int width, unsigned int height) {
    if (static_cast<unsigned short>(tex->getWidth()) != width || static_cast<unsigned short>(tex->getHeight()) != height ||
        !tex->isInitialized()) {
        grlib::CGLibTexture::createTextureBuff(*tex, width, height, (GrlSurfaceFormat)0x25);
    }
    grlib::CGLibRenderTarget target;
    target.setTextureInfo(*tex);
    target.setRenderTarget();
    DrShdDataList* list = m_drMan->m_shdMan->m_dataList;
    DrShdDataObj* obj = list->getSelectShdObj(1);
    grlib::CGLibRenderTarget* mainTarget = grlib::CGLibState::getMainRenderTarget();
    obj->setDeclarationIdx(obj->getDeclarationOfs("PIXL_TYPE"), 1);
    obj->setDeclarationIdx(obj->getDeclarationOfs("MRT_NUM"), 1);
    list->bindQuadsTex();
    obj->setupShader(0u);
    grlib::CGLibUniformEtcUtility uniform(obj);
    uniform.setUseUniformBlock("U_POST");
    unsigned int ofs = uniform.m_pDecShader->getCurrentShader().getUniformBlockValOfs(uniform.m_location, "gScal");
    unsigned int location = obj->getCurrentShader().getTextureLocation("s0");
    float mainWidth = mainTarget->m_width;
    float mainHeight = mainTarget->m_height;
    DrAPCache* cache = m_drMan->m_apCache;
    float scale[4];
    scale[0] = (mainWidth - 1.0f) / mainWidth;
    scale[1] = (mainHeight - 1.0f) / mainHeight;
    scale[2] = 1.0f / (mainWidth + mainWidth);
    scale[3] = 1.0f / (mainHeight + mainHeight);
    cache->beginTexSampling(2, 1);
    cache->setTexture(*mainTarget->m_pTexture, location);
    uniform.setF32SetVec4(ofs, scale);
    uniform.updateData();
    uniform.setUniformBlock();
    list->renderQuads();
    grlib::CGLibState::setMainFrameBuffer();
}

void DrPixlMan::debugIlluminanceRender() {
    DrShdDataList* list = m_drMan->m_shdMan->m_dataList;
    DrPixlPostParm* parm = m_drMan->m_postParm[m_drMan->m_postParmIdx];
    DrAPCache* cache = m_drMan->m_apCache;
    DrAPGxType::setupScreenQuads(false);
    DrShdDataObj* obj = list->getDebugShdObj(14);
    list->bindQuadsTex();
    obj->setupShader(0u);
    grlib::CGLibUniformEtcUtility uniform(obj);
    uniform.setUseUniformBlock("U_POST");
    float val[4] = {1.0f / parm->m_illuminanceScale, 0.0f, 0.0f, 0.0f};
    uniform.setF32SetVec4(0, val);
    uniform.updateData();
    uniform.setUniformBlock();
    unsigned int location = obj->getCurrentShader().getTextureLocation("s0");
    cache->beginTexSampling(2, 0);
    cache->setTexture(*m_objTbl->m_hdrBuff[0]->m_pTexture, location);
    list->renderQuads();
}

void DrPixlMan::callShadowCacheVariance() { m_shadowCacheMan->m_flags |= 0x400; }

void DrPixlMan::pixelEndMode() { m_shadowCacheMan->m_flags |= 0x40; }

void DrPixlMan::setupShadowUnifrom(int index) {
    m_shadowUniform = &m_shadowCacheMan->m_uniforms.m_pArray[(unsigned int)index];
}

void DrPixlMan::callFgShadowCacheUpdate() {}

void DrPixlMan::lastCapRender() {
    if (m_objTbl->m_postMan->m_capture != nullptr) {
        m_objTbl->m_postMan->m_capture->render();
    }
}

void DrPixlMan::setMainSRGBRenderTarget() { grlib::CGLibState::setMainFrameBuffer(); }

void DrPixlMan::changeColorBuff() {
    m_objTbl->m_hdrBuff[0]->setColorInvalidate();
    m_objTbl->m_hdrBuff[0] = m_objTbl->m_hdrBuff[0] == m_objTbl->m_colorBuff ? m_objTbl->m_hdrBuff[1] : m_objTbl->m_colorBuff;
}

void DrPixlMan::changeHDRBuff(DrPixlRenderTarget* target) {
    if (m_objTbl->m_hdrBuff[0] == m_objTbl->m_hdrBuff[1]) {
        m_objTbl->m_hdrBuff[0] = target;
    }
    m_objTbl->m_hdrBuff[1] = target;
}

grlib::CGLibTextureBuffer* DrPixlMan::getDammyTexObj() { return m_dammyObj->m_pTexture; }

void DrPixlMan::setShadowObj(DrPixlShadowObj* obj) {
    m_shadowObj = obj;
    m_shadowUniform = &obj->m_uniform;
}

void DrPixlPostMan::setDownDepth() { m_flags |= 0x80000; }

grlib::CGLibRenderTarget* DrPixlPostMan::getDownDepth() { return m_downDepth[DrMan::s_nDblIdx]; }

grlib::CGLibRenderTarget* DrPixlPostMan::getOldDownDepth() { return m_downDepth[DrMan::s_nDblStockIdx]; }

bool DrPixlPostMan::isDepthDown() { return (m_flags >> 19) & 1; }

void DrPixlPostMan::renderDeferredFast() {
    bool tmaa = m_drMan->isTemporalUPSToGlobalIBL() || m_drMan->m_postParm[m_drMan->m_postParmIdx]->m_tmaa;
    if (m_downDepth[DrMan::s_nDblIdx] != nullptr) {
        renderDownDepth(true, tmaa, true);
    }
    if (m_unbranchToDepth != nullptr) {
        m_unbranchToDepth->render();
    }
    if (m_expStencil != nullptr) {
        m_expStencil->render();
    }
    if (m_tssao != nullptr) {
        m_tssao->render_beforeTemporal();
    }
    if (m_shadowRaytrace != nullptr) {
        m_shadowRaytrace->render_beforeTemporal();
    }
    if (m_ssr != nullptr) {
        m_ssr->render();
    }
}

void DrPixlPostMan::resetColorBuff() {
    if (m_tssao != nullptr) {
        m_tssao->resetColorBuff(false);
    }
    setupDepthBuff();
    if (m_bloom != nullptr) {
        m_bloom->resetColorBuff(false);
    }
    if (m_ssr != nullptr) {
        m_ssr->resetColorBuff();
    }
    if (m_tmaa != nullptr) {
        m_tmaa->resetColorBuff();
    }
    if (m_shadowRaytrace != nullptr) {
        m_shadowRaytrace->resetColorBuff();
    }
    if (m_drMan->m_postParm[m_drMan->m_postParmIdx]->m_iblColorMode == 2) {
        return;
    }
    if (m_depthOfField != nullptr) {
        m_depthOfField->resetColorBuff();
    }
    if (m_motionBlur != nullptr) {
        m_motionBlur->calcBludBuffColorBuff();
    }
    if (m_motionBlur2 != nullptr) {
        m_motionBlur2->resetColorBuff();
    }
    if (DrPixlPostObjFxAA* fxaa = m_fxaa) {
        DrMan* drMan = fxaa->m_drMan;
        fxaa->m_width = drMan->m_curViewInfo->m_width;
        fxaa->m_height = drMan->m_curViewInfo->m_height;
    }
    if (m_volume != nullptr) {
        m_volume->calcColorBuff();
    }
    if (m_rainDrop != nullptr) {
        m_rainDrop->resetColorBuff();
    }
}

DrPixlOccQuery::DrPixlOccQuery(DrMan* drMan, DrPixlMan* pixlMan)
    : m_drMan(drMan), m_pixlMan(pixlMan), m_renderCount(0), m_freeHead(nullptr), m_freeTail(nullptr),
      m_useHead(nullptr), m_useTail(nullptr), m_objs(nullptr), m_useCount(0), m_freeCount(0), m_capacity(0) {
    m_shdList = drMan->m_shdMan->m_dataList;
    m_shader = m_shdList->getSelectShdObj(4);
    m_occTypeOfs = m_shader->getDeclarationOfs("OCC_TYPE");
    m_buffer = static_cast<DrResQueryObj*>(mtl::MemManager::allocate(DrMan::getIns()->m_queryHandle,
                                                                     sizeof(DrResQueryObj) * 0x800, 0x40,
                                                                     "no name", 0));
    m_objs = m_buffer;
    m_capacity = 0x800;
    for (long i = 0; i < m_capacity; i++) {
        new (&m_objs[i]) DrResQueryObj();
    }
    DrResQueryObj* objs = m_objs;
    int num = m_capacity;
    m_useCount = 0;
    m_freeCount = num;
    m_freeHead = objs;
    m_freeTail = &objs[num - 1];
    for (int i = 0; i < num - 1; i++) {
        objs[i].m_next = &objs[i + 1];
        objs[i + 1].m_prev = &objs[i];
    }
}

DrResQueryObj* DrPixlOccQuery::createObj() {
    DrResQueryObj* obj = m_freeHead;
    if (obj == nullptr) {
        return nullptr;
    }
    DrResQueryObj* next = obj->m_next;
    if (next == nullptr) {
        m_freeHead = nullptr;
        m_freeTail = nullptr;
    } else {
        m_freeHead = next;
        next->m_prev = nullptr;
    }
    if (m_useTail != nullptr) {
        m_useTail->m_next = obj;
    }
    if (m_useHead == nullptr) {
        m_useHead = obj;
    }
    obj->m_prev = m_useTail;
    obj->m_next = nullptr;
    m_useTail = obj;
    m_freeCount--;
    m_useCount++;
    obj->m_user = nullptr;
    obj->m_userWork = nullptr;
    obj->m_flags = 0;
    return obj;
}

void DrPixlOccQuery::occRenderAABB(DrResQueryAcc* acc, const mm::Vec3& center, const mm::Vec3& extent) {
    // Switch 2: a frame that is not a render tick only keeps the query alive
    bool tick = DevGraph::fn_7100B86C10(false);
    DrResQueryObj* obj = acc->m_query;
    if (!tick) {
        if (obj != nullptr) {
            obj->m_flags |= 1;
        }
        return;
    }
    if (obj == nullptr) {
        obj = createObj();
        if (obj == nullptr) {
            return;
        }
        acc->m_query = obj;
        obj->m_user = acc;
    }
    obj->m_flags |= 1;
    if (m_renderCount != 1) {
        m_shader->setDeclarationIdx(m_occTypeOfs, 1);
        m_shader->setupShader(0u);
        m_renderCount = 1;
    }
    grlib::CGLibUniformEtcUtility uniform(m_shader);
    uniform.setUseUniformBlock(m_uniformOfs);
    float* buf = reinterpret_cast<float*>(uniform.getBuff());
    grlib::ShdMat44SetMat44(buf, m_drMan->m_calcMan->m_pViewWork->m_viewProj);
    grlib::ShdVec3SetVec3(buf + 16, extent);
    grlib::ShdVec3SetVec3(buf + 20, center);
    uniform.updateData();
    uniform.setUniformBlock();
    obj->begin();
    m_shdList->renderBox();
    obj->end();
}

void DrPixlOccQuery::occRenderPosAABB(DrResQueryAcc* acc, const mm::Mat44* mtx, const unsigned int* bits, int num) {
    if (m_renderCount != 2) {
        m_shader->setDeclarationIdx(m_occTypeOfs, 2);
        m_shader->setupShader(0u);
        m_renderCount = 2;
    }
    DrResQueryObj* obj = nullptr;
    for (int i = 0; i < num; i++) {
        if ((bits[i >> 5] & (1 << (i & 0x1f))) == 0) {
            continue;
        }
        if (obj == nullptr) {
            obj = acc->m_query;
            if (obj == nullptr) {
                obj = createObj();
                if (obj == nullptr) {
                    return;
                }
                acc->m_query = obj;
                obj->m_user = acc;
            }
        } else {
            DrResQueryObj* next = obj->m_userWork;
            if (next == nullptr) {
                next = createObj();
                if (next == nullptr) {
                    return;
                }
                obj->m_userWork = next;
            }
            obj = next;
        }
        obj->m_flags |= 1;
        grlib::CGLibUniformEtcUtility uniform(m_shader);
        uniform.setUseUniformBlock(m_uniformOfs);
        grlib::ShdMat44SetMat44(reinterpret_cast<float*>(uniform.getBuff()), mtx[i]);
        uniform.updateData();
        uniform.setUniformBlock();
        DrAPGxType::setupDepthContl(0, 0, 7);
        obj->begin();
        m_shdList->renderBox();
        obj->end();
        DrResQueryObj* next = obj->m_userWork;
        if (next == nullptr) {
            next = createObj();
            if (next == nullptr) {
                return;
            }
            obj->m_userWork = next;
        }
        obj = next;
        obj->m_flags |= 1;
        DrAPGxType::setupDepthContl(1, 0, 3);
        obj->begin();
        m_shdList->renderBox();
        obj->end();
    }
}

DrPixlPostMan::DrPixlPostMan(DrMan* drMan, DrPixlMan* pixlMan, int)
    : m_drMan(drMan), m_pixlMan(pixlMan), m_volumeWork(nullptr), m_toneMap(nullptr), m_bloom(nullptr),
      m_volume(nullptr), m_depthOfField(nullptr), m_fxaa(nullptr), m_cubeMapMultiIBL(nullptr), m_cubeMapIBL(nullptr),
      m_motionBlur(nullptr), m_motionBlur2(nullptr), m_histgram(nullptr), m_tmaa(nullptr), m_ssr(nullptr),
      m_tssao(nullptr), m_expStencil(nullptr), m_skyDome(nullptr), m_toonGrad(nullptr), m_rainDrop(nullptr),
      m_glassBr(nullptr), m_capture(nullptr), m_unbranchToDepth(nullptr), m_downDepth(), m_refraction(nullptr),
      m_refractionHalf(nullptr), m_quaterNormal(nullptr), m_depthBuff(nullptr), m_refractionQuery(nullptr), m_flags(0),
      m_waterFog(0.0f) {
    m_volumeWork = new (m_drMan->m_workHandle, nullptr, 0) VolumeWork(m_drMan, m_pixlMan, this);
    m_toneMap = new (m_drMan->m_workHandle, nullptr, 0) DrPixlPostObjToneMap(m_drMan, m_pixlMan, this);
    m_fxaa = new (m_drMan->m_workHandle, nullptr, 0) DrPixlPostObjFxAA(m_drMan, m_pixlMan, this);
    m_cubeMapMultiIBL = new (m_drMan->m_workHandle, nullptr, 0) DrPixlPostObjCubeMapMultiIBL(m_drMan, m_pixlMan, this);
    m_cubeMapIBL = new (m_drMan->m_workHandle, nullptr, 0) DrPixlPostObjCubeMapIBL(m_drMan, m_pixlMan, this);
    m_downDepth[0] = new (m_drMan->m_workHandle, nullptr, 0) DrPixlRenderTarget(m_drMan);
    m_downDepth[1] = new (m_drMan->m_workHandle, nullptr, 0) DrPixlRenderTarget(m_drMan);
    m_quaterNormal = new (m_drMan->m_workHandle, nullptr, 0) DrPixlRenderTarget(m_drMan);
    m_depthBuff = new (m_drMan->m_workHandle, nullptr, 0) DrPixlRenderTarget(m_drMan);
    m_bloom = new (m_drMan->m_workHandle, nullptr, 0) DrPixlPostObjBloom(m_drMan, m_pixlMan, this);
    m_volume = new (m_drMan->m_workHandle, nullptr, 0) DrPixlPostObjVolume(m_drMan, m_pixlMan, this);
    m_skyDome = new (m_drMan->m_workHandle, nullptr, 0) DrPixlSkyDome(m_drMan);
    m_rainDrop = new (m_drMan->m_workHandle, nullptr, 0) DrPixlPostObjRainDrop(m_drMan, m_pixlMan, this);
    m_toonGrad = new (m_drMan->m_workHandle, nullptr, 0) DrPixlToonGrad(m_drMan);
    m_tmaa = new (m_drMan->m_workHandle, nullptr, 0) DrPixlPostObjTMAA(m_drMan, pixlMan, this);
    m_ssr = new (m_drMan->m_workHandle, nullptr, 0) DrPixlPostObjSSR(m_drMan, pixlMan, this);
    m_tssao = new (m_drMan->m_workHandle, nullptr, 0) DrPixlPostObjTSSAO(m_drMan, pixlMan, this);
    m_expStencil = new (m_drMan->m_workHandle, nullptr, 0) DrPixlPostObjExpStencil(m_drMan);
    m_refractionQuery = new (m_drMan->m_workHandle, nullptr, 0) DrResUseQueryObj();
    m_histgram = new (m_drMan->m_workHandle, nullptr, 0) DrPixlPostObjHistgram(m_drMan, m_pixlMan, this);
    m_unbranchToDepth = new (m_drMan->m_workHandle, nullptr, 0) DrPixlPostObjUnbranchToDepth(m_drMan, m_pixlMan, this);
    m_shadowRaytrace = new (m_drMan->m_workHandle, nullptr, 0) DrPixlShadowRaytrace(m_drMan);
    setupDepthBuff();
    m_refractionHalf = new (m_drMan->m_workHandle, nullptr, 0) DrPixlRenderTarget(m_drMan);
}

DrPixlPostMan::~DrPixlPostMan() {
    if (m_refractionQuery != nullptr) {
        delete m_refractionQuery;
        m_refractionQuery = nullptr;
    }
    if (m_shadowRaytrace != nullptr) {
        delete m_shadowRaytrace;
        m_shadowRaytrace = nullptr;
    }
    if (m_expStencil != nullptr) {
        delete m_expStencil;
        m_expStencil = nullptr;
    }
    if (m_downDepth[0] != nullptr) {
        delete m_downDepth[0];
        m_downDepth[0] = nullptr;
    }
    if (m_downDepth[1] != nullptr) {
        delete m_downDepth[1];
        m_downDepth[1] = nullptr;
    }
    if (m_quaterNormal != nullptr) {
        delete m_quaterNormal;
        m_quaterNormal = nullptr;
    }
    if (m_refraction != nullptr) {
        delete m_refraction;
        m_refraction = nullptr;
    }
    if (m_refractionHalf != nullptr) {
        delete m_refractionHalf;
        m_refractionHalf = nullptr;
    }
    if (m_depthBuff != nullptr) {
        delete m_depthBuff;
        m_depthBuff = nullptr;
    }
    if (m_toonGrad != nullptr) {
        delete m_toonGrad;
        m_toonGrad = nullptr;
    }
    if (m_skyDome != nullptr) {
        delete m_skyDome;
        m_skyDome = nullptr;
    }
    if (m_rainDrop != nullptr) {
        delete m_rainDrop;
        m_rainDrop = nullptr;
    }
    if (m_fxaa != nullptr) {
        delete m_fxaa;
        m_fxaa = nullptr;
    }
    if (m_volumeWork != nullptr) {
        delete m_volumeWork;
        m_volumeWork = nullptr;
    }
    if (m_toneMap != nullptr) {
        delete m_toneMap;
        m_toneMap = nullptr;
    }
    if (m_bloom != nullptr) {
        delete m_bloom;
        m_bloom = nullptr;
    }
    if (m_volume != nullptr) {
        delete m_volume;
        m_volume = nullptr;
    }
    if (m_depthOfField != nullptr) {
        delete m_depthOfField;
        m_depthOfField = nullptr;
    }
    if (m_motionBlur != nullptr) {
        delete m_motionBlur;
        m_motionBlur = nullptr;
    }
    if (m_motionBlur2 != nullptr) {
        delete m_motionBlur2;
        m_motionBlur2 = nullptr;
    }
    if (m_cubeMapMultiIBL != nullptr) {
        delete m_cubeMapMultiIBL;
        m_cubeMapMultiIBL = nullptr;
    }
    if (m_cubeMapIBL != nullptr) {
        delete m_cubeMapIBL;
        m_cubeMapIBL = nullptr;
    }
    if (m_histgram != nullptr) {
        delete m_histgram;
        m_histgram = nullptr;
    }
    if (m_tmaa != nullptr) {
        delete m_tmaa;
        m_tmaa = nullptr;
    }
    if (m_ssr != nullptr) {
        delete m_ssr;
        m_ssr = nullptr;
    }
    if (m_tssao != nullptr) {
        delete m_tssao;
        m_tssao = nullptr;
    }
    if (m_glassBr != nullptr) {
        delete m_glassBr;
        m_glassBr = nullptr;
    }
    if (m_capture != nullptr) {
        delete m_capture;
        m_capture = nullptr;
    }
    if (m_unbranchToDepth != nullptr) {
        delete m_unbranchToDepth;
        m_unbranchToDepth = nullptr;
    }
}


void DrPixlPostMan::setBlur(bool on) {
    if (on) {
        m_flags |= 0x80040;
        if (m_motionBlur2 == nullptr) {
            m_motionBlur2 = new (m_drMan->m_workHandle, nullptr, 0) DrPixlPostObjMotionBlur2(m_drMan, m_pixlMan, this);
        }
    } else if (m_flags & 0x40) {
        if (m_motionBlur != nullptr) {
            delete m_motionBlur;
            m_motionBlur = nullptr;
        }
        if (m_motionBlur2 != nullptr) {
            delete m_motionBlur2;
            m_motionBlur2 = nullptr;
        }
        m_flags &= ~0x40;
    }
}

void DrPixlPostMan::setDepthField(bool on) {
    if (on) {
        m_flags |= 0x80020;
        if (m_depthOfField == nullptr) {
            m_depthOfField = new (m_drMan->m_workHandle, nullptr, 0) DrPixlPostObjDepthofField(m_drMan, m_pixlMan, this);
        }
    } else if (m_flags & 0x20) {
        m_flags &= ~0x20;
        if (m_depthOfField != nullptr) {
            delete m_depthOfField;
            m_depthOfField = nullptr;
        }
    }
}

void DrPixlPostObjDepthofField::update() {
    DrPixlPostParm* parm = m_drMan->m_postParm[m_drMan->m_postParmIdx];
    int lv = parm->m_dofPixlLv;
    if (m_pixlLv != lv) {
        m_pixlLv = lv;
        if (lv == 0) {
            m_pixlScale = 1.0f;
        } else if (lv == 1) {
            m_pixlScale = 2.0f;
        } else {
            m_pixlScale = 4.0f;
        }
        resetColorBuff();
    }
    m_filterOn = false;
    parm = m_drMan->m_postParm[m_drMan->m_postParmIdx];
    if (parm->m_colTbl) {
        DrResFilterData* filterData = m_drMan->m_filterData;
        float rate = filterData->m_filter[filterData->m_curFilter].m_rate;
        m_filterOn = parm->m_colorFilterDof;
        if (rate == 1.0f) {
            int farNum = parm->m_colorFilterFarNum;
            if (farNum == parm->m_colorFilterNum &&
                filterData->m_filter[filterData->m_curFilter].m_farNum == farNum &&
                filterData->m_filter[filterData->m_curFilter].m_num == farNum) {
                m_filterOn = false;
            }
        }
    }
}

void DrPixlPostMan::setVolumePos(const mm::Vec3& pos) {
    if (m_volume != nullptr) {
        m_volume->m_pos = pos;
    }
}

DrPixlMemMan::DrPixlMemMan() { setupMemBuff(); }

DrPixlMemMan::~DrPixlMemMan() {}

DrPixlPostObj::DrPixlPostObj(DrMan* drMan, DrPixlMan* pixlMan, DrPixlPostMan* postMan)
    : m_drMan(drMan), m_pixlMan(pixlMan), m_postMan(postMan) {}

void DrPixlSkyDome::godRayRender() {
    DrFogMan* fog = m_drMan->m_fogMan;
    if (!fog->isFogOn()) {
        return;
    }
    if (fog->m_godRayColor.r <= 0.0f && fog->m_godRayColor.g <= 0.0f && fog->m_godRayColor.b <= 0.0f) {
        return;
    }
    DrShdDataList* list = m_drMan->m_shdMan->m_dataList;
    DrShdDataObj* obj = list->getPostShdObj(0x14);
    DrCalcViewWork* viewWork = m_drMan->m_calcMan->m_pViewWork;
    DrAPGxType::setupStencilTest(1, 0, 2, 0, 0, 0, 2, 0, 0, 0);
    DrAPGxType::setupBlend(0);
    list->bindShdVertex();
    obj->setupShader(0u);
    grlib::CGLibUniformEtcUtility uniform(obj);
    uniform.setUseUniformBlock("U_POST");
    unsigned int projOfs = uniform.m_pDecShader->getCurrentShader().getUniformBlockValOfs(uniform.m_location, "proj");
    unsigned int parmOfs = uniform.m_pDecShader->getCurrentShader().getUniformBlockValOfs(uniform.m_location, "gParm[0]");
    uniform.setMat44SetMat44(projOfs, viewWork->m_godRayProj);
    DrLightMan* light = m_drMan->m_lightMan;
    float parm[8] = {light->m_godRayColor.r, light->m_godRayColor.g, light->m_godRayColor.b, fog->m_parmB[3],
                     fog->m_godRayColor.r * m_visible, m_visible * fog->m_godRayColor.g,
                     fog->m_godRayColor.b * m_visible, 1.0f};
    uniform.setF32SetF32Array(parmOfs, parm, 8);
    m_query->begin(m_drMan->m_pixlMan->m_occQuery);
    uniform.updateData();
    uniform.setUniformBlock();
    list->renderQuads();
    m_query->end();
}

float DrPixlPostObj::gaussianDistribution(float x, float y, float rho) {
    float g = 1.0f / sqrtf(2.0f * 3.14159265f * rho * rho);
    return g * expf((x * x + y * y) / (-2.0f * rho * rho));
}

// binds target's texture at location with point (or, with filter, linear) sampling and sets the vec4 at ofs to a
// unit scale and zero offset; the shader is not used
void DrPixlPostObj::setUVScale_UB(grlib::CGLibUniformEtcUtility& uniform, DrShdDataObj*, const DrPixlRenderTarget* target,
                                  bool filter, unsigned int location, unsigned int ofs) {
    DrAPCache* cache = m_drMan->m_apCache;
    if (filter) {
        cache->beginTexSampling(2, 1);
    } else {
        cache->beginTexSampling(2, 0);
    }
    mm::Vec4 scale(1.0f, 1.0f, 0.0f, 0.0f);
    cache->setTexture(*target->m_pTexture, location);
    uniform.setF32SetVec4(ofs, &scale.x);
}

void DrPixlPostObj::setScaleShader(DrPixlRenderTarget* target) {
    DrShdDataList* list = m_drMan->m_shdMan->m_dataList;
    DrShdDataObj* obj = list->getSelectShdObj(1);
    obj->setDeclarationIdx(obj->getDeclarationOfs("PIXL_TYPE"), 1);
    obj->setDeclarationIdx(obj->getDeclarationOfs("MRT_NUM"), 1);
    list->bindQuadsTex();
    obj->setupShader(0u);
    grlib::CGLibUniformEtcUtility uniform(obj);
    uniform.setUseUniformBlock("U_POST");
    unsigned int sclOfs = uniform.m_pDecShader->getCurrentShader().getUniformBlockValOfs(uniform.m_location, "gScal");
    float width = (float)target->m_width;
    float height = (float)target->m_height;
    float val[4];
    val[0] = (width - 1.0f) / width;
    val[1] = (height - 1.0f) / height;
    val[2] = 1.0f / (width + width);
    val[3] = 1.0f / (height + height);
    grlib::ShdF32SetVec4(reinterpret_cast<float*>(uniform.getBuff() + sclOfs), val);
    uniform.updateData();
    uniform.setUniformBlock();
    unsigned int location = obj->getCurrentShader().getTextureLocation("s0");
    DrAPCache* cache = m_drMan->m_apCache;
    cache->beginTexSampling(2, 1);
    cache->setTexture(*target->m_pTexture, location);
    list->renderQuads();
}

DrPixlPostMan::VolumeWork::VolumeWork(DrMan* drMan, DrPixlMan* pixlMan, DrPixlPostMan* postMan)
    : m_drMan(drMan), m_pixlMan(pixlMan), m_postMan(postMan), m_flag(false), m_volumeSize(16.0f) {
    m_volume[0] = new (m_drMan->m_workHandle, nullptr, 0) DrPixlRenderVolume(m_drMan);
    m_volume[0]->setTextureInfo(m_volumeSize, m_volumeSize, m_volumeSize, static_cast<GrlSurfaceFormat>(0x25),
                                  false, 0);
    m_volume[1] = new (m_drMan->m_workHandle, nullptr, 0) DrPixlRenderVolume(m_drMan);
    m_volume[1]->setTextureInfo(m_volumeSize, m_volumeSize, m_volumeSize, static_cast<GrlSurfaceFormat>(0x25),
                                  false, 0);
}

DrPixlPostMan::VolumeWork::~VolumeWork() {
    for (int i = 0; i < 2; i++) {
        if (m_volume[i] != nullptr) {
            delete m_volume[i];
            m_volume[i] = nullptr;
        }
    }
}

void DrPixlPostObj::calc1PixlOfs(float& width, float& height) {
    int w = (int)width;
    int h = (int)height;
    w += w & 1;
    h += h & 1;
    width = (float)w;
    height = (float)h;
}

// every pass off at 64x64 (by TileType, then the two settings), then the passes that tile; the redundant 64s
// are the original's (their stores' order shows them)
DrPixlTileParm::DrPixlTileParm() {
    m_idx = 0;
    for (int type = 0; type < 9; type++) {
        for (int i = 0; i < 2; i++) {
            m_work[i][type].m_on = false;
            m_work[i][type].m_width = 64;
            m_work[i][type].m_height = 64;
        }
    }
    m_work[0][1].m_on = true;
    m_work[0][1].m_width = 128;
    m_work[0][1].m_height = 128;
    m_work[0][2].m_on = true;
    m_work[0][2].m_width = 64;
    m_work[0][2].m_height = 64;
    m_work[0][3].m_on = true;
    m_work[0][4].m_on = true;
    m_work[1][4].m_on = true;
    m_work[0][5].m_on = true;
    m_work[0][5].m_width = 64;
    m_work[0][5].m_height = 64;
    m_work[1][5].m_on = true;
    m_work[1][5].m_width = 32;
    m_work[1][5].m_height = 32;
    m_work[0][6].m_on = true;
    m_work[0][6].m_width = 64;
    m_work[0][6].m_height = 64;
    m_work[0][7].m_on = true;
    m_work[0][7].m_width = 64;
    m_work[0][7].m_height = 64;
}

DrPixlTileParm::~DrPixlTileParm() {}

GrlDepthFormat DrPixlFormat::s_ShadowFormat = static_cast<GrlDepthFormat>(0x32);

float DrPixlPostObjBloom::BLOOMTEX_SCALE = 0.25f;

void DrPixlPostObjBloom::resetColorBuff(bool all) {
    DrPixlPostParm* parm = m_drMan->m_postParm[m_drMan->m_postParmIdx];
    float width;
    float height;
    if (parm->m_reduction) {
        DrMan* drMan = DrMan::getIns();
        float scale = parm->m_bloomReductionScale[0];
        if (drMan->m_qualityMode == 0) {
            width = scale * parm->m_bloomAspect[0];
            height = parm->m_bloomReductionScale[1] * parm->m_bloomAspect[1];
            DrMan::ViewInfo* view = m_drMan->m_curViewInfo;
            float screen = (scale * (float)view->m_captureWidth) / (scale * (float)view->m_captureHeight);
            float target = (parm->m_bloomAspect[0] / parm->m_bloomAspect[1]) * screen;
            if (screen < target) {
                height *= target / screen;
            } else {
                width *= screen / target;
            }
        } else {
            width = scale;
            height = parm->m_bloomReductionScale[1];
        }
    } else {
        width = 1.0f;
        height = 1.0f;
    }
    DrMan::ViewInfo* view = m_drMan->m_curViewInfo;
    createBloomTexture(width * ((float)view->m_captureWidth * BLOOMTEX_SCALE),
                       height * (BLOOMTEX_SCALE * (float)view->m_captureHeight), all);
}

void DrPixlPostObjDepthofField::resetColorBuff() {
    DrMan::ViewInfo* view = m_drMan->m_curViewInfo;
    float scale;
    switch (m_pixlLv) {
    case 2:
        scale = 1.0f;
        break;
    default:
        scale = 0.5f;
        break;
    }
    float w = (float)view->m_width;
    float h = (float)view->m_height;
    w *= scale;
    int width = (int)w;
    h = scale * h;
    int height = (int)h;
    width += width & 1;
    height += height & 1;
    w = width;
    h = height;
    DrPixlMemMan* mem = DrPixlMemMan::get();
    m_buffReset = true;
    m_calcBuff[1]->setTextureInfo(w, h, DrPixlFormat::s_DofCalcFormat, true,
                                  (mem->m_viewMem + DrMan::getIns()->m_postParmIdx)->m_dofCalcExtOfs[0]);
    m_calcBuff[2]->setTextureInfo(w, h, DrPixlFormat::s_DofCalcFormat, true,
                                  (mem->m_viewMem + DrMan::getIns()->m_postParmIdx)->m_dofCalcExtOfs[1]);
    m_calcBuff[0]->setTextureInfo(w, h, DrPixlFormat::s_DofCalcFormat, true,
                                  (mem->m_viewMem + DrMan::getIns()->m_postParmIdx)->m_dofCalcOfs[0]);
    m_calcBuff[3]->setTextureInfo(w, h, DrPixlFormat::s_DofCalcFormat, true,
                                  (mem->m_viewMem + DrMan::getIns()->m_postParmIdx)->m_dofCalcOfs[1]);
    m_calcBuff[4]->setTextureInfo(w, h, DrPixlFormat::s_DofCalcFormat, true,
                                  (mem->m_viewMem + DrMan::getIns()->m_postParmIdx)->m_dofCalcOfs[2]);
    m_lastBuff->setTextureInfo(w, h, DrPixlFormat::s_DofLastFormat, true,
                               (mem->m_viewMem + DrMan::getIns()->m_postParmIdx)->m_dofLastOfs);
    m_calcSampBuff->setTextureInfo(1.0f, 1.0f, DrPixlFormat::s_DofCalcSampFormat, true,
                                   (mem->m_viewMem + DrMan::getIns()->m_postParmIdx)->m_dofCalcSampOfs);
    m_autoBuff->setTextureInfo(4.0f, 4.0f, DrPixlFormat::s_DofAutoFormat, true,
                               (mem->m_viewMem + DrMan::getIns()->m_postParmIdx)->m_dofAutoOfs);
}

void DrPixlPostObjBloom::releaseColorBuff(bool all) {
    DrPixlPostParm* parm = m_drMan->m_postParm[m_drMan->m_postParmIdx];
    if (parm->m_iblColorMode == 3 || all) {
        m_dblBuff[0]->releaseTexture();
        m_dblBuff[1]->releaseTexture();
    } else {
        m_dblBuff[DrMan::s_nDblIdx]->releaseTexture();
    }
    if (parm->m_iblColorMode == 2 && !all) {
        return;
    }
    m_bloomBuff->releaseTexture();
    m_subBuff[0]->releaseTexture();
    for (int i = 0; i < 5; i++) {
        m_scaleBuff[i]->releaseTexture();
        m_scaleWorkBuff[i]->releaseTexture();
    }
    m_subBuff[1]->releaseTexture();
    m_subBuff[2]->releaseTexture();
}

void DrPixlPostObjHistgram::render() {
    DrAPCache* cache = m_drMan->m_apCache;
    grlib::CGLibColorCtl::setColorBufferOff();
    DrFogMan* fog = m_drMan->m_fogMan;
    bool fogDepth = fog->isFogOn() ? fog->m_enable : false;
    DrShdDataList* list = m_drMan->m_shdMan->m_dataList;
    DrShdDataObj* obj = list->getPostShdObj(0x27);
    unsigned int depthCheck = fogDepth ? 2 : 1;
    obj->setDeclarationIdx(obj->getDeclarationOfs("DEPTH_CHECK"), depthCheck);
    grlib::CGLibUniformEtcUtility uniform(obj);
    uniform.setUseUniformBlock("U_POST");
    list->bindQuadsTex();
    obj->setupShader(0u);
    unsigned int paramOfs = uniform.m_pDecShader->getCurrentShader().getUniformBlockValOfs(uniform.m_location, "gParam");
    mm::Vec4 param = mm::Vec4::zero;
    float lumMin = m_counter == 0 ? 0.0f : m_lumTbl[m_counter - 1];
    float lumMax = m_lumTbl[m_counter];
    param.x = lumMin;
    param.y = lumMax;
    param.z = m_drMan->m_lightMan->getSkyLuminance();
    uniform.setF32SetVec4(paramOfs, &param.x);
    unsigned int location = obj->getCurrentShader().getTextureLocation("s0");
    DrPixlRenderTarget* target = m_pixlMan->m_objTbl->m_postMan->m_toneMap->m_sclDown[0];
    cache->beginTexSampling(2, 1);
    cache->setTexture(*target->m_pTexture, location);
    if (!fogDepth) {
        unsigned int depthLocation = obj->getCurrentShader().getTextureLocation("depth");
        grlib::CGLibRenderTarget* depth = m_pixlMan->m_objTbl->m_postMan->getDownDepth();
        cache->beginTexSampling(2, 0);
        cache->setTexture(*depth->m_pTexture, depthLocation);
    }
    target->setRenderTarget();
    uniform.updateData();
    uniform.setUniformBlock();
    m_query->begin(m_pixlMan->m_occQuery);
    list->renderQuads();
    m_query->end();
    grlib::CGLibColorCtl::setColorBufferOn();
}

void DrPixlPostObjMotionBlur::render() {
    DrAPGxType::setupScreenQuads(false);
    calcBlurWork();
    if (!m_drMan->m_calcMan->m_pViewWork->m_velocityBlurOff) {
        DrPixlPostParm* parm = m_drMan->m_postParm[m_drMan->m_postParmIdx];
        if (parm->m_velocityBlur && parm->m_velocityBlurRate > 0.0f) {
            calcVelocityBlur();
        }
    }
    m_drMan->blurCallBackRender();
    m_blurVel[0]->setColorInvalidate();
    renderCalcBlur();
    lastRender();
}

void DrPixlPostObjBloom::calcRender() {
    DrPixlPostParm* parm = m_drMan->m_postParm[m_drMan->m_postParmIdx];
    int type = parm->m_bloomType;
    if (m_bloomType != type) {
        BLOOMTEX_SCALE = type == 1 ? 0.25f : 0.5f;
        releaseColorBuff(true);
        resetColorBuff(true);
        m_flags |= 1;
        m_bloomType = type;
    }
    DrAPGxType::setupScreenQuads(false);
    if (m_drMan->m_postParm[m_drMan->m_postParmIdx]->isBlm2PassExtract()) {
        calculateDownScaleImpl(DownScale_2PassFirst);
        grlib::CGLibCtlShader::setMemoryBarrierBit(2);
        calculateDownScaleImpl(DownScale_2PassSecond);
    } else {
        calculateDownScaleImpl(DownScale_Normal);
    }
    calculateGaussBlur();
}

void DrPixlPostObjVolume::volumeRender() {
    if (m_clearBuff == true) {
        m_volumeBuff[DrMan::s_nDblStockIdx]->clearTexture(mm::Col4(0.0f, 0.0f, 0.0f, 0.0f), (GrlClaerMask)0xF);
    }
    m_counter = 0;
    m_clearBuff = false;
    DrAPGxType::setupScreenQuads(false);
    grlib::CGLibCtlShader::setMemoryBarrierBit(0x12);
    if (m_drMan->m_postParm[m_drMan->m_postParmIdx]->m_tmaa || m_drMan->m_envColiSkip == true) {
        calculateSclDown_Temporal();
    } else {
        calculateSclDown_NonTemporal();
    }
    grlib::CGLibCtlShader::setMemoryBarrierBit(0x12);
    calculateVolume();
}

void DrPixlPostObjBloom::calcCollectRender(bool withVolume) {
    DrAPGxType::setupBlend(0);
    m_bloomBuff->setRenderTarget();
    DrPixlPostParm* parm = m_drMan->m_postParm[m_drMan->m_postParmIdx];
    DrShdDataList* list = m_drMan->m_shdMan->m_dataList;
    DrShdDataObj* obj = list->getPostShdObj(9);
    unsigned int volumeIdx = withVolume ? 1 : 2;
    obj->setDeclarationIdx(obj->getDeclarationOfs("DECL_WITH_VOLUME"), volumeIdx);
    unsigned int lumaIdx = parm->m_bloomType == 1 ? 1 : 2;
    obj->setDeclarationIdx(obj->getDeclarationOfs("USE_LUMA4"), lumaIdx);
    bool secondPass = parm->m_bloomBuffSel;
    list->bindQuadsTex();
    obj->setupShader(0u);
    grlib::CGLibUniformEtcUtility uniform(obj);
    uniform.setUseUniformBlock("U_POST");
    setShaderBloom(obj, uniform);
    DrAPCache* cache = m_drMan->m_apCache;
    unsigned int volumeLoc = obj->getCurrentShader().getTextureLocation("vl");
    cache->setTexture(*m_postMan->m_volume->m_volumeBuff[2]->m_pTexture, volumeLoc);
    unsigned int ofs = uniform.m_pDecShader->getCurrentShader().getUniformBlockValOfs(uniform.m_location, "gScal");
    float width = m_bloomBuff->m_width;
    float height = m_bloomBuff->m_height;
    float vec[4];
    vec[0] = (width - 1.0f) / width;
    vec[1] = (height - 1.0f) / height;
    vec[2] = 1.0f / (width + width);
    vec[3] = 1.0f / (height + height);
    uniform.setF32SetVec4(ofs, vec);
    ofs = uniform.m_pDecShader->getCurrentShader().getUniformBlockValOfs(uniform.m_location, "gParm");
    vec[0] = m_pixlMan->m_objTbl->m_toneMapVal[0];
    vec[1] = vec[2] = vec[3] = 0.0f;
    uniform.setF32SetVec4(ofs, vec);
    uniform.updateData();
    uniform.setUniformBlock();
    list->renderQuads();
    m_bloomBuff->setColorInvalidate();
    grlib::CGLibCtlShader::setMemoryBarrierBit(0x14);
    if (secondPass) {
        m_subBuff[0]->setRenderTarget();
        DrShdDataObj* obj2 = list->getPostShdObj(0x43);
        list->bindQuadsTex();
        obj2->setupShader(0u);
        grlib::CGLibUniformEtcUtility uniform2(obj2);
        uniform2.setUseUniformBlock("U_POST");
        unsigned int location = obj2->getCurrentShader().getTextureLocation("b");
        cache->beginTexSampling(2, 1);
        cache->setTexture(*m_bloomBuff->m_pTexture, location);
        ofs = uniform2.m_pDecShader->getCurrentShader().getUniformBlockValOfs(uniform2.m_location, "gScal");
        float width2 = m_subBuff[0]->m_width;
        float height2 = m_subBuff[0]->m_height;
        vec[0] = (width2 - 1.0f) / width2;
        vec[1] = (height2 - 1.0f) / height2;
        vec[2] = 1.0f / (width2 + width2);
        vec[3] = 1.0f / (height2 + height2);
        uniform2.setF32SetVec4(ofs, vec);
        ofs = uniform2.m_pDecShader->getCurrentShader().getUniformBlockValOfs(uniform2.m_location, "gParm");
        vec[0] = 0.0f;
        vec[1] = 0.0f;
        vec[2] = 1.0f / width2;
        vec[3] = 1.0f / height2;
        uniform2.setF32SetVec4(ofs, vec);
        uniform2.updateData();
        uniform2.setUniformBlock();
        list->renderQuads();
        grlib::CGLibCtlShader::setMemoryBarrierBit(0x14);
    }
}

grlib::CGLibTextureBuffer* DrPixlPostMan::getToonGradTex() const {
    return m_toonGrad != nullptr ? &m_toonGrad->getGradTex() : nullptr;
}

grlib::CGLibTextureBuffer* DrPixlPostMan::getToonDarkGradTex() const {
    return m_toonGrad != nullptr ? &m_toonGrad->getDarkGradTex() : nullptr;
}

DrPixlPostObjBloom::DrPixlPostObjBloom(DrMan* drMan, DrPixlMan* pixlMan, DrPixlPostMan* postMan)
    : DrPixlPostObj(drMan, pixlMan, postMan), m_subBuff(), m_scaleBuff() {
    m_perFrame = 0;
    m_flags = 0;
    m_bloomBuff = nullptr;
    m_bloomBuff = new (m_drMan->m_workHandle, nullptr, 0) DrPixlRenderTarget(m_drMan);
    m_dblBuff[0] = new (m_drMan->m_workHandle, nullptr, 0) DrPixlRenderTarget(m_drMan);
    m_dblBuff[1] = new (m_drMan->m_workHandle, nullptr, 0) DrPixlRenderTarget(m_drMan);
    m_subBuff[0] = new (m_drMan->m_workHandle, nullptr, 0) DrPixlRenderTarget(m_drMan);
    m_subBuff[1] = new (m_drMan->m_workHandle, nullptr, 0) DrPixlRenderTarget(m_drMan);
    m_subBuff[2] = new (m_drMan->m_workHandle, nullptr, 0) DrPixlRenderTarget(m_drMan);
    for (int i = 0; i < 5; i++) {
        m_scaleBuff[i] = new (m_drMan->m_workHandle, nullptr, 0) DrPixlRenderTarget(m_drMan);
        m_scaleWorkBuff[i] = new (m_drMan->m_workHandle, nullptr, 0) DrPixlRenderTarget(m_drMan);
    }
    m_reserved0 = 2;
    m_reserved1 = false;
    m_flags |= 1;
    m_bloomType = 0;
}

DrPixlPostObjBloom::~DrPixlPostObjBloom() { releaseBloomTexture(); }

void DrPixlPostObjBloom::releaseBloomTexture() {
    if (m_bloomBuff) {
        delete m_bloomBuff;
        m_bloomBuff = nullptr;
    }
    for (int i = 0; i < 3; i++) {
        if (m_subBuff[i]) {
            delete m_subBuff[i];
            m_subBuff[i] = nullptr;
        }
    }
    for (int i = 0; i < 5; i++) {
        if (m_scaleBuff[i]) {
            delete m_scaleBuff[i];
            m_scaleBuff[i] = nullptr;
        }
        if (m_scaleWorkBuff[i]) {
            delete m_scaleWorkBuff[i];
            m_scaleWorkBuff[i] = nullptr;
        }
    }
    for (int i = 0; i < 2; i++) {
        if (m_dblBuff[i]) {
            delete m_dblBuff[i];
            m_dblBuff[i] = nullptr;
        }
    }
}

void DrPixlPostObjBloom::calculateGaussBlur() {
    DrPixlPostParm* parm = m_drMan->m_postParm[m_drMan->m_postParmIdx];
    calculateGaussBlurImplPS();
    if (parm->m_lensFlare) {
        calculateFlareBuff();
        calculateLensFlare();
        DrAPGxType::setupBlend(2);
        m_scaleBuff[2]->setRenderTarget();
        setScaleShader(m_subBuff[2]);
        m_scaleBuff[2]->setColorInvalidate();
        DrAPGxType::setupBlend(0);
        grlib::CGLibCtlShader::setMemoryBarrierBit(0x14);
    }
}

void DrPixlPostObjBloom::calculateFlareBuff() {
    m_subBuff[1]->setRenderTarget();
    DrShdDataList* list = m_drMan->m_shdMan->m_dataList;
    DrShdDataObj* obj = list->getPostShdObj(8);
    list->bindQuadsTex();
    obj->setupShader(0u);
    grlib::CGLibUniformEtcUtility uniform(obj);
    uniform.setUseUniformBlock("U_POST");
    DrAPCache* cache = m_drMan->m_apCache;
    unsigned int location = obj->getCurrentShader().getTextureLocation("s0");
    unsigned int scaleOfs = uniform.m_pDecShader->getCurrentShader().getUniformBlockValOfs(uniform.m_location, "gScal");
    unsigned int ratioOfs = uniform.m_pDecShader->getCurrentShader().getUniformBlockValOfs(uniform.m_location, "ratio");
    float width = m_bloomBuff->m_width;
    float height = m_bloomBuff->m_height;
    float vec[16];
    vec[0] = (width - 1.0f) / width;
    vec[1] = (height - 1.0f) / height;
    vec[2] = 1.0f / (width + width);
    vec[3] = 1.0f / (height + height);
    uniform.setF32SetVec4(scaleOfs, vec);
    // a reference: Switch 2 reloads the parameter pointer after the store to vec[0]
    DrPixlPostParm*& parm = m_drMan->m_postParm[m_drMan->m_postParmIdx];
    vec[0] = parm->m_flareRatio[0];
    vec[1] = parm->m_flareRatio[1] * 0.33333334f;
    uniform.setF32SetVec4(ratioOfs, vec);
    cache->beginTexSampling(2, 1);
    cache->setTexture(*m_scaleBuff[2]->m_pTexture, location);
    uniform.updateData();
    uniform.setUniformBlock();
    list->renderQuads();
    m_subBuff[1]->setColorInvalidate();
    grlib::CGLibCtlShader::setMemoryBarrierBit(0x14);
}

void DrPixlPostObjBloom::calculateLensFlare() {
    m_subBuff[2]->setRenderTarget();
    DrShdDataList* list = m_drMan->m_shdMan->m_dataList;
    DrShdDataObj* obj = list->getPostShdObj(7);
    list->bindQuadsTex();
    obj->setupShader(0u);
    grlib::CGLibUniformEtcUtility uniform(obj);
    uniform.setUseUniformBlock("U_CMN");
    DrAPCache* cache = m_drMan->m_apCache;
    unsigned int location = obj->getCurrentShader().getTextureLocation("s0");
    unsigned int scaleOfs = uniform.m_pDecShader->getCurrentShader().getUniformBlockValOfs(uniform.m_location, "gScal");
    unsigned int ratioOfs = uniform.m_pDecShader->getCurrentShader().getUniformBlockValOfs(uniform.m_location, "ratio");
    cache->beginBorderBlack();
    cache->setTexture(*m_subBuff[1]->m_pTexture, location);
    DrPixlPostParm* parm = m_drMan->m_postParm[m_drMan->m_postParmIdx];
    float width = m_subBuff[1]->m_width;
    float height = m_subBuff[1]->m_height;
    float scaleX = (width - 1.0f) / width;
    float scaleY = (height - 1.0f) / height;
    float vec[4];
    vec[0] = scaleX;
    vec[1] = scaleY;
    vec[2] = 1.0f / (width + width);
    vec[3] = 1.0f / (height + height);
    uniform.setF32SetVec4(scaleOfs, vec);
    vec[0] = parm->m_lensFlareRatio[0];
    vec[1] = parm->m_lensFlareRatio[1];
    vec[2] = parm->m_lensFlareRatio[2] * 0.1f;
    vec[3] = parm->m_lensFlareRatio[3];
    uniform.setF32SetVec4(ratioOfs, vec);
    grlib::CGLibUniformEtcUtility loop(obj);
    loop.setUseUniformBlock("U_LOOP");
    unsigned int spuvOfs = loop.m_pDecShader->getCurrentShader().getUniformBlockValOfs(loop.m_location, "spuv");
    float angle = parm->m_lensFlareAngle * 0.017453292f;
    float uvX = 1.0f / width * scaleX;
    float uvY = 1.0f / height * scaleY;
    vec[0] = uvX * cosf(angle);
    vec[1] = uvY * sinf(angle);
    vec[2] = parm->m_lensFlareSpread + 0.8f;
    vec[3] = 0.0f;
    loop.setF32SetVec4(spuvOfs, vec);
    uniform.updateData();
    uniform.setUniformBlock();
    loop.updateData();
    loop.setUniformBlock();
    list->renderQuads();
    int num = parm->m_lensFlareNum;
    if (num != 0) {
        DrAPGxType::setupBlend(2);
        float step = (1.0f / (float)num) * 3.1415927f;
        for (int i = 1; i < num; i++) {
            grlib::CGLibUniformEtcUtility each(obj);
            each.setUseUniformBlock("U_LOOP");
            angle += step;
            vec[0] = uvX * cosf(angle);
            vec[1] = uvY * sinf(angle);
            if (parm->m_reduction) {
                float scaleW = parm->m_reductionScale[0];
                float scaleH = parm->m_reductionScale[1];
                vec[0] /= scaleW;
                vec[1] /= scaleH;
            }
            each.setF32SetVec4(spuvOfs, vec);
            each.updateData();
            each.setUniformBlock();
            list->renderQuads();
        }
    }
    m_subBuff[2]->setColorInvalidate();
    grlib::CGLibCtlShader::setMemoryBarrierBit(0x14);
}

DrPixlPostObjDepthofField::DrPixlPostObjDepthofField(DrMan* drMan, DrPixlMan* pixlMan, DrPixlPostMan* postMan)
    : DrPixlPostObj(drMan, pixlMan, postMan), m_pixlLv(0), m_pixlScale(1.0f) {
    m_calcBuff[0] = new (m_drMan->m_workHandle, nullptr, 0) DrPixlRenderTarget(m_drMan);
    m_calcBuff[1] = new (m_drMan->m_workHandle, nullptr, 0) DrPixlRenderTarget(m_drMan);
    m_calcBuff[2] = new (m_drMan->m_workHandle, nullptr, 0) DrPixlRenderTarget(m_drMan);
    m_calcBuff[3] = new (m_drMan->m_workHandle, nullptr, 0) DrPixlRenderTarget(m_drMan);
    m_calcBuff[4] = new (m_drMan->m_workHandle, nullptr, 0) DrPixlRenderTarget(m_drMan);
    m_lastBuff = new (m_drMan->m_workHandle, nullptr, 0) DrPixlRenderTarget(m_drMan);
    m_autoBuff = new (m_drMan->m_workHandle, nullptr, 0) DrPixlRenderTarget(m_drMan);
    m_float2Buff = new (m_drMan->m_workHandle, nullptr, 0) DrPixlRenderTarget(m_drMan);
    m_calcSampBuff = new (m_drMan->m_workHandle, nullptr, 0) DrPixlRenderTarget(m_drMan);
    m_buffReset = true;
    m_useDblCalcBuff = false;
    resetColorBuff();
    m_float2Buff->setTextureInfo(1.0f, 1.0f, static_cast<GrlSurfaceFormat>(DrAPCache::TEXTYPE_FLOAT_X2), false, 0);
    m_samplePos[0][0] = 0.5f;
    m_samplePos[0][1] = 0.5f;
    m_samplePos[1][0] = 0.5f;
    m_samplePos[1][1] = 0.5f + 0.23f;
    m_samplePos[2][0] = 0.5f;
    m_samplePos[2][1] = 0.5f - 0.23f;
    m_samplePos[3][0] = 0.5f + 0.27f;
    m_samplePos[3][1] = 0.5f;
    m_samplePos[4][0] = 0.5f - 0.27f;
    m_samplePos[4][1] = 0.5f;
    m_samplePos[5][0] = 0.65f;
    m_samplePos[5][1] = 0.5f;
    m_samplePos[6][0] = 0.65f;
    m_samplePos[6][1] = 0.625f;
    m_samplePos[7][0] = 0.65f;
    m_samplePos[7][1] = 0.375f;
    m_samplePos[8][0] = 0.35f;
    m_samplePos[8][1] = 0.5f;
    m_samplePos[9][0] = 0.35f;
    m_samplePos[9][1] = 0.625f;
    m_samplePos[10][0] = 0.35f;
    m_samplePos[10][1] = 0.375f;
    m_samplePos[11][0] = 0.5f;
    m_samplePos[11][1] = 0.5f;
    m_needClear = true;
    m_filterOn = false;
}

DrPixlPostObjDepthofField::~DrPixlPostObjDepthofField() {
    for (int i = 0; i < 5; i++) {
        if (m_calcBuff[i] != nullptr) {
            delete m_calcBuff[i];
            m_calcBuff[i] = nullptr;
        }
    }
    if (m_lastBuff != nullptr) {
        delete m_lastBuff;
        m_lastBuff = nullptr;
    }
    if (m_autoBuff != nullptr) {
        delete m_autoBuff;
        m_autoBuff = nullptr;
    }
    if (m_calcSampBuff != nullptr) {
        delete m_calcSampBuff;
        m_calcSampBuff = nullptr;
    }
    if (m_float2Buff != nullptr) {
        delete m_float2Buff;
        m_float2Buff = nullptr;
    }
}

void DrPixlPostObjDepthofField::renderDepthAllSample() {
    DrCalcViewWork* viewWork = m_drMan->m_calcMan->m_pViewWork;
    float rate;
    if (m_needClear) {
        m_float2Buff->clearTexture(mm::Col4(0.0f, 0.0f, 0.0f, 0.0f), (GrlClaerMask)0xF);
        m_needClear = false;
        rate = 0.0f;
    } else {
        rate = viewWork->m_velocityBlurOff ? 0.0f : 0.95f;
    }
    m_float2Buff->setRenderTarget();
    DrAPCache* cache = m_drMan->m_apCache;
    DrPixlPostParm* parm = m_drMan->m_postParm[m_drMan->m_postParmIdx];
    DrShdDataList* list = m_drMan->m_shdMan->m_dataList;
    {
        DrShdDataObj* obj;
        if (parm->m_dofFocusNum == 0) {
            obj = list->getPostShdObj(0x1F);
        } else {
            obj = list->getPostShdObj(0x20);
        }
        list->bindTriangle();
        obj->setupShader(0u);
        grlib::CGLibUniformEtcUtility uniform(obj);
        uniform.setUseUniformBlock("U_POST");
        unsigned int depLocation = obj->getCurrentShader().getTextureLocation("dep");
        unsigned int oldLocation = obj->getCurrentShader().getTextureLocation("old");
        float val[8];
        if (parm->m_dofFocusNum == 0) {
            unsigned int ofs = uniform.m_pDecShader->getCurrentShader().getUniformBlockValOfs(uniform.m_location, "pisu[0]");
            float width = m_autoBuff->m_width;
            float height = m_autoBuff->m_height;
            val[0] = 1.0f / width;
            val[1] = 1.0f / height;
            val[2] = -1.0f / width;
            val[3] = -1.0f / height;
            val[4] = rate;
            val[5] = 0.0f;
            val[6] = 0.0f;
            val[7] = 0.0f;
            uniform.setF32SetF32Array(ofs, val, 8);
        } else {
            unsigned int ofs = uniform.m_pDecShader->getCurrentShader().getUniformBlockValOfs(uniform.m_location, "pisu");
            int idx = parm->m_dofFocusNum - 1;
            int blk = idx / 4;
            int sub = idx % 4;
            int row = idx / 8;
            int x = blk % 2 * 2 + sub % 2;
            int y = sub / 2 + row * 2;
            val[0] = (float)x * 0.25f + 0.125f;
            val[1] = 1.0f - ((float)y * 0.25f + 0.125f);
            val[2] = rate;
            val[3] = 0.0f;
            uniform.setF32SetVec4(ofs, val);
        }
        cache->beginTexSampling(2, 0);
        cache->setTexture(*m_autoBuff->m_pTexture, depLocation);
        cache->setTexture(*m_float2Buff->m_pTexture, oldLocation);
        uniform.updateData();
        uniform.setUniformBlock();
        list->renderTriangle();
    }
    m_float2Buff->setColorInvalidate();
    m_calcSampBuff->setRenderTarget();
    {
        DrShdDataObj* obj = list->getPostShdObj(0x23);
        list->bindTriangle();
        obj->setupShader(0u);
        grlib::CGLibUniformEtcUtility uniform(obj);
        uniform.setUseUniformBlock("U_POST");
        unsigned int ratioOfs = uniform.m_pDecShader->getCurrentShader().getUniformBlockValOfs(uniform.m_location, "ratio");
        float val[4];
        val[0] = viewWork->m_depthParm.x;
        val[1] = viewWork->m_depthParm.y;
        val[2] = parm->m_dofFocusMin;
        val[3] = parm->m_dofFocusRange;
        uniform.setF32SetVec4(ratioOfs, val);
        unsigned int calcLocation = obj->getCurrentShader().getTextureLocation("calc");
        cache->beginTexSampling(2, 0);
        cache->setTexture(*m_float2Buff->m_pTexture, calcLocation);
        uniform.updateData();
        uniform.setUniformBlock();
        list->renderTriangle();
    }
    m_calcSampBuff->setColorInvalidate();
}

void DrPixlPostObjDepthofField::renderDofScaleDown() {
    DrAPGxType::setupScreenQuads(false);
    m_calcBuff[0]->setRenderTarget();
    DrAPCache* cache = m_drMan->m_apCache;
    DrPixlPostParm* parm = m_drMan->m_postParm[m_drMan->m_postParmIdx];
    DrShdDataList* list = m_drMan->m_shdMan->m_dataList;
    DrShdDataObj* obj = list->getPostShdObj(0x22);
    int downType = parm->m_dofDownSec ? 1 : 2;
    obj->setDeclarationIdx(obj->getDeclarationOfs("DOWN_SEC"), downType);
    list->bindTriangleTex();
    obj->setupShader(0u);
    grlib::CGLibUniformEtcUtility uniform(obj);
    uniform.setUseUniformBlock("U_POST");
    unsigned int location = obj->getCurrentShader().getTextureLocation("s0");
    unsigned int srcLocation = obj->getCurrentShader().getTextureLocation("s1");
    unsigned int sclOfs = uniform.m_pDecShader->getCurrentShader().getUniformBlockValOfs(uniform.m_location, "gScal");
    unsigned int ratioOfs = uniform.m_pDecShader->getCurrentShader().getUniformBlockValOfs(uniform.m_location, "ratio");
    unsigned int pamOfs = uniform.m_pDecShader->getCurrentShader().getUniformBlockValOfs(uniform.m_location, "dofpam");
    DrMan::ViewInfo* view = m_drMan->m_curViewInfo;
    float width = (float)view->m_width;
    float height = (float)view->m_height;
    float scaleX = (width - 1.0f) / width;
    float scaleY = (height - 1.0f) / height;
    float val[8];
    if (!parm->m_dofDownSec) {
        val[0] = scaleX;
        val[1] = scaleY;
        val[2] = 1.0f / (width + width) - 1.0f / m_calcBuff[0]->m_width;
        val[3] = 1.0f / (height + height) - 1.0f / m_calcBuff[0]->m_height;
    } else {
        val[0] = 1.0f;
        val[1] = 1.0f;
        val[2] = 1.0f / m_calcBuff[0]->m_width * -0.5f;
        val[3] = 1.0f / m_calcBuff[0]->m_height * -0.5f;
    }
    uniform.setF32SetVec4(sclOfs, val);
    DrCalcViewWork* viewWork = m_drMan->m_calcMan->m_pViewWork;
    float focus = parm->m_dofDistance / viewWork->m_depthParm.x + viewWork->m_depthParm.y;
    float range = -1.0f / (parm->m_dofRange / viewWork->m_depthParm.x);
    val[0] = -focus;
    val[1] = range;
    val[2] = parm->m_dofBlend;
    val[3] = parm->m_dofStrength;
    uniform.setF32SetVec4(ratioOfs, val);
    val[0] = -focus;
    val[1] = range;
    val[2] = parm->m_dofAutoFocus ? 1.0f : 0.0f;
    val[3] = 0.0f;
    uniform.setF32SetVec4(pamOfs, val);
    unsigned int ratLocation = obj->getCurrentShader().getTextureLocation("ratTex");
    cache->beginTexSampling(2, 0);
    cache->setTexture(*m_calcSampBuff->m_pTexture, ratLocation);
    if (parm->m_dofDownSec) {
        cache->beginTexSampling(2, 0);
    } else {
        unsigned int ofs = uniform.m_pDecShader->getCurrentShader().getUniformBlockValOfs(uniform.m_location, "ofs[0]");
        float x = scaleX / width;
        float y = scaleY / height;
        val[0] = x;
        val[1] = -y;
        val[2] = x * 3.0f;
        val[3] = -y;
        val[4] = x * 3.0f;
        val[5] = y * -3.0f;
        val[6] = x;
        val[7] = y * -3.0f;
        uniform.setF32SetF32Array(ofs, val, 8);
        cache->beginTexSampling(2, 1);
    }
    cache->setTexture(*m_pixlMan->m_objTbl->m_hdrBuff[0]->m_pTexture, location);
    grlib::CGLibRenderTarget* src = parm->m_tmaa ? *(m_pixlMan->m_objTbl->m_obj[13] + DrMan::s_nDblIdx)
                                                 : m_pixlMan->m_objTbl->m_obj[4][0];
    cache->setTexture(*src->m_pTexture, srcLocation);
    uniform.updateData();
    uniform.setUniformBlock();
    list->renderTriangle();
    m_calcBuff[0]->setColorInvalidate();
}

void DrPixlPostObjMotionBlur::renderCalcBlur() {
    DrAPGxType::setupScreenQuads(false);
    m_blurOut->setRenderTarget();
    DrShdDataList* list = m_drMan->m_shdMan->m_dataList;
    DrShdDataObj* obj = m_drMan->m_postParm[m_drMan->m_postParmIdx]->m_motBlurHLvMode ? list->getPostShdObj(0x1D) : list->getPostShdObj(0xE);
    list->bindTriangleTex();
    obj->setupShader(0u);
    grlib::CGLibUniformEtcUtility uniform(obj);
    uniform.setUseUniformBlock("U_POST");
    unsigned int location = obj->getCurrentShader().getTextureLocation("s0");
    unsigned int velLocation = obj->getCurrentShader().getTextureLocation("s1");
    unsigned int ofs = uniform.m_pDecShader->getCurrentShader().getUniformBlockValOfs(uniform.m_location, "ofs[0]");
    float velWidth = (float)m_blurVel[0]->m_width;
    DrPixlRenderTarget* hdr = m_pixlMan->m_objTbl->m_hdrBuff[0];
    float velHeight = (float)m_blurVel[0]->m_height;
    float width = (float)hdr->m_width;
    float height = (float)hdr->m_height;
    DrAPCache* cache = m_drMan->m_apCache;
    float val[8];
    val[0] = (width - 1.0f) / width;
    val[1] = (height - 1.0f) / height;
    val[2] = 1.0f / (width + width);
    val[3] = 1.0f / (height + height);
    val[4] = (velWidth - 1.0f) / velWidth;
    val[5] = (velHeight - 1.0f) / velHeight;
    val[6] = 1.0f / (velWidth + velWidth);
    val[7] = 1.0f / (velHeight + velHeight);
    uniform.setF32SetF32Array(ofs, val, 8);
    cache->beginTexSampling(2, 1);
    cache->setTexture(*m_pixlMan->m_objTbl->m_hdrBuff[0]->m_pTexture, location);
    cache->setTexture(*m_blurVel[0]->m_pTexture, velLocation);
    uniform.updateData();
    uniform.setUniformBlock();
    list->renderTriangle();
    m_blurOut->setColorInvalidate();
}

void DrPixlPostObjMotionBlur::lastRender() {
    m_pixlMan->m_objTbl->m_hdrBuff[0]->setRenderTarget();
    DrAPGxType::setupBlend(1);
    DrShdDataList* list = m_drMan->m_shdMan->m_dataList;
    DrShdDataObj* obj = list->getSelectShdObj(1);
    obj->setDeclarationIdx(obj->getDeclarationOfs("PIXL_TYPE"), 1);
    obj->setDeclarationIdx(obj->getDeclarationOfs("MRT_NUM"), 1);
    list->bindTriangleTex();
    obj->setupShader(0u);
    grlib::CGLibUniformEtcUtility uniform(obj);
    uniform.setUseUniformBlock("U_POST");
    unsigned int sclOfs = uniform.m_pDecShader->getCurrentShader().getUniformBlockValOfs(uniform.m_location, "gScal");
    float width = (float)m_blurOut->m_width;
    float height = (float)m_blurOut->m_height;
    float val[4];
    val[0] = (width - 1.0f) / width;
    val[1] = (height - 1.0f) / height;
    val[2] = 1.0f / (width + width);
    val[3] = 1.0f / (height + height);
    grlib::ShdF32SetVec4(reinterpret_cast<float*>(uniform.getBuff() + sclOfs), val);
    uniform.updateData();
    uniform.setUniformBlock();
    unsigned int location = obj->getCurrentShader().getTextureLocation("s0");
    DrAPCache* cache = m_drMan->m_apCache;
    cache->beginTexSampling(2, 1);
    cache->setTexture(*m_blurOut->m_pTexture, location);
    list->renderTriangle();
    DrAPGxType::setupBlend(0);
}

DrPixlPostObjMotionBlur::~DrPixlPostObjMotionBlur() {
    for (int i = 0; i < 2; i++) {
        if (m_blurVel[i] != nullptr) {
            delete m_blurVel[i];
            m_blurVel[i] = nullptr;
        }
    }
    if (m_blurOut != nullptr) {
        delete m_blurOut;
        m_blurOut = nullptr;
    }
}

DrPixlPostObjToneMap::DrPixlPostObjToneMap(DrMan* drMan, DrPixlMan* pixlMan, DrPixlPostMan* postMan)
    : DrPixlPostObj(drMan, pixlMan, postMan), m_lumScale(1.0f), m_flags(0x10), pad_B8(0) {
    for (int i = 0; i < 6; i++) {
        m_sclDown[i] = new (m_drMan->m_workHandle, nullptr, 0) DrPixlRenderTarget(drMan);
    }
    m_uniform[0].setup(16);
    m_uniform[1].setup(16);
    m_lumBuff[0] = new (m_drMan->m_workHandle, nullptr, 0) DrPixlRenderTarget(drMan);
    m_lumBuff[1] = new (m_drMan->m_workHandle, nullptr, 0) DrPixlRenderTarget(drMan);
    m_lumCur = m_lumBuff[0];
    for (int i = 0; i < 2; i++) {
        m_lumBuff[i]->setTextureInfo(1.0f, 1.0f, static_cast<GrlSurfaceFormat>(DrAPCache::TEXTYPE_HALF_X1), false, 0);
    }
    for (int i = 0; i < 6; i++) {
        float size = 128 >> i;
        m_sclDown[i]->setTextureInfo(size, size, DrPixlFormat::s_ToneMapFormat, true,
                                     (DrPixlMemMan::get()->m_viewMem + DrMan::getIns()->m_postParmIdx)->m_toneMapOfs[i]);
    }
}

DrPixlPostObjToneMap::~DrPixlPostObjToneMap() {
    for (int i = 0; i < 6; i++) {
        if (m_sclDown[i] != nullptr) {
            delete m_sclDown[i];
            m_sclDown[i] = nullptr;
        }
    }
    for (int i = 0; i < 2; i++) {
        if (m_lumBuff[i] != nullptr) {
            delete m_lumBuff[i];
            m_lumBuff[i] = nullptr;
        }
    }
    m_uniform[0].release();
    m_uniform[1].release();
}

void DrPixlPostObjToneMap::createSclDow() {
    m_sclDown[0]->setRenderTarget();
    DrShdDataList* list = m_drMan->m_shdMan->m_dataList;
    DrShdDataObj* obj = list->getPostShdObj(0);
    list->bindQuadsTex();
    obj->setupShader(0u);
    grlib::CGLibUniformEtcUtility uniform(obj);
    uniform.setUseUniformBlock("U_POST");
    unsigned int paramOfs = uniform.m_pDecShader->getCurrentShader().getUniformBlockValOfs(uniform.m_location, "gParam");
    mm::Vec4 param = mm::Vec4::zero;
    param.x = m_drMan->m_lightMan->getSkyLuminance();
    uniform.setVec4SetVec4(paramOfs, param);
    uniform.updateData();
    uniform.setUniformBlock();
    unsigned int location = obj->getCurrentShader().getTextureLocation("s0");
    unsigned int depthLocation = obj->getCurrentShader().getTextureLocation("gTDownDepth");
    DrPixlRenderTarget* hdr = m_pixlMan->m_objTbl->m_hdrBuff[0];
    grlib::CGLibRenderTarget* depth = m_pixlMan->m_objTbl->m_postMan->getDownDepth();
    DrAPCache* cache = m_drMan->m_apCache;
    cache->beginTexSampling(2, 0);
    cache->setTexture(*hdr->m_pTexture, location);
    cache->setTexture(*depth->m_pTexture, depthLocation);
    list->renderQuads();
    m_sclDown[0]->setColorInvalidate();
}

DrPixlPostObjVolume::DrPixlPostObjVolume(DrMan* drMan, DrPixlMan* pixlMan, DrPixlPostMan* postMan)
    : DrPixlPostObj(drMan, pixlMan, postMan), m_pos(0.0f, 0.0f, 0.0f), m_counter(0), m_clearBuff(false) {
    m_volumeBuff[0] = new (m_drMan->m_workHandle, nullptr, 0) DrPixlRenderTarget(drMan);
    m_volumeBuff[1] = new (m_drMan->m_workHandle, nullptr, 0) DrPixlRenderTarget(drMan);
    m_volumeBuff[2] = new (m_drMan->m_workHandle, nullptr, 0) DrPixlRenderTarget(drMan);
    m_execClear = true;
    calcColorBuff();
}


void DrPixlPostObjVolume::calcColorBuff() {
    float width = m_drMan->m_curViewInfo->m_width;
    float height = m_drMan->m_curViewInfo->m_height;
    width *= 0.2f;
    height *= 0.2f;
    int w = (int)width;
    int h = (int)height;
    w += w & 1;
    h += h & 1;
    width = (float)w;
    height = (float)h;
    if (m_volumeBuff[0] != nullptr) {
        m_volumeBuff[0]->setTextureInfo(width, height, DrPixlFormat::s_VolumeFormat, true,
                                        (DrPixlMemMan::get()->m_viewMem + DrMan::getIns()->m_postParmIdx)->m_volumeOfs[0]);
    }
    if (m_volumeBuff[1] != nullptr) {
        m_volumeBuff[1]->setTextureInfo(width, height, DrPixlFormat::s_VolumeFormat, true,
                                        (DrPixlMemMan::get()->m_viewMem + DrMan::getIns()->m_postParmIdx)->m_volumeOfs[1]);
    }
    m_volumeBuff[2]->setTextureInfo(width, height, DrPixlFormat::s_VolumeFormat, true,
                                    (DrPixlMemMan::get()->m_viewMem + DrMan::getIns()->m_postParmIdx)->m_volumeOfs[2]);
}

DrPixlPostObjVolume::~DrPixlPostObjVolume() {
    for (int i = 0; i < 3; i++) {
        if (m_volumeBuff[i] != nullptr) {
            delete m_volumeBuff[i];
            m_volumeBuff[i] = nullptr;
        }
    }
}

void DrPixlPostObjVolume::calculateSclDown_NonTemporal() {
    grlib::CGLibRenderTarget* src = m_pixlMan->m_objTbl->m_obj[7][0];
    src->setColorInvalidate();
    DrPixlRenderTarget* dst = m_volumeBuff[DrMan::s_nDblIdx];
    dst->setRenderTarget();
    DrShdDataList* list = m_drMan->m_shdMan->m_dataList;
    DrShdDataObj* obj = list->getSelectShdObj(0);
    list->bindQuadsTex();
    obj->setupShader(0u);
    unsigned int location = obj->getCurrentShader().getTextureLocation("s0");
    DrAPCache* cache = m_drMan->m_apCache;
    cache->beginTexSampling(2, 1);
    cache->setTexture(*src->m_pTexture, location);
    list->renderQuads();
    dst->setColorInvalidate();
}

void DrPixlPostObjHistgram::resetMaxLuminance(float maxLum) {
    switch (m_mode) {
    case 0: {
        float step = maxLum / 10.0f;
        for (int i = 0; i < 10; i++) {
            m_lumTbl[i] = step * (i + 1);
        }
        break;
    }
    case 1: {
        float min = logf(1.0f / 256.0f) / logf(2.0f);
        float range = logf(maxLum) / logf(2.0f) - min;
        for (int i = 0; i < 10; i++) {
            m_lumTbl[i] = powf(2.0f, range * (i / 10.0f) + min);
        }
        break;
    }
    default:
        break;
    }
    m_lumTbl[9] = maxLum;
    m_lumTbl[10] = 100000.0f;
    for (int i = 0; i < 22; i++) {
        m_count[i] = 0;
    }
}

// SW2 0x710085E060 (2.0.0 order: after the destructor, before DrPixlMdlSampler's constructor; caller DrMan::begin):
// always the first set, no DrMan::m_qualityMode test any more
void DrPixlTileParm::update() { m_idx = 0; }

DrPixlMdlSampler::DrPixlMdlSampler() {
    // SW2 starts both samplers at 10 and 3 (SW1: 4 and 1)
    m_cur.m_value0 = 10;
    m_cur.m_value1 = 3;
    m_cur.m_flag = false;
    m_next.m_value0 = 10;
    m_next.m_value1 = 3;
    m_next.m_flag = false;
}

bool DrPixlMdlSampler::update() {
    if (m_cur.m_value0 != m_next.m_value0 || m_cur.m_value1 != m_next.m_value1 || m_cur.m_flag != m_next.m_flag) {
        m_cur.m_value0 = m_next.m_value0;
        m_cur.m_value1 = m_next.m_value1;
        m_cur.m_flag = m_next.m_flag;
        return true;
    }
    return false;
}

DrPixlPostObjHistgram::~DrPixlPostObjHistgram() {
    if (m_query != nullptr) {
        delete m_query;
        m_query = nullptr;
    }
}

DrPixlPostObjFxAA::~DrPixlPostObjFxAA() {
    if (m_target != nullptr) {
        delete m_target;
        m_target = nullptr;
    }
}

DrPixlRenderVolume::DrPixlRenderVolume(DrMan* drMan) { m_drMan = drMan; }

DrPixlRenderVolume::~DrPixlRenderVolume() { releaseWork(); }

DrPixlPostParm::DrPixlPostParm() { reset(); }

DrPixlPostParm::~DrPixlPostParm() {}

// SW2: the parameters before m_override are one memcpy (0x6E0), then the thread value copies its calculation copy
DrPixlPostParm& DrPixlPostParm::operator=(const DrPixlPostParm& other) {
    memcpy(this, &other, offsetof(DrPixlPostParm, m_override));
    m_override = other.m_override;
    return *this;
}

void DrPixlPostParm::setInst() { s_pIns = this; }

bool DrPixlPostParm::isShwRaytrace() const { return m_shwRaytrace; }

bool DrPixlPostParm::isShwRaytraceTemporalWithOthers() const {
    return DrMan::getIns()->isIBLHalfRes() && m_shwRaytraceTemporal;
}

bool DrPixlPostParm::getTMAAOn() const { return m_tmaa; }

bool DrPixlPostParm::getToneMapOn() const { return m_toneMap; }

bool DrPixlPostParm::getColTblOn() const { return m_colTbl; }

float DrPixlPostParm::getBorderBlmMul() const { return m_borderBlmMul; }

bool DrPixlPostParm::isBlm2PassExtract() const { return m_blm2PassExtract && m_tmaa; }

bool DrPixlPostParm::updateSpec() {
    int lv = DrMan::get()->m_specLv;
    if (m_specLv == DrMan::get()->m_specLv) {
        if (m_specLv != 1) {
            return false;
        }
    } else {
        m_specLv = DrMan::get()->m_specLv;
        if (m_specLv != 1) {
            if (lv == 0) {
                DrPixlPostParm& ini = DrMan::getIns()->m_iniSys->m_postParm;
                m_bloomReductionScale[0] = ini.m_bloomReductionScale[0];
                m_bloomReductionScale[1] = ini.m_bloomReductionScale[1];
                m_hdrFilter = ini.m_hdrFilter;
                pad_FE8 = 0;
                m_tmaa = ini.m_tmaa;
                pad_FC = ini.pad_FC;
                pad_194 = ini.pad_194;
                m_ssao = ini.m_ssao;
                m_ssr = ini.m_ssr;
                m_motBlur = ini.m_motBlur;
                m_motBlurDefault = ini.m_motBlurDefault;
                m_godRay = ini.m_godRay;
                pad_EC = ini.pad_EC;
                m_shadowAddObjPos = ini.m_shadowAddObjPos;
                m_shwRaytrace = ini.m_shwRaytrace;
                m_rainDrop = ini.m_rainDrop;
                DrMan::getIns()->m_gpuCost->m_autoReduction = true;
                pad_16D = ini.pad_16D;
                m_tmaaSharpness[0] = ini.m_tmaaSharpness[0];
                DrMan::get()->m_specLowOn = false;
            }
            if (m_specLv == 2) {
                DrPixlPostParm& ini = DrMan::getIns()->m_iniSys->m_postParm;
                DrMan::getIns()->m_gpuCost->m_autoReduction = false;
                pad_16D = ini.pad_16D;
                m_tmaaSharpness[0] = 0.4f;
            }
            if (m_specLv == 3) {
                DrPixlPostParm& ini = DrMan::getIns()->m_iniSys->m_postParm;
                pad_16D = false;
                m_tmaaSharpness[0] = ini.m_tmaaSharpness[0];
                DrMan::getIns()->m_gpuCost->m_autoReduction = true;
            }
            return false;
        }
    }
    m_bloomReductionScale[0] = 0.5f;
    m_bloomReductionScale[1] = 0.5f;
    m_hdrFilter = true;
    pad_FE8 = 0;
    m_tmaa = false;
    pad_FC = true;
    pad_194 = false;
    m_ssao = false;
    m_ssr = false;
    m_motBlur = false;
    m_motBlurDefault = false;
    m_godRay = false;
    pad_EC = false;
    m_shadowAddObjPos = false;
    m_shwRaytrace = false;
    m_rainDrop = false;
    DrMan::get()->m_specLowOn = true;
    return false;
}

// SW2 0x710085F390: both products are float locals (both fmuls come before the conversions)
void DrPixlPostParm::calcOfsRenderCheck(float x, float y) {
    float ofsX = x * 100.0f;
    float ofsY = y * 100.0f;
    m_ofsRenderCheck = (unsigned int)ofsX | ((unsigned int)ofsY << 8);
}

void DrPixlPostParm::calcReductionBuffer(int& width, int& height) {
    if (m_reduction) {
        width = (int)(width * m_reductionScale[0]);
        height = (int)(height * m_reductionScale[1]);
        width += width & 1;
        height += height & 1;
    }
}

// the override block the setters write: on SW2 the thread value's calculation-thread copy (fn_710085F420, SW2's
// setOverrideToneMap, loads m_override.m_cpu for each store), on SW1 the one by DrMan::s_nDblIdx (an inline helper:
// the name is not the original's)
inline DrPixlPostParm::stOverrideParm& DrPixlPostParm::overrideParm() {
    return m_override.m_cpu->m_value;
}

void DrPixlPostParm::setOverrideToneMap(float value) {
    overrideParm().m_overrideToneMap = true;
    overrideParm().m_toneMap = value;
}

float DrPixlPostParm::getToonDirLightScale() const {
    if (DrMan::getIns()->m_toonDirLightScale) {
        return m_toonDirLightScale;
    }
    return 1.0f;
}

void DrPixlPostParm::getRanDropLayerInfo(unsigned int layer, stRainDropLayerInfo& info) const {
    info.m_param0 = m_rainDropLayer[0][layer];
    info.m_param1 = m_rainDropLayer[1][layer];
    info.m_param2 = m_rainDropLayer[2][layer];
    info.m_param3 = m_rainDropLayer[4][layer];
    info.m_param4 = m_rainDropLayer[3][layer];
}

bool DrPixlPostParm::fn_710085F4B0() const { return m_ssrGpuCheckOff || m_gpuCheckOffCount > 0; }

void DrPixlPostParm::fn_710085F4D0() {
    m_ssrGpuCheckOff = m_resetScene[DrMan::s_nDblIdx];
    m_resetScene[DrMan::s_nDblIdx] = false;
    m_gpuCheckOffCount = m_ssrGpuCheckOff ? 9 : (m_gpuCheckOffCount > 0 ? m_gpuCheckOffCount - 1 : 0);
}

void DrPixlPostParm::resetScene() { m_resetScene[DrMan::s_nDblStockIdx] = true; }

void DrPixlPostParm::setWeatherFrame(float frame) { m_weatherFrame[DrMan::s_nDblStockIdx] = frame; }

float DrPixlPostParm::getWeatherFrame() const { return m_weatherFrame[DrMan::s_nDblIdx]; }

void DrPixlPostParm::resetWeatherFrame() { m_weatherFrame[DrMan::s_nDblIdx] = 60.0f; }

void DrPixlPostParm::setOverrideMotBlur(bool value) { overrideParm().m_overrideMotBlur = value; }
void DrPixlPostParm::setOverrideDOF(bool value) { overrideParm().m_overrideDOF = value; }
void DrPixlPostParm::setDOF(bool value) { overrideParm().m_dof = value; }
void DrPixlPostParm::setDOFHlv(bool value) { overrideParm().m_dofHlv = value; }
void DrPixlPostParm::setDOFAutoFocus(bool value) { overrideParm().m_dofAutoFocus = value; }
void DrPixlPostParm::setDoFPixlRatio(float value) { overrideParm().m_dofPixlRatio = value; }
void DrPixlPostParm::setDoFDistance(float value) { overrideParm().m_dofDistance = value; }
void DrPixlPostParm::setDoFRange(float value) { overrideParm().m_dofRange = value; }
void DrPixlPostParm::setDoFStrength(float value) { overrideParm().m_dofStrength = value; }
void DrPixlPostParm::setDoFLens(float value) { overrideParm().m_dofLens = value; }
void DrPixlPostParm::setDoFBlend(float value) { overrideParm().m_dofBlend = value; }
void DrPixlPostParm::setDoFPixlLv(int value) { overrideParm().m_dofPixlLv = value; }
void DrPixlPostParm::setDoFocusNum(int value) { overrideParm().m_dofFocusNum = value; }
void DrPixlPostParm::setDofFocusMin(float value) { overrideParm().m_dofFocusMin = value; }
void DrPixlPostParm::setOverrideColorFilter(bool value) { overrideParm().m_overrideColorFilter = value; }
void DrPixlPostParm::setColorFilterNum(int value) { overrideParm().m_colorFilterNum = value; }
void DrPixlPostParm::setColorFilterFrm(float value) { overrideParm().m_colorFilterFrm = value; }
void DrPixlPostParm::setColorFilterFarNum(int value) { overrideParm().m_colorFilterFarNum = value; }

// arg: ~0 keeps the parameters; 1 also sets the last one to 30
void DrPixlPostParm::setGlassBrk(bool enable, unsigned int arg) {
    m_glassBr = enable;
    if (arg != 0xFFFFFFFF && enable) {
        m_glassBrParm[0] = 1.0f;
        m_glassBrParm[1] = 0.0f;
        m_glassBrParm[2] = 1.0f;
        m_glassBrParm[3] = 0.0f;
        m_glassBrParm[4] = 10.0f;
        m_glassBrParm[5] = 1.0f;
        m_glassBrParm[6] = 0.0f;
        m_glassBrParm[7] = 0.0f;
        m_glassBrParm[8] = 8.0f;
        m_glassBrParm[9] = 6.0f;
        m_glassBrParm[10] = 2.0f;
        m_glassBrParm[11] = 3.0f;
        m_glassBrParm[12] = 1.0f;
        m_glassBrParm[13] = 0.05f;
        m_glassBrParm[14] = arg == 1 ? 30.0f : 0.0f;
    }
}

bool DrPixlPostParm::getRainDropOn() const { return m_rainDrop; }

// SW2 (0x710085F760, only caller DrPixlPostObjTMAA::renderSharpnessImpl): no m_qualityMode choice any more
float DrPixlPostParm::getTMAASharpness(unsigned int type) const { return m_tmaaSharpness[type]; }

bool DrPixlPostParm::getSSRWithTrans() const { return !DrMan::getIns()->m_autoResetScene; }

bool DrPixlPostParm::getSSROn() const {
    if (DrMan::getIns()->m_pixlMan->m_objTbl->m_postMan->m_waterFog < 0.01f) {
        return false;
    }
    if (DrMan::getIns()->m_calcMan->m_pViewWork->m_gpuCheckAllVisible &&
        (m_ssrGpuCheckOff || m_gpuCheckOffCount > 0)) {
        return false;
    }
    return m_ssr;
}


DrPixlRenderTarget::DrPixlRenderTarget(DrMan* drMan) { m_drMan = drMan; }

DrPixlRenderTarget::~DrPixlRenderTarget() { releaseWork(); }

DrPixlRenderCubeMapMipMap::DrPixlRenderCubeMapMipMap(DrMan* drMan) { m_drMan = drMan; }

DrPixlRenderCubeMapMipMap::~DrPixlRenderCubeMapMipMap() { releaseWork(); }

DrPixlRenderCubeMapArrayMipMap::DrPixlRenderCubeMapArrayMipMap(DrMan* drMan) { m_drMan = drMan; }

DrPixlRenderCubeMapArrayMipMap::~DrPixlRenderCubeMapArrayMipMap() { releaseWork(); }

void DrPixlShadowCacheMan::buffUpdate() {
    createCacheBuff();
    DrMan::get();
    if (m_flags & 2) {
        for (int i = 0; i < 4; i++) {
            m_workTbl[i].m_dirDepth.release();
        }
        m_flags &= ~2;
    }
    m_flags |= 2;
    resetColorBuff();
}

unsigned int DrPixlShadowCacheMan::clipDirShadowChk(const mm::Vec3& pos, float radius, bool skipView) {
    if (!(m_flags & 8)) {
        return 0;
    }
    if (!skipView) {
        DrCalcViewWork* viewWork = DrMan::get()->m_calcMan->m_pViewWork;
        const mm::Vec3& dir = m_lightDir;
        if (!viewWork->m_clipPoli.clipLineTest(pos, dir, radius)) {
            return 0;
        }
    }
    unsigned int result = 0;
    for (int i = 0; i < 3; i++) {
        int type = m_dirClip[i].clipTypeTest(pos, radius);
        if (type == 0) {
            continue;
        }
        result |= 0x800 << i;
        if (type != 2) {
            break;
        }
    }
    return result;
}

void DrPixlShadowCacheMan::addShadowCacheUpdate(bool) {
    m_updateCount++;
    m_flags |= 0x80;
}

void DrPixlShadowCacheMan::delShadowCacheUpdate() {
    m_updateCount--;
    if (m_updateCount < 0) {
        m_updateCount = 0;
    }
    m_flags |= 0x180;
}

void DrPixlShadowCacheMan::callSelectShadowCacheUpdate(unsigned long mask) { m_selectUpdate &= ~mask; }

DrPixlShadowCacheMan::~DrPixlShadowCacheMan() {
    m_uniforms.release();
    if (m_flags & 2) {
        for (int i = 0; i < 4; i++) {
            m_workTbl[i].m_dirDepth.release();
        }
    }
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < m_cacheNum; j++) {
            m_workTbl[i].m_cacheObj[j].m_depth.release();
        }
    }
}

DrPixlShadowCacheMan::SHCACHE_WORK_TBL::~SHCACHE_WORK_TBL() {}


DrPixlShadowCacheObj::~DrPixlShadowCacheObj() { m_depth.release(); }

bool DrPixlShadowCacheObj::clipTest(mm::Vec3 const& pos, float radius) { return m_clip.clipTest(pos, radius); }

DrPixlShadowMan::DrPixlShadowMan(DrMan* drMan, DrPixlMan* pixlMan)
    : m_objNum(0), m_drMan(drMan), m_pixlMan(pixlMan), m_dirShadow(nullptr) {
    for (int i = 0; i < 0x100; i++) {
        m_objs[i] = nullptr;
    }
    for (int i = 0; i < 16; i++) {
        m_texWork[i].m_size = 0.0f;
        m_texWork[i].m_useCount = 0;
        m_texWork[i].m_type = 0;
        m_texWork[i].m_index = 0;
    }
}


DrPixlShadowMan::~DrPixlShadowMan() { releaseTexWork(); }

void DrPixlShadowMan::releaseTexWork() {
    for (int i = 0; i < 16; i++) {
        if (m_texWork[i].m_useCount != 0) {
            m_texWork[i].release();
        }
    }
}

DrPixlShadowObj* DrPixlShadowMan::createDirCacheShadow(DrLightObj* light, int sizeType) {
    float size;
    switch (sizeType) {
    case 1:
        size = 128.0f;
        break;
    case 2:
        size = 256.0f;
        break;
    case 3:
        size = 512.0f;
        break;
    case 4:
        size = 1024.0f;
        break;
    case 5:
        size = 1536.0f;
        break;
    case 6:
        size = 2048.0f;
        break;
    default:
        size = 64.0f;
        break;
    }
    TexWork* work = nullptr;
    for (int i = 0; i < 16; i++) {
        if (m_texWork[i].m_useCount == 0) {
            if (work == nullptr) {
                work = &m_texWork[i];
            }
        } else if (m_texWork[i].m_type == 1 && m_texWork[i].m_size == size) {
            m_texWork[i].m_useCount++;
            work = &m_texWork[i];
            goto found;
        }
    }
    if (work == nullptr) {
        return nullptr;
    }
    DrMan::getIns();
    work->setTextureInfo(size, size, DrPixlFormat::s_ShadowFormat, false, 0);
    work->m_size = size;
    work->m_index = sizeType;
    work->m_type = 1;
    work->m_useCount = 1;
found:
    DrPixlShadowObjDir* obj = new (m_drMan->m_resHandle, nullptr, 0) DrPixlShadowObjDir(m_drMan);
    obj->m_depthTarget = work;
    obj->pad_4A = 0;
    obj->m_lightObj = light;
    obj->m_uniform.release();
    if (obj->m_active == 1) {
        obj->m_uniform.setup(0x50);
    } else {
        obj->m_uniform.setup(0x40);
    }
    m_objs[m_objNum++] = obj;
    return obj;
}

DrPixlShadowObj* DrPixlShadowMan::createSptShadow(DrLightObj* light, int sizeType) {
    float size;
    switch (sizeType) {
    case 1:
        size = 128.0f;
        break;
    case 2:
        size = 256.0f;
        break;
    case 3:
        size = 512.0f;
        break;
    case 4:
        size = 1024.0f;
        break;
    case 5:
        size = 1536.0f;
        break;
    case 6:
        size = 2048.0f;
        break;
    default:
        size = 64.0f;
        break;
    }
    TexWork* work = nullptr;
    for (int i = 0; i < 16; i++) {
        if (m_texWork[i].m_useCount == 0) {
            if (work == nullptr) {
                work = &m_texWork[i];
            }
        } else if (m_texWork[i].m_type == 2 && m_texWork[i].m_size == size) {
            m_texWork[i].m_useCount++;
            work = &m_texWork[i];
            goto found;
        }
    }
    if (work == nullptr) {
        return nullptr;
    }
    work->setTextureInfo(size, size, DrPixlFormat::s_ShadowFormat, false, 0);
    work->m_type = 2;
    work->m_size = size;
    work->m_index = sizeType;
    work->m_useCount = 1;
found:
    DrPixlShadowObjSpt* obj = new (m_drMan->m_resHandle, nullptr, 0) DrPixlShadowObjSpt(m_drMan);
    obj->m_depthTarget = work;
    obj->pad_4A = 0;
    obj->m_lightObj = light;
    obj->m_uniform.release();
    if (obj->m_active == 1) {
        obj->m_uniform.setup(0x50);
    } else {
        obj->m_uniform.setup(0x40);
    }
    m_objs[m_objNum++] = obj;
    return obj;
}

void DrPixlShadowMan::releaseShadow(DrPixlShadowObj* obj) {
    for (int i = 0; i < m_objNum; i++) {
        if (m_objs[i] == obj) {
            TexWork* work = obj->m_depthTarget;
            if (work->m_useCount != 0 && --work->m_useCount == 0) {
                work->release();
                work->m_type = 0;
                work->m_index = 0;
                work->m_size = 0.0f;
                work->m_useCount = 0;
            }
            delete obj;
            for (int j = i + 1; j < m_objNum; j++) {
                m_objs[j - 1] = m_objs[j];
            }
            m_objNum--;
            return;
        }
    }
}

bool DrPixlShadowMan::setAddObjPos(mm::Vec3 const& pos, float radius) {
    DrMan* drMan = m_drMan;
    if (drMan->m_postParm[drMan->m_postParmIdx]->m_shadowAddObjPos && m_dirShadow) {
        return m_dirShadow->setAddObjPos(pos, radius);
    }
    return false;
}

bool DrPixlShadowMan::setSptCalcPos(mm::Vec3 const& pos, float radius) {
    bool result = false;
    for (int i = 0; i < m_objNum; i++) {
        DrPixlShadowObj* obj = m_objs[i];
        if (obj->m_active != 0) {
            result |= obj->setSptCalcPos(pos, radius);
        }
    }
    return result;
}

bool DrPixlShadowMan::clipDirShadowChk(mm::Vec3 const& pos, float radius, bool skipView) {
    if (m_dirShadow != nullptr) {
        if (!skipView &&
            !m_drMan->m_calcMan->m_pViewWork->m_clipPoli.clipLineTest(pos, m_dirShadow->m_shadowDir, radius)) {
            return false;
        }
        DrPixlShadowObjDir* dir = m_dirShadow;
        if ((dir->m_flags & 8) && !(dir->m_typeClipRange <= radius) && dir->m_clip.clipTypeTest(pos, radius) != 0) {
            float depth = pos.dot(dir->m_shadowPlane.normal) + dir->m_shadowPlane.d;
            if (depth < -radius) {
                return true;
            }
        }
    }
    return false;
}

void DrPixlShadowObj::renderSetup() {
    if (!(m_flags & 1)) {
        m_depthTarget->clearDepth(false);
        m_drMan->m_apCache->shadowBegin();
        DrAPGxType::beginShadow();
        m_drMan->m_pixlMan->m_renderTarget = 0;
        m_depthTarget->setRenderTarget();
        m_drMan->m_calcMan->m_pViewWork->shadowBegin(m_parmTbl);
        m_flags |= 1;
    }
}

bool DrPixlShadowObj::renderEnd() {
    if (!(m_flags & 1)) {
        return false;
    }
    grlib::CGLibGPUCache::depthInvalidate(*m_depthTarget->m_pDepthBuffer);
    DrAPGxType::endShadow();
    m_drMan->m_calcMan->shadowEnd();
    return true;
}

void DrPixlShadowObj::setInstSelMapShadow(bool enable) {
    if (enable) {
        m_flags |= 4;
    } else {
        m_flags &= ~4;
    }
}

DrPixlShadowObjDir::DrPixlShadowObjDir(DrMan* drMan) : DrPixlShadowObj(drMan, 0) {
    m_shadowPlane.normal = mm::Vec3::zero;
    m_shadowPlane.d = 0.0f;
    m_depthPlane.normal = mm::Vec3::zero;
    m_depthPlane.d = 0.0f;
    m_ctorOnly = 1.0f;
    m_shadowDir.x = 0.0f;
    m_shadowDir.y = 0.0f;
    m_shadowDir.z = 0.0f;
    m_typeClipRange = 5.0f;
    m_defaultFar = 30.0f;
    m_texelSize = 1.0f;
}

DrPixlShadowObjDir::~DrPixlShadowObjDir() {
    m_uniform.release();
    delete m_next;
}

bool DrPixlShadowObjDir::dispChk() { return (m_flags >> 1) & 1; }

bool DrPixlShadowObjDir::clipChk(mm::Vec3 const& pos, float radius, bool noLineTest) {
    if (!(m_flags & 8) || m_typeClipRange <= radius) {
        return false;
    }
    bool hit = m_clip.clipTest(pos, radius);
    if (noLineTest || !hit) {
        return hit;
    }
    return m_drMan->m_calcMan->m_pViewWork->m_clipPoli.clipLineTest(pos, m_shadowDir, radius);
}

int DrPixlShadowObjDir::clipTypeChk(mm::Vec3 const& pos, float radius) {
    if (!(m_flags & 8) || m_typeClipRange <= radius) {
        return 0;
    }
    return m_clip.clipTypeTest(pos, radius);
}

bool DrPixlShadowObjDir::setAddObjPos(mm::Vec3 const& pos, float radius) {
    if (m_typeClipRange <= radius) {
        return false;
    }
    if (m_clip.clipTypeTest(pos, radius) == 0) {
        return false;
    }
    float depth = pos.x * m_depthPlane.normal.x + pos.y * m_depthPlane.normal.y + pos.z * m_depthPlane.normal.z + m_depthPlane.d;
    float far = depth + radius;
    float near = depth - radius;
    if (near < 0.1f) {
        near = 0.1f;
    }
    if (m_depthNear > near) {
        if (m_depthBits != 0) {
            m_depthBits <<= (int)m_depthNear - (int)near;
        }
        m_depthNear = near;
    }
    if (m_depthFar < far) {
        m_depthFar = far;
    }
    float base = (float)(int)m_depthNear;
    int lo = (int)(near - base);
    int hi = (int)(far - base);
    if (hi > 31) {
        hi = 31;
    }
    for (int i = lo; i <= hi; i++) {
        m_depthBits |= 1 << i;
    }
    float maxX = pos.x + radius;
    if (m_addMax.x < maxX) {
        m_addMax.x = maxX;
    }
    float minX = pos.x - radius;
    if (m_addMin.x > minX) {
        m_addMin.x = minX;
    }
    float maxY = pos.y + radius;
    if (m_addMax.y < maxY) {
        m_addMax.y = maxY;
    }
    float minY = pos.y - radius;
    if (m_addMin.y > minY) {
        m_addMin.y = minY;
    }
    float maxZ = pos.z + radius;
    if (m_addMax.z < maxZ) {
        m_addMax.z = maxZ;
    }
    float minZ = pos.z - radius;
    if (m_addMin.z > minZ) {
        m_addMin.z = minZ;
    }
    m_flags |= 8;
    return true;
}

DrPixlShadowObjSpt::DrPixlShadowObjSpt(DrMan* drMan) : DrPixlShadowObj(drMan, 1) {
    m_sptParmTbl[3] = 1.0f;
    m_sptParmTbl[2] = 1.0f;
    m_sptParmTbl[1] = 1.0f;
    m_sptParmTbl[0] = 1.0f;
    m_calcMax[0] = 1.0f;
    m_calcMax[1] = 1.0f;
    m_calcMin[0] = -1.0f;
    m_calcMin[1] = -1.0f;
    m_clipRange = 4.0f;
}

DrPixlShadowObjSpt::~DrPixlShadowObjSpt() {
    m_uniform.release();
    delete m_next;
}

void DrPixlShadowObjSpt::afterUpdate() {
    if (!(m_flags & 0x40)) {
        return;
    }
    m_flags |= 2;
    float* buf = reinterpret_cast<float*>(m_uniform.getBuff());
    grlib::ShdMat44TransposeMat34(buf, m_viewProjMtx);
    if (m_calcMax[0] > 1.0f) {
        m_calcMax[0] = 1.0f;
    }
    if (m_calcMax[1] > 1.0f) {
        m_calcMax[1] = 1.0f;
    }
    if (m_calcMin[0] < -1.0f) {
        m_calcMin[0] = -1.0f;
    }
    if (m_calcMin[1] < -1.0f) {
        m_calcMin[1] = -1.0f;
    }
    float width = m_calcMax[0] - m_calcMin[0];
    float height = m_calcMax[1] - m_calcMin[1];
    m_sptParmTbl[0] = 1.0f / m_range;
    m_sptParmTbl[1] = -m_calcMin[0];
    m_sptParmTbl[2] = -m_calcMin[1];
    m_sptParmTbl[3] = -1.0f;
    m_sptParmTbl[4] = 1.0f / width * 2.0f;
    m_sptParmTbl[5] = 1.0f / height * 2.0f;
    grlib::ShdF32SetF32Array(buf + 12, m_sptParmTbl, 8);
    m_uniform.updateData();
}

bool DrPixlShadowObjSpt::clipChk(mm::Vec3 const& pos, float radius, bool) {
    if (m_clipRange < radius) {
        return false;
    }
    return m_clip.clipTest(pos, radius);
}

int DrPixlShadowObjSpt::clipTypeChk(mm::Vec3 const& pos, float radius) {
    if (m_clipRange < radius) {
        return 0;
    }
    return m_clip.clipTypeTest(pos, radius);
}

DrPixlSkyDome::DrPixlSkyDome(DrMan* drMan)
    : m_drMan(drMan), m_query(nullptr), m_visible(0.0f), m_holdFrames(0), m_param0(1.0f, 1.0f, 1.0f),
      m_param1(0.5f, 0.5f, 0.5f), m_param2(0.0f, 0.0f, 0.0f) {
    m_query = new (m_drMan->m_workHandle, nullptr, 0) DrResUseQueryObj();
}

DrPixlSkyDome::~DrPixlSkyDome() {
    if (m_query != nullptr) {
        delete m_query;
        m_query = nullptr;
    }
}

bool DrPixlShadowObjSpt::setSptCalcPos(mm::Vec3 const& pos, float radius) {
    if (m_clipRange < radius || !(m_flags & 8)) {
        return false;
    }
    if (!(m_flags & 0x20)) {
        return true;
    }
    if (!m_clip.clipTest(pos, radius)) {
        return false;
    }
    float x = pos.x * m_viewMtx.m[0][0] + pos.y * m_viewMtx.m[1][0] + pos.z * m_viewMtx.m[2][0] + m_viewMtx.m[3][0];
    float y = pos.x * m_viewMtx.m[0][1] + pos.y * m_viewMtx.m[1][1] + pos.z * m_viewMtx.m[2][1] + m_viewMtx.m[3][1];
    float z = pos.x * m_viewMtx.m[0][2] + pos.y * m_viewMtx.m[1][2] + pos.z * m_viewMtx.m[2][2] + m_viewMtx.m[3][2];
    float rx = m_projMtx.m[0][0] * radius;
    float ry = m_projMtx.m[1][1] * radius;
    float scale = 1.0f;
    if (fabsf(z) > 1.0f) {
        scale = 1.0f / fabsf(z);
    }
    float maxX = (x + rx) * scale;
    float maxY = (y + ry) * scale;
    float minX = (x - rx) * scale;
    float minY = (y - ry) * scale;
    if (m_calcMax[0] < maxX) {
        m_calcMax[0] = maxX;
    }
    if (m_calcMax[1] < maxY) {
        m_calcMax[1] = maxY;
    }
    if (m_calcMin[0] > minX) {
        m_calcMin[0] = minX;
    }
    if (m_calcMin[1] > minY) {
        m_calcMin[1] = minY;
    }
    m_flags |= 0x40;
    return true;
}

bool DrPixlShadowObjSpt::dispChk() { return (m_flags >> 1) & 1; }

void DrPixlShadowObjSpt::stockTile() {
    DrLightObjSpt* light = static_cast<DrLightObjSpt*>(m_lightObj);
    m_drMan->m_shdMan->m_lgtMan->m_pHybrid->stockSptList(light);
}

void DrPixlShadowObjSpt::renderLight() {}

void DrPixlSkyDome::renderColorBackground(mm::Vec4 const& color) {
    DrShdDataList* list = m_drMan->m_shdMan->m_dataList;
    DrShdDataObj* obj = list->getPostShdObj(0x12);
    obj->setDeclarationIdx(obj->getDeclarationOfs("DEB_SKY_VISIBILITY"), 2);
    obj->setDeclarationIdx(obj->getDeclarationOfs("DEB_SKY_AMBIENT"), 1);
    obj->setDeclarationIdx(obj->getDeclarationOfs("OUTPUT_VELOCITY"), 2);
    DrCalcViewWork* viewWork = m_drMan->m_calcMan->m_pViewWork;
    DrAPGxType::setupStencilTest(1, 0, 2, 0, 0, 0, 2, 0, 0, 0);
    DrAPGxType::setupBlend(0);
    list->bindShdVertex();
    obj->setupShader(0u);
    grlib::CGLibUniformEtcUtility uniform(obj);
    uniform.setUseUniformBlock("U_POST");
    unsigned int projOfs = uniform.m_pDecShader->getCurrentShader().getUniformBlockValOfs(uniform.m_location, "proj");
    unsigned int colorOfs =
        uniform.m_pDecShader->getCurrentShader().getUniformBlockValOfs(uniform.m_location, "cSkyAmbient");
    uniform.setMat44SetMat44(projOfs, viewWork->m_godRayProj);
    uniform.setF32SetVec4(colorOfs, &color.x);
    uniform.updateData();
    uniform.setUniformBlock();
    list->renderQuads();
}

// lbl_7100C33A98 on SW2 (0x28 bytes, .rodata; the name is a placeholder). SW1's compiler folds every lookup into
// the bit mask 0x27200 (the entries with m_dbl set), so SW1 keeps no copy.
const PixlObjInfo DrPixlMan::s_pixlObjInfo[20] = {
    {1, false}, {1, false}, {1, false}, {1, false}, {1, false}, {1, false}, {1, false}, {1, false}, {1, false},
    {1, true},  {1, false}, {1, false}, {1, true},  {1, true},  {1, true},  {1, false}, {1, false}, {1, true},
    {1, false}, {0, false},
};

grlib::CGLibRenderTarget* DrPixlMan::getPixlObj(int index) {
    bool dbl = s_pixlObjInfo[(unsigned int)index].m_dbl;
    wkPixlManRes* tbl = m_objTbl;
    if (dbl) {
        return tbl->m_obj[index][DrMan::s_nDblIdx];
    }
    return tbl->m_obj[index][0];
}

void DrPixlMan::setupCate(int cate) {
    m_objTbl = &m_cate[cate];
    m_cateIdx = cate;
}

grlib::CGLibRenderTarget* DrPixlMan::getDeactivePixlObj(int index) {
    if (s_pixlObjInfo[(unsigned int)index].m_dbl) {
        return m_objTbl->m_obj[index][DrMan::s_nDblIdx ^ 1];
    }
    return nullptr;
}

grlib::CGLibRenderTarget* DrPixlMan::getSpecIBLObj() {
    DrMan* drMan = m_drMan;
    int index = drMan->m_postParm[drMan->m_postParmIdx]->m_iblSel ? 9 : 11;
    return drMan->m_pixlMan->getPixlObj(index);
}

grlib::CGLibRenderTarget* DrPixlMan::getDiffIBLObj() {
    DrMan* drMan = m_drMan;
    int index = drMan->m_postParm[drMan->m_postParmIdx]->m_iblSel ? 14 : 10;
    return drMan->m_pixlMan->getPixlObj(index);
}


}  // namespace ml
