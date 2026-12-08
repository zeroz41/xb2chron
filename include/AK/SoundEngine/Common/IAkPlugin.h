#ifndef AK_SOUNDENGINE_COMMON_IAKPLUGIN_H
#define AK_SOUNDENGINE_COMMON_IAKPLUGIN_H

#include <stddef.h>

// Wwise (Audiokinetic) plug-in interfaces. The game carries no symbols or RTTI for Wwise; these are the public SDK
// declarations, checked against the binary: the plug-in parameter vtables of AkSinkPluginParams.cpp
// (lbl_7100E5D5B0/D5F8/D640) hold, after the two destructor slots, SetParam (id, value, size), Clone (allocator),
// Init (allocator, block, size), Term (allocator) and SetParamsBlock (block, size) in that order, and their factories
// and Clone call allocator slot 2 as Malloc(size, file, line) (the "D:/wwise/SDK/source/..." __FILE__ string and
// __LINE__ of AK_PLUGIN_NEW), Term calls slot 3 as Free(object) (AK_PLUGIN_DELETE).

typedef unsigned char AkUInt8;
typedef short AkInt16;
typedef unsigned short AkUInt16;
typedef unsigned int AkUInt32;
typedef int AkInt32;
typedef float AkReal32;
// Signed in the SDK: AkParametricEQFXParams::SetParam divides the id by 5 as a signed 16-bit value (sxth).
typedef AkInt16 AkPluginParamID;

enum AKRESULT {
    AK_NotImplemented = 0,
    AK_Success = 1,
    AK_Fail = 2,
    AK_NoMoreData = 17,
    AK_InvalidParameter = 31,
    AK_DataReady = 45,
};

// AK_WWISESDK_VERSION_COMBINED, (major << 8) | minor: the plug-ins' GetPluginInfo report 0x7E801 (2024.1).
#define AK_WWISESDK_VERSION_COMBINED ((2024 << 8) | 1)

// One byte: GetPluginInfo stores it with strb, the static registrations at +8 as a byte (2 = source).
enum AkPluginType : AkUInt8 {
    AkPluginTypeNone = 0,
    AkPluginTypeCodec = 1,
    AkPluginTypeSource = 2,
    AkPluginTypeEffect = 3,
};

// A speaker setup packed in 32 bits: 0x2D63F10C = 12 channels, standard, 7.1.4 mask; 0x3102 = stereo.
struct AkChannelConfig {
    AkChannelConfig() : uNumChannels(0), eConfigType(0), uChannelMask(0) {}
    // A standard configuration (type 1).
    AkChannelConfig(AkUInt32 in_uNumChannels, AkUInt32 in_uChannelMask)
        : uNumChannels(in_uNumChannels), eConfigType(1), uChannelMask(in_uChannelMask) {}

    AkUInt32 Serialize() const { return uNumChannels | (eConfigType << 8) | (uChannelMask << 12); }
    void Deserialize(AkUInt32 in_uChannelConfig) {
        uNumChannels = in_uChannelConfig & 0xFF;
        eConfigType = (in_uChannelConfig >> 8) & 0xF;
        uChannelMask = in_uChannelConfig >> 12;
    }

    AkUInt32 uNumChannels : 8;
    AkUInt32 eConfigType : 4;
    AkUInt32 uChannelMask : 20;
};

// What GetPluginInfo fills: the type byte at 0, the SDK build at 4, the in-place flag at 8.
struct AkPluginInfo {
    AkPluginType eType;
    AkUInt32 uBuildVersion;
    bool bIsInPlace;
    bool bCanChangeRate;
    bool bReserved;
};

// Format handed to a source's Init: sample rate at 0, channel configuration at 4, then the 16-bit word whose bits 0-5
// are the bits per sample (the silence source reads them >> 3 as bytes per sample).
struct AkAudioFormat {
    AkUInt32 GetBitsPerSample() const { return uBitsPerSample; }

    AkUInt32 uSampleRate;
    AkChannelConfig channelConfig;
    AkUInt32 uBitsPerSample : 6;
    AkUInt32 uBlockAlign : 10;
    AkUInt32 uTypeID : 2;
    AkUInt32 uInterleaveID : 1;
};

// The buffer a source's Execute fills: data at 0, state at 0xC, maximum and valid frame counts at 0x10/0x12.
class AkAudioBuffer {
public:
    void* GetInterleavedData() { return pData; }
    AkUInt16 MaxFrames() const { return uMaxFrames; }

    void* pData;
    AkChannelConfig channelConfig;
    AKRESULT eState;
    AkUInt16 uMaxFrames;
    AkUInt16 uValidFrames;
};

namespace AK {

class IAkPluginMemAlloc {
protected:
    virtual ~IAkPluginMemAlloc() {}

public:
    virtual void* Malloc(size_t in_uSize, const char* in_pszFile, AkUInt32 in_uLine) = 0;
    virtual void Free(void* in_pMemAddress) = 0;
};

class IAkRTPCSubscriber {
protected:
    virtual ~IAkRTPCSubscriber() {}

public:
    virtual AKRESULT SetParam(AkPluginParamID in_paramID, const void* in_pValue, AkUInt32 in_uParamSize) = 0;
};

class IAkPluginParam : public IAkRTPCSubscriber {
protected:
    virtual ~IAkPluginParam() {}

public:
    virtual IAkPluginParam* Clone(IAkPluginMemAlloc* in_pAllocator) = 0;
    virtual AKRESULT Init(IAkPluginMemAlloc* in_pAllocator, const void* in_pParamsBlock, AkUInt32 in_ulBlockSize) = 0;
    virtual AKRESULT Term(IAkPluginMemAlloc* in_pAllocator) = 0;
    virtual AKRESULT SetParamsBlock(const void* in_pParamsBlock, AkUInt32 in_ulBlockSize) = 0;
};

class IAkSourcePluginContext;

// Plug-in instance interface. Slots after the two destructors, checked against the silence source's vtable
// (lbl_7100E57A50): Term, Reset, GetPluginInfo, then the two media-relocation defaults (emitted once, in the delay
// effect's unit: fn_7100948730 returns false, fn_7100948740 returns AK_NotImplemented).
class IAkPlugin {
protected:
    virtual ~IAkPlugin() {}

public:
    virtual AKRESULT Term(IAkPluginMemAlloc* in_pAllocator) = 0;
    virtual AKRESULT Reset() = 0;
    virtual AKRESULT GetPluginInfo(AkPluginInfo& out_rPluginInfo) = 0;
    virtual bool SupportMediaRelocation() const { return false; }
    virtual AKRESULT RelocateMedia(AkUInt8* in_pNewMedia, AkUInt8* in_pOldMedia) { return AK_NotImplemented; }
};

// Source plug-in: Init (allocator, context, parameters, format), GetDuration, GetEnvelope (default 1, emitted after
// the silence source's members), StopLooping, Seek, TimeSkip (Execute calls it through slot 0x60), Execute.
class IAkSourcePlugin : public IAkPlugin {
protected:
    virtual ~IAkSourcePlugin() {}

public:
    virtual AKRESULT Init(IAkPluginMemAlloc* in_pAllocator, IAkSourcePluginContext* in_pSourcePluginContext,
                          IAkPluginParam* in_pParams, AkAudioFormat& io_rFormat) = 0;
    virtual AkReal32 GetDuration() const = 0;
    virtual AkReal32 GetEnvelope() const { return 1.0f; }
    virtual AKRESULT StopLooping() { return AK_Success; }
    virtual AKRESULT Seek(AkUInt32 in_uPosition) { return AK_Success; }
    virtual AKRESULT TimeSkip(AkUInt32& io_uFrames) { return AK_NotImplemented; }
    virtual void Execute(AkAudioBuffer* io_pBuffer) = 0;
};

class IAkEffectPluginContext;

// Effect plug-in: Init (allocator, context, parameters, format) after the IAkPlugin slots.
class IAkEffectPlugin : public IAkPlugin {
protected:
    virtual ~IAkEffectPlugin() {}

public:
    virtual AKRESULT Init(IAkPluginMemAlloc* in_pAllocator, IAkEffectPluginContext* in_pEffectPluginContext,
                          IAkPluginParam* in_pParams, AkAudioFormat& io_rFormat) = 0;
};

// In-place effect: Execute (buffer) after Init; the meter's vtable (lbl_7100E53F10) ends there (no TimeSkip slot).
class IAkInPlaceEffectPlugin : public IAkEffectPlugin {
public:
    virtual void Execute(AkAudioBuffer* io_pBuffer) = 0;
};

}  // namespace AK

// AK_PLUGIN_NEW(allocator, T) is new (allocator, __FILE__, __LINE__) T: a non-throwing allocation, so the result is
// tested before the constructor runs.
inline void* operator new(size_t size, AK::IAkPluginMemAlloc* in_pAllocator, const char* szFile, AkUInt32 ulLine) throw() {
    return in_pAllocator->Malloc(size, szFile, ulLine);
}

// AK_PLUGIN_DELETE(allocator, object): virtual destructor, then the allocator's Free.
template <class T>
inline void AkPluginDelete(AK::IAkPluginMemAlloc* in_pAllocator, T* in_pObject) {
    if (in_pObject) {
        in_pObject->~T();
        in_pAllocator->Free(in_pObject);
    }
}

#endif
