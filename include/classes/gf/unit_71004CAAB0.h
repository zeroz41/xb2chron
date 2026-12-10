#ifndef CLASSES_GF_UNIT_71004CAAB0_H
#define CLASSES_GF_UNIT_71004CAAB0_H

#include "classes/gf/GfMenuObject.h"

namespace gf {
// Switch 2 menu objects of unit_71004CAAB0 (no RTTI, no symbol, no Switch 1 counterpart). GfMenuManager's creator
// table news each one for the layout its comment names; only the constructor and size are known here.
// The class names are not the original's: they spell the layout's name.

// table lbl_7100E3A588, 0x28 bytes, layout "mnu302_time", constructor fn_71004CCC00
class GfMenuObjMnu302Time : public ::gf::GfMenuObject {
public:
    GfMenuObjMnu302Time(unsigned int handle);
    virtual ~GfMenuObjMnu302Time();  // slot 0
};

// table lbl_7100E3A518, 0x828 bytes, layout "mnu307_telop", constructor fn_71004CAC00
class GfMenuObjMnu307Telop : public ::gf::GfMenuObject {
public:
    GfMenuObjMnu307Telop(unsigned int handle);
    virtual ~GfMenuObjMnu307Telop();  // slot 0
    unsigned char pad_28[0x800];  // its fields are not written yet
};

// table lbl_7100E3A5F8, 0x48 bytes, layout "mnu323_tips", constructor fn_71004CD340
class GfMenuObjMnu323Tips : public ::gf::GfMenuObject {
public:
    GfMenuObjMnu323Tips(unsigned int handle);
    virtual ~GfMenuObjMnu323Tips();  // slot 0
    unsigned char pad_28[0x20];  // its fields are not written yet
};
}  // namespace gf

#endif
