#ifndef AK_TOOLS_COMMON_AKLOCK_H
#define AK_TOOLS_COMMON_AKLOCK_H

#include "nn/os.h"

// The sound engine's lock (SDK names CAkLock / AkAutoLock): a recursive nn::os mutex, value-initialized before
// InitializeMutex(recursive, level 0) (the meter manager's constructor clears its 0x20 bytes, then calls it).
class CAkLock {
public:
    CAkLock() { nn::os::InitializeMutex(&m_lock, true, 0); }
    ~CAkLock() { nn::os::FinalizeMutex(&m_lock); }
    void Lock() { nn::os::LockMutex(&m_lock); }
    void Unlock() { nn::os::UnlockMutex(&m_lock); }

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

#endif
