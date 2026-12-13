#ifndef UNIT_71009699A0_H
#define UNIT_71009699A0_H

// Wwise (Audiokinetic) code with no symbols; placeholders of unit_71009699A0 that the plug-in services' memory entries
// (TUnk_E5CC58 in AkPluginServices.h) reach.

#include "AK/SoundEngine/Common/IAkPlugin.h"

// The allocation behind TUnk_E53E38 (size, alignment; 27 callers; not written). Inferred: the SDK's per-thread
// scratch allocation (a TLS block first, then the state at lbl_71011C9E70), role unproven.
void* fn_710096A220(size_t in_uSize, size_t in_uAlignment);

// A plug-in memory allocator object (vtable lbl_7100E53E38: two destructors and five entries, as AK::IAkPluginMemAlloc
// implementations have; 8 bytes, the D0 deletes 8); fn_710096A6E0 installs its vtable in g_pluginServiceAllocC at
// start-up. Every entry allocates through fn_710096A220 (Malloc and Realloc with alignment 4), Free gives nothing back
// and Realloc copies into a new block without freeing the old one. Slot 0 is the interface's destructor D2
// (fn_710096A5A0): the implicit destructor of the derived class is replaced by the base one, emitted here first.
class TUnk_E53E38 : public AK::IAkPluginMemAlloc {
public:
    virtual void* Malloc(size_t in_uSize, const char* in_pszFile, AkUInt32 in_uLine);  // fn_710096A4C0
    virtual void Free(void* in_pMemAddress) {}                                          // fn_710096A5C0
    virtual void* Malign(size_t in_uSize, size_t in_uAlignment, const char* in_pszFile,
                         AkUInt32 in_uLine);  // fn_710096A4D0
    virtual void* Realloc(void* in_pMemAddress, size_t in_uSize, const char* in_pszFile,
                          AkUInt32 in_uLine);  // fn_710096A4E0
    virtual void* ReallocAligned(void* in_pMemAddress, size_t in_uSize, size_t in_uAlignment, const char* in_pszFile,
                                 AkUInt32 in_uLine);  // fn_710096A540
    // D0 fn_710096A5B0
};
extern TUnk_E53E38 g_pluginServiceAllocC;  // lbl_71011C9EF0 (the name is not the original's)

// Settings of the allocator state lbl_71011C9E70 at +0x70 (0x10 bytes; fn_7100969EE0 fills the defaults 1, 0x20000, 1, 0;
// fn_7100969F00 copies them there and calls fn_71009699E0(uSize) uCount times). The name and the roles are not the
// original's.
struct TUnk_969EE0 {
    AkUInt32 uCount;  // +0x0: fn_71009699E0 calls (role inferred)
    AkUInt32 uSize;   // +0x4: fn_71009699E0's argument (role inferred)
    AkUInt32 uArg8;   // +0x8 (role unproven)
    AkUInt32 uArgC;   // +0xC (role unproven)
};
void fn_7100969EE0(TUnk_969EE0& out_settings);
// AK_Success, or AK_InsufficientMemory when fn_71009699E0 fails.
AKRESULT fn_7100969F00(TUnk_969EE0 in_settings);

void fn_7100969C00();
void fn_7100969E20(void* in_pArg);

// Works on the allocator state at lbl_71011C9E70 under its lock (fn_710096A5E0); the audio manager calls it before its
// ProcessAllCommands job (role unproven).
void fn_710096A0E0();

// A term step of the memory manager (fn_7100969810 calls it after the block pools' term; role unproven).
void fn_7100969F60();

#endif
