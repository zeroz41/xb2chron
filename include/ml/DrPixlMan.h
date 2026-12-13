#ifndef ML_DRPIXLMAN_H
#define ML_DRPIXLMAN_H

#include "grlib/CGLibRenderTarget.h"
#include "ml/DrPixlRenderTarget.h"
#include "ml/DrPixlPostObj.h"

namespace grlib { class CGLibTextureBuffer; }
namespace mm { class Vec2; }
namespace ml { class DrPixlDeferred; }
namespace ml { class DrPixlPostMan; }
namespace ml { class DrMan; }
namespace ml { class DrPixlRenderTarget; }
namespace ml { class DrPixlShadowObj; }
namespace ml { class DrPixlOccQuery; }
namespace ml { class DrPixlShadowCacheMan; }
namespace ml { class DrPixlShadowMan; }
namespace grlib { class CGLibDblUniformBlock; }

namespace ml {
// Switch 2 only: DrPixlMan::m_upscale, 0x58 bytes (createColorBuffer news it, constructor fn_710083F1D0;
// releaseColorBuffer frees it through fn_710083F410). It renders at a lower resolution and scales to
// DrPixlMan::m_outputWidth/Height, with a Halton(2,3) sub-pixel jitter (fn_710083F660, DrCalcViewWork::begin) indexed
// by m_jitterIdx modulo m_jitterNum. No vtable, no strings: the class and field names are not the original's.
class DrPixlPostObjUpscale : public DrPixlPostObj {
public:
    // fn_710083F1D0 (createColorBuffer news 0x58 bytes and calls it)
    DrPixlPostObjUpscale(DrMan* drMan, DrPixlMan* pixlMan, DrPixlPostMan* postMan);
    // fn_710083F410: releaseColorBuffer calls it on m_upscale before operator delete(p, 0x58)
    ~DrPixlPostObjUpscale();
    // resizes m_target when the render or output size changed (sets m_resized); the argument is not read
    void fn_710083F280(int);
    // afterUpdate (mode 0): requests the upscale pass for this frame
    void fn_710083F450();
    // fn_710084D250 (DrPixlMan): keeps the 0x904 setting in m_reserved18, hands 0/1 to the DLSS network
    // (CGLibSystemContext::fn_71008EAC00) and asks for a resize
    void fn_710083F710(unsigned int value);
    // fn_710084D250: hands 1..5 (else 0) to CGLibSystemContext::fn_71008EAC10 and asks for a resize
    void fn_710083F760(unsigned int value);
    // fn_710084D250: sets m_mode and asks for a resize
    void fn_710083F7B0(int mode);
    // fn_710084D250: sets m_reserved20
    void fn_710083F7C0(int value);
    // DrPixlPostMan::render: the upscale pass while m_requested is set (fn_710083F540, then fn_710083F7D0 for
    // modes 1..3), then the main render target; steps m_jitterIdx
    void fn_710083F460();
    // fn_710083F460: hands the frame's targets and jitter to CGLibSystemContext::fn_71008EAC20
    void fn_710083F540();
    // DrCalcViewWork::begin: the Halton(2,3) sub-pixel jitter of m_jitterIdx + 1, centred (-0.5..0.5)
    mm::Vec2 fn_710083F660() const;
    // fn_710083F460 (modes 1..3): the viewport and the scale pass (CGLibSystemContext::fn_71008EA960)
    void fn_710083F7D0();
    // modes 1..3 scale to DrPixlMan::m_outputWidth/Height (the name is not the original's)
    bool isScaleMode() const { return m_mode >= 1 && m_mode <= 3; }

    // the render size the constructor starts from: CGLibSystemContext::DLSS_OUTPUT_WIDTH/HEIGHT, copied by this
    // unit's static initializer; DrPixlMemMan::setupMemBuff reads the height (proposed names, lbl_71011C4210/4214)
    static unsigned int s_initWidth;
    static unsigned int s_initHeight;

    int m_reserved18;  // 0x18, the constructor clears it (the name is not the original's)
    int m_mode;  // 0x1C, 1..3 scale to DrPixlMan::m_outputWidth/Height (2 also passes four DrPixlMan words)
    int m_reserved20;  // 0x20, the constructor clears it (the name is not the original's)
    DrPixlRenderTarget* m_target;  // 0x28, new'd by the constructor (0x3F0), deleted by fn_710083F410
    int m_srcWidth;  // 0x30, the render size m_target was last set up for
    int m_srcHeight;  // 0x34
    int m_dstWidth;  // 0x38, the output size m_target was last set up for
    int m_dstHeight;  // 0x3C
    bool m_resized;  // 0x40, fn_710083F280 sets it, the render pass (fn_710083F460) clears it
    int m_reserved44[2];  // 0x44, cleared with m_resized (the name is not the original's)
    int m_jitterIdx;  // 0x4C, the render pass steps it modulo m_jitterNum
    int m_jitterNum;  // 0x50, 0x10
    bool m_requested;  // 0x54, fn_710083F450 sets it, the render pass clears it
};

// DrPixlMan::m_objTbl: getPixlObj(i) reads entry i (two pointers per entry, the second double-buffered); the
// entries DrMdoSetup reads by name are below. The type and field names are not the original's.
// DrPixlMan::setupCate points m_objTbl at one of four entries 0x1F8 bytes apart from DrPixlMan+0x10.
// The table is really 0x10-byte entries of two object pointers (getPixlObj(i): entry i, the second pointer for the
// double-buffered entries 17, 20, 21, 22, 25 by DrMan::s_nDblIdx); the fields below name what callers read.
struct wkPixlManRes {
  union {
    // getPixlObj(i): entry i; the double-buffered entries (9, 12, 13, 14, 17) by DrMan::s_nDblIdx
    grlib::CGLibRenderTarget* m_obj[31][2];
    struct {
    grlib::CGLibRenderTarget* m_gBuff[5][2];  // 0x0, refractionGBuffInvalidate invalidates [i][0]
    unsigned char pad_50[0xD0];
    grlib::CGLibRenderTarget* m_responsiveAAMask;  // 0x120, getResponsiveAAMask
    unsigned char pad_128[0x8];
    // 0x130: changeColorBuff swaps m_hdrBuff[0] between this and m_hdrBuff[1] (the name is not the original's)
    DrPixlRenderTarget* m_colorBuff;
    DrPixlRenderTarget* m_hdrBuff[2];  // 0x138, changeHDRBuff
    grlib::CGLibRenderTarget* m_backFaceDepth;  // 0x148, getBackFaceDepthTexture
    // SW2 has 0x10 fewer bytes here and 0x20 more after m_toneMapVal (displayUpdate reads m_deferred at 0x160,
    // lastRender m_shadowMan at 0x168, depCheckBegin m_depth at 0x1C0, the constructor m_toneMapVal[1] at 0x17C)
    unsigned char pad_150[0x10];
    DrPixlDeferred* m_deferred;  // 0x170
    DrPixlShadowMan* m_shadowMan;  // 0x178, the light objects release their shadow through it (the name is not the original's)
    DrPixlPostMan* m_postMan;  // 0x180
    // 0x188, DrPixlPostObjToneMap::updateByCompute stores the three; the constructor sets [1] = 1 (name inferred)
    float m_toneMapVal[3];
    unsigned char pad_194[0x8];
    // 0x18C (SW2), DrPixlPostObjToneMap::updateByCompute derives it from m_toneMapVal[0] and the post parameter's
    // limits; DrCalcViewWork::unistatic_etcParm sends it to the shader (the name is not the original's)
    float m_toneMapAdapt;
    unsigned char pad_190[0x30];
    // 0x1A0, getDepthObj: by DrMan::s_nDblIdx; selectZprepassRenderTarget registers its depth buffer (+0x120)
    grlib::CGLibDepthTarget* m_depth[2];
    // 0x1B0, depCheckBegin(false) makes it the render target (name inferred)
    grlib::CGLibDepthTarget* m_depthCheck;
    // 0x1B8, selectLightRenderTarget registers its depth buffer (name inferred)
    grlib::CGLibDepthTarget* m_lightDepth;
    // 0x1C0, DrPixlPostObjUnbranchToDepth::renderQuater makes it the render target (name inferred)
    grlib::CGLibDepthTarget* m_quaterDepth;
    // SW2: 8 more bytes (renderEnd reads m_capture at 0x1F8, updateShadowDisplayList m_flags at 0x200; setupCate's
    // stride is 0x220)
    unsigned char pad_1C8[0x10];
    // 0x1D0, renderEnd invalidates its colour; resetColorBuff(true) creates it, (false) deletes it
    DrPixlRenderTarget* m_capture;
    unsigned int m_flags;  // 0x1D8, updateShadowDisplayList clears 0x20
    unsigned char pad_1DC[0x1C];
    };
  };
};

// One entry per DrPixlMan object index (wkPixlManRes::m_obj): getPixlObj/getDeactivePixlObj test m_dbl (the
// double-buffered entries). The type, field and table names are placeholders; byte 0 is 1 except in the last entry.
struct PixlObjInfo {
    unsigned char pad_0;
    bool m_dbl;  // 0x1, name inferred
};

// DrMan's pixel manager (DrMan::m_pixlMan). Only what DrMdoSetup's texture callbacks read is known; the field
// names are not the original's. The capture and movie fields are read by DrMdoSetup::varStTex_Capture*/Movie*.
class DrPixlMan {
public:
    DrPixlMan(DrMan* drMan);
    ~DrPixlMan();
    void createColorBuffer();
    void resetColorBuff(bool);
    void calcColorBuffer(wkPixlManRes* res, float, float, float, float);
    void beforUpdate(int);
    void afterUpdate(int);
    void fastDeferredRender();
    void debugGBuffRender();
    static DrPixlMan* get();
    // lbl_7100C33A98 (0x28 bytes, .rodata; the name and the owner are placeholders). External, not a file static:
    // getPixlObj and its inlined copies load its address from the GOT (slot 0x7100E708F0); the adjacent
    // adrp+add users (getDeactivePixlObj, createColorBuffer) are the linker's relaxation of the same GOT access.
    static const PixlObjInfo s_pixlObjInfo[20];
    void releaseColorBuffer();
    void occRenderEnd();
    void depCheckEnd();
    void debugRenderCube(const grlib::CGLibTextureBuffer& tex, unsigned int face, unsigned int mip, bool, int x, int y,
                         int width, int height, bool, float scale);
    void callFgShadowCacheUpdate();
    void debugRender(const grlib::CGLibTextureBuffer& tex, int x, int y, int width, int height, bool, bool, float scale,
                     bool);
    void setMainSRGBRenderTarget();
    void resetRenderTarget();
    // SW2 only (0x710084D250; DrMan's constructor and beginSetup pass DrMan::m_pixlSetupFlag/m_pixlSetupValue): the
    // upscale settings. DLSS off (m_upscaleDlss), quality 2 while the flag is set else 5 (m_upscaleQuality), and the
    // scale mode by the value (0: 0.5, 1: 0.333334, 2: mode 3 at 0.485, m_upscaleMode/m_upscaleRate); quality modes
    // 1, 4 and 5 (DrMan::m_qualityMode) take mode 1. Each change is handed to m_upscale when it exists.
    // (body not matched yet: session63 lane a17 wip/DrPixlMan_ctor_250_occd.cpp)
    void fn_710084D250(bool flag, unsigned short mode);
    void alphaRenderTarget();
    void setMainRenderTarget();
    void setupGodRay();
    void endGBuffRenderTarget();
    void depCheckBegin(bool useDepth);
    void occRenderBegin(bool useDepth);
    // updates every used occlusion query and gives the finished ones back to the pool
    void lastUpdate();
    void renderRefractionEnd();
    void selectZprepassRenderTarget();
    void thicknessFirstBegin();
    void callShadowCacheVariance();
    void fastRender();
    void lastRender();
    void debugReductionRender();
    void pixelEndMode();
    void setShadowDirRenderTarget(int index);
    void setupShadowUnifrom(int index);
    void selectGBuffRenderTarget();
    void selectLightRenderTarget();
    void selectSubtractLightRenderTarget();
    void skyRenderTarget();
    // true when the post manager's refraction is on (m_flags 0x200000); begins its query when it has one
    bool renderRefractionBegin();
    // true when it switched the render target (alphaRenderTarget/skyGodRayRenderTarget then set the main viewport)
    bool selectGBuffRenderTarget(unsigned int target);
    void setMainViewPort();
    void skyGodRayRenderTarget();
    void shadowDirEnd();
    grlib::CGLibRenderTarget* getResponsiveAAMask();
    void displayUpdate();
    void thicknessFirstEnd();
    void endGlobalIBLIndexRenderTarget();
    void changeColorBuff();
    void refractionGBuffInvalidate();
    void lastDeferredRender();
    void renderEnd(int);
    void renderRefractionMap(bool useTarget, bool useHalfTarget);
    void renderSkyDome();
    void renderSkyGodRay();
    bool isRefractionMap();
    void lastCapRender();
    grlib::CGLibDepthTarget* getDepthObj();
    void changeHDRBuff(DrPixlRenderTarget* target);
    void setShadowObj(DrPixlShadowObj* obj);
    void updateShadowDisplayList();
    void shadowDirBegin();
    grlib::CGLibRenderTarget* getPixlObj(int index);
    grlib::CGLibTextureBuffer* getDammyTexObj();       // reads m_dammyObj's texture
    grlib::CGLibTextureBuffer* getDammyWhiteTexObj();  // reads m_dammyWhiteObj's texture
    grlib::CGLibRenderTarget* getBackFaceDepthTexture();
    grlib::CGLibRenderTarget* getDiffIBLObj();
    grlib::CGLibRenderTarget* getSpecIBLObj();
    grlib::CGLibRenderTarget* getDeactivePixlObj(int index);
    void setupCate(int cate);
    void renderDownBaseColor();
    void offScreenAlphaRender();
    void debugIlluminanceRender();
    void toneMapRender(bool depth);
    void gammaRender(bool depth);
    void captureMainFrameBuffer(grlib::CGLibTextureBuffer* tex, unsigned int width, unsigned int height);

    float m_rate;  // 0x0, the constructor sets 1.0f; no reader in this unit is known (name inferred)
    unsigned char pad_4[0x4];
    DrMan* m_drMan;  // 0x8, shadowDirBegin reaches DrMan::m_apCache through it
    // 0x10, one table per category; setupCate points m_objTbl at one. varStTex_Capture* read
    // m_cate[0..3].m_capture (main, 1, 2, 3).
    wkPixlManRes m_cate[4];
    wkPixlManRes* m_objTbl;  // 0x7F0
    DrPixlOccQuery* m_occQuery;  // 0x7F8, DrPixlSkyDome::godRayRender passes it to DrResUseQueryObj::begin
    DrPixlShadowCacheMan* m_shadowCacheMan;  // 0x800, fastRender calls shadowCacheRender on it
    grlib::CGLibTextureBuffer* m_movieTex[4];  // 0x808
    bool m_movieFilter[4];  // 0x828, true: varStTex_Movie* sample with filter mode 1, else 0
    grlib::CGLibRenderTarget* m_dammyObj;  // 0x830, getDammyTexObj
    grlib::CGLibRenderTarget* m_dammyWhiteObj;  // 0x838, getDammyWhiteTexObj
    bool m_clearTarget;  // 0x840, renderBegin clears the targets once while set; releaseColorBuffer sets it
    unsigned char pad_841[0x7];
    DrPixlShadowObj* m_shadowObj;  // 0x848, setShadowObj
    grlib::CGLibDblUniformBlock* m_shadowUniform;  // 0x850, setShadowObj: the object's uniform block
    int m_renderTarget;  // 0x858, resetRenderTarget clears it
    int m_renderTargetSub;  // 0x85C, cleared and set together with m_renderTarget (name inferred)
    int m_cateIdx;  // 0x860, setupCate stores the category (name inferred)
    // SW2: m_cate grows to 0x880 (the constructor's memset), so the fields above sit 0xA0 later (m_cateIdx at 0x900);
    // the constructor also sets fields at 0x904..0x92C. sizeof 0x930: DrMan's constructor news it and its
    // destructor deletes it with that size
    // 0x904..0x90C, 0x928: fn_710084D250's settings, each handed to m_upscale when it changes (the names are not the
    // original's)
    int m_upscaleDlss;  // 0x904, cleared and handed to DrPixlPostObjUpscale::fn_710083F710
    int m_upscaleQuality;  // 0x908, 2 or 5, handed to DrPixlPostObjUpscale::fn_710083F760
    int m_upscaleMode;  // 0x90C, 0, 1 or 3, handed to DrPixlPostObjUpscale::fn_710083F7B0
    int m_upscaleType;  // 0x910, the upscale pass (fn_710083F7D0) passes it on and tests it for 7 (name inferred)
    int m_outputWidth;  // 0x914, the constructor sets 3200; DrPixlPostObjUpscale scales to it (name inferred)
    int m_outputHeight;  // 0x918, the constructor sets 1800
    DrPixlPostObjUpscale* m_upscale;  // 0x920, SW2 only (see the class)
    // 0x928: the render scale of m_upscaleMode (the constructor sets 0.5); DrPixlPostObjDepthofField::renderDofPass
    // scales by it instead of 0.5 while m_upscale exists (the name is not the original's)
    float m_upscaleRate;
    // 0x92C: the constructor and createColorBuffer (before it makes m_upscale) clear it; no reader is known yet (the
    // name is not the original's)
    int m_upscaleReserved;
};
}  // namespace ml

#endif
