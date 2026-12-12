#ifndef CLASSES_GMK_GMKMAPOBJ_H
#define CLASSES_GMK_GMKMAPOBJ_H

#include "classes/gmk/AGmkBase.h"
#include "plugin/Bdat.h"

namespace gf { class GF_OBJ_HANDLE; }
#include "classes/gf/IGfObjListener.h"
namespace gmk { class GmkMapObjGob; }

namespace gmk {
// table 0x7100B6C2D8
class GmkMapObj : public ::gmk::AGmkBase {
public:
    // its size: the element size of its Vector<BdatInfo>::resize; the fields are not read yet
    class BdatInfo {
    public:
        BdatInfo() {}  // user-provided: Vector<BdatInfo>::resize stores only the defaults (pads left)
        void create(CBdatWrapper bdat, int row, const AGmkBase& gmk);
        // 2.0.0's symbols name them.
        bool isPopCondMatched(const mm::Vec3& pos) const;
        bool isDepopCondMatched(const mm::Vec3& pos) const;
        unsigned short m_condition = 0;  // the row's "Condition" (a GfGameCond id; 0: none)
        unsigned char m_priority = 0;    // the row's "Priority" (when the sheet has that column)
        // the row's "MissionID" (Switch 2: read while GfGameManager::fn_7100305E50 holds and the sheet has that
        // column; isPopCondMatched then wants it 0 or GmkMplus::sm_targetGmkBdatId)
        unsigned short m_missionId = 0;
        // squared distances from the row's Visible_XZ, Visible_Y, Invisible_XZ, Invisible_Y (an Invisible one
        // at most its Visible one becomes Visible + 1)
        float m_visibleXZSq = 0.0f;
        float m_visibleYSq = 0.0f;
        float m_invisibleXZSq = 0.0f;
        float m_invisibleYSq = 0.0f;
    };
    // user-provided (the defaults are stored, no zero fill); out of line on Switch 2: its list's
    // vector<GmkMapObj>::__append calls it
    GmkMapObj();
    virtual ~GmkMapObj() { dispose(); }  // slot 0
    virtual gmk::GmkType getGmkType() const;  // slot 2
    virtual void dispose();  // slot 5
    virtual void update(float);  // slot 6
    void disposeGobInst(bool);
    void createGobInst();
    // 2.0.0's symbols name them; update's tests (Switch 2 keeps canDepopGobInst out of line at 0x7100681DA0)
    bool canPopGobInst() const;
    bool canDepopGobInst() const;
    void reqDisposeGob(float wait, unsigned int arg) const;
    virtual void onGobEvent(gf::IGfObjListener::OBJEVT, gf::GF_OBJ_HANDLE*);  // slot 8
    // the row (as in the sibling gimmicks; the name is not the original's)
    const BdatInfo* getBdatInfo() const { return static_cast<const BdatInfo*>(m_createInfo.m_bdatInfo); }
    // its kind (TGmkList::getGmkType returns it; the name is not the original's)
    static const gmk::GmkType TYPE = gmk::GmkType(6);
    // its game object (GmkManager::collectGameObjs<GmkMapObj> reads it inline: none is -1; the names are not the
    // original's)
    gf::GF_OBJ_HANDLE* getGobInst() const { return m_gobInst; }
    gf::GF_OBJ_HANDLE* m_gobInst = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
    bool m_isDisp = true;  // 0x50 (the name is not the original's)
    // GmkMapGimmick::seqInit sets them for the map object its row links: linked, and whether that gimmick is still
    // unsolved; while linked the object pops only unsolved (bools: Switch 2 tests them with cmp #1; the names are
    // not the original's)
    bool m_gimmickLinked = false;
    bool m_gimmickUnsolved = false;
    unsigned char pad_53[0x1];
    // reqDisposeGob (const) stores its two arguments here (the names are not the original's)
    mutable float m_disposeWait = 0.0f;
    mutable unsigned int m_disposeArg = 0;  // the data ends here: Vector<T>::expand's implicit copy copies up to it; the rest is alignment
};
}  // namespace gmk

#endif
