#ifndef CLASSES_GMK_GMKMPLUSESCORTGIMMICK_H
#define CLASSES_GMK_GMKMPLUSESCORTGIMMICK_H

#include "classes/gmk/AGmkBase.h"
#include "plugin/Bdat.h"

namespace gf { class GF_OBJ_HANDLE; }
#include "classes/gf/IGfObjListener.h"
namespace gmk { class GmkMplusEscortGimmickGob; }

namespace gmk {
// Switch 2 only: the gimmick of kind 0x41 (getGmkType), table lbl_7100E47630 (constructor fn_71006AB1B0), element
// (0x58 bytes) of the list TGmkList<GmkMplusEscortGimmick, ..., 'MPES', ...> (table lbl_7100E4BC40) GmkSet::
// createGmkLists makes for kind 0x41. Named after the kind name the gimmick set's BDAT column is read with
// ("mplusEscortGimmick"; the class name is inferred, not the original's). It is laid out and run like GmkMapObj: its
// object comes from a row of RSC_MPlusEscortGmkList (GfObjFactory::fn_7100607BC0) while its mission is the target.
class GmkMplusEscortGimmick : public ::gmk::AGmkBase {
public:
    // its row (0x18 bytes; the column names are the original's, the field names follow GmkMapObj::BdatInfo's)
    class BdatInfo {
    public:
        BdatInfo() {}  // user-provided: vector<BdatInfo>::__append stores only the defaults (the pad left)
        // out of line (initGmkBdatInfo calls it)
        void create(CBdatWrapper bdat, int row, const AGmkBase& gmk);
        // out of line (update calls it); isDepopCondMatched is inline in canDepopGobInst
        bool isPopCondMatched(const mm::Vec3& pos) const;
        bool isDepopCondMatched(const mm::Vec3& pos) const;
        unsigned short m_condition = 0;     // 0x0: "Condition" (a GfGameCond id; 0: none)
        unsigned char m_distThreshold = 0;  // 0x2: "distThreshold" (not read by its code)
        unsigned char m_priority = 0;       // 0x3: "Priority" (when the sheet has it)
        unsigned short m_missionId = 0;     // 0x4: "MissionID" (when the sheet has it): GmkMplus::sm_targetGmkBdatId's
        // squared distances from the row's Visible_XZ, Visible_Y, Invisible_XZ, Invisible_Y
        float m_visibleXZSq = 0.0f;
        float m_visibleYSq = 0.0f;
        float m_invisibleXZSq = 0.0f;
        float m_invisibleYSq = 0.0f;
    };
    // out of line (vector<GmkMplusEscortGimmick>::__append calls it)
    GmkMplusEscortGimmick();
    // weak (tail of the unit)
    virtual ~GmkMplusEscortGimmick() { dispose(); }  // slot 0
    virtual gmk::GmkType getGmkType() const { return TYPE; }  // slot 2
    virtual void dispose();  // slot 5
    virtual void update(float dt);  // slot 6
    virtual void onGobEvent(gf::IGfObjListener::OBJEVT evt, gf::GF_OBJ_HANDLE* handle);  // slot 8
    // update's tests and object maker (as GmkMapObj's; the names are not the original's)
    void disposeGobInst(bool req);
    void createGobInst();
    bool canPopGobInst() const;
    bool canDepopGobInst() const;
    const BdatInfo* getBdatInfo() const { return static_cast<const BdatInfo*>(m_createInfo.m_bdatInfo); }
    static const gmk::GmkType TYPE = gmk::GmkType(0x41);
    // its game object (the names follow GmkMapObj's; not the original's)
    gf::GF_OBJ_HANDLE* m_gobInst = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
    bool m_isDisp = true;  // 0x50: createGobInst shows the object by it
    // 0x51, 0x52: while linked the object pops only unsolved (as GmkMapObj's; nothing in this module sets them)
    bool m_gimmickLinked = false;
    bool m_gimmickUnsolved = false;
    float m_disposeWait = 0.0f;  // 0x54: disposeGobInst(true) fades the object out over it
};
}  // namespace gmk

#endif
