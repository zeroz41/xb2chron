#ifndef UNIT_7100B6EB00_H
#define UNIT_7100B6EB00_H

#include "unit_710096A780.h"

struct TUnk_VorbisBlockSizes;  // unit_7100B6F0E0.h

// Wwise (Audiokinetic) 2024.1 Vorbis decoder state of unit_7100B6EB00, no symbols: the in-memory Vorbis source keeps
// one at +0x70 (TUnk_E618D8State +0x10). Its functions set it up for a channel count (fn_7100B6EEC0: +0x10 the count,
// +0x20/+0x28 the work buffers from pool 5, +0x48 set), restart it (fn_7100B6EEA0) and free it (fn_7100B6F070).
// Inferred: the SDK's Tremor vorbis_dsp_state; the names are not the original's.
struct TUnk_B6F070Vorbis {
    // Frees the work buffers (+0x20 and the one +0x28 points to) to pool 5 and clears both pointers (inferred
    // vorbis_dsp_clear).
    void fn_7100B6F070();
    // Sets the state up for in_iChannels channels (allocates the work buffers from pool 5): 0, or -1 when an
    // allocation fails (from its bytes; the file codec's slot 9 answers AK_Fail for -1; inferred vorbis_dsp_init).
    AkInt32 fn_7100B6EEC0(AkInt32 in_iChannels);
    // Copies each channel's second quarter of the current block (blocksize m_iBlockFlag) from its work buffer to the
    // channel's saved buffer and sets m_bReady (inferred the overlap carried to the next block)
    void fn_7100B6F580();
    // Restarts the state: m_iOutBegin / m_iOutEnd to -1, m_uRestartSkip = in_uA and m_uLoopCountCopy = in_uLoopCount;
    // answers 0 (the file codec's slot 11 passes the seek position's skip and the loop count it picks; inferred
    // vorbis_dsp_restart).
    AkInt32 fn_7100B6EEA0(AkUInt32 in_uA, AkUInt32 in_uLoopCount);

    AkUInt8 pad_0[0x10];
    AkInt32 m_iChannels;  // +0x10: fn_7100B6EEC0's channel count
    AkUInt8 pad_14[0x4];
    // +0x18: the shared setup (inferred the codebooks); set when the source's entry is in the table lbl_71011CEA20
    // (the source's destructor removes it then; role unproven). Its block sizes come first (fn_7100B6EEC0 sizes the
    // channel buffers from the long one)
    TUnk_VorbisBlockSizes* m_pEntry;
    // The names of the next members are not the original's
    float** m_ppWork;       // +0x20: one buffer per channel, then m_ppSaved's pointers (fn_7100B6EEC0, pool 5)
    float** m_ppSaved;      // +0x28: one buffer per channel, all in one pool 5 block
    // +0x30/+0x34: fn_7100B6EEA0 sets both to -1 with one 8-byte store (inferred Tremor's out_begin / out_end)
    AkInt32 m_iOutBegin;
    AkInt32 m_iOutEnd;
    // +0x38: the previous block's size flag (fn_7100B6EEC0 clears it with m_iBlockFlag; inferred Tremor's lW)
    AkInt32 m_iPrevBlockFlag;
    AkInt32 m_iBlockFlag;   // +0x3C: which block size is current (0 short, 1 long)
    // +0x40: fn_7100B6EEA0's first argument (the file codec's slot 11 passes its seek position's skip; role inferred)
    AkUInt32 m_uRestartSkip;
    AkUInt32 m_uLoopCountCopy;  // +0x44: fn_7100B6EEA0's third argument (role unproven)
    bool m_bReady;          // +0x48: set once the channel buffers hold data (fn_7100B6EEC0, fn_7100B6F580)
    AkUInt8 pad_49[0x7];
};

#endif
