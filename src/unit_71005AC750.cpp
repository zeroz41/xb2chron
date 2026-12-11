// Switch 2 only (Mercenaries Plus): an attack's timed battle sounds (WaveAttackSeList; see its header)
#include "classes/gf/unit_71005AC750.h"

namespace gf {

WaveAttackSeList::WaveAttackSeList(mm::mtl::IAllocator* allocator) : m_allocator(allocator), m_ses(allocator), m_time(0.0f) {
    m_ses.reserve(4);
}

WaveAttackSeList::~WaveAttackSeList() {
    fn_71005AC8C0();
}

void WaveAttackSeList::fn_71005AC8C0() {
    for (WaveAttackSe*& se : m_ses) {
        if (se != nullptr) {
            delete se;
            se = nullptr;
        }
    }
    m_ses.clear();
}

}  // namespace gf
