#ifndef CLASSES_MM_MTL_LIST_H
#define CLASSES_MM_MTL_LIST_H

#include <list>
#include "mm/mtl/StlAllocator.h"

namespace fw { class SoundPack; }
namespace fw { class SoundSsdBank; }
namespace fw { class SoundSsdSource; }
namespace fw { class UpdatableObject; }
namespace ml { class DrLightObjGlobalIBL; }
namespace ssd { class SoundHandle; }

namespace mm { namespace mtl {
// Switch 2's is libc++'s std::list over an StlAllocator, 0x20 bytes, no table (the end's links, the count, the
// allocator): fw::ColiManager::Impl::registObject news 0x20 bytes for a contact list and stores the links to itself,
// a zero count and the allocator; fw::UpdatableGroup's constructor stores the same at 0x10 and reserves nothing, its
// registObject allocates 0x18-byte nodes (links, value) through the allocator one at a time. (Switch 1's was mm_lib's
// reslist with a table, a node pool and a reserve.)
template <typename T0>
class List : public std::list<T0, StlAllocator<T0> > {
    typedef std::list<T0, StlAllocator<T0> > base;

public:
    List() : base(StlAllocator<T0>(nullptr)) {}
    explicit List(IAllocator* allocator) : base(StlAllocator<T0>(allocator)) {}
};
}}  // namespace mm::mtl

#endif
