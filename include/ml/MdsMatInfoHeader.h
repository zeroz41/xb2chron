#ifndef ML_MDSMATINFOHEADER_H
#define ML_MDSMATINFOHEADER_H

namespace ml {
// One material's header in a model resource (0x74 bytes: DrMdoMat::updateMatCallBack steps through an array of
// them). Only the fields DrMdoMat's material callbacks read are known; the field names are not the original's.
struct MdsMatInfoHeader {
    // What m_techEntryOfs points at (the type and field names are not the original's).
    struct TechEntry {
        unsigned int m_techIdx;       // 0x0: its MdsMatTechnique in MdoWrkMatRes::m_pTechnique
        unsigned short m_type;        // 0x4: createUniformBlock starts render pass 0 for types 0, 7 and 8, else 4
        unsigned short m_uniformIdx;  // 0x6: its block in MdoWrkMatRes::m_pMatUniformArray
    };
    // 0x00, from MdoWrkMatRes::m_pMatData: the material's name (DrMdoMat::resetBaseMapMaterial passes it to
    // DrResMdoMat::setName; name inferred)
    unsigned int m_nameOfs;
    // 0x04, bit 15: the shadow and pre-pass shader setters pick the second fetch table (DrMdoShdSetShadow::
    // s_pShwFethcTbl[1], 1.0.0's s_pShwFethcMof) and pass 1 to DrResShdPrePass::setupShader (name inferred)
    unsigned int m_shdFlags;
    // 0x08, one word on Switch 2 (unimate_alphaInfo and unimate_matColor load it whole and test 0x100):
    // DrMdoSetup::varStTex_DitherTex tests 0x400
    unsigned int m_flags;
    float m_color[4];  // 0x0C, scaled by DrMdoMat::matCall_CalcColor
    // 0x1C, the shadow and pre-pass *T setters pass it to DrShdDataList::getAlphaTestUniform (name inferred)
    float m_alphaRef;
    // 0x20, from MdoWrkMatRes::m_pMatData: this material's MdsMatTexEntry list; DrMdoSetup::unimate_DollTexWork
    // indexes it by MdsMatVariableTbl::m_valIdx (name inferred)
    unsigned int m_texEntryOfs;
    // 0x24: DrMdoCtl::partsPosNukiShadowRender skips materials where it is 0 (name inferred: the m_texEntryOfs
    // list's length)
    int m_texEntryNum;
    unsigned char pad_28[0x2];
    // 0x2A: the DrApCullType DrMdoCtl's parts passes give DrAPCache::setupCulling (name inferred)
    unsigned char m_cullType;
    unsigned char pad_2B[0x5];
    // 0x30: by fixed animation kind, the material's MdsFixAnmRange; kind k runs while m_shdFlags bit 16 + k is set
    // (DrMdoAnim::updateAnimEnd runs kinds 0 and 2, updateAnimFast 3 and 1; name inferred)
    unsigned int m_fixAnmRange[4];
    unsigned int m_uniformOfs;  // 0x40, this material's first slot in MdoWrkMatRes::m_pUniformVal
    unsigned char pad_44[0x8];
    // 0x4C, from MdoWrkMatRes::m_pMatData: this material's TechEntry (DrMdoSetup::createUniformBlock; name inferred)
    unsigned int m_techEntryOfs;
    unsigned char pad_50[0x6];
    // 0x56: this material's entry in MdoWrkMatRes::m_pAvatarMap (DrMdoSetup::unimate_AvatarMapWrk; name inferred)
    unsigned short m_avatarMapIdx;
    unsigned short m_callBackIdx;  // 0x58, first (callback, slot) pair of the material's list
    unsigned short m_callBackNum;  // 0x5A, number of pairs
    // 0x5C, from MdoWrkMatRes::m_pMatData: the texture list DrMdoSetup::setShader binds instead of m_texEntryOfs's
    // for materials with m_shdFlags bit 2 or 7 outside render techniques 0, 2 and 7 (name inferred)
    unsigned int m_altTexEntryOfs;
    unsigned char pad_60[0x2];
    // 0x62, the texture entry DrMdoShdSet::setOneTexShaderSet binds (name inferred)
    unsigned short m_texEntryIdx;
    unsigned short m_timeSlot;  // 0x64, uniform slot (from m_uniformOfs) of the time the *Time callbacks scale by
    unsigned char pad_66[0xE];
};
}  // namespace ml

#endif
