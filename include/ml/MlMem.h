#ifndef ML_MLMEM_H
#define ML_MLMEM_H

#include "mtl/AllocHandle.h"

namespace ml {

// monolib's memory handles (LibMain.cpp defines them; fw::FrameworkMemory::getMem hands kinds 1 and 2 out). 1.0.0
// also had addExtMem, removeExtMem, getExtMemNum, getExtMem and isDebug; 3.0.1's linker dropped them
class MlMem {
public:
    // the access setMemoryPermission grants (its values are not known: the release build ignores it)
    enum AccessMode {};

    static void initialize();
    static void terminate();
    static void setProductMem(mtl::ALLOC_HANDLE handle);
    static mtl::ALLOC_HANDLE getProductMem();
    static void setDebugMem(mtl::ALLOC_HANDLE handle);
    static mtl::ALLOC_HANDLE getDebugMem();
    static void setGraphicMem(mtl::ALLOC_HANDLE handle);
    static mtl::ALLOC_HANDLE getGraphicMem();
    // empty in the release build (no caller)
    static void setMemoryPermission(void* addr, unsigned long size, AccessMode mode);
};

}  // namespace ml

#endif
