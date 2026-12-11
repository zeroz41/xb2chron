#include "gf/FileStaticVec3.h"  // Switch 2: this unit constructs its two constants
#include "classes/gf/unit_710054C580.h"
#include "classes/gf/unit_71005B6980.h"
#include "classes/gf/unit_71005B9C90.h"
#include "classes/gf/unit_71005BA290.h"
#include "classes/gf/GfObj.h"
#include "classes/gf/GfComSlot.h"
#include "classes/fw/EffectManager.h"
#include "btl/Misc.h"
#include "fw/UpdateInfo.h"
#include "gf/GfObjUtil.h"
#include "classes/gf/GfWaveBattleFsmCtrl/StatePlayerNotActive.h"
#include "classes/gf/GfWaveBattleFsmCtrl/StateAutoTargetGimmick.h"
#include "classes/gf/unit_71005455F0.h"
#include "classes/gf/unit_710056B020.h"
#include "classes/gf/GfComTransform.h"
#include "classes/gf/GfGameObj.h"
#include "classes/gf/GfGameSearchObj.h"
#include "classes/gf/GfGameVisible.h"
#include "gf/GfSearchInfo.h"
#include "mm/Math.h"

// Switch 2 only (Mercenaries Plus): GfWaveBattleEffectCtrl, the wave battle's hate rings (see its header). Its
// members follow 3.0.1 Switch 1's btl::HateRingManager (hate_ring_manager.cpp) with the watcher's slots in place of
// the battle characters.

namespace gf {

// fn_710055C1C0 (the search-list pick both states call) is not identical yet: lanes/p56/wip.

}  // namespace gf

// fn_710055C320 and fn_710055C340: the throw helpers of fn_710055BD00's and fn_710055C040's push_back (they call them
// at the original's 0x710055C328/0x710055C1A0); this file emits them because the three units are one TU in the
// original (the gaps between them are alignment)
template void std::vector<gf::GF_SEARCH_OBJ*, mm::mtl::StlAllocator<gf::GF_SEARCH_OBJ*> >::__throw_length_error() const;
template void std::vector<gf::GfWaveBattleFsmCtrl::Target*,
                          mm::mtl::StlAllocator<gf::GfWaveBattleFsmCtrl::Target*> >::__throw_length_error() const;

namespace gf {

ai::State* GfWaveBattleFsmCtrl::StatePlayerNotActive::create(void* buffer) {
    return new (buffer) StatePlayerNotActive();
}

void GfWaveBattleFsmCtrl::StatePlayerNotActive::onEnter(void* owner, ai::State* prev) {
    GfWaveBattleFsmCtrl* ctrl = static_cast<GfWaveBattleFsmCtrl*>(owner);
    for (GF_SEARCH_OBJ*& search : ctrl->m_autoSearches) {
        if (search != reinterpret_cast<GF_SEARCH_OBJ*>(-1)) {
            GfGameSearchObj::destroyObj(search);
            search = reinterpret_cast<GF_SEARCH_OBJ*>(-1);
        }
    }
    ctrl->m_autoSearches.clear();
    ctrl->m_players.clear();
    for (Target*& target : ctrl->m_targets) {
        if (target != nullptr) {
            delete target;
            target = nullptr;
        }
    }
    ctrl->m_targets.clear();
}

void GfWaveBattleFsmCtrl::StatePlayerNotActive::onLeave(void* owner, ai::State* next) {
    if (next != nullptr) {
        GfWaveBattleFsmCtrl* ctrl = static_cast<GfWaveBattleFsmCtrl*>(owner);
        ctrl->fn_710055BD00();
        ctrl->fn_710055C040();
    }
}

// every pad slot's player with a transform joins; the targets start once all have
void GfWaveBattleFsmCtrl::StatePlayerNotActive::update(GfWaveBattleFsmCtrl* owner, const fw::UpdateInfo& info) {
    GfWaveBattlePadSlotList* padSlots = mm::mtl::PtrSingleton<GfGameWaveBattle>::sys()->fn_710054D590()->m_padSlots;
    GfWaveBattleMoverCtrl* movers = mm::mtl::PtrSingleton<GfGameWaveBattle>::sys()->fn_710054D6A0();
    mm::mtl::Vector<int> slots = padSlots->fn_7100545C90();
    for (int slot : slots) {
        GF_OBJ_HANDLE* player = movers->fn_710056C5E0(slot);
        if (GfObj* obj = GfObjUtil::getObj(player)) {
            if (obj->getComponent<GfComTransform>(GFCOM_SLOT_TRANSFORM) != nullptr) {
                owner->m_players.push_back(player);
            }
        }
    }
    if (slots.size() == owner->m_players.size()) {
        requestState(1);
    }
}

ai::State* GfWaveBattleFsmCtrl::StateAutoTargetGimmick::create(void* buffer) {
    return new (buffer) StateAutoTargetGimmick();
}

void GfWaveBattleFsmCtrl::StateAutoTargetGimmick::onEnter(void* owner, ai::State* prev) {
    GfWaveBattleFsmCtrl* ctrl = static_cast<GfWaveBattleFsmCtrl*>(owner);
    unsigned int count = ctrl->m_autoSearches.size();
    for (unsigned int i = 0; i < count; i++) {
        GF_SEARCH_OBJ*& search = ctrl->m_autoSearches[i];
        GfGameSearchObj::setEnable(search, true);
        if (!ctrl->fn_710055C1C0(i, *GfGameSearchObj::getObj(search))) {
            ctrl->m_targets[i]->reset();
        }
    }
}

void GfWaveBattleFsmCtrl::StateAutoTargetGimmick::onLeave(void* owner, ai::State* next) {
    GfWaveBattleFsmCtrl* ctrl = static_cast<GfWaveBattleFsmCtrl*>(owner);
    unsigned int count = ctrl->m_autoSearches.size();
    for (unsigned int i = 0; i < count; i++) {
        GfGameSearchObj::setEnable(ctrl->m_autoSearches[i], false);
        ctrl->m_targets[i]->reset();
    }
}

void GfWaveBattleFsmCtrl::StateAutoTargetGimmick::update(GfWaveBattleFsmCtrl* owner, const fw::UpdateInfo& info) {
    unsigned int count = owner->m_autoSearches.size();
    for (unsigned int i = 0; i < count; i++) {
        if (owner->fn_710055C1C0(i, *GfGameSearchObj::getObj(owner->m_autoSearches[i]))) {
            continue;
        }
        Target*& target = owner->m_targets[i];
        GF_OBJ_HANDLE* handle = target->m_target;
        if (handle == reinterpret_cast<GF_OBJ_HANDLE*>(-1)) {
            continue;
        }
        GfObj* obj = GfObjUtil::getObj(handle);
        if (obj != nullptr && (obj->m_attribute & 4) != 0 && !GfGameObj::isDestroyGameObj(handle)) {
            target->fade();
        } else {
            target->reset();
        }
    }
}

GfWaveBattleEffectCtrl::~GfWaveBattleEffectCtrl() {
    fn_710055CB40();
}

void GfWaveBattleEffectCtrl::fn_710055CB40() {
    for (int i = 0; i < 7; i++) {
        if (m_ringEffects[i] != 0) {
            fw::EffectManager::sys()->destroyHateRing(m_ringEffects[i]);
            m_ringEffects[i] = 0;
        }
    }
    for (int i = 0; i < 7; i++) {
        m_hateEnemyNum[i] = 0;
    }
    for (int i = 0; i < 30; i++) {
        m_rings[i].Reset();
    }
    m_active = false;
}

void GfWaveBattleEffectCtrl::fn_710055CC90(const fw::UpdateInfo& info) {
    if (!m_active) {
        return;
    }
    for (int i = 0; i < 7; i++) {
        m_hateEnemyNum[i] = 0;
    }
    if (m_enabled) {
        fn_710055D420();
    }
    fn_710055D590();
    fn_710055D6C0(info);
}

void GfWaveBattleEffectCtrl::fn_710055CD00(int target, const mm::Vec3& pos, const mm::Vec3& dir) {
    if (!m_active) {
        return;
    }
    int index = getPartyIndex(target);
    m_partyPos[index] = pos;
    fw::EffectManager* effect = fw::EffectManager::sys();
    unsigned int handle = m_ringEffects[index];
    if (m_hateEnemyNum[index] != 0) {
        if (handle == 0) {
            handle = effect->createHateRing();
        }
        if (handle != 0) {
            float angle = btl::Misc::CalcRotY(dir);
            effect->updateHateRing(m_ringEffects[index], pos, angle, true, 1.0f);
        }
    } else if (handle != 0) {
        effect->destroyHateRing(handle);
        handle = 0;
    }
    m_ringEffects[index] = handle;
}

void GfWaveBattleEffectCtrl::fn_710055D340(bool on) {
    if (m_enabled == on) {
        return;
    }
    m_enabled = on;
    if (!on) {
        for (int i = 0; i < 30; i++) {
            m_rings[i].Reset();
        }
    }
}

void GfWaveBattleEffectCtrl::fn_710055D420() {
    for (int i = 0; i < 30; i++) {
        RING_DATA& ring = m_rings[i];
        if (!isPartyTarget(ring.m_target)) {
            continue;
        }
        GfWaveBattleObjWatcher::Slot* slot =
            mm::mtl::PtrSingleton<GfGameWaveBattle>::sys()->fn_710054D630()->fn_7100556F50(i + 6);
        if (slot == nullptr) {
            continue;
        }
        if (slot->isUsed()) {
            GfComPropertyWaveEnemy* enemy =
                GfObjUtil::getObj(slot->m_handle)->getComponent<GfComPropertyWaveEnemy>(GFCOM_SLOT_PROPERTY);
            if (!enemy->fn_71005B8800()) {
                ring.Reset();
                continue;
            }
        }
        m_hateEnemyNum[getPartyIndex(ring.m_target)]++;
    }
}

void GfWaveBattleEffectCtrl::fn_710055D590() {
    for (int i = 0; i < 7; i++) {
        if (m_hateEnemyNum[i] == 0 && m_ringEffects[i] != 0) {
            fw::EffectManager::sys()->destroyHateRing(m_ringEffects[i]);
            m_ringEffects[i] = 0;
        }
    }
}

void GfWaveBattleEffectCtrl::fn_710055D6C0(const fw::UpdateInfo& info) {
    for (int i = 0; i < 30; i++) {
        fn_710055D060(i + 6, m_rings[i], info.m_deltaTime);
    }
}

}  // namespace gf
