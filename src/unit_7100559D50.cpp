// Switch 2 only (Mercenaries Plus): the wave battle party's bonus levels (GfWaveBattleBonus, see its header): the
// attack, guard and skill levels the party's actions raise and time lets decay, read from the MP_Common table (500)
// and the per-member-count table 501.
#include "gf/FileStaticVec3.h"  // Switch 2: this unit constructs its two constants
#include "classes/gf/unit_710054C580.h"
#include "classes/gf/GfDataBdat.h"
#include "fw/UpdateInfo.h"
#include "plugin/Bdat.h"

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

}  // namespace gf
