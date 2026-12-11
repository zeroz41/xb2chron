#ifndef CLASSES_GF_UNIT_71004B47C0_H
#define CLASSES_GF_UNIT_71004B47C0_H

#include "classes/gf/GfMenuObject.h"

namespace gf {
// Switch 2 menu objects of unit_71004B47C0 (no RTTI, no symbol, no Switch 1 counterpart). GfMenuManager's creator
// table news each one for the layout its comment names; only the constructor and size are known here.
// The class names are not the original's: they spell the layout's name.

// table lbl_7100E39D78, 0xF0 bytes, layout "mnu303_fever", constructor fn_71004B4920
class GfMenuObjMnu303Fever : public ::gf::GfMenuObject {
public:
    GfMenuObjMnu303Fever(unsigned int handle);
    virtual ~GfMenuObjMnu303Fever();  // slot 0
    // static calls on the menu attached under 0x8A, the id its initialize (fn_71004B4A20) attaches it under:
    // GfWaveBattleMenuContexts calls them (the names are placeholders)
    static void fn_71004B47C0(GfMenuCallContext* context);
    static void fn_71004B4840();
    static void fn_71004B48B0();
    unsigned char pad_28[0xC8];  // its fields are not written yet
};

// table lbl_7100E39E78, 0x9F8 bytes, layout "mnu308_mercenary_plus_form", constructor fn_71004B5550
class GfMenuObjMnu308MercenaryPlusForm : public ::gf::GfMenuObject {
public:
    GfMenuObjMnu308MercenaryPlusForm(unsigned int handle);
    virtual ~GfMenuObjMnu308MercenaryPlusForm();  // slot 0
    unsigned char pad_28[0x9D0];  // its fields are not written yet
};
}  // namespace gf

#endif
