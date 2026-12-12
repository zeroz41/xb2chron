#include "gf/FileStaticVec3.h"
// Switch 2 only (Mercenaries Plus): the party's shared HP (GfWaveBattlePartyHp; the unit also holds the mover control
// GfWaveBattleMoverCtrl's code, not written yet); see their header. No symbol, RTTI or donor names the classes or this unit.
#include "classes/gf/unit_710056B020.h"
#include "classes/gf/unit_71005BA290.h"
#include "ml/MTRand.h"
#include "mm/Math.h"

namespace gf {

GfWaveBattlePartyHp::GfWaveBattlePartyHp() : m_hp(0), m_hpMax(0), m_lastRate(0.0f) {}

inline void GfWaveBattlePartyHp::resetMax() {
    if (static_cast<int>(m_members.size()) >= 1) {
        float rate = m_hpMax >= 1 ? static_cast<float>(m_hp) / static_cast<float>(m_hpMax) : 1.0f;
        m_hpMax = 0;
        for (TUnk_E3FD40* member : m_members) {
            m_hpMax += member->fn_71005BBFD0();
        }
        int hp = static_cast<int>(rate * static_cast<float>(m_hpMax));
        m_hp = hp < 1 ? 1 : (m_hpMax < hp ? m_hpMax : hp);
    } else {
        m_hp = 0;
        m_hpMax = 0;
    }
}

void GfWaveBattlePartyHp::fn_710056B040() { m_members.clear(); }

void GfWaveBattlePartyHp::fn_710056B060(TUnk_E3FD40* member) {
    m_members.push_back(member);
    resetMax();
}

void GfWaveBattlePartyHp::fn_710056B260() {
    if (m_hpMax < 1) {
        return;
    }
    float rate = static_cast<float>(m_hp) / static_cast<float>(m_hpMax);
    if (rate <= 0.2f && m_lastRate > 0.2f) {
        m_members[ml::mtRand(m_members.size())]->fn_71005BC810(5);
    }
    m_lastRate = rate;
}

void GfWaveBattlePartyHp::fn_710056B2E0(int hp) { m_hp = hp < 0 ? 0 : (m_hpMax < hp ? m_hpMax : hp); }

}  // namespace gf
