#include "AkAudiolib/Common/AkSinkPluginParams.h"

#include "AK/SoundEngine/Common/AkBankReadHelpers.h"

// AK_PLUGIN_NEW's __FILE__; the line numbers passed with it are the original's __LINE__.
static const char s_file[] = "D:/wwise/SDK/source/SoundEngine/AkAudiolib/Common/AkSinkPluginParams.cpp";

AK::IAkPluginParam* fn_7100A6D940(AK::IAkPluginMemAlloc* in_pAllocator) {
    return new (in_pAllocator, s_file, 22) AkSinkParamsMain();
}

AK::IAkPluginParam* fn_7100A6D990(AK::IAkPluginMemAlloc* in_pAllocator) {
    return new (in_pAllocator, s_file, 27) AkSinkParamsStereo();
}

AKRESULT AkSinkParamsMain::Init(AK::IAkPluginMemAlloc* in_pAllocator, const void* in_pParamsBlock,
                                AkUInt32 in_ulBlockSize) {
    if (in_ulBlockSize == 0)
        return AK_Success;
    return SetParamsBlock(in_pParamsBlock, in_ulBlockSize);
}

AKRESULT AkSinkParamsMain::Term(AK::IAkPluginMemAlloc* in_pAllocator) {
    AkPluginDelete(in_pAllocator, this);
    return AK_Success;
}

AkSinkParamsMain::AkSinkParamsMain()
    : m_flag(false), m_mainConfig(12, 0x2D63F), m_otherConfig(12, 0x2D63F), m_option(true), m_count(32), m_changed(0) {}

AkSinkParamsMain::AkSinkParamsMain(const AkSinkParamsMain& in_rCopy) {
    m_flag = in_rCopy.m_flag;
    m_mainConfig = in_rCopy.m_mainConfig;
    m_otherConfig = in_rCopy.m_otherConfig;
    m_option = in_rCopy.m_option;
    m_count = in_rCopy.m_count;
}

AK::IAkPluginParam* AkSinkParamsMain::Clone(AK::IAkPluginMemAlloc* in_pAllocator) {
    return new (in_pAllocator, s_file, 69) AkSinkParamsMain(*this);
}

AKRESULT AkSinkParamsMain::SetParamsBlock(const void* in_pParamsBlock, AkUInt32 in_ulBlockSize) {
    const AkUInt8* data = static_cast<const AkUInt8*>(in_pParamsBlock);
    m_flag = AK::ReadBankData<bool>(data, in_ulBlockSize);
    m_mainConfig.Deserialize(AK::ReadBankData<AkUInt32>(data, in_ulBlockSize));
    m_otherConfig.Deserialize(AK::ReadBankData<AkUInt32>(data, in_ulBlockSize));
    m_option = AK::ReadBankData<bool>(data, in_ulBlockSize);
    m_count = AK::ReadBankData<AkUInt16>(data, in_ulBlockSize);
    return AK_Success;
}

AKRESULT AkSinkParamsMain::SetParam(AkPluginParamID in_paramID, const void* in_pValue, AkUInt32 in_uParamSize) {
    if (in_pValue == nullptr)
        return AK_InvalidParameter;
    const AkUInt8* data = static_cast<const AkUInt8*>(in_pValue);
    switch (in_paramID) {
    case 0: {
        bool value = AK::ReadBankData<bool>(data, in_uParamSize);
        if (m_flag != value)
            m_changed |= 1 << 0;
        m_flag = value;
        break;
    }
    case 1: {
        AkUInt32 value = AK::ReadBankData<AkUInt32>(data, in_uParamSize);
        if (m_mainConfig.Serialize() != value)
            m_changed |= 1 << 1;
        m_mainConfig.Deserialize(value);
        break;
    }
    case 2: {
        AkUInt32 value = AK::ReadBankData<AkUInt32>(data, in_uParamSize);
        if (m_otherConfig.Serialize() != value)
            m_changed |= 1 << 2;
        m_otherConfig.Deserialize(value);
        break;
    }
    case 3: {
        bool value = AK::ReadBankData<bool>(data, in_uParamSize);
        if (m_option != value)
            m_changed |= 1 << 3;
        m_option = value;
        break;
    }
    case 4: {
        AkUInt16 value = AK::ReadBankData<AkUInt16>(data, in_uParamSize);
        if (m_count != value)
            m_changed |= 1 << 4;
        m_count = value;
        break;
    }
    default:
        return AK_InvalidParameter;
    }
    return AK_Success;
}

AK::IAkPluginParam* fn_7100A6DC60(AK::IAkPluginMemAlloc* in_pAllocator) {
    return new (in_pAllocator, s_file, 142) AkSinkParamsFlag();
}

AkSinkParamsFlag::AkSinkParamsFlag() {}

AkSinkParamsFlag::~AkSinkParamsFlag() {}

AkSinkParamsFlag::AkSinkParamsFlag(const AkSinkParamsFlag& in_rCopy) {
    m_flag = in_rCopy.m_flag;
}

AK::IAkPluginParam* AkSinkParamsFlag::Clone(AK::IAkPluginMemAlloc* in_pAllocator) {
    return new (in_pAllocator, s_file, 163) AkSinkParamsFlag(*this);
}

AKRESULT AkSinkParamsFlag::Init(AK::IAkPluginMemAlloc* in_pAllocator, const void* in_pParamsBlock,
                                AkUInt32 in_ulBlockSize) {
    if (in_ulBlockSize == 0) {
        m_flag = true;
        return AK_Success;
    }
    return SetParamsBlock(in_pParamsBlock, in_ulBlockSize);
}

AKRESULT AkSinkParamsFlag::Term(AK::IAkPluginMemAlloc* in_pAllocator) {
    AkPluginDelete(in_pAllocator, this);
    return AK_Success;
}

AKRESULT AkSinkParamsFlag::SetParamsBlock(const void* in_pParamsBlock, AkUInt32 in_ulBlockSize) {
    const AkUInt8* data = static_cast<const AkUInt8*>(in_pParamsBlock);
    m_flag = AK::ReadBankData<bool>(data, in_ulBlockSize);
    return AK_Success;
}

AKRESULT AkSinkParamsFlag::SetParam(AkPluginParamID in_paramID, const void* in_pValue, AkUInt32 in_uParamSize) {
    if (in_paramID != 0 || in_pValue == nullptr)
        return AK_InvalidParameter;
    m_flag = *static_cast<const bool*>(in_pValue);
    return AK_Success;
}

// The flag first, then the record assigned whole: the original's store order (flag, record tail, vtable, config).
AkSinkParamsStereo::AkSinkParamsStereo() {
    m_bUseObjects = false;
    m_settings = TUnk_ACE5D0Out(AkChannelConfig(2, 3));
}

AkSinkParamsStereo::AkSinkParamsStereo(const AkSinkParamsStereo& in_rCopy) {
    m_bUseObjects = in_rCopy.m_bUseObjects;
    m_settings = in_rCopy.m_settings;
}

AK::IAkPluginParam* AkSinkParamsStereo::Clone(AK::IAkPluginMemAlloc* in_pAllocator) {
    return new (in_pAllocator, s_file, 234) AkSinkParamsStereo(*this);
}

AKRESULT AkSinkParamsStereo::Init(AK::IAkPluginMemAlloc* in_pAllocator, const void* in_pParamsBlock,
                                  AkUInt32 in_ulBlockSize) {
    if (in_ulBlockSize == 0)
        return AK_Success;
    return SetParamsBlock(in_pParamsBlock, in_ulBlockSize);
}

AKRESULT AkSinkParamsStereo::Term(AK::IAkPluginMemAlloc* in_pAllocator) {
    AkPluginDelete(in_pAllocator, this);
    return AK_Success;
}

AKRESULT AkSinkParamsStereo::SetParamsBlock(const void* in_pParamsBlock, AkUInt32 in_ulBlockSize) {
    return AK_Success;
}

AKRESULT AkSinkParamsStereo::SetParam(AkPluginParamID in_paramID, const void* in_pValue, AkUInt32 in_uParamSize) {
    return AK_Success;
}
