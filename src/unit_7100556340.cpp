#include "gf/FileStaticVec3.h"  // Switch 2: this unit constructs its two constants
#include "classes/gf/unit_710054C580.h"
#include "classes/gf/BgmBattle.h"
#include "classes/gf/SCOM_BATTLE_BGM.h"

// Switch 2 only (Mercenaries Plus): GfWaveBattleParty's small members (see its header).

namespace gf {

void GfWaveBattleParty::fn_7100556A50() {
}

void GfWaveBattleParty::fn_7100556B50(unsigned int& waveId) {
    if (m_clock != nullptr) {
        m_clock->fn_710056AEB0(waveId);
    }
}

void GfWaveBattleParty::fn_7100556BB0() {
    m_outcome = 0;
}

int GfWaveBattleParty::fn_7100556C80() {
    return m_outcome;
}

void GfWaveBattleParty::fn_7100556C90() {
    m_owner->fn_710054D670()->fn_710055DAE0();
    if (BgmBattle* bgm = BgmBattle::sys()) {
        bgm->stopBGM(0.0f);
    }
    SCOM_BATTLE_BGM::create(0);
}

}  // namespace gf
