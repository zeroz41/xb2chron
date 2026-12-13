#ifndef AKAUDIOLIB_COMMON_AKSYSTEMOUTPUTMETA_H
#define AKAUDIOLIB_COMMON_AKSYSTEMOUTPUTMETA_H

#include "AK/Plugin/PluginServices/AkFXParameterChangeHandler.h"
#include "AK/SoundEngine/Common/IAkPlugin.h"

// The parameter object of the metadata plug-in 900 (vtable lbl_7100E5E858, 0x18 bytes): one integer parameter (id 0,
// a float rounded to nearest) behind a change bit set. The name is not the original's (none survives); constructor
// fn_7100A90080, copy constructor fn_7100A900E0, D2 fn_7100A900A0 and D0 fn_7100A900B0 sit at the end of the split
// before this unit (unit_7100A8C4F0).
class TUnk_E5E858 : public AK::IAkPluginParam {
public:
    TUnk_E5E858();
    TUnk_E5E858(const TUnk_E5E858& in_rCopy);
    virtual ~TUnk_E5E858();

    virtual AKRESULT SetParam(AkPluginParamID in_paramID, const void* in_pValue, AkUInt32 in_uParamSize);
    virtual AK::IAkPluginParam* Clone(AK::IAkPluginMemAlloc* in_pAllocator);
    virtual AKRESULT Init(AK::IAkPluginMemAlloc* in_pAllocator, const void* in_pParamsBlock, AkUInt32 in_ulBlockSize);
    virtual AKRESULT Term(AK::IAkPluginMemAlloc* in_pAllocator);
    virtual AKRESULT SetParamsBlock(const void* in_pParamsBlock, AkUInt32 in_ulBlockSize);

    AK::AkFXParameterChangeHandler<1> m_paramChangeHandler;  // 0x08
    AkInt32 m_iValue;                                        // 0x0C: parameter 0 (default 0)
    AkUInt8 pad_10[0x8];  // up to the 0x18 the factory and Clone allocate; no member reads or writes it
};

// "D:/wwise/SDK/source/SoundEngine/AkAudiolib/Common/AkSystemOutputMeta.cpp".
// AK_PLUGIN_NEW of the 0x18-byte parameter object (constructor fn_7100A90080): the parameter factory of the metadata
// plug-in 900 (its registration has no instance factory).
AK::IAkPluginParam* fn_7100A90250(AK::IAkPluginMemAlloc* in_pAllocator);

#endif
