#ifndef AK_TOOLS_COMMON_AKLOCK_H
#define AK_TOOLS_COMMON_AKLOCK_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "nn/os.h"

// The sound engine's lock (SDK names CAkLock / AkAutoLock): a recursive nn::os mutex, value-initialized before
// InitializeMutex(recursive, level 0) (the meter manager's constructor clears its 0x20 bytes, then calls it).
class CAkLock {
public:
    CAkLock() { nn::os::InitializeMutex(&m_lock, true, 0); }
    ~CAkLock() { nn::os::FinalizeMutex(&m_lock); }
    void Lock() { nn::os::LockMutex(&m_lock); }
    void Unlock() { nn::os::UnlockMutex(&m_lock); }
    // the mutex a condition variable waits with (TUnk_ConditionVariable::Wait, AK/SoundEngine/unit_7100B66060.h)
    nn::os::MutexType* GetMutex() { return &m_lock; }

private:
    nn::os::MutexType m_lock{};
};

template <class TLock>
class AkAutoLock {
public:
    explicit AkAutoLock(TLock& in_rLock) : m_rLock(in_rLock) { m_rLock.Lock(); }
    ~AkAutoLock() { m_rLock.Unlock(); }

private:
    TLock& m_rLock;
};

// The sound engine's reader/writer lock (0x60 bytes): m_lCount counts the readers (> 0) or, below 0, the nesting of
// the one writer, who keeps m_mutex for the whole write and is recorded in m_pOwner; a reader that finds the count
// negative takes the mutex, so the writing thread can read too (it then keeps the mutex until it unlocks). A writer
// waits for the readers by spinning, then on m_event, which the last reader signals when m_lWaiters is set. The
// engine's index keeps one per entry (*lbl_71011CA610, 0x78-byte entries; constructor fn_71009D43F0 inlines this
// one); fn_710096A6E0 builds one at lbl_71011C9E80. Named after its write lock; the names are not the original's.
class TUnk_96A5E0 {
public:
    TUnk_96A5E0() : m_lCount(0), m_pOwner(0), m_lWaiters(0) {
        nn::os::InitializeEvent(&m_event, false, nn::os::EventClearMode_AutoClear);
    }
    ~TUnk_96A5E0() {
        if (m_event._state == 1) {  // initialized (the SDK's AkDestroyEvent test, inferred)
            nn::os::FinalizeEvent(&m_event);
        }
    }

    // Takes the lock for writing (recursive for the writing thread).
    void fn_710096A5E0();
    void UnlockWrite() {
        if (__atomic_fetch_add(&m_lCount, 1, __ATOMIC_SEQ_CST) == -1) {
            m_pOwner = 0;
        }
        m_mutex.Unlock();
    }
    void LockRead() {
        for (;;) {
            AkInt32 lCount = __atomic_load_n(&m_lCount, __ATOMIC_SEQ_CST);
            if (lCount >= 0) {
                if (__atomic_compare_exchange_n(&m_lCount, &lCount, lCount + 1, false, __ATOMIC_SEQ_CST,
                                                __ATOMIC_SEQ_CST)) {
                    return;
                }
            } else {
                m_mutex.Lock();
                if (__atomic_load_n(&m_lCount, __ATOMIC_SEQ_CST) < 0) {
                    return;  // this thread writes: it keeps the mutex until UnlockRead
                }
                m_mutex.Unlock();
            }
        }
    }
    void UnlockRead() {
        for (;;) {
            AkInt32 lCount = __atomic_load_n(&m_lCount, __ATOMIC_SEQ_CST);
            if (lCount < 0) {
                break;
            }
            AkInt32 lNew = lCount - 1;
            if (__atomic_compare_exchange_n(&m_lCount, &lCount, lNew, false, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST)) {
                if (lNew == 0 && __atomic_load_n(&m_lWaiters, __ATOMIC_SEQ_CST) > 0) {
                    nn::os::SignalEvent(&m_event);
                }
                return;
            }
        }
        m_mutex.Unlock();
    }

    volatile AkInt32 m_lCount;      // +0x0 (volatile, as the SDK's AkAtomic32: its store stays first in the ctor)
    nn::os::ThreadType* m_pOwner;   // +0x8
    CAkLock m_mutex;                // +0x10
    AkInt32 m_lWaiters;             // +0x30
    nn::os::EventType m_event;      // +0x38
};

#endif
