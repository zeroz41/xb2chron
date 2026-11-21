#ifndef CLASSES_FW_SOUNDREFERENCEOBJECT_H
#define CLASSES_FW_SOUNDREFERENCEOBJECT_H

#ifdef XC2_SW2
#include <atomic>
#endif

namespace fw {
// table none (its derived classes'): a sound object that counts its references (sound_ssd_drv.cpp's release
// asserts `m_RefCount > 0`, destroys the object through slot 0 and frees it with mtl::MemManager::deallocate
// when the count reaches 0)
class SoundReferenceObject {
public:
    SoundReferenceObject() : m_RefCount(0) {}
    virtual ~SoundReferenceObject() {}  // slot 0
    // one more reference (mm::mtl::IntrusivePtr's; the name is not the original's)
    int addRef() {
        ++m_RefCount;
        return m_RefCount;  // Switch 2 reads the count back after the increment (as ReferenceObject's addRef)
    }
    int release();

#ifdef XC2_SW2
    std::atomic<int> m_RefCount;  // Switch 2 counts atomically (ldaddal)
#else
    int m_RefCount;
#endif
};
}  // namespace fw

#endif
