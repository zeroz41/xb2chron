#ifndef CLASSES_GMK_GMKMPLUSFIELDGIMMICK_H
#define CLASSES_GMK_GMKMPLUSFIELDGIMMICK_H

#include "classes/gmk/AGmkBase.h"

namespace gf { class GF_OBJ_HANDLE; }
#include "classes/gf/IGfObjListener.h"
namespace gmk { class GmkMplusFieldGimmickGob; }

namespace gmk {
// Switch 2 only: the gimmick of kind 0x40 (getGmkType), table lbl_7100E475C8 (constructor fn_71006AA520), element
// (0x60 bytes) of the list TGmkList<GmkMplusFieldGimmick, ..., 'MPFG', ...> (table lbl_7100E4BB98) GmkSet::
// createGmkLists makes for kind 0x40. Named after the kind name the gimmick set's BDAT column is read with
// ("mplusFieldGimmick"; the class name is inferred, not the original's). It is laid out and run like GmkTbox: its
// object comes from a row of RSC_MPlusGmkList (GfObjFactory::fn_7100607A80) while the mplus wave it names runs.
class GmkMplusFieldGimmick : public ::gmk::AGmkBase {
public:
    // its row (0x14 bytes; the column names are the original's, the field names not)
    class BdatInfo {
    public:
        BdatInfo() {}  // user-provided: vector<BdatInfo>::__append stores only the defaults (its pad left)
        // out of line (initGmkBdatInfo calls it with the table itself)
        void create(unsigned char* fp, int row, const AGmkBase& gmk);
        unsigned short m_condition = 0;     // 0x0: "Condition" (a GfGameCond id; 0: none)
        unsigned char m_distThreshold = 0;  // 0x2: "distThreshold" (not read by its code)
        unsigned char m_waveNo = 0;         // 0x3: "waveNo": the mplus wave it shows in (1 also before the first)
        float m_spawnWaitTime = 0.0f;      // 0x4: its RSC_MPlusGmkList row's "spawnWaitTime"
        unsigned short m_missionId = 0;     // 0x8: "MissionID" (when the sheet has it): GmkMplus::sm_targetGmkBdatId's
        float m_visibleRadiusSq = 0.0f;    // 0xC: its RSC_MPlusGmkList row's "visible_Radius", squared
        float m_invisibleRadiusSq = 0.0f;  // 0x10: its RSC_MPlusGmkList row's "invisible_Radius", squared
    };
    // its data (m_createInfo.m_data; the names are not the original's)
    struct Data {
        unsigned char pad_0[0x4];
        unsigned char m_scale;  // 0x4: its object's initial scale, in tenths
    };
    // out of line (vector<GmkMplusFieldGimmick>::__append calls it)
    GmkMplusFieldGimmick();
    // weak (tail of the unit)
    virtual ~GmkMplusFieldGimmick() { dispose(); }  // slot 0
    virtual gmk::GmkType getGmkType() const { return TYPE; }  // slot 2
    virtual void create(gmk::AGmkBase::CreateInfo const& info);  // slot 4
    virtual void dispose();  // slot 5
    virtual void update(float dt);  // slot 6
    virtual void debugDraw() const;  // slot 7
    virtual void onGobEvent(gf::IGfObjListener::OBJEVT evt, gf::GF_OBJ_HANDLE* handle);  // slot 8
    virtual void onPlayerAccessed(gf::GF_OBJ_HANDLE* handle);  // slot 9
    // Switch 2 only (placeholder name): makes its object untargetable and marks it taken; then update has the
    // object destroyed once the timer reaches m_takenWait (gf::GfFieldGmkDropitem::fn_710054E380 calls it)
    void fn_71006AA560();
    // update's tests and its object maker (the names follow GmkMapObj's; not the original's)
    bool canPopGobInst() const;
    void createGobInst();
    bool canDepopGobInst() const;
    const BdatInfo* getBdatInfo() const { return static_cast<const BdatInfo*>(m_createInfo.m_bdatInfo); }
    const Data* getData() const { return reinterpret_cast<const Data*>(m_createInfo.m_data); }
    static const gmk::GmkType TYPE = gmk::GmkType(0x40);
    // its game object (dispose clears its user data, destroys it and stores -1; the names are not the original's)
    gf::GF_OBJ_HANDLE* m_gob = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
    bool m_isDisp = true;  // 0x50: createGobInst shows the object by it
    bool m_isTaken = false;  // 0x51: fn_71006AA560 sets it; no object pops while it is set
    float m_takenWait = 0.0f;  // 0x54: how long a taken object stays (nothing stores it in this module)
    // 0x58: counts up to the row's spawnWaitTime before the object pops, and up to m_takenWait once it is taken
    float m_timer = 0.0f;
};
}  // namespace gmk

#endif
