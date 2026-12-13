#ifndef UNIT_7100927090_H
#define UNIT_7100927090_H

#include "classes/grlib/context/CGLibSystemContext.h"

// The SMAA library's code (.rodata "SDK NMW+Nintendo+SMAA_For_NDSR-2-1_0-Release"); no symbols survive, the names are
// placeholders. NdsrSmaaContext's members are declared in CGLibSystemContext.h.
namespace grlib {
// Registers a texture through the descriptor handler (its slot 2) and returns the id; the library's callback form,
// handler last
int fn_7100927A68(const NVNtexture* texture, const NVNtextureView* view, NdsrSmaaDescriptorHandler* handler);
// Gives a texture id back through the handler (its slot 3, no view)
void fn_7100927A84(const NVNtexture* texture, int id, NdsrSmaaDescriptorHandler* handler);
}  // namespace grlib

#endif
