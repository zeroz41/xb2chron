// Switch 2 only (Mercenaries Plus): the end-wave state's leave and step, the exec-battle state's members (see
// classes/gf/unit_710054C580.h).
#include "gf/FileStaticVec3.h"  // Switch 2: this unit constructs its two constants
#include "classes/gf/unit_710054C580.h"
#include "classes/gf/unit_710053DA00.h"
#include "classes/gf/unit_71005439D0.h"
#include "classes/gf/unit_71005455F0.h"
#include "classes/gf/unit_710056B020.h"
#include "classes/gf/unit_710056CEA0.h"
#include "classes/gmk/GmkMplus.h"

namespace gf {

void StateEndWave::fn_71005767D0(GfGameWaveBattle*, ai::State*) {}

void StateEndWave::fn_71005767E0(GfGameWaveBattle* battle, ::fw::UpdateInfo const& info) {
    GfWaveBattleParty* party = battle->fn_710054D590();
    party->m_projectiles->fn_710056D720(info);
    party->m_hitWorld->fn_7100544680();
    battle->fn_710054D6B0()->fn_710056F980(info);
    battle->fn_710054D6C0()->fn_7100571880(info);
    battle->fn_710054D6D0()->fn_7100573C00(info);
    party->m_effectWorks->fn_7100552B60();
    m_data.fn_710055F370(info.m_deltaTime);
    if (m_data.m_running) {
        return;
    }
    m_data.fn_710055F360();
    if (!battle->fn_710054D290() && !battle->fn_710054D2E0()) {
        party->fn_7100556BC0();
    }
    if (party->fn_7100556C80() == 2) {
        GfWaveBattleClock* clock = party->m_clock;
        if (clock->m_waveIndex != clock->m_waveNum) {
            requestState(7);
            return;
        }
        if (!clock->fn_710056AE80()) {
            return;
        }
    }
    requestState(10);
}

void StateExecBattle::fn_7100576900(GfGameWaveBattle* battle, ai::State*) {
    GfWaveBattleParty* party = battle->fn_710054D590();
    battle->fn_710054D630()->fn_7100558530(1);
    party->m_hitWorld->m_flag = true;
}

void StateExecBattle::fn_7100576950(GfGameWaveBattle* battle, ai::State*) {
    GfWaveBattleParty* party = battle->fn_710054D590();
    gmk::GmkMplus::fn_71006AC580(false);
    party->m_menuCaller->fn_710056CB40();
    battle->fn_710054D630()->fn_7100558530(0);
    party->m_hitWorld->m_flag = false;
    battle->fn_710054D650()->fn_71005499F0();
}

// runs a frame at a time (the owner's fn_710054CBE0(0) waits one) until the battle is decided or left
void StateExecBattle::fn_71005769C0(GfGameWaveBattle* battle, ::fw::UpdateInfo const& info) {
    for (;;) {
        GfWaveBattleParty* party = battle->fn_710054D590();
        GfWaveBattleMenuCaller* menu = party->m_menuCaller;
        menu->fn_710056CB50(info);
        bool stopped = menu->m_stopped;
        gmk::GmkMplus::fn_71006AC580(stopped);
        static_cast<GfWaveBattleCamera*>(battle->fn_710054D610())->fn_710053F070(stopped);
        if (!stopped && !menu->fn_710056CD00() && !battle->fn_710054D290() && !battle->fn_710054D2E0()) {
            party->fn_7100556BC0();
        }
        if (party->fn_7100556C80() != 0 || battle->fn_710054D270() || battle->fn_710054D290() ||
            battle->fn_710054D2E0()) {
            break;
        }
        if (!stopped) {
            party->m_projectiles->fn_710056D720(info);
            party->m_hitWorld->fn_7100544680();
            party->m_padSlots->fn_7100545900();
            GfWaveBattleObjLink* link = battle->fn_710054D650();
            link->fn_7100549A00(info);
            link->fn_7100549720();
            battle->fn_710054D600()->fn_710053E1E0(info);
            battle->fn_710054D6B0()->fn_710056F980(info);
            battle->fn_710054D6C0()->fn_7100571880(info);
            battle->fn_710054D6D0()->fn_7100573C00(info);
            battle->fn_710054D670()->fn_710055D9F0(info);
            battle->fn_710054D660()->fn_710055B900(info);
            party->m_bonus->fn_710055A4F0(info);
            party->m_fever->fn_710055AB90(info);
            party->m_effectCtrl->fn_710055CC90(info);
            party->m_effectWorks->fn_7100552B60();
            party->m_partyHp->fn_710056B260();
            party->m_guide->fn_7100578440(info);
            party->m_clock->fn_710056AF50();
        }
        battle->fn_710054CBE0(0);
    }
    requestState(9);
}

}  // namespace gf
