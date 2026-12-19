#ifndef AK_SOUNDENGINE_UNIT_7100B66060_H
#define AK_SOUNDENGINE_UNIT_7100B66060_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "AK/SoundEngine/unit_7100195770.h"
#include "AK/Tools/Common/AkLock.h"
#include <stdlib.h>

// The SDK's forced inlining (inferred AkForceInline; as in unit_7100A61E00.h).
#ifndef AkForceInline
#define AkForceInline inline __attribute__((always_inline))
#endif
#include "unit_710096A780.h"

// Wwise 2024.1 default stream manager, its streams (split unit unit_7100B66060; no symbols, no RTTI). The classes read
// like the SDK's sample stream manager (AkDeviceBase.h: CAkStmTask, CAkStdStmBase, CAkAutoStmBase); the interface
// slots of their second bases line up with the SDK's public AK::IAkStdStream (IAkStreamMgr.h): two destructors, then
// Destroy, GetInfo, GetFileDescriptor, SetStreamName, GetBlockSize, Read, Write, GetPosition, SetPosition, Cancel,
// GetData, GetStatus, WaitForPendingOperation. These are inferences from the code; the names below are placeholders.

// A stream's state (inferred AkStmStatus: idle, completed, pending, cancelled, error).
enum TUnk_StmStatus {
    TUnk_StmStatusIdle = 0,
    TUnk_StmStatusCompleted = 1,
    TUnk_StmStatusPending = 2,
    TUnk_StmStatusCancelled = 3,
    TUnk_StmStatusError = 4,
};

// Where a stream position counts from (inferred AkMoveMethod: begin, current, end).
enum TUnk_MoveMethod {
    TUnk_MoveBegin = 0,
    TUnk_MoveCurrent = 1,
    TUnk_MoveEnd = 2,
};

// What GetInfo fills (inferred AkStreamInfo; the names are not the original's).
struct TUnk_StreamInfo {
    AkDeviceID m_deviceId;
    const char* m_name;
    AkUInt64 m_size;
    bool m_isOpen;
    bool m_isLanguageSpecific;
};

class TUnk_E61378;
struct TUnk_MemBlock;
struct TUnk_LowLevelTransfer;
struct TUnk_StmMemView;

// The I/O memory's free blocks, linked through their m_nextFree (inferred AkListBare with count and last policies;
// the policies' members come first, as in TUnk_StmMemViewList). The names are not the original's.
struct TUnk_MemBlockList {
    AkUInt32 m_count = 0;
    TUnk_MemBlock* m_last = nullptr;
    TUnk_MemBlock* m_first = nullptr;

    // appends a block (defined after TUnk_MemBlock)
    void addLast(TUnk_MemBlock* block);
    // takes the first block out (defined after TUnk_MemBlock)
    void removeFirst();
    // empties the list without freeing its blocks (inferred Term)
    void term() {
        m_count = 0;
        m_last = nullptr;
        m_first = nullptr;
    }
};

// An array of blocks in pool 7 (items, length, reserved; inferred AkArray<AkMemBlock*> with a pool-7 allocator).
// The names are not the original's.
struct TUnk_MemBlockArray {
    // grows the reserve by growBy: realloc when there are items, else a new array (inferred AkArray::GrowArray)
    bool growArray(AkUInt32 growBy) {
        AkUInt32 newReserve = m_reserved + growBy;
        TUnk_MemBlock** newItems;
        size_t count = m_length;
        if (m_items) {
            newItems = static_cast<TUnk_MemBlock**>(fn_710096C390(7, m_items, sizeof(TUnk_MemBlock*) * newReserve));
            if (!newItems)
                return false;
        } else {
            newItems = static_cast<TUnk_MemBlock**>(fn_710096C370(7, sizeof(TUnk_MemBlock*) * newReserve));
            if (!newItems)
                return false;
            if (m_items && m_items != newItems) {
                for (size_t i = 0; i < count; ++i) {
                    AkPlacementNew(newItems + i) TUnk_MemBlock*;
                    newItems[i] = m_items[i];
                }
                fn_710096C3B0(7, m_items);
            }
        }
        m_items = newItems;
        m_reserved = newReserve;
        return true;
    }
    // makes room for count items (inferred AkArray::Reserve)
    AKRESULT reserve(AkUInt32 count) {
        if (count <= m_reserved)
            return AK_Success;
        return growArray(count - m_reserved) ? AK_Success : AK_InsufficientMemory;
    }
    // takes the item at index out, moving the later ones down (inferred AkArray::Erase; defined in
    // unit_7100B66060.cpp)
    void erase(AkUInt32 index);
    // frees the items (inferred AkArray::Term)
    void term() {
        if (m_items) {
            m_length = 0;
            fn_710096C3B0(7, m_items);
            m_items = nullptr;
            m_reserved = 0;
        }
    }

    TUnk_MemBlock** m_items = nullptr;
    AkUInt32 m_length = 0;
    AkUInt32 m_reserved = 0;
};

// A free chunk of the I/O memory's heap: its link only, written into the chunk itself. The name is not the original's.
struct TUnk_HeapChunk {
    TUnk_HeapChunk() : m_next(nullptr) {}

    TUnk_HeapChunk* m_next;
};

// A list of free heap chunks of one size class (count, last, first; inferred AkListBare with count and last
// policies). The names are not the original's.
struct TUnk_HeapChunkList {
    AkUInt32 m_count = 0;
    TUnk_HeapChunk* m_last = nullptr;
    TUnk_HeapChunk* m_first = nullptr;

    void addFirst(TUnk_HeapChunk* chunk) {
        if (m_first == nullptr) {
            m_first = chunk;
            m_last = chunk;
            chunk->m_next = nullptr;
        } else {
            chunk->m_next = m_first;
            m_first = chunk;
        }
        m_count++;
    }
};

// The I/O memory's heap (at +0x38 of TUnk_E617B8, 0x320 bytes): power-of-two size classes of the block size, from
// the alignment up (a buddy allocator, by its init fn_7100B69EE0 and free fn_7100B6AFA0). No vtable, no symbols;
// the names are not the original's.
class TUnk_B69EE0 {
public:
    // sets the heap up over in_memory, or memory it allocates (pool in_poolAttributes | 8) when that is null; every
    // block goes in the largest size class. 31 (AK_InvalidParameter) for a block size that is not a power of two, an
    // alignment with more than one bit, more than 32 size classes or less memory than a block; 52 when the
    // allocation fails (fn_7100B69EE0; inferred Init)
    AKRESULT fn_7100B69EE0(AkUInt32 size, AkUInt32 blockSize, AkUInt32 alignment, AkUInt32 poolAttributes,
                           void* memory);
    // gives the memory at offset (size bytes) back, merging free neighbours (fn_7100B6AFA0, unit_7100B6A800's
    // range; inferred Free)
    void fn_7100B6AFA0(AkUInt32 offset, AkUInt32 size);
    // memory for size bytes (a multiple of the alignment), null when no chunk is free (fn_7100B6AE60,
    // unit_7100B6A800's range; inferred Alloc)
    AkUInt8* fn_7100B6AE60(AkUInt32 size);
    // memory for size bytes, null for 0 or more than a block (inferred)
    AkUInt8* alloc(AkUInt32 size) {
        if (size == 0 || size > m_blockSize)
            return nullptr;
        return fn_7100B6AE60(size);
    }
    // frees the memory the heap allocated itself (inferred Term)
    void term() {
        if (m_memory && m_poolId != -1) {
            fn_710096C3B0(m_poolId, m_memory);
            m_memory = nullptr;
        }
    }
    // the bits a size class index of x takes: log2 of x rounded up (0 for 1)
    static AkUInt32 log2Ceil(AkUInt32 x) {
        AkUInt32 bits = 0;
        for (AkUInt32 n = x - 1; n != 0; n >>= 1)
            bits++;
        return bits;
    }
    // where a block's data sits in the heap's memory
    AkUInt32 offsetOf(const AkUInt8* data) const { return data - m_memory; }

    TUnk_HeapChunkList m_sizeClasses[32];
    AkUInt8* m_memory = nullptr;  // +0x300
    AkUInt32 m_size = 0;          // +0x308: the memory size, a multiple of the block size
    AkUInt32 m_blockSize = 0;     // +0x30C
    AkUInt32 m_alignment = 0;     // +0x310
    AkUInt32 m_alignmentShift = 0;  // +0x314: log2 of the alignment (rounded up)
    AkUInt32 m_sizeClassCount = 0;  // +0x318
    AkInt32 m_poolId = -1;          // +0x31C: -1 when the memory is the caller's
};

// The device's I/O memory: its blocks and their lists (vtable lbl_7100E617B8: its destructors only; 0x368 bytes,
// the device holds it at +0x2A8; constructor fn_7100B69AF0; inferred CAkIOMemMgr). The names are not the original's.
class TUnk_E617F8;

class TUnk_E617B8 {
public:
    // fn_7100B69AF0 (the device's constructor builds its m_ioMemory with it)
    TUnk_E617B8();
    // fn_7100B69C70 (D2; its D0 is fn_7100B69C90)
    virtual ~TUnk_E617B8();

    // sets the memory up from the device's settings; the device passes itself, kept at +0x360 (inferred Init; the
    // role of the second argument is unproven)
    AKRESULT fn_7100B69CC0(const TUnk_DeviceSettings& settings, TUnk_E617F8* ioThread);
    // frees what fn_7100B69CC0 set up (fn_7100B6A0A0, unit_7100B66060's range; the device's fn_7100B65140 calls it
    // after stopping the I/O thread; inferred Term)
    void fn_7100B6A0A0();
    // drops a reference to a block; the last one gives it back: a cached block to the free list, any other one is
    // destroyed. Returns the references left (inferred ReleaseBlock)
    AkUInt32 fn_7100B6A1B0(TUnk_MemBlock* block);
    // a new block (pool 7, 0x30 bytes) over the data of a block whose transfer is still running; null when out of
    // memory (inferred CloneTempBlock)
    void fn_7100B6ADC0(TUnk_MemBlock* block, TUnk_MemBlock*& clone);
    // frees a block fn_7100B6ADC0 made: one that is not the stream's own block (baseBlock) goes back to pool 7
    // (TUnk_E613F8::fn_7100B67530 passes the stream's +0x90; inferred DestroyTempBlock)
    void fn_7100B6AE30(TUnk_MemBlock* baseBlock, TUnk_MemBlock* block);
    // hands a block whose transfer ended (cancelled or failed) back to the cache (fn_7100B6A500, unit_7100B66060's
    // range; TUnk_DeferredTransfer::fn_7100B6B540 and TUnk_LowLevelTransfer::fn_7100B6B5E0 call it for a block with
    // a cache id; inferred UntagBlock)
    void fn_7100B6A500(TUnk_MemBlock* block);
    // looks a cached file's data up (cache id, position, buffer size, alignment, end of file): the block holding it
    // (null for none) and the offset of the data in it; may shorten size (0x1F0 bytes; inferred GetCachedBlock)
    AkUInt32 fn_7100B6A600(AkInt64 cacheId, AkUInt64 position, AkUInt32 bufferSize, AkUInt32 alignment,
                           bool endOfFile, AkUInt32& size, TUnk_MemBlock*& block);
    // a free block of at least size bytes at the alignment, null when there is none (0x250 bytes; inferred
    // GetOldestFreeBlock)
    void fn_7100B6A2A0(AkUInt32 size, AkUInt32 alignment, TUnk_MemBlock*& block);
    // ties a block to the low-level transfer that fills it and to the file data (cache id, position, size) it
    // will hold (0x53C bytes; inferred TagBlock)
    void fn_7100B6A880(TUnk_MemBlock* block, TUnk_LowLevelTransfer* transfer, AkInt64 cacheId, AkUInt64 position,
                       AkUInt32 size);

    // destroys a block nobody holds: its memory back to the heap, the block to pool 7
    void destroyBlock(TUnk_MemBlock* block);
    // a new block of allocSize bytes from the heap, holding size bytes; null when out of memory
    TUnk_MemBlock* newBlock(AkUInt32 size, AkUInt32 allocSize);

    TUnk_MemBlockList m_freeBlocks;  // +0x8
    // +0x20: grows by a cached block's available size when it goes back to the free list (role unproven)
    AkUInt32 m_cachedSize = 0;
    // +0x24: shrinks by a block's buffer size when the block is destroyed (role unproven)
    AkUInt32 m_allocatedSize = 0;
    // +0x28: the blocks holding cached file data, sorted by cache id, position and data (inferred AkArray
    // m_arTaggedBlocks: items, length, reserved)
    TUnk_MemBlockArray m_taggedBlocks;
    TUnk_B69EE0 m_heap;  // +0x38
    // +0x358: set by fn_7100B69CC0; the automatic streams look the cache up only when it is set (role inferred, the
    // name is not the original's)
    bool m_cachingEnabled = false;
    TUnk_E617F8* m_ioThread;  // +0x360: fn_7100B69CC0's second argument
};

struct TUnk_DeviceSettings;
class TUnk_DeferredTransfer;
class TUnk_E61558;
struct TUnk_LowLevelTransfer;

// A device's tasks of one kind, linked through their m_nextTask (inferred AkListBareLight). The name is not the
// original's.
struct TUnk_StmTaskList {
    // pushes a task in front (inferred AkListBareLight::AddFirst; defined after TUnk_E61378)
    void addFirst(TUnk_E61378* task);
    // takes a task out, given the one before it (null for the first) (inferred AkListBareLight's Erase)
    void erase(TUnk_E61378* task, TUnk_E61378* prev);
    // drops every task (inferred AkListBareLight::Term)
    void term() { m_first = nullptr; }
    // takes a task out when it is in the list (inferred AkListBareLight::Remove; defined after TUnk_E61378)
    void remove(TUnk_E61378* task);

    TUnk_E61378* m_first = nullptr;
};

// A streaming device (base vtable lbl_7100E61320, set by its constructor fn_7100B64F90; 0x630 bytes: the one device
// AK::StreamMgr::CreateDevice (fn_7100B60F60) makes, TUnk_E60C78, adds its fields from +0x630; inferred
// CAkDeviceBase). Abstract (slots 2 and 7 are pure; its D0 fn_7100B65060 traps). Only what the streams read is laid
// out; the names are not the original's.
// A thread's settings on this platform (inferred AkThreadProperties; the names are not the original's). Moved here
// from unit_7100B60DF0.h: the I/O thread keeps a copy.
struct TUnk_ThreadProperties {
    int m_priority;            // 15 by default
    size_t m_stackSize;        // 0x20000 by default
    int m_idealCore;           // -1 by default (any core)
    AkUInt64 m_affinityMask;   // 0x3F by default
};

// A thread of the sound engine on this platform (0x1D8 bytes; inferred the SDK's AkThread: the NintendoSDK thread,
// its stack from aligned_alloc and the stack's size). The names are not the original's.
struct TUnk_ThreadHandle {
    // no thread yet / a live one: the thread's state is cleared, then tested (inferred AkClearThread/AkIsValidThread)
    void Clear() { m_thread._state = 0; }
    bool IsValid() const { return m_thread._state != 0; }
    // creates and starts the thread on a stack of the settings' size (inferred AkCreateThread, forced inline: inlined
    // into its one caller with its early returns); on failure the thread stays invalid
    AkForceInline void Create(nn::os::ThreadFunction in_routine, void* in_pParam, const TUnk_ThreadProperties& in_properties,
                const char* in_szName) {
        m_pStack = aligned_alloc(0x1000, in_properties.m_stackSize);
        if (!m_pStack)
            return;
        m_uStackSize = in_properties.m_stackSize;
        if (nn::os::CreateThread(&m_thread, in_routine, in_pParam, m_pStack, m_uStackSize, in_properties.m_priority)
                .IsFailure()) {
            free(m_pStack);
            m_pStack = nullptr;
            return;
        }
        nn::os::SetThreadName(&m_thread, in_szName);
        nn::os::SetThreadCoreMask(&m_thread, in_properties.m_idealCore, in_properties.m_affinityMask);
        nn::os::StartThread(&m_thread);
    }
    // waits until the thread ends (inferred AkWaitForSingleThread)
    void Wait() { nn::os::WaitThread(&m_thread); }
    // destroys the thread and frees its stack (inferred AkCloseThread)
    void Close() {
        nn::os::DestroyThread(&m_thread);
        free(m_pStack);
        m_pStack = nullptr;
    }

    nn::os::ThreadType m_thread;
    void* m_pStack = nullptr;    // +0x1C0
    AkUInt8 pad_1C8[0x8];
    AkUInt32 m_uStackSize = 0;   // +0x1D0
};

// A condition variable set up and torn down with its owner (role name, not the original's; the I/O thread base's
// constructor and destructor initialize and finalize its two in member order).
struct TUnk_ConditionVariable {
    TUnk_ConditionVariable() { nn::os::InitializeConditionVariable(&m_cond); }
    ~TUnk_ConditionVariable() { nn::os::FinalizeConditionVariable(&m_cond); }
    void Signal() { nn::os::SignalConditionVariable(&m_cond); }
    void Broadcast() { nn::os::BroadcastConditionVariable(&m_cond); }
    void Wait(CAkLock& in_lock) { nn::os::WaitConditionVariable(&m_cond, in_lock.GetMutex()); }

    nn::os::ConditionVariableType m_cond;
};

// The streaming device's I/O thread base (vtable lbl_7100E617F8: two destructors and three pure slots; 0x270 bytes;
// constructor fn_7100B6B7E0, destructor fn_7100B6B880, its D0 fn_7100B6B8D0 traps: abstract; all in
// unit_7100B6A800). It reads like the SDK's CAkIOThread (the thread is named "AK::IOThread"): counts of the streams
// that wait for I/O under m_lockScheduling, the I/O thread waits on m_ioReady until there is work. Role names, not
// the original's.
class TUnk_E617F8 {
public:
    TUnk_E617F8();
    virtual ~TUnk_E617F8();
    // slot 2: one scheduling pass of the I/O thread (TUnk_E60C78's fn_7100B62BE0; inferred PerformIO)
    virtual void fn_7100B62BE0() = 0;
    // slot 3: walks the device's two stream lists at the current tick; the I/O thread's routine ends once it answers
    // true (tested as a bool there)
    virtual bool fn_7100B653E0() = 0;
    // slot 4: stores the current tick
    virtual void fn_7100B656D0() = 0;

    // counts a stream that waits to be scheduled (+0x210, under the lock at +0x1E8), signals the I/O thread
    void fn_7100B6BB30();
    // uncounts it again
    void fn_7100B6BB90();
    // counts an automatic stream that waits to be scheduled (fn_7100B6BB30's automatic version)
    void fn_7100B6BBD0();
    // uncounts a stream at +0x214 (an automatic stream's version of fn_7100B6BB90)
    void fn_7100B6BC40();
    // wakes the I/O thread when it waits for memory (m_bWaitForMemory), clearing the flag
    void fn_7100B6BC80();
    // the I/O thread waits for memory (sets m_bWaitForMemory)
    void fn_7100B6BCA0();
    // counts / uncounts an I/O transfer in flight (+0x21C)
    void fn_7100B6BCB0();
    void fn_7100B6BCF0();
    // the transfers in flight, read under m_lockScheduling
    AkUInt32 fn_7100B6BD40();
    // waits under m_lockTasks until the task's I/O has ended (its m_ioStartTick is 0)
    void fn_7100B6BD80(TUnk_E61378* task);
    // signals the task's waiters (+0x240, under the lock at +0x220)
    void fn_7100B6BDD0(TUnk_E61378* task);
    // The I/O thread's routine (its argument is the base; inferred IOSchedThread): runs slot 2 whenever a stream waits
    // and the I/O in flight is below m_uMaxConcurrentIO; once stopped, until slot 3 answers true, sleeping 1 ms between.
    static void fn_7100B6B9E0(TUnk_E617F8* in_pThis);
    // Starts the I/O thread (inferred Init): keeps the thread settings, sets m_bRunning and, only when startIoThread is
    // set, creates "AK::IOThread" running fn_7100B6B9E0; AK_Fail when the thread could not be created
    AKRESULT fn_7100B6B8E0(const TUnk_ThreadProperties& in_threadProperties, bool startIoThread);
    // Stops the I/O thread (inferred Term): clears m_bRunning under m_lockScheduling, wakes the thread, waits for it
    // and destroys it
    void fn_7100B6BAD0();

    // +0x8: the I/O thread waits while m_uIOInFlight reaches it (inferred the device's maximum of concurrent I/O)
    AkUInt32 m_uMaxConcurrentIO;
    AkUInt8 pad_C[0x4];
    TUnk_ThreadHandle m_ioThread;  // +0x10
    CAkLock m_lockScheduling;  // +0x1E8: guards the waiting-stream counts and the automatic streams' buffers
    TUnk_ConditionVariable m_ioReady;  // +0x208: the I/O thread waits on it under m_lockScheduling
    AkUInt32 m_uPendingStdStms = 0;   // +0x210
    AkUInt32 m_uPendingAutoStms = 0;  // +0x214
    bool m_bWaitForMemory = false;    // +0x218
    AkUInt32 m_uIOInFlight = 0;       // +0x21C
    // +0x220: guards the task list the I/O thread works on (the name is not the original's)
    CAkLock m_lockTasks;
    // +0x240: broadcast when a task's I/O ends (fn_7100B6BDD0), waited for under m_lockTasks (fn_7100B6BD80); the
    // name is not the original's
    TUnk_ConditionVariable m_taskDone;
    TUnk_ThreadProperties m_threadProperties;  // +0x248
    bool m_bRunning;  // +0x268: the I/O thread runs while it is set
};

class TUnk_E61320 : public TUnk_E617F8 {
public:
    // the low-level IO hook the device opens its files with (stored at +0x610)
    TUnk_E61320(TUnk_E1FBC8* lowLevelHook);
    // fn_7100B65010: the I/O memory's destructor, the task lists' lock's, then the I/O thread base's (key function)
    virtual ~TUnk_E61320();
    // slot 3: walks the device's two stream lists (+0x278, +0x280) at the current tick
    bool fn_7100B653E0() override;
    // slot 4: stores the current tick (m_time)
    void fn_7100B656D0() override;
    // slot 5: checks the settings, takes the granularity, buffer length and id, sets up the I/O memory and the I/O
    // thread (started when the flag is set: "AK::IOThread") (inferred Init)
    virtual AKRESULT fn_7100B65070(const TUnk_DeviceSettings& settings, AkDeviceID deviceId, bool startIoThread);
    // slot 6: what the manager calls in place of delete (inferred Destroy)
    virtual void fn_7100B65140();
    // slot 7: a new transfer record (TUnk_E60C78's fn_7100B64640)
    virtual TUnk_DeferredTransfer* fn_7100B64640() = 0;
    // slot 8: runs a task's next transfer under m_lockScheduling
    virtual bool fn_7100B65FE0(TUnk_E61378* task);

    // pushes a task on the standard (+0x278) or automatic (+0x280) list by its kind (+0x74), makes itself the task's
    // device, counts it waiting; under the lock at +0x288 (fn_7100B65700; inferred AddTask)
    void fn_7100B65700(TUnk_E61378* task);
    // gives a view's block back to the I/O memory and frees the view
    void destroyView(TUnk_StmMemView* view);
    // the task to serve next and its deadline (ms), under m_lockTaskLists; null for none (inferred
    // SchedulerFindNextTask)
    TUnk_E61378* fn_7100B65AE0(AkReal32& deadline);
    // fn_7100B65AE0 while the I/O thread waits for memory: the standard task to serve next only (0x234 bytes; not
    // written yet; inferred ScheduleStdStmOnly)
    TUnk_E61378* fn_7100B65DA0(AkReal32& deadline);
    // fn_7100B65AE0 when no standard task is urgent: frees the automatic tasks that may be destroyed, totals their
    // virtual buffering (slot 10), weighs the caching streams against m_maxCachePinnedBytes (slots 9, 11, 12) and
    // stores the total in m_currentCachePinnedBytes; the automatic task to serve, null for none (0x264 bytes; not
    // written yet)
    TUnk_E61378* fn_7100B65860();
    // walks one task list, freeing its tasks that may be destroyed (pool 7) (inferred the SDK's cleanup of
    // destroyed streams)
    void fn_7100B65620(TUnk_StmTaskList& tasks);
    // one pass of fn_7100B653E0 over a task list: frees the tasks marked for destruction that may be destroyed
    // (pool 7), kills the others; true (and the list dropped) once it is empty
    bool clearTaskList(TUnk_StmTaskList& tasks);
    // a cached stream's new priority (0..100 is kept); a change restarts the caching of every automatic stream
    // (slot 11), under m_lockTaskLists (inferred UpdateCachingPriority; the stream manager's cache pin functions
    // fn_7100B61CA0, fn_7100B62100, fn_7100B62320 call it)
    void fn_7100B657E0(TUnk_E61558* stream, AkInt8 priority);

    AkInt64 m_time;  // the I/O thread's current tick (+0x270)
    TUnk_StmTaskList m_stdTasks;   // +0x278: the standard streams (fn_7100B65700 by the task's m_streamType)
    TUnk_StmTaskList m_autoTasks;  // +0x280: the automatic streams
    // +0x288: guards the task lists (the name is not the original's)
    CAkLock m_lockTaskLists;
    TUnk_E617B8 m_ioMemory;  // +0x2A8
    TUnk_E1FBC8* m_lowLevelHook;  // the low-level IO hook that opened the device's files (+0x610)
    AkUInt32 m_granularity;       // the device's transfer size (+0x618)
    AkReal32 m_targetBufferLength;  // +0x61C: ms of data an automatic stream buffers (inferred fTargetAutoStmBufferLength)
    AkDeviceID m_deviceId;  // +0x620
    // +0x624: the cache's limit of pinned bytes (Init copies the settings' m_maxCachePinnedBytes; -1 until then)
    AkUInt32 m_maxCachePinnedBytes = 0xFFFFFFFF;
    // +0x628: the bytes the cache has pinned (the cache-full test of fn_7100B624C0 subtracts it from the limit; the
    // name is not the original's)
    AkUInt32 m_currentCachePinnedBytes = 0;
    AkUInt8 pad_62C[0x4];
};

#ifndef AKASSERT
#define AKASSERT(Condition) ((void)0)
#endif

// The stream tasks' root (vtable lbl_7100E617D8: its two destructors only; constructor fn_7100B6B740, destructor
// fn_7100B6B760, both in unit_7100B6A800's range). The name is not the original's.
class TUnk_E617D8 {
public:
    TUnk_E617D8();
    // its body is an empty statement (the SDK's release AKASSERT, inferred): the vtable store stays
    virtual ~TUnk_E617D8();

    // records the calling thread as the one running the task's I/O (nn::os::GetCurrentThread)
    void fn_7100B6B7B0();

    // the thread running the task's I/O, null when none: TUnk_E617F8::fn_7100B6BD80 waits until fn_7100B6BDD0 clears
    // it (the name is not the original's)
    nn::os::ThreadType* m_pIOThread;
};

// A deferred file open's state (0x78 bytes, pool 7; constructor fn_7100B64E10, destructor fn_7100B64E50: it frees
// the copied file name; inferred the SDK's deferred open data): the open request with its own copies of the name
// and the flags. The names are not the original's.
class TUnk_DeferredOpenData : public TUnk_AsyncFileOpenData {
public:
    TUnk_DeferredOpenData();
    ~TUnk_DeferredOpenData();

    // copies the request: its mode, id and flags (into m_flagsCopy), and its name (pool 7); AK_InsufficientMemory
    // when the name's copy fails (fn_7100B64E90; inferred Init)
    AKRESULT fn_7100B64E90(const TUnk_FileOpenData& openData);

    TUnk_FileFlags m_flagsCopy;  // +0x40: what m_flags points to
    // +0x70: the device the file resolved to (fn_7100B66360 stores it before adding the task to that device);
    // AK_INVALID_DEVICE_ID until then
    AkDeviceID m_deviceId;
    bool m_byName : 1;            // +0x74 bit 0: the request named the file (m_fileName is the copy)
    bool m_languageSpecific : 1;  // bit 1: the flags' m_languageSpecific
};

// A stream task (vtable lbl_7100E61378; abstract; inferred CAkStmTask). The names are not the original's.
class TUnk_E61378 : public TUnk_E617D8 {
public:
    TUnk_E61378() {}
    virtual ~TUnk_E61378();

    // slot 2: whether the task may be destroyed: not while its deferred open runs (inferred CanBeDestroyed)
    virtual bool fn_7100B66500();
    // slot 3: fails the task (status error, result AK_Fail) (inferred Kill)
    virtual void fn_7100B67770() = 0;
    // slot 4: readies the task's next transfer: its record (null when there is none), the file, the device's
    // low-level transfer (null when an existing one already covers it: existing true), cacheOnly (inferred
    // PrepareTransfer; overriders in the device units, e.g. fn_7100B636E0)
    virtual TUnk_DeferredTransfer* fn_7100B636E0(TUnk_FileDesc*& fileDesc, TUnk_LowLevelTransfer*& lowLevelTransfer,
                                                 bool& existing, bool cacheOnly) = 0;
    // slot 5: the deferred open's end: the open request, its result (TUnk_E61558's override reads the request's flags)
    virtual void fn_7100B66D00(const TUnk_FileOpenData* openData, AKRESULT result) = 0;
    // slot 6: a transfer's end: its record (null for none), the I/O result, whether it went through a low-level
    // transfer (inferred Update; overriders in the device units, e.g. fn_7100B64700)
    virtual bool fn_7100B64700(TUnk_DeferredTransfer* transfer, AKRESULT result, bool requiredLowLevelTransfer) = 0;
    // slot 7: the deadline of the next transfer, in ms (inferred EffectiveDeadline)
    virtual AkReal32 fn_7100B674C0() = 0;
    // slots 8-13: defaults that do nothing (kept copies in unit_7100B62F00)
    // (the automatic streams' overriders show the arguments: slot 8 takes a size, slots 12 and 13 take one and
    // return one; inferred SetCachingBufferSize, GetNominalBuffering, GetVirtualBufferingSize, StartCaching,
    // StopCaching, ReleaseCachingBuffers)
    virtual void fn_7100B64990(AkUInt32 size) {}
    virtual AkUInt32 fn_7100B649A0() { return 0; }
    virtual AkUInt32 fn_7100B649B0() { return 0; }
    virtual void fn_7100B649C0() {}
    virtual AkUInt32 fn_7100B649D0(AkUInt32 size) { return 0; }
    virtual AkUInt32 fn_7100B649E0(AkUInt32 size) { return 0; }

    // copies the stream's name (at most 64 bytes: a longer one keeps its end behind "...") (inferred SetStreamName)
    AKRESULT fn_7100B66100(const char* name);
    // hands the deferred open's request out for a batch open, uncounting the task in the device (m_destroyState 1
    // meanwhile): AK_Success when there is one, else AK_Fail (m_destroyState 2)
    AKRESULT fn_7100B66760(TUnk_AsyncFileOpenData*& openData);
    // starts the task's deferred open: copies the request (pool 7; automaticStream goes into the copy's flags),
    // makes fn_7100B66350 its callback with the task as cookie, names the task after the file (its id when it has
    // no name), then hands it to its device (fn_7100B66360); sync waits for the open and fails without a file
    // (inferred SetDeferredFileOpen)
    AKRESULT fn_7100B66230(const TUnk_FileOpenData& openData, bool sync, bool automaticStream);
    // the deferred open's callback: the cookie is the task (fn_7100B66230 sets it)
    static void fn_7100B66350(TUnk_AsyncFileOpenData* openData, AKRESULT result);
    // asks the location resolver for the deferred open's next device (the default one, 0, when it does not
    // choose; AK_NotImplemented when there is none left), takes the task out of its current device's list and
    // adds it to that device (AK_InvalidID when there is no such device; AK_InvalidParameter without a deferred
    // open)
    AKRESULT fn_7100B66360();
    // the bytes of a transfer at position that the file holds (endOfFile when it reaches the file's end), no more
    // than a cached stream's nominal buffering (ExecuteOp's size; the name is not the original's)
    AkUInt32 fn_7100B672D0(AkUInt64 position, AkUInt32 size, bool& endOfFile);
    // the deferred open's result on the task (the callback's body)
    void fn_7100B66510(TUnk_AsyncFileOpenData* openData, AKRESULT result);
    // a bank's codec ids: 0, 30 and 31 (the "%u.bnk" codecs; inferred AKCODECID_BANK, _BANK_EVENT, _BANK_BUS)
    static bool isBankCodecId(AkUInt32 codecId) {
        switch (codecId) {
        case 0:
        case 30:
        case 31:
            return true;
        default:
            return false;
        }
    }
    // m_isWaitingForIO, read under m_lockStatus (inferred RequiresScheduling)
    bool requiresScheduling() {
        AkAutoLock<CAkLock> lock(m_lockStatus);
        return m_isWaitingForIO;
    }

    TUnk_E61378* m_nextTask = nullptr;  // the device's task list link
    TUnk_DeferredOpenData* m_deferredOpenData = nullptr;
    TUnk_FileDesc* m_fileDesc = nullptr;
    CAkLock m_lockStatus;
    AkInt64 m_transferStartTick;  // +0x48: when the pending transfer was asked for
    TUnk_E61320* m_device = nullptr;
    char* m_name = nullptr;
    AkUInt32 m_blockSize = 1;
    AkUInt64 m_requestedSize = 0;  // +0x68 (role unproven: only cleared in this unit)
    AkInt8 m_priority = 50;
    AkUInt32 m_streamType;        // +0x74: 0 standard, 1 automatic, 2 cached
    // +0x78: what the next I/O is: 0 read, 1 write (the standard stream's fn_7100B66EC0 stores its flag), 2 a
    // deferred open (fn_7100B62BE0 batches each kind apart); the name is not the original's
    AkUInt32 m_operation = 2;
    AkUInt32 m_destroyState = 0;  // +0x7C: 1 while a deferred open is being torn down
    bool m_isEndOfStream = false;   // +0x80
    bool m_isToBeScheduled = false; // +0x81
    bool m_isCounted = false;       // +0x82: counted in the device (fn_7100B6BB30)
    bool m_isLanguageSpecific = false;  // +0x83
    bool m_isWaitingForIO = false;      // +0x84
};

inline void TUnk_StmTaskList::erase(TUnk_E61378* task, TUnk_E61378* prev) {
    TUnk_E61378* next = task->m_nextTask;
    if (task == m_first)
        m_first = next;
    else
        prev->m_nextTask = next;
}

inline void TUnk_StmTaskList::remove(TUnk_E61378* task) {
    TUnk_E61378* prev = nullptr;
    TUnk_E61378* item = m_first;
    while (item && item != task) {
        prev = item;
        item = item->m_nextTask;
    }
    if (item)
        erase(item, prev);
}

inline void TUnk_StmTaskList::addFirst(TUnk_E61378* task) {
    if (m_first == nullptr) {
        m_first = task;
        task->m_nextTask = nullptr;
    } else {
        task->m_nextTask = m_first;
        m_first = task;
    }
}

// A standard stream's interface (inferred AK::IAkStdStream; no table of its own: its sub-table in lbl_7100E613F8
// starts at +0xD8). The slots are named after TUnk_E613F8's overriders.
class TUnk_E614D0 {
protected:
    virtual ~TUnk_E614D0() {}

public:
    virtual void fn_7100B63610() = 0;  // Destroy (TUnk_E60CD0's, through its thunk fn_7100B636D0)
    virtual void fn_7100B669C0(TUnk_StreamInfo& info) = 0;
    virtual TUnk_FileDesc* fn_7100B649F0() = 0;  // the stream's file (inferred GetFileDescriptor)
    virtual AKRESULT fn_7100B66A60(const char* name) = 0;
    virtual AkUInt32 fn_7100B66A80() = 0;
    virtual AKRESULT fn_7100B66EA0(void* buffer, AkUInt32 size, bool wait, AkInt8 priority, AkReal32 deadline,
                                   AkUInt32& outSize) = 0;
    virtual AKRESULT fn_7100B67220(void* buffer, AkUInt32 size, bool wait, AkInt8 priority, AkReal32 deadline,
                                   AkUInt32& outSize) = 0;
    virtual AkUInt64 fn_7100B66AA0(bool* endOfStream) = 0;
    virtual AKRESULT fn_7100B66B00(AkInt64 offset, TUnk_MoveMethod method) = 0;
    virtual void fn_7100B63440() = 0;  // Cancel (TUnk_E60CD0's, through its thunk fn_7100B634D0)
    virtual void* fn_7100B67350(AkUInt32& size) = 0;
    virtual TUnk_StmStatus fn_7100B67370() = 0;
    virtual TUnk_StmStatus fn_7100B67390() = 0;
};

// A standard stream (vtable lbl_7100E613F8, second base TUnk_E614D0 at +0x88; abstract; inferred CAkStdStmBase).
// The names are not the original's.
class TUnk_E613F8 : public TUnk_E61378, public TUnk_E614D0 {
public:
    TUnk_E613F8();
    virtual ~TUnk_E613F8();

    void fn_7100B67770() override;
    void fn_7100B66D00(const TUnk_FileOpenData* openData, AKRESULT result) override;
    AkReal32 fn_7100B674C0() override;

    void fn_7100B669C0(TUnk_StreamInfo& info) override;
    TUnk_FileDesc* fn_7100B649F0() override { return m_fileDesc; }
    AKRESULT fn_7100B66A60(const char* name) override;
    AkUInt32 fn_7100B66A80() override;
    AKRESULT fn_7100B66EA0(void* buffer, AkUInt32 size, bool wait, AkInt8 priority, AkReal32 deadline,
                           AkUInt32& outSize) override;
    AKRESULT fn_7100B67220(void* buffer, AkUInt32 size, bool wait, AkInt8 priority, AkReal32 deadline,
                           AkUInt32& outSize) override;
    AkUInt64 fn_7100B66AA0(bool* endOfStream) override;
    AKRESULT fn_7100B66B00(AkInt64 offset, TUnk_MoveMethod method) override;
    void* fn_7100B67350(AkUInt32& size) override;
    TUnk_StmStatus fn_7100B67370() override;
    TUnk_StmStatus fn_7100B67390() override;

    // reads or writes (write true) a buffer; "ExecuteOp" is the name its messages print (inferred ExecuteOp)
    // opens the stream's file (deferred, status pending): the open's result, or the stream's result once it failed
    // (inferred Init; the device's fn_7100B61A40 calls it)
    AKRESULT fn_7100B66CB0(const TUnk_FileOpenData& openData, bool sync);
    AKRESULT fn_7100B66EC0(bool write, void* buffer, AkUInt32 size, bool wait, AkInt8 priority, AkReal32 deadline,
                           AkUInt32& outSize);
    // sets the status and result, then schedules or unschedules the stream (inferred SetStatus)
    void fn_7100B66DD0(TUnk_StmStatus status, AKRESULT result);
    // takes a finished transfer's view back: with storeData (and the stream neither destroyed nor in error) its bytes
    // count as transferred, then its block goes back to the I/O memory and the view is freed (pool 7), under the
    // device's m_lockScheduling (inferred AddMemView)
    void fn_7100B67530(TUnk_StmMemView* view, bool storeData);
    // a transfer ended with result: on success (with m_isFirstTransfer) the position moves past the buffer and the
    // stream completes; else it is cancelled (AK_Cancelled) or in error. A finished stream signals the device
    // (TUnk_DeferredStm<TUnk_E613F8>::fn_7100B64700 calls it; inferred UpdateTaskStatus)
    void fn_7100B67680(AKRESULT result);

    AkUInt64 m_position = 0;     // +0x90: the block-aligned position of the next transfer
    void* m_buffer = nullptr;    // +0x98
    void* m_bufferEnd = nullptr; // +0xA0
    AkUInt32 m_bufferSize = 0;   // +0xA8
    AkUInt32 m_bufferCount = 0;  // +0xAC (role unproven: no reader in this unit)
    AkInt64 m_filePositionLimit = -1;  // +0xB0 (role unproven)
    AkUInt16 m_transferFlags = 0;      // +0xB8 (role unproven)
    AkUInt32 m_transferSize;     // +0xBC (role unproven; not set by the constructor)
    AkUInt32 m_transferred = 0;  // +0xC0
    AkReal32 m_deadline;         // +0xC4
    TUnk_StmStatus m_status = TUnk_StmStatusIdle;  // +0xC8
    AKRESULT m_result;           // +0xCC
    AkInt64 m_requestedPosition = 0;  // +0xD0
    AkInt64 m_nextPosition = 0;  // +0xD8
    bool m_isFirstTransfer = true;  // +0xE0
};

// An automatic stream's heuristics (inferred AkAutoStmHeuristics; 0x20 bytes). The names are not the original's.
struct TUnk_AutoStmHeuristics {
    AkReal32 m_throughput;  // bytes per ms
    AkUInt64 m_loopStart;
    AkUInt64 m_loopEnd;
    AkUInt8 m_minBufferCount;
    AkInt8 m_priority;
};

// An automatic stream's buffer constraints (inferred AkAutoStmBufSettings). The names are not the original's.
struct TUnk_AutoStmBufSettings {
    AkUInt32 m_bufferSize;
    AkUInt32 m_minBufferSize;
    AkUInt32 m_blockSize;
};

// A memory block of the device's cache (inferred AkMemBlock): where in the file its data starts, how much it holds.
// Only what the streams read is laid out; the names are not the original's.
struct TUnk_MemBlock {
    // a block over in_data: nothing held yet, no cached file (fn_7100B6ADC0 makes a clone with it; 0x30 bytes)
    TUnk_MemBlock(AkUInt8* in_data)
        : m_position(0), m_data(in_data), m_transfer(nullptr), m_availableSize(0), m_allocSize(0), m_cacheId(-1),
          m_refCount(0) {}

    AkUInt64 m_position;
    AkUInt8* m_data;
    union {
        TUnk_LowLevelTransfer* m_transfer;  // +0x10: the transfer filling it, null when none
        TUnk_MemBlock* m_nextFree;          // its link in TUnk_E617B8's free list (no transfer then)
    };
    AkUInt32 m_availableSize;
    // +0x1C: the block's buffer size (fn_7100B630B0 hands it to the low-level transfer as its buffer size; role
    // inferred, the name is not the original's)
    AkUInt32 m_allocSize;
    // +0x20: the cached file's id, -1 for none (a new block's; fn_7100B6B540 gives the block back to the I/O memory's
    // cache only with one; inferred uCacheID)
    AkUInt64 m_cacheId;  // unsigned: fn_7100B6A500's search compares it with b.lo/b.hi
    AkUInt16 m_refCount;  // +0x28: 0 in a new block (role unproven; inferred uRefCount)
};

// A view of an automatic stream's buffered data (inferred CAkStmMemView; freed to pool 7). The names are not the
// original's.
struct TUnk_StmMemView {
    // the state the queuing device's fn_7100B64640 makes one in
    TUnk_StmMemView() : m_next(nullptr), m_block(nullptr), m_offset(0), m_status(3), m_fromPool(true) {}

    TUnk_StmMemView* m_next;
    TUnk_MemBlock* m_block;
    AkUInt32 m_offset;  // where the view starts in its block
    AkUInt8 m_status : 3;  // 3 once the stream holds it in its list, 0 while its transfer runs (role inferred)
    AkUInt8 m_fromPool : 1;  // set by the constructor (role unproven)

    AkUInt64 startPosition() const { return m_block->m_position + m_offset; }
    AkUInt64 endPosition() const { return m_block->m_position + m_block->m_availableSize; }
};

inline void TUnk_MemBlockList::addLast(TUnk_MemBlock* block) {
    block->m_nextFree = nullptr;
    if (m_first == nullptr)
        m_first = block;
    else
        m_last->m_nextFree = block;
    m_last = block;
    m_count++;
}

inline void TUnk_MemBlockList::removeFirst() {
    TUnk_MemBlock* first = m_first;
    TUnk_MemBlock* next = first->m_nextFree;
    if (next == nullptr)
        m_last = nullptr;
    m_first = next;
    first->m_nextFree = nullptr;
    m_count--;
}

inline void TUnk_E61320::destroyView(TUnk_StmMemView* view) {
    TUnk_MemBlock* block = view->m_block;
    view->m_block = nullptr;
    if (block)
        m_ioMemory.fn_7100B6A1B0(block);
    fn_710096C3B0(7, view);
}

// An automatic stream's list of buffers: its count, its last and first views (inferred AkListBare with count and
// last policies; the policies' members come first). The names are not the original's.
struct TUnk_StmMemViewList {
    AkUInt32 m_count = 0;
    TUnk_StmMemView* m_last = nullptr;
    TUnk_StmMemView* m_first = nullptr;

    void addLast(TUnk_StmMemView* view) {
        view->m_next = nullptr;
        if (m_first == nullptr)
            m_first = view;
        else
            m_last->m_next = view;
        m_last = view;
        m_count++;
    }
    // empties the list without freeing its views (inferred Term)
    void term() {
        m_count = 0;
        m_last = nullptr;
        m_first = nullptr;
    }
    void removeFirst() {
        if (TUnk_StmMemView* first = m_first) {
            TUnk_StmMemView* next = first->m_next;
            if (!next)
                m_last = nullptr;
            m_first = next;
            first->m_next = nullptr;
            m_count--;
        }
    }
    // unlinks a view whose predecessor is known (null for the first one)
    void removeItem(TUnk_StmMemView* item, TUnk_StmMemView* previous) {
        if (item == m_first)
            m_first = item->m_next;
        else
            previous->m_next = item->m_next;
        if (item == m_last)
            m_last = previous;
        m_count--;
    }
    void remove(TUnk_StmMemView* view) {
        TUnk_StmMemView* previous = nullptr;
        TUnk_StmMemView* item = m_first;
        while (item && item != view) {
            previous = item;
            item = item->m_next;
        }
        if (!item)
            return;
        TUnk_StmMemView* next = item->m_next;
        if (item == m_first)
            m_first = next;
        else
            previous->m_next = next;
        if (item == m_last)
            m_last = previous;
        m_count--;
    }
};

// An automatic stream's interface (inferred AK::IAkAutoStream; no table of its own: its sub-table in lbl_7100E61558
// starts at +0x120). The slots are named after TUnk_E61558's overriders; slot 9 shares TUnk_E61378's slot 9 name
// because TUnk_E61558 overrides both with one function (fn_7100B69430, its thunk fn_7100B69470).
class TUnk_E61678 {
protected:
    virtual ~TUnk_E61678() {}

public:
    virtual void fn_7100B67BE0() = 0;                                // Destroy
    virtual void fn_7100B67F40(TUnk_StreamInfo& info) = 0;           // GetInfo
    virtual TUnk_FileDesc* fn_7100B64CF0() = 0;                      // GetFileDescriptor (kept in unit_7100B62F00)
    virtual void fn_7100B67FE0(TUnk_AutoStmHeuristics& heuristics) = 0;  // GetHeuristics
    virtual AKRESULT fn_7100B68040(const TUnk_AutoStmHeuristics& heuristics) = 0;  // SetHeuristics
    virtual AKRESULT fn_7100B68470(AkUInt32 minBufferSize) = 0;      // SetMinimalBufferSize
    virtual AKRESULT fn_7100B685C0(const char* name) = 0;            // SetStreamName
    virtual AkUInt32 fn_7100B685E0() = 0;                            // GetBlockSize
    virtual AKRESULT fn_7100B690C0(AkUInt32& available) = 0;         // QueryBufferingStatus
    virtual AkUInt32 fn_7100B649A0() = 0;                            // GetNominalBuffering
    virtual AKRESULT fn_7100B68600() = 0;                            // Start
    virtual AKRESULT fn_7100B686F0() = 0;                            // Stop
    virtual AkUInt64 fn_7100B68790(bool* endOfStream) = 0;           // GetPosition
    virtual AKRESULT fn_7100B68860(AkInt64 offset, TUnk_MoveMethod method) = 0;  // SetPosition
    virtual AKRESULT fn_7100B68B70(void*& buffer, AkUInt32& size, bool wait) = 0;  // GetBuffer
    virtual AKRESULT fn_7100B68DB0() = 0;                            // ReleaseBuffer
};

// An automatic stream (vtable lbl_7100E61558, second base TUnk_E61678 at +0x88; abstract; inferred CAkAutoStmBase;
// lbl_7100E61160 and lbl_7100E60E40 in unit_7100B62F00 derive from it). The names are not the original's.
class TUnk_E61558 : public TUnk_E61378, public TUnk_E61678 {
public:
    TUnk_E61558();
    virtual ~TUnk_E61558();

    void fn_7100B67770() override;  // slot 3, fn_7100B69720 (Kill)
    void fn_7100B66D00(const TUnk_FileOpenData* openData, AKRESULT result) override;  // slot 5, fn_7100B694B0
    AkReal32 fn_7100B674C0() override;  // slot 7, fn_7100B69780 (EffectiveDeadline)
    void fn_7100B64990(AkUInt32 size) override;  // slot 8, fn_7100B68F20 (SetCachingBufferSize)
    AkUInt32 fn_7100B649A0() override;  // slot 9, fn_7100B69430 (GetNominalBuffering)
    AkUInt32 fn_7100B649B0() override;  // slot 10, fn_7100B68E90 (GetVirtualBufferingSize)
    void fn_7100B649C0() override;      // slot 11, fn_7100B68EA0 (StartCaching)
    AkUInt32 fn_7100B649D0(AkUInt32 size) override;  // slot 12, fn_7100B68EC0 (StopCaching)
    AkUInt32 fn_7100B649E0(AkUInt32 size) override;  // slot 13, fn_7100B68F60 (ReleaseCachingBuffers)

    void fn_7100B67BE0() override;
    void fn_7100B67F40(TUnk_StreamInfo& info) override;
    TUnk_FileDesc* fn_7100B64CF0() override { return m_fileDesc; }
    void fn_7100B67FE0(TUnk_AutoStmHeuristics& heuristics) override;
    AKRESULT fn_7100B68040(const TUnk_AutoStmHeuristics& heuristics) override;
    AKRESULT fn_7100B68470(AkUInt32 minBufferSize) override;
    AKRESULT fn_7100B685C0(const char* name) override;
    AkUInt32 fn_7100B685E0() override;
    AKRESULT fn_7100B68600() override;
    AKRESULT fn_7100B686F0() override;
    AkUInt64 fn_7100B68790(bool* endOfStream) override;
    AKRESULT fn_7100B68860(AkInt64 offset, TUnk_MoveMethod method) override;
    AKRESULT fn_7100B68B70(void*& buffer, AkUInt32& size, bool wait) override;
    AKRESULT fn_7100B68DB0() override;
    AKRESULT fn_7100B690C0(AkUInt32& available) override;

    // slots 29-33, named after lbl_7100E60E40's overriders
    // the file position the next transfer reads from (inferred GetVirtualFilePosition)
    virtual AkUInt64 fn_7100B63CF0() = 0;
    // cancels the pending transfers (inferred CancelAllPendingTransfers)
    virtual void fn_7100B63D40() = 0;
    // moves the next transfer to a file position (inferred ForceFilePosition)
    virtual void fn_7100B63F20(AkUInt64 position) = 0;
    // applies a new minimal buffer size
    virtual void fn_7100B64000(AkUInt32 minBufferSize) = 0;
    // takes a new loop end and recomputes m_virtualBufferingSize over the views not yet granted and the pending
    // transfers (lbl_7100E60E40's fn_7100B645A0 stores its argument at +0xB8 first)
    virtual void fn_7100B645A0(AkUInt64 loopEnd) = 0;

    // takes the heuristics and the buffer constraints (inferred Init)
    // keeps the request's cache id, then opens the stream's file (deferred, automatic) (inferred Init's open; the
    // device's fn_7100B61B10 calls it)
    AKRESULT fn_7100B67A60(const TUnk_FileOpenData& openData, bool sync);
    void fn_7100B679F0(const TUnk_AutoStmHeuristics* heuristics, const TUnk_AutoStmBufSettings* bufSettings);
    // fits the buffer constraints to the device's granularity and the file's block size; AK_Fail when they can't
    AKRESULT fn_7100B67A80();
    // drops the views past the ones granted, or re-evaluates whether the stream needs data (inferred Flush)
    void fn_7100B67D80();
    // the next buffer to grant and its size: null (size 0) when none is ready, or when the next view does not start
    // at the expected position (then the pending transfers are dropped and the stream flushed); counts it granted
    // (inferred GetReadBuffer)
    void* fn_7100B689E0(AkUInt32& size);
    // whether the stream needs to be scheduled, counted in the device accordingly (inferred UpdateSchedulingStatus)
    void fn_7100B68340();
    // a transfer's end without data: schedules again, or fails the stream
    void fn_7100B68530(AKRESULT result);
    // takes a view back: frees it, or (keep, and the stream still runs) queues it in the buffer list
    void fn_7100B69620(TUnk_StmMemView* view, bool keep);

    // the bytes a view counts in the virtual buffering: only up to the loop end when it straddles it
    AkUInt32 bufferingSizeOf(const TUnk_StmMemView* view) const {
        AkUInt64 start = view->startPosition();
        AkUInt64 end = view->endPosition();
        if (end > m_loopEnd && start < m_loopEnd)
            return m_loopEnd - start;
        return view->m_block->m_availableSize - view->m_offset;
    }


    AkUInt64 m_position;             // +0x90: the client's position (inferred m_uCurPosition)
    AkUInt64 m_nextReadPosition;     // +0x98: m_position, block-aligned (role inferred)
    AkInt64 m_cacheId = -1;           // +0xA0: the file flags' cache id (inferred m_uCacheID)
    union {
        AkReal32 m_throughput;         // +0xA8: bytes per ms (at least 1)
        AkUInt32 m_cachingBufferSize;  // +0xA8 for a cached stream (stream type 2)
    };
    AkUInt32 m_minNominalBuffering = 0;  // +0xAC (role inferred: GetNominalBuffering's floor)
    AkUInt64 m_loopStart;             // +0xB0
    AkUInt64 m_loopEnd;               // +0xB8
    TUnk_AutoStmBufSettings m_bufSettings;  // +0xC0
    AkUInt32 m_virtualBufferingSize = 0;  // +0xCC: bytes buffered past the client's position
    AkUInt32 m_bufferAlignment = 1;    // +0xD0: the buffer sizes' unit
    TUnk_StmMemViewList m_buffers;     // +0xD8
    AkUInt8 m_grantedCount = 0;        // +0xF0: views handed to the client (inferred m_uNextToGrant)
    AkUInt8 m_minBufferCount;          // +0xF1
    bool m_isRunning = false;          // +0xF2
    bool m_isIOError = false;          // +0xF3
    bool m_wasStarted = false;         // +0xF4 (role inferred: Start sets it, StartCaching restarts only then)
};

// An automatic stream over a buffer already in memory (vtable lbl_7100E61718; 0x58 bytes, its D0 frees 0x58;
// constructor fn_7100B697A0): the whole buffer is one block, every request is served at once. The slot names are
// TUnk_E61558's overriders'; the names are not the original's.
class TUnk_E61718 : public TUnk_E61678 {
public:
    TUnk_E61718(void* buffer, AkUInt64 size);
    virtual ~TUnk_E61718();

    void fn_7100B67BE0() override;                       // fn_7100B69850
    void fn_7100B67F40(TUnk_StreamInfo& info) override;  // fn_7100B69890
    TUnk_FileDesc* fn_7100B64CF0() override;             // fn_7100B698C0
    void fn_7100B67FE0(TUnk_AutoStmHeuristics& heuristics) override;        // fn_7100B698D0
    AKRESULT fn_7100B68040(const TUnk_AutoStmHeuristics& heuristics) override;  // fn_7100B698F0
    AKRESULT fn_7100B68470(AkUInt32 minBufferSize) override;  // fn_7100B69910
    AKRESULT fn_7100B685C0(const char* name) override;        // fn_7100B69920
    AkUInt32 fn_7100B685E0() override;                         // fn_7100B699D0
    AKRESULT fn_7100B690C0(AkUInt32& available) override;     // fn_7100B699E0
    AkUInt32 fn_7100B649A0() override;                         // fn_7100B69A00
    AKRESULT fn_7100B68600() override;                         // fn_7100B69A10
    AKRESULT fn_7100B686F0() override;                         // fn_7100B69A20
    AkUInt64 fn_7100B68790(bool* endOfStream) override;        // fn_7100B69A30
    AKRESULT fn_7100B68860(AkInt64 offset, TUnk_MoveMethod method) override;  // fn_7100B69A40
    AKRESULT fn_7100B68B70(void*& buffer, AkUInt32& size, bool wait) override;  // fn_7100B69A80
    AKRESULT fn_7100B68DB0() override;                         // fn_7100B69AC0

    // points the stream at another buffer
    AKRESULT fn_7100B69AE0(void* buffer);

    TUnk_AutoStmHeuristics m_heuristics;  // +0x8 (kept for GetHeuristics only)
    AkUInt32 m_minBufferSize = 1;         // +0x28 (kept only)
    void* m_buffer;                       // +0x30
    AkUInt64 m_size;                      // +0x38
    AkUInt64 m_position = 0;              // +0x40
    AkUInt16 m_grantedCount = 0;          // +0x48: buffers handed out and not released
    char* m_name = nullptr;               // +0x50
};

// formats a message into a buffer (vsnprintf); ExecuteOp's error texts ("%s, invalid buffer", with "ExecuteOp")
// go through it (fn_7100B67260; inferred the SDK's printf helper, the name is not the original's)
void fn_7100B67260(char* buffer, size_t size, const char* format, ...);

// lbl_71011CAAC8: the system ticks per millisecond (a proposed name; inferred AK::g_fFreqRatio).
extern AkReal32 g_fFreqRatio;

#endif
