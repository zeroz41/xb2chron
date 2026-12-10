#ifndef ML_WORKUTIL_H
#define ML_WORKUTIL_H

#include "mtl/AllocHandle.h"
#include "mtl/MemManager.h"
#include "ml/WorkRootState.h"

namespace ml {
// the work objects' helpers (work_cpu.cpp)
class WorkUtil {
public:
    // the allocator work objects are made from
    static mtl::ALLOC_HANDLE getWorkMem();
    static void setDispLogH(bool dispLogH);
    // makes a work of type T under parent and enters it (instances: tl::TitleApp). Switch 2 names every work ""
    // (WorkRootState::initialize, Device::create and DeviceNx::createDevice pass lbl_7100C0A041, an empty string,
    // where 2.0.0 passed "WorkRoot", "DeviceNx", ...); the out-of-line createWork<DevFontNx> hands its name to the
    // work's constructor
    template <typename T>
    static T* createWork(const char* name, WorkObj* parent, bool flag) {
        T* work = new (getWorkMem(), nullptr, 0) T(name, parent);
        WorkRootState::entryWork(work, parent, flag);
        return work;
    }
};
}  // namespace ml

#endif
