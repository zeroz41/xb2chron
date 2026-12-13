#ifndef UNIT_7100A02D00_H
#define UNIT_7100A02D00_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "AK/SoundEngine/Common/IBytes.h"
#include "unit_710096A780.h"
#include "unit_7100979E10.h"  // TUnk_A07570

// Wwise (Audiokinetic) code of unit_7100A02D00 with no symbols, no RTTI (several SDK source files). Class names are
// placeholders after their vtables or functions; the SDK roles in the comments are inferred, not the original's names.

// A pipeline buffer (0x30 bytes): an AkAudioBuffer, then the position information a source's constructor sets to
// -1 / 1.0f / -1 / 1 (inferred SDK AkPipelineBuffer with AkBufferPosInformation).
class TUnk_A04380 : public AkAudioBuffer {
public:
    // Gives the data back: to the per-channel-count cache lbl_71011CABB0 when it holds a frame of
    // g_uNumSamplesPerFrame samples for at most 36 channels, else to pool 5; then clears the data and maximum.
    void fn_7100A04380();

    AkUInt32 pad_18[6];
};

// A byte reader over a block that only moves its cursor (vtable lbl_7100E5A1F0, 0x20 bytes; ReadBytes copies nothing).
// Constructed out of line by fn_71009872D0. The name is not the original's.
class TUnk_E5A1F0 : public AK::IReadBytes {
public:
    TUnk_E5A1F0(const void* in_pBytes, AkInt32 in_cBytes);  // fn_7100A03190
    virtual bool ReadBytes(void* in_pData, AkInt32 in_cBytes, AkInt32& out_cRead);  // fn_7100A031F0
    virtual ~TUnk_E5A1F0();  // fn_7100A031B0, D0 fn_7100A031C0
    // The cursor (the bytes read or skipped so far).
    AkInt32 fn_7100A03230() const;

    AkInt32 m_cBytes;      // +0x8
    const AkUInt8* m_pBytes;  // +0x10
    AkInt32 m_cPos;        // +0x18
};

// A byte writer that only counts what it is given (vtable lbl_7100E5A218, 0x10 bytes; inferred the SDK's
// AkWriteBytesCount role). Constructed out of line by fn_7100988EF0. The name is not the original's.
class TUnk_E5A218 : public AK::IWriteBuffer {
public:
    TUnk_E5A218();  // fn_7100A03240
    virtual bool WriteBytes(const void* in_pData, AkInt32 in_cBytes, AkInt32& out_cWritten);  // fn_7100A032A0
    virtual AkInt32 Count() const;           // fn_7100A032D0
    virtual AkUInt8* Bytes() const;          // fn_7100A032F0
    virtual void SetCount(AkInt32 in_cBytes);  // fn_7100A032E0
    virtual bool Reserve(AkInt32 in_cBytes);   // fn_7100A032C0
    virtual void Clear();                    // fn_7100A03310
    virtual AkUInt8* Detach();               // fn_7100A03300
    virtual ~TUnk_E5A218();                  // fn_7100A03260, D0 fn_7100A03270

    AkInt32 m_cBytes;  // +0x8
};

// A byte reader over a block (vtable lbl_7100E5A270, 0x20 bytes; inferred the SDK's AkReadBytesMem role). Constructed
// out of line by fn_71009872D0 and fn_7100989290. The name is not the original's.
class TUnk_E5A270 : public AK::IReadBytes {
public:
    TUnk_E5A270(const void* in_pBytes, AkInt32 in_cBytes);  // fn_7100A03320
    virtual bool ReadBytes(void* in_pData, AkInt32 in_cBytes, AkInt32& out_cRead);  // fn_7100A03380
    virtual ~TUnk_E5A270();  // fn_7100A03340, D0 fn_7100A03350

    AkInt32 m_cBytes;      // +0x8
    const AkUInt8* m_pBytes;  // +0x10
    AkInt32 m_cPos;        // +0x18
};

// A growing write buffer in a memory pool (vtable lbl_7100E5A298, 0x20 bytes; grows by 0x400-byte blocks; inferred the
// SDK's AkWriteBytesMem role). Constructed out of line by fn_7100988EF0. The name is not the original's.
class TUnk_E5A298 : public AK::IWriteBuffer {
public:
    TUnk_E5A298();  // fn_7100A03410
    virtual bool WriteBytes(const void* in_pData, AkInt32 in_cBytes, AkInt32& out_cWritten);  // fn_7100A03490
    virtual AkInt32 Count() const;           // fn_7100A035B0
    virtual AkUInt8* Bytes() const;          // fn_7100A035D0
    virtual void SetCount(AkInt32 in_cBytes);  // fn_7100A035C0
    virtual bool Reserve(AkInt32 in_cBytes);   // fn_7100A03540
    virtual void Clear();                    // fn_7100A03600
    virtual AkUInt8* Detach();               // fn_7100A035E0
    virtual ~TUnk_E5A298();                  // fn_7100A03430, D0 fn_7100A03460

    AkInt32 m_cBytes;  // +0x8: the block's size
    AkUInt8* m_pBytes;  // +0x10
    AkInt32 m_cPos;    // +0x18: the bytes written
    int m_pool;        // +0x1C: the block's pool id (-1 until set)
};

// The engine's default capture file writer factory (vtable lbl_7100E5A2F0, 0x10 bytes; a single entry that opens a
// file through the object at +8 and writes a WAVE_FORMAT_EXTENSIBLE "RIFF"/"WAVE"/"fmt "/"data" header; inferred the
// SDK's default capture writer factory role). One instance, behind the guard in fn_7100A03660. The name is not the
// original's.
class TUnk_E5A2F0 {
public:
    TUnk_E5A2F0();   // fn_7100A036E0
    ~TUnk_E5A2F0();  // fn_7100A03700 (registered with __cxa_atexit)
    // The instance (a function-local static, lbl_71011CABA0 behind guard lbl_71011CAB98).
    static TUnk_E5A2F0* fn_7100A03660();
    // Makes a capture file writer (0x68 bytes from pool 0: header +0, fn_7100A03900 / fn_7100A03920); not written.
    virtual void* fn_7100A03710(const char* in_pszFileName, AkUInt32 in_uSampleRate, AkUInt32 in_uArg3,
                                AkUInt32 in_uFormat, AkUInt32 in_channelConfig);

    void* m_pFileLocation;  // +0x8: set from fn_7100A98800 on first use (the name is not the original's)
};

// A plug-in allocator over one memory pool (vtable lbl_7100E5A5D8, 0x10 bytes: the pool id at +8; every entry drops
// the file and line; Malloc and Realloc align to 16). Constructed inline by unit_7100A70AE0 (fn_7100A76220,
// fn_7100A833C0, fn_7100A83920) and unit_7100ABA820; slot 0 is the interface's destructor fn_710096A5A0
// (unit_71009699A0), shared with tables lbl_7100E53E38 / lbl_7100E53E80. The name is not the original's.
class TUnk_E5A5D8 : public AK::IAkPluginMemAlloc {
public:
    TUnk_E5A5D8(int in_poolId) : m_poolId(in_poolId) {}
    virtual void* Malloc(size_t in_uSize, const char* in_pszFile, AkUInt32 in_uLine);  // fn_7100A0E290
    virtual void Free(void* in_pMemAddress);  // fn_7100A0E2D0
    virtual void* Malign(size_t in_uSize, size_t in_uAlignment, const char* in_pszFile, AkUInt32 in_uLine);  // fn_7100A0E2A0
    virtual void* Realloc(void* in_pMemAddress, size_t in_uSize, const char* in_pszFile, AkUInt32 in_uLine);  // fn_7100A0E2B0
    virtual void* ReallocAligned(void* in_pMemAddress, size_t in_uSize, size_t in_uAlignment, const char* in_pszFile,
                                 AkUInt32 in_uLine);  // fn_7100A0E2C0
    // D0 fn_7100A0E2E0

    int m_poolId;  // +0x8
};

// A reference-counted engine object kept in one of the engine's indexes (inferred the SDK's CAkIndexable role: next
// item +8, id +0x10, reference count +0x14 starting at 1; when the count drops to 0, slot 5 gives it back to its index
// through fn_7100A1F340). The slot names come from TUnk_E5A308, the first table of the family; the class has no table
// of its own. Named after fn_7100A1F340; the name is not the original's.
class TUnk_A1F340 {
public:
    TUnk_A1F340() : m_pNextItem(0), m_key(0), m_lRef(1) {}
    virtual ~TUnk_A1F340() {}
    virtual AkUInt32 fn_7100A083C0() = 0;  // 0 in both known overriders
    virtual AkUInt32 fn_7100A083D0() = 0;  // a type number: 14 (TUnk_E5A308), 15 (TUnk_E5A598)
    // Runs the destructor and gives the block back to its pool.
    virtual void fn_7100A083E0() = 0;
    // Gives the object back to its index (fn_7100A1F340 with the index number).
    virtual void fn_7100A08420() = 0;

    TUnk_A1F340* m_pNextItem;  // +0x8
    AkUInt32 m_key;            // +0x10
    // Volatile (the SDK's AkAtomic32 role): the constructors store it alone, never merged with the id.
    volatile AkInt32 m_lRef;   // +0x14
};

// Takes an object out of the engine's index number in_uIndex (0x78-byte entries at *lbl_71011CA610, locked) once its
// count is 0, then destroys it.
void fn_7100A1F340(TUnk_A1F340* in_pItem, AkUInt32 in_uIndex);

// An indexed object of index 8 (vtable lbl_7100E5A308, 0x40 bytes, type number 14; made by fn_7100A080F0 from pool
// 1; two pool-1 blocks at +0x30 / +0x38). The name is not the original's.
class TUnk_E5A308 : public TUnk_A1F340 {
public:
    TUnk_E5A308();  // fn_7100A082A0
    // Makes one from pool 1 (the constructor stays out of line).
    static TUnk_E5A308* fn_7100A080F0();
    // fn_7100A082F0, D0 fn_7100A08350 (the deleting destructor inlines it: defined in the class).
    virtual ~TUnk_E5A308() {
        if (m_pBlock38) {
            fn_710096C3B0(1, m_pBlock38);
        }
        m_pBlock38 = 0;
        if (m_pBlock30) {
            fn_710096C3B0(1, m_pBlock30);
        }
        m_pBlock30 = 0;
    }
    virtual AkUInt32 fn_7100A083C0();
    virtual AkUInt32 fn_7100A083D0();
    virtual void fn_7100A083E0();
    virtual void fn_7100A08420();

    TUnk_A07570 m_member18;  // +0x18 (0x18 bytes; the name is not the original's)
    void* m_pBlock30;        // +0x30 (pool 1)
    void* m_pBlock38;        // +0x38 (pool 1)
};

#endif
