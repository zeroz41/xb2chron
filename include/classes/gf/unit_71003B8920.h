#ifndef CLASSES_GF_UNIT_71003B8920_H
#define CLASSES_GF_UNIT_71003B8920_H

namespace gf { class GF_OBJ_HANDLE; }
namespace gf { class GfMenuAdapter; }

namespace gf {
// Switch 2 adapter factory of unit_71003B8920 (no RTTI, no symbol, no Switch 1 counterpart): makes the display
// plugin of its type's entry (table lbl_7100E31D00, 0x20 bytes per type) on handle's object and news a 0x60-byte
// adapter (constructor fn_71003B8CA0) over it for obj; nullptr when the object or plugin is missing. Its class is not
// known yet, so it stays a placeholder free function (GfMenuGfObjAdapter::create's Switch 2 sibling by shape).
GfMenuAdapter* fn_71003B8920(unsigned int handle, unsigned int type, GF_OBJ_HANDLE* obj, bool changed);
}  // namespace gf

#endif
