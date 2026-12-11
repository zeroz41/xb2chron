#include "gf/FileStaticVec3.h"  // Switch 2: this unit constructs its two constants
#include "classes/gf/unit_710054C580.h"
#include "classes/gf/GfGameSpeed.h"
#include "classes/gf/GfMenuCallContext.h"
#include "classes/gf/GfMenuManager.h"
#include "classes/gf/GfMenuObjElementEff.h"
#include "classes/gf/GfMenuObjTargetCursor.h"
#include "classes/gf/GfMenuObjTargetInfo.h"
#include "classes/gf/GfMenuObjDamageValue.h"
#include "classes/gf/GfMenuObjDamageBuff.h"
#include "classes/gf/GfDataBdat.h"
#include "classes/gf/SCOM_TARGET_UI.h"
#include "classes/gf/unit_71004B01E0.h"
#include "classes/gf/unit_71004B47C0.h"
#include "classes/gf/unit_71004BDBA0.h"
#include "classes/gf/unit_71004CAAB0.h"
#include "classes/gf/unit_71004C2FC0.h"
#include "unit_710056D720.h"
#include "gf/GfGameUtil.h"
#include "gf/GfMenuBdat.h"
#include "plugin/Bdat.h"

namespace gf {

GfWaveBattleGameSpeed::GfWaveBattleGameSpeed() : m_slots(0), m_speeds(), m_playSpeed(GfGameSpeed::getPlaySpeed()) {
    m_speeds[0] = 1.0f;
    m_speeds[1] = 1.0f;
}

GfWaveBattleGameSpeed::~GfWaveBattleGameSpeed() {
    GfGameSpeed::setPlaySpeed(m_playSpeed);
}

void GfWaveBattleGameSpeed::fn_710055F250(unsigned int slot) {
    m_slots &= ~(1 << slot);
    m_speeds[slot] = 1.0f;
    float speed;
    if (m_slots & 1) {
        speed = m_speeds[0];
    } else if (m_slots & 2) {
        speed = m_speeds[1];
    } else {
        speed = 1.0f;
    }
    GfGameSpeed::setPlaySpeed(speed);
}

void GfWaveBattleGameSpeed::fn_710055F290(float speed, unsigned int slot) {
    m_slots |= 1 << slot;
    m_speeds[slot] = speed;
    float play;
    if (m_slots & 1) {
        play = m_speeds[0];
    } else if (m_slots & 2) {
        play = m_speeds[1];
    } else {
        play = 1.0f;
    }
    GfGameSpeed::setPlaySpeed(play);
}

GfWaveBattleStateData::GfWaveBattleStateData() : m_duration(0.0f), m_time(0.0f), m_finished(false), m_first(false),
                                                 m_running(false) {}

GfWaveBattleStateData::~GfWaveBattleStateData() {}

void GfWaveBattleStateData::fn_710055F2F0() {
    m_time = 0.0f;
    m_finished = false;
    m_first = true;
    m_running = true;
}

void GfWaveBattleStateData::fn_710055F310(float duration) {
    m_duration = duration;
    m_time = 0.0f;
    m_finished = false;
    m_first = true;
    m_running = true;
}

void GfWaveBattleStateData::fn_710055F330() {
    if (m_duration > 0.0f) {
        m_time = 0.0f;
        m_finished = false;
        m_first = true;
        m_running = true;
    }
}

void GfWaveBattleStateData::fn_710055F360() {
    m_finished = false;
    m_running = false;
}

void GfWaveBattleStateData::fn_710055F370(float dt) {
    if (m_running == true) {
        if (m_first == true) {
            m_first = false;
        } else {
            m_time += dt;
        }
        if (m_duration <= m_time) {
            m_running = false;
            m_finished = true;
        }
    }
}

// a context's reference given back: the holder's pointer cleared
static inline void releaseContext(GfMenuCallContext*& context) {
    if (context != nullptr) {
        context->release();
        context = nullptr;
    }
}

GfWaveBattleMenuContexts::GfWaveBattleMenuContexts(GfGameWaveBattle* owner)
    : m_owner(owner), m_target(nullptr), m_elementEffContext(GfMenuCallContext::create()),
      m_bonusContext(GfMenuCallContext::create()), m_telopContextA(GfMenuCallContext::create()),
      m_feverContext(GfMenuCallContext::create()), m_telopContextB(GfMenuCallContext::create()),
      m_missionContext(GfMenuCallContext::create()), m_pcGaugeContext(GfMenuCallContext::create()),
      m_pcStatusContext(GfMenuCallContext::create()), m_telopContextC(GfMenuCallContext::create()),
      m_resultContext(GfMenuCallContext::create()), m_hudOn(false), m_enemyStatus(false), m_hudOpen(false) {}

GfWaveBattleMenuContexts::~GfWaveBattleMenuContexts() {
    releaseContext(m_resultContext);
    releaseContext(m_telopContextC);
    releaseContext(m_pcStatusContext);
    releaseContext(m_pcGaugeContext);
    releaseContext(m_missionContext);
    releaseContext(m_telopContextB);
    releaseContext(m_feverContext);
    releaseContext(m_telopContextA);
    releaseContext(m_bonusContext);
    releaseContext(m_elementEffContext);
}

void GfWaveBattleMenuContexts::fn_710055F620(void* target) {
    m_target = target;
}

void GfWaveBattleMenuContexts::fn_710055F630() {
    GfMenuManager::loadBchUI();
}

void GfWaveBattleMenuContexts::fn_710055F640() {
    GfMenuManager::unloadBchUI();
}

void GfWaveBattleMenuContexts::fn_710055F660() {
    while (!GfMenuManager::isLoadedBchUI()) {
        m_owner->fn_710054CBE0(0);
    }
}

void GfWaveBattleMenuContexts::fn_710055F6A0() {
    m_hudOn = true;
    GfMenuObjMnu314PcGauge::fn_71004BF2A0();
    GfMenuObjMnu300Bonus::fn_71004B17E0();
}

void GfWaveBattleMenuContexts::fn_710055F6D0() {
    m_hudOn = false;
    GfMenuObjMnu302Time::fn_71004CCE20();
    GfMenuObjMnu314PcGauge::fn_71004BF310();
    GfMenuObjMnu305EnemyStatus::fn_71004B27B0(true);
    GfMenuObjMnu313FieldGimmick::fn_71004BDDF0(true);
    GfMenuObjMnu312PcTarget::fn_71004C1370(true);
    GfMenuObjTargetCursor::disp(true);
    GfMenuObjTargetInfo::disp(true);
}

void GfWaveBattleMenuContexts::fn_710055F720() {
    GfMenuObjMnu302Time::fn_71004CCE20();
}

void GfWaveBattleMenuContexts::fn_710055F730() {
    if (m_hudOn == true && !m_hudOpen) {
    m_hudOpen = true;
    GfMenuObjMnu300Bonus::fn_71004B16D0(m_bonusContext);
    GfMenuObjMnu303Fever::fn_71004B47C0(m_feverContext);
    GfMenuObjMnu314PcGauge::fn_71004BF1B0(m_pcGaugeContext);
    GfMenuObjMnu304PcStatus::fn_71004C0C70(m_pcStatusContext);
    GfMenuObjMnu306MissionDetails::fn_71004BF060(m_missionContext);
    GfMenuObjMnu302Time::fn_71004CCEC0();
    if (m_enemyStatus == true) {
        m_enemyStatus = false;
        GfMenuObjMnu305EnemyStatus::fn_71004B27B0(true);
    }
    GfMenuObjMnu313FieldGimmick::fn_71004BDDF0(true);
    GfMenuObjMnu312PcTarget::fn_71004C1370(true);
    GfMenuObjTargetCursor::disp(true);
    GfMenuObjTargetInfo::disp(true);
    }
}

void GfWaveBattleMenuContexts::fn_710055F7E0(bool enemyStatus) {
    if (m_hudOpen == true) {
        m_hudOpen = false;
        m_enemyStatus = enemyStatus;
        GfMenuObjTargetInfo::disp(false);
        GfMenuObjTargetCursor::disp(false);
        GfMenuObjMnu312PcTarget::fn_71004C1370(false);
        GfMenuObjMnu313FieldGimmick::fn_71004BDDF0(false);
        if (m_enemyStatus == true) {
            GfMenuObjMnu305EnemyStatus::fn_71004B27B0(false);
        }
        GfMenuObjMnu302Time::fn_71004CCF40();
        GfMenuObjMnu306MissionDetails::fn_71004BF0F0();
        GfMenuObjMnu304PcStatus::fn_71004C0CF0();
        GfMenuObjMnu314PcGauge::fn_71004BF230();
        GfMenuObjMnu303Fever::fn_71004B4840();
        GfMenuObjMnu300Bonus::fn_71004B1760();
    }
}

void GfWaveBattleMenuContexts::fn_710055F870(int combo) {
    GfMenuObjElementEff::StartParam param;
    param.m_combo = combo;
    GfMenuObjElementEff::start(m_elementEffContext, param);
}

void GfWaveBattleMenuContexts::fn_710055F8A0() {
    GfMenuObjElementEff::cancel(m_elementEffContext);
}

bool GfWaveBattleMenuContexts::fn_710055F8B0() {
    return m_elementEffContext->isActive();
}

void GfWaveBattleMenuContexts::fn_710055F8C0(GF_OBJ_HANDLE* handle, GfMenuCallContext*& context) {
    context = GfMenuCallContext::create();
    GfMenuObjTargetInfo::OpenEnemyParam param;
    param.m_offset.m_offset = mm::Vec3(0.0f, 0.0f, 0.0f);
    param.m_offset.m_bone = nullptr;
    param.m_obj = handle;
    GfMenuBdat::getMenuOffset(GfGameUtil::getUiOffsetId(handle), param.m_offset);
    GfMenuObjTargetInfo::fn_7100521530(context, param);
}

void GfWaveBattleMenuContexts::fn_710055F930(GfMenuCallContext*& context) {
    if (context != nullptr) {
        GfMenuObjTargetInfo::close(context);
        releaseContext(context);
    }
}

void GfWaveBattleMenuContexts::fn_710055F990(GF_OBJ_HANDLE* handle, GfMenuCallContext*& context) {
    context = GfMenuCallContext::create();
    GfMenuObjMnu313FieldGimmick::OpenParam param;
    param.m_obj = handle;
    param.m_kind = 0;
    param.m_offset.m_offset = mm::Vec3(0.0f, 0.0f, 0.0f);
    param.m_offset.m_bone = nullptr;
    GfMenuBdat::getMenuOffset(GfGameUtil::getUiOffsetId(handle), param.m_offset);
    GfMenuObjMnu313FieldGimmick::fn_71004BDBA0(context, param);
}

void GfWaveBattleMenuContexts::fn_710055FA00(GF_OBJ_HANDLE* handle, GfMenuCallContext*& context) {
    context = GfMenuCallContext::create();
    GfMenuObjMnu313FieldGimmick::OpenParam param;
    param.m_obj = handle;
    param.m_kind = 1;
    param.m_offset.m_offset = mm::Vec3(0.0f, 0.0f, 0.0f);
    param.m_offset.m_bone = nullptr;
    GfMenuBdat::getMenuOffset(GfGameUtil::getUiOffsetId(handle), param.m_offset);
    GfMenuObjMnu313FieldGimmick::fn_71004BDBA0(context, param);
}

void GfWaveBattleMenuContexts::fn_710055FA80(GF_OBJ_HANDLE* handle, GfMenuCallContext*& context) {
    context = GfMenuCallContext::create();
    GfMenuObjMnu313FieldGimmick::OpenParam param;
    param.m_obj = handle;
    param.m_kind = 2;
    param.m_offset.m_offset = mm::Vec3(0.0f, 0.0f, 0.0f);
    param.m_offset.m_bone = nullptr;
    GfMenuBdat::getMenuOffset(GfGameUtil::getUiOffsetId(handle), param.m_offset);
    GfMenuObjMnu313FieldGimmick::fn_71004BDBA0(context, param);
}

void GfWaveBattleMenuContexts::fn_710055FB00(GfMenuCallContext*& context) {
    if (context != nullptr) {
        GfMenuObjMnu313FieldGimmick::fn_71004BDD30(context, 0);
        releaseContext(context);
    }
}

void GfWaveBattleMenuContexts::fn_710055FB60(GfMenuCallContext*& context) {
    if (context != nullptr) {
        GfMenuObjMnu313FieldGimmick::fn_71004BDD30(context, 1);
        releaseContext(context);
    }
}

void GfWaveBattleMenuContexts::fn_710055FBC0(GfMenuCallContext*& context) {
    if (context != nullptr) {
        GfMenuObjMnu313FieldGimmick::fn_71004BDD30(context, 2);
        releaseContext(context);
    }
}

void GfWaveBattleMenuContexts::fn_710055FC20(GF_OBJ_HANDLE* handle, int offsetId, GfMenuCallContext*& context) {
    context = GfMenuCallContext::create();
    GfMenuObjMnu312PcTarget::OpenParam param;
    param.m_obj = handle;
    param.m_offset.m_offset = mm::Vec3(0.0f, 0.0f, 0.0f);
    param.m_offset.m_bone = nullptr;
    GfMenuBdat::getMenuOffset(offsetId, param.m_offset);
    GfMenuObjMnu312PcTarget::fn_71004C11C0(context, param);
}

void GfWaveBattleMenuContexts::fn_710055FC90(GfMenuCallContext*& context) {
    if (context != nullptr) {
        GfMenuObjMnu312PcTarget::fn_71004C12C0(context);
        releaseContext(context);
    }
}

void GfWaveBattleMenuContexts::fn_710055FCF0() {
    GfMenuObjMnu307Telop::fn_71004CABE0(m_telopContextA);
}

void GfWaveBattleMenuContexts::fn_710055FD00() {
    GfMenuObjMnu303Fever::fn_71004B48B0();
    GfMenuObjMnu307Telop::fn_71004CABF0(m_telopContextB);
}

bool GfWaveBattleMenuContexts::fn_710055FD30() {
    return GfMenuObjMnu307Telop::fn_71004CAAB0(m_telopContextC);
}

bool GfWaveBattleMenuContexts::fn_710055FD40(unsigned int wave) {
    return GfMenuObjMnu307Telop::fn_71004CABA0(m_telopContextC, wave);
}

void GfWaveBattleMenuContexts::fn_710055FD50() {
    GfMenuObjMnu307Telop::fn_71004CABB0(m_telopContextC);
}

void GfWaveBattleMenuContexts::fn_710055FD60() {
    GfMenuObjMnu307Telop::fn_71004CABC0(m_telopContextC);
}

void GfWaveBattleMenuContexts::fn_710055FD70() {
    GfMenuObjMnu307Telop::fn_71004CABD0(m_telopContextC);
}

bool GfWaveBattleMenuContexts::fn_710055FD80() {
    return m_telopContextC != nullptr && m_telopContextC->isTerm();
}

void GfWaveBattleMenuContexts::fn_710055FD90() {
    GfMenuObjMnu311Result::OpenParam param;
    static_cast<GfWaveBattleResult*>(m_target)->fn_710056E8D0(param);
    GfMenuObjMnu311Result::fn_71004C3100(m_resultContext, param);
}

bool GfWaveBattleMenuContexts::fn_710055FDE0() {
    return m_resultContext->isActive();
}

void GfWaveBattleMenuContexts::fn_710055FDF0() {
    SCOM_TARGET_UI::create(reinterpret_cast<GF_OBJ_HANDLE*>(-1));
}

void GfWaveBattleMenuContexts::fn_710055FE00(GF_OBJ_HANDLE* handle) {
    if (m_hudOn == true) {
        SCOM_TARGET_UI::create(handle);
    }
}

void GfWaveBattleMenuContexts::fn_710055FE20(GF_OBJ_HANDLE* handle, unsigned int value) {
    if (GfMenuManager::getTargetObjHandle() == handle) {
        GfMenuObjMnu305EnemyStatus::fn_71004B2820(value);
    }
}

void GfWaveBattleMenuContexts::fn_710055FF70() {
    GfMenuObjMnu302Time::fn_71004CCFC0();
}

}  // namespace gf
