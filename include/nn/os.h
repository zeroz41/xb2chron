#ifndef NN_OS_H
#define NN_OS_H

#include "nn/result.h"

// NintendoSDK 3.5.0's nn::os, as far as the module imports it. Sizes are the ones the game's own layouts show.
namespace nn {

// a length of time in nanoseconds, passed by value in one register (nn::os::SleepThread)
class TimeSpan {
public:
    static TimeSpan FromMilliSeconds(long milliSeconds) {
        TimeSpan span;
        span.m_nanoSeconds = milliSeconds * 1000000;
        return span;
    }

    static TimeSpan FromSeconds(long seconds) {
        TimeSpan span;
        span.m_nanoSeconds = seconds * 1000000000;
        return span;
    }

    static TimeSpan FromMicroSeconds(long microSeconds) {
        TimeSpan span;
        span.m_nanoSeconds = microSeconds * 1000;
        return span;
    }
    long GetNanoSeconds() const {
        return m_nanoSeconds;
    }
    // the nanoseconds divided by 1000000 through a multiply-high built from 32-bit halves (the original's code;
    // the SDK's own form of the division is not known)
    // the nanoseconds divided by 1000 the same way (Render, AVSync and GetRealTimeUs's current time)
    long GetMicroSeconds() const {
        unsigned long low = m_nanoSeconds & 0xFFFFFFFF;
        long high = m_nanoSeconds >> 32;
        long middle = high * 0xE353F7CFL + ((low * 0xE353F7CFUL) >> 32);
        long upper = high * 0x20C49BA5L;
        long lower = low * 0x20C49BA5L + (middle & 0xFFFFFFFF);
        return ((upper + (middle >> 32) + (lower >> 32)) >> 7) + (static_cast<unsigned long>(m_nanoSeconds) >> 63);
    }
    long GetMilliSeconds() const {
        unsigned long low = m_nanoSeconds & 0xFFFFFFFF;
        long high = m_nanoSeconds >> 32;
        long middle = high * 0xD7B634DBL + ((low * 0xD7B634DBUL) >> 32);
        long upper = high * 0x431BDE82L;
        long lower = low * 0x431BDE82L + (middle & 0xFFFFFFFF);
        return ((upper + (middle >> 32) + (lower >> 32)) >> 18) + (static_cast<unsigned long>(m_nanoSeconds) >> 63);
    }

private:
    long m_nanoSeconds;
};

}  // namespace nn

namespace nn { namespace os {

struct ThreadType;

// 0x20 bytes (ssd::Mutex, the type and two flags, is 0x28: OutStreamLock's .bss, MemoryManager's flag at 0x30 after
// its lock at 0x8; mm::threading::CriticalSection's flag follows it at 0x20). Fields after the NintendoSDK's: the
// Switch 2 movie classes value-initialize one with {} before InitializeMutex (MovieEventCallbacks's at 0x268:
// strh 0x0, 8 bytes at 0x4, 8 at 0x10, 4 at 0x18, the 4 tail bytes skipped)
struct MutexType {
    unsigned char _state;
    bool _isRecursive;
    int _lockLevel;
    int _nestCount;
    ThreadType* _ownerThread;
    unsigned int _mutex;  // the internal critical section's storage
};
struct ReaderWriterLockType {
    unsigned char pad_0[0x30];  // ml::DevFileNxTh's entries end 0x30 after the one they hold
};

// 0x1C0 bytes: mm::threading::ThreadNx holds one at 0x30, its EventWait follows at 0x1F0. The Switch 2 movie
// classes value-initialize theirs with {} (AudioHandler's at 0x20, MovieEventCallbacks's at 0x48, MoviePlayer's at
// 0x418): bytes 0x0..0x1F and 0x40..0x1BF are cleared, 0x20..0x3F are left alone. Field names after the
// NintendoSDK's where the store pattern shows them.
struct alignas(8) ThreadType {
    void* _allThreadsListNode[2];   // 0x0
    void* _multiWaitObjectList[2];  // 0x10
    // 0x20: 0x20 reserved bytes, declared as unnamed bit-fields: aggregate initialization does not write them (as
    // in the originals) and the type stays trivial (a member with an empty constructor did the same but changed
    // mm::threading::ThreadNx's constructor, which default-initializes one)
    unsigned long : 64;
    unsigned long : 64;
    unsigned long : 64;
    unsigned long : 64;
    // 0x40: 0 until the thread is created (the sound engine's thread helpers clear it and test it for a live thread:
    // the I/O thread base fn_7100B6B7E0/fn_7100B6B8E0/fn_7100B6BAD0)
    unsigned char _state;
    unsigned char pad_41[0x17F];    // 0x41: cleared with _state as one block
};

// 8-aligned (it holds pointers); 0x48 bytes: MovieDecoderPlayer::Initialize sets the audio queue's buffer pointer at
// 0xAB0, right after the video queue at 0xA68
struct alignas(8) MessageQueueType {
    unsigned char pad_0[0x48];
};
// 0x30 bytes: MovieDecoderPlayer::Initialize's multi-wait at 0x80 is followed by its event pointers at 0xB0
struct alignas(8) MultiWaitType {
    unsigned char pad_0[0x30];
};
// 0x40 bytes: MovieDecoderPlayer::Initialize sets up its holders 0x40 apart
struct alignas(8) MultiWaitHolderType {
    unsigned char pad_0[0x40];
};

typedef void (*ThreadFunction)(void* argument);

// the system tick count, returned by value in one register
class Tick {
public:
    Tick() {}
    explicit Tick(long value) : m_value(value) {}
    long GetInt64Value() const {
        return m_value;
    }

private:
    long m_value;
};

Tick GetSystemTick();
// ticks per second
long GetSystemTickFrequency();
TimeSpan ConvertToTimeSpan(Tick tick);
Tick ConvertToTick(TimeSpan span);

// 0x28 bytes: ssd::Thread holds one at 0x20, its ThreadType follows at 0x48. Fields after the NintendoSDK's: the
// Switch 2 movie classes value-initialize theirs with {} (8, 8, 8, 8, 4 bytes, the 4 tail bytes skipped)
struct EventType {
    void* _multiWaitObjectList[2];  // 0x0
    bool _signalState;              // 0x10
    bool _initiallySignaled;        // 0x11
    unsigned char _clearMode;       // 0x12
    unsigned char _state;           // 0x13
    unsigned int _broadcastCounterLower;  // 0x14
    unsigned int _broadcastCounterUpper;  // 0x18
    unsigned int _csEvent;          // 0x1C: the internal critical section's storage
    unsigned int _cvSignaled;       // 0x20: the internal condition variable's storage
};
enum EventClearMode {
    EventClearMode_ManualClear,
    EventClearMode_AutoClear,
};
// writes the CPU cache lines of the range back to memory (the SDK's)
void FlushDataCache(const void* address, unsigned long size);

void InitializeEvent(EventType* event, bool initiallySignaled, EventClearMode clearMode);
// 0x28 bytes (the NintendoSDK's layout; the Wwise memory manager heaps hold one at +0x19C0).
struct SemaphoreType {
    void* _multiWaitObjectList[2];  // 0x0
    unsigned char _state;           // 0x10
    int _count;                     // 0x14
    int _maxCount;                  // 0x18
    unsigned int _csSemaphore;      // 0x1C: the internal critical section's storage
    unsigned int _cvNotZero;        // 0x20: the internal condition variable's storage
};
void InitializeSemaphore(SemaphoreType* semaphore, int initialCount, int maxCount);
void FinalizeSemaphore(SemaphoreType* semaphore);
void AcquireSemaphore(SemaphoreType* semaphore);
void ReleaseSemaphore(SemaphoreType* semaphore, int count);
void FinalizeEvent(EventType* event);
void SignalEvent(EventType* event);
void ClearEvent(EventType* event);
void WaitEvent(EventType* event);
bool TimedWaitEvent(EventType* event, TimeSpan timeout);

void InitializeMultiWait(MultiWaitType* multiWait);
void FinalizeMultiWait(MultiWaitType* multiWait);
void InitializeMultiWaitHolder(MultiWaitHolderType* holder, EventType* event);
void FinalizeMultiWaitHolder(MultiWaitHolderType* holder);
void LinkMultiWaitHolder(MultiWaitType* multiWait, MultiWaitHolderType* holder);
MultiWaitHolderType* WaitAny(MultiWaitType* multiWait);
void UnlinkMultiWaitHolder(MultiWaitHolderType* holder);

// the SDK's timer event (ml::pad_detail::g_TimerEvent drives the vibration node thread); 0x40 bytes. Fields after the
// NintendoSDK's (as Atmosphere lays it out): the Switch 2 movie player's VideoHandler value-initializes its one with {} (8, 8, 8, 4 bytes, the 4
// bytes before the first time span skipped, then 8 x4)
struct TimerEventType {
    void* _multiWaitObjectList[2];  // 0x0
    unsigned char _state;           // 0x10: the four bytes in the order of Atmosphere's TimerEventType
    unsigned char _clearMode;       // 0x11
    bool _signalState;              // 0x12
    unsigned char _timerState;      // 0x13
    unsigned int _broadcastCounterLower;  // 0x14
    unsigned int _broadcastCounterUpper;  // 0x18
    long _nextTimeToWakeup;         // 0x20: TimeSpan storage (nanoseconds)
    long _first;                    // 0x28
    long _interval;                 // 0x30
    unsigned int _csTimerEvent;     // 0x38: the internal critical section's storage
    unsigned int _cvSignaled;       // 0x3C: the internal condition variable's storage
};
void InitializeTimerEvent(TimerEventType* event, EventClearMode clearMode);
void FinalizeTimerEvent(TimerEventType* event);
void ClearTimerEvent(TimerEventType* event);
void StartPeriodicTimerEvent(TimerEventType* event, TimeSpan first, TimeSpan interval);
void StopTimerEvent(TimerEventType* event);
void WaitTimerEvent(TimerEventType* event);

// 0x30 bytes; its state byte at 0x28 (0: not initialized) is what SystemEvent's destructor tests
// (ssd::SystemCorePlatform's destructor reads it at 0x160 of the event at 0x138)
struct alignas(8) SystemEventType {
    unsigned char pad_0[0x28];
    unsigned char _state;
    unsigned char pad_29[0x7];
};
void DestroySystemEvent(SystemEventType* event);
void WaitSystemEvent(SystemEventType* event);
bool TryWaitSystemEvent(SystemEventType* event);
bool TimedWaitSystemEvent(SystemEventType* event, TimeSpan timeout);
void ClearSystemEvent(SystemEventType* event);

void InitializeMultiWaitHolder(MultiWaitHolderType* holder, TimerEventType* event);
void InitializeMultiWaitHolder(MultiWaitHolderType* holder, SystemEventType* event);
void SetMultiWaitHolderUserData(MultiWaitHolderType* holder, unsigned long userData);
unsigned long GetMultiWaitHolderUserData(const MultiWaitHolderType* holder);

class SystemEvent {
public:
    SystemEvent() {
        m_SystemEvent._state = 0;
    }
    ~SystemEvent() {
        if (m_SystemEvent._state == 0) {
            return;
        }
        DestroySystemEvent(&m_SystemEvent);
    }
    SystemEventType* GetBase() {
        return &m_SystemEvent;
    }

private:
    SystemEventType m_SystemEvent;
};

const int HighestThreadPriority = 0;
const int DefaultThreadPriority = 16;
const int LowestThreadPriority = 31;

// Address regions and the pages backing them (the Switch 2 allocator, unit_7100B7BDA0)
Result AllocateAddressRegion(unsigned long* pOutAddress, unsigned long size);
Result FreeAddressRegion(unsigned long address);
Result AllocateMemoryPages(unsigned long address, unsigned long size);
Result FreeMemoryPages(unsigned long address, unsigned long size);
bool IsVirtualAddressMemoryEnabled();
void InitializeMutex(MutexType* mutex, bool recursive, int lockLevel);
void FinalizeMutex(MutexType* mutex);
void LockMutex(MutexType* mutex);
void UnlockMutex(MutexType* mutex);
bool TryLockMutex(MutexType* mutex);

// 0x18 bytes (unit_7100B6F0E0's small-arena bins keep one at 0x50 and a pointer at 0x68, the next bin at 0x70);
// InitializeBusyMutex is called on it without clearing it first. Fields not recovered
struct BusyMutexType {
    unsigned char _storage[0x18];
};
void InitializeBusyMutex(BusyMutexType* mutex);
void FinalizeBusyMutex(BusyMutexType* mutex);
void LockBusyMutex(BusyMutexType* mutex);
bool TryLockBusyMutex(BusyMutexType* mutex);
void UnlockBusyMutex(BusyMutexType* mutex);

// the SDK's C++ wrapper over MutexType (inline: constructed with InitializeMutex, destroyed with FinalizeMutex). Its
// MutexType is value-initialized first: every Switch 2 movie class clears its mutexes field by field right before
// InitializeMutex, and the members that follow a mutex are stored after that call (MovieEventCallbacks 0x268)
class Mutex {
public:
    Mutex(bool recursive, int lockLevel) { InitializeMutex(&m_Mutex, recursive, lockLevel); }
    explicit Mutex(bool recursive) { InitializeMutex(&m_Mutex, recursive, 0); }
    ~Mutex() { FinalizeMutex(&m_Mutex); }
    void Lock() { LockMutex(&m_Mutex); }
    void Unlock() { UnlockMutex(&m_Mutex); }
    bool TryLock() { return TryLockMutex(&m_Mutex); }
    void lock() { Lock(); }
    void unlock() { Unlock(); }
    MutexType* GetBase() { return &m_Mutex; }

private:
    MutexType m_Mutex{};
};
bool IsMutexLockedByCurrentThread(const MutexType* mutex);

// 8 bytes after the NintendoSDK's (the state and the internal condition variable's storage); the stream device
// keeps two, each after the mutex it is waited with (TUnk_E61320 +0x208 and +0x240).
struct ConditionVariableType {
    unsigned char _state;
    unsigned int _condition;  // the internal condition variable's storage
};
void InitializeConditionVariable(ConditionVariableType* condition);
void FinalizeConditionVariable(ConditionVariableType* condition);
void SignalConditionVariable(ConditionVariableType* condition);
void BroadcastConditionVariable(ConditionVariableType* condition);
void WaitConditionVariable(ConditionVariableType* condition, MutexType* mutex);

void SendMessageQueue(MessageQueueType* queue, unsigned long data);
void ReceiveMessageQueue(unsigned long* data, MessageQueueType* queue);
void InitializeMessageQueue(MessageQueueType* queue, unsigned long* buffer, unsigned long count);
void FinalizeMessageQueue(MessageQueueType* queue);

void InitializeReaderWriterLock(ReaderWriterLockType* lock);
void FinalizeReaderWriterLock(ReaderWriterLockType* lock);
void AcquireReadLock(ReaderWriterLockType* lock);
void ReleaseReadLock(ReaderWriterLockType* lock);
void AcquireWriteLock(ReaderWriterLockType* lock);
void ReleaseWriteLock(ReaderWriterLockType* lock);

Result CreateThread(ThreadType* thread, ThreadFunction function, void* argument, void* stack, unsigned long stackSize,
                    int priority, int idealCore);
Result CreateThread(ThreadType* thread, ThreadFunction function, void* argument, void* stack, unsigned long stackSize,
                    int priority);
void DestroyThread(ThreadType* thread);
void WaitThread(ThreadType* thread);
void SetThreadCoreMask(ThreadType* thread, int idealCore, unsigned long affinityMask);
void StartThread(ThreadType* thread);
void SetThreadName(ThreadType* thread, const char* name);
const char* GetThreadNamePointer(const ThreadType* thread);
void SleepThread(TimeSpan time);
unsigned long GetThreadAvailableCoreMask();
ThreadType* GetCurrentThread();
int GetCurrentCoreNumber();

// 8-aligned (it holds pointers); 0x58 bytes: ml::MicroThreadNx keeps each fiber's stack right after one
struct alignas(8) FiberType {
    unsigned char pad_0[0x58];
};
typedef FiberType* (*FiberFunction)(void* argument);

void InitializeFiber(FiberType* fiber, FiberFunction function, void* argument, void* stack, unsigned long stackSize,
                     int option);
void FinalizeFiber(FiberType* fiber);
void SwitchToFiber(FiberType* fiber);
FiberType* GetCurrentFiber();

}}  // namespace nn::os

#endif
