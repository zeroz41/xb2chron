// Switch 2 only (Mercenaries Plus): GfWaveBattleGroupTable's code (not written) and the destroy and end-battle states'
// members (see classes/gf/unit_710054C580.h).
#include "classes/gf/unit_710054C580.h"
#include "classes/gf/GfFieldBgm.h"
#include "classes/gf/unit_71005455F0.h"
#include "unit_710056D720.h"
#include "classes/gf/GfGameVoice.h"

namespace gf {

void GfWaveBattleGroupTable::fn_7100573DF0(TUnk_E3FD40* property) {
    m_voices.m_properties.push_back(property);
}

void GfWaveBattleGroupTable::fn_7100573F20() {
    m_voices.m_properties.clear();
    for (GAME_VOICE_HANDLE* handle : m_voices.m_handles) {
        GfGameVoice::playStop(handle);
    }
    m_voices.m_handles.clear();
    m_voices.m_countdown.fn_710055F360();
}

void StateDestroy::fn_7100575EA0(GfGameWaveBattle*, ai::State*) {}

void StateDestroy::fn_7100575EB0(GfGameWaveBattle*, ai::State*) {}

void StateDestroy::fn_7100575EC0(GfGameWaveBattle*, ::fw::UpdateInfo const&) {
    requestState(0);
}

void StateEndBattle::fn_7100575ED0(GfGameWaveBattle* battle, ai::State*) {
    GfWaveBattleMenuContexts* menuContexts = battle->fn_710054D6E0();
    menuContexts->fn_710055FDF0();
    menuContexts->fn_710055F7E0(false);
    menuContexts->fn_710055F6D0();
    GfWaveBattleParty* party = battle->fn_710054D590();
    party->m_padSlots->m_switchOnRemove = false;
    GfWaveBattleClock* clock = party->m_clock;
    GfWaveBattleObjective* objective = party->m_objective;
    GfWaveBattleResult* result = party->m_menuTarget;
    int outcome = party->fn_7100556C80();
    result->fn_710056E220(objective->m_missionRow, clock->m_totalTime, outcome == 1 || outcome == 2);
    clock->fn_710056AEE0();
    party->m_effectCtrl->fn_710055CB40();
    party->m_countList->fn_7100540B20();
    battle->fn_710054D660()->fn_710055B7E0();
}

void StateEndBattle::fn_7100575F90(GfGameWaveBattle*, ai::State*) {
    mm::mtl::PtrSingleton<GfFieldBgm>::sys()->m_battleBgmOverride = false;
}

void StateEndBattle::fn_7100575FB0(GfGameWaveBattle* battle, ::fw::UpdateInfo const& info) {
    GfWaveBattleParty* party = battle->fn_710054D590();
    battle->fn_710054D6D0()->fn_7100573C00(info);
    party->m_effectWorks->fn_7100552B60();
    switch (party->fn_7100556C80()) {
    case 1:
    case 2:
        requestState(12);
        break;
    case 3:
    case 4:
        requestState(11);
        break;
    default:
        if (battle->fn_710054D270() || battle->fn_710054D290()) {
            requestState(1);
        } else if (battle->fn_710054D2E0()) {
            requestState(3);
        }
        break;
    }
}

}  // namespace gf
