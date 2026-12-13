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
typedef unsigned long AkUInt64;
typedef float AkReal32;
// Signed in the SDK: AkParametricEQFXParams::SetParam divides the id by 5 as a signed 16-bit value (sxth).
typedef AkInt16 AkPluginParamID;

enum AKRESULT {
    AK_NotImplemented = 0,
    AK_Success = 1,
    AK_Fail = 2,
    AK_NoMoreData = 17,
    AK_InvalidLanguage = 22,
    AK_InvalidParameter = 31,
    // The low-level IO sample code's results (unit_7100195770): a missing folder when creating a file, a failed
    // allocation, a missing file, any other file system failure, a full path longer than AK_MAX_PATH. The values are
    // the code's; the names are the SDK's as inferred from those uses.
    AK_PathNotFound = 36,
    AK_DataReady = 45,
    AK_InsufficientMemory = 52,
    AK_FileNotFound = 66,
    AK_FilePermissionError = 104,
    AK_FilePathTooLong = 108,
};

// AK_WWISESDK_VERSION_COMBINED, (major << 8) | minor: the plug-ins' GetPluginInfo report 0x7E801 (2024.1).
#define AK_WWISESDK_VERSION_COMBINED ((2024 << 8) | 1)

// One byte: GetPluginInfo stores it with strb, the static registrations at +8 as a byte (2 = source).
enum AkPluginType : AkUInt8 {
    AkPluginTypeNone = 0,
    AkPluginTypeCodec = 1,
    AkPluginTypeSource = 2,
    AkPluginTypeEffect = 3,
    AkPluginTypeSink = 7,      // the built-in sinks' registrations
    AkPluginTypeMetadata = 9,  // the system output metadata's registration
};

// A speaker setup packed in 32 bits: 0x2D63F10C = 12 channels, standard, 7.1.4 mask; 0x3102 = stereo.
struct AkChannelConfig {
    AkChannelConfig() : uNumChannels(0), eConfigType(0), uChannelMask(0) {}
    // A standard configuration (type 1).
    AkChannelConfig(AkUInt32 in_uNumChannels, AkUInt32 in_uChannelMask)
        : uNumChannels(in_uNumChannels), eConfigType(1), uChannelMask(in_uChannelMask) {}

    // The low-frequency speaker is bit 3 of the mask (AK_SPEAKER_LOW_FREQUENCY): the services' mixer entry
    // (fn_7100A58600) and the flanger's Init drop it from the channel count and the mask.
    bool HasLFE() const { return (uChannelMask & 0x8) != 0; }
    // Branch-free in the binary: the mask always loses the bit and the count loses (old - new mask) >> 3.
    void RemoveLFE() {
        AkUInt32 uNewChannelMask = uChannelMask & ~0x8u;
        AkUInt32 uNumLFEChannel = (uChannelMask - uNewChannelMask) >> 3;
        uNumChannels -= uNumLFEChannel;
        uChannelMask = uNewChannelMask;
    }
    // The front center speaker is bit 2 (AK_SPEAKER_FRONT_CENTER); same branch-free form (the flanger's Init drops it).
    void RemoveCenter() {
        AkUInt32 uNewChannelMask = uChannelMask & ~0x4u;
        AkUInt32 uNumCenterChannel = (uChannelMask - uNewChannelMask) >> 2;
        uNumChannels -= uNumCenterChannel;
        uChannelMask = uNewChannelMask;
    }

    bool operator==(const AkChannelConfig& in_other) const {
        return uNumChannels == in_other.uNumChannels && eConfigType == in_other.eConfigType &&
               uChannelMask == in_other.uChannelMask;
    }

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

// What GetPluginInfo fills: the type byte at 0, the SDK build at 4, the in-place flag at 8, then flag bytes to 0xE.
struct AkPluginInfo {
    AkPluginType eType;
    AkUInt32 uBuildVersion;
    bool bIsInPlace;
    bool bCanChangeRate;
    bool bReserved;
    bool bCanProcessObjects;     // 0xB: set by the parametric EQ
    bool bIsDeviceEffect;
    bool bCanRunOnObjectConfig;
    bool bUsesGainAttribute;     // 0xE: set by the parametric EQ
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

class TUnk_A58590;  // the plug-in services' shared base (AkPluginServices.h)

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

class IAkGlobalPluginContext;

// Context a plug-in instance gets in Init. Slot +0x10 (after the destructors) hands out the global plug-in context:
// the flanger, guitar distortion and harmonizer Init call it on their effect context and call the global context's
// service entry (+0xD0) on the result. SDK name GlobalContext (inferred from that role).
class IAkPluginContextBase {
protected:
    virtual ~IAkPluginContextBase() {}

public:
    virtual IAkGlobalPluginContext* GlobalContext() const = 0;
};

// Context of an effect plug-in instance (the second Init argument).
class IAkEffectPluginContext : public IAkPluginContextBase {
protected:
    virtual ~IAkEffectPluginContext() {}
};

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

// Global plug-in context. Three implementations share every slot but the deleting destructor (tables
// lbl_7100E57D28, lbl_7100E57E70, lbl_7100E57FB8 in unit_71009CF7B0); the slots are named after table E57D28's
// entries. fn_71009CF6E0 returns the stream manager (inferred SDK GetStreamMgr); fn_71009D0EA0 hands out the plug-in
// service with the given id (AkPluginServices.h lists the ids and their getters).
class IAkGlobalPluginContext {
protected:
    virtual ~IAkGlobalPluginContext() {}

public:
    virtual void fn_71009CF6E0() = 0;
    virtual void fn_71009CF710() = 0;
    virtual void fn_71009CF730() = 0;
    virtual void fn_71009CF720() = 0;
    virtual void fn_71009CF740() = 0;
    virtual void fn_71009CF750() = 0;
    virtual void fn_71009CF770() = 0;
    virtual void fn_71009CF7B0() = 0;
    virtual void fn_71009CF820() = 0;
    virtual void fn_71009CF970() = 0;
    virtual void fn_71009CF980() = 0;
    virtual void fn_71009CFBA0() = 0;
    virtual void fn_71009D0A10() = 0;
    virtual void fn_71009D0A20() = 0;
    virtual void fn_71009D0CD0() = 0;
    virtual void fn_71009D0CE0() = 0;
    virtual void fn_71009CF6F0() = 0;
    virtual void fn_71009CF700() = 0;
    virtual void fn_71009CFCD0() = 0;
    virtual void fn_71009CFD20() = 0;
    virtual void fn_71009CFDE0() = 0;
    virtual void fn_71009D0380() = 0;
    virtual void fn_71009D0700() = 0;
    virtual void fn_71009D0E90() = 0;
    virtual TUnk_A58590* fn_71009D0EA0(AkUInt32 in_uServiceID) = 0;
};

}  // namespace AK

typedef AK::IAkPlugin* (*AkCreatePluginCallback)(AK::IAkPluginMemAlloc* in_pAllocator);
typedef AK::IAkPluginParam* (*AkCreateParamCallback)(AK::IAkPluginMemAlloc* in_pAllocator);
// Where the sound engine calls a global callback (bits of the mask a plug-in registers for).
enum AkGlobalCallbackLocation {
    AkGlobalCallbackLocation_Register = 1 << 0,  // the meter's callback (fn_710096EBB0) registers on 1
    AkGlobalCallbackLocation_Term = 1 << 7,      // and unregisters on 0x80
};
typedef void (*AkGlobalCallbackFunc)(AK::IAkGlobalPluginContext* in_pContext, AkGlobalCallbackLocation in_eLocation,
                                     void* in_pCookie);
typedef AkUInt32 AkDeviceID;
struct AkDeviceDescription;
typedef AKRESULT (*AkGetDeviceListCallback)(AkUInt32& io_maxNumDevices, AkDeviceDescription* out_deviceDescriptions);

class IAkSoftwareCodec;
class IAkFileCodec;
class IAkGrainCodec;
// A codec's factories: a source decoder over a context (stream or bank source), then context-free file and grain
// codec objects (the codecs' third and fourth entries allocate an object and take no argument).
typedef IAkSoftwareCodec* (*AkCreateFileSourceCallback)(void* in_pCtx);
typedef IAkSoftwareCodec* (*AkCreateBankSourceCallback)(void* in_pCtx);
typedef IAkFileCodec* (*AkCreateFileCodecCallback)();
typedef IAkGrainCodec* (*AkCreateGrainCodecCallback)();

// A codec's four entry points, copied whole into its registration (+0x50, four pointers).
struct AkCodecDescriptor {
    AkCreateFileSourceCallback pFileSrcCreateFunc;
    AkCreateBankSourceCallback pBankSrcCreateFunc;
    AkCreateFileCodecCallback pFileCodecCreateFunc;
    AkCreateGrainCodecCallback pGrainCodecCreateFunc;
};

namespace AK {

// A statically linked plug-in's registration (0x70 bytes): each plug-in's file defines one as a global whose
// constructor pushes it on the list g_pAKPluginList (lbl_71011CAD10) that the sound engine walks when it registers
// its plug-ins. Layout from the _GLOBAL__sub_I functions of the effects, the silence source and the codecs: next at 0,
// type byte at 8, company 0xC, id 0x10, create functions 0x18/0x20, the codec's legacy file/bank factories 0x28/0x30,
// register callback and cookie 0x38/0x40 (the meter's), device list 0x48, codec descriptor 0x50.
class PluginRegistration {
public:
    PluginRegistration(AkPluginType in_eType, AkUInt32 in_ulCompanyID, AkUInt32 in_ulPluginID,
                       AkCreatePluginCallback in_pCreateFunc, AkCreateParamCallback in_pCreateParamFunc,
                       AkGlobalCallbackFunc in_pRegisterCallback = NULL, void* in_pRegisterCallbackCookie = NULL);
    PluginRegistration(AkUInt32 in_ulCompanyID, AkUInt32 in_ulPluginID, const AkCodecDescriptor& in_rCodecDescriptor);

    PluginRegistration* pNext;
    AkPluginType m_eType;
    AkUInt32 m_ulCompanyID;
    AkUInt32 m_ulPluginID;
    AkCreatePluginCallback m_pCreateFunc;
    AkCreateParamCallback m_pCreateParamFunc;
    AkCreateFileSourceCallback m_pFileCreateFunc;
    AkCreateBankSourceCallback m_pBankCreateFunc;
    AkGlobalCallbackFunc m_pRegisterCallback;
    void* m_pRegisterCallbackCookie;
    AkGetDeviceListCallback m_pGetDeviceListFunc;
    AkCodecDescriptor m_CodecDescriptor;
};

}  // namespace AK

// Head of the registration list (lbl_71011CAD10, defined with the sound engine's plug-in manager).
extern AK::PluginRegistration* g_pAKPluginList;

namespace AK {

inline PluginRegistration::PluginRegistration(AkPluginType in_eType, AkUInt32 in_ulCompanyID, AkUInt32 in_ulPluginID,
                                              AkCreatePluginCallback in_pCreateFunc,
                                              AkCreateParamCallback in_pCreateParamFunc,
                                              AkGlobalCallbackFunc in_pRegisterCallback,
                                              void* in_pRegisterCallbackCookie)
    : pNext(g_pAKPluginList),
      m_eType(in_eType),
      m_ulCompanyID(in_ulCompanyID),
      m_ulPluginID(in_ulPluginID),
      m_pCreateFunc(in_pCreateFunc),
      m_pCreateParamFunc(in_pCreateParamFunc),
      m_pFileCreateFunc(NULL),
      m_pBankCreateFunc(NULL),
      m_pRegisterCallback(in_pRegisterCallback),
      m_pRegisterCallbackCookie(in_pRegisterCallbackCookie),
      m_pGetDeviceListFunc(NULL),
      m_CodecDescriptor() {
    g_pAKPluginList = this;
}

inline PluginRegistration::PluginRegistration(AkUInt32 in_ulCompanyID, AkUInt32 in_ulPluginID,
                                              const AkCodecDescriptor& in_rCodecDescriptor)
    : pNext(g_pAKPluginList),
      m_eType(AkPluginTypeCodec),
      m_ulCompanyID(in_ulCompanyID),
      m_ulPluginID(in_ulPluginID),
      m_pCreateFunc(NULL),
      m_pCreateParamFunc(NULL),
      m_pFileCreateFunc(in_rCodecDescriptor.pFileSrcCreateFunc),
      m_pBankCreateFunc(in_rCodecDescriptor.pBankSrcCreateFunc),
      m_pRegisterCallback(NULL),
      m_pRegisterCallbackCookie(NULL),
      m_pGetDeviceListFunc(NULL),
      m_CodecDescriptor(in_rCodecDescriptor) {
    g_pAKPluginList = this;
}

}  // namespace AK

// AK_IMPLEMENT_PLUGIN_FACTORY(name, type, company, id): the plug-in's registration object nameRegistration, built
// from Createname and CreatenameParams.
#define AK_IMPLEMENT_PLUGIN_FACTORY(_pluginName_, _plugintype_, _companyid_, _pluginid_)                              \
    AK::IAkPlugin* Create##_pluginName_(AK::IAkPluginMemAlloc* in_pAllocator);                                       \
    AK::IAkPluginParam* Create##_pluginName_##Params(AK::IAkPluginMemAlloc* in_pAllocator);                          \
    AK::PluginRegistration _pluginName_##Registration(_plugintype_, _companyid_, _pluginid_, Create##_pluginName_,   \
                                                      Create##_pluginName_##Params);

// The company id every registration here carries (AkTypes.h).
#define AKCOMPANYID_AUDIOKINETIC 0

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
