#ifndef CLASSES_GF_GFMENUGFOBJADAPTER_ICONVERTER_H
#define CLASSES_GF_GFMENUGFOBJADAPTER_ICONVERTER_H

#include "classes/gf/GfMenuGfObjAdapter.h"

namespace gf {
// table none (its derived classes')
class GfMenuGfObjAdapter::IConverter {
public:
#ifdef XC2_SW2
    // SW2 gives it a virtual destructor (its converters' tables start with two destructor slots, the deleting one
    // a sized delete; ~GfMenuGfObjAdapter calls slot 1): every later slot is two higher
    virtual ~IConverter() {}
#endif
    virtual GF_OBJ_HANDLE* getGfObjHandle() = 0;  // slot 0: the object to show now
    // itself as a PartyDriverConverter / PartyBladeConverter when it is one, none otherwise
    virtual PartyDriverConverter* fromPartyDriver() { return nullptr; }  // slot 1
    virtual PartyBladeConverter* fromPartyBlade() { return nullptr; }  // slot 2
};
}  // namespace gf

#endif
