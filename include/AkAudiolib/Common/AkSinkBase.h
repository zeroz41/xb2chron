#ifndef AKAUDIOLIB_COMMON_AKSINKBASE_H
#define AKAUDIOLIB_COMMON_AKSINKBASE_H

#include "AK/SoundEngine/Common/IAkPlugin.h"

// "D:/wwise/SDK/source/SoundEngine/AkAudiolib/Common/AkSinkBase.cpp".
// The 0x18-byte sink of plug-in 181 (vtable lbl_7100E5D528, constructor fn_7100A6D680): it takes its record from
// AkSinkParamsStereo, needs one frame at a time, consumes nothing and never starves. Lead: the SDK's dummy sink
// (AkSinkBase.cpp's built-in sinks). The class name is not the original's.
class TUnk_E5D528 : public AK::IAkSinkPlugin {
public:
    TUnk_E5D528();  // fn_7100A6D680
    virtual ~TUnk_E5D528() {}  // fn_7100A6D800

    virtual AKRESULT Term(AK::IAkPluginMemAlloc* in_pAllocator);
    virtual AKRESULT Reset();
    virtual AKRESULT GetPluginInfo(AkPluginInfo& out_rPluginInfo);
    virtual AKRESULT Init(AK::IAkPluginMemAlloc* in_pAllocator, AK::IAkSinkPluginContext* in_pSinkPluginContext,
                          AK::IAkPluginParam* in_pParams, AkAudioFormat& io_rFormat);
    virtual AKRESULT IsDataNeeded(AkUInt32& out_uNumFramesNeeded);
    virtual void Consume(AkAudioBuffer* in_pInputBuffer);
    virtual bool IsStarved();
    virtual void ResetStarved();
    virtual void fn_7100A6D7D0(TUnk_ACE5D0Out& out_rRecord);
    virtual void fn_7100A6D7F0();

    TUnk_ACE5D0Out m_record;  // +0x8: from the parameters' m_settings, the channel configuration fixed by Init
};

// AK_PLUGIN_NEW of TUnk_E5D528: the factory of sink plug-in 181 (AkSinkBase.cpp, the split before the class's unit).
AK::IAkPlugin* fn_7100A6D630(AK::IAkPluginMemAlloc* in_pAllocator);

#endif
