// Switch 2 only (Mercenaries Plus): the wave battle's clock (GfWaveBattleClock, see its header): the time left and
// the waves the GmkMplus gimmick publishes, and the time warning on the time menu.
#include "gf/FileStaticVec3.h"  // Switch 2: this unit constructs its two constants (its only static initializer)
#include "classes/gf/unit_710054C580.h"
#include "classes/gf/GfDataBdat.h"
#include "classes/gmk/GmkMplus.h"
#include "plugin/Bdat.h"

namespace gf {

GfWaveBattleClock::GfWaveBattleClock(GfWaveBattleMenuContexts* menuContexts)
    : m_waveNum(0), m_waveIndex(0), m_waveCount(0), m_seconds(0.0f), m_waitTime(0.0f), m_warnTime(0.0f),
      m_totalTime(0.0f),
      m_warning(false), m_menuContexts(menuContexts) {
    m_warnTime = Bdat::getValCheckU16(GfDataBdat::getFP(500), "Value", 51);
}

GfWaveBattleClock::~GfWaveBattleClock() {}

bool GfWaveBattleClock::fn_710056AE80() const {
    return gmk::GmkMplus::sm_battleStatus.m_isEnd;
}

bool GfWaveBattleClock::fn_710056AE90() const {
    return gmk::GmkMplus::sm_battleStatus.m_result == 1;
}

void GfWaveBattleClock::fn_710056AEB0(unsigned int targetGmkBdatId) {
    gmk::GmkMplus::sm_targetGmkBdatId = targetGmkBdatId;
}

void GfWaveBattleClock::fn_710056AEC0() {
    m_totalTime = 0.0f;
    m_warning = false;
    m_waveNum = 0;
    m_waveIndex = 0;
    m_waveCount = 0;
    m_seconds = 0.0f;
    m_waitTime = 0.0f;
}

void GfWaveBattleClock::fn_710056AEE0() {
    gmk::GmkMplus::fn_71006ABDA0();
}

void GfWaveBattleClock::fn_710056AEF0() {
    if (m_warning == true) {
        m_menuContexts->fn_710055F720();
        m_warning = false;
    }
}

void GfWaveBattleClock::fn_710056AF30() {
    m_totalTime += m_waitTime - m_seconds;
}

void GfWaveBattleClock::fn_710056AF50() {
    if (gmk::GmkMplus::sm_battleStatus.m_result == 0) {
        m_seconds = gmk::GmkMplus::sm_battleStatus.m_timer;
        m_waitTime = gmk::GmkMplus::sm_battleStatus.m_waitTime;
    }
    if (!m_warning && m_seconds <= m_warnTime && m_waitTime > 0.0f) {
        m_warning = true;
        m_menuContexts->fn_710055FF70();
    }
}

void GfWaveBattleClock::fn_710056AFC0() {
    // both read before either store (one load pair); the index first gives the original's register order
    unsigned int waveIndex = gmk::GmkMplus::sm_battleStatus.m_waveIndex;
    unsigned int waveNum = gmk::GmkMplus::sm_battleStatus.m_waveNum;
    m_waveNum = waveNum;
    m_waveIndex = waveIndex;
}

}  // namespace gf
