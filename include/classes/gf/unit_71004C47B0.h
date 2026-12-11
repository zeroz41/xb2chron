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
    // fn_71004C4810: GfMenuObjMercenaryRoot::openBg's twin (the same code, attached object 0x92 for the twin's
    // 0x4D): sends event 0x21 with the image to the background; GfMenuObjMnu308MercenaryPlusRpt::seqStart calls it
    // where the twin's report calls GfMenuObjMercenaryRoot::openBg (the name is the twin's, not the original's)
    static void openBg(int image);
    unsigned char pad_28[0x160];  // its fields are not written yet
};

// table lbl_7100E3A480, 0x40 bytes, layout "mnu308_mercenary_plus_stats", constructor fn_71004C4FD0
class GfMenuObjMnu308MercenaryPlusStats : public ::gf::GfMenuObject {
public:
    GfMenuObjMnu308MercenaryPlusStats(unsigned int handle);
    virtual ~GfMenuObjMnu308MercenaryPlusStats();  // slot 0
    // Placeholder names (no symbol): this menu's GfMenuObjCmnStatus::openBlStatus/closeBlStatus. fn_71004C5140
    // sends the open event (0x21, with both parameters) to LAY_status_bl of the object attached as call 0x93;
    // fn_71004C51D0 its close (GfMenuObjMnu308MercenaryPlusForm's FormListener calls both where the twin
    // GfMenuObjMercenaryForm's calls GfMenuObjCmnStatus's)
    // the parameter names are not the original's: they go to the open event's m_param0 and m_param1 (callers
    // pass 0 and -1)
    static void fn_71004C5140(unsigned int eventKind, int eventIndex);
    static void fn_71004C51D0();
    unsigned char pad_28[0x18];  // its fields are not written yet
};
}  // namespace gf

#endif
