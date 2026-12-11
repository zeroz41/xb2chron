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

// Switch 2 only (Mercenaries Plus): GfWaveBattleEffectCtrl, the wave battle's hate rings (see its header). Its
// members follow 3.0.1 Switch 1's btl::HateRingManager (hate_ring_manager.cpp) with the watcher's slots in place of
// the battle characters.

namespace gf {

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
