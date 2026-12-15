#ifndef CLASSES_ML_DRMDOMAT_H
#define CLASSES_ML_DRMDOMAT_H

#include "classes/ml/DrMdlBase.h"
#include "classes/ml/threadval.h"
#include "mm/Col3.h"
#include "mm/Mat44.h"
#include "mm/Quat.h"
#include "mm/Vec3.h"
#include "mm/Vec4.h"

namespace ml { class DrMan; }
namespace ml { class DrShdMdoDecExtTbl; }
namespace ml { class DrMdoSmlShadowObj; }
namespace ml { class DrCalcStmListObj; }
namespace ml { struct MdoWrkMatRes; }
namespace ml { struct MdoVanishEffectWrk; }
namespace ml { struct MdsMatInfoHeader; }
namespace ml { struct MdsMatTopHeader; }

namespace ml {
// SW2: a material's node pose, one copy per thread bank (DrMdoMat::m_nodeWork): a value with a table of its own
// (lbl_7100E51828, threadval's three VALUE slots: its copies are 0xA0 apart from the thread value's 0x20, fields
// from 0x8, built by the thread value's constructor 0x710082D120). The arrays hold m_nodeNum entries; the blend reads
// the nodes' translations, rotations and scales and the resource behind m_pRes. The class, the field names and the
// slot names (threadval's VALUE's, which the template calls) are not the original's.
class MdoNodeWork {
public:
    MdoNodeWork()
        : m_pNodeMats(nullptr), m_pNodeTrans(nullptr), m_pNodeRot(nullptr), m_pNodeScale(nullptr),
          m_pNodeState(nullptr), m_flags(0), m_nodeNum(0), m_pRes(nullptr), m_matrix(mm::Mat44::identity),
          m_reset(false), m_reserved84(false), m_reserved88(nullptr), m_reserved90(nullptr) {}

    // slot 0 (0x710083C4A0): copies the nodes' arrays, the flags and m_reset into dst
    virtual void fn_7100BBFCE0(MdoNodeWork* dst) const {
        if (m_nodeNum != 0) {
            memcpy(dst->m_pNodeMats, m_pNodeMats, m_nodeNum * sizeof(mm::Mat44));
            memcpy(dst->m_pNodeTrans, m_pNodeTrans, m_nodeNum * sizeof(mm::Vec4));
            memcpy(dst->m_pNodeRot, m_pNodeRot, m_nodeNum * sizeof(mm::Quat));
            memcpy(dst->m_pNodeScale, m_pNodeScale, m_nodeNum * sizeof(mm::Vec4));
            memcpy(dst->m_pNodeState, m_pNodeState, m_nodeNum * sizeof(short));
            dst->m_flags = m_flags;
            dst->m_reset = m_reset;
        }
    }
    // slot 1 (0x7100830660): blends the node poses (not written)
    virtual void fn_7100BBF1B0(float ratio, MdoNodeWork* dst, const MdoNodeWork* next, unsigned long blend) const;
    // slot 2 (0x710083C550): clears m_reset and bit 0 of m_flags
    virtual void fn_7100147910() {
        if (m_reset == true) {
            m_reset = false;
            m_flags &= ~1;
        }
    }

    mm::Mat44* m_pNodeMats;  // 0x8: DrMdoNode::getNodeMatrix/setNodeMatrix index it (calculation copy)
    mm::Vec4* m_pNodeTrans;  // 0x10
    mm::Quat* m_pNodeRot;  // 0x18
    mm::Vec4* m_pNodeScale;  // 0x20
    short* m_pNodeState;  // 0x28: the blend takes a node only while its entry is above 0
    unsigned int m_flags;  // 0x30: bit 0: the blend takes no ratio; slot 2 clears it with m_reset
    unsigned int m_nodeNum;  // 0x34
    const void* m_pRes;  // 0x38: the blend walks the node table at its 0x20 (the type is not known)
    // 0x40: identity from the constructor (the copy slot leaves it). alignas: the copies are 0xA0 apart (the
    // original's matrices are 16-byte aligned; mm::Mat44 does not declare it here)
    alignas(16) mm::Mat44 m_matrix;
    bool m_reset;  // 0x80: the copy slot copies it; slot 2 clears it and bit 0 of m_flags
    unsigned char pad_81[0x3];
    bool m_reserved84;  // 0x84: the constructor clears it with a byte store (the name is not the original's)
    void* m_reserved88;  // the constructor clears it (the name is not the original's)
    void* m_reserved90;  // the constructor clears it (the name is not the original's)
};
template <typename V>
struct threadval_copy<MdoNodeWork, V> {
    typedef MdoNodeWork type;
};
// mask 8: the out-of-line constructor (0x710082D120; DrMdoCtl's constructor passes no mask) stores it itself
template <>
inline threadval<MdoNodeWork>::threadval() {
    initialize(8);
}

// table 0x7100B7BD30
class DrMdoMat : public ::ml::DrMdlBase {
public:
    // inline in DrMdoCtl's constructor (1.0.0's DrMdoNode and DrMdoCtl constructors store its table first)
    explicit DrMdoMat(int viewNum)
        : DrMdlBase(viewNum), m_matrix(mm::Mat44::identity), m_offsetPos(0.0f, 0.0f, 0.0f),
          pad_C0(0.0f, 0.0f, 0.0f), m_colorScale(1.0f), m_speed(1.0f), m_singleAlpha(1.0f), m_outLineDist(0.0f) {
        m_alpha[0] = 1.0f;
        m_alpha[1] = 1.0f;
        m_alpha[2] = 1.0f;
        // SW2 clears 0x30 after the thread value's constructor (the body, not the initializer list), and 0x40..0x68
        // after the identity copy
        m_pWrkMatRes = nullptr;
        m_pAvatarColor = nullptr;
        pad_48 = nullptr;
        m_pResData = nullptr;
        m_pSmlShadowObj = nullptr;
        m_stmList = nullptr;
    }
    virtual ~DrMdoMat() {}  // slot 0

    // the DrMan::s_nDblIdx / s_nDblStockIdx buffers a material keeps (the name is not the original's): m_alpha has
    // one per buffer and getVanishEffectWrk one bank per buffer plus the base bank after them. Switch 2 keeps three:
    // DrMdlObj::setAlpha stores at 0x4E0 + idx * 4, DrMdoCtl's constructor sets 0x4E8 to 1.0f too (m_colorScale
    // follows at 0x4EC), getVanishEffectWrk indexes index * 4 + bank, and varStTex_VolumeTex00 and
    // ScnObjAccVolumeFade::getRatio ask for bank 3
    static const int DBL_BUF_NUM = 3;

    void updateMatCallBack(const unsigned int* dispBits);
    // DrMdoCtlSeamRead::waitMpfMdlStream passes four blocks of an MdsSeamMpfMapHead (the return type is not known)
    void initMpfMaterial(const unsigned char*, const unsigned char*, const unsigned char*, const unsigned char*, bool);

    // Material value callbacks: s_pCallMatVal[id] is called with the material's header, the uniform slot (from
    // info->m_uniformOfs) the callback fills and the material's index.
    void matCall_MatxView(const MdsMatInfoHeader* info, int slot, int matIdx);
    void matCall_EmissiveTime(const MdsMatInfoHeader* info, int slot, int matIdx);
    void matCall_RgbTime(const MdsMatInfoHeader* info, int slot, int matIdx);
    void matCall_RTime(const MdsMatInfoHeader* info, int slot, int matIdx);
    void matCall_AccRgb1(const MdsMatInfoHeader* info, int slot, int matIdx);
    void matCall_AccRgb2(const MdsMatInfoHeader* info, int slot, int matIdx);
    void matCall_AccRgb3(const MdsMatInfoHeader* info, int slot, int matIdx);
    void matCall_AccRgb4(const MdsMatInfoHeader* info, int slot, int matIdx);
    void matCall_AccMulRgb1(const MdsMatInfoHeader* info, int slot, int matIdx);
    void matCall_AccMulRgb2(const MdsMatInfoHeader* info, int slot, int matIdx);
    void matCall_AccMulRgb3(const MdsMatInfoHeader* info, int slot, int matIdx);
    void matCall_AccMulRgb4(const MdsMatInfoHeader* info, int slot, int matIdx);
    void matCall_AccVal1(const MdsMatInfoHeader* info, int slot, int matIdx);
    void matCall_AccVal2(const MdsMatInfoHeader* info, int slot, int matIdx);
    void matCall_AccVal3(const MdsMatInfoHeader* info, int slot, int matIdx);
    void matCall_AccVal4(const MdsMatInfoHeader* info, int slot, int matIdx);
    void matCall_AccMulVal1(const MdsMatInfoHeader* info, int slot, int matIdx);
    void matCall_AccMulVal2(const MdsMatInfoHeader* info, int slot, int matIdx);
    void matCall_AccMulVal3(const MdsMatInfoHeader* info, int slot, int matIdx);
    void matCall_AccMulVal4(const MdsMatInfoHeader* info, int slot, int matIdx);
    void matCall_WaterFog(const MdsMatInfoHeader* info, int slot, int matIdx);
    void matCall_MatxInvView(const MdsMatInfoHeader* info, int slot, int matIdx);
    void matCall_FurShader(const MdsMatInfoHeader* info, int slot, int matIdx);
    void matCall_CalcBloom(const MdsMatInfoHeader* info, int slot, int matIdx);
    void matCall_CalcColor(const MdsMatInfoHeader* info, int slot, int matIdx);
    void matCall_OutLineVal(const MdsMatInfoHeader* info, int slot, int matIdx);
    void matCall_ToonId(const MdsMatInfoHeader* info, int slot, int matIdx);
    void matCall_VolumeTest(const MdsMatInfoHeader* info, int slot, int matIdx);
    void matCall_BaseColor(const MdsMatInfoHeader* info, int slot, int matIdx);
    void matCall_BaseVal(const MdsMatInfoHeader* info, int slot, int matIdx);
    void matCall_TransVal(const MdsMatInfoHeader* info, int slot, int matIdx);
    // 2.0.0's symbols name them. What they do: large material-value callbacks (0xEB4, 0x10A0, 0x5B38 and 0xF8 bytes)
    // not yet read.
    void matCall_CalcPrjView(const MdsMatInfoHeader* info, int slot, int matIdx);
    void matCall_CalcPrjChgView(const MdsMatInfoHeader* info, int slot, int matIdx);
    void matCall_CalcPrjDefCall(const MdsMatInfoHeader* info, int slot, int matIdx);
    void matCall_CalcPrjAlpha(const MdsMatInfoHeader* info, int slot, int matIdx);

    int getVanishEffectMax() const;
    void oneTextureStream();
    // DrMdoCtlDammy's destructor releases the material through it
    void releaseMat();
    void setupResource(bool);
    // DrMdoCtlMpf::resourceInit
    void setupMpfResource();
    MdoVanishEffectWrk* getVanishEffectWrk(unsigned int index, unsigned int bank);
    // updates the avatar colour blocks: doll alphas and m_colorScale
    void updateAvatarTbl();
    // fills the avatar colour blocks with their defaults (and the header's first colour)
    void setupAvatarTbl(const MdsMatTopHeader* top);
    // free a seam material's resources: vertex, textures, samplers, shader object and uniform arrays
    void releaseBaseMapSeamMat(MdoWrkMatRes* res);
    void releaseInstMapSeamMat(MdoWrkMatRes* res);
    // Switch 2 added an int before Switch 1's last argument (w7; the old last one now goes on the stack, read by
    // the body at [sp_entry]); every caller passes 0 for it
    void initBaseMapMaterial(MdoWrkMatRes*& res, const unsigned char*, const unsigned char*, const unsigned char*,
                             const unsigned char*, const unsigned char*, int, int);
    void resetBaseMapMaterial(MdoWrkMatRes* res, const unsigned char*, const unsigned char*, const unsigned char*,
                              const unsigned char*, const unsigned char*, int);
    void initInstMapMaterial(MdoWrkMatRes*& res, const unsigned char*, const unsigned char*, const unsigned char*,
                             const unsigned char*, int);
    void resetInstMapMaterial(MdoWrkMatRes* res, const unsigned char*, const unsigned char*, const unsigned char*,
                              const unsigned char*, int);
    void releaseMpfMapSeamMat(MdoWrkMatRes* res);
    // builds the flag wave work of data + ofs in buf (when given) and hands it to res; returns the bytes it takes
    int getFlagWaveRes(const unsigned char* data, unsigned int ofs, unsigned char* buf, MdoWrkMatRes* res);
    void updateFlagWaveTbl();

    static void (DrMdoMat::*s_pCallMatVal[35])(const MdsMatInfoHeader*, int, int);

    DrMan* m_pDrMan;  // 0x28, set by 1.0.0's setDrMan(DrMan*) (the field name is not the original's)
    MdoWrkMatRes* m_pWrkMatRes;  // 0x30 (the field name is not the original's)
    // 0x38, the uniformBlock_ callbacks ask it for the location of their global parameter (the name is not the
    // original's)
    DrShdMdoDecExtTbl* m_pDecExtTbl;
    // 0x40, zeroed by the constructor: the colours DrMdoSetup::unimate_AvatarMapWrk picks by MdsMatAvatarMap's
    // indices (the name and the element type are not the original's)
    mm::Col3* m_pAvatarColor;
    void* pad_48;
    // 0x50: the resource data DrMdoCtlDammy's constructor is given (the name is not the original's)
    const void* m_pResData;
    // DrMdlObj::chageShadowObject hands it to DrMdoSmlShadowMan::changeViewNum (the name is not the original's)
    DrMdoSmlShadowObj* m_pSmlShadowObj;  // 0x58
    // 0x60: SW1's node matrices by DrMan::s_nDblStockIdx (0x60, 0x68) moved into m_nodeWork. SW2: the texture
    // stream list DrMdoCtlNom's constructor creates (fn_71007D9840) and releaseNom releases (the name is not the
    // original's)
    DrCalcStmListObj* m_stmList;
    // 0x70 (SW2, mask 8; table lbl_7100E50AD8, constructor 0x710082D120 out of line): the node pose per thread bank,
    // DrMdoNode::getNodeMatrix/setNodeMatrix index the calculation copy's matrices (the name is not the original's)
    threadval<MdoNodeWork> m_nodeWork;
    mm::Mat44 m_matrix;  // 0x480 (SW1 0x70), DrMdoCtl::setMatrix (the name is not the original's)
    mm::Vec3 m_offsetPos;  // 0xB0, DrMdoCtl::setOffsetPos (the name is not the original's)
    mm::Vec3 pad_C0;  // 0xC0, zeroed by the constructor
    // 0xD0, by s_nDblStockIdx: DrMdlObj::setAlpha/getAlpha while double-buffered alpha is on (the name is not the
    // original's)
    float m_alpha[DBL_BUF_NUM];
    float m_colorScale;  // 0xD8, 1.0f from the constructor; scales CalcBloom/CalcColor (name inferred)
    // the effect library's model speed: fw::EffectManager::setMdlSpeed stores it (the name is not the original's)
    float m_speed;
    // 0xE0: DrMdlObj::setAlpha/getAlpha while double-buffered alpha is off (the name is not the original's)
    float m_singleAlpha;
    // 0xE4, matCall_OutLineVal fades the outline between DrPixlPostParm::m_outLineNear and m_outLineFar by it
    // (1.0.0's DrMdoMat reads the same offset there; the name is not the original's)
    float m_outLineDist;
};
}  // namespace ml

#endif
