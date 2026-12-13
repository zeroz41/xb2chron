#ifndef UNIT_7100A987D0_H
#define UNIT_7100A987D0_H

#include "AK/SoundEngine/Common/IAkPlugin.h"

// Wwise (Audiokinetic) code of unit_7100A987D0 with no symbols or RTTI; the names are not the original's.

// Three calls TUnk_E5A830 (unit_7100A02D00) makes with its plug-in id (+0x30) and its index id (+0x10): each walks the
// list at lbl_71011CB458+0x10. Arguments as the callers pass them; roles unproven.
void fn_7100A9A720(AkUInt32 in_pluginID, AkUInt32 in_id, AkUInt8 in_index);
void fn_7100A9A7A0(AkUInt32 in_pluginID, AkUInt32 in_id, bool in_bFlag);
void fn_7100A9A820(AkUInt32 in_pluginID, AkUInt32 in_id, AkUInt8 in_index, AkUInt8 in_value);

// The ProcessPlayCmds job calls it every iteration (walks lbl_71011CBB10 when lbl_71011CBB70 is set; role unproven).
void fn_7100A9C300();

#endif
