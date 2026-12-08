#include "Plugins/Effects/AkRoomVerb/AkRoomVerbFXParams.h"

#include "AK/SoundEngine/Common/AkBankReadHelpers.h"
#include "AK/Tools/Common/AkMath.h"

// AK_PLUGIN_NEW's __FILE__; the line numbers passed with it are the original's __LINE__.
static const char s_file[] = "D:/wwise/SDK/source/SoundEngine/Plugins/Effects/AkRoomVerb/AkRoomVerbFXParams.cpp";

AK::IAkPluginParam* CreateAkRoomVerbFXParams(AK::IAkPluginMemAlloc* in_pAllocator) {
    return new (in_pAllocator, s_file, 20) CAkRoomVerbFXParams();
}

CAkRoomVerbFXParams::CAkRoomVerbFXParams() {}

CAkRoomVerbFXParams::~CAkRoomVerbFXParams() {}

CAkRoomVerbFXParams::CAkRoomVerbFXParams(const CAkRoomVerbFXParams& in_rCopy) {
    m_Params.sRTPCParams = in_rCopy.m_Params.sRTPCParams;
    m_Params.sRTPCParams.bDirty = true;
    m_Params.sInvariantParams = in_rCopy.m_Params.sInvariantParams;
    m_Params.sInvariantParams.bDirty = true;
    m_Params.sAlgoTunings = in_rCopy.m_Params.sAlgoTunings;
}

AK::IAkPluginParam* CAkRoomVerbFXParams::Clone(AK::IAkPluginMemAlloc* in_pAllocator) {
    return new (in_pAllocator, s_file, 45) CAkRoomVerbFXParams(*this);
}

AKRESULT CAkRoomVerbFXParams::Term(AK::IAkPluginMemAlloc* in_pAllocator) {
    AkPluginDelete(in_pAllocator, this);
    return AK_Success;
}

AKRESULT CAkRoomVerbFXParams::SetParamsBlock(const void* in_pParamsBlock, AkUInt32 in_ulBlockSize) {
    const AkUInt8* pParamsBlock = static_cast<const AkUInt8*>(in_pParamsBlock);
    m_Params.sRTPCParams.fDecayTime = AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize);
    m_Params.sRTPCParams.fHFDamping = AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize);
    m_Params.sRTPCParams.fDiffusion = AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize);
    m_Params.sRTPCParams.fStereoWidth = AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize);
    m_Params.sRTPCParams.fFilter1Gain = AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize);
    m_Params.sRTPCParams.fFilter1Freq = AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize);
    m_Params.sRTPCParams.fFilter1Q = AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize);
    m_Params.sRTPCParams.fFilter2Gain = AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize);
    m_Params.sRTPCParams.fFilter2Freq = AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize);
    m_Params.sRTPCParams.fFilter2Q = AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize);
    m_Params.sRTPCParams.fFilter3Gain = AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize);
    m_Params.sRTPCParams.fFilter3Freq = AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize);
    m_Params.sRTPCParams.fFilter3Q = AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize);
    m_Params.sRTPCParams.fFrontLevel = AK::dBToLin(AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize));
    m_Params.sRTPCParams.fRearLevel = AK::dBToLin(AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize));
    m_Params.sRTPCParams.fCenterLevel = AK::dBToLin(AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize));
    m_Params.sRTPCParams.fLFELevel = AK::dBToLin(AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize));
    m_Params.sRTPCParams.fDryLevel = AK::dBToLin(AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize));
    m_Params.sRTPCParams.fERLevel = AK::dBToLin(AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize));
    m_Params.sRTPCParams.fReverbLevel = AK::dBToLin(AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize) - 3.0f);
    m_Params.sInvariantParams.bEnableEarlyReflections = AK::ReadBankData<bool>(pParamsBlock, in_ulBlockSize);
    m_Params.sInvariantParams.uERPattern = AK::ReadBankData<AkUInt32>(pParamsBlock, in_ulBlockSize);
    m_Params.sInvariantParams.fReverbDelay = AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize);
    m_Params.sInvariantParams.fRoomSize = AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize);
    m_Params.sInvariantParams.fERFrontBackDelay = AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize);
    m_Params.sInvariantParams.fDensity = AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize);
    m_Params.sInvariantParams.fRoomShape = AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize);
    m_Params.sInvariantParams.uNumReverbUnits = AK::ReadBankData<AkUInt32>(pParamsBlock, in_ulBlockSize);
    m_Params.sInvariantParams.bEnableToneControls = AK::ReadBankData<bool>(pParamsBlock, in_ulBlockSize);
    m_Params.sInvariantParams.eFilter1Pos = AK::ReadBankData<AkUInt32>(pParamsBlock, in_ulBlockSize);
    m_Params.sInvariantParams.eFilter1Curve = AK::ReadBankData<AkUInt32>(pParamsBlock, in_ulBlockSize);
    m_Params.sInvariantParams.eFilter2Pos = AK::ReadBankData<AkUInt32>(pParamsBlock, in_ulBlockSize);
    m_Params.sInvariantParams.eFilter2Curve = AK::ReadBankData<AkUInt32>(pParamsBlock, in_ulBlockSize);
    m_Params.sInvariantParams.eFilter3Pos = AK::ReadBankData<AkUInt32>(pParamsBlock, in_ulBlockSize);
    m_Params.sInvariantParams.eFilter3Curve = AK::ReadBankData<AkUInt32>(pParamsBlock, in_ulBlockSize);
    m_Params.sInvariantParams.fInputCenterLevel = AK::dBToLin(AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize));
    m_Params.sInvariantParams.fInputLFELevel = AK::dBToLin(AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize));
    m_Params.sAlgoTunings.fDensityDelayMin = AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize);
    m_Params.sAlgoTunings.fDensityDelayMax = AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize);
    m_Params.sAlgoTunings.fDensityDelayRdmPerc = AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize);
    m_Params.sAlgoTunings.fRoomShapeMin = AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize);
    m_Params.sAlgoTunings.fRoomShapeMax = AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize);
    m_Params.sAlgoTunings.fDiffusionDelayScalePerc = AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize);
    m_Params.sAlgoTunings.fDiffusionDelayMax = AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize);
    m_Params.sAlgoTunings.fDiffusionDelayRdmPerc = AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize);
    m_Params.sAlgoTunings.fDCFilterCutFreq = AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize);
    m_Params.sAlgoTunings.fReverbUnitInputDelay = AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize);
    m_Params.sAlgoTunings.fReverbUnitInputDelayRmdPerc = AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize);
    m_Params.sRTPCParams.bDirty = true;
    m_Params.sInvariantParams.bDirty = true;
    return AK_Success;
}

// Init (0x71009BE1F0) and SetParam (0x71009BE580) are not written yet. Init, Term, SetParamsBlock and SetParam lie in
// AkRoomVerbFX.cpp's range by the splits (the unit should end with SetParam).
