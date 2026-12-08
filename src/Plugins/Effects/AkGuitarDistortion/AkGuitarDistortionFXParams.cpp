#include "Plugins/Effects/AkGuitarDistortion/AkGuitarDistortionFXParams.h"

#include "AK/SoundEngine/Common/AkBankReadHelpers.h"
#include "AK/Tools/Common/AkMath.h"

// AK_PLUGIN_NEW's __FILE__; the line numbers passed with it are the original's __LINE__.
static const char s_file[] =
    "D:/wwise/SDK/source/SoundEngine/Plugins/Effects/AkGuitarDistortion/AkGuitarDistortionFXParams.cpp";

// Marks every parameter group changed (the constructors and SetParamsBlock end with it).
static inline void SetAllParamsChanged(AkGuitarDistortionFXParams& io_rParams) {
    for (AkUInt32 i = 0; i < AKGUITARDISTORTION_NUMEQBANDS; i++)
        io_rParams.PreEQ[i].bHasChanged = true;
    for (AkUInt32 i = 0; i < AKGUITARDISTORTION_NUMEQBANDS; i++)
        io_rParams.PostEQ[i].bHasChanged = true;
    io_rParams.Distortion.bHasChanged = true;
}

AK::IAkPluginParam* CreateAkGuitarDistortionFXParams(AK::IAkPluginMemAlloc* in_pAllocator) {
    return new (in_pAllocator, s_file, 18) CAkGuitarDistortionFXParams();
}

CAkGuitarDistortionFXParams::CAkGuitarDistortionFXParams() {
    SetAllParamsChanged(m_Params);
}

CAkGuitarDistortionFXParams::~CAkGuitarDistortionFXParams() {}

CAkGuitarDistortionFXParams::CAkGuitarDistortionFXParams(const CAkGuitarDistortionFXParams& in_rCopy) {
    m_Params = in_rCopy.m_Params;
    SetAllParamsChanged(m_Params);
}

AK::IAkPluginParam* CAkGuitarDistortionFXParams::Clone(AK::IAkPluginMemAlloc* in_pAllocator) {
    return new (in_pAllocator, s_file, 41) CAkGuitarDistortionFXParams(*this);
}

AKRESULT CAkGuitarDistortionFXParams::Init(AK::IAkPluginMemAlloc* in_pAllocator, const void* in_pParamsBlock,
                                           AkUInt32 in_ulBlockSize) {
    if (in_ulBlockSize == 0) {
        // Defaults come from the constructor.
        return AK_Success;
    }
    return SetParamsBlock(in_pParamsBlock, in_ulBlockSize);
}

AKRESULT CAkGuitarDistortionFXParams::Term(AK::IAkPluginMemAlloc* in_pAllocator) {
    AkPluginDelete(in_pAllocator, this);
    return AK_Success;
}

AKRESULT CAkGuitarDistortionFXParams::SetParamsBlock(const void* in_pParamsBlock, AkUInt32 in_ulBlockSize) {
    const AkUInt8* pParamsBlock = static_cast<const AkUInt8*>(in_pParamsBlock);
    for (AkUInt32 i = 0; i < AKGUITARDISTORTION_NUMEQBANDS; i++) {
        m_Params.PreEQ[i].eFilterType = AK::ReadBankData<AkUInt32>(pParamsBlock, in_ulBlockSize);
        m_Params.PreEQ[i].fGain = AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize);
        m_Params.PreEQ[i].fFrequency = AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize);
        m_Params.PreEQ[i].fQFactor = AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize);
        m_Params.PreEQ[i].bOnOff = AK::ReadBankData<bool>(pParamsBlock, in_ulBlockSize);
    }
    for (AkUInt32 i = 0; i < AKGUITARDISTORTION_NUMEQBANDS; i++) {
        m_Params.PostEQ[i].eFilterType = AK::ReadBankData<AkUInt32>(pParamsBlock, in_ulBlockSize);
        m_Params.PostEQ[i].fGain = AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize);
        m_Params.PostEQ[i].fFrequency = AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize);
        m_Params.PostEQ[i].fQFactor = AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize);
        m_Params.PostEQ[i].bOnOff = AK::ReadBankData<bool>(pParamsBlock, in_ulBlockSize);
    }
    m_Params.Distortion.eDistortionType = AK::ReadBankData<AkUInt32>(pParamsBlock, in_ulBlockSize);
    m_Params.Distortion.fDrive = AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize);
    m_Params.Distortion.fTone = AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize);
    m_Params.Distortion.fRectification = AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize);
    m_Params.fOutputLevel = AK::dBToLin(AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize));
    m_Params.fWetDryMix = AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize);
    SetAllParamsChanged(m_Params);
    return AK_Success;
}

// SetParam (0x710094CCE0): not identical yet (the closest candidate, wip/gd_full_setparam265.cpp, has every branch
// and constant; the pre-EQ gain clamp is branches where the original selects (fcsel), and the band cases return
// through w0 where the original copies a shared w8)
