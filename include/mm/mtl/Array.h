#ifndef MM_MTL_ARRAY_H
#define MM_MTL_ARRAY_H

#include <new>
#include <stddef.h>

#include "classes/mm/mtl/IAllocator.h"
#include "mm/MMStdBase.h"

// mm_lib's array.h, as the including file's include path named it (see mm/mtl/FixStr.h)
#ifdef MM_LIB_FROM_LIBS
#define MM_MTL_ARRAY_PATH "../../../mcl/mm_lib/source\\mm_mtl/array.h"
#else
#define MM_MTL_ARRAY_PATH "D:/Monolithsoft/BF2/prog/application/BF2//../../libs/mcl/mm_lib/source\\mm_mtl/array.h"
#endif

namespace mm { namespace mtl {

}}  // namespace mm::mtl
#include <vector>
#include "mm/mtl/StlAllocator.h"
namespace mm { namespace mtl {
// Switch 2's is libc++'s std::vector over an StlAllocator, 0x20 bytes: fw::ScriptManager's constructor stores the
// allocator at 0x38 after three null words at 0x20 and resizes it (fn_7100193B60), its destructor walks
// (end - begin) / 0x240 scripts; ui::UIShape's destructor empties both arrays by setting the end to the begin and frees
// them through the allocator at +0x18; gf::GfMenuObjShop's constructor stores its allocator at 0x148 (0x140 on
// Switch 1), and every member after an array is 8 bytes further on (fw::PointerMap, ui::UIBuildInfoUIO)
template <typename T>
class Array : public std::vector<T, StlAllocator<T> > {
    typedef std::vector<T, StlAllocator<T> > base;
public:
    Array() : base(StlAllocator<T>(nullptr)) {}
    explicit Array(IAllocator* allocator) : base(StlAllocator<T>(allocator)) {}
    void setAllocator(IAllocator* allocator) {
        if (base::get_allocator().m_allocator != allocator) {
            base(StlAllocator<T>(allocator)).swap(*this);
        }
    }
    // Switch 1's reserve constructs every element: the vector's resize
    void reserve(size_t size) { base::resize(size); }
    T* begin() { return base::data(); }
    T* end() { return base::data() + base::size(); }
    const T* begin() const { return base::data(); }
    const T* end() const { return base::data() + base::size(); }
    void fill(const T& value) {
        for (size_t i = 0; i < base::size(); i++) {
            (*this)[i] = value;
        }
    }
};

}}  // namespace mm::mtl

#endif
