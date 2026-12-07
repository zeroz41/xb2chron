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

}}  // namespace mm::mtl
#include <vector>
#include "mm/mtl/StlAllocator.h"
namespace mm { namespace mtl {
template <typename T>
class Vector : public std::vector<T, StlAllocator<T> > {
    typedef std::vector<T, StlAllocator<T> > base;
public:
    typedef T* iterator;
    // Switch 2's default-made vector takes the product memory's allocator (StlAllocator's default): its pointers are
    // zeroed before the allocator is fetched (ui::UIGroup::setup)
    Vector() {}
    explicit Vector(IAllocator* allocator) : base(StlAllocator<T>(allocator)) {}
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

}}  // namespace mm::mtl

#endif
