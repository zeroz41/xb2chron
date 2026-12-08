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
    AK_Success = 1,
    AK_InvalidParameter = 31,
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
