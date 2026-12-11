#ifndef CLASSES_GF_UNIT_71003B63E0_H
#define CLASSES_GF_UNIT_71003B63E0_H

#include <functional>

namespace gf { class GfMenuAdapter; }

namespace gf {
// Switch 2 adapter factory of unit_71003B63E0 (no RTTI, no symbol, no Switch 1 counterpart): makes the display
// plugin of its type's entry (table lbl_7100E88C30, 0x20 bytes per type: PluginSetup at +0x10) on handle's object and
// news a 0xB0-byte adapter (constructor fn_71003B63E0, given the plugin, the flag and its own copy of callback) over
// it; nullptr when the object or plugin is missing. callback may be empty (Mnu306's initialize passes none);
// Mnu303's lambdas take one 32-bit value (int or unsigned: their operator() loads a word). Its class is not known
// yet, so it stays a placeholder free function, like fn_71003B8920.
GfMenuAdapter* fn_71003B6480(unsigned int handle, unsigned int type, bool flag, std::function<void(int)> callback);
}  // namespace gf

#endif
