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

}}  // namespace gf::util

#endif
