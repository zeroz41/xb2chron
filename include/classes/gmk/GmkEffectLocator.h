#ifndef CLASSES_GMK_GMKEFFECTLOCATOR_H
#define CLASSES_GMK_GMKEFFECTLOCATOR_H

#include "classes/gmk/AGmkBase.h"
namespace gmk { class GmkEffectLocatorGob; }

namespace gmk {
// table 0x7100B6FE50
class GmkEffectLocator : public ::gmk::AGmkBase {
public:
    // empty: its Vector<BdatInfo>::resize is the empty-element form (no element stores)
    class BdatInfo {};
    GmkEffectLocator() {}
    // inline: Switch 2's deleting destructor is the sized delete alone (the base destructor inlined and its stores
    // dropped), and slot 0 is the base's
    virtual ~GmkEffectLocator() {}  // slot 0
    virtual gmk::GmkType getGmkType() const;  // slot 2
    virtual bool isValid() const;  // slot 3
    // its kind (TGmkList::getGmkType returns it; the name is not the original's)
    static const gmk::GmkType TYPE = gmk::GmkType(14);
};
}  // namespace gmk

#endif
