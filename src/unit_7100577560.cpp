#include "classes/gf/unit_710054C580.h"
#include "classes/gf/GfFieldBgm.h"
#include "classes/gf/unit_71005455F0.h"
#include "classes/gf/unit_71005BA290.h"
#include "classes/gf/GfAllocator.h"
#include "classes/gf/GfGameManager.h"
#include "classes/gf/GfGameFlag.h"
#include "classes/gf/unit_71005B6980.h"
#include "classes/mm/mtl/IAllocator.h"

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

inline GfWaveBattleGuide::Context::Context(GfGameWaveBattle* owner, GfWaveBattleObjWatcher* watcher,
                                           GfWaveBattleFever* fever, GfWaveBattleObjListener* listener,
                                           bool flagE043Clear)
    : m_owner(owner), m_watcher(watcher), m_fever(fever), m_listener(listener), m_flagE043Clear(flagE043Clear),
      m_shown(0) {
    if (!GfGameFlag::getLocal(1, 0xE046)) {
        GfGameFlag::setLocal(1, 0xE046, 1);
    }
    if (!owner->fn_710054D4A0()) {
        m_shown |= 1;
    }
    for (const Entry& entry : s_entries) {
        if (GfGameFlag::getLocal(1, entry.m_flag + 0xE045)) {
            m_shown |= 1 << entry.m_id;
        }
    }
}

GfWaveBattleGuide::GfWaveBattleGuide(mm::mtl::IAllocator* allocator, GfGameWaveBattle* owner,
                                     GfWaveBattleObjWatcher* watcher, GfWaveBattleFever* fever,
                                     GfWaveBattleObjListener* listener, GfWaveBattleMenuCaller* menuCaller)
    : m_owner(owner), m_menuCaller(menuCaller),
      m_context(new (allocator, 16, MM_NEW_FILE, MM_NEW_LINE) Context(owner, watcher, fever, listener, owner->fn_710054D4A0())),
      m_enabled(owner->fn_710054D4A0()), m_pending(mm::mtl::StlAllocator<unsigned char>(allocator)) {
    m_pending.reserve(20);
    for (unsigned long i = 0; i < 20; i++) {
        if (!(m_context->m_shown >> i & 1)) {
            m_pending.push_back(i);
        }
    }
}

GfWaveBattleGuide::~GfWaveBattleGuide() {
    if (m_context != nullptr) {
        delete m_context;
        m_context = nullptr;
    }
}

void GfWaveBattleGuide::fn_7100578440(const ::fw::UpdateInfo& info) {
    if (m_pending.size() == 0) {
        return;
    }
    if (m_menuCaller->fn_710056CD00()) {
        return;
    }
    for (std::vector<unsigned char, mm::mtl::StlAllocator<unsigned char> >::iterator it = m_pending.begin();
         it != m_pending.end(); ++it) {
        int id = *it;
        unsigned int bit = 1 << id;
        if (m_context->m_shown & bit) {
            continue;
        }
        if (!s_entries[id].m_condition(m_context)) {
            continue;
        }
        m_context->m_shown |= bit;
        m_menuCaller->fn_710056CD20(menuKindOf(id));
    }
}

bool GfWaveBattleGuide::fn_7100578510(Context*) {
    return true;
}

bool GfWaveBattleGuide::fn_7100578520(Context* context) {
    GfWaveBattleObjWatcher::Slot* slot = context->m_watcher->fn_7100556F70();
    TUnk_E3FD40* property;
    if (slot != nullptr && (property = static_cast<TUnk_E3FD40*>(slot->m_property)) != nullptr &&
        context->m_watcher->fn_7100557A40(property->fn_71005BC350(), property->m_startTransform.position)) {
        return true;
    }
    return false;
}

bool GfWaveBattleGuide::fn_7100578590(Context* context) {
    return context->m_watcher->fn_7100557770();
}

bool GfWaveBattleGuide::fn_71005785A0(Context* context) {
    GfWaveBattleObjWatcher::Slot* slot = context->m_watcher->fn_7100556F70();
    TUnk_E3FD40* property;
    if (slot != nullptr && (property = static_cast<TUnk_E3FD40*>(slot->m_property)) != nullptr &&
        property->m_bonusCount > 0) {
        return true;
    }
    return false;
}

bool GfWaveBattleGuide::fn_71005785F0(Context* context) {
    GfWaveBattleObjWatcher::Slot* slot = context->m_watcher->fn_7100556F70();
    TUnk_E3FD40* property;
    if (slot != nullptr && (property = static_cast<TUnk_E3FD40*>(slot->m_property)) != nullptr &&
        property->m_soundTriggers[1].m_ready) {
        return true;
    }
    return false;
}

bool GfWaveBattleGuide::fn_7100578630(Context* context) {
    GfWaveBattleFever* fever = context->m_fever;
    bool full = fever->m_gaugeMax <= fever->m_gauge;
    bool running = fever->m_running;
    return full && !running;
}

bool GfWaveBattleGuide::fn_7100578650(Context* context) {
    return !context->m_flagE043Clear;
}

bool GfWaveBattleGuide::fn_7100578660(Context* context) {
    if (!context->m_flagE043Clear && static_cast<int>(context->m_listener->fn_710055AE80()) > 0) {
        return true;
    }
    return false;
}

bool GfWaveBattleGuide::fn_71005786A0(Context* context) {
    if (!context->m_flagE043Clear && context->m_watcher->fn_7100557900()) {
        return true;
    }
    return false;
}

bool GfWaveBattleGuide::fn_71005786E0(Context* context) {
    if (context->m_flagE043Clear) {
        return false;
    }
    GfWaveBattleObjWatcher::Slot* slot = context->m_watcher->fn_7100556F70();
    TUnk_E3FD40* property;
    if (slot != nullptr && (property = static_cast<TUnk_E3FD40*>(slot->m_property)) != nullptr &&
        property->fn_71005BCD70()) {
        return true;
    }
    return false;
}

bool GfWaveBattleGuide::fn_7100578730(Context* context) {
    if (!context->m_flagE043Clear && context->m_watcher->fn_71005579A0()) {
        return true;
    }
    return false;
}

GfWaveBattleGuide::Entry GfWaveBattleGuide::s_entries[20] = {
    {0, 1, 0, fn_7100578510},    {1, 3, 2, fn_7100578520},    {2, 4, 3, fn_7100578590},
    {3, 5, 4, fn_7100578590},    {4, 6, 5, fn_71005785A0},    {5, 7, 6, fn_71005785A0},
    {6, 8, 7, fn_71005785A0},    {7, 9, 8, fn_71005785A0},    {8, 10, 9, fn_71005785A0},
    {9, 11, 10, fn_71005785F0},  {10, 12, 11, fn_7100578630}, {11, 13, 12, fn_7100578650},
    {12, 14, 13, fn_7100578650}, {13, 15, 14, fn_7100578650}, {14, 16, 15, fn_7100578650},
    {15, 17, 16, fn_7100578650}, {16, 18, 17, fn_7100578660}, {17, 19, 18, fn_71005786A0},
    {18, 20, 19, fn_71005786E0}, {19, 21, 20, fn_7100578730},
};

}  // namespace gf
