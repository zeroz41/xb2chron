// Switch 2 only: the wave-battle enemy's arts list (WaveEnemyArts) and attribute change (WaveAttrChange).
#include "gf/FileStaticVec3.h"
#include "classes/gf/unit_71005B6980.h"
#include "classes/gf/WaveAttrChange.h"
#include "classes/gf/WaveChrData.h"
#include "classes/gf/unit_710054C580.h"
#include "classes/gf/GfDataBdat.h"
#include "classes/gf/GfObj.h"
#include "classes/gf/GfComSound.h"
#include "classes/gf/DataParamAcc.h"
#include "classes/fw/EffectManager.h"
#include "plugin/Bdat.h"
#include "ml/MTRand.h"
#include "mm/Vec3.h"
#include "mm/mtl/FixStr.h"
#include "unit_710055FFC0.h"

namespace gf {

WaveEnemyArts::WaveEnemyArts() : m_entries() {}

WaveEnemyArts::~WaveEnemyArts() {}

void WaveEnemyArts::fn_71005BF0C0(const unsigned short* ids) {
    for (int i = 0; i < 16; i++) {
        unsigned short id = ids[i];
        if (id != 0) {
            unsigned char* fp = GfDataBdat::getFP(6);
            m_entries[i].m_id = id;
            m_entries[i].m_actNo = Bdat::getValCheck(fp, "ActNo", id, 1);
        }
    }
}

WaveEnemyArts::Entry& WaveEnemyArts::fn_71005BF3B0(int index) {
    return m_entries[index];
}

WaveEnemyArts::Entry& WaveEnemyArts::Entry::fn_71005BF3C0() {
    return *this;
}

WaveAttrChange::WaveAttrChange(GfComPropertyWaveEnemy* owner)
    : m_owner(owner), m_effect(0), m_active(false), m_artsUsed(0), m_uses(0), m_attr(0), m_time(0.0f) {}

WaveAttrChange::~WaveAttrChange() {
    m_active = false;
    if (m_effect != 0) {
        fw::EffectManager::sys()->fadeOutDead(m_effect, 5);
        m_effect = 0;
    }
    m_owner = nullptr;
}

void WaveAttrChange::fn_71005BF480(float dt) {
    // `!m_active`, not `m_active != 1`: the comparison folds to cbz, the negation keeps the bool test (`cmp #1`)
    if (!m_active) {
        return;
    }
    float rate = m_owner->m_chrData->m_effectRate * 0.01f;
    fn_7100561C90(m_owner->m_chrData->m_effectScale * rate, &m_effect, m_owner, nullptr, nullptr, nullptr);
    if (m_time > 0.0f) {
        m_time -= dt;
        if (m_time <= 0.0f) {
            fn_71005BF560(0.0f, false);
            if (m_effect != 0) {
                fw::EffectManager::sys()->fadeOutDead(m_effect, 5);
                m_effect = 0;
            }
        }
    }
}

// not identical yet (x23 keeps the 1 stored to m_active, the original rematerialises it); here because
// fn_71005BF480 (identical) inlines its stop path
bool WaveAttrChange::fn_71005BF560(float time, bool start) {
    unsigned int row = m_owner->m_chrData->m_paramId;
    if (row == 0) {
        return false;
    }
    // a plain bool test (`m_active == 1` folds to cbz; the original compares with 1)
    if (m_active && start) {
        m_time = time < 0.0f ? time : (m_time > time ? m_time : time);
        return false;
    }
    if (start) {
        unsigned char* chr = GfDataBdat::getFP(8);
        unsigned char* value = GfDataBdat::getFP(500);
        unsigned char attr = Bdat::getValCheck(chr, "ChangeAtr", row, 1);
        if (attr == 0xFE) {
            attr = ml::mtRandf2(1.0f, 9.0f);
        }
        m_attr = attr;
        m_uses = Bdat::getValCheck(value, "Value", 32, 2);
        m_time = time;
        m_active = true;
        fn_71005BF780(60, nullptr, false);
        GfWaveBattleGroupTable* table = GfGameWaveBattle::sys()->fn_710054D6D0();
        DataParamAcc acc(5, m_owner->m_chrData->m_handle, GimmickType(0));
        table->fn_7100574480(m_owner->getObj()->m_handle, acc.getVoiceStr(), 15);
        if (m_effect == 0) {
            m_effect = fw::EffectManager::sys()->create("cmn_000_025", nullptr, true);
            float rate = m_owner->m_chrData->m_effectRate * 0.01f;
            fn_7100561C90(m_owner->m_chrData->m_effectScale * rate, &m_effect, m_owner, nullptr, nullptr, nullptr);
        }
        return true;
    }
    m_artsUsed = 0;
    m_uses = 0;
    m_active = false;
    m_time = -1.0f;
    if (m_effect != 0) {
        fw::EffectManager::sys()->fadeOutDead(m_effect, 5);
        m_effect = 0;
    }
    return true;
}

void WaveAttrChange::fn_71005BF780(unsigned int id, const mm::Vec3* pos, bool withoutSlow) {
    if (id == 0) {
        return;
    }
    WaveChrData* chrData = m_owner->m_chrData;
    GfComSound* sound = m_owner->getObj()->getComponent<GfComSound>(GFCOM_SLOT_SOUND);
    if (sound == nullptr) {
        return;
    }
    mm::mtl::FixStr<32> name;
    name.format("btl_sys_%03d", id);
    mm::Vec3 offset = pos != nullptr ? *pos - m_owner->fn_71005B7DE0() : mm::Vec3::zero;
    int saved = sound->getAttributeVariable();
    sound->setAttributeVariable(chrData->m_attr);
    sound->playSe(name.m_str, 1.0f, offset, withoutSlow);
    sound->setAttributeVariable(saved);
}

// fn_71005BF890: not identical, see wip/unit_71005BF090.full.cpp

}  // namespace gf
