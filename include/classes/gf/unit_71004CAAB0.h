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
    // static calls on the menu attached under 0x89, the id its initialize (fn_71004CCC70) attaches it under (each
    // finds its "LAY_time"): GfWaveBattleMenuContexts calls them (the names are placeholders)
    static void fn_71004CCE20();
    static void fn_71004CCEC0();
    static void fn_71004CCF40();
    static void fn_71004CCFC0();
};

// table lbl_7100E3A518, 0x828 bytes, layout "mnu307_telop", constructor fn_71004CAC00
class GfMenuObjMnu307Telop : public ::gf::GfMenuObject {
public:
    GfMenuObjMnu307Telop(unsigned int handle);
    virtual ~GfMenuObjMnu307Telop();  // slot 0
    // static calls on a context: each passes fn_71004CAAC0 its kind (0-2: the menu attached under 0x8F, 0x90, 0x91,
    // the ids its initialize (fn_71004CAEB0) attaches it under) and two more values; GfWaveBattleMenuContexts calls
    // them (the names are placeholders)
    static void fn_71004CAAB0(GfMenuCallContext* context);
    static void fn_71004CABA0(GfMenuCallContext* context);
    static void fn_71004CABB0(GfMenuCallContext* context);
    static void fn_71004CABC0(GfMenuCallContext* context);
    static void fn_71004CABD0(GfMenuCallContext* context);
    static void fn_71004CABE0(GfMenuCallContext* context);
    static void fn_71004CABF0(GfMenuCallContext* context);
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
