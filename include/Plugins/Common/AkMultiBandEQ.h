#ifndef PLUGINS_COMMON_AKMULTIBANDEQ_H
#define PLUGINS_COMMON_AKMULTIBANDEQ_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "AK/Tools/NX/AkPlatformFuncs.h"

// One band's filter memory (per-channel biquad state, uSize bytes): Reset clears it, Term frees it. The type and
// member names are roles (not the original's).
struct AkMultiBandEQFilterMemory {
    AkMultiBandEQFilterMemory() : pMemory(NULL), uSize(0), uNumChannels(0) {}

    void Reset() {
        if (pMemory)
            AKPLATFORM::AkMemSet(pMemory, 0, uSize);
    }

    void Term(AK::IAkPluginMemAlloc* in_pAllocator) {
        if (pMemory) {
            in_pAllocator->Free(pMemory);
            pMemory = NULL;
            uSize = 0;
        }
    }

    void* pMemory;
    AkUInt32 uSize;
    AkUInt32 uNumChannels;  // 0x0C: the channel count fn_710094DDB0 sizes the memory for (stored with uSize)
};

// One band's biquad coefficients block. fn_710094E320 computes them from the filter type, the sample rate and three
// parameters (frequency, gain, Q in the guitar distortion's band order). The type and member names are roles.
class AkMultiBandEQFilter {
public:
    AkMultiBandEQFilter() : pCoefs(NULL), uSize(0), uProcessFlags(0) {}

    void fn_710094E320(AkUInt32 in_eFilterType, AkReal32 in_fSampleRate, AkReal32 in_fFrequency, AkReal32 in_fGain,
                       AkReal32 in_fQFactor);

    void Term(AK::IAkPluginMemAlloc* in_pAllocator) {
        if (pCoefs) {
            in_pAllocator->Free(pCoefs);
            pCoefs = NULL;
            uSize = 0;
        }
    }

    void* pCoefs;
    AkUInt32 uSize;
    AkUInt32 uProcessFlags;  // 0x0C: fn_710094DDB0 sets bits 0..2 from the channel count and its last argument
};

// Runs one band's biquads over in_uNumFrames frames of each channel in io_ppfChannels (the filter's coefficients,
// the memory's per-channel state and channel count); fn_710094E1E0 is its only caller. Not written.
void fn_710094EC80(AkReal32** io_ppfChannels, AkUInt32 in_uNumFrames, AkMultiBandEQFilter* in_pFilter,
                   AkMultiBandEQFilterMemory* io_pMemory);

// One band (0x20 bytes).
struct AkMultiBandEQBand {
    // Init: sizes and allocates the filter memory and the coefficients for in_uNumChannels channels (the SDK's
    // BiquadFilterSimd.h inlines, "../../Common\\BiquadFilterSimd.h" lines 915 and 796); in_bOption is or'ed into the
    // process flags (AkMultiBandEQ's Init passes false; the harmonizer's voice setup passes its own).
    AKRESULT fn_710094DDB0(AK::IAkPluginMemAlloc* in_pAllocator, AkUInt32 in_uNumChannels, bool in_bOption);
    // Runs the band's biquads over io_pfBuffer's in_uNumFrames frames per channel, channels in_uMaxFrames apart
    // (a stack array of channel pointers handed to fn_710094EC80; role read from fn_710094E140).
    void fn_710094E1E0(AkReal32* io_pfBuffer, AkUInt32 in_uNumFrames, AkUInt32 in_uMaxFrames);
    void Term(AK::IAkPluginMemAlloc* in_pAllocator) {
        Memory.Term(in_pAllocator);
        Filter.Term(in_pAllocator);
    }

    AkMultiBandEQFilterMemory Memory;
    AkMultiBandEQFilter Filter;
};

// A bank of biquad bands run over every channel (0x10 bytes; the guitar distortion holds a pre-EQ and a post-EQ):
// the class of "D:/wwise/SDK/source/SoundEngine/Plugins/Common/AkMultiBandEQ.cpp" (the string its Init fn_710094DC80
// allocates the bands with; class name from that file). Member names are roles read from the constructor, Init,
// Term, Reset and the band setters (not the original's).
class AkMultiBandEQ {
public:
    AkMultiBandEQ();

    // Init: allocates in_uNumBands bands for in_uNumChannels channels.
    AKRESULT fn_710094DC80(AK::IAkPluginMemAlloc* in_pAllocator, AkUInt32 in_uNumChannels, AkUInt32 in_uNumBands);
    // Term: frees every band, then the band array.
    void fn_710094DF80(AK::IAkPluginMemAlloc* in_pAllocator);
    // Reset: clears every band's filter memory.
    void fn_710094E060();
    // Sets one band's coefficients.
    void fn_710094E0E0(AkUInt32 in_uBand, AkUInt32 in_uSampleRate, AkUInt32 in_eFilterType, AkReal32 in_fFrequency,
                       AkReal32 in_fGain, AkReal32 in_fQFactor);
    // Turns one band on or off (its bit in the enabled mask).
    void fn_710094E110(AkUInt32 in_uBand, bool in_bActive);
    // ProcessBuffer (inferred): runs every enabled band over io_pBuffer's valid frames.
    void fn_710094E140(AkAudioBuffer* io_pBuffer);

    AkMultiBandEQBand* m_pBands;    // 0x00
    AkUInt32 m_uEnabledBandMask;    // 0x08: all bands enabled by the constructor
    AkUInt16 m_uNumBands;           // 0x0C
    AkUInt16 m_uNumChannels;        // 0x0E
};

// The guitar distortion's waveshaper settings (0x1C bytes; code in AkMultiBandEQ.cpp's range). fn_710094F640 sets the
// type, the drive (and its exp2-derived gain) and the tone; with in_bInit the previous values too. Names are roles.
class AkDistortionShaper {
public:
    AkDistortionShaper();
    void fn_710094F640(AkUInt32 in_eType, AkReal32 in_fDrive, AkReal32 in_fTone, bool in_bInit);

    AkUInt32 eType;        // 0x00
    AkReal32 fDrive;       // 0x04
    AkReal32 fPrevDrive;   // 0x08
    AkReal32 fGain;        // 0x0C: exp2(drive * k) * 4 - 3
    AkReal32 fPrevGain;    // 0x10
    AkReal32 fTone;        // 0x14
    AkReal32 fPrevTone;    // 0x18
};

// The guitar distortion's rectifier (0x14 bytes; code in AkMultiBandEQ.cpp's range). fn_7100950150 sets the amount
// (0..100) and picks the mode (0 off, 1 up to 50, 2 above). Names are roles.
class AkDistortionRectifier {
public:
    AkDistortionRectifier();
    void fn_7100950150(AkReal32 in_fRectification, bool in_bInit);
    // Process: per channel, clamps the samples below by the ramped level (mode 1) or also subtracts the ramped amount
    // times the negative samples (other modes); mode 0 only advances the ramps.
    void fn_71009501C0(AkAudioBuffer* io_pBuffer);

    AkReal32 fLevel;        // 0x00: min(amount, 50) / 50 - 1
    AkReal32 fPrevLevel;    // 0x04
    AkReal32 fAmount;       // 0x08: amount / 50 - 1
    AkReal32 fPrevAmount;   // 0x0C
    AkUInt32 eMode;         // 0x10
};

// A one-pole DC blocking filter state (12 bytes; one per channel of the guitar distortion; code in AkMultiBandEQ.cpp's
// range): y = x - x1 + R * y1. Names are roles.
class AkDCBlocker {
public:
    // The guitar distortion's Init constructs one per channel in the block it allocates (all three fields zeroed:
    // the stores of fX1 and fY1 merge).
    AkDCBlocker() : fX1(0.0f), fY1(0.0f), fR(0.0f) {}

    void Reset() {
        fX1 = 0.0f;
        fY1 = 0.0f;
    }

    void fn_71009502C0(AkReal32* io_pfBuffer, AkUInt32 in_uNumFrames);
    void fn_7100950320(AkReal32 in_fGain, AkReal32* io_pfBuffer, AkUInt32 in_uNumFrames);

    AkReal32 fX1;  // 0x00
    AkReal32 fY1;  // 0x04
    AkReal32 fR;   // 0x08: 1 - 2 pi 40 / sample rate
};

#endif
