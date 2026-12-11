#ifndef CLASSES_GF_UNIT_71003B7AA0_H
#define CLASSES_GF_UNIT_71003B7AA0_H

namespace gf { class GfMenuAdapter; }

namespace gf {
// Switch 2 adapter factory of unit_71003B7AA0 (no RTTI, no symbol, no Switch 1 counterpart): makes the display
// plugin of its type's entry (table lbl_7100E31A60, 0x20 bytes per type: PluginSetup at +0x10) on handle's object and
// news a 0x70-byte adapter (constructor fn_71003B7AA0, given the plugin and the flag) over it; the adapter keeps the
// entry's first word, value (and whether it is not negative) and its update callback (fn_71003B88C0). nullptr when
// the object or plugin is missing. Mnu304's initialize (IMG_base type 2, TXT_hp_value type 1) and Mnu305's call it
// and set the number interpolation of what it returns. Its class is not known yet, so it stays a placeholder free
// function, like fn_71003B6480.
GfMenuAdapter* fn_71003B7B00(unsigned int handle, unsigned int type, int value, bool flag);
}  // namespace gf

#endif
