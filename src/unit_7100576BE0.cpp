#include "gf/FileStaticVec3.h"  // Switch 2: this unit constructs its two constants
#include "classes/gf/unit_710054C580.h"
#include "classes/gf/GfAllocator.h"
#include "classes/gf/GfMenuManager.h"
#include "classes/gf/GfObjManager.h"
#include "gf/GfPlayFactory.h"
#include "gf/MsgGameWaveBattle.h"

// The wave battle's leave and result states (Switch 2 only, Mercenaries Plus): StateLeave (state 1), StateResultLose
// (11), StateResultReward (13) and StateResultRetrySetup (14). No symbol, RTTI or donor names their members.

namespace gf {

void StateLeave::gevMapjump(gf::GEV gev, gf::MapjumpCallbackInfo const&) {
    if (gev == 4) {
        if (GfGameWaveBattle* battle = mm::mtl::PtrSingleton<GfGameWaveBattle>::sys()) {
            MsgGameWaveBattle msg(1);
            battle->fn_710054CBC0(msg);
        }
    }
}

void StateResultLose::fn_7100576E20(GfGameWaveBattle* battle, ai::State*) {
    battle->fn_710054D6D0()->m_result = 4;
    int outcome = battle->fn_710054D590()->fn_7100556C80();
    if (outcome == 3) {
        battle->fn_710054D6E0()->fn_710055FD60();
    } else if (outcome == 4) {
        battle->fn_710054D6E0()->fn_710055FD70();
    }
    m_data.fn_710055F310(3.0f);
}

void StateResultLose::fn_7100576EB0(GfGameWaveBattle*, ai::State*) {}

void StateResultLose::fn_7100576EC0(GfGameWaveBattle*, ::fw::UpdateInfo const& info) {
    m_data.fn_710055F370(info.m_deltaTime);
    if (m_data.m_finished) {
        requestState(13);
    }
}

StateResultRetrySetup::StateResultRetrySetup() {}

StateResultReward::StateResultReward() : m_step(0) {
    m_signal = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfSequentialPlaySignal();
}

void StateResultReward::fn_7100577290(GfGameWaveBattle* battle, ::fw::UpdateInfo const& info) {
    GfWaveBattleParty* party = battle->fn_710054D590();
    GfWaveBattleGroupTable* groupTable = battle->fn_710054D6D0();
    groupTable->fn_7100573C00(info);
    party->m_effectWorks->fn_7100552B60();
    switch (m_step) {
    case 0:
        if (!battle->fn_710054D6E0()->fn_710055FDE0()) {
            m_step = 1;
            GfMenuManager::openCommonWindow(316);
        }
        break;
    case 1:
        if (!GfMenuManager::isOpenCommonWindow()) {
            unsigned short result = GfMenuManager::getCommonWindowResult();
            if (result == 0) {
                m_step = 2;
            } else if (result == 1) {
                m_step = 3;
                GfWaveBattleObjWatcher* watcher = battle->fn_710054D630();
                watcher->m_active = false;
                watcher->m_idle = true;
                groupTable->fn_7100573F20();
                battle->fn_710054D300();
                GfPlayFactory::createOpenMenu2(1, MAINMENU(5), m_signal);
            }
        }
        break;
    case 2: {
        m_step = 4;
        GfWaveBattleObjWatcher* watcher = battle->fn_710054D630();
        watcher->m_active = false;
        watcher->m_idle = true;
        groupTable->fn_7100573F20();
        battle->fn_710054D2D0();
        requestState(3);
        break;
    }
    case 3:
        if (!m_signal->m_active) {
            m_step = 4;
            battle->fn_710054D320();
            requestState(1);
        }
        break;
    }
}

}  // namespace gf
