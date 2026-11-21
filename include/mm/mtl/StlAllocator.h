#ifndef MM_MTL_STLALLOCATOR_H
#define MM_MTL_STLALLOCATOR_H

#ifdef XC2_SW2
#include <type_traits>
#include <stddef.h>
#include "classes/mm/mtl/IAllocator.h"

namespace mm { namespace mtl {

// Switch 2's libc++ containers (mm::mtl::Vector and Map) take their memory through it: one IAllocator pointer, carried
// along when a container is copied, moved or swapped (std::vector's and std::map's last words: ai::Hfsm's queue,
// anm::StateMachine's maps). The name is not the original's.
template <class T>
struct StlAllocator {
    typedef T value_type;
    typedef std::true_type propagate_on_container_copy_assignment;
    typedef std::true_type propagate_on_container_move_assignment;
    typedef std::true_type propagate_on_container_swap;
    IAllocator* m_allocator;
    StlAllocator(IAllocator* a = nullptr) : m_allocator(a) {}
    template <class U>
    StlAllocator(const StlAllocator<U>& o) : m_allocator(o.m_allocator) {}
    T* allocate(size_t n) { return static_cast<T*>(m_allocator->allocate(n * sizeof(T), alignof(T))); }
    void deallocate(T* p, size_t) { m_allocator->deallocate(p); }
    bool operator==(const StlAllocator& o) const { return m_allocator == o.m_allocator; }
    bool operator!=(const StlAllocator& o) const { return m_allocator != o.m_allocator; }
};

}}  // namespace mm::mtl
#endif

#endif
