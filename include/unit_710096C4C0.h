#ifndef UNIT_710096C4C0_H
#define UNIT_710096C4C0_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "unit_710096A780.h"

// A plug-in allocator over the memory manager's named allocation fn_710096CE40 (vtable lbl_7100E53E80, 0x10 bytes:
// the D0 deletes 16): the two words at +8 are its first two arguments (fn_710096C400 sets up g_pluginServiceAllocA/B
// with 0/0 and 0/1). Free gives nothing back and Realloc copies into a new block without freeing the old one. Slot 0
// is the interface's destructor (fn_710096A5A0, unit_71009699A0). The name is not the original's.
class TUnk_E53E80 : public AK::IAkPluginMemAlloc {
public:
    virtual void* Malloc(size_t in_uSize, const char* in_pszFile, AkUInt32 in_uLine);  // fn_710096D100
    virtual void Free(void* in_pMemAddress) {}                                          // fn_710096D210
    virtual void* Malign(size_t in_uSize, size_t in_uAlignment, const char* in_pszFile,
                         AkUInt32 in_uLine);  // fn_710096D120
    virtual void* Realloc(void* in_pMemAddress, size_t in_uSize, const char* in_pszFile,
                          AkUInt32 in_uLine);  // fn_710096D140
    virtual void* ReallocAligned(void* in_pMemAddress, size_t in_uSize, size_t in_uAlignment, const char* in_pszFile,
                                 AkUInt32 in_uLine);  // fn_710096D1A0
    // D0 fn_710096D200

    int m_poolId;  // +0x8: fn_710096CE40's pool argument
    int m_iArg;    // +0xC: fn_710096CE40's second argument (role unproven)
};

#endif
