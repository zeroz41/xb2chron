#ifndef UNIT_7100A03900_H
#define UNIT_7100A03900_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "unit_7100A48490.h"  // AkNodeArray

// Wwise (Audiokinetic) code of unit_7100A03900 with no symbols: only what other units call so far.

// The pipeline buffers' cache (inferred, the SDK's cached buffer lists): one lock-free list per channel count (1..36)
// of freed data blocks that hold one frame (g_uNumSamplesPerFrame samples). A block starts with this 0x20-byte header;
// the buffer's data follows it. TUnk_A04380::fn_7100A04380 pushes a block, fn_7100A041E0 takes one. The names are
// not the original's.
struct TUnk_CachedBuffer {
    TUnk_CachedBuffer* m_pNext;  // +0x0: read and pushed atomically
    volatile AkInt32 m_lInUse;   // +0x8: 1 while a taker holds it; cleared (release) once it is on the list
    AkUInt32 m_uAge;             // +0xC: frames spent on the list; fn_7100A040C0 frees it at 4

private:
    unsigned char pad_10[0x10];
};

// Clears the lists (the engine's init, fn_71009D1200).
void fn_7100A04090();
// Ages every cached block and frees (pool 5) those cached for 4 frames; the EndRender job calls it first.
void fn_7100A040C0();
// Frees every cached block (pool 5) and clears the lists (the engine's term, fn_71009D1AC0).
void fn_7100A04160();

// What a capture file writes through (0x10 bytes: the table, then the file; the default factory's file location,
// lbl_7100E90268, makes one with table lbl_7100E5E9C8 in its fn_7100A98810). The interface TUnk_A03900 calls; its
// implementation is TUnk_E5E9C8 (unit_7100A96F30), which also names the slots. Inferred the SDK's capture writer role;
// the name is not the original's.
class TUnk_A03900Writer {
public:
    // Slot 0: opens in_pszFileName and writes in_uSize bytes of in_pData (the WAVE header); AK_Success when written.
    virtual AKRESULT fn_7100A98590(const char* in_pszFileName, void* in_pData, AkUInt32 in_uSize) = 0;
    // Slot 1: writes in_uSize bytes of in_pData over the start of the file (the final header).
    virtual AKRESULT fn_7100A986A0(void* in_pData, AkUInt32 in_uSize) = 0;
    // Slot 2: appends in_uSize bytes of in_pData; AK_Success when written.
    virtual AKRESULT fn_7100A98790(void* in_pData, AkUInt32 in_uSize) = 0;
    // Slot 3: the same write as slot 2 (not called here).
    virtual AKRESULT fn_7100A98750(void* in_pData, AkUInt32 in_uSize) = 0;
    // Slot 4: closes the file and deletes the writer.
    virtual void fn_7100A987D0() = 0;
};

// The WAVE_FORMAT_EXTENSIBLE file header a capture file starts with (0x44 bytes, built by the factory's
// fn_7100A03710: "RIFF", "WAVE", a 0x28-byte "fmt " chunk, then the "data" chunk's header). The standard
// WAVEFORMATEXTENSIBLE field names.
struct TUnk_A03900Header {
    AkUInt32 uRiffID;            // +0x0: "RIFF"
    AkUInt32 uRiffSize;          // +0x4
    AkUInt32 uWaveID;            // +0x8: "WAVE"
    AkUInt32 uFmtID;             // +0xC: "fmt "
    AkUInt32 uFmtSize;           // +0x10: 0x28
    AkUInt16 wFormatTag;         // +0x14: 0xFFFE (WAVE_FORMAT_EXTENSIBLE)
    AkUInt16 nChannels;          // +0x16
    AkUInt32 nSamplesPerSec;     // +0x18
    AkUInt32 nAvgBytesPerSec;    // +0x1C
    AkUInt16 nBlockAlign;        // +0x20
    AkUInt16 wBitsPerSample;     // +0x22
    AkUInt16 cbSize;             // +0x24: 22
    AkUInt16 wValidBitsPerSample;  // +0x26
    AkUInt32 dwChannelMask;      // +0x28
    AkUInt32 subFormatData1;     // +0x2C: the SubFormat GUID (1 PCM, 3 IEEE float)
    AkUInt16 subFormatData2;     // +0x30
    AkUInt16 subFormatData3;     // +0x32
    AkUInt8 subFormatData4[8];   // +0x34
    AkUInt32 uDataID;            // +0x3C: "data"
    AkUInt32 uDataSize;          // +0x40
};

// One marker of a capture file (0x18 bytes): its number, its sample position and a copy of its label (pool 0). Role
// names, not the original's.
struct TUnk_A03900Marker {
    AkUInt32 m_uID;          // +0x0: 1, 2, ... in the order they were added
    AkUInt32 m_uPosition;    // +0x4: the data written so far, in sample frames
    char* m_pszLabel;        // +0x8
    AkUInt32 m_uLabelSize;   // +0x10
};

// A capture file (0x68 bytes from pool 0, made by TUnk_E5A2F0::fn_7100A03710): the WAVE header, the markers and the
// writer the factory's file location handed out. Inferred the SDK's AkCaptureFile; named after its constructor, the
// name is not the original's.
class TUnk_A03900 {
public:
    explicit TUnk_A03900(TUnk_A03900Writer* in_pWriter);  // fn_7100A03900
    // fn_7100A03920: gives back every marker's label and the markers.
    ~TUnk_A03900();
    // Adds a marker labelled with a copy of in_uSize bytes of in_pszLabel at the data written so far: AK_Fail without
    // a writer, AK_InsufficientMemory when the copy or the marker cannot be made (fn_7100A400A0 calls it).
    AKRESULT fn_7100A03E10(const char* in_pszLabel, AkUInt32 in_uSize);
    // Closes the file: writes the marker chunks (when there are markers) and the final header, closes and deletes
    // the writer, then destroys the file and gives it back to pool 0 (inferred the SDK's StopCapture role). The
    // writer's answer to the header write.
    AKRESULT fn_7100A039A0();
    // Writes the markers' chunks through the writer; their size in bytes (not written).
    AkUInt32 fn_7100A03A60();
    // Appends in_uSize bytes of in_pData (writer slot 2) and counts them on success; AK_Fail without data or writer.
    AKRESULT fn_7100A03DB0(void* in_pData, AkUInt32 in_uSize);

    TUnk_A03900Header m_header;                  // +0x0
    AkNodeArray<TUnk_A03900Marker> m_markers;    // +0x48 (its GrowArray() is fn_7100A03F00)
    AkUInt32 m_uMarkerCount;                     // +0x58: the last marker's number
    AkUInt32 m_uDataSize;                        // +0x5C: the data bytes written
    TUnk_A03900Writer* m_pWriter;                // +0x60
};

// The number of bits set in in_uWord (inferred the SDK's AK::GetNumNonZeroBits).
inline AkUInt32 GetNumNonZeroBits(AkUInt32 in_uWord) {
    in_uWord = in_uWord - ((in_uWord >> 1) & 0x55555555);
    in_uWord = (in_uWord & 0x33333333) + ((in_uWord >> 2) & 0x33333333);
    return (((in_uWord + (in_uWord >> 4)) & 0xF0F0F0F) * 0x1010101) >> 24;
}

#endif
