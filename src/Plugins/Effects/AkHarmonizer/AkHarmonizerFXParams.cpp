#include "Plugins/Effects/AkHarmonizer/AkHarmonizerFXParams.h"

#include "AK/SoundEngine/Common/AkBankReadHelpers.h"
#include "AK/Tools/Common/AkMath.h"

// AK_PLUGIN_NEW's __FILE__; the line numbers passed with it are the original's __LINE__.
static const char s_file[] = "D:/wwise/SDK/source/SoundEngine/Plugins/Effects/AkHarmonizer/AkHarmonizerFXParams.cpp";

// Cents to a pitch factor, 2^(cents / 1200).
static inline AkReal32 CentsToPitchFactor(AkReal32 in_fCents) {
    return exp2f(in_fCents / 1200.0f);
}

AK::IAkPluginParam* CreateAkHarmonizerFXParams(AK::IAkPluginMemAlloc* in_pAllocator) {
    return new (in_pAllocator, s_file, 20) CAkHarmonizerFXParams();
}

CAkHarmonizerFXParams::CAkHarmonizerFXParams() {}

CAkHarmonizerFXParams::~CAkHarmonizerFXParams() {}

CAkHarmonizerFXParams::CAkHarmonizerFXParams(const CAkHarmonizerFXParams& in_rCopy) {
    m_Params = in_rCopy.m_Params;
    m_paramChangeHandler.SetAllParamChanges();
}

AK::IAkPluginParam* CAkHarmonizerFXParams::Clone(AK::IAkPluginMemAlloc* in_pAllocator) {
    return new (in_pAllocator, s_file, 42) CAkHarmonizerFXParams(*this);
}

AKRESULT CAkHarmonizerFXParams::Init(AK::IAkPluginMemAlloc* in_pAllocator, const void* in_pParamsBlock,
                                     AkUInt32 in_ulBlockSize) {
    if (in_ulBlockSize == 0) {
        // Defaults come from the constructor.
        return AK_Success;
    }
    return SetParamsBlock(in_pParamsBlock, in_ulBlockSize);
}

AKRESULT CAkHarmonizerFXParams::Term(AK::IAkPluginMemAlloc* in_pAllocator) {
    AkPluginDelete(in_pAllocator, this);
    return AK_Success;
}

AKRESULT CAkHarmonizerFXParams::SetParamsBlock(const void* in_pParamsBlock, AkUInt32 in_ulBlockSize) {
    const AkUInt8* pParamsBlock = static_cast<const AkUInt8*>(in_pParamsBlock);
    for (AkUInt32 i = 0; i < AKHARMONIZER_NUMVOICES; i++) {
        m_Params.Voice[i].bEnable = AK::ReadBankData<bool>(pParamsBlock, in_ulBlockSize);
        m_Params.Voice[i].fPitchFactor = CentsToPitchFactor(AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize));
        m_Params.Voice[i].fGain = AK::dBToLin(AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize));
        m_Params.Voice[i].Filter.eFilterType = AK::ReadBankData<AkUInt32>(pParamsBlock, in_ulBlockSize);
        m_Params.Voice[i].Filter.fFilterGain = AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize);
        m_Params.Voice[i].Filter.fFilterFrequency = AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize);
        m_Params.Voice[i].Filter.fFilterQFactor = AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize);
    }
    m_Params.eInputType = AK::ReadBankData<AkUInt32>(pParamsBlock, in_ulBlockSize);
    m_Params.fDryLevel = AK::dBToLin(AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize));
    m_Params.fWetLevel = AK::dBToLin(AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize));
    m_Params.uWindowSize = AK::ReadBankData<AkUInt32>(pParamsBlock, in_ulBlockSize);
    m_Params.bProcessLFE = AK::ReadBankData<bool>(pParamsBlock, in_ulBlockSize);
    m_Params.bSyncDry = AK::ReadBankData<bool>(pParamsBlock, in_ulBlockSize);
    m_paramChangeHandler.SetAllParamChanges();
    return AK_Success;
}

// SetParam (0x7100950790): not identical yet (the closest candidate, wip/hm_full_setparam97.cpp, differs only in
// register allocation: the original keeps the parameter id in w19 from the entry, ours copies it per call case)
