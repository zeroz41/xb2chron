#include "AkAudiolib/Common/AkSystemOutputMeta.h"

// The split puts the parameter object's constructors and destructors at the end of unit_7100A8C4F0; its other
// members start this unit.

AK::IAkPluginParam* TUnk_E5E858::Clone(AK::IAkPluginMemAlloc* in_pAllocator) {
    return new (in_pAllocator, "D:/wwise/SDK/source/SoundEngine/AkAudiolib/Common/AkSystemOutputMeta.cpp", 39)
        TUnk_E5E858(*this);
}

AKRESULT TUnk_E5E858::Init(AK::IAkPluginMemAlloc* in_pAllocator, const void* in_pParamsBlock, AkUInt32 in_ulBlockSize) {
    if (in_ulBlockSize == 0) {
        m_iValue = 0;
        m_paramChangeHandler.SetAllParamChanges();
        return AK_Success;
    }
    return SetParamsBlock(in_pParamsBlock, in_ulBlockSize);
}

AKRESULT TUnk_E5E858::Term(AK::IAkPluginMemAlloc* in_pAllocator) {
    AkPluginDelete(in_pAllocator, this);
    return AK_Success;
}

AKRESULT TUnk_E5E858::SetParamsBlock(const void* in_pParamsBlock, AkUInt32 in_ulBlockSize) {
    m_iValue = *static_cast<const AkInt32*>(in_pParamsBlock);
    m_paramChangeHandler.SetAllParamChanges();
    return AK_Success;
}

AKRESULT TUnk_E5E858::SetParam(AkPluginParamID in_paramID, const void* in_pValue, AkUInt32 in_uParamSize) {
    if (in_paramID != 0 || !in_pValue)
        return AK_InvalidParameter;
    m_iValue = (AkInt32)(*static_cast<const AkReal32*>(in_pValue) + 0.5f);
    m_paramChangeHandler.SetParamChange(in_paramID);
    return AK_Success;
}

AK::IAkPluginParam* fn_7100A90250(AK::IAkPluginMemAlloc* in_pAllocator) {
    return new (in_pAllocator, "D:/wwise/SDK/source/SoundEngine/AkAudiolib/Common/AkSystemOutputMeta.cpp", 109)
        TUnk_E5E858();
}
