#ifndef AK_SOUNDENGINE_COMMON_IBYTES_H
#define AK_SOUNDENGINE_COMMON_IBYTES_H

#include "AK/SoundEngine/Common/IAkPlugin.h"

// Wwise (Audiokinetic) byte stream interfaces: the public SDK declarations, checked against the binary. The tables of
// unit_7100A02D00's byte readers (lbl_7100E5A1F0, lbl_7100E5A270) hold ReadBytes then the two destructors; its byte
// writers (lbl_7100E5A218, lbl_7100E5A298) hold WriteBytes, Count, Bytes, SetCount, Reserve (bool), Clear, Detach, then
// the two destructors: the interfaces declare no destructor, the classes do.
namespace AK {

class IReadBytes {
public:
    virtual bool ReadBytes(void* in_pData, AkInt32 in_cBytes, AkInt32& out_cRead) = 0;

    // Reads one T (the SDK's IReadBytes::Read; the count read is not looked at, TUnk_E5CE68::fn_7100A61190).
    template <class T>
    bool Read(T& out_data) {
        AkInt32 cRead;
        return ReadBytes(&out_data, sizeof(T), cRead);
    }
};

class IWriteBytes {
public:
    virtual bool WriteBytes(const void* in_pData, AkInt32 in_cBytes, AkInt32& out_cWritten) = 0;

    // Writes one T (the SDK's IWriteBytes::Write; the count written is not looked at, TUnk_E5CE68::fn_7100A61100).
    template <class T>
    bool Write(const T& in_data) {
        AkInt32 cWritten;
        return WriteBytes(&in_data, sizeof(T), cWritten);
    }
};

class IWriteBuffer : public IWriteBytes {
public:
    virtual AkInt32 Count() const = 0;
    virtual AkUInt8* Bytes() const = 0;
    virtual void SetCount(AkInt32 in_cBytes) = 0;
    virtual bool Reserve(AkInt32 in_cBytes) = 0;
    virtual void Clear() = 0;
    virtual AkUInt8* Detach() = 0;
};

}  // namespace AK

#endif
