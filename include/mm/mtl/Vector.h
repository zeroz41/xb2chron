#ifndef MM_MTL_VECTOR_H
#define MM_MTL_VECTOR_H

#include <new>
#include <stddef.h>

#include "classes/mm/mtl/IAllocator.h"
#include "mm/MMStdBase.h"
#include "mm/mtl/Algorithm.h"

// mm_lib's vector.h, as the including file's include path named it (see mm/mtl/FixStr.h)
#ifdef MM_LIB_FROM_LIBS
#define MM_MTL_VECTOR_PATH "../../../mcl/mm_lib/source\\mm_mtl/vector.h"
#elif defined(MM_LIB_FROM_LAYER)
#define MM_MTL_VECTOR_PATH "D:/Monolithsoft/BF2/prog/libs/layer/proj/windows/../../../mcl/mm_lib/source\\mm_mtl/vector.h"
#elif defined(MM_LIB_FROM_XBRD)
// xbrd's (ml::DrLightObjGlobalIBL::drawVertex's index assertion cites it so)
#define MM_MTL_VECTOR_PATH "D:/Monolithsoft/BF2/prog/libs/xbrd/proj/windows/../../../mcl/mm_lib/source\\mm_mtl/vector.h"
#else
#define MM_MTL_VECTOR_PATH "D:/Monolithsoft/BF2/prog/application/BF2//../../libs/mcl/mm_lib/source\\mm_mtl/vector.h"
#endif

namespace mm { namespace mtl {

#ifdef XC2_SW2
}}  // namespace mm::mtl
#include <vector>
namespace mm { namespace mtl {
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
template <typename T>
class Vector : public std::vector<T, StlAllocator<T> > {
    typedef std::vector<T, StlAllocator<T> > base;
public:
    typedef T* iterator;
    explicit Vector(IAllocator* allocator = nullptr) : base(StlAllocator<T>(allocator)) {}
    iterator begin() { return base::data(); }
    iterator end() { return base::data() + base::size(); }
    const T* begin() const { return base::data(); }
    const T* end() const { return base::data() + base::size(); }
    bool valid_iterator(const T* it) const { return begin() <= it && it <= end(); }
    IAllocator* getAllocator() const { return base::get_allocator().m_allocator; }
    static size_t defaultAlignment() { return __alignof__(T) > 8 ? __alignof__(T) : 8; }
    void reserve(size_t capacity, size_t = 0) { base::reserve(capacity); }
    void expand(size_t capacity, size_t) { base::reserve(capacity); }
    void extend(size_t size, size_t, const T& value) { base::resize(size, value); }
    void extend(size_t size, size_t) { base::resize(size); }
    iterator erase(iterator it) { return &*base::erase(base::begin() + (it - begin())); }
    iterator insert(iterator it, const T& value) { return &*base::insert(base::begin() + (it - begin()), value); }
    void setAllocator(IAllocator* allocator) {
        if (getAllocator() != allocator) {
            base(StlAllocator<T>(allocator)).swap(*this);
        }
    }
    void destroy() { base(StlAllocator<T>(nullptr)).swap(*this); }
};
#else
// a growable array in memory from an allocator
template <typename T>
class Vector {
public:
    typedef T* iterator;

    explicit Vector(IAllocator* allocator = nullptr)
        : m_buffer(nullptr), m_size(0), m_capacity(0), m_alignment(16), m_allocator(allocator) {}
    ~Vector() { destroy(); }
    // a copy of other's elements from its allocator (ui::UIObjBuildData's ObjData copies its parameters so)
    Vector(const Vector& other)
        : m_buffer(nullptr), m_size(0), m_capacity(0), m_alignment(16), m_allocator(other.m_allocator) {
        *this = other;
    }
    Vector& operator=(const Vector& other) {
        if (this != &other) {
            assign(other);
        }
        return *this;
    }

    iterator begin() {
#line 68 MM_MTL_VECTOR_PATH
        MM_ASSERT(m_buffer != 0);
        return m_buffer;
    }
    iterator end() { return begin() + m_size; }
    const T* begin() const {
#line 60 MM_MTL_VECTOR_PATH
        MM_ASSERT(m_buffer != 0);
        return m_buffer;
    }
    const T* end() const { return begin() + m_size; }
    // the buffer without vector.h's assertion (anm::MirrorAnimation::sampleTrucks hands it on unchecked; the name is
    // not the original's)
    T* data() { return m_buffer; }
    bool valid_iterator(const T* it) const { return begin() <= it && it <= end(); }
    size_t size() const { return m_size; }
    size_t capacity() const { return m_capacity; }
    IAllocator* getAllocator() const { return m_allocator; }
    T& operator[](size_t index) {
#line 338 MM_MTL_VECTOR_PATH
        MM_ASSERT(m_buffer != 0);
#line 339 MM_MTL_VECTOR_PATH
        MM_ASSERT(index < size());
        return m_buffer[index];
    }
    const T& operator[](size_t index) const {
#line 345 MM_MTL_VECTOR_PATH
        MM_ASSERT(m_buffer != 0);
#line 346 MM_MTL_VECTOR_PATH
        MM_ASSERT(index < size());
        return m_buffer[index];
    }

    // the alignment allocations ask for unless told otherwise: the element's, 8 at least (GfFieldDmgManager's
    // 4-aligned BdatInfo rows ask for 8, wnd::ConpoundWind's 16)
    static size_t defaultAlignment() { return __alignof__(T) > 8 ? __alignof__(T) : 8; }

    // the last element (inline: GfFieldDmgManager::gevMapjump fills the row it pushes through it; its index access
    // is a third accessor of vector.h's, past operator[]'s lines; the names are not the original's)
    T& back() {
#line 333 MM_MTL_VECTOR_PATH
        MM_ASSERT(0 < m_size);
        return at(m_size - 1);
    }
    T& at(size_t index) {
#line 352 MM_MTL_VECTOR_PATH
        MM_ASSERT(m_buffer != 0);
#line 353 MM_MTL_VECTOR_PATH
        MM_ASSERT(index < size());
        return m_buffer[index];
    }

    void expand(size_t capacity, size_t alignment);
    // other's allocator, alignment and room, and a copy of its elements (3.0.1 has
    // Vector<ui::UIObjBuildData::Parameter>'s out of line)
    void assign(const Vector& other);
    // room for capacity elements, allocated at the given alignment (the name is not the original's: wnd::WindProbe's
    // constructor and ui::UIListInfo::setup inline it). The non-null buffer case comes first: with the allocation
    // first, gf::GfMenuObjGiftBox::initialize places the copy of the new capacity after the stores instead of before
    void reserve(size_t capacity, size_t alignment = defaultAlignment()) {
#line 483 MM_MTL_VECTOR_PATH
        MM_ASSERT(m_allocator && "yet setAllocator");
        if (capacity > m_capacity) {
            m_alignment = alignment;
            if (m_buffer != nullptr) {
                if (static_cast<long>(capacity - m_capacity) > 0) {
                    expand(capacity, m_alignment);
                }
            } else {
                m_buffer = static_cast<T*>(m_allocator->allocate(capacity * sizeof(T), m_alignment));
                m_capacity = capacity;
            }
        }
    }
    void extend(size_t size, size_t alignment, const T& value);
    void resize(size_t size, const T& value);
    // the same, default-constructing the new elements (wnd::GlobalWindManager::setup's Vector<ConpoundWind>)
    void extend(size_t size, size_t alignment);
    void resize(size_t size);
    void push_back(const T& value);
    // removes the element at it, moving the ones after it down (vector.h's assertion `valid_iterator(it)`)
    iterator erase(iterator it);
    // value placed before it, moving it and the ones after it up (vector.h's assertions at lines 639 to 653;
    // 3.0.1 has Vector<fw::ResourceObject*>'s out of line, in ResourceManager.cpp; defined below)
    iterator insert(iterator it, const T& value);
    void pop_back() {
        if (m_size != 0) {
            --m_size;
            if (T* element = &begin()[m_size]) {
                element->~T();
            }
        }
    }
    // the allocator the buffer comes from: a different one frees the buffer first
    void setAllocator(IAllocator* allocator) {
        if (m_allocator != allocator) {
            destroy();
            m_allocator = allocator;
        }
    }
    // the original's callers of an out-of-line destruct_n test the buffer, then the size, before the call
    // (GfGmkLocatorAtlas's destructor, GmkRoutedEnemy's)
    void clear() {
        if (m_buffer != nullptr && m_size != 0) {
            destruct_n(m_buffer, m_size);
        }
        m_size = 0;
    }
    void destroy();

private:
    T* m_buffer;
    size_t m_size;
    size_t m_capacity;
    size_t m_alignment;  // what the buffer's allocations ask the allocator for
    IAllocator* m_allocator;
};
#endif

// constructs n value-initialized objects from first on. A function of its own: the loop is optimized before it is
// inlined, so the caller's test of n against the old size does not fold its own n != 0 test (Vector<skd::Node>,
// Vector<wnd::ConpoundWind>, Vector<skd::ShpereCollObj>'s extend: a `cbz` on the count, then a memset of
// count * sizeof(T))
namespace mtl_detail {
// the loop itself (int_to_type<0>: a type with a constructor to run). 3.0.1 keeps it out of line where the
// constructor is big (mtl_detail::construct_n<gmk::GmkAreaBgm>, <gmk::GmkEnemy>, <gmk::GmkSalvage>)
template <typename T>
inline void construct_n(T* first, size_t n, int_to_type<0>) {
    for (size_t i = 0; i < n; ++i) {
        new (&first[i]) T();
    }
}
}  // namespace mtl_detail

// out of line for the gimmicks embedding a GmkPhantom (construct_n<gmk::GmkSe>, <gmk::GmkTrigger>, ...)
// not declared inline: clang 3.9 then inlines it below cost 275, not 325 (construct_n<gmk::GmkSe> costs 295)
template <typename T>
void construct_n(T* first, size_t n) {
    mtl_detail::construct_n(first, n, int_to_type<0>());
}

#ifndef XC2_SW2
template <typename T>
void Vector<T>::expand(size_t capacity, size_t alignment) {
    size_t size = m_size;
#line 92 MM_MTL_VECTOR_PATH
    MM_ASSERT(m_allocator != 0);
    T* ptr = static_cast<T*>(m_allocator->allocate(capacity * sizeof(T), alignment));
#line 94 MM_MTL_VECTOR_PATH
    MM_ASSERT(ptr != 0);
    if (m_buffer != nullptr) {
        copy_construct_n(m_buffer, size, ptr);
        clear();
#line 103 MM_MTL_VECTOR_PATH
        MM_ASSERT(m_allocator);
        m_allocator->deallocate(m_buffer);
        m_buffer = nullptr;
    }
    m_buffer = ptr;
    m_capacity = capacity;
    m_size = size;
}

template <typename T>
void Vector<T>::assign(const Vector& other) {
    m_allocator = other.m_allocator;
    m_alignment = other.m_alignment;
    m_capacity = other.m_capacity;
    if (m_capacity != 0 && m_allocator != nullptr) {
        m_buffer = static_cast<T*>(m_allocator->allocate(other.m_capacity * sizeof(T), m_alignment));
        const T* first = other.begin();
        if (first != other.end()) {
            // the original calls mtl_detail::copy_construct_n<std::pair<GF_OBJ_HANDLE*, gmk::GmkRouteNavi>> (int_to_type<0>)
            copy_construct_n(first, other.m_capacity, begin());
            m_size = other.m_size;
        }
    }
}

template <typename T>
void Vector<T>::extend(size_t size, size_t alignment, const T& value) {
    size_t oldSize = m_size;
    T* ptr = static_cast<T*>(m_allocator->allocate(size * sizeof(T), alignment));
    uninitialized_copy_n(begin(), oldSize, ptr);
    if (oldSize < size) {
        uninitialized_fill_n(ptr + oldSize, size - oldSize, value);
    }
    clear();
    if (m_buffer != nullptr) {
#line 195 MM_MTL_VECTOR_PATH
        MM_ASSERT(m_allocator);
        m_allocator->deallocate(m_buffer);
        m_buffer = nullptr;
    }
    m_buffer = ptr;
    m_capacity = size;
    m_size = size;
}

template <typename T>
void Vector<T>::extend(size_t size, size_t alignment) {
    size_t oldSize = m_size;
    T* ptr = static_cast<T*>(m_allocator->allocate(size * sizeof(T), alignment));
    // a block copy (GfFieldDmgManager's BdatInfo rows) or by index (wnd::ConpoundWind's inline; skd::Node's out of
    // line)
    copy_construct_n(begin(), oldSize, ptr);
    if (oldSize < size) {
        size_t count = size - oldSize;
        T* element = ptr + oldSize;
        if (!__is_scalar(T)) {  // a pointer or scalar is left as it is (skd::Dynamics' solvers, Vector<short>)
            construct_n(element, count);
        }
    }
    clear();
    if (m_buffer != nullptr) {
#line 154 MM_MTL_VECTOR_PATH
        MM_ASSERT(m_allocator);
        m_allocator->deallocate(m_buffer);
        m_buffer = nullptr;
    }
    m_buffer = ptr;
    m_capacity = size;
    m_size = size;
}

template <typename T>
void Vector<T>::resize(size_t size) {
    if (m_size == size) {
        return;
    }
    m_alignment = defaultAlignment();
    if (m_buffer == nullptr) {
        m_buffer = static_cast<T*>(m_allocator->allocate(size * sizeof(T), m_alignment));
        m_capacity = size;
        T* element = begin();
        if (!__is_scalar(T)) {  // a pointer or scalar is left as it is (skd::Dynamics' solvers, Vector<short>)
            construct_n(element, size);
        }
        m_size += size;
        return;
    }
    if (static_cast<long>(size - m_capacity) > 0) {
        extend(size, m_alignment);
        return;
    }
    long count = static_cast<long>(size - m_size);
    if (count < 0) {
        for (count = -count; count > 0; --count) {
            pop_back();
        }
    } else if (count != 0) {
        T* element = m_buffer + m_size;
        if (!__is_scalar(T)) {  // a pointer or scalar is left as it is (skd::Dynamics' solvers, Vector<short>)
            construct_n(element, static_cast<size_t>(count));
        }
        m_size += count;
    }
}

template <typename T>
void Vector<T>::resize(size_t size, const T& value) {
    if (m_size == size) {
        return;
    }
    // 8 at least, as resize(size): Vector<bool>'s and Vector<short>'s store 8
    m_alignment = defaultAlignment();
    if (m_buffer == nullptr) {
        T* ptr = static_cast<T*>(m_allocator->allocate(size * sizeof(T), m_alignment));
        m_buffer = ptr;
        m_capacity = size;
        m_size = size;
        if (size != 0) {
            size_t i = 0;
            do {
                if (T* element = &begin()[i]) {
                    new (element) T(value);
                }
                ++i;
            } while (i != size);
        }
        return;
    }
    if (static_cast<long>(size - m_capacity) > 0) {
        extend(size, m_alignment, value);
        return;
    }
    long count = static_cast<long>(size - m_size);
    if (count < 0) {
        for (count = -count; count > 0; --count) {
            pop_back();
        }
    } else {
        for (; count > 0; --count) {
            push_back(value);
        }
    }
}

template <typename T>
void Vector<T>::push_back(const T& value) {
    if (m_size == m_capacity) {
        size_t capacity = m_capacity * 2;
        expand(m_capacity != 0 ? capacity : 16, m_alignment);
    }
#line 385 MM_MTL_VECTOR_PATH
    MM_ASSERT(m_buffer);
    if (T* element = &begin()[m_size]) {
        new (element) T(value);
    }
    ++m_size;
}

// value goes in at it; the ones from it on move up one. 3.0.1 divides it - begin() two ways: exactly (signed) for the
// count moved, and the byte offset unsigned for the place after expand (Vector<fw::ResourceObject*>'s `and ~7`,
// Vector<gf::MenuBladeInfo>'s umulh). The end slot is default-constructed first, after a null test (a begin()
// assertion; Vector<gf::MenuBladeInfo>'s keeps the test and its constructor's two stores)
template <typename T>
typename Vector<T>::iterator Vector<T>::insert(iterator it, const T& value) {
#line 639 MM_MTL_VECTOR_PATH
    MM_ASSERT(valid_iterator(it));
#line 640 MM_MTL_VECTOR_PATH
    MM_ASSERT(m_allocator != 0);
#line 641 MM_MTL_VECTOR_PATH
    MM_ASSERT(m_buffer);
    iterator first = begin();
    size_t index = it - first;
    size_t prevSize = m_size;
    if (prevSize == m_capacity) {
        size_t offset = ((char*)it - (char*)first) / sizeof(T);
        expand(prevSize != 0 ? prevSize * 2 : 16, m_alignment);
        it = m_buffer + offset;
    } else {
#line 653 MM_MTL_VECTOR_PATH
        MM_ASSERT(prevSize < m_capacity);
    }
    if (T* element = end()) {
        new (element) T;
    }
    if (it != end()) {
        move_n(it, prevSize - index, it + 1);
    }
    *it = value;
    ++m_size;
    return it;
}

template <typename T>
typename Vector<T>::iterator Vector<T>::erase(iterator it) {
#line 674 MM_MTL_VECTOR_PATH
    MM_ASSERT(valid_iterator(it));
    iterator last = end();
    if (it != last) {
        // one memcpy only for a T with a trivial copy constructor (as copy_construct_n tests):
        // Vector<ui::UIParticleEmitter::Particle> (trivially assignable, but mm::Vec2's user copy constructor) assigns
        // element by element (a memcpy of 0x60 each); Vector<std::pair<PopInfo*, GF_OBJ_HANDLE*>> (libc++'s pair:
        // user-written assignments, defaulted copy constructor) is one memcpy
        if (__has_trivial_copy(T)) {
            memcpy(it, it + 1, (last - (it + 1)) * sizeof(T));
        } else {
            // the ones after it assigned down one by one (Vector<ui::UIGroup::RootObjInfo>'s: a FixStr's copy)
            copy_forward(it + 1, last, it);
        }
        --m_size;
        // the last element's old place: a call of begin(), and a null test of the slot before its destructor
        if (T* element = end()) {
            element->~T();
        }
    }
    return it;
}

template <typename T>
void Vector<T>::destroy() {
    clear();
    if (m_buffer != nullptr) {
#line 455 MM_MTL_VECTOR_PATH
        MM_ASSERT(m_allocator);
        m_allocator->deallocate(m_buffer);
        m_buffer = nullptr;
    }
    m_allocator = nullptr;
    m_capacity = 0;
}

#endif

}}  // namespace mm::mtl

#endif
