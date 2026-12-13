#ifndef CLASSES_ML_DRMAN_H
#define CLASSES_ML_DRMAN_H

#include "mtl/AllocHandle.h"
#include "classes/ml/IWorkBackground.h"
#include "mm/Vec3.h"
#include "classes/ml/IDrDrawWorkInfo.h"
#include "classes/ml/threadval.h"
#include "classes/ml/DrMemHandleAllocator.h"

namespace cloud { class CloudMan; }
namespace grlib { class CGLibTextureBuffer; }
namespace ml { class DrAPCache; }
namespace ml { enum FILE_PRIO : int; }
namespace ml { class DrResFilterData; }
namespace ml { class DrPixlTileParm; }
namespace ml { class DrPixlMdlSampler; }
namespace ml { class DrCalcMan; }
namespace ml { class DrShdMan; }
namespace ml { class DrLightMan; }
namespace ml { class DrFogMan; }
namespace ml { class DrGlobalIBLMan; }
namespace ml { class DrIBLMan; }
namespace ml { class DrCalcTexStreamMan; }
namespace ml { class DrCalcGpuCost; }
namespace ml { class DrPixlMemMan; }
namespace ml { class DrIniSys; }
namespace ml { class DrIrrVolMan; }
namespace ml { class DrPixlMan; }
namespace ml { class DrMdlMan; }
namespace ml { class DrPixlPostParm; }
namespace ml { class IDrDrawCallback; }
namespace ml { class WinProc; }
namespace ml { class CriticalSection; }
namespace ml { class Scn; }

namespace ml {
// what ScnRenderDrSysParmAcc::createAddRenderView builds from a ScnRenderDrViewCtrl; createAddRenderSystem copies
// its 0x38 bytes into the double-buffered list (the field names are not the original's: each is named after the
// ScnRenderDrViewCtrl field it is built from)
struct DR_VIEW_PARAM {
    unsigned int m_width;
    unsigned int m_height;
    int m_viewNo;  // the view's render system index (ScnRenderDrViewCtrl::m_viewIndex + 1)
    bool m_clear;
    bool m_flagA;
    bool m_flagB;
    float* m_color;
    bool* m_isReady;
    float* m_scaleX;
    float* m_scaleY;
    grlib::CGLibTextureBuffer** m_texture;
};
class DrEnvironmentMan;

// a texture a scene's models are drawn with (ScnRenderDrSysParmAcc::setModelTexture builds it; the field names are
// not the original's)
struct DR_MODEL_TEXTURE {
    grlib::CGLibTextureBuffer* m_texture;
    bool m_enable;
};

// table 0x7100B7ABB0
class DrMan : public ::ml::IWorkBackground {
public:
    // ScnRenderDrSys::thDrSysInitialize news it (0x1E30 bytes) with the scene's handle
    DrMan(Scn* scn);
    virtual ~DrMan();  // slot 0 (0x71007CDA70)
    virtual void bkgHomeMenu(bool);  // slot 2

    // both read s_pTop
    static DrMan* getIns();
    void blurCallBackRender();
    // 2.0.0's symbols name it. What it does: sets the byte at 0x1CC0 + s_nDblStockIdx to 1 (a double-buffered bool
    // flag).
    void weatherFrmEnd();
    // 2.0.0's symbols name it. A member: `this` is the DrMan (ScnRenderDrSysParmAcc::isSeamMapOn passes its
    // m_drMan), its code is in the DrMan unit. What it does: returns the byte at 0x1DBC + s_nDblStockIdx (a
    // double-buffered bool flag).
    bool isSeamMapOn() const;
    // 2.0.0's symbols name it. What it does: returns the byte at 0x1CC0 + s_nDblIdx != 0 (the flag weatherFrmEnd sets).
    bool isWeatherFrmEnd();
    // 2.0.0's symbols name it. What it does: sets the byte at 0x1DBC + s_nDblIdx to 1 (the flag isSeamMapOn reads).
    void setSeamMapOn();
    static CriticalSection* getCriticalSection();
    bool isTemporalUPSToGlobalIBL() const;
    void setAllMiddelTexStmChk(bool check);
    void setAlphaRenderTarget();
    static DrMan* get();
    static bool isSRGBMode();
    static bool isFogSRGB();

    void begin();
    void end();
    bool loopCnt();
    void apply(int);
    void render(int);
    void beginSetup();
    void reloadUpdate();
    void applyView(int);
    void renderView(int);
    void GBuffRender();
    void tail();
    // Switch 2: ScnRenderDrSys::fn_71007B02E0 calls it; it hands the object at 0x5D8 to fn_71007D8420 (1.0.0's tail
    // began with m_texStream's jobWait; Switch 2's tail no longer does). The name is not known
    void fn_71007D2220();
    // Switch 2 (0x71007D26B0, called by fn_71008442E0): stores the flag in m_shadowDirUniformOn
    void fn_71007D26B0(bool on);
    // Switch 2 (0x71007D2750, 0x71007D2760): return the ints at 0x1F30 and 0x1F38 (DrCalcViewWork's
    // fn_71007DC660/fn_71007DC930/fn_71007DF2B0 and fn_71007DE660/fn_71007DF930 read them)
    int fn_71007D2750() const;
    int fn_71007D2760() const;
    // Switch 2 (0x71007D2840, DrMdoCtlSeam::calcBegin and fn_71007D8AE0 call it): sets m_seamCalcReq[s_nDblIdx]
    void fn_71007D2840();
    void setCallBack(IDrDrawCallback* callback);
    void releaseCallBack(IDrDrawCallback* callback);
    void openPixelDebugWindow(WinProc* proc);
    void openHistgramDebugWindow(WinProc* proc);
    void setTimeVal(float time);
    void setAutoReduction(bool enable);
    void setGlobalWind(const mm::Vec3& power);
    const mm::Vec3& getGlobalWind() const;
    bool isIBLHalfRes() const;
    void setSeamMapStmOk(bool ok);
    // SW2 takes a flag: set, the shadow cache variance is requested for the next frame (m_shadowCacheReq) instead
    // of at once (ScnRenderDrSysParmAcc::setSelectIdDisp and DrResMdoInstPartsObj's constructor pass true)
    void setGblIdx(int index, bool defer);
    void offGblIdx(int index, bool defer);
    bool isAllMiddelTexStmChk() const;
    bool isSeamMapStmOk() const;
    bool isIBLSkip() const;
    void createAddRenderSystem(DR_VIEW_PARAM* param);
    void deleteAddRenderSystem(unsigned int index);
    void setModelTexture(DR_MODEL_TEXTURE* texture, unsigned int slot);
    void resetModelTexture(unsigned int slot);

    static int s_nDblIdx;
    static int s_nDblStockIdx;
    static DrMan* s_pTop;
    static int s_nDblNowIdx;
    static int s_nDblMemIdx;
    // tail steps it 0, 1, 2, 0 (a triple-buffer index)
    static int s_nTriNowIdx;
    // lbl_71011C40AC: Switch 2's tail steps it mod 2 at 30 fps, else mod 3; DrMdlObj::setAlpha/getAlpha index the
    // three-slot buffers by it where Switch 1 used s_nDblStockIdx (the name is not the original's)
    static int s_nTriStockIdx;
    // lbl_71011C40B0: Switch 2's tail sets it to the slot after s_nTriStockIdx (1 - it at 30 fps, else + 1 mod 3);
    // the triple-buffered flags are read by it where Switch 1 read them by s_nDblIdx (DrResQueryObj::begin,
    // DrResMdoVtxMeshObj::updateInit, DrGpuCheckObj::isDeleteCall; the name is not the original's)
    static int s_nTriIdx;
    static bool s_bSRGBMode;
    static bool s_bFogSRGB;

    // 0x8: the constructor creates it (0x1FB4000 bytes) from the product memory and the other heaps inside it; the
    // destructor erases it last (the name is not the original's)
    mtl::ALLOC_HANDLE m_topHandle;
    // 0xC, DrMdoZSortMan's constructor allocates its buckets from it (the name is not the original's)
    mtl::ALLOC_HANDLE m_workHandle;
    mtl::ALLOC_HANDLE m_resHandle;      // 0x10, DrResMpfSampler news its samplers from it (the name is not the original's)
    mtl::ALLOC_HANDLE m_allocHandle;    // 0x14, DrResOccUniformObj/DrResEtcUniformObj allocate from it (the name is not the original's)
    // 0x18: the constructor creates it (0x180000 bytes) inside m_topHandle; no user known (the name is not the
    // original's)
    mtl::ALLOC_HANDLE m_subHandle;
    // 0x1C, DrShdLgtMan::reloadShader reads its shader file into it (the name is not the original's)
    mtl::ALLOC_HANDLE m_fileHandle;
    // 0x20, DrPixlOccQuery's constructor allocates its query pool from it (the name is not the original's)
    mtl::ALLOC_HANDLE m_queryHandle;
    // 0x24: the constructor clears it with m_queryHandle (one 64-bit store); no reader known (the name is not the
    // original's)
    int m_reserved24;
    // 0x28: the constructor installs DrMemHandleAllocator's table in all four (0x28, 0x38, 0x48, 0x58);
    // DrShdLgtGlobalIBL's view lists take their nodes from [1] (the name is not the original's)
    DrMemHandleAllocator m_memAllocator[4];
    Scn* m_scn;  // 0x68: the constructor's argument (the name is not the original's)
    DrIniSys* m_iniSys;                 // the constructor makes it (0x1BA0 bytes)
    DrPixlMan* m_pixlMan;               // 0x78, DrMdoSetup::varStTex_* call DrPixlMan methods on it (the name is not the original's)
    DrShdMan* m_shdMan;                 // 0x80, DrMdoSetup::uniformBlock_Bone/Cluster* read it (the name is not the original's)
    DrMdlMan* m_mdlMan;                 // 0x88, DrCreator's model calls go to it
    // 0x90: tail calls its tail, the destructor deletes it (the name is not the original's)
    DrIrrVolMan* m_irrVolMan;
    DrResFilterData* m_filterData;  // 0x98, DrIniSys::loadFilterLutTexture hands it the filter LUT (name inferred)
    // one per view: DrCreator::createClipObj takes the view's clip manager from it (the name is not the original's)
    DrCalcMan* m_viewCalcMan[4];        // 0xA0
    // one per view: ScnObjLightDrSys's constructor releases the view's fast light with it (the name is not the
    // original's)
    DrLightMan* m_viewLightMan[4];      // 0xC0
    // one per view: the destructor deletes them with ~DrFogMan; end makes [0] the current one (the name is not the
    // original's)
    DrFogMan* m_viewFogMan[4];          // 0xE0
    // the constructor makes one per view (index 0 here), after the DrLightMan/DrFogMan it is built from
    DrEnvironmentMan* m_envMan[4];
    DrPixlPostParm* m_postParm[4];      // the constructor makes them; ScnRenderDrSysParmAcc takes one per view
    // 0x140: one per view; begin updates each one set, applyView the view's (the name is not the original's)
    DrIBLMan* m_viewIBLMan[4];
    // one per view: ScnObjIBLDr makes and releases its IBL pack with it (the name is not the original's)
    DrGlobalIBLMan* m_iblMan[4];        // 0x160
    // 0x180: DrMdoCtlSeamAll::callRenderSeamAll brackets the seam mpf display list with its begin/end (the name is
    // not the original's)
    DrPixlTileParm* m_tileParm;
    // 0x188: DrMdoSamplerMan::begin sets its samplers up when update reports a change (the name is not the original's)
    DrPixlMdlSampler* m_pMdlSampler;
    // 0x190: by s_nDblStockIdx: the views createAddRenderSystem queued (the names are not the original's)
    DR_VIEW_PARAM m_addViewParam[2][4];
    int m_addViewNum[2];                // 0x350
    // 0x358: by s_nDblStockIdx: the view indices deleteAddRenderSystem queued (the names are not the original's)
    unsigned int m_delViewIdx[2][4];
    int m_delViewNum[2];                // 0x378
    unsigned char pad_380[0x30];
    int m_reserved3B0;  // 0x3B0: the constructor clears it; no reader known (the name is not the original's)
    unsigned char pad_3B4[0x4];
    // 0x3B8: by s_nDblStockIdx, then slot: setModelTexture/resetModelTexture write it (the name is not the original's)
    DR_MODEL_TEXTURE m_modelTexture[2][4];
    // 0x438: by s_nDblStockIdx, a bit per slot setModelTexture/resetModelTexture changed (the name is not the
    // original's)
    unsigned int m_modelTextureReq[2];
    // 0x440: one 0x40-byte record per view (the type and names are not the original's). The constructor points
    // m_curViewInfo at [0] and stores the main screen size in it; DrPixlMan::setMainViewPort makes the viewport from
    // that size. DrShdLgtGlobalIBL::update updates a view other than 0 only when bit 0 of its byte 0x38 is set.
    struct ViewInfo {
        unsigned char pad_0[0x18];
        int m_width;   // 0x18, DrAPGxType::getMainScreenSize
        int m_height;  // 0x1C
        // 0x20: the constructor copies the screen size here too; DrPixlMan::setMainRenderTarget's viewport uses it
        int m_renderWidth;
        int m_renderHeight;  // 0x24
        // 0x28: DrPixlPostObjCapture::update sizes its capture target from it (the names are not the original's)
        int m_captureWidth;
        int m_captureHeight;  // 0x2C
        // SW2 has 8 more bytes here: the constructor copies the screen size into 0x30/0x34 too, and stores at 0x38
        // and 0x3C what SW1 stores at 0x30 and 0x34; apply reads m_enable at 0x40 (record 0x48 bytes)
        unsigned char pad_30[0x10];
        unsigned int m_enable : 1;  // 0x38
        // render draws the enabled views without it first, then those with it (the name is not the original's)
        unsigned int m_renderLate : 1;
        unsigned int pad_38_bits : 30;  // unread so far; a 32-bit unit (render loads the word)
        unsigned char pad_3C[0x4];
    };
    ViewInfo m_viewInfo[4];
    // SW2: m_viewInfo ends at 0x560 (records of 0x48) and 8 more bytes come before m_calcMan (0x5A8, applyView)
    unsigned char pad_560[0x48];
    // the current view's DrCalcMan: beginSetup stores the one it makes at 0xA0 + index * 8 here too (the name is
    // not the original's)
    DrCalcMan* m_calcMan;               // 0x580
    DrLightMan* m_lightMan;             // 0x588, DrResMdoLight makes and releases its lights with it (the name is not the original's)
    DrFogMan* m_fogMan;                 // 0x590, the current view's (end sets m_viewFogMan[0]; the name is not the original's)
    // 0x598: the current view's DrEnvironmentMan (DrResMdoSeamWrkLight::setupWork makes its environment object with
    // it; the name is not the original's)
    DrEnvironmentMan* m_curEnvMan;
    // 0x5A0/0x5A8: the current view's m_viewIBLMan and m_iblMan; applyView updates them (the names are not the
    // original's)
    DrIBLMan* m_curIBLMan;
    DrGlobalIBLMan* m_curIBLGlobalMan;
    DrCalcTexStreamMan* m_texStreamMan;  // 0x5B0, DrStmReadCheck makes its stream lists with it (the name is not the original's)
    // 0x5B8: the current view's record in m_viewInfo (end resets it to [0]; the name is not the original's)
    ViewInfo* m_curViewInfo;
    DrAPCache* m_apCache;               // 0x5C0, DrMdoSetup::varStTex_* bind textures through it (the name is not the original's)
    // 0x5F0: the constructor makes it, the destructor deletes it (~DrCalcGpuCost, 0x48 bytes); setAutoReduction
    // writes its first byte (the name is not the original's)
    DrCalcGpuCost* m_gpuCost;
    // 0x5F8: the constructor makes it (0x480 bytes), the destructor deletes it (the name is not the original's)
    DrPixlMemMan* m_pixlMemMan;
    IDrDrawCallback* m_callBack[16];    // 0x5D8, setCallBack/releaseCallBack
    int m_callBackNum;                  // 0x658
    // SW2: m_callBackNum is at 0x680 and m_drawWorkInfo at 0x690 (applyView's base)
    unsigned char pad_684[0xC];
    // 0x660: one per view; DrResMdoSortCloud::alphaRender hands the one m_postParmIdx selects to
    // cloud::CloudMan::alphaRender (the name is not the original's)
    IDrDrawWorkInfo m_drawWorkInfo[4];
    // 0x1C60: DrPixlTileParm::update turns tiled caching on (table 1) while it is 0, and
    // DrPixlPostParm::getTMAASharpness then reads its second table (the name is not the original's)
    // 0x1D10: the constructor sets 1, then 0..5 from CGLibManager::fn_71008D9CD0/fn_71008D9CE0; DrPixlTileParm::update
    // turns tiled caching on (table 1) while it is 0, and DrPixlPostParm::getTMAASharpness then reads its second table
    // (the name is not the original's)
    int m_qualityMode;
    unsigned char pad_1C64[0xC];
    // the field names below are not the original's: each is named after the ScnRenderDrSys/ScnRenderDrSysParmAcc
    // setter that writes it. The m_reserved<offset> fields are written by the constructor only, as far as is known
    // (no reader found yet; the names are not the original's)
    mm::Vec3 m_seamMapReadPos;          // 0x1D20
    bool m_seamMapAddPosMode;           // 0x1D30
    unsigned char m_captureMode[2];     // 0x1D31, by s_nDblStockIdx: 1 on, 2 off
    unsigned char m_reserved1D33[3];
    unsigned char pad_1D36[0x2];
    // 0x1D38 (SW2): apply stores m_glbSpd times m_mdlSpd here; the constructor sets 1 (the name is not the original's)
    float m_scaledGlbSpd;
    float m_glbSpd;  // 0x1D3C (ScnRenderDrSys::setGlbSpd)
    float m_mpfWindRate;  // 0x1D40: apply sets m_mpfWindPower to m_glbSpd times it (the name is not the original's)
    // 0x1D44: DrMdoMpfMan::update scales its wind calculators' update by it (the name is not the original's)
    float m_mpfWindPower;
    // 0x1D48 (SW2 only): apply scales m_glbSpd and m_mpfWindPower by it; ScnRenderDrSysParmAcc::setMdlSpd sets it
    float m_mdlSpd;
    float m_gamma;                      // 0x1D4C, 2.2 at first
    int m_reserved1D50;
    int m_postParmIdx;                  // 0x1D54, DrMdoMat::matCall_OutLineVal reads m_postParm[this] (name inferred)
    unsigned int m_viewRenderSkip;      // 0x1D58, a bit per view
    int m_reserved1D5C;
    // 0x1D60, DrEnvironmentObjLgt::update copies it to its DrEnvironmentTime; a float: DrMdoAnim::calcAnim scales it
    // by 240 into a frame (name inferred)
    float m_hour;
    float m_reserved1D64[4];
    // 0x1D74: weatherFrmEnd (ScnRenderDrSysParmAcc::weatherFrmEnd's call) sets [s_nDblStockIdx], isWeatherFrmEnd reads
    // [s_nDblIdx] (the name is not the original's)
    // a byte, not a bool: isWeatherFrmEnd compares it with 0
    unsigned char m_weatherFrameReq[2];
    // 0x1D76 (SW2): setGblIdx/offGblIdx with their flag set [s_nDblStockIdx] in place of calling
    // DrPixlMan::callShadowCacheVariance (the name is not the original's)
    unsigned char m_shadowCacheReq[2];
    // 0x1D78 (SW2): fn_71007D26B0 (called by fn_71008442E0) stores its bool argument here
    // the constructor sets it to 1; fn_71007D2180 returns the pixel manager's shadow direction uniform only while it
    // is 1 (the name is not the original's)
    unsigned char m_shadowDirUniformOn;
    bool m_homeMenu;                    // 0x1D79 (SW2; SW1 0x1CC2), bkgHomeMenu(true) sets it
    bool m_autoResetScene;              // 0x1D7A (SW2): setAutoResetScene stores it, getSSRWithTrans reads it
    bool m_reserved1D7B;
    int m_reserved1D7C;
    bool m_reserved1D80;
    bool m_reserved1D81[4];
    unsigned char pad_1D85[0x3];
    unsigned long m_reserved1D88;
    float m_reserved1D90[5];
    int m_reserved1DA4[2];
    int m_reserved1DAC;
    float m_reserved1DB0[2];
    int m_reserved1DB8;
    int m_reserved1DBC;
    // 0x1DC0: while >= 1, DrMdoCtlSeamRead::wait*Stream also set bit 10 of a seam model's flags when its stream
    // ends without data (the name is not the original's)
    int m_seamReadErrMode;
    // 0x1DC4: the distance around a seam base map's box within which DrMdoCtlSeamBaseMap::readBaseModelCheck reads
    // it (DrMdoCtlSeamBaseMap::SEAM_BASEMAP_READ_DEN_CHECK instead while the seam flags' bit 7 is set); 0x1DC8,
    // 0x1DCC: readBaseMapCheck copies them to DrResMdoSeamWrkBase::SEAM_BASEMAP_VERTEX_CHECK and
    // SEAM_BASEMAP_VERTEX_MIDDLE (the names are not the original's)
    float m_seamBaseReadRange;
    float m_seamBaseVertexCheck;
    float m_seamBaseVertexMiddle;
    float m_reserved1DD0[3];
    float m_reserved1DDC;               // 0.998 at first
    // 0x1DE0 (SW2): the constructor clears it, the destructor gives it back with MemManager::deallocate (the name is
    // not the original's)
    void* m_freeBuf;
    // 0x1DE8 (SW2): the display-off bits, a threadval (table lbl_7100E50B20, 0xA0 bytes; its swap 0x71007D4E00 has
    // the template's tail at 0x78..0x9C) in place of SW1's pointer: readers (DrEnvironmentObjLgt::callback_Chk_*,
    // DrMdoCtlSeamInstMap::initInstMapParts) take the render copy's (0x1DF0) bits, setGblIdx/offGblIdx
    // (0x71007D24D0/0x71007D2530) the calculation copy's (0x1DF8). The constructor gives each of the six copies 0x400
    // zeroed bytes from m_fileHandle. The struct and names are not the original's
    struct DISP_OFF {
        unsigned int* m_bits;
    };
    threadval<DISP_OFF> m_dispOff;
    // 0x1E88: DrPixlPostParm::updateSpec applies the post parameters of this level when it changes: 1 turns most
    // effects off, 0 restores DrIniSys's, 2 and 3 adjust (name inferred)
    int m_specLv;
    unsigned char pad_1D2C[0x4];
    mm::Vec3 m_globalWind[2];           // 0x1E90, by s_nDblNowIdx (getGlobalWind)
    // 0x1EB0: ScnRenderDrSysParmAcc::setRenderTexMode stores its flag here (fw::CommonResource passes it); what reads
    // it is not known (the name is not the original's)
    int m_commonFlag;
    // 0x1EB4: 1 makes DrIniSys load the DLC toon gradients and filter LUT (the name is not the original's)
    int m_dlcShaderMode;
    int m_renderStop;  // 0x1EB8: render draws nothing while it is not 0 (the name is not the original's)
    bool m_reserved1EBC[15];
    unsigned char pad_1ECB[0x1];
    float m_reserved1ECC;               // 64 at first
    int m_reserved1ED0;
    int m_reserved1ED4;
    float m_reserved1ED8;               // 1 at first
    bool m_reserved1EDC;
    // 0x1EDD: DrMdoCtlSeamAll's render passes return at once while set (the name is not the original's)
    bool m_seamRenderOff;
    // 0x1EDE: applyView copies it to the view's IDrDrawWorkInfo::m_viewFlag (the name is not the original's)
    bool m_viewFlag;
    // 0x1EDF (SW2 only): applyView copies it to the view's IDrDrawWorkInfo::m_viewFlag2 (the name is not the
    // original's)
    bool m_viewFlag2;
    bool m_reserved1EE0[5];
    // 0x1EE5: DrMdlMan::shadowRender renders nothing while set (the name is not the original's)
    bool m_mdlShadowOff;
    // 0x1EE6: DrMdoCtlSeamBaseMap::callShadowMapRenderSeamBaseMap renders nothing while set (the name is not the
    // original's)
    bool m_seamBaseShadowOff;
    // 0x1EE7: DrMdoCtlSeamAll::occRender renders nothing while set (the name is not the original's)
    bool m_seamOccRenderOff;
    // 0x1EE8: DrMdoCtlSeamMpfMap::createMpfZPrePassDisplayList renders nothing while set (the name is not the
    // original's)
    bool m_seamMpfRenderOff;
    // 0x1EE9: DrMdoCtlSeamEnvMap's render passes draw nothing while set (the name is not the original's)
    bool m_seamEnvRenderOff;
    bool m_reserved1EEA[3];
    // 0x1EED: DrShdLgtHybrid::render skips the clustered lights' render while set (the name is not the original's)
    bool m_clusteredRenderOff;
    bool m_reserved1EEE[4];
    bool m_iblSkip;                     // 0x1EF2: isIBLSkip is true, isTemporalUPSToGlobalIBL false while set (name inferred)
    // 0x1EF3: DrPixlPostParm::updateSpec sets it at spec 1 and clears it at spec 0; the constructor sets it (the name
    // is not the original's)
    bool m_specLowOn;
    bool m_reserved1EF4[3];
    // 0x1EF7: DrMdlMan::shadowRender renders nothing while set (the name is not the original's)
    bool m_shadowRenderOff;
    bool m_mdlDblPause;
    // 0x1EF9: DrMdoMpfMan::update skips the wind calculators while set (the name is not the original's)
    bool m_mpfWindStop;
    bool m_reserved1EFA[10];
    bool m_reserved1F04[3];             // set at first
    bool m_reserved1F07[2];
    // 0x1F09: end copies it to the next byte (the names are not the original's)
    bool m_endFlagReq;
    bool m_endFlag;                     // 0x1F0A
    bool m_envColiSkip;  // 0x1F0B, DrEnvColiMan::update skips the collision test while set (the name is not the original's)
    // 0x1F0C (SW2): ScnRenderDrSysParmAcc::fn_71007B2780 stores it; FrameworkLauncher::mlthFnBuild clears it when
    // its build flags carry 0x400 (the name is not the original's)
    bool m_launchFlag400Off;
    // 0x1F0D, 0x1F14: the constructor hands them to the pixel manager's fn_710084D250 (the names are not the
    // original's)
    bool m_pixlSetupFlag;
    bool m_reserved1F0E;
    unsigned char pad_1F0F[0x1];
    short m_reserved1F10[2];
    unsigned short m_pixlSetupValue;
    unsigned char pad_1F16[0x2];
    int m_reserved1F18;
    // 0x1F1C (SW2): two flags; DrMdoCtlSeamAll's destructor clears both and the constructor zeroes them with one
    // halfword store (the name is not the original's)
    bool m_seamAllFlag[2];
    // 0x1F1E (SW2): the post effects' quarter-size buffers are half size while set (DrPixlPostObjTSSAO::resetColorBuff,
    // DrPixlPostObjSSR::resetColorBuff); DrPixlPostObjTSSAO::render_afterTemporal then skips passUpScaleToMiddle and
    // fn_7100869250 hands out m_ssaoBuff instead of m_outBuff (the name is not the original's)
    bool m_postHalfRes;
    bool m_reserved1F1F;
    // 0x1F20 (SW2): DrPixlMan::getDepthObj picks the depth target by s_nDblIdx while set, else the first (the name
    // is not the original's)
    bool m_dblDepth;
    bool m_reserved1F21;
    short m_reserved1F22;
    bool m_reserved1F24;
    unsigned char pad_1F25[0x3];
    // 0x1F28 (SW2): DrResMdoSeamRead::read passes it as the stream's priority; the constructor sets 11
    FILE_PRIO m_seamReadPrio;
    int m_reserved1F2C;
    int m_viewWorkValue0;  // 0x1F30, fn_71007D2750 returns it (the name is not the original's)
    int m_reserved1F34;
    int m_viewWorkValue1;  // 0x1F38, fn_71007D2760 returns it (the name is not the original's)
    bool m_allMiddelTexStmChk[2];       // 0x1F3C, by s_nDblStockIdx
    bool m_seamMapStmOk[2];             // 0x1F3E, setSeamMapStmOk writes [s_nDblIdx]
    // 0x1F40: setSeamMapOn (DrMdoCtlSeam::calcBegin's call) sets [s_nDblIdx], isSeamMapOn reads [s_nDblStockIdx]
    // (the name is not the original's)
    bool m_seamCalc[2];
    // 0x1F42: by s_nDblIdx, fn_71007D2840 sets it like setSeamMapOn sets m_seamCalc (the name is not the original's)
    bool m_seamCalcReq[2];
    bool m_cameraLight;                 // 0x1F44
    unsigned char pad_1F45[0x3];
    // 0x1F48: DrShdLgtHybrid renders the tile-based lights for 0, the clustered ones for 1, none otherwise (the name
    // is not the original's)
    int m_shdLgtType;
    int m_reserved1F4C;
    short m_reserved1F50;
    unsigned char pad_1F52[0x2];
    int m_reserved1F54;
    bool m_reserved1F58[15];
    bool m_reserved1F67;
    int m_reserved1F68[2];              // 320 and 2 at first
    bool m_reserved1F70;
    unsigned char pad_1F71[0x3];
    int m_reserved1F74;
    bool m_reserved1F78;
    unsigned char pad_1F79[0x3];
    int m_reserved1F7C[2];
    int m_reserved1F84;
    bool m_reserved1F88;
    unsigned char pad_1F89[0x3];
    // 0x1F8C (SW2): event::CamObj::end (0x71000D2F80) stores -1 after stopping its motion; the constructor sets -1
    // too. The name is not the original's
    int m_reserved;
    int m_reserved1F90;
    bool m_reserved1F94;
    unsigned char pad_1F95[0x3];
    int m_reserved1F98;
    unsigned char pad_1F9C[0x4];
    cloud::CloudMan* m_cloudMan;        // 0x1FA0, setPlaneCloudNum hands it the cloud count
    bool m_toonDirLightScale;
    unsigned char pad_1E19[0x3];
    int m_toonAmbient;                  // 3 on, 0 off
    // 0x1FB0: DrPixlPostObjUnbranchToDepth::render adds its quarter pass while set (the name is not the original's)
    bool m_unbranchQuater;
    bool m_reserved1FB1;
    unsigned char pad_1FB2[0x6];
    // 0x1FB8 (SW2): a threadval (table lbl_7100E50B90; the constructor sets its copies at 0x1FD0..0x2020 and m_mask
    // at 0x203C) replaces SW1's float m_timeVal[2]: setTimeVal stores in the calculation copy. The struct and its
    // name are not the original's
    struct TIME_VAL {
        float m_time;
    };
    threadval<TIME_VAL> m_timeVal;
    unsigned char pad_2058[0x8];  // sizeof 0x2060: ScnRenderDrSys::ScnRenderDrSys news it
};
}  // namespace ml

#endif
