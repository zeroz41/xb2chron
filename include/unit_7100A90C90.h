#ifndef UNIT_7100A90C90_H
#define UNIT_7100A90C90_H

#include "AK/SoundEngine/Common/IAkPlugin.h"

// Wwise (Audiokinetic) 2024.1 thread-local slots of unit_7100A90C90 (no symbols): four process-wide slot words
// (g_akTlsSlots) and, per thread, a key and a value per slot. A key is its slot index (low 7 bits), a generation (bits
// 7..30, bumped by every allocation) and the in-use bit 31. The names are not the original's; the voice code of
// unit_7100A6DF60 uses them.

// The slot words (lbl_7100E90250, .data: { 0x80, 0, 0, 0 }; proposed name, not the original's).
extern volatile AkUInt32 g_akTlsSlots[4];

// Takes a free slot: its new key in *out_pKey and 0, or -1 when all four are in use.
AkInt32 fn_7100A90C90(AkUInt32* out_pKey);
// Frees the slot of in_key (clears its in-use bit) if the key is still current.
void fn_7100A90D60(AkUInt32 in_key);
// This thread's value of in_key, or null when the key is stale or this thread never set it.
void* fn_7100A90D90(AkUInt32 in_key);
// Sets this thread's value of in_key (null for a freed key) if the key is current.
void fn_7100A90E10(AkUInt32 in_key, void* in_pValue);

#endif
