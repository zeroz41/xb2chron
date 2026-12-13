#ifndef ML_DRPIXLPOSTPARM_H
#define ML_DRPIXLPOSTPARM_H

#include "mm/Vec3.h"
#include "mm/Vec4.h"
#include "classes/ml/threadval.h"

namespace ml {
// a view's post-process parameters (DrMan::DrMan makes four, 0x1110 bytes each). Its setters write a block per
// DrMan::s_nDblIdx; ScnRenderDrSysParmAcc's getters read the fields below. The field names are not the original's:
// each is named after the ScnRenderDrSysParmAcc accessor that reads or writes it.
// 8-aligned: the original reads two 4-byte fields at an 8-aligned offset as one 8-byte load (GVN widening; bloomRender,
// calculateFlareBuff, calculateLensFlare), which clang only does when it knows the 8-byte alignment (the mm::Vec3 at
// 0xFF0 makes the class 16-aligned now; the attribute stays as the record of why)
class __attribute__((aligned(8))) DrPixlPostParm {
public:
    // a block of override settings per DrMan::s_nDblIdx (the setOverride*/setDoF*/setColorFilter* setters write the
    // current one). The type and field names are not the original's: each field is named after its setter.
    struct stOverrideParm {
        // SW2: 4 more bytes first (fn_710085F420, SW2's setOverrideToneMap, writes the flag at 0x4 and the value at 0x8)
        unsigned char pad_sw2_0[0x4];
        bool m_overrideToneMap;  // 0x0
        unsigned char pad_1[0x3];
        float m_toneMap;  // 0x4
        unsigned char pad_8[0x1F8];
        bool m_overrideMotBlur;  // 0x200
        unsigned char pad_201[0x1B];
        bool m_overrideDOF;  // 0x21C
        bool m_dof;
        unsigned char pad_21E[0x1];
        bool m_dofHlv;  // 0x21F
        unsigned char pad_220[0x1];
        bool m_dofAutoFocus;  // 0x221
        unsigned char pad_222[0x2];
        float m_dofPixlRatio;  // 0x224
        float m_dofDistance;
        float m_dofRange;
        float m_dofStrength;
        float m_dofLens;
        float m_dofBlend;
        int m_dofPixlLv;  // 0x23C
        int m_dofFocusNum;
        unsigned char pad_244[0x4];
        float m_dofFocusMin;  // 0x248
        unsigned char pad_24C[0x22];
        bool m_overrideColorFilter;  // 0x26E
        unsigned char pad_26F[0x1];
        int m_colorFilterNum;  // 0x270
        float m_colorFilterFrm;
        unsigned char pad_278[0x4];
        int m_colorFilterFarNum;  // 0x27C
        unsigned char pad_280[0x2A0];
        // SW2: 0x530 bytes in all (reset clears that many of the calculation thread's copy); where the other 0xC
        // bytes sit is not known
        unsigned char pad_sw2_524[0xC];
    };

    DrPixlPostParm();
    ~DrPixlPostParm();
    DrPixlPostParm& operator=(const DrPixlPostParm& other);
    void reset();
    void setInst();
    bool isShwRaytrace() const;
    bool isShwRaytraceTemporalWithOthers() const;
    bool getTMAAOn() const;
    bool getToneMapOn() const;
    bool getColTblOn() const;
    float getBorderBlmMul() const;
    bool getRainDropOn() const;
    bool isBlm2PassExtract() const;
    bool getSSRWithTrans() const;
    bool getSSROn() const;
    float getToonDirLightScale() const;
    void calcOfsRenderCheck(float x, float y);
    void calcReductionBuffer(int& width, int& height);
    // applies DrMan::m_specLv when it changed (1 also every call); always returns false (return type inferred)
    bool updateSpec();
    float getWeatherFrame() const;
    void resetWeatherFrame();
    void resetScene();
    void setWeatherFrame(float frame);
    void setOverrideToneMap(float value);
    void setOverrideMotBlur(bool enable);
    void setOverrideDOF(bool enable);
    void setDOF(bool enable);
    void setDOFHlv(bool enable);
    void setDOFAutoFocus(bool enable);
    void setDoFPixlRatio(float ratio);
    void setDoFDistance(float distance);
    void setDoFRange(float range);
    void setDoFStrength(float strength);
    void setDoFLens(float lens);
    void setDoFBlend(float blend);
    void setDoFPixlLv(int level);
    void setDoFocusNum(int num);
    void setDofFocusMin(float min);
    void setOverrideColorFilter(bool enable);
    void setColorFilterNum(int num);
    void setColorFilterFrm(float frame);
    void setColorFilterFarNum(int num);
    void setGlassBrk(bool enable, unsigned int arg);
    // one rain drop layer's values (the field names are not the original's: m_param3 is the table's fifth row)
    struct stRainDropLayerInfo {
        float m_param0;
        float m_param1;
        float m_param2;
        float m_param3;
        float m_param4;
    };
    void getRanDropLayerInfo(unsigned int layer, stRainDropLayerInfo& info) const;
    // SW2 only (0x710085F4B0; DrEnvColiMan::update, DrEnvColiParameter::calcParams, DrEnvironmentTime::setWeatherNum):
    // m_ssrGpuCheckOff or m_gpuCheckOffCount above 0, the test getSSROn makes under m_gpuCheckAllVisible
    bool fn_710085F4B0() const;
    // SW2 only (0x710085F4D0; DrEnvColiMan::update each frame): takes m_resetScene[DrMan::s_nDblIdx] into
    // m_ssrGpuCheckOff and clears it; m_gpuCheckOffCount restarts at 9 while set, else counts down to 0
    void fn_710085F4D0();
    float getTMAASharpness(unsigned int type) const;
    // the override block the setters write (defined inline beside them; the name is not the original's)
    stOverrideParm& overrideParm();

    static DrPixlPostParm* s_pIns;  // setInst

    bool m_toneMap;
    unsigned char pad_1[0x7];
    // 0x8: DrEnvColiParameter::resetToneMapParams blends them between two envcoli parameter sets (the name is not
    // the original's)
    float m_toneMapParam[11];
    unsigned char pad_34[0x8];
    bool m_godRay;  // 0x3C, DrPixlMan::setupGodRay clears the god ray target only when set (name inferred)
    unsigned char pad_3D[0x1];
    // 0x3E, DrPixlPostObjBloom::calculateGaussBlur adds the flare and lens flare only while set (name inferred)
    bool m_lensFlare;
    unsigned char pad_3F[0x1];
    // 0x40..0xE8: DrEnvColiParameter::updateBloomParams copies them (but m_bloomBlend) from DrIniSys's parameters
    float pad_40;
    float m_borderBlmMul;  // 0x44
    float m_bloomParam[28];  // 0x48 (the name is not the original's)
    // 0xB8: DrPixlPostObjBloom::bloomRender maps each through a table to GrlBlendFunc for setupBloomAddMaterial
    // (source and destination; the name is not the original's)
    int m_bloomBlend[2];
    float pad_C0;
    unsigned int pad_C4;  // copied as a word (DrEnvColiParameter::updateBloomParams), not a float
    // 0xC8: DrPixlPostObjBloom::calculateFlareBuff passes {[0], [1] / 3} as the "ratio" uniform (name inferred)
    float m_flareRatio[2];
    // 0xD0..0xE8: DrPixlPostObjBloom::calculateLensFlare's settings (the names are not the original's): it draws
    // m_lensFlareNum flares, turning by pi / m_lensFlareNum from m_lensFlareAngle degrees
    int m_lensFlareNum;
    float m_lensFlareAngle;  // 0xD4
    float m_lensFlareRatio[4];  // 0xD8, the "ratio" uniform ([2] times 0.1)
    float m_lensFlareSpread;  // 0xE8, the "spuv" uniform's z less 0.8
    // 0xEC, 0xFC: updateSpec copies them from DrIniSys's parameters (spec 1: clears 0xEC, sets 0xFC)
    bool pad_EC;
    unsigned char pad_ED[0xF];
    bool pad_FC;
    unsigned char pad_FD[0x14];
    bool m_tmaa;  // 0x111, getTMAAOn
    unsigned char pad_112[0x2];
    // by SHARPNESS_TYPE; getTMAASharpness reads m_tmaaSharpnessAlt while DrMan::m_qualityMode is 0 (names inferred)
    float m_tmaaSharpness[6];  // 0x114
    float m_tmaaSharpnessAlt[6];  // 0x12C
    unsigned char pad_144[0x14];
    // 0x158, DrPixlPostObjTMAA::render restarts the history (its flag 1) and clears it (the name is not the original's)
    bool m_tmaaReset;
    unsigned char pad_159[0x14];
    // 0x16D: updateSpec copies it from DrIniSys's parameters (spec 2 too; spec 3 clears it)
    bool pad_16D;
    unsigned char pad_16E[0x6];
    bool m_ssao;  // 0x174, DrPixlPostObjTSSAO::render_beforeTemporal runs its passes only while set (name inferred)
    unsigned char pad_175[0x7];
    float pad_17C;  // 0x17C, DrPixlPostObjTSSAO::passUpScaleToMiddle's gParam.x
    unsigned char pad_180[0x4];
    float pad_184;  // 0x184, DrPixlPostObjTSSAO::passUpScaleToMiddle's gParam.w
    float m_ssaoBlurAfter;  // 0x188, DrPixlPostObjTSSAO::render_afterTemporal's passBlur_Sub value (name inferred)
    unsigned char pad_18C[0x4];
    float pad_190;  // 0x190, DrPixlPostObjTSSAO::passUpScaleToMiddle clamps 1 - it into gParam.z
    bool pad_194;  // 0x194: updateSpec copies it from DrIniSys's parameters (spec 1 clears it)
    unsigned char pad_195[0x35];
    bool m_motBlur;  // 0x1CA
    unsigned char pad_1CB[0x2];
    // 0x1CD: DrPixlPostObjMotionBlur2::render runs calcVelocityBlur while it is set (the name is not the original's)
    bool m_velocityBlur;
    unsigned char pad_1CE[0x1];
    // 0x1CF: DrPixlPostObjMotionBlur2::renderCalcBlur selects its "DECL_HLV" variant 2 while it is clear, else 1
    // (name inferred)
    bool m_motBlurHLvMode;
    unsigned char pad_1D0[0x1C];
    // 0x1EC, DrPixlPostObjMotionBlur::render runs calcVelocityBlur only while it is above 0 (name inferred)
    float m_velocityBlurRate;
    unsigned char pad_1F0[0xC];
    // 0x1FC: ScnRenderDrSysParmAcc::setMotBlurDefault writes DrIniSys::m_postParm's (the name is not the original's)
    bool m_motBlurDefault;
    unsigned char pad_1FD[0xB];
    // 0x208: DrPixlPostObjMotionBlur2::calcVelocityBlur blurs the velocity buffer only while it is above 0, its
    // gauss taps scaled by it (name inferred)
    float m_velocityBlurScale;
    unsigned char pad_20C[0x8];
    // 0x214: DrPixlPostObjMotionBlur2::renderCalcBlur's "gParam" strength (name inferred)
    float m_motBlurStrength;
    bool m_dofOverride;  // isDOF: either of these two
    bool m_dof;
    bool m_dofHLvMode;
    // 0x21B: DrPixlPostObjDepthofField::renderDofScaleDown selects its "DOWN_SEC" variant 1 while set, else 2 and
    // eight "ofs" taps (name inferred from the declaration)
    bool m_dofDownSec;
    bool m_dofAutoFocus;
    unsigned char pad_21D[0x3];
    float m_dofPixlRatio;
    float m_dofDistance;
    float m_dofRange;
    float m_dofStrength;
    float m_dofLens;
    float m_dofBlend;
    int m_dofPixlLv;
    int m_dofFocusNum;
    // 0x240: DrPixlPostObjDepthofField::renderDepthAllSample passes it after m_dofFocusMin in its "ratio" uniform
    // (name inferred)
    float m_dofFocusRange;
    float m_dofFocusMin;
    unsigned char pad_248[0x21];
    // 0x269, DrPixlPostObjCubeMapMultiIBL::requestIBL refuses requests while it is clear
    // (the name is not the original's)
    bool m_multiIBL;
    bool m_colTbl;  // 0x26A, getColTblOn
    unsigned char pad_26B[0x1];
    // 0x26C-0x27C: the color filter (stOverrideParm's m_colorFilterNum/Frm/FarNum sit 4 bytes later there);
    // DrPixlPostObjDepthofField::update compares the two numbers with DrResFilterData's (names inferred)
    int m_colorFilterNum;  // 0x26C
    float m_colorFilterFrm;  // 0x270
    bool m_colorFilterDof;  // 0x274: DrPixlPostObjDepthofField::update copies it to its m_filterOn
    unsigned char pad_275[0x3];
    int m_colorFilterFarNum;  // 0x278
    unsigned char pad_27C[0x24];
    float m_toonDirLightScale;  // 0x2A0, getToonDirLightScale when DrMan::m_toonDirLightScale is set
    unsigned char pad_2A4[0x4];
    // 0x2A8: DrIniSys::setupDlcIni sets it from lib_dlc_nx.ini's toonShadowAlphaDLC key, on DrIniSys::m_postParm and
    // DrMan::m_postParm[0] (name inferred from the key)
    float m_toonShadowAlpha;
    unsigned char pad_2AC[0x8];
    // 0x2B4: DrCalcViewWork::unitoon_rim_lgt scales the rim light by it (the name is not the original's)
    bool m_toonRimOn;
    unsigned char pad_2B5[0x3];
    // 0x2B8: the angles in degrees DrCalcViewWork::unitoon_rim_mat rotates by (the name is not the original's)
    float m_toonRimAngle[2];
    unsigned char pad_2C0[0x4];
    // 0x2C4-0x2D0: DrMdoMat::matCall_OutLineVal's outline width and fade distances (names inferred)
    float m_outLineScale;
    unsigned char pad_2C8[0x4];
    float m_outLineFar;
    float m_outLineNear;
    unsigned char pad_2D4[0xE4];
    bool m_rainDrop;
    unsigned char pad_3B9[0x53];
    // 0x40C, five values per rain drop layer (three layers); getRanDropLayerInfo copies one layer (name inferred)
    float m_rainDropLayer[5][3];
    unsigned char pad_448[0x18];
    bool m_shwRaytrace;  // 0x460, isShwRaytrace
    unsigned char pad_461[0x3];
    // 0x464: DrCalcViewWork::unistatic_etcParm sends -0.001 times it as the second value (the name is not the
    // original's)
    float m_etcParmScale;
    // DrLightMan::getSkyLuminance weighs its 0x120 colour by the first and its ambient colour by the second (the names
    // are not the original's)
    float m_skyLumColorRate;  // 0x468
    float m_skyLumAmbRate;  // 0x46C
    unsigned char pad_470[0x14];
    float m_illuminanceScale;  // 0x484, DrPixlMan::debugIlluminanceRender passes 1 / it to its shader (name inferred)
    bool m_dbgGBuff;  // 0x488, DrPixlMan::fastDeferredRender calls debugGBuffRender while set (name inferred)
    unsigned char pad_489[0x1];
    bool m_ssr;  // 0x48A, getSSROn (name inferred)
    unsigned char pad_48B[0x35];
    // 0x4C0: DrCalcViewWork::unitoon_rim_lgt's colour (xyz) and intensity (w) (the name is not the original's)
    mm::Vec4 m_toonRimColor;
    bool m_glassBr;  // 0x4D0
    unsigned char pad_4D1[0x7];
    float m_glassBrParm[15];  // 0x4D8, setGlassBrk's values (their meanings are not known)
    unsigned char pad_514[0x4];
    // SW2: the override blocks moved into m_override at the end; reset clears the byte at 0x520 (SW1's 0xF54)
    unsigned char pad_518[0xC];
    // 0xF58: DrPixlPostObjBloom::calcRender rebuilds its buffers when it changes, at a quarter scale for 1 and half
    // otherwise (the name is not the original's)
    int m_bloomType;
    unsigned char pad_F5C[0x16];
    bool m_blm2PassExtract;  // 0xF72, isBlm2PassExtract (with m_tmaa)
    // 0xF73: DrPixlPostObjBloom::bloomRender samples m_bloomBuff[1] instead of [0] while set (name inferred)
    bool m_bloomBuffSel;
    unsigned char pad_F74[0x14];
    // 0xF88: DrPixlPostObjSSR::update fades it to 1 over m_ssrFadeTime * 30 frames (the names are not the original's)
    float m_ssrFade;
    float m_ssrFadeTime;  // 0xF8C
    unsigned char pad_F90[0x4];
    float m_ssaoBlur;  // 0xF94, DrPixlPostObjTSSAO::render_beforeTemporal's passBlur_Sub value (name inferred)
    unsigned char pad_F98[0x19];
    bool m_ssaoQuaterNormal;  // 0xFB1, render_beforeTemporal runs passQuaterNormal first while set (name inferred)
    bool m_hdrFilter;  // 0xFB2, DrPixlMan::gammaRender/toneMapRender sample the HDR buffer linearly while set (name inferred)
    bool m_reduction;  // 0xFB3, calcReductionBuffer scales by m_reductionScale when set
    unsigned char pad_FB4[0x4];
    // 0xFB8: DrPixlPostObjBloom::resetColorBuff's buffer scale while m_reduction is set (the names are not the original's)
    float m_bloomReductionScale[2];
    float m_reductionScale[2];  // 0xFC0, width, height
    unsigned int m_ofsRenderCheck;  // 0xFC8, calcOfsRenderCheck: x * 100 | y * 100 << 8
    // 0xFCC: the width and height whose aspect DrPixlPostObjBloom::resetColorBuff keeps when DrMan::m_qualityMode is 0
    // (the name is not the original's)
    float m_bloomAspect[2];
    unsigned char pad_FD4[0x10];
    // 0xFE4, DrShdLgtGlobalIBL::resetColorBuff resets the view's IBL colour buffer only when it is 3 (the name is not
    // the original's)
    int m_iblColorMode;
    int pad_FE8;  // 0xFE8: updateSpec clears it
    unsigned char pad_FEC[0x4];
    // 0xFF0: reset copies a Vec3 into it. Its 16-byte alignment is why SW2's fields from here sit 4 bytes later than
    // the removed override blocks alone explain (SW2 reset stores Vec3::zero at 0x5C0, not 0x5BC)
    mm::Vec3 pad_FF0;
    unsigned char pad_1000[0x10];
    // 0x1010: DrPixlShadowRaytrace::temporalFiltering passes 1 / it as gParam.z (blurPassSub half of it; unnamed so far)
    float pad_1010;
    unsigned char pad_1014[0x8];
    // 0x101C, DrPixlPostObjUnbranchToDepth::renderQuater passes it as gParam.x (the name is not the original's)
    float m_unbranchQuaterParam;
    unsigned char pad_1020[0x4];
    bool m_shwRaytraceTemporal;  // 0x1024, isShwRaytraceTemporalWithOthers (with DrMan::isIBLHalfRes)
    // 0x1025..0x1028: the debug views DrPixlMan::lastRender draws (names inferred): the shadow map
    // (DrPixlShadowMan::shadowRender), the deferred buffers, the shadow caches (only without the shadow map view)
    bool m_dbgShadow;
    unsigned char pad_1026[0x1];
    bool m_dbgDeferred;  // 0x1027
    bool m_dbgShadowCache;  // 0x1028
    unsigned char pad_1029[0x3];
    // 0x102C: DrPixlShadowCacheMan::debugShadowCacheRender draws the work table this selects, from 1 (the name is
    // not the original's)
    float m_dbgShadowCacheLevel;
    unsigned char pad_1030[0xC];
    // 0x103C: DrPixlDeferred renders the directional shadow at m_shadowMapScale of the view size into its
    // double-buffered targets while [0] is set; debugRender shows them while both are set (names inferred)
    bool m_shadowMapDbl[2];
    bool m_shadowAddObjPos;  // 0x103E, DrPixlShadowMan::setAddObjPos forwards only when set (name inferred)
    unsigned char pad_103F[0x9];
    float m_shadowMapScale;  // 0x1048, see m_shadowMapDbl (name inferred)
    unsigned char pad_104C[0x15];
    bool m_iblSel;  // 0x1061, DrPixlMan::getSpecIBLObj/getDiffIBLObj pick the second IBL pair when set (name inferred)
    unsigned char pad_1062[0x1A];
    int m_weatherNum;  // 0x107C, DrEnvironmentObjLgt::update passes setWeatherNum whether it changed (name inferred)
    unsigned char pad_1080[0x4];
    int m_weather;  // 0x1084
    float m_weatherFrame[2];  // 0x1088, set by DrMan::s_nDblStockIdx, read by s_nDblIdx; reset to 60
    unsigned char pad_1090[0xC];
    // 0x109C: the wetness value DrIniSys::getWetnessSetting returns without a table row or column 3, read from
    // DrIniSys::m_postParm (the name is not the original's)
    float m_wetDefault;
    unsigned char pad_10A0[0x5C];
    // 0x10FC: DrPixlPostMan::update clears it each frame when set (name inferred)
    unsigned char m_frameReq;
    unsigned char pad_10FD[0x1];
    bool m_dbgReduction;  // 0x10FE, DrPixlMan::lastRender then draws debugReductionRender (name inferred)
    unsigned char pad_10FF[0x1];
    // 0x1100: the DrMan spec level (DrMan::m_specLv) updateSpec last applied (name inferred)
    int m_specLv;
    // 0x1104, getSSROn is false while set and DrCalcViewWork::m_gpuCheckAllVisible is (name inferred)
    bool m_ssrGpuCheckOff;
    bool m_resetScene[2];  // 0x1105, resetScene sets [DrMan::s_nDblStockIdx]
    unsigned char pad_1107[0x1];
    // 0x6D8 (SW2 only): getSSROn (under m_gpuCheckAllVisible) and DrPixlShadowCacheMan::shadowCacheRender treat a
    // value above 0 like m_ssrGpuCheckOff (the name is not the original's)
    int m_gpuCheckOffCount;
    unsigned char pad_6DC[0x4];
    // 0x6E0 (SW2): the override blocks the setters write, a thread value (the constructor constructs it first,
    // fn_710085E130; setOverrideToneMap writes through m_cpu at 0x6F0; reset clears m_cpu's and copies it to the
    // others). sizeof 0x2670 (DrIniSys's fields after m_postParm sit 0x1560 later)
    threadval<stOverrideParm> m_override;
};

// the copies' constructor (fn_710086F2D0, zeroes the block) is out of line with their table (lbl_7100E51A28), both
// emitted with DrPixlPostObjTSSAO's code: DrPixlMan's code calls it
template <>
threadval<DrPixlPostParm::stOverrideParm>::VALUE::VALUE();
// mask 0x10: the out-of-line constructor (fn_710085E130, after DrPixlPostParm's) stores it itself
template <>
inline threadval<DrPixlPostParm::stOverrideParm>::threadval() {
    initialize(0x10);
}
}  // namespace ml

#endif
