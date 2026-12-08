#ifndef CLASSES_GMK_GMKANTIBLADEAREA_H
#define CLASSES_GMK_GMKANTIBLADEAREA_H

#include "classes/gmk/AGmkBase.h"
#include "plugin/Bdat.h"
#include "classes/gmk/IGmkPhantomEventListener.h"
#include "classes/gmk/GmkPhantom.h"
namespace gmk { class GmkAntiBladeAreaGob; }

namespace gmk {
// table 0x7100B6E2A8; base at 0x48 IGmkPhantomEventListener (its secondary table 0x7100B6E320: offset -0x48 and the
// override thunks; Vector<GmkAntiBladeArea>::expand stores IGmkPhantomEventListener's table there when copying)
// 16-aligned: TGmkList::createGmk reserves its Vector with alignment 16 (the 16-aligned field is not typed yet)
// base at 0x50 mm::mtl::IntrusiveListNodeBase: a list node initialized with the bases, before the gimmick's tables are
// stored (Vector<GmkAntiBladeArea>::expand stores IGmkPhantomEventListener's table at 0x48, then copies 0x50..0x60,
// then the gimmick's tables; construct_n<GmkAntiBladeArea> links it to itself). IGmkPhantomEventListener itself is 8
// bytes (GmkDoor has fw::ColiUserData at 0x50).
class alignas(16) GmkAntiBladeArea : public ::gmk::AGmkBase, public IGmkPhantomEventListener,
                                     public ::mm::mtl::IntrusiveListNodeBase {
public:
    // its size: the element size of Vector<BdatInfo>::resize 0x710062A048 (zero-filled)
    class BdatInfo {
    public:
        // its row's id (GfFieldGimmick::getBdatIdOfActiveGmkAntiBladeArea returns it; the name is not the
        // original's)
        unsigned short m_bdatId = 0;  // read from its "BTL_MapRevId" column
        // inline: initGmkBdatInfo inlines it (no symbol); the column names are the original's, the field names not
        void create(CBdatWrapper bdat, int row, const AGmkBase& gmk) {
            m_bdatId = 0;  // the original stores 0 before reading the column
            m_bdatId = (unsigned short)Bdat::getValCheck(bdat.m_fp, "BTL_MapRevId", row, 2);
        }
    };
    const BdatInfo* getBdatInfo() const { return static_cast<const BdatInfo*>(m_createInfo.m_bdatInfo); }
    // user-provided: construct_n<GmkAntiBladeArea> stores the defaults below only (no zero fill of the element first)
    GmkAntiBladeArea() {}
    virtual ~GmkAntiBladeArea() { dispose(); }  // slot 0
    virtual gmk::GmkType getGmkType() const;  // slot 2
    virtual void create(gmk::AGmkBase::CreateInfo const&);  // slot 4
    virtual void dispose();  // slot 5
    virtual void debugDraw() const;  // slot 7
    virtual void onEnterPhantom(gmk::IGmkPhantomEventListener::OnEnterInfo const&);  // slot 11
    virtual void onLeavePhantom(gmk::IGmkPhantomEventListener::OnLeaveInfo const&);  // slot 12
    // its kind (TGmkList::getGmkType returns it; the name is not the original's)
    static const gmk::GmkType TYPE = gmk::GmkType(56);
    GmkPhantom m_phantom;  // 0x60: the destructor destroys it (the name is not the original's)
    // fields: size from TGmkList::getInst's stride
};
}  // namespace gmk

#endif
