#include "classes/gf/unit_710054C580.h"
#include "classes/gf/GfFieldBgm.h"
#include "classes/gf/unit_71005455F0.h"
#include "classes/gf/unit_71005BA290.h"
#include "classes/gf/GfAllocator.h"
#include "classes/gf/GfGameManager.h"

namespace gf {

void StateResultWin::fn_7100577560(GfGameWaveBattle* battle, ai::State*) {
    std::vector<GfWaveBattleObjWatcher::Slot*, mm::mtl::StlAllocator<GfWaveBattleObjWatcher::Slot*> > slots(
        getAllocator(ALLOCATOR(0)));
    slots.reserve(6);
    battle->fn_710054D630()->fn_7100557120(slots);
    GfWaveBattleGroupTable* groupTable = battle->fn_710054D6D0();
    groupTable->m_result = 2;
    for (int i = 0; i < static_cast<int>(slots.size()); i++) {
        GfWaveBattleObjWatcher::Slot* slot = slots[i];
        if (slot->isUsed()) {
            TUnk_E3FD40* property = static_cast<TUnk_E3FD40*>(slot->m_property);
            if ((property->m_state & 0x1) && property->fn_71005BC0F0()) {
                groupTable->fn_7100573DF0(property);
            }
        }
    }
    groupTable->fn_7100573E20();
    battle->fn_710054D6E0()->fn_710055FD50();
    battle->fn_710054D4D0();
    battle->fn_710054D590()->m_guide->m_enabled = false;
    battle->fn_710054D4E0();
    m_data.fn_710055F310(3.0f);
}

void StateResultWin::fn_71005776D0(GfGameWaveBattle*, ai::State*) {}

void StateResultWin::fn_71005776E0(GfGameWaveBattle* battle, ::fw::UpdateInfo const& info) {
    GfWaveBattleParty* party = battle->fn_710054D590();
    GfWaveBattleGroupTable* groupTable = battle->fn_710054D6D0();
    groupTable->fn_7100573C00(info);
    party->m_effectWorks->fn_7100552B60();
    m_data.fn_710055F370(info.m_deltaTime);
    if (m_data.m_finished == true) {
        requestState(13);
    }
}

void StateRetry::fn_7100577760(GfGameWaveBattle* battle, ::fw::UpdateInfo const&) {
    GfWaveBattleOwnerData* ownerData = battle->fn_710054D680();
    ownerData->fn_710055DCA0();
    ownerData->fn_710055DEA0();
    battle->fn_710054D2F0();
    battle->fn_710054D5C0();
    GfWaveBattleParty* party = battle->fn_710054D590();
    party->m_countList->fn_71005408A0(*party->m_objective);
    party->m_bonus->fn_7100559DB0(party->m_bonusReset);
    party->m_fever->fn_710055A7D0();
    party->m_effectCtrl->fn_710055CAA0();
    party->m_clock->fn_710056AEC0();
    battle->fn_710054D6D0()->m_result = 1;
    battle->fn_710054D660()->fn_710055B600();
    battle->fn_710054D1A0();
    GfWaveBattleMenuContexts* menuContexts = battle->fn_710054D6E0();
    menuContexts->fn_710055F6A0();
    menuContexts->fn_710055F730();
    requestState(5);
}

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

void StateSetupBattle::fn_71005779C0(GfGameWaveBattle* battle, ::fw::UpdateInfo const&) {
    GfWaveBattleMenuContexts* menuContexts = battle->fn_710054D6E0();
    menuContexts->fn_710055F630();
    battle->fn_710054D5A0();
    GfWaveBattleOwnerData* ownerData = battle->fn_710054D680();
    ownerData->fn_710055DCA0();
    ownerData->fn_710055DEA0();
    menuContexts->fn_710055F660();
    battle->fn_710054D6C0()->fn_7100571920();
    GfWaveBattleParty* party = battle->fn_710054D590();
    party->m_bonus->fn_7100559DB0(party->m_bonusReset);
    party->m_fever->fn_710055A7D0();
    party->m_effectCtrl->fn_710055CAA0();
    battle->fn_710054D6D0()->m_result = 1;
    battle->fn_710054D1A0();
    menuContexts->fn_710055F6A0();
    menuContexts->fn_710055F730();
    requestState(5);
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

void StateStartBattle::fn_7100577C80(GfGameWaveBattle* battle, ::fw::UpdateInfo const&) {
    GfWaveBattleParty* party = battle->fn_710054D590();
    GfWaveBattleEffectWorks* effectWorks = party->m_effectWorks;
    GfWaveBattleClock* clock = party->m_clock;
    GfWaveBattleMenuContexts* menuContexts = battle->fn_710054D6E0();
    if (menuContexts->fn_710055FD30()) {
        while (!menuContexts->fn_710055FD80()) {
            effectWorks->fn_7100552B60();
            clock->fn_710056AF50();
            battle->fn_710054CBE0(0);
        }
    }
    effectWorks->fn_7100552B60();
    clock->fn_710056AF50();
    requestState(7);
}

void StateStartWave::fn_7100577D30(GfGameWaveBattle* battle, ai::State*) {
    GfWaveBattleParty* party = battle->fn_710054D590();
    party->fn_7100556BB0();
    battle->fn_710054D630()->fn_7100558530(2);
    party->m_clock->fn_710056AFC0();
}

void StateStartWave::fn_7100577D80(GfGameWaveBattle* battle, ai::State*) {
    GfWaveBattleParty* party = battle->fn_710054D590();
    battle->fn_710054D630()->fn_7100558530(0);
    party->m_clock->m_waveCount++;
}

void StateWait::fn_7100578060(GfGameWaveBattle*, ai::State*) {}

void StateWait::fn_7100578070(GfGameWaveBattle*, ai::State*) {}

void StateWait::fn_7100578080(GfGameWaveBattle*, ::fw::UpdateInfo const&) {}

void StateWaitFadeIn::fn_7100578090(GfGameWaveBattle*, ai::State*) {}

void StateWaitFadeIn::fn_71005780A0(GfGameWaveBattle*, ai::State*) {}

void StateWaitFadeIn::fn_71005780C0(GfGameWaveBattle* battle, ::fw::UpdateInfo const&) {
    GfWaveBattleEffectWorks* effectWorks = battle->fn_710054D590()->m_effectWorks;
    while (GfGameManager::isFading(0xFFFFFFFF)) {
        effectWorks->fn_7100552B60();
        battle->fn_710054CBE0(0);
    }
    requestState(6);
}

}  // namespace gf
