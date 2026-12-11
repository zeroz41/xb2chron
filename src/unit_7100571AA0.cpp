// Switch 2 only (Mercenaries Plus): GfWaveBattleGroupTable's voice chance and timer
// constructors (see classes/gf/unit_710054C580.h).
#include "classes/gf/unit_710054C580.h"

namespace gf {

GfWaveBattleGroupTable::VoiceChance::VoiceChance(TUnk_E3FD40* property, float chance, float otherChance)
    : m_property(property), m_chance(chance), m_otherChance(otherChance) {}

GfWaveBattleGroupTable::VoiceTimer::VoiceTimer(const VoiceChance& chance, float interval)
    : m_chance(chance), m_interval(interval), m_wait(interval), m_first(true) {}

// the table constructor (fn_7100571AE0) is in lane p69 wip (loop compare/index form differs)

}  // namespace gf
