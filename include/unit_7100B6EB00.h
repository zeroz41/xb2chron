#ifndef UNIT_7100B6EB00_H
#define UNIT_7100B6EB00_H

#include "unit_710096A780.h"

// Wwise (Audiokinetic) 2024.1 Vorbis decoder state of unit_7100B6EB00, no symbols: the in-memory Vorbis source keeps
// one at +0x70 (TUnk_E618D8State +0x10). Its functions set it up for a channel count (fn_7100B6EEC0: +0x10 the count,
// +0x20/+0x28 the work buffers from pool 5, +0x48 set), restart it (fn_7100B6EEA0) and free it (fn_7100B6F070).
// Inferred: the SDK's Tremor vorbis_dsp_state; the names are not the original's.
struct TUnk_B6F070Vorbis {
    // Frees the work buffers (+0x20 and the one +0x28 points to) to pool 5 and clears both pointers (inferred
    // vorbis_dsp_clear).
    void fn_7100B6F070();

    AkUInt8 pad_0[0x18];
    // +0x18: the shared setup (inferred the codebooks); set when the source's entry is in the table lbl_71011CEA20
    // (the source's destructor removes it then; role unproven)
    void* m_pEntry;
    AkUInt8 pad_20[0x24];
    AkUInt32 m_uLoopCountCopy;  // +0x44: fn_7100B6EEA0's third argument (role unproven)
    AkUInt8 pad_48[0x8];
};

#endif
