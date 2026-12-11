// Switch 2 only (Mercenaries Plus): GfWaveBattleGroupTable's voice queue (Voices) and a chance's one-value
// constructor (see classes/gf/unit_710054C580.h).
#include "classes/gf/unit_710054C580.h"
#include "classes/gf/unit_71005BA290.h"
#include "ml/MTRand.h"

namespace gf {

GfWaveBattleGroupTable::Voices::Voices() {}

void GfWaveBattleGroupTable::Voices::fn_71005719D0(float dt) {
    m_countdown.fn_710055F370(dt);
    if (m_countdown.m_finished == true && !m_properties.empty()) {
        m_handles.push_back(m_properties[0]->fn_71005BC810(6));
        m_properties.erase(m_properties.begin());
        if (!m_properties.empty()) {
            m_countdown.fn_710055F310(ml::mtRandf1(2.0f, 3.0f));
        }
    }
}

GfWaveBattleGroupTable::VoiceChance::VoiceChance(float chance)
    : m_property(nullptr), m_chance(chance), m_otherChance(chance) {}

}  // namespace gf
