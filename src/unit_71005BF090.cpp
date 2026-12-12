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

// fn_71005BF480: not identical, see wip/unit_71005BF090.full.cpp

// fn_71005BF560: not identical, see wip/unit_71005BF090.full.cpp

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
