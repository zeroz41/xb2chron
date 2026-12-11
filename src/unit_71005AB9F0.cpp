// Switch 2 only (Mercenaries Plus): an attack's timed events (WaveAttackTimeline; see its header)
#include "classes/gf/unit_71005AB9F0.h"

namespace gf {

WaveAttackTimeline::WaveAttackTimeline(mm::mtl::IAllocator* allocator)
    : m_allocator(allocator), m_entries(allocator), m_time(0.0f), m_restart(true) {
    m_entries.reserve(4);
}

WaveAttackTimeline::~WaveAttackTimeline() {
    fn_71005ABB60();
}

void WaveAttackTimeline::fn_71005ABB60() {
    for (Entry*& entry : m_entries) {
        if (entry != nullptr) {
            delete entry;
            entry = nullptr;
        }
    }
    m_entries.clear();
}

}  // namespace gf
