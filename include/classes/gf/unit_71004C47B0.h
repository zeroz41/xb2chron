#ifndef CLASSES_GF_UNIT_71004C47B0_H
#define CLASSES_GF_UNIT_71004C47B0_H

#include "classes/gf/GfMenuObject.h"

namespace gf {
// Switch 2 menu objects of unit_71004C47B0 (no RTTI, no symbol, no Switch 1 counterpart). GfMenuManager's creator
// table news each one for the layout its comment names; only the constructor and size are known here.
// The class names are not the original's: they spell the layout's name.

// table lbl_7100E3A410, 0x188 bytes, layout "mnu308_mercenary_plus_root", constructor fn_71004C47B0
class GfMenuObjMnu308MercenaryPlusRoot : public ::gf::GfMenuObject {
public:
    GfMenuObjMnu308MercenaryPlusRoot(unsigned int handle);
    virtual ~GfMenuObjMnu308MercenaryPlusRoot();  // slot 0
    unsigned char pad_28[0x160];  // its fields are not written yet
};

// table lbl_7100E3A480, 0x40 bytes, layout "mnu308_mercenary_plus_stats", constructor fn_71004C4FD0
class GfMenuObjMnu308MercenaryPlusStats : public ::gf::GfMenuObject {
public:
    GfMenuObjMnu308MercenaryPlusStats(unsigned int handle);
    virtual ~GfMenuObjMnu308MercenaryPlusStats();  // slot 0
    unsigned char pad_28[0x18];  // its fields are not written yet
};
}  // namespace gf

#endif
