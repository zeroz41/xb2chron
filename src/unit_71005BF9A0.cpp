#include "classes/gf/unit_71005BF9A0.h"
#include "classes/gf/GfAllocatorManager.h"

namespace gf {

TUnk_E3FF08::TUnk_E3FF08()
    : m_ids(mm::mtl::StlAllocator<unsigned int>(getAllocator(ALLOCATOR(0)))), pad_40(0), m_restNum(0), m_totalNum(0) {}

TUnk_E3FF08::~TUnk_E3FF08() {}

bool TUnk_E3FF08::fn_71005BFB00(unsigned int id) const {
    return m_ids.find(id) != m_ids.end();
}

void TUnk_E3FF08::fn_71005BFC20(unsigned int id) {
    m_ids.insert(id);
}

}  // namespace gf
