#ifndef PLUGINS_SOURCES_AKSILENCESOURCE_AKFXSRCSILENCE_H
#define PLUGINS_SOURCES_AKSILENCESOURCE_AKFXSRCSILENCE_H

#include "AK/SoundEngine/Common/IAkPlugin.h"

// Wwise source AkSilenceSource (plug-in id 101, type 2: the registration _GLOBAL__sub_I_AkFXSrcSilence.cpp), from
// "D:/wwise/SDK/source/SoundEngine/Plugins/Sources/AkSilenceSource/AkFXSrcSilence.cpp": both factories, the
// parameter class (vtable lbl_7100E57A08, 0x18 bytes) and the source (vtable lbl_7100E57A50, 0x30 bytes) come from
// that one file. Class and factory names follow the SDK convention (CAkFXSrcSilence[Params], CreateAkFXSrcSilence
// [Params]); field names are roles (not the original's).

struct AkFXSrcSilenceParams {
    AkReal32 fDuration;               // param 0, seconds, default 1
    AkReal32 fRandomizedLengthMinus;  // param 1, lower bound of the random offset added to the duration, default 0
    AkReal32 fRandomizedLengthPlus;   // param 2, upper bound, default 0
};

class CAkFXSrcSilenceParams : public AK::IAkPluginParam {
public:
    CAkFXSrcSilenceParams();
    CAkFXSrcSilenceParams(const CAkFXSrcSilenceParams& in_rCopy);
    virtual ~CAkFXSrcSilenceParams();

    virtual AKRESULT SetParam(AkPluginParamID in_paramID, const void* in_pValue, AkUInt32 in_uParamSize);
    virtual AK::IAkPluginParam* Clone(AK::IAkPluginMemAlloc* in_pAllocator);
    virtual AKRESULT Init(AK::IAkPluginMemAlloc* in_pAllocator, const void* in_pParamsBlock, AkUInt32 in_ulBlockSize);
    virtual AKRESULT Term(AK::IAkPluginMemAlloc* in_pAllocator);
    virtual AKRESULT SetParamsBlock(const void* in_pParamsBlock, AkUInt32 in_ulBlockSize);

    AkFXSrcSilenceParams m_Params;
};

class CAkFXSrcSilence : public AK::IAkSourcePlugin {
public:
    CAkFXSrcSilence();
    virtual ~CAkFXSrcSilence();

    virtual AKRESULT Term(AK::IAkPluginMemAlloc* in_pAllocator);
    virtual AKRESULT Reset();
    virtual AKRESULT GetPluginInfo(AkPluginInfo& out_rPluginInfo);
    virtual AKRESULT Init(AK::IAkPluginMemAlloc* in_pAllocator, AK::IAkSourcePluginContext* in_pSourcePluginContext,
                          AK::IAkPluginParam* in_pParams, AkAudioFormat& io_rFormat);
    virtual AkReal32 GetDuration() const;
    virtual AKRESULT StopLooping();
    virtual AKRESULT Seek(AkUInt32 in_uPosition);
    virtual AKRESULT TimeSkip(AkUInt32& io_uFrames);
    virtual void Execute(AkAudioBuffer* io_pBufferOut);

private:
    // The length of one loop in seconds from the current duration parameter (RTPC) and this instance's random offset,
    // at least 1 ms; TimeSkip and Seek recompute it.
    AkReal32 GetLoopDuration() const {
        AkReal32 fDuration = m_pParams->m_Params.fDuration + m_fRandomOffset;
        return fDuration > 0.001f ? fDuration : 0.001f;
    }

    AkUInt32 m_uSampleRate;
    AkUInt32 m_uBytesPerSample;               // the format's bits per sample / 8
    AkUInt32 m_uBytesProduced;                // Reset clears it, TimeSkip advances it, Seek sets it
    AkReal32 m_fRandomOffset;                 // drawn once in Init between the parameter's two random bounds
    AkInt16 m_sNumLoops;                      // the context's loop count, 0 = infinite; StopLooping sets 1
    AkUInt16 m_reserved1A;                    // Reset clears it (the name is not the original's)
    AkReal32 m_fDuration;                     // Init's loop duration, GetDuration reports it
    CAkFXSrcSilenceParams* m_pParams;
    AK::IAkSourcePluginContext* m_pSourceFXContext;
};

// AK_PLUGIN_NEW(allocator, CAkFXSrcSilence()): the source factory the registration (plug-in id 101) holds.
AK::IAkPlugin* CreateAkFXSrcSilence(AK::IAkPluginMemAlloc* in_pAllocator);
// AK_PLUGIN_NEW(allocator, CAkFXSrcSilenceParams()): its parameter factory.
AK::IAkPluginParam* CreateAkFXSrcSilenceParams(AK::IAkPluginMemAlloc* in_pAllocator);

#endif
