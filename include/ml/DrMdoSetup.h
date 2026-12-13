#ifndef ML_DRMDOSETUP_H
#define ML_DRMDOSETUP_H

#include "classes/ml/DrMdoMat.h"
#include "mm/Vec3.h"

namespace grlib { class CGLibEtcUniformBlock; }

namespace ml { struct MdsMatInfoHeader; }
namespace ml { struct MdsMatTechnique; }
namespace ml { struct MdsMatValShaderCate; }
namespace ml { struct MdsMatVariableTbl; }
namespace ml { class DrResMdoMat; }

namespace ml {
// A DrMdoMat that sets up a material's shader resources (1.0.0: DrMdoSetup(int) stores DrMdoMat's table, then
// its own; 3.0.1 keeps no table of its own). DrMdoNode derives from it: 1.0.0's DrMdoSetup(int) (0x71007F0C10)
// initializes the same fields 0xE8..0x188 as DrMdoNode(int) (0x710082B03C, the same 0x104 bytes), and its
// uniformBlock_OldMdl/OldBone and unimate_matColor read them (0x169, 0xF4).
class DrMdoSetup : public ::ml::DrMdoMat {
public:
    // inline in DrMdoNode's constructor
    explicit DrMdoSetup(int viewNum)
        : DrMdoMat(viewNum), m_scale(1.0f), m_spAlpha(), m_singleSpAlpha(false), m_spAlphaSet(false),
          m_reserved508(0), m_gpuRender(false), m_renderPass(0), m_stateFlags(0),
          m_ctlFlags(0), m_ctlFlags2(0), m_aabbMax(0.5f, 0.5f, 0.5f), m_aabbMin(-0.5f, -0.5f, -0.5f),
          m_center(0.0f, 0.0f, 0.0f), m_extent(1.0f, 1.0f, 1.0f), pad_150(0.0f, 0.0f, 0.0f), m_length(0.0f), pad_164(0),
          m_mdlFlags(0), pad_16A(0), m_gpuRenderHoldCnt(0), m_nodeMax(0), pad_182(0), m_rimBloomFade(0), pad_188(0) {}

    void updateMpfMatUniformBlock();
    // Writes the material's stock variables (s_pStockMaterial) into its uniform block and sets m_renderPass from
    // its technique type.
    void createUniformBlock(const MdsMatInfoHeader* info, DrResMdoMat* mat);
    // Binds the technique's uniform blocks (s_pUniBkMat), then, while m_bindFlags[0] bit 0 or 4 is set, the
    // material's texture list, static textures (s_pStaticTexture) and static images (s_pStaticImage).
    void setShader(DrResMdoMat* mat, const MdsMatInfoHeader* info, const MdsMatTechnique* tech, unsigned int matIdx,
                   int mdlIdx, unsigned int texIdx);
    // setShader calls it first while m_bindFlags[0] bit 4 is set
    void setupMaterial(const MdsMatInfoHeader* info);
    // Sets pre-pass shader shd through DrMdoShdSetPrePass::s_pPreMaterial (pass type 1); DrMdoCtl::partsZPrePassRender
    // calls it.
    void setupPrePassShader(int shd, const MdsMatInfoHeader* info, int triIdx, int matIdx);
    // The same for the thickness passes: pass type 2 for the first pass, 3 for the second.
    void setupThicknessShader(int shd, const MdsMatInfoHeader* info, int triIdx, int matIdx, bool first);
    // Switch 2 (0x7100816340): the current view's clip test of the bound sphere (m_center, m_length), asked twice
    // and the second answer returned; true without a calculation or clip manager. ScnObjAccResMdlInfo::
    // fn_71007AF2D0 asks it of any draw model (no type test), so it is declared with the fields it reads.
    bool fn_7100816340();

    // Static texture callbacks: s_pStaticTexture[id] binds texture id at the shader location.
    void varStTex_ColorTex(const MdsMatInfoHeader* info, unsigned int location, unsigned int matIdx);
    void varStTex_NormalTex(const MdsMatInfoHeader* info, unsigned int location, unsigned int matIdx);
    void varStTex_LightTex(const MdsMatInfoHeader* info, unsigned int location, unsigned int matIdx);
    void varStTex_DepthTex(const MdsMatInfoHeader* info, unsigned int location, unsigned int matIdx);
    void varStTex_RefTex(const MdsMatInfoHeader* info, unsigned int location, unsigned int matIdx);
    void varStTex_ShadowMap(const MdsMatInfoHeader* info, unsigned int location, unsigned int matIdx);
    void varStTex_AvatarFaceMap1(const MdsMatInfoHeader* info, unsigned int location, unsigned int matIdx);
    void varStTex_Capture1(const MdsMatInfoHeader* info, unsigned int location, unsigned int matIdx);
    void varStTex_Capture2(const MdsMatInfoHeader* info, unsigned int location, unsigned int matIdx);
    void varStTex_Capture3(const MdsMatInfoHeader* info, unsigned int location, unsigned int matIdx);
    void varStTex_Capture4(const MdsMatInfoHeader* info, unsigned int location, unsigned int matIdx);
    void varStTex_RefractionMap(const MdsMatInfoHeader* info, unsigned int location, unsigned int matIdx);
    void varStTex_ColorDepTex(const MdsMatInfoHeader* info, unsigned int location, unsigned int matIdx);
    void varStTex_AvatarFaceMap2(const MdsMatInfoHeader* info, unsigned int location, unsigned int matIdx);
    void varStTex_AvatarEyeTex(const MdsMatInfoHeader* info, unsigned int location, unsigned int matIdx);
    void varStTex_CaptureMain(const MdsMatInfoHeader* info, unsigned int location, unsigned int matIdx);
    void varStTex_BaseColorTex(const MdsMatInfoHeader* info, unsigned int location, unsigned int matIdx);
    void varStTex_SpecularIBLTex(const MdsMatInfoHeader* info, unsigned int location, unsigned int matIdx);
    void varStTex_AmbBRDFTex(const MdsMatInfoHeader* info, unsigned int location, unsigned int matIdx);
    void varStTex_ScreenCapTex(const MdsMatInfoHeader* info, unsigned int location, unsigned int matIdx);
    void varStTex_ToonGradTex(const MdsMatInfoHeader* info, unsigned int location, unsigned int matIdx);
    void varStTex_ToonRimTex(const MdsMatInfoHeader* info, unsigned int location, unsigned int matIdx);
    void varStTex_DitherTex(const MdsMatInfoHeader* info, unsigned int location, unsigned int matIdx);
    void varStTex_RefLightTex(const MdsMatInfoHeader* info, unsigned int location, unsigned int matIdx);
    void varStTex_VolumeTex00(const MdsMatInfoHeader* info, unsigned int location, unsigned int matIdx);
    void varStTex_VolumeTex01(const MdsMatInfoHeader* info, unsigned int location, unsigned int matIdx);
    void varStTex_GlobalIBLIndexTex(const MdsMatInfoHeader* info, unsigned int location, unsigned int matIdx);
    void varStTex_BackFaceDepthTex(const MdsMatInfoHeader* info, unsigned int location, unsigned int matIdx);
    void varStTex_DownDepthTex(const MdsMatInfoHeader* info, unsigned int location, unsigned int matIdx);
    void varStTex_ClusterIdxListTex(const MdsMatInfoHeader* info, unsigned int location, unsigned int matIdx);
    void varStTex_VelocityTex(const MdsMatInfoHeader* info, unsigned int location, unsigned int matIdx);
    void varStTex_RefractionAfterTex(const MdsMatInfoHeader* info, unsigned int location, unsigned int matIdx);
    void varStTex_Movie0(const MdsMatInfoHeader* info, unsigned int location, unsigned int matIdx);
    void varStTex_Movie1(const MdsMatInfoHeader* info, unsigned int location, unsigned int matIdx);
    void varStTex_Movie2(const MdsMatInfoHeader* info, unsigned int location, unsigned int matIdx);
    void varStTex_Movie3(const MdsMatInfoHeader* info, unsigned int location, unsigned int matIdx);
    void varStTex_DiffuseIBL(const MdsMatInfoHeader* info, unsigned int location, unsigned int matIdx);
    void varStTex_DownBaseColorTex(const MdsMatInfoHeader* info, unsigned int location, unsigned int matIdx);
    void varStTex_AOTex(const MdsMatInfoHeader* info, unsigned int location, unsigned int matIdx);
    void varStTex_OrientationTex(const MdsMatInfoHeader* info, unsigned int location, unsigned int matIdx);
    void varStTex_FlagWaveTex0(const MdsMatInfoHeader* info, unsigned int location, unsigned int matIdx);
    void varStTex_FlagWaveTex1(const MdsMatInfoHeader* info, unsigned int location, unsigned int matIdx);
    void varStTex_EtcTex(const MdsMatInfoHeader* info, unsigned int location, unsigned int matIdx);
    void varStTex_ToonDarkGradTex(const MdsMatInfoHeader* info, unsigned int location, unsigned int matIdx);
    // 2.0.0's symbols name them. What they do: 0x710077C23C binds DrPixlMan::getDepthObj()'s texture at +0x130
    // (sampling 2, 0); 0x710077C294 binds DrIniSys texture [1] or [2] by bit 2 of this+0xF9 (sampling 2, 0).
    void varStTex_StencilTex(const MdsMatInfoHeader* info, unsigned int location, unsigned int matIdx);
    void varStTex_DitherCalcTex(const MdsMatInfoHeader* info, unsigned int location, unsigned int matIdx);

    // Static image callbacks: s_pStaticImage[id] binds DrPixlMan pixl object id's texture as a UAV image.
    void varStImg_BaseColor(const MdsMatInfoHeader* info, unsigned int location, unsigned int matIdx);
    void varStImg_Etc(const MdsMatInfoHeader* info, unsigned int location, unsigned int matIdx);
    void varStImg_Normal(const MdsMatInfoHeader* info, unsigned int location, unsigned int matIdx);
    void varStImg_Velocity(const MdsMatInfoHeader* info, unsigned int location, unsigned int matIdx);
    void varStImg_ZBuff(const MdsMatInfoHeader* info, unsigned int location, unsigned int matIdx);

    // Uniform block callbacks: bind one uniform block (or storage buffer) at the location of global parameter
    // paramIdx. The parameter names are not the original's.
    void uniformBlock_no(const MdsMatValShaderCate* cate, int paramIdx, int mdlIdx, int matIdx, bool flag, unsigned int texIdx);
    void uniformBlock_Static(const MdsMatValShaderCate* cate, int paramIdx, int mdlIdx, int matIdx, bool flag, unsigned int texIdx);
    void uniformBlock_Material(const MdsMatValShaderCate* cate, int paramIdx, int mdlIdx, int matIdx, bool flag, unsigned int texIdx);
    void uniformBlock_Light(const MdsMatValShaderCate* cate, int paramIdx, int mdlIdx, int matIdx, bool flag, unsigned int texIdx);
    void uniformBlock_Mdl(const MdsMatValShaderCate* cate, int paramIdx, int mdlIdx, int matIdx, bool flag, unsigned int texIdx);
    void uniformBlock_Bone(const MdsMatValShaderCate* cate, int paramIdx, int mdlIdx, int matIdx, bool flag, unsigned int texIdx);
    void uniformBlock_OldMdl(const MdsMatValShaderCate* cate, int paramIdx, int mdlIdx, int matIdx, bool flag, unsigned int texIdx);
    void uniformBlock_OldBone(const MdsMatValShaderCate* cate, int paramIdx, int mdlIdx, int matIdx, bool flag, unsigned int texIdx);
    void uniformBlock_AvatarChar(const MdsMatValShaderCate* cate, int paramIdx, int mdlIdx, int matIdx, bool flag, unsigned int texIdx);
    void uniformBlock_AvatarDoll(const MdsMatValShaderCate* cate, int paramIdx, int mdlIdx, int matIdx, bool flag, unsigned int texIdx);
    void uniformBlock_Fog(const MdsMatValShaderCate* cate, int paramIdx, int mdlIdx, int matIdx, bool flag, unsigned int texIdx);
    void uniformBlock_Toon(const MdsMatValShaderCate* cate, int paramIdx, int mdlIdx, int matIdx, bool flag, unsigned int texIdx);
    void uniformBlock_VolTexCalc(const MdsMatValShaderCate* cate, int paramIdx, int mdlIdx, int matIdx, bool flag, unsigned int texIdx);
    void uniformBlock_GlobalIBL(const MdsMatValShaderCate* cate, int paramIdx, int mdlIdx, int matIdx, bool flag, unsigned int texIdx);
    void uniformBlock_ClusterParam(const MdsMatValShaderCate* cate, int paramIdx, int mdlIdx, int matIdx, bool flag, unsigned int texIdx);
    void uniformBlock_ClusterPntList(const MdsMatValShaderCate* cate, int paramIdx, int mdlIdx, int matIdx, bool flag, unsigned int texIdx);
    void uniformBlock_ClusterSptList(const MdsMatValShaderCate* cate, int paramIdx, int mdlIdx, int matIdx, bool flag, unsigned int texIdx);
    void uniformBlock_ClusterIdxList(const MdsMatValShaderCate* cate, int paramIdx, int mdlIdx, int matIdx, bool flag, unsigned int texIdx);
    void uniformBlock_ClusterAddressList(const MdsMatValShaderCate* cate, int paramIdx, int mdlIdx, int matIdx, bool flag, unsigned int texIdx);
    void uniformBlock_RimBloomCalc(const MdsMatValShaderCate* cate, int paramIdx, int mdlIdx, int matIdx, bool flag, unsigned int texIdx);
    void uniformBlock_Toon2(const MdsMatValShaderCate* cate, int paramIdx, int mdlIdx, int matIdx, bool flag, unsigned int texIdx);

    // Stock material callbacks: s_pStockMaterial[id] writes one stock variable's values to the uniform buffer and
    // returns the bytes written (a DrResMdoUniformBlock::s_nVarSizeTbl entry per value).
    int unimate_depthRatio(float* out, DrResMdoMat* mat, const MdsMatInfoHeader* info, const MdsMatVariableTbl* var);
    int unimate_texMatrix(float* out, DrResMdoMat* mat, const MdsMatInfoHeader* info, const MdsMatVariableTbl* var);
    int unimate_workFloat4(float* out, DrResMdoMat* mat, const MdsMatInfoHeader* info, const MdsMatVariableTbl* var);
    int unimate_workColor(float* out, DrResMdoMat* mat, const MdsMatInfoHeader* info, const MdsMatVariableTbl* var);
    int unimate_ProjectionMat(float* out, DrResMdoMat* mat, const MdsMatInfoHeader* info, const MdsMatVariableTbl* var);
    int unimate_alphaInfo(float* out, DrResMdoMat* mat, const MdsMatInfoHeader* info, const MdsMatVariableTbl* var);
    int unimate_matColor(float* out, DrResMdoMat* mat, const MdsMatInfoHeader* info, const MdsMatVariableTbl* var);
    int unimate_NomProjectionMat(float* out, DrResMdoMat* mat, const MdsMatInfoHeader* info, const MdsMatVariableTbl* var);
    int unimate_DollTexWork(float* out, DrResMdoMat* mat, const MdsMatInfoHeader* info, const MdsMatVariableTbl* var);
    int unimate_AvatarMapWrk(float* out, DrResMdoMat* mat, const MdsMatInfoHeader* info, const MdsMatVariableTbl* var);

    // by MdsMatValShaderCate's block id; unused ids hold uniformBlock_no
    static void (DrMdoSetup::*s_pUniBkMat[31])(const MdsMatValShaderCate*, int, int, int, bool, unsigned int);
    static void (DrMdoSetup::*s_pStaticTexture[46])(const MdsMatInfoHeader*, unsigned int, unsigned int);
    static void (DrMdoSetup::*s_pStaticImage[5])(const MdsMatInfoHeader*, unsigned int, unsigned int);
    static int (DrMdoSetup::*s_pStockMaterial[10])(float*, DrResMdoMat*, const MdsMatInfoHeader*, const MdsMatVariableTbl*);

    // the names are not the original's
    float m_scale;  // 0xE8: DrMdlObj::getInitialVertexAABBMax/Min scale by it on request (the name is not the original's)
    // 0x500 (Switch 2): DrMdlObj::setSpAlphaMode's value per DrMan::s_nTriStockIdx buffer, then the value it
    // stores directly before m_spAlphaSet is set (the names are not the original's)
    bool m_spAlpha[DBL_BUF_NUM];
    bool m_singleSpAlpha;
    // SW2 adds a byte and an int here (DrMdoCtl's constructor zeroes 0x504 and 0x508): DrMdlObj::isGpuRender
    // reads 0x50C and m_renderPass is at 0x510
    // 0x504: set by the first DrMdlObj::setSpAlphaMode, which stores m_singleSpAlpha; later calls store a
    // m_spAlpha slot and its CTL2_SP_ALPHA_SLOT bit (the name is not the original's)
    bool m_spAlphaSet;
    unsigned int m_reserved508;  // 0x508: the constructor clears it (the name is not the original's)
    bool m_gpuRender;  // 0x50C, isGpuRender
    unsigned char pad_F1[0x1];
    // 0xF2: the technique index partsDefRender looks up in the material's technique list; every call*Render pass
    // sets it (7 gbuffer, 4 light pre-pass, 8 refraction, 1 alpha, 0 opaque) (the name is not the original's)
    short m_renderTech;
    // 0xF4: the pass the call*Render functions start (0 opaque, 1 gbuffer, 2 refraction, 3 light pre-pass,
    // 4 alpha, 5 sp-alpha: the bit of m_stateFlags they test) (the name is not the original's)
    short m_renderPass;
    unsigned char pad_F6[0x2];
    unsigned int m_stateFlags;  // 0xF8: DrMdoGrpObj's render passes skip an object without bit 7
    unsigned int m_ctlFlags;  // 0xFC: setAlwaysTexStm, setGpuClip, setOcclusionQuery... each own a bit
    unsigned int m_ctlFlags2;  // 0x100: setDblBuffAlpha's bit
    // m_ctlFlags2's alpha bits (the names are not the original's): a bit per m_alpha slot from bit 16 that
    // DrMdlObj::setAlpha sets and the update functions apply, then the bit setDblBuffAlpha sets to turn the slots
    // off (Switch 2, three slots: setAlpha tests bit 19, DrMdoCtlNom::update clears 0x70000)
    enum {
        CTL2_ALPHA_SLOT = 0x10000,
        CTL2_ALPHA_SLOTS = CTL2_ALPHA_SLOT * ((1 << DBL_BUF_NUM) - 1),
        CTL2_SINGLE_ALPHA = CTL2_ALPHA_SLOT << DBL_BUF_NUM,
        // Switch 2: a bit per m_spAlpha slot from bit 22 that DrMdlObj::setSpAlphaMode sets
        CTL2_SP_ALPHA_SLOT = 0x400000,
    };
    mm::Vec3 m_aabbMax;  // 0x110, (0.5, 0.5, 0.5) from the constructor
    mm::Vec3 m_aabbMin;  // 0x120, (-0.5, -0.5, -0.5) from the constructor
    mm::Vec3 m_center;  // 0x130
    // 0x140, (1, 1, 1) from the constructor: the bound box's half size around m_center (DrMdoCtlNom::calcScreenShare
    // projects m_center +- it; the name is not the original's)
    mm::Vec3 m_extent;
    mm::Vec3 pad_150;  // 0x150, zeroed by the constructor
    float m_length;  // 0x160
    unsigned int pad_164;
    // 0x168, bit 9: uniformBlock_OldMdl/OldBone bind this frame's blocks instead of last frame's (the name is not
    // the original's)
    unsigned short m_mdlFlags;  // unsigned: DrMdoCtlNom::shadowRender reads it with ldrh where a short gave ldrsh
    unsigned char pad_16A;
    unsigned char m_gpuRenderHoldCnt;  // 0x16B: dispOffUpdate clears it (name is not the original's)
    unsigned char pad_16C[0x4];
    // 0x170, the DrMdoShdSetShadow *Inst setters bind it while m_bindFlags[0] bit 1 is set (the name is not the
    // original's)
    grlib::CGLibEtcUniformBlock* m_pEtcBlock;
    // 0x178: partsDefRender's bind flags (bit 0: shader changed, bit 4: m_curBindIdx changed); every pass starts
    // with 0x10, 0 (the name is not the original's)
    unsigned char m_bindFlags[2];
    // 0x17A: the triangle uniform block index the shadow and pre-pass shader setters last bound (the name is not
    // the original's)
    short m_curTriBlockIdx;
    // 0x17C/0x17E: the shader and bind index partsDefRender last set; -1 at the start of every pass (the names are
    // not the original's)
    short m_curShaderIdx;
    short m_curBindIdx;
    short m_nodeMax;  // 0x180, getNodeIdx/setNodeMatrix bound by it (the name is not the original's)
    short pad_182;
    // 0x184: DrMdoCtlNom::updateRimBloomCalcUniformBlock blends the rim bloom block towards a fixed glow by twice
    // it while m_mdlFlags bit 8 is set (the name is not the original's)
    float m_rimBloomFade;
    unsigned int pad_188;  // 1.0.0's DrMdoNode(int) zeroes it after storing its table
};
}  // namespace ml

#endif
