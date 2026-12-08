#ifndef ML_DRPIXLMAN_H
#define ML_DRPIXLMAN_H

#include "grlib/CGLibRenderTarget.h"
#include "ml/DrPixlRenderTarget.h"

namespace grlib { class CGLibTextureBuffer; }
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
    unsigned char pad_194[0x3C];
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
    // SW2: m_cate grows to 0x880 (the constructor's memset), so the fields above sit 0xA0 later; the constructor also
    // sets fields at 0x904..0x92C, and varStTex_Capture4 (fn_7100834890, s_pStaticTexture's slot) reads m_capture4 at
    // 0xA88
    unsigned char pad_864[0x184];
    grlib::CGLibRenderTarget* m_capture4;  // 0x9C0
};
}  // namespace ml

#endif
