#ifndef CLASSES_ML_DRMDLBASE_H
#define CLASSES_ML_DRMDLBASE_H

namespace ml { class DrMdlObj; }
namespace ml { class DrMdoSmlShadowMan; }
namespace ml { class DrPixlShadowCacheObj; }

namespace ml {
// table none (its derived classes')
class DrMdlBase {
public:
    // inline in DrMdoCtl's and DrMdoGrpObj's constructors (no symbol of its own)
    // assigned in the body: DrMdoGrpObj(int, unsigned int) stores m_pNext, m_viewNum, m_groups in this order
    explicit DrMdlBase(int viewNum)
        : m_pPrev() {
        m_pNext = nullptr;
        m_viewNum = viewNum;
        m_groups = 0;
        m_mdlType = 0;
        pad_1D = 0;
        m_listIdx = 0;
        m_deleteWait = 0;
        m_dispFlags = 3;
    }
    virtual ~DrMdlBase() {}  // slot 0
    virtual void update() = 0;  // slot 2
    virtual void dispOffUpdate() {}  // slot 3
    virtual void noOffScreenUpdate() {}  // slot 4
    virtual void resourceInit() = 0;  // slot 5
    virtual void shadowRender() {}  // slot 6
    virtual bool shadowCacheRender(ml::DrPixlShadowCacheObj&);  // slot 7
    virtual void shadowCacheAddRender(int) {}  // slot 8
    virtual void shadowCacheOnlyRender() {}  // slot 9
    virtual void shadowPartsRender(int) {}  // slot 10
    virtual void callShadowCacheUpdate(unsigned long) {}  // slot 11
    virtual void occRender() {}  // slot 12
    virtual bool cloneMdlObj(ml::DrMdlObj*) { return false; }  // slot 13
    virtual void chageShadowObject(ml::DrMdoSmlShadowMan*) {}  // slot 14
    virtual void setDisp(bool);  // slot 15
    virtual void setDeleteCall(int);  // slot 16
    // slot 17 (SW2): readies a model kept in DrMdlMan's reuse list (DrMdlMan::fn_71007D3980 inlines this body;
    // DrMdoCtlNom's override, 0x710080DCD0, starts with it, then shows the model, rewinds it and keeps the name);
    // DrMdoGrpList::fn_7100871890 calls it with no name, DrMdoGrpObj::createInstantMdl with its name and value
    virtual void fn_71007D4920(const char* name, int value) {
        m_deleteWait = 0xF0;
        m_dispFlags &= ~0x38;
    }
    // slot 18 (SW2): whether this pooled model can serve a request for res/name/value (DrMdlMan::fn_71007D38C0
    // takes the first that does; the base never can)
    virtual bool fn_71007D4940(const void* res, const char* name, int value) { return false; }

    // DrMdoGrpObj's constructor and DrMdoMat's chain share these fields (the names are not the original's)
    DrMdlBase* m_pPrev;  // 0x8, the previous object of DrMdlMan's list (the name is not the original's)
    DrMdlBase* m_pNext;  // 0x10, the next object of the list DrMdoGrpObj's render passes walk
    // DrMdlObj's getGroups/setGroups read it
    short m_groups;  // 0x18
    short m_viewNum;  // 0x1A, DrMdoGrpObj's constructor argument; chageShadowObject passes it as the view number
    // the model's kind: 0 is a DrMdoCtlNom (the ScnObjAcc* accessors then use its data), ScnObjAccSeamPos takes
    // data at different offsets for 1 and 3 (the name is not the original's)
    unsigned char m_mdlType;  // 0x1C
    unsigned char pad_1D;
    // Switch 2: the DrMdoGrpList list (DrMdoGrpObj group) the model belongs to, clamped below m_listMax (the name is
    // not the original's)
    unsigned short m_listIdx;
    // 0x20 (SW2): frames a model waits in DrMdlMan's reuse list (slot 17 sets 240; DrMdlMan's per-frame pass,
    // 0x71007D0600, counts it down and moves it to the delete list at 0). The name is not the original's
    short m_deleteWait;
    unsigned int m_dispFlags;  // 0x24
};
}  // namespace ml

#endif
