#ifndef UNIT_71009F3A30_H
#define UNIT_71009F3A30_H

#include "AK/SoundEngine/Common/IAkPlugin.h"

// Wwise (Audiokinetic) 2024.1 code of unit_71009F3A30 (the bank manager's slots, see TUnk_9F3320 in
// unit_71009CF7B0.h), no symbols or RTTI: the names are not the original's.

// Under the global lock (TUnk_A1F540): the state manager's fn_7100A89680(true). The bus destructor
// (unit_71009F7060's TUnk_E59980) runs it when the last bus goes. Not written.
void fn_71009F3A30();

#endif
