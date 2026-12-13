#ifndef UNIT_7100A03900_H
#define UNIT_7100A03900_H

#include "AK/SoundEngine/Common/IAkPlugin.h"

// Wwise (Audiokinetic) code of unit_7100A03900 with no symbols: only what other units call so far.

// The pipeline buffers' cache (inferred, the SDK's cached buffer lists): one lock-free list per channel count (1..36)
// of freed data blocks that hold one frame (g_uNumSamplesPerFrame samples). A block starts with this 0x20-byte header;
// the buffer's data follows it. TUnk_A04380::fn_7100A04380 pushes a block, fn_7100A041E0 takes one. The names are
// not the original's.
struct TUnk_CachedBuffer {
    TUnk_CachedBuffer* m_pNext;  // +0x0: read and pushed atomically
    volatile AkInt32 m_lInUse;   // +0x8: 1 while a taker holds it; cleared (release) once it is on the list
    AkUInt32 m_uAge;             // +0xC: frames spent on the list; fn_7100A040C0 frees it at 4

private:
    unsigned char pad_10[0x10];
};

// Clears the lists (the engine's init, fn_71009D1200).
void fn_7100A04090();
// Ages every cached block and frees (pool 5) those cached for 4 frames; the EndRender job calls it first.
void fn_7100A040C0();
// Frees every cached block (pool 5) and clears the lists (the engine's term, fn_71009D1AC0).
void fn_7100A04160();

// The number of bits set in in_uWord (inferred the SDK's AK::GetNumNonZeroBits).
inline AkUInt32 GetNumNonZeroBits(AkUInt32 in_uWord) {
    in_uWord = in_uWord - ((in_uWord >> 1) & 0x55555555);
    in_uWord = (in_uWord & 0x33333333) + ((in_uWord >> 2) & 0x33333333);
    return (((in_uWord + (in_uWord >> 4)) & 0xF0F0F0F) * 0x1010101) >> 24;
}

#endif
