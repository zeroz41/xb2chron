#include "classes/gf/unit_710054C580.h"
#include "classes/gf/GfWaveBattleFsmCtrl/StatePlayerNotActive.h"
#include "classes/gf/GfWaveBattleFsmCtrl/StateAutoTargetGimmick.h"
#include "classes/gf/unit_71005A7230.h"
#include "classes/gf/unit_71005AA300.h"
#include "classes/gf/GfAllocator.h"
#include "classes/gf/GfObj.h"
#include "classes/gf/GfComSlot.h"
#include "classes/gf/GfComTransform.h"
#include "classes/gf/GfGameSearchObj.h"
#include "classes/fw/ParamManager.h"
#include "fw/UpdateInfo.h"
#include "gf/GfObjUtil.h"
#include "gf/GfSearchParam.h"

// Switch 2 only (Mercenaries Plus): GfWaveBattleFsmCtrl, each party member's automatic gimmick target. Its members
// follow 3.0.1's GfGameTarget (gf_game_target.cpp) with a search and a target per player.

namespace gf {

GfWaveBattleFsmCtrl::GfWaveBattleFsmCtrl()
    : m_setup(false), m_fsm(getAllocator(ALLOCATOR(0))),
      m_autoSearches(mm::mtl::StlAllocator<GF_SEARCH_OBJ*>(getAllocator(ALLOCATOR(0)))),
      m_players(mm::mtl::StlAllocator<GF_OBJ_HANDLE*>(getAllocator(ALLOCATOR(0)))),
      m_targets(mm::mtl::StlAllocator<Target*>(getAllocator(ALLOCATOR(0)))) {
    m_players.reserve(4);
    m_autoSearches.reserve(4);
    m_targets.reserve(4);
    fn_710055B600();
}

void GfWaveBattleFsmCtrl::fn_710055B600() {
    if (m_setup) {
        return;
    }
    m_paramList = fw::ParamManager::get()->m_paramLists[0];
    m_fsm.beginSetup(this, 2);
    m_fsm.registerState<StatePlayerNotActive>(0);
    m_fsm.registerState<StateAutoTargetGimmick>(1);
    m_fsm.endSetup();
    m_fsm.setState(0);
    m_setup = true;
}

GfWaveBattleFsmCtrl::~GfWaveBattleFsmCtrl() {
    fn_710055B7E0();
}

void GfWaveBattleFsmCtrl::fn_710055B7E0() {
    if (m_setup == true) {
        m_fsm.cleanup();
        for (Target*& target : m_targets) {
            if (target != nullptr) {
                delete target;
                target = nullptr;
            }
        }
        m_targets.clear();
        for (GF_SEARCH_OBJ*& search : m_autoSearches) {
            if (search != reinterpret_cast<GF_SEARCH_OBJ*>(-1)) {
                GfGameSearchObj::destroyObj(search);
                search = reinterpret_cast<GF_SEARCH_OBJ*>(-1);
            }
        }
        m_autoSearches.clear();
        m_players.clear();
        m_paramList = nullptr;
        m_setup = false;
    }
}

// fn_710055B900 (the fading targets, then the state machine) is not identical yet: the original computes the
// parameter adapter before the empty-list test (lanes/p61/wip).

void GfWaveBattleFsmCtrl::fn_710055B980(unsigned int index0, unsigned int index1) {
    ai::State* state = m_fsm.m_pState;
    if (state == nullptr || state->m_stateID == 0) {
        return;
    }
    GfGameWaveBattle* battle = mm::mtl::PtrSingleton<GfGameWaveBattle>::sys();
    battle->fn_710054D590();
    battle->fn_710054D6A0();
    GfWaveBattleObjWatcher* watcher = battle->fn_710054D630();
    GfWaveBattleObjWatcher::Slot* slot0 = watcher->fn_7100556F50(index0);
    GfWaveBattleObjWatcher::Slot* slot1 = watcher->fn_7100556F50(index1);
    if (slot1 == nullptr) {
        return;
    }
    unsigned int count = m_players.size();
    for (unsigned int i = 0; i < count; i++) {
        if (m_players[i] != slot1->m_handle) {
            continue;
        }
        GfObj* obj = GfObjUtil::getObj(slot0->m_handle);
        if (obj == nullptr) {
            continue;
        }
        GfGameSearchObj::getInfo(m_autoSearches[i])->m_frame =
            obj->getComponent<GfComTransform>(GFCOM_SLOT_TRANSFORM)->getFrame();
        m_players[i] = slot0->m_handle;
        if (GfObj* old = GfObjUtil::getObj(slot1->m_handle)) {
            if (GfComBehaviorWavePlayer* behavior = old->getComponent<GfComBehaviorWavePlayer>(GFCOM_SLOT_BEHAVIOR)) {
                if (WavePlayerAccessPlugin* access =
                        behavior->getPlugin<WavePlayerAccessPlugin>(WavePlayerAccessPlugin::PLUGIN_ID)) {
                    access->onCleanup(*behavior);
                }
            }
        }
        m_targets[i]->reset();
    }
}

GF_OBJ_HANDLE* GfWaveBattleFsmCtrl::fn_710055BBE0(GF_OBJ_HANDLE* handle) const {
    unsigned int count = m_players.size();
    for (unsigned int i = 0; i < count; i++) {
        if (m_players[i] == handle) {
            return m_targets[i]->m_target;
        }
    }
    return reinterpret_cast<GF_OBJ_HANDLE*>(-1);
}

bool GfWaveBattleFsmCtrl::fn_710055BC40(GF_OBJ_HANDLE* handle, GF_OBJ_HANDLE* const& target) const {
    if (target == reinterpret_cast<GF_OBJ_HANDLE*>(-1)) {
        return false;
    }
    GfObj* obj = GfObjUtil::getObj(target);
    if (obj != nullptr && (obj->m_attribute & 1) == 0) {
        return false;
    }
    unsigned int count = m_players.size();
    for (unsigned int i = 0; i < count; i++) {
        if (m_players[i] != handle && target == m_targets[i]->m_target) {
            return true;
        }
    }
    return false;
}

// fn_710055BD00 (a search around each player) is not identical yet: the original keeps GfSearchParam's constructor
// stores apart from the m_checks/m_baseObj stores after it, as GfGameTarget::createSearchObj does (lanes/p61/wip).

}  // namespace gf
