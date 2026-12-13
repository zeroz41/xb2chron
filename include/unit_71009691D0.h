#ifndef UNIT_71009691D0_H
#define UNIT_71009691D0_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "unit_710096A780.h"
#include "unit_71009699A0.h"
#include "unit_710096C4C0.h"

// The memory manager's settings (0x1C8 bytes; inferred the SDK's AkMemSettings: the ten hooks keep the SDK's order and
// signatures). fn_7100969890 fills the defaults, fn_71009691D0 copies them into g_memSettings. The name is not the
// original's; the hook names are inferred.
struct TUnk_1C9F38 {
    void (*pfInitForThread)();                                         // +0x0
    void (*pfTermForThread)();                                         // +0x8
    void (*pfTrimForThread)();                                         // +0x10
    void* (*pfMalloc)(AkInt32 in_poolId, size_t in_uSize);             // +0x18
    void* (*pfMalign)(AkInt32 in_poolId, size_t in_uSize, AkUInt32 in_uAlignment);  // +0x20
    void* (*pfRealloc)(AkInt32 in_poolId, void* in_pAddress, size_t in_uSize);      // +0x28
    void* (*pfReallocAligned)(AkInt32 in_poolId, void* in_pAddress, size_t in_uSize,
                              AkUInt32 in_uAlignment);                 // +0x30
    void (*pfFree)(AkInt32 in_poolId, void* in_pAddress);              // +0x38
    size_t (*pfTotalReservedMemorySize)();                             // +0x40
    size_t (*pfSizeOfMemory)(AkInt32 in_poolId, void* in_pAddress);    // +0x48
    TUnk_96B810 heaps[4];        // +0x50: the settings of the heaps s_pHeaps (used without custom hooks)
    TUnk_96C6E0 blockPools;      // +0x170: given to fn_710096C700
    TUnk_969EE0 allocState;      // +0x184: given to fn_7100969F00
    void* apReserved[5];         // +0x198: zero by default, not copied by the init (roles unproven)
    AkUInt32 uDebugLevel;        // +0x1C0: copied first by the init (role unproven)
};
// The memory settings in use (lbl_71011C9F38, unit_710096A780's .bss; fn_710096C370 and its neighbours call through
// its hooks). The name is not the original's.
extern TUnk_1C9F38 g_memSettings;

// Sets up the memory manager (inferred AK::MemoryMgr::Init): AK_Success when it already is, AK_Fail without settings
// or with an incomplete set of hooks.
AKRESULT fn_71009691D0(TUnk_1C9F38* in_pSettings);
// The default hook 8 (fn_7100969720, the heaps' total reserved size) is in lane w9c's wip with the init.
// Fills the default memory settings (inferred AK::MemoryMgr::GetDefaultSettings).
void fn_7100969890(TUnk_1C9F38& out_settings);
// Shuts the memory manager down (inferred AK::MemoryMgr::Term).
void fn_7100969810();

// Wwise (Audiokinetic) memory manager defaults with no symbols (inferred SDK AkMemoryMgr: the default hooks that
// fn_71009691D0 installs in the hook table lbl_71011C9F38 when the settings give none). A memory id is masked to
// its category (low 29 bits), mapped to a heap index (table lbl_7100C37670) and the heap's function is called.
// The names are not the original's.
void fn_7100969650();                                        // hook 0: nothing (inferred init for thread)
void fn_7100969660();                                        // hook 1: nothing (inferred term for thread)
void fn_7100969670();                                        // hook 2: nothing (inferred trim for thread)
void* fn_7100969680(AkInt32 in_poolId, size_t in_uSize);    // hook 3: malloc
void* fn_71009696A0(AkInt32 in_poolId, size_t in_uSize, AkUInt32 in_uAlignment);  // hook 4: malign
void* fn_71009696C0(AkInt32 in_poolId, void* in_pAddress, size_t in_uSize);       // hook 5: realloc
void* fn_71009696E0(AkInt32 in_poolId, void* in_pAddress, size_t in_uSize, AkUInt32 in_uAlignment);  // hook 6
void fn_7100969700(AkInt32 in_poolId, void* in_pAddress);   // hook 7: free
size_t fn_71009697D0(AkInt32 in_poolId, void* in_pAddress);  // hook 9: a block's size

#endif
