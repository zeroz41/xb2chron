#ifndef CLASSES_ML_DRMDOCTLNOM_H
#define CLASSES_ML_DRMDOCTLNOM_H

#include "classes/ml/DrMdlObj.h"
#include "ml/DrMdoNomClone.h"
#include "mm/mtl/FixStr.h"

namespace ml { class DrCalcViewWork; }
namespace ml { class DrMdlObj; }
namespace ml { class DrPixlShadowCacheObj; }
namespace ml { class DrResMdoMeshObj; }
namespace ml { class DrResMdoLight; }
namespace ml { class DrResMdoShdObj; }
namespace cloud { class CloudMdlDataObj; }
namespace ml { class DrResMdoVtxMeshObj; }
namespace mm { class Col3; }
namespace ml { class DrResChkList; }
namespace ml { class DrResClip; }
namespace ml { class DrResMdoAlpTbl; }
namespace ml { class DrResMdoSortNom; }
namespace ml { class DrMdoNomAfterImage; }
namespace ml { class DrResMdoLodObj; }
namespace ml { class DrResEtcPamObj; }
namespace ml { class DrResMdoMorpObj; }
namespace ml { class DrResMdoSortNomFastApha; }
namespace ml { class DrResMdoSortNomLastApha; }
namespace ml { class DrResMdoSortNomCldBackApha; }
namespace ml { struct MdsMdlTopHeader; }

namespace ml {
// table 0x7100B7B848
class DrMdoCtlNom : public ::ml::DrMdlObj {
public:
    DrMdoCtlNom(const void* data, const char* name, DrMan* drMan, int viewNum);  // DrMdlMan::createMdl news it
    virtual ~DrMdoCtlNom();  // slot 0
    virtual void update();  // slot 2
    virtual void dispOffUpdate();  // slot 3
    virtual void resourceInit();  // slot 5
    virtual void shadowRender();  // slot 6
    virtual bool shadowCacheRender(ml::DrPixlShadowCacheObj&);  // slot 7
    virtual void shadowCacheOnlyRender();  // slot 9
    virtual void callShadowCacheUpdate(unsigned long);  // slot 11
    virtual void occRender();  // slot 12
    virtual bool cloneMdlObj(ml::DrMdlObj*);  // slot 13
    virtual void setDisp(bool);  // slot 15
    virtual void setDeleteCall(int);  // slot 16
    // slot 17 (SW2, 0x710080DCD0): DrMdlBase's reset, then shown, rewound to frame 0, and given the name and value
    // it is reused for
    virtual void fn_71007D4920(const char* name, int value);
    // slot 18 (SW2, 0x710080DD50): whether it was made from res and was last reused for name and value
    virtual bool fn_71007D4940(const void* res, const char* name, int value);
    void callNomSetupRender();
    void callZSortNomZpreePassRender();
    void callZSortThicknessRenderFirst();
    void callZSortThicknessRenderSecond();
    void callZSortNomRender();
    void callZSortGBuffRender();
    void callZSortLightPrePassRender();
    void callZSortNomAlphaRender();
    void callZSortNomSpAlphaRender();
    void callZSortNomRefractionRender();
    void callLastAlphaNomRender();
    void callFastAlphaNomRender();
    void callCldBackAlphaNomRender();
    void createAfterImage(float, float, float, const mm::Col3&, float, float, float, const mm::Col3&, float, float,
                          float);
    void releaseAfterImage();
    void releaseNom();
    void nomCallRender(int pass);
    void lastAlphaCallRender();
    void fastAlphaCallRender();
    void cldBackAlphaCallRender();
    void nomRender(const MdsMdlTopHeader*, DrResChkList*);
    void shwRender(const MdsMdlTopHeader*, DrResChkList*);
    void zPrePassRender();
    void thicknessRender(bool);
    void shadowMapDirRender(int);
    void stmResSetup();
    void updateNom();
    void createShadowRenderList(bool);
    void updateRimBloomCalcUniformBlock();
    void updateMdlUniformBlock();
    void updateVanishEffectParams();
    void updateAfterImage();
    // the screen area the bound box (m_center +- m_extent, at least 1) covers through view's matrix, into
    // m_outLineDist
    void calcScreenShare(DrCalcViewWork* view);

    // What m_alphaSort points to: setupWorkMdl places it in the work buffer (0x30 bytes) and fills each sort object
    // and its per-MdoWrkMatRes::m_mdlTopNum check-list table when the model has that alpha pass. The type and field
    // names are not the original's.
    struct AlphaSortWork {
        DrResMdoSortNomFastApha* m_fast;  // 0x0
        DrResMdoSortNomLastApha* m_last;  // 0x8
        DrResMdoSortNomCldBackApha* m_cldBack;  // 0x10
        DrResChkList** m_fastChk;  // 0x18, fastAlphaCallRender's
        DrResChkList** m_lastChk;  // 0x20, lastAlphaCallRender's
        DrResChkList** m_cldBackChk;  // 0x28, cldBackAlphaCallRender's
    };

    // the ScnObjAcc* accessors read these when DrMdoMat::m_mdlType is 0 (the names are not the original's)
    unsigned char pad_18C[0x4];  // DrMdoNode ends at 0x18C
    // 0x190: per MdoWrkMatRes::m_mdlTopNum top header, one check list per pass: [0..5] by m_renderPass
    // (nomCallRender), [6] directional shadow, [7] thickness (the name is not the original's)
    DrResChkList* (*m_passChk)[8];
    // 0x198: the check-list nodes; a node's m_next is 1 + the index of the next one, 0 ends the list (the name
    // is not the original's)
    DrResChkList* m_chkPool;
    unsigned char pad_1A0[0x8];
    // SW2 0x5B8: setupWorkMdl's one allocation the work objects are placed in; releaseNom frees it (the name is not
    // the original's)
    void* m_workBuf;
    // SW2 0x5C0: placed at the start of m_workBuf by setupWorkMdl; releaseNom destroys it (the name is not the
    // original's)
    DrResMdoSortNom* m_sortNom;
    AlphaSortWork* m_alphaSort;  // 0x1B8 (the name is not the original's)
    DrResMdoAlpTbl* m_alpTbl;  // SW2 0x5D0, releaseNom releases it (the name is not the original's)
    DrResMdoMorpObj* m_morpObj;  // 0x1C8, callNomSetupRender updates it (the name is not the original's)
    // 0x1D0: updateRimBloomCalcUniformBlock sets the rim bloom shader's parm in it (the name is not the original's)
    DrResMdoShdObj* m_shdObj;
    DrResMdoVtxMeshObj* m_vtxMesh;  // 0x1D8, ScnObjAccMdlParticle's
    // 0x1E0: setDisp and setDeleteCall pass the display state on to it (the name is not the original's)
    DrResMdoLight* m_light;
    DrResMdoMeshObj* m_mesh;  // 0x1E8, ScnObjAccResSubMesh's
    // 0x1F0: setupWorkMdl creates it in the work buffer; the alpha passes hand its m_dispBits to createWeightVtx
    // (the name is not the original's)
    DrResMdoLodObj* m_lodObj;
    // 0x1F8 (SW2 0x608): occRender's box query; releaseNom destroys it in place (the name is not the original's)
    DrResClip* m_clip;
    DrResEtcPamObj* m_etcParams;  // 0x200, ScnObjAccEtcParams's
    // 0x210: setDeleteCall stops its display (the name is not the original's)
    cloud::CloudMdlDataObj* m_cldMdlData;
    // 0x218: the after image updateAfterImage shows; it takes over m_afterImageStock[s_nDblStockIdx] (the name is
    // not the original's)
    DrMdoNomAfterImage* m_afterImage;
    // 0x220: by DrMan::s_nDblStockIdx, the after image createAfterImage made (the name is not the original's)
    DrMdoNomAfterImage* m_afterImageStock[2];
    // 0x230, callShadowCacheUpdate clears the bits it is given (the name is not the original's)
    unsigned long m_shadowCacheBits;
    // 0x640 (SW2): the constructor's name argument; it looks for "bl004001" in it, DrMdoNomAfterImage::create
    // copies it (the name is not the original's)
    const char* m_name;
    // 0x648 (SW2): the name slot 17 last reused the model for, compared by slot 18 (the name is not the original's)
    mm::mtl::FixStr<64> m_reuseName;
    int m_reuseValue;  // 0x68C (SW2): slot 17's value, compared by slot 18 (the name is not the original's)
};
}  // namespace ml

#endif
