#ifndef AKAUDIOLIB_COMMON_AKHASHTABLE_H
#define AKAUDIOLIB_COMMON_AKHASHTABLE_H

#include "AK/SoundEngine/Common/IAkPlugin.h"

#include <new>

// Wwise (Audiokinetic) sound engine code with no symbols, RTTI or donor; the unit is named after the
// "D:/wwise/SDK/source/SoundEngine/AkAudiolib/Common/AkHashTable.cpp" string it holds. The functions here belong
// to a lock-free job pool: 0x38-byte slots in a table of 0x1000 (pointer lbl_71011CAE10) addressed by 64-bit
// handles (low 12 bits slot index, high bits generation; -1 = none). No name for any of its types survives, so
// the type names below are roles (the names are not the original's) and the functions stay fn_<addr>.

// Allocator object at lbl_71011CAE80 (0x48 bytes) the pool takes its dependency blocks from.
class AkJobAllocator;
extern AkJobAllocator g_akJobAllocator;  // lbl_71011CAE80 (the name is not the original's)

// One 0x38-byte slot of the pool. m_state counts up as the slot is taken (its low 12 bits nonzero = in use) and
// gives the handle's generation; m_next is the handle that follows it (-1 = none) and m_waits starts at
// 0x80000000 (the high bit is cleared when the job is released, the low bits count what it waits for).
struct AkJobSlot {
    unsigned long long m_state;
    unsigned long long m_reserved8;  // stored 0 here, not read in this unit's matched code (not the original's name)
    const char* m_name;  // a debug name: callers pass "VoiceGraph", "CallGlobalExt WhenAll"
    unsigned int m_reserved18;  // stored 0 here (not the original's name)
    unsigned int m_type;
    unsigned long long m_next;
    unsigned long long m_dependents;
    unsigned int m_waits;
};
extern AkJobSlot* g_akJobSlots;  // lbl_71011CAE10: table of 0x1000 slots (the name is not the original's)
extern unsigned long long g_akJobCursor;  // lbl_71011CAE18: index of the last slot handed out (the name is not the original's)

// An owning reference to a pool job by its handle (-1 = none); moving one leaves -1 behind. Callers pass it by
// value through a pointer to a temporary (fn_7100A218A0), so its move constructor is user-provided.
class AkJob {
public:
    AkJob() : m_handle(-1) {}
    explicit AkJob(unsigned long long handle) : m_handle(handle) {}
    AkJob(AkJob&& other) : m_handle(other.m_handle) { other.m_handle = -1; }

    unsigned long long m_handle;
};

// A job handle with a result code beside it (the result is an AKRESULT: 52 = AK_InsufficientMemory). Functions
// return it in memory (x8): its user-provided move constructor (fn_7100A21960) and move assignment
// (fn_7100A21990) make it non-trivial. The constructors are out of line (other units call them).
class AkJobResult {
public:
    AkJobResult();                               // fn_7100A21880
    AkJobResult(unsigned int result);            // fn_7100A21890
    AkJobResult(AkJob job, unsigned int result);  // fn_7100A218A0: kicks the job (fn_7100A20A00) and keeps its handle
    // fn_7100A218F0: the same, after making the job wait for dependency (when not -1)
    AkJobResult(AkJob job, unsigned int result, unsigned long long dependency);
    AkJobResult(AkJobResult&& other);            // fn_7100A21960
    AkJobResult& operator=(AkJobResult&& other);  // fn_7100A21990
    // Waits until the job is done (takes a pool slot named "AK JobMgr Signal WorkUntilDone").
    void fn_7100A219C0();
    // Makes a job of in_func named in_pszName that waits for this one, and kicks it (defined below).
    template <typename F>
    AkJobResult AkMakeJobAfter(F in_func, const char* in_pszName) const;
    template <typename F>
    static AkJob AkMakeJob(F in_func, const char* in_pszName);
    // The same with the slot's argument in_uArg (the lower engine passes 12 and a null name; names not the original's).
    template <typename F>
    AkJobResult AkMakeJobAfter(F in_func, const char* in_pszName, AkUInt32 in_uArg) const;
    template <typename F>
    static AkJob AkMakeJob(F in_func, const char* in_pszName, AkUInt32 in_uArg);
    // Makes a job of in_func named in_pszName and kicks it, waiting for nothing (defined below; the lower engine's
    // "CAkLEngine::SendHWSourcesCommands::PreProcess" job; the name is not the original's).
    template <typename F>
    static AkJobResult AkMakeJobNow(F in_func, const char* in_pszName);
    // The same with the slot's argument in_uArg (fn_7100AD69B0 passes 17 and a null name; the name is not the
    // original's).
    template <typename F>
    static AkJobResult AkMakeJobNow(F in_func, const char* in_pszName, AkUInt32 in_uArg);

    unsigned int m_result;
    unsigned long long m_handle;
};

// A job being built on the stack (fn_7100A9EA40 constructs one, adds dependencies, takes its result with
// fn_7100A21800 and destroys it): its job, the dependency jobs it waits for and their count, the result it reports
// and whether it owns the dependency array (the destructor frees it then).
class AkJobBuilder {
public:
    // Takes a pool slot for the job.
    AkJobBuilder(AkJob* deps, unsigned int depCount, const char* name, unsigned int type);  // fn_7100A21680
    ~AkJobBuilder();                                                                       // fn_7100A21770

    void fn_7100A21520(unsigned long long dependency);  // makes the job wait for dependency (fn_7100A21020)
    void fn_7100A217C0(unsigned int index, unsigned int dependency);  // dependency job index waits for job dependency
    void fn_7100A217E0(unsigned int index, const AkJobResult& dependency);
    AkJobResult fn_7100A21800();  // kicks the dependency jobs and hands the job over to the result

    AkJob m_job;
    AkJob* m_deps;
    unsigned int m_depCount;
    unsigned int m_result;
    bool m_ownsDeps;
};

void fn_7100A20A00(AkJob* jobs, unsigned int count, bool flag);
void fn_7100A21020(AkJob* job, unsigned long long dependency);

class TUnk_A40B70;  // below AkHashTableBase

// The entries the plug-in services' hash-table service (TUnk_E5CC08 in AkPluginServices.h) forwards to; the
// pointee types are not recovered (void*), the parameter names are roles.
// fn_7100A2B210 sets a table of 64-bit keys up (as fn_7100A2AB50: allocator, reserve, value size and alignment; the
// bank manager's game-sync member returns its result).
AKRESULT fn_7100A2B210(void* io_pTable, void* in_pArg1, unsigned int in_uArg2, unsigned int in_uArg3, unsigned int in_uArg4);
template <typename TKey>
struct AkHashTableBase;  // below
// Gives a 64-bit-key table's block back to in_pAlloc (fn_7100A2AC60's body for the 64-bit tables).
void fn_7100A2B310(AkHashTableBase<AkUInt64>* io_pTable, AK::IAkPluginMemAlloc* in_pAlloc);
// Empties a 64-bit-key table: clears every occupied flag and the count (nothing for a table without a block).
void fn_7100A2B360(AkHashTableBase<AkUInt64>* io_pTable);
// fn_7100A2AD40 / fn_7100A2AEA0 for the 64-bit-key tables (fn_7100A2B5A0 not written).
AkInt32 fn_7100A2B440(AkHashTableBase<AkUInt64>* io_pTable, AK::IAkPluginMemAlloc* in_pAlloc);
AkInt32 fn_7100A2B5A0(AkHashTableBase<AkUInt64>* io_pTable, AkUInt64 in_key);
void fn_7100A2B3B0(void* io_pTable, void* in_pArg1, void* in_pArg2);
void fn_7100A2B760(void* io_pTable, unsigned int in_uArg1);
void fn_7100A2B920(void* io_pTable, void* in_pArg1);
// Takes a pool slot for a job that waits for every job of deps and kicks it (a caller names it "CallGlobalExt WhenAll").
AkJobResult fn_7100A21540(const AkJobResult* deps, int depCount, const char* name, unsigned int type);
// How many jobs of type in_uType may run at once (the lower engine splits its voice graph into at most that many jobs
// and calls more than one parallel; role unproven).
AkUInt32 fn_7100A214F0(AkUInt32 in_uType);

// The job pool's settings (0x28 bytes; the pool keeps a copy at lbl_71011CAD68, unit_7100A1EDE0's .bss). Role names
// (inferred from the SDK's AkJobMgrSettings: worker request callback, three per-type worker limits, memory slab count
// and size, client data); the names are not the original's.
struct TUnk_1CAD68 {
    // Asks the platform for in_uWorkers workers of a job type (null: every job runs on the caller's thread).
    typedef void (*RequestWorkers)(void* in_pfnWorker, AkUInt32 in_eJobType, AkUInt32 in_uWorkers, void* in_pClientData);
    RequestWorkers m_fnRequestWorkers;  // +0x0
    AkUInt32 m_uMaxActiveWorkers[3];    // +0x8
    AkUInt32 m_uNumMemorySlabs;         // +0x14
    AkUInt32 m_uMemorySlabSize;         // +0x18
    void* m_pClientData;                // +0x20
};
// lbl_71011CAD68: the settings the pool was set up with (proposed name g_jobMgrSettings, not the original's).
extern TUnk_1CAD68 g_jobMgrSettings;
// lbl_71011CAE40: the worker limit per job type the pool uses (proposed name, not the original's).
extern AkUInt32 g_uJobMgrMaxWorkers[3];
// lbl_71011CAE78: set by the pool's init (fn_7100A211B0), cleared by its term (fn_7100A21380); proposed name.
extern bool g_bJobMgrInitialized;
// The default settings: no worker callback, no worker limits, one memory slab of 0x1000 bytes (callers
// fn_71009D1200, fn_71009D1490).
void fn_7100A21190(TUnk_1CAD68& out_settings);
// Whether the job pool is set up (g_bJobMgrInitialized; callers fn_71009D1520, fn_71009D1AC0).
bool fn_7100A214E0();
// The lower engine's init (fn_7100A98850) and term (fn_7100A988F0) call them: fn_7100A21C00 takes 0x3000 bytes of
// pool 5 for the voice command list (lbl_71011CB0F0: 512 items; AK_Success or the init stops), fn_7100A21C80 clears
// g_lengineVoicesNotConnected and terms that list (fn_7100A21CA0 = its AkStatePoolList<TUnk_A21EE0Item, 5>::Term()).
AKRESULT fn_7100A21C00();
void fn_7100A21C80();

// What a worker of the pool runs on (0x10 bytes on the worker's stack): its job type and the job it works until
// (-1: until no job of its type is left). Role names (inferred); the names are not the original's.
struct TUnk_A20080Worker {
    AkUInt32 m_uJobType;  // +0x0
    AkJob m_untilJob;     // +0x8
};
// Runs the pool's jobs of io_pWorker's type (0x828 bytes, not written; fn_7100A20010 and fn_7100A219C0 call it).
void fn_7100A20080(TUnk_A20080Worker* io_pWorker);
// The worker function fn_7100A20A00 hands the platform's worker request callback (runs the jobs of in_uJobType).
void fn_7100A20010(AkUInt32 in_uJobType);
// Empty functions with no caller or pointer found (between AkJobResult's members and fn_7100A21C00).
void fn_7100A21BE0();
void fn_7100A21BF0();

class TUnk_E5F358;   // unit_7100ABA820.h
class TUnk_E5F250;   // unit_7100AB7B20.h
class TUnk_E601B8;   // unit_7100ACD620.h
class TUnk_E60148;   // unit_7100ACD620.h
struct TUnk_A3FA40;  // unit_7100ABA820.h
class TUnk_A2AB10;   // below

// An input of a mixing node (TUnk_E5F250's m_pInputs list): defined in unit_7100A276B0.h, which holds its entries.
class TUnk_A29DC0;

// Two float matrices of in_uNumOut rows of in_uNumIn values (rows padded to 4 floats) in one pool-5 block: m_pFirst
// is the block, m_pSecond its second half (inferred a previous/next speaker-volume matrix pair; fn_7100A2A600's
// callers fn_7100AB9020/AB9360/AB9860/AB9A80, fn_7100A2A6A0's fn_7100A29700/A29980/A29CC0/A2A3C0/A2A4A0 hold
// it as a member). The names are not the original's.
class TUnk_A2A600 {
public:
    // Reallocates for in_uNumOut x in_uNumIn when the size changes: AK_Success, or AK_Fail when the pool has no room.
    AKRESULT fn_7100A2A600(AkUInt32 in_uNumOut, AkUInt32 in_uNumIn);
    // Frees the block; everything null.
    void fn_7100A2A6A0();

    void* m_pBuffer;      // +0x0 (pool 5)
    AkUInt32 m_uSize;     // +0x8: bytes of both matrices
    float* m_pFirst;      // +0x10 (== m_pBuffer)
    float* m_pSecond;     // +0x18 (the block's second half)
};

class TUnk_A70410;  // unit_71009F6DB0.h
// The bus a handle is on (unit_71009F7060.h; its slots 64..66 and 90 are called here).
class TUnk_E59980;
struct TUnk_A0B8D0;         // unit_7100A02D00.h (the entry list fn_7100A6D000 hands out)
struct TUnk_A4AA70Result;  // unit_7100A48490.h

// A mixing node's member at +0x68 (TUnk_E5F2D0; destroyed by fn_7100A2A770): a handle on a bus (+0, null when none;
// TUnk_E59980: fn_7100A2AB10 calls its slot 90, the type slot TUnk_E59408 answers 2 in) and the game object its slots
// 64..66 get beside their own arguments (+0x10). Lead (inferred, not applied): the SDK's CAkBusCtx. Named after its
// accessor; the names are not the original's.
class TUnk_A2AB10 {
public:
    // fn_7100A2A6E0: all null (out of line; fn_7100A2A8B0 tail-calls it for its by-value result).
    TUnk_A2AB10();
    // fn_7100A2A6F0: a device and an object (counted; fn_7100A2A8B0 tail-calls it for its by-value result).
    TUnk_A2AB10(TUnk_E59980* in_pDevice, TUnk_A70410* in_pGameObj);
    // fn_7100A2A730: a key with only the id set (fn_7100A9B3A0's lookups; role inferred).
    explicit TUnk_A2AB10(AkUInt64 in_idDevice);
    // fn_7100A2A740: takes io_other's device, id and object and leaves io_other empty (a move).
    TUnk_A2AB10(TUnk_A2AB10& io_other);
    ~TUnk_A2AB10();  // fn_7100A2A770 (out of line: the node's destructor calls it)
    // fn_7100A2A800: a handle on in_pDevice for the object with id in_id: in_pGameObj when it has that id, else the
    // registry's (g_pObjectRegistry) object for it. Static: the first argument is the object, not a handle.
    static TUnk_A2AB10 fn_7100A2A800(TUnk_A70410* in_pGameObj, TUnk_E59980* in_pDevice, AkUInt64 in_id);
    // A handle on the bus that mixes the bus's output bus (slot 36), with the same game object; empty without one.
    TUnk_A2AB10 fn_7100A2A8B0();
    // The bus id (its m_key; 0 without a bus; the mixing node's fn_7100AC1520 keeps it beside the game object id).
    AkUInt32 fn_7100A2A920();
    // The game object id of the attached object (+0x10, its +0x58), -1 without one (the mixing node's slot 2).
    AkUInt64 fn_7100A2A940();
    // Takes io_other's device, id and object (io_other is left empty) after releasing its own object: a move
    // assignment (placeholder name).
    TUnk_A2AB10& fn_7100A2A960(TUnk_A2AB10& io_other);
    // The device's channel configuration (empty without a device; fn_7100A9BD70 tests its type and channel count).
    AkChannelConfig fn_7100A2AA20();

    // The bus's slot 65 for the game object (null without a bus).
    TUnk_A0B8D0* fn_7100A2AA40();
    // The bus's slot 64 for effect in_uIndex and the game object; without a bus out_result is emptied.
    void fn_7100A2AA60(AkUInt32 in_uIndex, TUnk_A4AA70Result& out_result);
    // The bus's slot 66 for a plug-in media (the media id, -1 without a bus).
    void fn_7100A2AAE0(AkUInt32 in_uID, AkUInt32 in_uIndex, AkUInt32& out_uMediaID);
    // 1 when the bus's type (slot 90) is 2, else 0 (0 without a bus; the caller hands it out as a 16-bit value).
    AkUInt16 fn_7100A2AB10();
    // The output it is attached to (looked up in lbl_71011CB458's list; null when none).
    TUnk_A3FA40* fn_7100A3FA40();

    // The same device, id and object (fn_7100A9B3A0 looks a node up by it).
    bool operator==(const TUnk_A2AB10& in_other) const {
        return m_pDevice == in_other.m_pDevice && m_idDevice == in_other.m_idDevice &&
               m_pGameObj == in_other.m_pGameObj;
    }

    TUnk_E59980* m_pDevice;  // +0x0: the bus (the name is not the original's)
    // +0x8: the 64-bit id fn_7100A2A730 sets with a null device and object (role unproven; the name is not the
    // original's)
    AkUInt64 m_idDevice;
    // +0x10: the attached game object (fn_7100A2A940 answers its id; fn_7100A2A960 releases it; the name is not the
    // original's)
    TUnk_A70410* m_pGameObj;
};

// An open-addressing hash table of AkHashTable.cpp (fn_7100A2AB50 passes that file's path to the allocator): one block
// from an allocator holds the keys, the occupied flags (one byte per slot) and the values (m_uValueSize bytes each,
// m_uValueAlign aligned); m_uNumSlots is a power of two, m_uNumUsed counts the occupied slots. The bank manager's
// game-sync member (TUnk_A5B150, unit_7100A5A300.h) keeps three. Inferred: the SDK's AkHashTableBase; the names are
// not the original's.
template <typename TKey>
struct AkHashTableBase {
    AkHashTableBase() : m_pKeys(0), m_pbOccupied(0), m_pValues(0), m_uNumSlots(0), m_uNumUsed(0), m_uMemTag(0x1C) {}

    // The values as TValue (m_uValueSize bytes each; the role name is not the original's).
    template <typename TValue>
    TValue* Values() const {
        return reinterpret_cast<TValue*>(m_pValues);
    }
    // Calls in_func with the index of each occupied slot: the flags are read eight at a time as one 64-bit word and
    // its highest set byte is taken first (clz), so the slots of a word come in falling order. Inline; TUnk_A40B70's
    // walks expand it (the slot count and the flags are read once). Role inferred; the name is not the original's.
    template <typename F>
    void ForEachOccupied(F in_func) {
        AkUInt32 uNumSlots = m_uNumSlots;
        bool* pbOccupied = m_pbOccupied;
        for (AkUInt32 i = 0; i < uNumSlots; i += 8) {
            AkUInt64 uFlags = *reinterpret_cast<AkUInt64*>(pbOccupied + i);
            while (uFlags) {
                AkUInt32 uLead = __builtin_clzll(uFlags);
                in_func((i | 7) - uLead / 8);
                uFlags ^= 0x8000000000000000ULL >> uLead;
            }
        }
    }

    TKey* m_pKeys;           // +0x0: the block
    bool* m_pbOccupied;      // +0x8
    AkUInt8* m_pValues;      // +0x10
    AkUInt32 m_uNumSlots;    // +0x18
    AkUInt32 m_uNumUsed;     // +0x1C
    AkUInt16 m_uValueSize;   // +0x20
    AkUInt16 m_uValueAlign;  // +0x22
    // +0x24: 28 on construction and set-up; fn_7100A2ACB0 grows the table once m_uNumUsed + 1 reaches
    // m_uNumSlots * this / 32, so it reads as the maximum load in 32ths (the name predates that reading).
    AkUInt32 m_uMemTag;
};

// Sets a table up (no block for a reserve of 0): AK_Success, AK_InsufficientMemory without a block.
AKRESULT fn_7100A2AB50(AkHashTableBase<AkUInt32>* io_pTable, AK::IAkPluginMemAlloc* in_pAlloc, AkUInt32 in_uReserve,
                       AkUInt32 in_uValueSize, AkUInt32 in_uValueAlign);
// Gives the block back to the allocator (nothing for a table without one).
void fn_7100A2AC60(AkHashTableBase<AkUInt32>* io_pTable, AK::IAkPluginMemAlloc* in_pAlloc);
// Moves the entries into a block twice the size (2 slots for an empty table): the new slot count, -1 without a block.
AkInt32 fn_7100A2AD40(AkHashTableBase<AkUInt32>* io_pTable, AK::IAkPluginMemAlloc* in_pAlloc);
// Inserts in_key (robin-hood order, shifting the following run) and answers its slot (not written).
AkInt32 fn_7100A2AEA0(AkHashTableBase<AkUInt32>* io_pTable, AkUInt32 in_key);
// Inserts in_key (growing the table through fn_7100A2AD40 when it is full) and answers its value, null without memory
// (not written). TUnk_A29DC0's table keeps 4-byte values (entry indices), hence the value type.
AkUInt32* fn_7100A2ACB0(AkHashTableBase<AkUInt32>* io_pTable, AK::IAkPluginMemAlloc* in_pAlloc, AkUInt32 in_key);
// Empties slot in_uIndex and moves the following entries of its run back (backward-shift deletion).
bool fn_7100A2B060(AkHashTableBase<AkUInt32>* io_pTable, AkUInt32 in_uIndex);

// The 0x78-byte object the plug-in services' entry fn_7100A58F80 allocates from pool 6 and wraps
// (TUnk_E5CCD0 in AkPluginServices.h): constructor fn_7100A40B70, set-up fn_7100A40BA0 (AK_Success = 1 when
// ready), tear-down fn_7100A40C20, which the destructor runs again. Named after its constructor (no vtable).
// Three tables of 64-bit keys with 0xB0-byte values, set up through fn_7100A2B210 from g_pool6PluginAlloc (the
// constructor is AkHashTableBase's: zeroes and the 0x1C tag; the names are not the original's).
class TUnk_A40B70 {
public:
    TUnk_A40B70();
    ~TUnk_A40B70() { fn_7100A40C20(); }

    unsigned int fn_7100A40BA0();
    void fn_7100A40C20();
    void fn_7100A40F40();

    AkHashTableBase<AkUInt64> m_tableA;  // +0x0
    AkHashTableBase<AkUInt64> m_tableB;  // +0x28
    AkHashTableBase<AkUInt64> m_tableC;  // +0x50
};

// Hands out the values of a TUnk_A40B70 table (0xB0-byte TUnk_ABF600Record) as audio objects: each value's buffer
// and the value, in slot order of ForEachOccupied (the plug-in services' fn_7100A591E0 / fn_7100A59680 set
// io_pObjects->uNumObjects to the table's count first and call it when that is not 0; role inferred).
struct TUnk_ABDE80Objects;  // unit_7100A9FDC0.h
void fn_7100A40DE0(AkHashTableBase<AkUInt64>* in_pTable, TUnk_ABDE80Objects* io_pObjects);

// Queues an action for a voice (4 after its loop count drops to 1, 5 after a seek request; unit_7100A1F7E0).
// Placeholder; inferred: the SDK's lower-engine command queue.
class TUnk_E5BE80;
AKRESULT fn_7100A21EE0(AkUInt32 in_eAction, TUnk_E5BE80* in_pVoice);
// A queued voice command (an item of the list at lbl_71011CB0F0, AkStatePoolList<TUnk_A21EE0Item, 5>, file-local to
// unit_7100A1F7E0): the voice, the lower engine's sync count when it was queued, the action and a flag fn_7100A21EE0
// clears. Role names (inferred the SDK's CAkLEngineCmds command); the names are not the original's.
struct TUnk_A21EE0Item {
    TUnk_E5BE80* m_pVoice;  // +0x0
    AkUInt32 m_uSyncCount;  // +0x8
    AkUInt16 m_eAction : 8;  // +0xC
    AkUInt16 m_bFlag : 1;    // cleared when queued (role unproven)
};
// Starts the command's voice in the lower engine (unit_7100A987D0, not written: takes a 0x150-byte TUnk_E5F870 from
// pool 5 and adds it to g_lengineVoices); fn_7100A22000 keeps the command when it answers AK_Success (role inferred).
AKRESULT fn_7100A9B120(TUnk_A21EE0Item* in_pCmd);
// Drops every queued command of in_pVoice (lbl_71011CB0F0; role inferred).
void fn_7100A21DE0(TUnk_E5BE80* in_pVoice);


// lbl_71011CB118: set by fn_7100A21EE0 when it queues action 0 or 1 (proposed name, role unproven).
extern bool g_bVoiceCmdQueueFull;
// Runs the queued voice commands (lbl_71011CB0F0); fn_7100A21FD0 does it when g_bVoiceCmdQueueFull is set, then
// fn_7100A221E0 (role unproven).
void fn_7100A22000();
void fn_7100A21FD0();
// Runs the voice commands queued at lbl_71011CB0F0 (0x344 bytes, not written; role unproven).
void fn_7100A221E0();

// Takes a pool slot for a job whose work object takes in_uSize bytes aligned to in_uAlign: the slot keeps the block
// (out_ppMem) and in_pszName, out_pJob gets its handle (callers name the jobs "CAkAudioMgr::BeginPerform" etc.).
void fn_7100A208C0(void** out_ppMem, AkJob* out_pJob, AkUInt32 in_uSize, AkUInt32 in_uAlign, const char* in_pszName,
                   AkUInt32 in_uArg, AkUInt32 in_uType);

// A job's work object (no RTTI; its tables lbl_7100E58298.. hold the run slot, the destructor fn_71009E44C0 every
// work object shares, and a deleting destructor). The slot is named after the first table's overrider; the names are
// not the original's.
class TUnk_9E44C0 {
public:
    virtual AkJobResult fn_71009E3EF0() = 0;  // does the work, answers its result
    virtual ~TUnk_9E44C0() {}
};

// The work object around a callable (a lambda): fn_71009E3EF0 calls it. Named after the base; the name is not the
// original's.
template <typename F>
class TUnk_9E44C0Job : public TUnk_9E44C0 {
public:
    explicit TUnk_9E44C0Job(const F& in_func) : m_func(in_func) {}
    AkJobResult fn_71009E3EF0() override { return m_func(); }

private:
    F m_func;
};

// Makes a job of in_func named in_pszName: its work object goes in the block the slot keeps (type 1). The name is
// not the original's.
template <typename F>
AkJob AkJobResult::AkMakeJob(F in_func, const char* in_pszName) {
    AkJob job;
    void* pMem;
    fn_7100A208C0(&pMem, &job, sizeof(TUnk_9E44C0Job<F>), alignof(TUnk_9E44C0Job<F>), in_pszName, 0, 1);
    if (pMem) {
        new (pMem) TUnk_9E44C0Job<F>(in_func);
    }
    return job;
}

// The name is not the original's.
template <typename F>
AkJobResult AkJobResult::AkMakeJobAfter(F in_func, const char* in_pszName) const {
    AkJob job = AkMakeJob(in_func, in_pszName);
    return AkJobResult(static_cast<AkJob&&>(job), 1, m_handle);
}


// AkMakeJob with the slot argument in_uArg (the name is not the original's).
template <typename F>
AkJob AkJobResult::AkMakeJob(F in_func, const char* in_pszName, AkUInt32 in_uArg) {
    AkJob job;
    void* pMem;
    fn_7100A208C0(&pMem, &job, sizeof(TUnk_9E44C0Job<F>), alignof(TUnk_9E44C0Job<F>), in_pszName, in_uArg, 1);
    if (pMem) {
        new (pMem) TUnk_9E44C0Job<F>(in_func);
    }
    return job;
}

// The name is not the original's.
template <typename F>
AkJobResult AkJobResult::AkMakeJobAfter(F in_func, const char* in_pszName, AkUInt32 in_uArg) const {
    AkJob job = AkMakeJob(in_func, in_pszName, in_uArg);
    return AkJobResult(static_cast<AkJob&&>(job), 1, m_handle);
}

// The name is not the original's.
template <typename F>
AkJobResult AkJobResult::AkMakeJobNow(F in_func, const char* in_pszName) {
    AkJob job = AkMakeJob(in_func, in_pszName);
    return AkJobResult(static_cast<AkJob&&>(job), 1);
}

// The name is not the original's.
template <typename F>
AkJobResult AkJobResult::AkMakeJobNow(F in_func, const char* in_pszName, AkUInt32 in_uArg) {
    AkJob job = AkMakeJob(in_func, in_pszName, in_uArg);
    return AkJobResult(static_cast<AkJob&&>(job), 1);
}

// Called first by fn_7100A9DE40 each frame with g_uNumSamplesPerFrame (not written; role unproven).
void fn_7100A22540(AkUInt32 in_uNumSamples);
// lbl_71011CB218: the audio manager's buffer tick of the last sink starvation the "CAkLEngine::SoftwarePerformEpilogue"
// job noted (0 before any; inferred the SDK's CAkLEngine::m_uLastStarvationTime; proposed name).
extern AkUInt32 g_uLastStarvationTick;

#endif
