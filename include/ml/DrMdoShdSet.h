#ifndef ML_DRMDOSHDSET_H
#define ML_DRMDOSHDSET_H

namespace ml {
class DrMdoSetup;
class DrShdDataList;
struct MdoWrkMatRes;
struct MdsMatInfoHeader;

// The model shader setters' base (1.0.0 names DrMdoShdSet::setOneTexShaderSet; the derived setters pass their own
// this). Only what is written so far is declared; field names are not the original's.
class DrMdoShdSet {
public:
    void setOneTexShaderSet(int texEntry, unsigned int location);

    // 0x0: the model being drawn; its m_curShaderIdx caches the last shader set. DrMdoCtl's parts passes build
    // DrMdoShdSetShadow on the stack as this one 8-byte field (holding their own this); DrMdoSetup's
    // setupPrePassShader/setupThicknessShader store their own DrMdoSetup this, so it is a DrMdoSetup.
    DrMdoSetup* m_pMdl;
};

// The pre-pass shader setters (preshd_*).
class DrMdoShdSetPrePass : public DrMdoShdSet {
public:
    // Passed through to DrResShdPrePass::setupShader; the values are not recovered.
    enum PrePassType {};

    void preshd_Obj(int shd, const MdsMatInfoHeader* info, int triIdx, int, DrShdDataList* list, PrePassType type);
    void preshd_ObjT(int shd, const MdsMatInfoHeader* info, int triIdx, int, DrShdDataList* list, PrePassType type);
    void preshd_ObjT_Al(int shd, const MdsMatInfoHeader* info, int triIdx, int, DrShdDataList* list, PrePassType type);
    void preshd_Obj_Al(int shd, const MdsMatInfoHeader* info, int triIdx, int, DrShdDataList* list, PrePassType type);
    void preshd_Mot_Al(int shd, const MdsMatInfoHeader* info, int triIdx, int, DrShdDataList* list, PrePassType type);
    void preshd_Inst_Al(int shd, const MdsMatInfoHeader* info, int triIdx, int, DrShdDataList* list, PrePassType type);
    void preshd_InstT_Al(int shd, const MdsMatInfoHeader* info, int triIdx, int, DrShdDataList* list, PrePassType type);
    void preshd_MotT_Al(int shd, const MdsMatInfoHeader* info, int triIdx, int, DrShdDataList* list, PrePassType type);
    void preshd_ObjT_Al_FS(int shd, const MdsMatInfoHeader* info, int triIdx, int, DrShdDataList* list, PrePassType type);
    void preshd_MotT_Al_FS(int shd, const MdsMatInfoHeader* info, int triIdx, int, DrShdDataList* list, PrePassType type);
    void preshd_Mot(int shd, const MdsMatInfoHeader* info, int triIdx, int, DrShdDataList* list, PrePassType type);
    void preshd_MotT(int shd, const MdsMatInfoHeader* info, int triIdx, int, DrShdDataList* list, PrePassType type);
    void preshd_Inst(int shd, const MdsMatInfoHeader* info, int triIdx, int, DrShdDataList* list, PrePassType type);
    void preshd_InstT(int shd, const MdsMatInfoHeader* info, int triIdx, int, DrShdDataList* list, PrePassType type);
    // matIdx indexes the model's flag wave blocks (MdoFlagWaveRes::m_pData)
    void preshd_Fw(int shd, const MdsMatInfoHeader* info, int triIdx, int matIdx, DrShdDataList* list, PrePassType type);
    void preshd_FwT(int shd, const MdsMatInfoHeader* info, int triIdx, int matIdx, DrShdDataList* list, PrePassType type);
    void preshd_FwT_Al(int shd, const MdsMatInfoHeader* info, int triIdx, int matIdx, DrShdDataList* list, PrePassType type);
    void preshd_Fw_Al(int shd, const MdsMatInfoHeader* info, int triIdx, int matIdx, DrShdDataList* list, PrePassType type);
    void preshd_FwT_Al_Fs(int shd, const MdsMatInfoHeader* info, int triIdx, int matIdx, DrShdDataList* list, PrePassType type);
    void preshd_Inst_Bill_Al(int shd, const MdsMatInfoHeader* info, int triIdx, int, DrShdDataList* list, PrePassType type);
    void preshd_InstT_Bill_Al(int shd, const MdsMatInfoHeader* info, int triIdx, int, DrShdDataList* list, PrePassType type);

    // The setters by shader number (42 entries in .data); DrMdoSetup::setupPrePassShader/setupThicknessShader and
    // DrMdoCtl's instance pre-pass passes call through it.
    static void (DrMdoShdSetPrePass::*s_pPreMaterial[42])(int, const MdsMatInfoHeader*, int, int, DrShdDataList*,
                                                          PrePassType);

    MdoWrkMatRes* m_pWrkMatRes;  // 0x8 (preshd_Obj reads it)
};

// The shadow shader setters (shwShd_*). The tables are indexed by the shader number the setters get.
class DrMdoShdSetShadow : public DrMdoShdSet {
public:
    void shwShd_Obj(int shd, const MdsMatInfoHeader* info, int triIdx, int, DrShdDataList* list);
    void shwShd_Inst(int shd, const MdsMatInfoHeader* info, int triIdx, int, DrShdDataList* list);
    void shwShd_InstT(int shd, const MdsMatInfoHeader* info, int triIdx, int, DrShdDataList* list);
    void shwShd_ObjT(int shd, const MdsMatInfoHeader* info, int triIdx, int, DrShdDataList* list);
    void shwShd_InstMot(int shd, const MdsMatInfoHeader* info, int triIdx, int, DrShdDataList* list);
    void shwShd_Mot(int shd, const MdsMatInfoHeader* info, int triIdx, int, DrShdDataList* list);
    void shwShd_MotT(int shd, const MdsMatInfoHeader* info, int triIdx, int, DrShdDataList* list);
    void shwShd_InstMotT(int shd, const MdsMatInfoHeader* info, int triIdx, int, DrShdDataList* list);
    // matIdx indexes the model's flag wave blocks (MdoFlagWaveRes::m_pData)
    void shwShd_Fw(int shd, const MdsMatInfoHeader* info, int triIdx, int matIdx, DrShdDataList* list);
    void shwShd_Spt_Inst(int shd, const MdsMatInfoHeader* info, int triIdx, int, DrShdDataList* list);
    void shwShd_Spt_InstT(int shd, const MdsMatInfoHeader* info, int triIdx, int, DrShdDataList* list);

    static const unsigned char s_pShwUseShdader[30];  // DrShdDataList::getShwObj index
    static const unsigned char s_pShwFethcDef[30];    // DrShdDataList::getFetchShader index
    static const unsigned char s_pShwFethcMof[30];    // the same while MdsMatInfoHeader::m_shdFlags bit 15 is set
    static const unsigned char s_pShwTypeDec[30];     // high nibble: setDecAType, low nibble: setDecBType
    static const unsigned char* s_pShwFethcTbl[2];    // s_pShwFethcDef, s_pShwFethcMof
    // The setters by shader number (30 entries in .data; DrMdoCtl's shadow passes call through it).
    static void (DrMdoShdSetShadow::*s_pShwMaterial[30])(int, const MdsMatInfoHeader*, int, int, DrShdDataList*);
};
}  // namespace ml

#endif
