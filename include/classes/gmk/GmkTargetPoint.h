#ifndef CLASSES_GMK_GMKTARGETPOINT_H
#define CLASSES_GMK_GMKTARGETPOINT_H

#include "classes/gmk/AGmkBase.h"
namespace gmk { class GmkTargetPointGob; }

namespace gmk {
// table 0x7100B71710
class GmkTargetPoint : public ::gmk::AGmkBase {
public:
    // empty: its Vector<BdatInfo>::resize is the empty-element form (no element stores)
    class BdatInfo {};
    GmkTargetPoint() {}
    // inline: its deleting destructor inlines it (an out-of-line one is called through its D1 alias)
    virtual ~GmkTargetPoint() { dispose(); }  // slot 0
    virtual gmk::GmkType getGmkType() const;  // slot 2
    virtual bool isValid() const;  // slot 3
    // its kind (TGmkList::getGmkType returns it; the name is not the original's)
    static const gmk::GmkType TYPE = gmk::GmkType(53);
};
}  // namespace gmk

#endif
