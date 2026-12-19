#ifndef UNIT_7100A02D00_H
#define UNIT_7100A02D00_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "AK/SoundEngine/Common/IBytes.h"
#include "unit_710096A780.h"
#include "unit_7100979E10.h"  // TUnk_A07570
#include "unit_7100A48490.h"  // AkNodeArray
#include "unit_7100A66EA0.h"
#include "unit_7100A867D0.h"
#include "AK/Tools/Common/AkLock.h"
#include "AK/SoundEngine/Common/AkIndexable.h"
#include "unit_71009CF7B0.h"  // TUnk_E58508
#include "unit_7100A6C1C0.h"  // TUnk_A6C5A0
#include "unit_7100A90F00.h"  // TUnk_E5C0D8 (TUnk_A6C680's base)
#include "unit_7100A89490.h"  // AkStateMap
#include "unit_7100A03900.h"  // TUnk_CachedBuffer
#include "unit_7100A54B80.h"  // TUnk_A56450::EventInfo

// Wwise (Audiokinetic) code of unit_7100A02D00 with no symbols, no RTTI (several SDK source files). Class names are
// placeholders after their vtables or functions; the SDK roles in the comments are inferred, not the original's names.

// A pipeline buffer (0x30 bytes): an AkAudioBuffer, then the position information a source's constructor sets to
// -1 / 1.0f / -1 / 1 (inferred SDK AkPipelineBuffer with AkBufferPosInformation).
// Its own fields start at 0x14, in AkAudioBuffer's tail padding (AkAudioBuffer is non-POD for layout).
class TUnk_A04380 : public AkAudioBuffer {
public:
    // Gives the data back: to the per-channel-count cache lbl_71011CABB0 when it holds a frame of
    // g_uNumSamplesPerFrame samples for at most 36 channels, else to pool 5; then clears the data and maximum.
    void fn_7100A04380();
    // The frames asked for (inferred the SDK's SetRequestSize; the pipeline state's slot-15 callers and TUnk_E5FC78's
    // slot 13, which zeroes it when it frees the output's data).
    void SetRequestSize(AkUInt16 in_uMaxFrames) { uMaxFrames = in_uMaxFrames; }
    // The cache header in front of data that came from the cache's allocator (fn_7100A041E0; unit_7100A03900.h).
    TUnk_CachedBuffer* CachedBufferHeader() { return static_cast<TUnk_CachedBuffer*>(pData) - 1; }

    // Empties the buffer: no data, AK_DataNeeded, no frames, offset cleared, position unknown (inferred SDK
    // AkPipelineBuffer::Clear; inline in every node that resets a buffer).
    void Clear() {
        pData = nullptr;
        uValidFrames = 0;
        uMaxFrames = 0;
        eState = AK_DataNeeded;
        m_uFrameOffset = 0;
        m_bHasFrameOffset = 0;
        m_uStartPos = 0xFFFFFFFF;
        m_fLastRate = 1.0f;
        m_uFileEnd = 0xFFFFFFFF;
        m_uSampleRate = 1;
    }

    // +0x14: lowered by the frames a node consumes while m_bHasFrameOffset is set (TUnk_E5F9F8::fn_7100993B70)
    AkUInt32 m_uFrameOffset;
    AkUInt32 m_bHasFrameOffset;  // +0x18: tested as a 32-bit value (the names are not the original's)
    // +0x1C..+0x2B: the position information a source's constructor sets to -1 / 1.0f / -1 / 1 (inferred SDK
    // AkBufferPosInformation: uStartPos, fLastRate, uFileEnd, uSampleRate).
    AkUInt32 m_uStartPos;
    AkReal32 m_fLastRate;
    AkUInt32 m_uFileEnd;
    AkUInt32 m_uSampleRate;
};

class TUnk_AC23E0;  // unit_7100ABA820: the bus meter the lower engine's fn_7100AC23E0 returns (lead: AK::IAkMetering)

// The client's bus callbacks by bus id, under one lock (0x50 bytes; a member at +0x68 of the playing-id registry
// TUnk_A56450, whose set-up fn_7100A56450 stores its address in lbl_71011CA670; the sound engine's init
// fn_71009D1520 constructs it, its term fn_71009D1AC0 destroys it). Inferred the SDK's CAkBusCallbackMgr; named after
// its constructor, the name is not the original's.
class TUnk_A02E30 {
public:
    // What a bus volume callback is given (the voice's fn_71009D9390 fills the event part; lead: the SDK's
    // AkSpeakerVolumeMatrixCallbackInfo).
    typedef void (*VolumeCallback)(TUnk_A56450::EventInfo* in_pInfo);
    // What a bus metering callback is given (lead: the SDK's AkBusMeteringCallbackInfo).
    struct MeteringInfo {
        void* pCookie;
        AkUInt64 gameObjID;
        TUnk_AC23E0* pMetering;
        AkChannelConfig channelConfig;
        AkUInt8 eMeteringFlags;
    };
    typedef void (*MeteringCallback)(MeteringInfo* in_pInfo);
    struct VolumeRecord {
        VolumeCallback pCallback;
        void* pCookie;
    };
    struct MeteringRecord {
        MeteringCallback pCallback;
        AkUInt8 eMeteringFlags;
        void* pCookie;
    };

    TUnk_A02E30();   // fn_7100A02E30
    ~TUnk_A02E30();  // fn_7100A02E60: terms the three arrays
    // Calls the bus's volume callback, if any, with its cookie (lead: DoVolumeCallback).
    bool fn_7100A02EE0(AkUInt32 in_busID, TUnk_A56450::EventInfo* io_pInfo);
    // Calls the bus's metering callback, if any (the lower engine's TUnk_E5F2D0::fn_7100AC1520; lead:
    // DoMeteringCallback).
    bool fn_7100A02FA0(AkUInt32 in_busID, AkUInt64 in_gameObjID, TUnk_AC23E0* in_pMetering,
                       AkChannelConfig in_channelConfig);
    // Whether the bus has a volume callback (lead: IsVolumeCallbackEnabled).
    bool fn_7100A03080(AkUInt32 in_busID);
    // The bus's metering flags, 0 without a callback (lead: IsMeteringCallbackEnabled).
    AkUInt8 fn_7100A03100(AkUInt32 in_busID);

    AkStateMap<AkUInt32, VolumeRecord> m_volumeCallbacks;      // +0x0 (role name)
    AkStateMap<AkUInt32, MeteringRecord> m_meteringCallbacks;  // +0x10 (role name)
    AkStateMap<AkUInt32, VolumeRecord> m_otherCallbacks;       // +0x20: item type unproven (role unproven)
    CAkLock m_lock;                                            // +0x30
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

    // Gives a block held in a set pool back, then takes in_pool for the next ones (fn_7100988EF0 calls it after the
    // constructor; lead: the SDK's SetMemPool).
    void fn_7100A03610(int in_pool);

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
    virtual TUnk_A03900* fn_7100A03710(const char* in_pszFileName, AkUInt32 in_uSampleRate, AkUInt32 in_uArg3,
                                AkUInt32 in_uFormat, AkChannelConfig in_channelConfig);  // config: one x register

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

// An indexed object of index 8 (vtable lbl_7100E5A308, 0x40 bytes, type number 14; made by fn_7100A080F0 from pool
// 1; two pool-1 blocks at +0x30 / +0x38). The name is not the original's.
class TUnk_E5A308 : public TUnk_A1F340 {
public:
    TUnk_E5A308();  // fn_7100A082A0
    // Makes one from pool 1 (the constructor stays out of line).
    static TUnk_E5A308* fn_7100A080F0();
    // Reads its bank data (unit_7100A06DD0, not written; the bank reader TUnk_9F3320::fn_71009F0760 calls it on a new object;
    // inferred the SDK's SetInitialValues).
    AKRESULT fn_7100A08130(AkUInt8* in_pData, AkUInt32 in_ulDataSize);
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

// The plug-in allocator over pool 2 (an instance of TUnk_E5A5D8 in .data: table, pool id 2): the parameter sets of
// TUnk_E5A620 are made and released with it. lbl_7100E90078; the name is not the original's.
extern TUnk_E5A5D8 g_pool2PluginAlloc;
// The plug-in allocator over pool 6 (lbl_7100E90088: table, pool id 6): the sound engine's hash tables
// (AkHashTable.cpp) are set up and given back with it. The name is not the original's.
extern TUnk_E5A5D8 g_pool6PluginAlloc;

// The block TUnk_E5ABD0 keeps at +0x10 (0x18 bytes from pool 2, made by fn_7100A13410). Named after that function;
// the name is not the original's.
struct TUnk_A13410 : TUnk_TargetBlock {
    AkNodeArray<TUnk_A13410Entry> m_entries;  // +0x8
};

// The secondary base at +0x18 of TUnk_E5A620 (vtable lbl_7100E5ABD0, 0x18 bytes; constructor fn_7100A13320 is out of
// line). Several slots cast it back to the TUnk_E5A620 that holds it. Named after its table; the name is not the
// original's.
class TUnk_E5A620;
class TUnk_E5ABD0 : public TUnk_E5E320 {
public:
    TUnk_E5ABD0();            // fn_7100A13320
    virtual ~TUnk_E5ABD0();   // fn_7100A13360, D0 fn_7100A133E0
    virtual bool fn_7100A12E00();
    virtual void fn_7100A12E10();
    virtual AkNodeArray<TUnk_A13410Entry>* fn_7100A12E20();
    virtual AkNodeArray<TUnk_A13410Entry>* fn_7100A12E40();
    virtual void fn_7100A135A0();
    virtual void fn_7100A13520(AkUInt32 in_key, AkUInt32 in_keyHigh, AkUInt32 in_groupID, bool in_bEnded,
                               AkReal32 in_fOld, AkReal32 in_fNew);
    virtual void fn_7100A135E0();
    virtual void fn_7100A13480();
    // Makes the block at +0x10 if there is none; false when pool 2 is out of memory.
    virtual bool fn_7100A13410();
    virtual bool fn_7100A12E60();
    virtual TUnk_A13410* fn_7100A12E70();
    virtual TUnk_A13410* fn_7100A12E80();

    TUnk_A13410* m_pBlock;  // +0x10 (the name is not the original's)
};

// One parameter entry of TUnk_E5A620 (8 bytes, read by fn_7100A0ECC0: an id, a flag and a value).
struct TUnk_E5A620Entry {
    // Zeroes the fields (the array grow fn_7100A12F80 builds each new item so before copying the old one over).
    TUnk_E5A620Entry() : m_id(0), m_bOn(0), m_fValue(0.0f) {}

    AkUInt16 m_id;     // +0x0
    // +0x2 (the name is not the original's). A byte, not a bool: fn_7100A0FB40 tests it with cbz, a bool load
    // gives cmp #1.
    AkUInt8 m_bOn;
    AkReal32 m_fValue;  // +0x4 (the name is not the original's)
};

// A plug-in context that uses a TUnk_E5A620's parameters (fn_7100A10860 clones them and links it into the list at
// +0x90 through its +0x80); unit_7100A0C9D0.h.
class TUnk_E5AA88;
class TUnk_A6FF20;  // unit_7100A6FA10.h: a source visitor

struct TUnk_E5EBB8Media;  // unit_7100A9FDC0.h

// Plug-in parameters an object of index 9 to 11 owns (vtable lbl_7100E5A620, 0x98 bytes, abstract; inferred the SDK's
// CAkFxBase role: a plug-in id and its IAkPluginParam, a media id array, the users' list behind a lock). The
// constructor is inline (fn_7100A0FF60, fn_7100A100D0 and fn_7100A10730 build it). Named after its table; the name is
// not the original's.
class TUnk_E5A620 : public TUnk_E5AB90, public TUnk_E5ABD0 {
public:
    TUnk_E5A620() : m_paramPluginID(-1), m_pParam(0), m_pFirstUser(0) {}
    virtual ~TUnk_E5A620();  // fn_7100A0EBE0 (D0 fn_7100A0ECA0 traps), thunks fn_7100A0EC90 / fn_7100A0ECB0
    virtual AkUInt32 fn_7100A12EC0() = 0;  // slot 6, named after its first overrider
    // Reads the plug-in id and its parameter block, the media ids and the parameter entries from a bank stream
    // (0x640 bytes; 52 when pool memory runs out); not written.
    virtual AKRESULT fn_7100A0ECC0(AkUInt8*& io_pData, AkUInt32& io_ulDataSize);
    // Makes the parameters of plug-in in_pluginID (fn_7100A0D640) and inits them from the block; on success they
    // replace m_pParam (terminated). m_paramPluginID takes the id even when nothing was made; a failed init's result
    // comes back (the parameters terminated). Inferred the SDK's CAkFxBase::SetFX; TUnk_1CA618::fn_71009DD060 calls it.
    AKRESULT fn_7100A0F400(AkUInt32 in_pluginID, const void* in_pParamBlock, AkUInt32 in_uParamBlockSize);
    // Sets the flag byte of entry in_id in m_entries; a missing entry is added for a nonzero flag (its value 1.0 for
    // flag 3, else 0). The flag is a byte, not a bool (tst #0xff, compared with 3).
    void fn_7100A0FA00(AkUInt16 in_id, AkUInt8 in_bOn);
    // Passes every set entry's value to each user (0x7C bytes; not written).
    void fn_7100A0FB40();
    // Fills a plug-in's media array from m_mediaIDs (the bank manager's media for each id; 63 passes through as a
    // warning, other failures answer AK_Fail). The effect context (fn_7100AA0650) and the source plug-in node
    // (fn_7100ACD8C0) pass their arrays; the last argument's role is unproven (both pass 0).
    AKRESULT fn_7100A0FC80(AkNodeArray<TUnk_E5EBB8Media>& io_media, AkUInt32 in_uArg);
    // Hands in_pVisitor a source description (stack copy) for each of m_mediaIDs (0xAC bytes; not written).
    // TUnk_A0B2C0::fn_7100A0C220 and TUnk_A6F9E0::fn_7100A6FF80 (on the index-9 object of the description's id) call
    // it and pass its result on.
    AKRESULT fn_7100A0FBC0(TUnk_A6FF20* in_pVisitor);

    AkUInt32 m_paramPluginID;                   // +0x30: the plug-in id m_pParam was made for (-1: none)
    AK::IAkPluginParam* m_pParam;               // +0x38
    AkNodeArray<AkUInt32> m_mediaIDs;           // +0x40 (inferred role: the ids the bank lists after the block)
    TUnk_A6AAE0 m_list50;                       // +0x50 (the name is not the original's)
    AkNodeArray<TUnk_E5A620Entry> m_entries;    // +0x60
    CAkLock m_lock;                             // +0x70: guards the users' list
    TUnk_E5AA88* m_pFirstUser;                  // +0x90 (the name is not the original's)
};

// The index-10 kind of TUnk_E5A620 (vtable lbl_7100E5A728, 0x98 bytes, type number 18; constructor fn_7100A0FF60).
// Named after its table; the name is not the original's.
class TUnk_E5A728 : public TUnk_E5A620 {
public:
    TUnk_E5A728();  // fn_7100A0FF60
    // Makes one from pool 2.
    static TUnk_E5A728* fn_7100A10090();
    // The destructor is TUnk_E5A620's (an alias); D0 fn_7100A10020, thunks fn_7100A10010 / fn_7100A10050.
    virtual AkUInt32 fn_7100A083C0();  // fn_7100A12E90
    virtual AkUInt32 fn_7100A083D0();  // fn_7100A12EA0
    virtual void fn_7100A08420();      // fn_7100A12EB0: index 10
    virtual AkUInt32 fn_7100A12EC0();
};

// The index-9 kind of TUnk_E5A620 (vtable lbl_7100E5A980, 0x98 bytes, type number 17; constructor fn_7100A10730).
// Named after its table; the name is not the original's.
class TUnk_E5A980 : public TUnk_E5A620 {
public:
    TUnk_E5A980();  // fn_7100A10730
    // Makes one from pool 2.
    static TUnk_E5A980* fn_7100A106F0();
    // The destructor is TUnk_E5A620's (an alias); D0 fn_7100A107F0, thunks fn_7100A107E0 / fn_7100A10820.
    virtual AkUInt32 fn_7100A083C0();  // fn_7100A12F20
    virtual AkUInt32 fn_7100A083D0();  // fn_7100A12F30
    virtual void fn_7100A08420();      // fn_7100A12F40: index 9
    virtual AkUInt32 fn_7100A12EC0();  // fn_7100A12F50
};

// AkIndexablePtr (a counted pointer to an indexable) is in AK/SoundEngine/Common/AkIndexable.h.

// One entry of TUnk_A0B8D0 (12 bytes, kept sorted by m_index; fn_7100A0B320 reads them from a bank: an index byte, a
// 32-bit id, a flag byte).
struct TUnk_A0B8D0Entry {
    // No id, index 0xFF (fn_7100A0C600 and the array's GrowArray fn_7100A0C800 build entries this way).
    TUnk_A0B8D0Entry() : m_id(0), m_bRendered(false), m_bFlag(false), m_index(0xFF), m_extraB(0), m_value(false) {}

    AkUInt32 m_id;      // +0x0: 0 for an entry without an id (the name is not the original's)
    bool m_bRendered;   // +0x4: set by fn_7100A0BDC0, 0x47 (AK_RenderedFX) from fn_7100A0BFE0 (inferred the SDK's
                        // FX bRendered; the name is not the original's)
    bool m_bFlag;       // +0x5: bit 1 of the bank's flag byte (the name is not the original's)
    AkUInt8 m_index;    // +0x6: the sort key
    AkUInt8 m_extraB;   // +0x7 (role unproven; the name is not the original's)
    bool m_value;       // +0x8: fn_7100A0BFE0 sets it (an entry without id, not rendered and with it clear is dropped
                        // by fn_7100A0B4A0; the name is not the original's)

    // The plug-in parameters the entry names, a reference raised: index entry 10 (TUnk_E5A728) when m_bFlag is set,
    // else entry 9 (TUnk_E5A980); empty without an id (inferred the SDK's FX lookup by share-set flag).
    AkIndexablePtr<TUnk_E5A620> fn_7100A0B060() const;
};

// A sorted list of TUnk_A0B8D0Entry with a flag (0x18 bytes): in TUnk_A0B320 at +8 and in TUnk_A6C680 at +0x20.
// Named after its bounded getter; the name is not the original's.
struct TUnk_A0B8D0 {
    // The flag starts false (the pool-2 blocks of fn_7100A0C160 and TUnk_A6C680's maker store it so).
    TUnk_A0B8D0() : m_bFlag(false) {}

    // The entry at in_uIndex, or null past the end.
    TUnk_A0B8D0Entry* fn_7100A0B8D0(AkUInt32 in_uIndex);
    // The same body again (another member or overload; the name is not the original's): fn_7100A6C940 of
    // unit_7100A6C1C0 calls it on TUnk_A6C680's list.
    TUnk_A0B8D0Entry* fn_7100A0BD90(AkUInt32 in_uIndex);
    // The entry at in_uIndex, unchecked (fn_7100AA11C0 calls it for each index below the length).
    TUnk_A0B8D0Entry* fn_7100A0C2F0(AkUInt32 in_uIndex);
    // The entry with m_index in_index (out_bFound), else where it would go (the SDK's AkSortedKeyArray::BinarySearch
    // role, inferred: fn_7100A0B760 and its inlined copies match only in this form).
    TUnk_A0B8D0Entry* BinarySearch(AkUInt8 in_index, bool& out_bFound) {
        AkUInt32 uNumToSearch = m_entries.m_length;
        AkInt32 iBase = 0;
        AkInt32 iPivot = 0;
        while (uNumToSearch > 0) {
            iPivot = iBase + (uNumToSearch >> 1);
            AkUInt8 pivotKey = m_entries.m_items[iPivot].m_index;
            if (pivotKey == in_index) {
                out_bFound = true;
                return m_entries.m_items + iPivot;
            }
            if (pivotKey < in_index) {
                iBase = iPivot + 1;
                uNumToSearch--;
            }
            uNumToSearch >>= 1;
        }
        out_bFound = false;
        return m_entries.m_items + iBase;
    }
    // The entry with m_index in_index, or null (the SDK's AkSortedKeyArray::Exists role, inferred).
    TUnk_A0B8D0Entry* fn_7100A0B760(AkUInt8 in_index);
    // The entry with m_index in_index (*out_pbExisted set), else one inserted in order (at the end when the array has
    // no block yet); null when out of memory (the SDK's AkSortedKeyArray::Set role, inferred). The array's GrowArray
    // is emitted with it (fn_7100A0C800).
    TUnk_A0B8D0Entry* fn_7100A0C600(AkUInt8 in_index, bool* out_pbExisted);
    // The entry with m_index in_index, added when missing and in_bCreate (fn_7100A0C600); null otherwise.
    TUnk_A0B8D0Entry* fn_7100A0B900(AkUInt8 in_index, bool in_bCreate);
    // Takes over in_pOther's flag and entries; true when something changed (0x1CC bytes; not written).
    bool fn_7100A0C300(const TUnk_A0B8D0* in_pOther);
    // Copies in_pOther's entries and flag (TUnk_A6C5A0::fn_7100A6C680 fills a new TUnk_A6C680's list so); true when all
    // the entries were copied.
    bool fn_7100A0C4E0(const TUnk_A0B8D0* in_pOther);

    AkNodeArray<TUnk_A0B8D0Entry> m_entries;  // +0x0
    bool m_bFlag;  // +0x10: the bank's second byte is not 0 (the name is not the original's)
};

// One value of TUnk_A6C680's bundle (0x10 bytes): the value and the transition that drives it, if any. Role names,
// not the original's.
struct TUnk_A6C680Value {
    AkReal32 m_fValue;            // +0x0
    TUnk_A90F80* m_pTransition;   // +0x8
};

// TUnk_A6C680's values (pool 0): a count byte, that many property ids, then (from the next 8-byte boundary) one
// TUnk_A6C680Value per id. Inferred the SDK's AkPropBundle role; the names are not the original's.
struct TUnk_A6C680Values {
    AkUInt8* m_pProps;

    TUnk_A6C680Value* Values() const { return (TUnk_A6C680Value*)(m_pProps + ((m_pProps[0] & ~7) + 8)); }
    // The value of in_id, or null (as AkNodePropBlock::FindProp: the first id is compared even when the count is 0,
    // a do-while; fn_7100A02420 inlines it).
    TUnk_A6C680Value* FindProp(AkUInt8 in_id) const {
        if (m_pProps) {
            AkUInt8 cProps = m_pProps[0];
            AkUInt32 i = 0;
            do {
                if (m_pProps[i + 1] == in_id)
                    return Values() + i;
            } while (++i < cProps);
        }
        return 0;
    }
    ~TUnk_A6C680Values() {
        if (m_pProps) {
            fn_710096C3B0(0, m_pProps);
        }
        m_pProps = 0;
    }
};

// The object TUnk_A6C5A0 keeps at +8 (made in unit_7100A6C1C0; its list sits at +0x20). Named after fn_7100A6C680,
// which hands it out; the name is not the original's.
// The node it serves at +8, the game object (key) at +0x10; a user of the transition manager (one slot,
// table lbl_7100E5D510: fn_7100A6C460). Inferred the SDK's CAkSIS role. final: its destructor does not store the
// table pointer again.
struct TUnk_A6C680 final : public TUnk_E5C0D8 {
    ~TUnk_A6C680();  // fn_7100A6C240: drops itself from the transitions of its values
    // fn_7100A6C460 (0x138 bytes; not written).
    void fn_7100A43E80(AkInt64 in_eTarget, AkReal32 in_fValue, bool in_bTerminated) override;

    TUnk_A4BE10* m_pNode;        // +0x8: the node it serves (role name)
    TUnk_A70410* m_pGameObj;     // +0x10: its key, a game object (role name; fn_7100A49360 hands it to slot 52)
    TUnk_A6C680Values m_values;  // +0x18
    TUnk_A0B8D0 m_list;          // +0x20
};

// The block TUnk_A0B2C0 keeps at +8 (0x20 bytes from pool 2, made by fn_7100A0B320). Named after that function; the
// name is not the original's.
struct TUnk_A0B320 {
    TUnk_A0B320() : m_header(0) {}
    ~TUnk_A0B320() { m_list.m_entries.term(); }

    AkInt32 m_header;    // +0x0: 0 from the constructor; the level of the last fn_7100A0B4A0 (signed: a call with a
                         // lower level does nothing; the name is not the original's)
    TUnk_A0B8D0 m_list;  // +0x8
};

// The index-11 kind of TUnk_E5A620 (vtable lbl_7100E5A830, 0xC8 bytes, type number 19; constructor fn_7100A100D0, made
// from pool 2 by fn_7100A102D0). Its third base at +0x98 is the node root's interface, its members the node root's
// entry lists. Named after its table; the name is not the original's.
class TUnk_E5A830 : public TUnk_E5A620, public TUnk_E5CA98 {
public:
    TUnk_E5A830();
    // Makes one from pool 2.
    static TUnk_E5A830* fn_7100A102D0();
    virtual ~TUnk_E5A830();            // fn_7100A101A0, D0 fn_7100A10220; thunks fn_7100A10200 / fn_7100A10250 (+0x18)
                                       // and fn_7100A10210 / fn_7100A10290 (+0x98)
    virtual AkUInt32 fn_7100A083C0();  // fn_7100A12ED0
    virtual AkUInt32 fn_7100A083D0();  // fn_7100A12EE0
    virtual void fn_7100A08420();      // fn_7100A12EF0: index 11
    virtual AkUInt32 fn_7100A12EC0();  // fn_7100A12F00
    virtual AKRESULT fn_7100A0ECC0(AkUInt8*& io_pData, AkUInt32& io_ulDataSize);  // fn_7100A10310
    virtual void fn_7100A10380(AkUInt32 in_index, const TUnk_A70410* in_pGameObj);  // thunk fn_7100A103A0
    // Passes the flag and every entry of the current list to fn_7100A9A7A0 / fn_7100A9A820.
    virtual void fn_7100A103C0();
    // The current list: the +0xB0 member's object's, else the +0xA0 member's block's, else null.
    TUnk_A0B8D0* fn_7100A10460();
    // The parameters the +0xB0 member's entry in_index names, a reference raised (TUnk_A0B8D0Entry::fn_7100A0B060),
    // else empty (fn_7100A3D360 calls it).
    AkIndexablePtr<TUnk_E5A620> fn_7100A10490(AkUInt8 in_index);
    // The id of the +0xB0 member's entry in_index, else 0.
    AkUInt32 fn_7100A104E0(AkUInt8 in_index);
    // Copies entry in_index of the +0xA0 block (or an empty one) into the +0xB0 member's object.
    void fn_7100A10510(AkUInt32 in_index);
    // Sets entry in_index of the +0xB0 member's object; on a change, notifies through fn_7100A12F10 and
    // fn_7100A10380.
    void fn_7100A10620(AkUInt32 in_index, AkUInt32 in_id, bool in_bFlag);

    TUnk_A0B2C0 m_entryLists;  // +0xA0 (the name is not the original's)
    TUnk_A6C5A0 m_targets;     // +0xB0 (the name is not the original's)

private:
    TUnk_A0B8D0* currentList() {
        if (m_targets.m_pTarget) {
            return &m_targets.m_pTarget->m_list;
        }
        return m_entryLists.m_pBlock ? &m_entryLists.m_pBlock->m_list : 0;
    }
};

// The engine's global lock (lbl_71011CAD18, 0x50 bytes; built and its destructor fn_7100A1F480 registered by the
// unit's static initializer fn_7100A1F6C0). TUnk_A1F540 takes m_lock unless the current thread holds m_ownerLock
// (fn_7100A1F4B0 / fn_7100A1F4F0, counted). Named after its destructor; the name is not the original's.
class TUnk_A1F480 {
public:
    TUnk_A1F480() : m_pOwner(0), m_cOwnerLocks(0) {}

    CAkLock m_lock;                // +0x0
    CAkLock m_ownerLock;           // +0x20
    nn::os::ThreadType* m_pOwner;  // +0x40: the thread holding m_ownerLock
    AkUInt32 m_cOwnerLocks;        // +0x48: how many times it took it
};
extern TUnk_A1F480 g_engineLock;  // lbl_71011CAD18 (the name is not the original's)

// Takes the owner lock of g_engineLock (counted) and records the current thread as its owner.
void fn_7100A1F4B0();
// Gives it back; the last give-back clears the owner.
void fn_7100A1F4F0();
// Takes / gives back g_engineLock's main lock.
void fn_7100A1F520();
void fn_7100A1F530();
// True when the current thread holds the owner lock.
bool fn_7100A1F5E0();

// An index-3 object of unit_7100A02D00 (vtable lbl_7100E5A180, 0x38 bytes; constructor fn_7100A02D00 over
// TUnk_E58508's). Named after its table; the name is not the original's.
class TUnk_E5A180 : public TUnk_E58508 {
public:
    TUnk_E5A180(AkUInt16 in_uArg);  // fn_7100A02D00
    virtual ~TUnk_E5A180();         // fn_7100A02D40, D0 fn_7100A02DA0
    // Looks its object up (fn_71009E6540), passes it to fn_7100A01190, releases it; not written.
    AKRESULT fn_7100A02DD0(AkActionPending* in_pAction) override;
};

// An indexed object of index 2 (vtable lbl_7100E5A598, 0x20 bytes, type number 15; made by fn_7100A0DEE0 from pool 1):
// a list of actions (TUnk_E58508, linked through their +0x18; fn_7100A0E140 runs the 0x403-type ones). Named after
// its table; the name is not the original's (lead, inferred: the SDK's CAkEvent).
class TUnk_E5A598 : public TUnk_A1F340 {
public:
    TUnk_E5A598();  // fn_7100A0DDE0
    // Makes one from pool 1.
    static TUnk_E5A598* fn_7100A0DEE0();
    // fn_7100A0DE20 (D0 fn_7100A0DEB0): drops the watchers (TUnk_E5E3F8::fn_7100A8BA00), then unlinks and releases
    // every action.
    virtual ~TUnk_E5A598();
    virtual AkUInt32 fn_7100A083C0();  // fn_7100A0E220: 0
    virtual AkUInt32 fn_7100A083D0();  // fn_7100A0E230: 15
    virtual void fn_7100A083E0();      // fn_7100A0E240: destructor, then pool 1
    virtual void fn_7100A08420();      // fn_7100A0E280: index 2

    // Appends the action of an id (taken from the index's actions entry, its count raised) after io_pLast (first when
    // null) and makes it the new last: 14 (AK_InvalidID) for id 0, 15 (AK_IDNotFound) for an unknown one (inferred
    // the SDK's CAkEvent::AddAction).
    AKRESULT fn_7100A0DF20(AkUInt32 in_actionID, TUnk_E58508*& io_pLast);
    // Reads the event's bank data: its id (skipped), a variable-size count, then that many action ids, each appended
    // with fn_7100A0DF20 (the bank reader fn_71009F0760; inferred the SDK's CAkEvent::SetInitialValues).
    AKRESULT fn_7100A0E0A0(AkUInt8* in_pData, AkUInt32 in_ulDataSize);
    // Runs the target node's slot 19 (fn_7100A4B310, as active) for each 0x403-type action, the node referenced for
    // the call (TUnk_E5E3F8::fn_7100A8ABC0 passes its lists, the game object and the changed group's value; lead,
    // inferred: the SDK's GatherSounds over an event's play actions).
    AKRESULT fn_7100A0E140(AkNodeArray<TUnk_A6F9E0*>& io_active, AkNodeArray<TUnk_A6F9E0*>& io_inactive,
                           AkNodeArray<TUnk_SwitchArg>& io_gameSyncs, TUnk_A70410* in_pGameObj,
                           AkUInt32 in_uUpdateGameSync, AkUInt32 in_uNewGameSyncValue);

    TUnk_E58508* m_pFirstItem;  // +0x18: the first action (the name is not the original's)
};

// A plug-in media's data as the plug-in sees it: data that is not a "PLUG" container with a "hash" header passes
// through (true); otherwise it narrows io_pData / io_uSize to the container's "data" chunk (false when there is
// none or it overruns). The effect contexts' media slots call it.
bool fn_7100A0E820(AkUInt8*& io_pData, AkUInt32& io_uSize);
// Whether two plug-in media's data can replace each other (fn_7100AA0320 asks it for the new and the old data before
// a relocation; not written, role unproven).
bool fn_7100A0E9E0(const AkUInt8* in_pData1, AkUInt32 in_uSize1, const AkUInt8* in_pData2, AkUInt32 in_uSize2);
// The same for a "MIDI" container with a "hash" form (fn_7100A0E900; the MIDI media readers fn_71009CEB40 /
// fn_71009CEE00 call it).
bool fn_7100A0E900(AkUInt8*& io_pData, AkUInt32& io_uSize);

// Channel index functions (TUnk_ChannelIndexFunc; inferred SDK channel mapping functions): the resampler's set-up
// (fn_7100AA9520) picks fn_7100A04430 (the index itself) for float formats, fn_7100A04440 (remapped by the
// configuration's mask) for the others.
AkUInt8 fn_7100A04430(const AkChannelConfig& in_config, AkUInt8 in_uIndex);
AkUInt8 fn_7100A04440(const AkChannelConfig& in_config, AkUInt8 in_uIndex);
// The third channel index function: TUnk_E5E160's slot 10 (unit_7100A70AE0) returns fn_7100A04430, fn_7100A04440 or
// fn_7100A044A0 for its channel-map kind 1, 2 or 3.
AkUInt8 fn_7100A044A0(const AkChannelConfig& in_config, AkUInt8 in_uIndex);

// Holds g_engineLock's owner lock for its scope (fn_7100A1F4B0 / fn_7100A1F4F0; the lower engine's
// SoftwarePerformEpilogue and ReleaseBuffersAndFeedback jobs end with the give-back as their tail call). Inferred the
// SDK's CAkFunctionCritical; the name is not the original's.
class EngineOwnerLockScope {
public:
    EngineOwnerLockScope() { fn_7100A1F4B0(); }
    ~EngineOwnerLockScope() { fn_7100A1F4F0(); }
};

// The factories a registered effect or source plug-in gave fn_7100A0D140 (0x18 bytes, after its key in
// g_registeredPlugins; fn_71009D3F60 reads the device list one). Role name, not the original's (inferred: the SDK's
// CAkEffectsMgr::EffectTypeRecord).
struct PluginFactoryRecord {
    AkCreatePluginCallback pCreateFunc;
    AkCreateParamCallback pCreateParamFunc;
    AkGetDeviceListCallback pGetDeviceListFunc;
};

// The registered plug-ins by key (lbl_71011CACE8, 0x20-byte items) and codecs by key (lbl_71011CACF8, 0x28-byte items:
// the key, then the descriptor fn_7100A0CDC0 got). Proposed names, not the original's (inferred: the SDK's
// CAkEffectsMgr::m_RegisteredFXList / m_RegisteredCodecList).
extern AkStateMap<AkUInt32, PluginFactoryRecord> g_registeredPlugins;
extern AkStateMap<AkUInt32, AkCodecDescriptor> g_registeredCodecs;

// The record of a registered plug-in key, or null (fn_7100A0D900).
PluginFactoryRecord* fn_7100A0D900(AkUInt32 in_pluginKey);
// A source for a codec key: in_uSrcType 1 makes it with the file source factory, any other with the bank one; null
// for an unknown codec (fn_7100A0D700).
IAkSoftwareCodec* fn_7100A0D700(TUnk_E5BE80* in_pCtx, AkUInt32 in_uSrcType, AkUInt32 in_codecKey);
// The codec's file / grain codec (third / fourth factory) for a codec key, or null when unknown or not set
// (fn_7100A0D780 / fn_7100A0D840).
IAkFileCodec* fn_7100A0D780(AkUInt32 in_codecKey);
IAkGrainCodec* fn_7100A0D840(AkUInt32 in_codecKey);
// Deletes a grain codec fn_7100A0D840 made: its slot 0 (the destructor), then gives it back to pool 5; null is
// ignored (fn_7100A0D8B0; the source plug-in node's slot fn_7100ACE000 hands its argument here).
void fn_7100A0D8B0(IAkGrainCodec* in_pCodec);

#endif
