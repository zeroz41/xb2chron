#ifndef AK_SOUNDENGINE_COMMON_IAKPLUGIN_H
#define AK_SOUNDENGINE_COMMON_IAKPLUGIN_H

#include <stddef.h>
#include <string.h>  // memset (AkAudioBuffer::ZeroPadToMaxFrames)

// Wwise (Audiokinetic) plug-in interfaces. The game carries no symbols or RTTI for Wwise; these are the public SDK
// declarations, checked against the binary: the plug-in parameter vtables of AkSinkPluginParams.cpp
// (lbl_7100E5D5B0/D5F8/D640) hold, after the two destructor slots, SetParam (id, value, size), Clone (allocator),
// Init (allocator, block, size), Term (allocator) and SetParamsBlock (block, size) in that order, and their factories
// and Clone call allocator slot 2 as Malloc(size, file, line) (the "D:/wwise/SDK/source/..." __FILE__ string and
// __LINE__ of AK_PLUGIN_NEW), Term calls slot 3 as Free(object) (AK_PLUGIN_DELETE).

typedef signed char AkInt8;  // a stream priority (AkPriority)
typedef unsigned char AkUInt8;
typedef short AkInt16;
typedef unsigned short AkUInt16;
typedef unsigned int AkUInt32;
typedef int AkInt32;
typedef unsigned long AkUInt64;
typedef long AkInt64;
typedef float AkReal32;
// Signed in the SDK: AkParametricEQFXParams::SetParam divides the id by 5 as a signed 16-bit value (sxth).
typedef AkInt16 AkPluginParamID;

enum AKRESULT {
    AK_NotImplemented = 0,
    AK_Success = 1,
    AK_Fail = 2,
    AK_PartialSuccess = 3,  // TUnk_A6F9E0::fn_7100A6FC70: the description matched, its owned data was dropped
    AK_NotCompatible = 4,  // an effect context's output id (TUnk_E5EC78::fn_7100AA06E0); the monitor stub fn_71009D4340
    // TUnk_E58FB0::fn_71009F7340 (a node's child check; the SDK's CAkParentNode::CanAddChild results, inferred).
    AK_AlreadyConnected = 5,
    AK_InvalidFile = 7,     // TUnk_A6F9E0::fn_7100A6FC70: a different description is already set
    AK_MaxReached = 9,  // a node with 0xFFFF children (TUnk_E5B198::fn_71009F7340)
    AK_InvalidID = 14,  // a name with no id (fn_71009D26E0)
    AK_IDNotFound = 15,  // an unloaded package id (TUnk_E4DC40::fn_710072DCE0, "Invalid package id")
    AK_NoMoreData = 17,
    AK_ChildAlreadyHasAParent = 21,   // TUnk_E58FB0::fn_71009F7340
    AK_InvalidStateGroup = 20,  // the state manager's calls on a group it does not know (unit_7100A89490)
    AK_InvalidLanguage = 22,
    AK_CannotAddItseflAsAChild = 23,  // TUnk_E58FB0::fn_71009F7340 (the SDK's spelling)
    AK_InvalidParameter = 31,
    // The low-level IO sample code's results (unit_7100195770): a missing folder when creating a file, a failed
    // allocation, a missing file, any other file system failure, a full path longer than AK_MAX_PATH. The values are
    // the code's; the names are the SDK's as inferred from those uses.
    AK_PathNotFound = 36,
    // The path manager's results (unit_7100A54B80, inferred CAkPathManager; the SDK's names by their values).
    AK_PathNotRunning = 38,
    AK_PathNotPaused = 39,
    AK_PathNodeNotInList = 41,
    AK_DataNeeded = 43,  // a cleared pipeline buffer's state (TUnk_A04380::Clear)
    AK_DataReady = 45,
    AK_NoDataReady = 46,  // a position advanced by no frames (TUnk_A86010::fn_7100A86090)
    AK_InsufficientMemory = 52,
    AK_Cancelled = 53,       // a stream transfer cancelled (the automatic streams' TUnk_E61558::fn_7100B68530)
    AK_UnknownBankID = 54,  // the bank manager's unload of a bank that is not in its list (fn_71009EC750)
    AK_BankReadError = 56,  // a source description with an unknown plugin or stream type (TUnk_9F3320::fn_71009F3A70)
    AK_FormatNotReady = 63,  // a stream started before its file is open (TUnk_E61558::fn_7100B68600)
    AK_PlayingIDNotFound = 94,  // no source of the playing id reports a position (TUnk_1CA660::fn_7100A5A980; the SDK's name, inferred)
    AK_InvalidFloatValue = 95,  // an infinite or NaN volume (fn_71009D28D0)
    AK_FileNotFound = 66,
    AK_BankAlreadyLoaded = 69,  // a bank load finding its slot taken (fn_71009EFBA0 keeps the slot then; the SDK's name, inferred)
    AK_RenderedFX = 71,  // an FX slot marked rendered (TUnk_A0B2C0::fn_7100A0BF40; the SDK's name for 71, inferred)
    // The node slot 37 answer the voice count passes up (TUnk_E59980::fn_7100A4ACF0 keeps an earlier failure over it);
    // the SDK's name for 80 (inferred).
    AK_MustBeVirtualized = 80,
    AK_InvalidBankType = 100,  // a bank call's type other than 0, 30 or 31 (fn_71009D3780, fn_71009D3920)
    AK_NotInitialized = 102,  // the sound engine's calls before it runs (fn_71009CFCD0, fn_71009D2000)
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

    // Channels, or an objects configuration (type 3) (fn_7100AD0370; the SDK's AkChannelConfig::IsValid, inferred).
    bool IsValid() const { return uNumChannels != 0 || eConfigType == 3; }
    // An objects configuration: no channels, type 3, no mask (the SDK's AkChannelConfig::SetObject, inferred).
    void SetObject() {
        uNumChannels = 0;
        eConfigType = 3;
        uChannelMask = 0;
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
// The maximum is protected as in the SDK: that makes the class non-POD for layout, so a derived class's first field
// sits in its tail padding at 0x14 (the pipeline buffer TUnk_A04380 writes there).
class AkAudioBuffer {
public:
    void* GetInterleavedData() { return pData; }
    AkUInt16 MaxFrames() const { return uMaxFrames; }
    AkUInt32 NumChannels() const { return channelConfig.uNumChannels; }
    // Channel in_uIndex of deinterleaved data (in_uIndex * MaxFrames samples in).
    AkReal32* GetChannel(AkUInt32 in_uIndex) {
        return reinterpret_cast<AkReal32*>(static_cast<AkUInt8*>(pData) + in_uIndex * sizeof(AkReal32) * MaxFrames());
    }
    // No data, no frames, AK_DataNeeded (the platform sink's constructor and Term: fn_7100AD08E0, fn_7100AD12C0;
    // inferred the SDK's Clear).
    void Clear() {
        pData = NULL;
        uValidFrames = 0;
        uMaxFrames = 0;
        eState = AK_DataNeeded;
    }
    // Hands the data to the buffer (the platform sink's stream opening fn_7100AD1040; inferred the SDK's
    // AttachInterleavedData).
    void AttachInterleavedData(void* in_pData, AkUInt16 in_uMaxFrames, AkUInt16 in_uValidFrames,
                               AkChannelConfig in_channelConfig) {
        pData = in_pData;
        uMaxFrames = in_uMaxFrames;
        uValidFrames = in_uValidFrames;
        channelConfig = in_channelConfig;
    }
    // Takes the data back: no frames, no channels, no data (the platform sink's Term; inferred the SDK's
    // DetachInterleavedData).
    void* DetachInterleavedData() {
        uMaxFrames = 0;
        uValidFrames = 0;
        channelConfig = AkChannelConfig();
        void* pDataOld = pData;
        pData = NULL;
        return pDataOld;
    }
    // Silence from the valid frames to the maximum in every channel, then all frames valid (the platform sink, before
    // it writes a buffer out; inferred the SDK's ZeroPadToMaxFrames).
    void ZeroPadToMaxFrames() {
        const AkUInt32 uNumChannels = NumChannels();
        const AkUInt32 uValid = uValidFrames;
        if (uValid < MaxFrames()) {
            const AkUInt32 uNumZeroFrames = MaxFrames() - uValid;
            for (AkUInt32 i = 0; i < uNumChannels; ++i) {
                memset(GetChannel(i) + uValid, 0, uNumZeroFrames * sizeof(AkReal32));
            }
            uValidFrames = MaxFrames();
        }
    }

    void* pData;
    AkChannelConfig channelConfig;
    AKRESULT eState;

protected:
    AkUInt16 uMaxFrames;

public:
    AkUInt16 uValidFrames;
};

class TUnk_A58590;  // the plug-in services' shared base (AkPluginServices.h)
struct TUnk_1CB120;  // the platform init settings (lbl_71011CB120, 0xF8 bytes; inferred AkPlatformInitSettings)
struct TUnk_E5E928Params;  // an index-12 object's parameters (unit_7100A96280.h; inferred AkAcousticTexture)
class TUnk_A03900;  // a capture file (unit_7100A03900.h)
struct TUnk_1CA690;  // the init settings (lbl_71011CA690, 0xB0 bytes; inferred AkInitSettings)
struct TUnk_D9B00Out;  // an emitter-listener pair (unit_71009D4A80.h; inferred AkEmitterListenerPair)

// The engine's audio settings as the global context's slot fn_71009CFCD0 fills them (inferred SDK AkAudioSettings:
// frames per buffer, then the sample rate). The name is not the original's.
struct TUnk_9CFCD0 {
    AkUInt32 uNumSamplesPerFrame;
    AkUInt32 uNumSamplesPerSecond;
};

namespace AK {

class IAkPluginMemAlloc {
protected:
    virtual ~IAkPluginMemAlloc() {}

public:
    virtual void* Malloc(size_t in_uSize, const char* in_pszFile, AkUInt32 in_uLine) = 0;
    virtual void Free(void* in_pMemAddress) = 0;
    // The SDK's three later entries (checked against unit_7100A02D00's pool allocator, table lbl_7100E5A5D8: slots 4-6
    // pass a caller's alignment, resize, and resize with a caller's alignment).
    virtual void* Malign(size_t in_uSize, size_t in_uAlignment, const char* in_pszFile, AkUInt32 in_uLine) = 0;
    virtual void* Realloc(void* in_pMemAddress, size_t in_uSize, const char* in_pszFile, AkUInt32 in_uLine) = 0;
    virtual void* ReallocAligned(void* in_pMemAddress, size_t in_uSize, size_t in_uAlignment, const char* in_pszFile,
                                 AkUInt32 in_uLine) = 0;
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
class IAkStreamMgr;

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

// Out-of-place effect: Execute (input buffer, input offset, output buffer) and TimeSkip after Init (the voice
// pipeline's out-of-place effect node TUnk_E5FC78 calls slot 9 with a frame count it reads back).
class IAkOutOfPlaceEffectPlugin : public IAkEffectPlugin {
public:
    virtual void Execute(AkAudioBuffer* in_pBuffer, AkUInt32 in_uInOffset, AkAudioBuffer* out_pBuffer) = 0;
    virtual AKRESULT TimeSkip(AkUInt32& io_uFrames) = 0;
};



}  // namespace AK

class TUnk_E60148;
class TUnk_E601B8;
class IAkGrainCodec;
class TUnk_E602B8;  // unit_7100ACD620.h: the platform output object
class TUnk_A6C1C0;
struct TUnk_E5BE80Event;
// What the source plug-in node's +0x28 slot 12 clears and the mixing node's mixer-context slot 14 copies from the
// device's +0x80 (14 bytes of data, 4-aligned: both copies move 14 bytes, a channel config first). The sinks keep one
// (TUnk_E5D528::m_record, copied from AkSinkParamsStereo::m_settings). Lead: the SDK's Ak3DAudioSinkCapabilities
// {channelConfig, uMaxSystemAudioObjects, uAvailableSystemAudioObjects, bPassthrough, bMultiChannelObjects}. The names
// are not the original's.
struct TUnk_ACE5D0Out {
    // The sink's constructor zeroes the 14 bytes field by field (fn_7100A6D680).
    TUnk_ACE5D0Out() : m_uValue4(0), m_uValue8(0), m_bFlagC(false), m_bFlagD(false) {}
    // AkSinkParamsStereo's constructor assigns one made from its stereo configuration (fn_7100A6DE50).
    explicit TUnk_ACE5D0Out(AkChannelConfig in_channelConfig)
        : m_channelConfig(in_channelConfig), m_uValue4(0), m_uValue8(0), m_bFlagC(false), m_bFlagD(false) {}

    AkChannelConfig m_channelConfig;
    AkUInt32 m_uValue4;
    AkUInt32 m_uValue8;
    bool m_bFlagC;
    bool m_bFlagD;
};

namespace AK {

// Context of a source plug-in instance: the source plug-in node (unit_7100ACD620) passes its +0x28 base as Init's
// second argument (fn_7100ACD8C0). Its first slot is GlobalContext; the others are named after that node's
// overriders (lead, not applied: slots 1..12 are the SDK's IAkPluginContextBase slots that follow GlobalContext).
class IAkSourcePluginContext : public IAkPluginContextBase {
protected:
    virtual ~IAkSourcePluginContext() {}

public:
    virtual TUnk_E60148* fn_7100ACE9E0() = 0;  // 1: the node's game-object information
    virtual AkUInt32 fn_7100ACE9C0() = 0;      // 2
    virtual void fn_7100ACE300(AkUInt32 in_uIndex, AkUInt8*& out_rpData, AkUInt32& out_rDataSize) = 0;  // 3
    virtual void fn_7100ACE470(void*& out_rpData, AkUInt32& out_rDataSize) = 0;                       // 4
    virtual AKRESULT fn_7100ACE530(void* in_pData, AkUInt32 in_uDataSize) = 0;                        // 5
    virtual bool fn_7100ACE550() = 0;                                                                   // 6
    virtual AKRESULT fn_7100ACE570(const char* in_pszMessage, AkUInt32 in_eLevel) = 0;                  // 7
    virtual AkReal32 fn_7100ACE590() = 0;                                                               // 8
    virtual AKRESULT fn_7100ACE5B0(AkUInt32& out_uValue) = 0;                                          // 9
    virtual TUnk_A6C1C0* fn_7100ACE670() = 0;                                                           // 10
    virtual AkUInt32 fn_7100ACE110() = 0;                                                               // 11
    virtual AKRESULT fn_7100ACE5D0(AkUInt32& out_uValue, TUnk_ACE5D0Out& out_rRecord) = 0;             // 12
    virtual AkUInt16 fn_7100ACE970() = 0;                                                               // 13
    virtual TUnk_E601B8* fn_7100ACE9D0() = 0;  // 14: the node's voice information
    virtual TUnk_E5BE80Event fn_7100ACE980() = 0;                                                       // 15
    virtual void* fn_7100ACE610() = 0;                                                                  // 16
    virtual void* fn_7100ACDF20() = 0;                                                                  // 17
    // 18, 19: a grain codec of codec 0x40001 and its deletion (the node's overriders call fn_7100A0D840 /
    // fn_7100A0D8B0)
    virtual IAkGrainCodec* fn_7100ACDFE0() = 0;
    virtual void fn_7100ACE000(IAkGrainCodec* in_pCodec) = 0;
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
class TUnk_E5BE80;  // the voice (unit_7100979E10.h)
// A codec's factories: a source decoder over a context (stream or bank source), then context-free file and grain
// codec objects (the codecs' third and fourth entries allocate an object and take no argument). The SDK passes the
// context as void* (its factories cast it to the voice, CAkPBI, inferred); typed as the voice here, which every
// factory builds its source over.
typedef IAkSoftwareCodec* (*AkCreateFileSourceCallback)(TUnk_E5BE80* in_pCtx);
typedef IAkSoftwareCodec* (*AkCreateBankSourceCallback)(TUnk_E5BE80* in_pCtx);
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

namespace AK {

// Global plug-in context. Three implementations share every slot but the deleting destructor (tables
// lbl_7100E57D28, lbl_7100E57E70, lbl_7100E57FB8 in unit_71009CF7B0); the slots are named after table E57D28's
// entries. fn_71009CF6E0 returns the stream manager (inferred SDK GetStreamMgr); fn_71009D0EA0 hands out the plug-in
// service with the given id (AkPluginServices.h lists the ids and their getters). Unit_71009CF7B0's TUnk_E57D28 implements
// every slot; each comment is the inferred SDK role (Wwise 2024.1) from what the implementation reads; argument lists of
// slots not written yet come from their register use.
class IAkGlobalPluginContext {
protected:
    virtual ~IAkGlobalPluginContext() {}

public:
    virtual IAkStreamMgr* fn_71009CF6E0() const = 0;  // GetStreamMgr
    virtual AkUInt16 fn_71009CF710() const = 0;       // GetMaxBufferLength
    virtual bool fn_71009CF730() const = 0;           // IsRenderingOffline
    virtual AkUInt32 fn_71009CF720() const = 0;       // GetSampleRate
    virtual AKRESULT fn_71009CF740(const char* in_pszError, AkUInt32 in_eErrorLevel) = 0;  // PostMonitorMessage
    virtual AKRESULT fn_71009CF750(AkPluginType in_eType, AkUInt32 in_ulCompanyID, AkUInt32 in_ulPluginID,
                                   AkCreatePluginCallback in_pCreateFunc,
                                   AkCreateParamCallback in_pCreateParamFunc) = 0;  // RegisterPlugin
    virtual AKRESULT fn_71009CF770(AkUInt32 in_ulCompanyID, AkUInt32 in_ulPluginID,
                                   AkCreateFileSourceCallback in_pFileCreateFunc,
                                   AkCreateBankSourceCallback in_pBankCreateFunc) = 0;  // RegisterCodec
    virtual AKRESULT fn_71009CF7B0(AkPluginType in_eType, AkUInt32 in_ulCompanyID, AkUInt32 in_ulPluginID,
                                   AkGlobalCallbackFunc in_pCallback, AkUInt32 in_eLocation,
                                   void* in_pCookie) = 0;  // RegisterGlobalCallback
    virtual AKRESULT fn_71009CF820(AkGlobalCallbackFunc in_pCallback,
                                   AkUInt32 in_eLocation) = 0;  // UnregisterGlobalCallback
    virtual IAkPluginMemAlloc* fn_71009CF970() = 0;             // GetAllocator
    virtual AKRESULT fn_71009CF980(AkUInt32 in_rtpcID, AkReal32 in_value, AkUInt64 in_gameObjectID,
                                   AkInt32 in_uValueChangeDuration, AkInt32 in_eFadeCurve,
                                   bool in_bBypassInternalValueInterpolation) = 0;  // SetRTPCValue
    virtual AKRESULT fn_71009CFBA0(AkUInt32 in_busID, AkUInt64 in_busObjectID, AkPluginType in_eType,
                                   AkUInt32 in_uCompanyID, AkUInt32 in_uPluginID, const void* in_pData,
                                   AkUInt32 in_uSizeInBytes) = 0;  // SendPluginCustomGameData
    virtual void fn_71009D0A10(AkReal32 in_fAzimuth, AkReal32 in_fElevation, AkChannelConfig in_cfgAmbisonics,
                               AkReal32* out_pVolumes) = 0;  // ComputeAmbisonicsEncoding (sin/cos of both angles in the callee)
    virtual AKRESULT fn_71009D0A20(void* in_pArg1, AkUInt64 in_uArg2, AkUInt64 in_uArg3, void* in_pArg4) = 0;
    virtual const TUnk_E5E928Params* fn_71009D0CD0(AkUInt32 in_id) = 0;  // GetAcousticTexture (inferred)
    // The pair's azimuth and elevation in its listener's frame (inferred ComputeSphericalCoordinates).
    virtual AKRESULT fn_71009D0CE0(const TUnk_D9B00Out& in_pair, AkReal32& out_fAzimuth, AkReal32& out_fElevation) = 0;
    virtual const TUnk_1CB120* fn_71009CF6F0() const = 0;  // GetPlatformInitSettings
    virtual const TUnk_1CA690* fn_71009CF700() const = 0;  // GetInitSettings
    virtual AKRESULT fn_71009CFCD0(TUnk_9CFCD0& out_audioSettings) const = 0;  // GetAudioSettings
    virtual AkUInt32 fn_71009CFD20(const char* in_pszString) const = 0;     // GetIDFromString
    virtual AkUInt32 fn_71009CFDE0(AkUInt32 in_eventID, AkUInt64 in_gameObjectID, AkUInt32 in_uFlags,
                                   void* in_pCallback, void* in_pCookie) = 0;  // PostEventSync
    virtual AkUInt32 fn_71009D0380(AkUInt32 in_eventID, AkUInt64 in_gameObjectID, void* in_pPosts,
                                   AkUInt16 in_uNumPosts, bool in_bAbsoluteOffsets, AkUInt32 in_uFlags,
                                   void* in_pCallback, void* in_pCookie) = 0;  // PostMIDIOnEventSync
    virtual AKRESULT fn_71009D0700(AkUInt32 in_eventID, AkUInt64 in_gameObjectID,
                                   AkUInt32 in_playingID) = 0;  // StopMIDIOnEventSync
    // The platform output object g_pPlatformContext (lbl_71011CBFA0; inferred GetPlatformContext: the lower engine
    // makes it, fn_7100AD0370).
    virtual ::TUnk_E602B8* fn_71009D0E90() = 0;
    virtual TUnk_A58590* fn_71009D0EA0(AkUInt32 in_uServiceID) = 0;  // GetPluginService
    virtual AkUInt32 fn_71009D0F20() const = 0;                            // GetBufferTick
    virtual AkUInt32 fn_71009D0900() = 0;  // the next number of the engine's random generator
    // Appends in_uSize bytes of in_pData to the capture file (TUnk_A03900::fn_7100A03DB0; inferred PassSampleData).
    virtual AKRESULT fn_71009D0930(void* in_pData, AkUInt32 in_uSize, TUnk_A03900* in_pCaptureFile) = 0;
    // a capture file writer from the default writer factory
    virtual TUnk_A03900* fn_71009D0940(const char* in_pszFileName, AkUInt32 in_uSampleRate, AkUInt32 in_uArg3,
                                AkUInt32 in_uFormat, AkChannelConfig in_channelConfig) = 0;
    // Closes the capture file (TUnk_A03900::fn_7100A039A0) and clears the pointer.
    virtual void fn_71009D09B0(TUnk_A03900*& io_pCaptureFile) = 0;
    virtual AkUInt32 fn_71009D09E0() const = 0;
    virtual AkUInt32 fn_71009D09F0() const = 0;  // the sample rate again
    virtual AkUInt32 fn_71009D0A00() const = 0;  // the frames per buffer
    virtual void fn_71009D0D50(AkChannelConfig in_inputConfig, AkChannelConfig in_outputConfig, AkReal32 in_fCenterPerc,
                               AkReal32* out_pVolumes) = 0;  // ComputeSpeakerVolumesDirect
    // A game parameter's value for a game object (inferred SetRTPCValue: the same arguments as fn_71009CF980, applied
    // at once through the switch manager instead of queued).
    virtual AKRESULT fn_71009D0DC0(AkUInt32 in_rtpcID, AkReal32 in_value, AkUInt64 in_gameObjectID,
                                   AkInt32 in_uValueChangeDuration, AkInt32 in_eFadeCurve,
                                   bool in_bBypassInternalValueInterpolation) = 0;
    virtual void* fn_71009D0F40() = 0;
    virtual void fn_71009D0F50() = 0;
};

}  // namespace AK

namespace AK {

// Context of a sink plug-in instance (the second argument of the sink's Init: the output device's context TUnk_E5BCB0,
// unit_7100A3BD60.h, with the same slots 2..4). Slots named after that context's overriders.
class IAkSinkPluginContext : public IAkPluginContextBase {
protected:
    virtual ~IAkSinkPluginContext() {}

public:
    virtual TUnk_E60148* fn_7100A40550() = 0;  // 3: null for the device (lead: GetGameObjectInfo)
    // 4: the output id and the device plug-in's class id (the plug-in id in its high 16 bits; lead: GetOutputID)
    virtual AKRESULT fn_7100A40560(AkUInt32& out_uOutputID, AkUInt32& out_uDevicePlugin) = 0;
};

// Sink plug-in (inferred the SDK's IAkSinkPlugin; slots read from the default sink's table lbl_7100E5D528,
// AkSinkBase.h): 7 Init (allocator, context, parameters, format), 8 IsDataNeeded (the default sink answers one frame),
// 9 Consume (its further arguments not recovered), 10 IsStarved (the default sink answers false), 11 ResetStarved;
// slots 12..14 are named after the default sink's bodies. The output devices keep one (TUnk_A3FA40::m_pSink); the
// "CAkLEngine::SoftwarePerformEpilogue" job asks it IsStarved and resets it.
class IAkSinkPlugin : public IAkPlugin {
public:
    virtual AKRESULT Init(IAkPluginMemAlloc* in_pAllocator, IAkSinkPluginContext* in_pSinkPluginContext,
                          IAkPluginParam* in_pParams, AkAudioFormat& io_rFormat) = 0;
    virtual AKRESULT IsDataNeeded(AkUInt32& out_uNumFramesNeeded) = 0;
    virtual void Consume(AkAudioBuffer* in_pInputBuffer) = 0;
    virtual bool IsStarved() = 0;
    virtual void ResetStarved() = 0;
    // 12: 1 unless overridden (role unproven): an inline default here, both sinks' tables (E5D528, E602F0) hold its one
    // copy fn_7100A6D820.
    virtual AkUInt32 fn_7100A6D820() { return 1; }
    // 13: the default sink copies its 14-byte record (+0x8) out; TUnk_A3FA40::fn_7100A3D320 has its sink fill the
    // device's m_record (role unproven)
    virtual void fn_7100A6D7D0(TUnk_ACE5D0Out& out_rRecord) = 0;
    virtual void fn_7100A6D7F0() = 0;  // 14: nothing in the default sink (role unproven)
};

}  // namespace AK

#endif
