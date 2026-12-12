// Switch 2 only (Mercenaries Plus): a wave battle enemy's battle state (EnemyStateBattle; see its header)
#include "gf/FileStaticVec3.h"  // Switch 2: this unit constructs the FileStaticVec3 constants (its static initializer)
#include "classes/gf/unit_71005AD940.h"
#include "classes/gf/GfComBehaviorWaveEnemy.h"
#include "classes/gf/unit_71005B6980.h"
#include "classes/gf/unit_71005B9C90.h"
#include "classes/gf/unit_71005BA290.h"
#include "classes/gf/unit_71005BF9A0.h"
#include "classes/gf/WaveChrData.h"
#include "classes/gf/GfAllocator.h"
#include "classes/gf/GfComSlot.h"
#include "classes/gf/GfObj.h"
#include "gf/GfTargetProperty.h"

namespace gf {

EnemyStateBattle::EnemyStateBattle()
    : m_property(nullptr), m_partySlots(getAllocator(ALLOCATOR(0))), m_gimmickSlots(getAllocator(ALLOCATOR(0))) {
    m_partySlots.reserve(6);
    m_gimmickSlots.reserve(1);
}

EnemyStateBattle::~EnemyStateBattle() {}

void EnemyStateBattle::fn_71005ADB30(GfComBehaviorWaveEnemy* owner) {
    if (m_property->fn_71005B8800()) {
        if (m_property->m_stepTimer.fn_71005C0010() || (m_property->m_flags & 0x2000) ||
            m_property->m_chrData->m_kind) {
            return;
        }
        unsigned int state = owner->fn_71005A4CE0();
        if (state != 9) {
            if (m_property->m_flags & 0x8000) {
                fn_71005AD930(9);
            } else if (state != 8 && m_property->m_trunk.m_broken == 1) {
                fn_71005AD930(8);
            }
        }
        fn_71005ADC20();
    } else {
        unsigned int state = owner->fn_71005A4CE0();
        if (state == 10 || state == 11) {
            return;
        }
        fn_71005AD930(10);
    }
}

void EnemyStateBattle::fn_71005ADC20() {
    GfWaveBattleObjWatcher* watcher = GfGameWaveBattle::sys()->fn_710054D630();
    GfWaveBattleObjWatcher::Slot* target = nullptr;
    int best = -1;
    watcher->fn_7100557120(m_partySlots);
    for (GfWaveBattleObjWatcher::Slot*& slot : m_partySlots) {
        if (slot->isUsed()) {
            TUnk_E3FD40* member = static_cast<TUnk_E3FD40*>(slot->m_property);
            if (member->fn_71005BC0F0()) {
                int value = member->m_chrParams.fn_71005BFD60();
                if (best <= value) {
                    best = value;
                    target = slot;
                }
            }
        }
    }
    m_partySlots.clear();
    watcher->fn_7100557390(m_gimmickSlots);
    for (GfWaveBattleObjWatcher::Slot* slot : m_gimmickSlots) {
        if (slot->isUsed()) {
            TUnk_E3FF08* counter = static_cast<TUnk_E3FD08*>(slot->m_property)->m_counter;
            if (static_cast<int>(counter->m_restNum) >= 1 && best <= counter->m_targetValue) {
                best = counter->m_targetValue;
                target = slot;
            }
        }
    }
    m_gimmickSlots.clear();
    if (target == nullptr) {
        return;
    }
    GF_OBJ_HANDLE* handle = target->m_handle;
    GfTargetProperty* targetProperty = m_property->m_target.get();
    if (handle != targetProperty->m_target) {
        targetProperty->m_target = handle;
    }
    GfWaveBattleEffectCtrl* effectCtrl = GfGameWaveBattle::sys()->fn_710054D590()->m_effectCtrl;
    effectCtrl->fn_710055CE00(watcher->fn_7100556E20(m_property->getObj()->m_handle), target->m_id);
}

const char* EnemyStateBattle::getName() const {
    return "EnemyStateBattle";
}

void EnemyStateBattle::onEnter(void* owner, ai::State* prev) {
    GfComBehaviorWaveEnemy* behavior = static_cast<GfComBehaviorWaveEnemy*>(owner);
    m_property = behavior->getObj()->findComponent<GfComPropertyWaveEnemy>(GFCOM_SLOT_PROPERTY);
    if (!m_property->m_chrData->m_kind) {
        behavior->fn_71005A4620();
    }
}

void EnemyStateBattle::onLeave(void* owner, ai::State* next) {
    if (!m_property->m_chrData->m_kind) {
        static_cast<GfComBehaviorWaveEnemy*>(owner)->fn_71005A4590();
    }
    m_property = nullptr;
}

void EnemyStateBattle::onStep(void* owner, const void* arg) {
    fn_71005ADB30(static_cast<GfComBehaviorWaveEnemy*>(owner));
}

}  // namespace gf
