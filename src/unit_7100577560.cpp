#include "classes/gf/unit_710054C580.h"
#include "classes/gf/GfFieldBgm.h"
#include "classes/gf/unit_71005455F0.h"

namespace gf {

void StateResultWin::fn_71005776D0(GfGameWaveBattle*, ai::State*) {}

void StateRetry::gevMapjump(gf::GEV gev, gf::MapjumpCallbackInfo const&) {
    if (gev == 4) {
        if (GfGameWaveBattle* battle = mm::mtl::PtrSingleton<GfGameWaveBattle>::sys()) {
            battle->fn_710054D120();
            battle->fn_710054D590()->fn_7100556C90();
            battle->fn_710054D6E0()->fn_710055FDF0();
            battle->fn_710054D480(true);
        }
    }
}

void StateSetupBattle::gevMapjump(gf::GEV gev, gf::MapjumpCallbackInfo const&) {
    if (gev == 4) {
        if (GfGameWaveBattle* battle = mm::mtl::PtrSingleton<GfGameWaveBattle>::sys()) {
            battle->fn_710054D480(true);
        }
    }
}

void StateStartBattle::fn_7100577BD0(GfGameWaveBattle* battle, ai::State*) {
    battle->fn_710054D590()->fn_7100556B70();
    mm::mtl::PtrSingleton<GfFieldBgm>::sys()->m_battleBgmOverride = true;
    battle->fn_710054D520();
}

void StateStartBattle::fn_7100577C20(GfGameWaveBattle* battle, ai::State*) {
    GfWaveBattleParty* party = battle->fn_710054D590();
    battle->fn_710054D630()->m_active = true;
    party->m_padSlots->m_switchOnRemove = true;
}

void StateWait::fn_7100578060(GfGameWaveBattle*, ai::State*) {}

void StateWait::fn_7100578070(GfGameWaveBattle*, ai::State*) {}

void StateWait::fn_7100578080(GfGameWaveBattle*, ::fw::UpdateInfo const&) {}

void StateWaitFadeIn::fn_7100578090(GfGameWaveBattle*, ai::State*) {}

void StateWaitFadeIn::fn_71005780A0(GfGameWaveBattle*, ai::State*) {}

}  // namespace gf
