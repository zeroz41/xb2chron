// Switch 2 only (Mercenaries Plus): an attack's timed battle sounds (WaveAttackSeList; see its header). The unit runs
// to 0x71005ACB70: after the list's step come the vector length-error helper its add calls (0x71005ACB50), then
// EnemyStateAttackBegin's unit.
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

void WaveAttackSeList::fn_71005ACA80(float time) {
    float delta = time - m_time;
    m_time = time;
    if (m_ses.empty() || delta == 0.0f) {
        return;
    }
    for (WaveAttackSe* se : m_ses) {
        if (se->m_disabled) {
            continue;
        }
        float now = m_time;
        if (se->m_start <= now && se->m_start > now - delta) {
            se->m_player->fn_71005B13E0(se->m_name.m_str, se->m_rate);
            se->m_start += se->m_volume;
        }
        if (se->m_end <= now) {
            se->m_disabled = true;
        }
    }
}

}  // namespace gf
