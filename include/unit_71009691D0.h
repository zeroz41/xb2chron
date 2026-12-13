#ifndef UNIT_71009691D0_H
#define UNIT_71009691D0_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "unit_710096A780.h"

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
