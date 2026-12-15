// "D:/wwise/SDK/source/SoundEngine/Plugins/Common/AkMultiBandEQ.cpp", then the guitar distortion's DSP helpers the split
// puts in this range.
#include "Plugins/Common/AkMultiBandEQ.h"

#include <math.h>

AkMultiBandEQ::AkMultiBandEQ() : m_pBands(NULL), m_uEnabledBandMask(0xFFFFFFFF), m_uNumBands(0), m_uNumChannels(0) {}

void AkMultiBandEQ::fn_710094DF80(AK::IAkPluginMemAlloc* in_pAllocator) {
    if (m_pBands) {
        for (AkUInt32 i = 0; i < m_uNumBands; i++)
            m_pBands[i].Term(in_pAllocator);
        in_pAllocator->Free(m_pBands);
        m_pBands = NULL;
    }
}

void AkMultiBandEQ::fn_710094E060() {
    for (AkUInt32 i = 0; i < m_uNumBands; i++)
        m_pBands[i].Memory.Reset();
}

void AkMultiBandEQ::fn_710094E0E0(AkUInt32 in_uBand, AkUInt32 in_uSampleRate, AkUInt32 in_eFilterType,
                                  AkReal32 in_fFrequency, AkReal32 in_fGain, AkReal32 in_fQFactor) {
    m_pBands[in_uBand].Filter.fn_710094E320(in_eFilterType, (AkReal32)in_uSampleRate, in_fFrequency, in_fGain,
                                            in_fQFactor);
}

void AkMultiBandEQ::fn_710094E110(AkUInt32 in_uBand, bool in_bActive) {
    if (in_bActive)
        m_uEnabledBandMask |= 1 << in_uBand;
    else
        m_uEnabledBandMask &= ~(1 << in_uBand);
}

void AkMultiBandEQ::fn_710094E140(AkAudioBuffer* io_pBuffer) {
    const AkUInt32 uNumFrames = io_pBuffer->uValidFrames;
    for (AkUInt32 i = 0; i < m_uNumBands; i++) {
        if (m_uEnabledBandMask & (1 << i))
            m_pBands[i].fn_710094E1E0(io_pBuffer->GetChannel(0), uNumFrames, io_pBuffer->MaxFrames());
    }
}

AkDistortionShaper::AkDistortionShaper()
    : eType(0), fDrive(0.0f), fPrevDrive(0.0f), fGain(0.0f), fPrevGain(0.0f), fTone(0.0f), fPrevTone(0.0f) {}

AkDistortionRectifier::AkDistortionRectifier()
    : fLevel(0.0f), fPrevLevel(0.0f), fAmount(0.0f), fPrevAmount(0.0f), eMode(0) {}

void AkDistortionRectifier::fn_7100950150(AkReal32 in_fRectification, bool in_bInit) {
    if (in_fRectification == 0.0f)
        eMode = 0;
    else if (in_fRectification > 50.0f)
        eMode = 2;
    else
        eMode = 1;
    fLevel = AkMin(in_fRectification, 50.0f) / 50.0f - 1.0f;
    fAmount = in_fRectification / 50.0f - 1.0f;
    if (in_bInit) {
        fPrevLevel = fLevel;
        fPrevAmount = fAmount;
    }
}

// The AkHarmonizerFX registration (id 138; its factory reads "D:/wwise/SDK/source/SoundEngine/Plugins/Effects/AkHarmonizer/AkHarmonizerFX.cpp"). The
// SDK places it in AkHarmonizerFX.cpp; the current split puts the start of this unit's range on it.
#include "AK/SoundEngine/Common/IAkPlugin.h"

AK_IMPLEMENT_PLUGIN_FACTORY(AkHarmonizerFX, AkPluginTypeEffect, AKCOMPANYID_AUDIOKINETIC, 138)
