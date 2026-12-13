#ifndef UNIT_71009699A0_H
#define UNIT_71009699A0_H

// Wwise (Audiokinetic) code with no symbols; placeholders of unit_71009699A0 that the plug-in services' memory entries
// (TUnk_E5CC58 in AkPluginServices.h) reach.

// A plug-in memory allocator object (vtable lbl_7100E53E38: two destructors and five entries, as AK::IAkPluginMemAlloc
// implementations have); fn_710096A6E0 installs its vtable in g_pluginServiceAllocC at start-up.
class TUnk_E53E38;
extern TUnk_E53E38 g_pluginServiceAllocC;  // lbl_71011C9EF0 (the name is not the original's)

void fn_7100969C00();
void fn_7100969E20(void* in_pArg);

// Works on the allocator state at lbl_71011C9E70 under its lock (fn_710096A5E0); the audio manager calls it before its
// ProcessAllCommands job (role unproven).
void fn_710096A0E0();

#endif
