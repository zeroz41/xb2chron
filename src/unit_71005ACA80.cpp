#include "gf/FileStaticVec3.h"
// Switch 2 only (Mercenaries Plus): WaveAttackSeList's step (see classes/gf/unit_71005AC750.h).
// Split note: this belongs to unit_71005AC750's TU (0x71005ACB50 is the vector length-error helper the SE list's
// add calls; 0x71005ACB70 starts an enemy state class), so unit_71005AC750 should run to 0x71005ACB70.
#include "classes/gf/unit_71005AC750.h"

namespace gf {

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
