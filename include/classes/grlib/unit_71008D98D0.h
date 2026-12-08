#ifndef CLASSES_GRLIB_UNIT_71008D98D0_H
#define CLASSES_GRLIB_UNIT_71008D98D0_H

#include "nvn/nvn.h"

namespace grlib {

// Three empty hooks (each a bare `ret` in the release build) the memory pool code calls around an NVN pool's life;
// their owner and names are not known. CGLibMemPool::setupBuffer and CGLibVtlMemPool::setupBuffer call
// fn_71008D98F0 with the storage before building the pool and fn_71008D98D0 with the pool after initializing it;
// CGLibSystemContext::fn_71008EADD0 calls fn_71008D98E0 with the pool before finalizing it.
void fn_71008D98D0(NVNmemoryPool* pool, void* buffer, unsigned long size);
void fn_71008D98E0(NVNmemoryPool* pool);
void fn_71008D98F0(void* buffer, unsigned long size);

}  // namespace grlib

#endif
