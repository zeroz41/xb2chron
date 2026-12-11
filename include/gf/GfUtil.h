#ifndef GF_GFUTIL_H
#define GF_GFUTIL_H

#include "mm/mtl/FixStr.h"

namespace mm { class Vec3; }

namespace gf { namespace util {

// a world position's place on the screen; false when it is not in front of the camera
bool getScreenPos(mm::Vec3& screen, const mm::Vec3& world);
// a debug text converted from UTF-8 to Shift-JIS, each '%' replaced with "per " (one of eight static buffers used
// in turn; GfBladeCreate and GfRecipeOrbUtil pass their texts through it)
const char* debugUTF8ToSJIS(const char* str);
// the file name in a path (GfFileSizePool hashes it apart from the whole path)
const char* getFilePtrFromPath(const char* path);
// a path's file name without its extension (forwards to ml::PathUtil::getNoPathExtName; SCOM_SCRIPT::create names
// its script with it)
mm::mtl::FixStr<64> getNoPathExtName(const char* path);
// a collision hit on the segment from `from` to `to`, written to `hit`; false when nothing is hit
// (GfAppendWire::checkAndSetupSalvagePoint drops a salvage point with it)
bool getHitCollision(mm::Vec3& hit, const mm::Vec3& from, const mm::Vec3& to);
// a collision hit above `from` (up to `height`), written to `hit`; false when nothing is hit
bool getUpperHitCollision(mm::Vec3& hit, const mm::Vec3& from, float height);
// a collision hit below `from` (down to `depth`), written to `hit`; false when nothing is hit
bool getUnderHitCollision(mm::Vec3& hit, const mm::Vec3& from, float depth);

// Switch 2's amiibo helpers (between getHitCollision and debugUTF8ToSJIS, so gf::util's; placeholder names): each one
// forwards to fw::TUnk_E1D820's singleton when it exists
// fn_71006602A0: starts reading (TUnk_E1D820::fn_7100154B00); true
bool fn_71006602A0();
// fn_71006602D0: the reading's state: 0 none (or no reader), 1 failed (fn_7100154A90), 2 a figure read (byte 0x309)
int fn_71006602D0();
// fn_7100660340: stops reading (TUnk_E1D820::fn_7100154C60); true
bool fn_7100660340();
// fn_7100660380: the AMB_SpecialAmiibo row whose CharBaseID is the figure read's character (TUnk_E1D820::
// fn_71001550D0); 0 for none
int fn_7100660380();
// fn_7100660B70: the id of the figure read (TUnk_E1D820's halfword 0x184); 0 without a reader
unsigned short fn_7100660B70();
// fn_7100660B90: why the reading failed: 0/1 (fn_7100154A90), 2 (fn_7100154A30), 3 (fn_7100154A50), 4
// (fn_7100154A70), the last that holds; 0 without a reader
int fn_7100660B90();
// fn_7100660C20: TUnk_E1D820's byte 0x30B; false without a reader
bool fn_7100660C20();
// fn_7100660440's result: what the figure read gives, by AMB_BasicLot / AMB_SpecialAmiibo (the names are not the
// original's)
struct AmiiboLot {
    int m_kind;   // 0-3 a value (GfMenuObjMnu320Amiibo's reward kinds 1-4), 4 an AMB_ItemLot row
    int m_value;  // the value, or the AMB_ItemLot row
};
// fn_7100660440: the lot of the figure read (AMB_BasicLot or its AMB_SpecialAmiibo row, by scenario and clear)
AmiiboLot fn_7100660440();
// fn_7100660C60: nn::time::ClaimPeriodicBenefitWithUserSystemClock on SDataGame's claim context (a day's period);
// results above 2 come back as 1
int fn_7100660C60();

}}  // namespace gf::util

#endif
