#ifndef CLASSES_GF_UNIT_71004B01E0_H
#define CLASSES_GF_UNIT_71004B01E0_H

#include "classes/gf/GfMenuObject.h"

namespace gf {
// Switch 2 menu objects of unit_71004B01E0 (no RTTI, no symbol, no Switch 1 counterpart). GfMenuManager's creator
// table news each one for the layout its comment names; only the constructor and size are known here.
// The class names are not the original's: they spell the layout's name.

// table lbl_7100E39AC0, 0x8F8 bytes, layout "mnu300_bonus", constructor fn_71004B01E0
class GfMenuObjMnu300Bonus : public ::gf::GfMenuObject {
public:
    GfMenuObjMnu300Bonus(unsigned int handle);
    virtual ~GfMenuObjMnu300Bonus();  // slot 0
    unsigned char pad_28[0x8D0];  // its fields are not written yet
};

// table lbl_7100E39CE0, 0x2B8 bytes, layout "mnu305_enemystatus", constructor fn_71004B25B0
class GfMenuObjMnu305EnemyStatus : public ::gf::GfMenuObject {
public:
    GfMenuObjMnu305EnemyStatus(unsigned int handle);
    virtual ~GfMenuObjMnu305EnemyStatus();  // slot 0
    unsigned char pad_28[0x290];  // its fields are not written yet
};
}  // namespace gf

#endif
