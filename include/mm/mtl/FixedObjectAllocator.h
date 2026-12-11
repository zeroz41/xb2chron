#ifndef MM_MTL_FIXEDOBJECTALLOCATOR_H
#define MM_MTL_FIXEDOBJECTALLOCATOR_H

#include "mm/MMStdBase.h"
#include "mm/mtl/Bitflag.h"
#include <new>

// mm_lib's mm_mtl/internal/fixed_object_allocator.h, as the including file's include path named it (see
// mm/mtl/FixStr.h); only monolib_mm's citation is known so far
#define MM_MTL_FIXED_OBJECT_ALLOCATOR_PATH \
    "D:/Monolithsoft/BF2/prog/libs/monolib_mm/proj/windows/../../../MCL/mm_lib/source\\mm_mtl/internal/fixed_object_allocator.h"

namespace mm { namespace mtl {

// N objects of T in place, a flag per slot (mm_mtl/internal/fixed_object_allocator.h; its assertions name the count
// `m_allocated` and test `valid_pointer(p)`). The class's name follows the file's; it and the other members' names
// are not the original's. Layout per ml::DevFileArchiveNx::Param (T of 0x118 bytes, N 40 on Switch 2).
template <typename T, unsigned long N>
class FixedObjectAllocator {
public:
    FixedObjectAllocator() : m_allocated(0), m_capacity(N) { m_used.reset(); }
    // each flag in its word: ml::DevFileArchiveNx::Param's destructor (N 40, 0x7100BA3D20) indexes the word by i >> 5
    ~FixedObjectAllocator() {
        for (unsigned int i = 0; i < m_capacity; i++) {
            if (m_used.testWord(i)) {
                m_used.resetAt(i);
            }
        }
        m_allocated = 0;
    }

    // a free slot's object, constructed (mtl::MemManager::Region's copy 0x71006E8910); not written yet
    T* allocate();
    // the first free slot's object, constructed, and its slot in index; nullptr when every slot is in use (Switch 2's
    // mtl::MemManager::Region copy is inlined into fn_7100BD8180, which makes the handle from the slot)
    T* allocate(unsigned int* index) {
        for (unsigned int i = 0; i < m_capacity; i++) {
            if (m_allocated == N) {
                break;
            }
            if (!m_used.testAt(i)) {
                T* p = new (&m_buffer[i * static_cast<unsigned int>(sizeof(T))]) T;
                m_used.setAt(i);
                ++m_allocated;
                *index = i;
                return p;
            }
        }
        return nullptr;
    }
    // the object in slot index while the slot is in use, else nullptr (Switch 2's MemManager looks a handle's region
    // up with it; the name is not the original's)
    T* get(unsigned int index) {
        if (!used(index)) {
            return nullptr;
        }
        return at(index);
    }
    // whether slot index is in range and in use (Switch 2's MemManager::maxAllocSize and getMemoryInfo test it, then
    // read the slot with at(); the name is not the original's)
    bool used(unsigned int index) const {
        if (index >= N) {
            return false;
        }
        return m_used.testAt(index);
    }
    // the object in slot index, unchecked (Switch 2's MemManager::create(ALLOC_HANDLE, ..., file, line) reads its
    // parent's region with it: no bound or flag test; the name is not the original's)
    T* at(unsigned int index) {
        return reinterpret_cast<T*>(reinterpret_cast<unsigned long*>(m_buffer) + index * static_cast<unsigned int>(sizeof(T) / sizeof(unsigned long)));
    }
    // the slot at index constructed, none when it is in use (DevFileTh::Impl::checkValidFile walks the slots from a
    // cursor with it); not written yet
    T* allocate(unsigned int index);
    // gives p's slot back: its object destroyed and its flag cleared (Region's copy 0x71006E8600)
    void deallocate(T* p) {
        if (p == nullptr) {
            return;
        }
#line 240 MM_MTL_FIXED_OBJECT_ALLOCATOR_PATH
        MM_ASSERT(m_allocated > 0);
        unsigned int index = index_of(p);
        p->~T();
        m_used.resetAt(index);
        --m_allocated;
    }
    // every slot given back (Region's copy 0x71006EB948)
    void clear() {
        for (unsigned int i = 0; i < m_capacity; i++) {
            if (m_used[i]) {
                T* p = reinterpret_cast<T*>(reinterpret_cast<unsigned long*>(m_buffer) + i * static_cast<unsigned int>(sizeof(T)) / sizeof(unsigned long));
                if (p != nullptr) {
                    p->~T();
                }
                m_used.resetAt(i);
            }
        }
        m_allocated = 0;
    }
    // p's slot (deallocate's; the name is not the original's)
    unsigned int index_of(const T* p) const {
#line 86 MM_MTL_FIXED_OBJECT_ALLOCATOR_PATH
        MM_ASSERT(valid_pointer(p));
        return static_cast<unsigned int>(static_cast<unsigned long>(reinterpret_cast<const unsigned char*>(p) - m_buffer) /
                                         sizeof(T));
    }
    // whether p is inside the slots (index_of's assertion; the name is the assertion's)
    bool valid_pointer(const T* p) const {
        return reinterpret_cast<const unsigned char*>(p) <= &m_buffer[N * sizeof(T)] &&
               &m_buffer[0] <= reinterpret_cast<const unsigned char*>(p);
    }

    unsigned char m_buffer[sizeof(T) * N];  // the slots
    Bitflag<N> m_used;  // a flag per slot in use
    unsigned int m_allocated;  // the slots in use
    unsigned int m_capacity;  // N
};

}}  // namespace mm::mtl

#endif
