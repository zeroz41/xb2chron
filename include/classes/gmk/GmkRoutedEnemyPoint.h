#ifndef CLASSES_GMK_GMKROUTEDENEMYPOINT_H
#define CLASSES_GMK_GMKROUTEDENEMYPOINT_H

#include "classes/gmk/GmkRoutePoint.h"

namespace gmk {
// table 0x7100B71990
class GmkRoutedEnemyPoint : public ::gmk::GmkRoutePoint {
public:
    // empty: its Vector<BdatInfo>::resize is the empty-element form (no element stores)
    class BdatInfo {
    public:
        // inline and empty: initGmkBdatInfo reads the table pointer (getBindedBdatFp) and stores nothing
        void create(CBdatWrapper bdat, int row, const AGmkBase& gmk) {}
    };
    GmkRoutedEnemyPoint() {}  // user-provided: a defaulted one would zero-fill on value-initialization
    // inline: Switch 2 emits its destructor with the table at the end of the unit and its deleting destructor is the
    // sized delete alone (the body inlined and its stores dropped)
    virtual ~GmkRoutedEnemyPoint() { dispose(); }  // slot 0
    virtual gmk::GmkType getGmkType() const;  // slot 2
    // its kind (TGmkList::getGmkType returns it; the name is not the original's)
    static const gmk::GmkType TYPE = gmk::GmkType(0x2);
};
}  // namespace gmk

#endif
