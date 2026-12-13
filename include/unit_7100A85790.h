#ifndef UNIT_7100A85790_H
#define UNIT_7100A85790_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "unit_7100ACC4D0.h"  // TUnk_BufferPosInfo, TUnk_AnalysisData

// Wwise (Audiokinetic) code of unit_7100A85790 with no symbols, no RTTI. The names are not the original's.

// A sized block from pool 5 (0x10 bytes); fn_7100A86360 gives it back.
class TUnk_A86360 {
public:
    void fn_7100A86360();

    AkUInt32 m_uSize;  // cleared with the block (the name is not the original's)
    AkUInt8* m_pData;  // +0x8 (the name is not the original's)
};

// The decode position of a TUnk_E5E160 source (its +0x24, 0x1C bytes; role name after its first function, not the
// original's). TUnk_E56D98's slot 12 reads the 16-bit value at +0x14 (a33 notes).
class TUnk_A86010 {
public:
    AkReal32 fn_7100A86010(AkUInt16 in_uLoopCount);  // the duration for a loop count (role unproven)
    TUnk_BufferPosInfo fn_7100A86070(AkReal32 in_fRate);  // the position information for a rate

    AkUInt8 pad_0[0x4];
    AkUInt32 m_uCurSample;   // +0x4: the current sample (the name is not the original's)
    AkUInt8 pad_8[0xC];
    AkUInt16 m_uBlockCount;  // +0x14: 1, or 2 for a stream with its two-block bit (the name is not the original's)
    AkUInt8 pad_16[0x6];
};

// Interpolates a source's analysis data (TUnk_E5E160's +0x98, 8 bytes; role name after its function, not the
// original's).
class TUnk_A86180 {
public:
    AkReal32 fn_7100A86180(TUnk_AnalysisData* in_pData, AkUInt32 in_uSample);

    AkUInt8 pad_0[0x8];
};

#endif
