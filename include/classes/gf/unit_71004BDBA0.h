#ifndef CLASSES_GF_UNIT_71004BDBA0_H
#define CLASSES_GF_UNIT_71004BDBA0_H

#include "classes/gf/GfMenuObject.h"

namespace gf {
// Switch 2 menu objects of unit_71004BDBA0 (no RTTI, no symbol, no Switch 1 counterpart). GfMenuManager's creator
// table news each one for the layout its comment names; only the constructor and size are known here.
// The class names are not the original's: they spell the layout's name.

// table lbl_7100E3A200, 0x28 bytes, layout "mnu304_pcstatus", constructor fn_71004C0D60
class GfMenuObjMnu304PcStatus : public ::gf::GfMenuObject {
public:
    GfMenuObjMnu304PcStatus(unsigned int handle);
    virtual ~GfMenuObjMnu304PcStatus();  // slot 0
};

// table lbl_7100E3A120, 0xE8 bytes, layout "mnu306_mission_details", constructor fn_71004BE9B0
class GfMenuObjMnu306MissionDetails : public ::gf::GfMenuObject {
public:
    GfMenuObjMnu306MissionDetails(unsigned int handle);
    virtual ~GfMenuObjMnu306MissionDetails();  // slot 0
    unsigned char pad_28[0xC0];  // its fields are not written yet
};

// table lbl_7100E3A2E0, 0x378 bytes, layout "mnu308_mercenary_plus_rpt", constructor fn_71004C1660
class GfMenuObjMnu308MercenaryPlusRpt : public ::gf::GfMenuObject {
public:
    GfMenuObjMnu308MercenaryPlusRpt(unsigned int handle);
    virtual ~GfMenuObjMnu308MercenaryPlusRpt();  // slot 0
    unsigned char pad_28[0x350];  // its fields are not written yet
};

// table lbl_7100E3A270, 0x28 bytes, layout "mnu312_pctarget", constructor fn_71004C13C0
class GfMenuObjMnu312PcTarget : public ::gf::GfMenuObject {
public:
    GfMenuObjMnu312PcTarget(unsigned int handle);
    virtual ~GfMenuObjMnu312PcTarget();  // slot 0
};

// table lbl_7100E3A028, 0x28 bytes, layout "mnu313_fieldgimmick", constructor fn_71004BDE40
class GfMenuObjMnu313FieldGimmick : public ::gf::GfMenuObject {
public:
    GfMenuObjMnu313FieldGimmick(unsigned int handle);
    virtual ~GfMenuObjMnu313FieldGimmick();  // slot 0
};

// table lbl_7100E3A190, 0x18B8 bytes, layout "mnu314_pcgauge", constructor fn_71004BF380
class GfMenuObjMnu314PcGauge : public ::gf::GfMenuObject {
public:
    GfMenuObjMnu314PcGauge(unsigned int handle);
    virtual ~GfMenuObjMnu314PcGauge();  // slot 0
    unsigned char pad_28[0x1890];  // its fields are not written yet
};

// table lbl_7100E3A0B0, 0x188 bytes, layout "mnu324_help_hud", constructor fn_71004BE1E0
class GfMenuObjMnu324HelpHud : public ::gf::GfMenuObject {
public:
    GfMenuObjMnu324HelpHud(unsigned int handle);
    virtual ~GfMenuObjMnu324HelpHud();  // slot 0
    unsigned char pad_28[0x160];  // its fields are not written yet
};
}  // namespace gf

#endif
