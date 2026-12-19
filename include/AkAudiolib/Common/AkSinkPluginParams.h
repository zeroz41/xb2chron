#ifndef AKAUDIOLIB_COMMON_AKSINKPLUGINPARAMS_H
#define AKAUDIOLIB_COMMON_AKSINKPLUGINPARAMS_H

#include "AK/SoundEngine/Common/IAkPlugin.h"

// Wwise (Audiokinetic) sink (audio device) plug-in parameters; the unit is named after the
// "D:/wwise/SDK/source/SoundEngine/AkAudiolib/Common/AkSinkPluginParams.cpp" string it holds. Three parameter
// classes, registered by _GLOBAL__sub_I_AkSinkBase.cpp as sink plug-ins (type 7) 0xAE, 0xAF and 0xB5 with the
// factories below. No name for these classes survives (no symbols or RTTI): the class and field names are roles
// (the names are not the original's).

// Parameters of sink plug-in 0xAE (vtable lbl_7100E5D5B0, 0x20 bytes). SetParam ids 0..4 address the five
// parameters in order and set bit (1 << id) of m_changed when the value differs.
class AkSinkParamsMain : public AK::IAkPluginParam {
public:
    AkSinkParamsMain();                                  // fn_7100A6DA50
    AkSinkParamsMain(const AkSinkParamsMain& in_rCopy);  // fn_7100A6DA90
    virtual ~AkSinkParamsMain() {}

    virtual AKRESULT SetParam(AkPluginParamID in_paramID, const void* in_pValue, AkUInt32 in_uParamSize);
    virtual AK::IAkPluginParam* Clone(AK::IAkPluginMemAlloc* in_pAllocator);
    virtual AKRESULT Init(AK::IAkPluginMemAlloc* in_pAllocator, const void* in_pParamsBlock, AkUInt32 in_ulBlockSize);
    virtual AKRESULT Term(AK::IAkPluginMemAlloc* in_pAllocator);
    virtual AKRESULT SetParamsBlock(const void* in_pParamsBlock, AkUInt32 in_ulBlockSize);

    bool m_flag;                    // param 0, default false
    AkChannelConfig m_mainConfig;   // param 1, default 7.1.4
    AkChannelConfig m_otherConfig;  // param 2, default 7.1.4
    bool m_option;                  // param 3, default true
    AkUInt16 m_count;               // param 4, default 32
    AkUInt8 m_changed;              // bit (1 << param id) set by SetParam when a value changes
};

// Parameters of sink plug-in 0xAF (vtable lbl_7100E5D5F8, 0x10 bytes): one bool, param 0, true when Init gets no
// parameter block.
class AkSinkParamsFlag : public AK::IAkPluginParam {
public:
    AkSinkParamsFlag();                                  // fn_7100A6DCB0
    AkSinkParamsFlag(const AkSinkParamsFlag& in_rCopy);  // fn_7100A6DD10
    virtual ~AkSinkParamsFlag();                         // fn_7100A6DCD0

    virtual AKRESULT SetParam(AkPluginParamID in_paramID, const void* in_pValue, AkUInt32 in_uParamSize);
    virtual AK::IAkPluginParam* Clone(AK::IAkPluginMemAlloc* in_pAllocator);
    virtual AKRESULT Init(AK::IAkPluginMemAlloc* in_pAllocator, const void* in_pParamsBlock, AkUInt32 in_ulBlockSize);
    virtual AKRESULT Term(AK::IAkPluginMemAlloc* in_pAllocator);
    virtual AKRESULT SetParamsBlock(const void* in_pParamsBlock, AkUInt32 in_ulBlockSize);

    bool m_flag;
};

// Parameters of sink plug-in 0xB5 (vtable lbl_7100E5D640, 0x20 bytes): a channel configuration (default stereo)
// and zero-initialised settings no SetParam/SetParamsBlock writes. Init and Term fold with AkSinkParamsMain's.
class AkSinkParamsStereo : public AK::IAkPluginParam {
public:
    AkSinkParamsStereo();  // fn_7100A6DE50: stereo channel config, the rest zero
    AkSinkParamsStereo(const AkSinkParamsStereo& in_rCopy);  // fn_7100A6DE80
    virtual ~AkSinkParamsStereo() {}

    virtual AKRESULT SetParam(AkPluginParamID in_paramID, const void* in_pValue, AkUInt32 in_uParamSize);
    virtual AK::IAkPluginParam* Clone(AK::IAkPluginMemAlloc* in_pAllocator);
    virtual AKRESULT Init(AK::IAkPluginMemAlloc* in_pAllocator, const void* in_pParamsBlock, AkUInt32 in_ulBlockSize);
    virtual AKRESULT Term(AK::IAkPluginMemAlloc* in_pAllocator);
    virtual AKRESULT SetParamsBlock(const void* in_pParamsBlock, AkUInt32 in_ulBlockSize);

    // +0x8: a channel configuration and zero-initialised fields no SetParam/SetParamsBlock writes, copied as one value
    // (14 bytes: AkChannelConfig's constructor makes the record non-POD, so its tail padding is left out of copies).
    TUnk_ACE5D0Out m_settings;
    // By value: the sink's Init loads the whole 16 bytes (tail padding too) and stores the 14 of the record.
    TUnk_ACE5D0Out GetSettings() const { return m_settings; }
    // +0x18: the sink's Init (TUnk_E5D528) answers the objects configuration when set and the channel mask is not
    // mono (the name is not the original's).
    bool m_bUseObjects;
};

// Factories (AK::IAkPluginParam* Create...(allocator)) registered for the three plug-ins.
AK::IAkPluginParam* fn_7100A6D940(AK::IAkPluginMemAlloc* in_pAllocator);  // new AkSinkParamsMain
AK::IAkPluginParam* fn_7100A6D990(AK::IAkPluginMemAlloc* in_pAllocator);  // new AkSinkParamsStereo
AK::IAkPluginParam* fn_7100A6DC60(AK::IAkPluginMemAlloc* in_pAllocator);  // new AkSinkParamsFlag

#endif
