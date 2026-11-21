#ifndef CLASSES_GF_GFMENUCHARDATAADAPTER_ICONVERTER_H
#define CLASSES_GF_GFMENUCHARDATAADAPTER_ICONVERTER_H

#include "classes/gf/GfMenuCharDataAdapter.h"

namespace gf {
// table none (its derived classes'): the object an adapter shows; change* reach the converter of their kind through
// the from* slots (nullptr for another kind)
class GfMenuCharDataAdapter::IConverter {
public:
#ifdef XC2_SW2
    // Switch 2: a virtual destructor in slots 0 and 1 (PartyDriverConverter's table 0x7100E30EE0 starts with an empty
    // destructor and a deleting one freeing 0x10 bytes; ~GfMenuCharDataAdapter deletes the converter through slot 1)
    virtual ~IConverter() {}
#endif
    virtual void getCharData(unsigned char& objType, unsigned int& objId) = 0;  // slot 0
    virtual GfObjConverter* fromGfObj();  // slot 1
    virtual PartyDriverConverter* fromPartyDriver();  // slot 2
    virtual PartyBladeConverter* fromPartyBlade();  // slot 3
};
}  // namespace gf

#endif
