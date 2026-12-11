// Switch 2 only (Mercenaries Plus): the wave battle party's bonus levels (GfWaveBattleBonus, see its header): the
// attack, guard and skill levels the party's actions raise and time lets decay, read from the MP_Common table (500)
// and the per-member-count table 501.
#include "gf/FileStaticVec3.h"  // Switch 2: this unit constructs its two constants
#include "classes/gf/unit_710054C580.h"
#include "classes/gf/GfDataBdat.h"
#include "fw/UpdateInfo.h"
#include "plugin/Bdat.h"
#include "classes/gf/GfAllocator.h"
#include "classes/gf/GfFieldBgm.h"
#include "classes/gf/unit_71005460A0.h"
#include "classes/gf/unit_71005BA290.h"
#include "classes/gf/unit_71005B9C90.h"
#include "classes/gf/GfComSlot.h"
#include "classes/gf/GfObj.h"
#include "classes/gf/GfObjManager.h"
#include "classes/gmk/AGmkBase.h"
#include "gf/GfObjUtil.h"

namespace gf {

// the constructor (0x7100559D50) is not identical yet: the original merges the zero stores of m_decayTimer and
// m_memberRate[0] where this build merges both m_memberRate (lanes/p61/wip).

GfWaveBattleBonus::~GfWaveBattleBonus() {}

void GfWaveBattleBonus::fn_7100559DB0(bool reset) {
    m_decayTimer = 0.0f;
    for (int i = 0; i < STAT_NUM; i++) {
        m_level[i] = 0;
        m_hold[i] = false;
    }
    fn_7100559DC0(reset);
}

void GfWaveBattleBonus::fn_7100559DC0(bool reset) {
    unsigned char* common = GfDataBdat::getFP(500);
    m_levelMax[STAT_ATTACK] = Bdat::getValCheckU16(common, "Value", 3);
    m_levelMax[STAT_GUARD] = Bdat::getValCheckU16(common, "Value", 4);
    m_levelMax[STAT_SKILL] = Bdat::getValCheckU16(common, "Value", 5);
    m_gaugeMax[STAT_ATTACK] = Bdat::getValCheckU16(common, "Value", 6);
    m_gaugeMax[STAT_GUARD] = Bdat::getValCheckU16(common, "Value", 7);
    m_gaugeMax[STAT_SKILL] = Bdat::getValCheckU16(common, "Value", 8);
    m_memberRate[0] = Bdat::getValCheckU16(common, "Value", 34) * 0.01f;
    m_memberRate[1] = Bdat::getValCheckU16(common, "Value", 33) * 0.01f;
    if (reset) {
        for (int i = 0; i < STAT_NUM; i++) {
            m_level[i] = Bdat::getValCheckU16(common, "Value", i) * m_levelMax[i] / m_gaugeMax[i] + 1;
        }
    }
    unsigned char* table = GfDataBdat::getFP(501);
    int row = m_watcher->fn_7100556E90();
    m_increase[STAT_ATTACK][0] = Bdat::getValCheckU8(table, "IncreaseAttackS", row);
    m_increase[STAT_ATTACK][1] = Bdat::getValCheckU8(table, "IncreaseAttackL", row);
    m_increase[STAT_GUARD][0] = Bdat::getValCheckU8(table, "IncreaseGuardS", row);
    m_increase[STAT_GUARD][1] = Bdat::getValCheckU8(table, "IncreaseGuardL", row);
    m_increase[STAT_SKILL][0] = Bdat::getValCheckU8(table, "IncreaseSkillS", row);
    m_increase[STAT_SKILL][1] = Bdat::getValCheckU8(table, "IncreaseSkillL", row);
    m_decrease[STAT_ATTACK][0] = Bdat::getValCheckU8(table, "DecreaseAttack0", row);
    m_decrease[STAT_ATTACK][1] = Bdat::getValCheckU8(table, "DecreaseAttack1", row);
    m_decrease[STAT_GUARD][0] = Bdat::getValCheckU8(table, "DecreaseGuard0", row);
    m_decrease[STAT_GUARD][1] = Bdat::getValCheckU8(table, "DecreaseGuard1", row);
    m_decrease[STAT_SKILL][0] = Bdat::getValCheckU8(table, "DecreaseSkill0", row);
    m_decrease[STAT_SKILL][1] = Bdat::getValCheckU8(table, "DecreaseSkill1", row);
}

// fn_710055A140 (0x710055A140) is not identical yet: 6 words of register order in its level tail (lanes/p75/wip).

void GfWaveBattleBonus::fn_710055A4F0(const fw::UpdateInfo& info) {
    m_decayTimer = info.m_deltaTime + m_decayTimer;
    if (m_decayTimer > 1.0f) {
        for (int i = 0; i < STAT_NUM; i++) {
            if (m_hold[i] == true) {
                m_hold[i] = false;
            } else {
                int decrease = m_decrease[i][m_level[i] * m_gaugeMax[i] / m_levelMax[i] > 100];
                m_level[i] = m_level[i] > decrease ? m_level[i] - decrease : 0;
            }
        }
        m_decayTimer = 0.0f;
    }
}

int GfWaveBattleBonus::fn_710055A5E0() const {
    return getGauge(STAT_ATTACK);
}

int GfWaveBattleBonus::fn_710055A600() const {
    return getGauge(STAT_GUARD);
}

int GfWaveBattleBonus::fn_710055A620() const {
    return getGauge(STAT_SKILL);
}

float GfWaveBattleBonus::fn_710055A640() const {
    return m_level[STAT_ATTACK] / 1000.0f + 1.0f;
}

float GfWaveBattleBonus::fn_710055A660() const {
    return m_level[STAT_GUARD] / -1000.0f + 1.0f;
}

float GfWaveBattleBonus::fn_710055A680() const {
    return m_level[STAT_SKILL] / 1000.0f + 1.0f;
}

bool GfWaveBattleBonus::fn_710055A6A0(int& value, bool& top) const {
    value = getGauge(STAT_ATTACK);
    top = m_gaugeMax[STAT_ATTACK] <= value;
    return true;
}

bool GfWaveBattleBonus::fn_710055A6D0(int& value, bool& top) const {
    value = getGauge(STAT_GUARD);
    top = m_gaugeMax[STAT_GUARD] <= value;
    return true;
}

bool GfWaveBattleBonus::fn_710055A700(int& value, bool& top) const {
    value = getGauge(STAT_SKILL);
    top = m_gaugeMax[STAT_SKILL] <= value;
    return true;
}

GfWaveBattleFever::GfWaveBattleFever(GfWaveBattleObjWatcher* watcher, GfWaveBattleArtsScene* artsScene,
                                     GfWaveBattleSoundCtrl* soundCtrl, GfWaveBattleSePlayer* sePlayer,
                                     GfWaveBattleMenuContexts* menuContexts)
    : m_watcher(watcher), m_artsScene(artsScene), m_soundCtrl(soundCtrl), m_sePlayer(sePlayer),
      m_menuContexts(menuContexts), m_bgmId(0), m_vibration(0), m_gaugeMax(1000.0f), m_gauge(0.0f),
      m_duration(10.0f), m_rate(1.0f), m_feverRate(1.0f), m_effect(0), m_running(false) {
    for (int i = 0; i < 7; i++) {
        m_memberRate[i] = 1.0f;
    }
}

inline void GfWaveBattleFever::stop() {
    if (m_effect != 0) {
        mm::mtl::PtrSingleton<fw::EffectManager>::sys()->fadeOutDead(m_effect);
        m_effect = 0;
    }
    if (mm::mtl::PtrSingleton<GfFieldBgm>::sys() != nullptr) {
        mm::mtl::PtrSingleton<GfFieldBgm>::sys()->m_battleBgmOverrideBoss = 0;
    }
    m_gauge = 0.0f;
    m_running = false;
}

GfWaveBattleFever::~GfWaveBattleFever() {
    stop();
}

void GfWaveBattleFever::fn_710055A7D0() {
    stop();
    fn_710055A840();
}

void GfWaveBattleFever::fn_710055A840() {
    unsigned char* common = GfDataBdat::getFP(500);
    m_bgmId = Bdat::getValCheckU16(common, "Value", 31);
    m_vibration = Bdat::getValCheckU16(common, "Value", 49);
    m_gaugeMax = Bdat::getValCheckU16(common, "Value", 9);
    m_duration = Bdat::getValCheckU16(common, "Value", 10);
    m_feverRate = Bdat::getValCheckU16(common, "Value", 11) * 0.01f;
    m_memberRate[0] = 1.0f;
    for (int i = 1; i < 7; i++) {
        m_memberRate[i] = Bdat::getValCheckU16(common, "Value", 11 + i) * 0.01f;
    }
    m_rate = m_memberRate[0];
}

bool GfWaveBattleFever::fn_710055AA10(int count) {
    float gauge = m_gauge;
    float rate = m_running ? m_feverRate : m_rate;
    m_gauge += count * rate;
    if (m_gaugeMax <= m_gauge) {
        m_gauge = m_gaugeMax;
        if (gauge < m_gaugeMax) {
            m_watcher->fn_71005580A0(m_vibration);
            m_soundCtrl->fn_710056F260(22);
            m_sePlayer->fn_71005717E0(7);
        }
        return true;
    }
    return false;
}

int GfWaveBattleFever::fn_710055AAB0() const {
    if (m_gauge <= 0.0f) {
        return 0;
    }
    if (m_gaugeMax <= m_gauge) {
        return 100;
    }
    return m_gauge / m_gaugeMax * 100.0f;
}

bool GfWaveBattleFever::fn_710055AAF0() {
    if (m_running) {
        return false;
    }
    if (m_gauge < m_gaugeMax) {
        return false;
    }
    m_running = true;
    m_soundCtrl->fn_710056F260(23);
    m_menuContexts->fn_710055FD00();
    GfFieldBgm* bgm = mm::mtl::PtrSingleton<GfFieldBgm>::sys();
    bgm->m_battleBgmOverrideBoss = m_bgmId;
    m_effect = mm::mtl::PtrSingleton<fw::EffectManager>::sys()->create("cmn_000_051", nullptr, true);
    return true;
}

void GfWaveBattleFever::fn_710055AB90(const fw::UpdateInfo& info) {
    if (m_running == true && !m_artsScene->fn_7100546F00()) {
        float drain = m_gaugeMax / m_duration * info.m_deltaTime;
        m_gauge -= drain;
        if (m_gauge <= 0.0f) {
            stop();
            fn_710055AC60();
            m_soundCtrl->fn_710056F260(24);
        }
    }
}

void GfWaveBattleFever::fn_710055AC60() {
    std::vector<GfWaveBattleObjWatcher::Slot*, mm::mtl::StlAllocator<GfWaveBattleObjWatcher::Slot*> > slots(
        getAllocator(ALLOCATOR(0)));
    slots.reserve(6);
    m_watcher->fn_7100557120(slots);
    int count = 0;
    for (GfWaveBattleObjWatcher::Slot* slot : slots) {
        if (slot->isUsed()) {
            count += static_cast<TUnk_E3FD40*>(slot->m_property)->m_soundTriggers[1].m_ready;
        }
    }
    m_rate = m_memberRate[count];
}

GfWaveBattleObjListener::GfWaveBattleObjListener() {
    clear();
    GfObjManager::addListener(this, static_cast<OBJEVT>(0));
}

GfWaveBattleObjListener::~GfWaveBattleObjListener() {
    GfObjManager::removeListener(this);
    clear();
}

unsigned int GfWaveBattleObjListener::fn_710055AE80() const {
    unsigned int count = 0;
    for (const GfWaveBattleObjWatcher::Slot& slot : m_slots) {
        if (slot.m_handle != reinterpret_cast<GF_OBJ_HANDLE*>(-1)) {
            count++;
        }
    }
    return count;
}

void GfWaveBattleObjListener::fn_710055AF00(bool on) {
    for (GfWaveBattleObjWatcher::Slot& slot : m_slots) {
        if (slot.m_handle != reinterpret_cast<GF_OBJ_HANDLE*>(-1) && slot.m_property != nullptr) {
            static_cast<TUnk_E3FD08*>(slot.m_property)->fn_71005BA170(on);
        }
    }
}

void GfWaveBattleObjListener::listenerGfObj(OBJEVT evt, GF_OBJ_HANDLE* handle, unsigned int arg) {
    switch (evt) {
    case 2:
        if (arg == 8) {
            fn_710055B090(handle);
        }
        break;
    case 4:
        if (arg == 8) {
            fn_710055B260(handle);
        }
        break;
    }
}

void GfWaveBattleObjListener::fn_710055B090(GF_OBJ_HANDLE* handle) {
    gmk::AGmkBase* gmk = gmk::getBindedGmkInst(handle);
    if (gmk == nullptr || gmk->getGmkType() != gmk::GmkType(0x40)) {
        return;
    }
    GfObj* obj = GfObjUtil::getObj(handle);
    if (obj == nullptr) {
        return;
    }
    TUnk_E3FD08* property = obj->getComponent<TUnk_E3FD08>(GFCOM_SLOT_PROPERTY);
    if (property == nullptr) {
        return;
    }
    for (int i = 0; i < 10; i++) {
        GfWaveBattleObjWatcher::Slot& slot = m_slots[i];
        if (slot.m_handle == handle) {
            return;
        }
        if (slot.m_handle == reinterpret_cast<GF_OBJ_HANDLE*>(-1)) {
            slot.m_handle = handle;
            slot.m_property = property;
            slot.m_id = i;
            return;
        }
    }
}

void GfWaveBattleObjListener::fn_710055B260(GF_OBJ_HANDLE* handle) {
    for (GfWaveBattleObjWatcher::Slot& slot : m_slots) {
        if (slot.m_handle == handle) {
            slot.m_handle = reinterpret_cast<GF_OBJ_HANDLE*>(-1);
            slot.m_property = nullptr;
            slot.m_id = -1;
        }
    }
}

}  // namespace gf
