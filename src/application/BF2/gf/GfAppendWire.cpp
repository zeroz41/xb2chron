#include "classes/gf/GfSound.h"
#include "classes/gf/GfWeapon.h"
#include "classes/gf/GfArenaBattle.h"
#include "classes/gf/GfArenaJingle.h"
#include "classes/gf/GfArenaParty.h"
#include "gf/GfItemUtil.h"
#include "classes/gf/GfBdatChrBl.h"
#include "classes/gf/GfEvent.h"
#include "gf/GfDataBlade.h"
#include "classes/gf/GfGameArena.h"
#include "gf/GfArenaUtil.h"
#include "classes/gf/GfMenuObjBtlchTelop.h"
#include "btl/Utility.h"
#include "classes/gf/GfBdatBtl.h"
#include "classes/gf/GfGameParty.h"
#include "gf/GfDataParty.h"
#include "classes/gf/GfGameCond.h"
#include "classes/gf/GfPlayComStartTutorial.h"
#include "classes/gmk/GmkBattleChallenge.h"
#include "classes/gf/GfMenuObjBtlTime.h"
#include "classes/gf/GfAppendWire.h"
#include "classes/anm/Skeleton.h"
#include "classes/fw/ModelObject.h"
#include "classes/gf/GfComModel.h"
#include "classes/gmk/AGmkBase.h"
#include "fw/Transform.h"
#include "fw/UpdateInfo.h"
#include "gf/GfDataDriver.h"
#include "gf/GfObjAcc.h"
#include "gf/GfObjUtil.h"
#include "classes/gf/DataParamAcc.h"
#include "gf/GfUtil.h"
#include "ml/ScnObjAccResNode.h"
#include <string.h>
#include "gf/GfGameUtilDiff.h"
#include "gf/GfGameUtil.h"
#include "gf/GfKizunaringBlade.h"
#include "gf/GfPlayFactory.h"
#include "gf/MapJumpForBattleStart.h"
#include "classes/gf/SCOM_FADE.h"
#include "classes/gf/GfBdatChrDr.h"
#include "classes/gf/GfReqManager.h"
#include "gf/GfReqCommand.h"
#include "gf/SDataBlade.h"
#ifdef XC2_SW2
#include "gf/FileStaticVec3.h"   // Switch 2: these units construct its two constants
#endif

namespace gf {

void GfAppendWire::startWireWithClose(GF_OBJ_HANDLE* target, float time, float holdTime, float closeTime) {
    endWire(0.0f);
    if (m_state == STATE_NONE) {
        GfObjAcc wire(m_wire);
        wire.setAlphaNormal(1.0f);
    }
    m_state = STATE_EXTEND;
    m_target = target;
    m_time = time;
    m_timer = 0.0f;
    {
        GfObjAcc acc(target);
        m_targetBone = acc.getBoneIdx("JD_hip");
        if (m_targetBone < 0) {
            m_targetBone = acc.getBoneIdx("JD_hipA");
        }
    }
    m_holdTime = holdTime;
    m_closeTime = closeTime;
    checkAndSetupSalvagePoint();
}

GfArenaBattle::~GfArenaBattle() {
    if (m_context != nullptr) {
        m_context->release();
        m_context = nullptr;
    }
}

void GfArenaBattle::mapjumpForBattleStart() {
    m_best.m_value8 = 0;
    m_best.m_flag8 = 0;
    m_best.m_value0 = 0;
    m_best.m_value4 = 0;
    pad_7C = 0;
    m_score = ArenaBattleInfo();
    m_result = 0;
    m_resultScore.m_id = 0;
    m_resultScore.pad_4 = 0;
    m_resultScore.m_value = 0;
    m_resultScore.pad_C = 0;
    m_score.m_id = m_key.m_id;
    pad_98 = false;
    pad_AC = false;
    m_owner->m_record.m_value2C = 0;
    m_owner->m_record.m_value28 = 0;
    GfArenaUtil::setupBattleMapWeather(m_key.m_id);
    GfMenuObjBtlTime::reset();
    pad_94 = 1;
    MapJumpForBattleStart param;
    param.m_mapjumpId = GfBdatBtl::get()->getBTL_ChBtlMapJump(m_key.m_id);
    param.pad_4 = 1;
    param.pad_5 = 0;
    GfPlayFactory::createMapJumpForBattleStart(param);
    m_isWaiting = true;
    do {
        m_owner->sleep(0);
    } while (m_isWaiting);
}

void GfArenaBattle::execBattleStart(fw::UpdateInfo const&) {
    m_isDone = false;
    pad_A8 = 1;
    while (GfGameManager::isFading(-1)) {
        m_owner->sleep(0);
    }
    if (m_context == nullptr) {
        m_context = GfMenuCallContext::create();
        if (m_context == nullptr) {
            return;
        }
    }
    m_context->reset();
    GfMenuObjBtlchTelop::OpenParam param = {0, 0};
    if (GfMenuObjBtlchTelop::open(m_context, param)) {
        btl::Utility::ChallengeBattleStartTelopCallback();
        while (!m_context->isTerm()) {
            m_owner->sleep(0);
        }
    }
}

void GfArenaBattle::execBattle(fw::UpdateInfo const&) {
    pad_7C = 0;
    pad_98 = true;
    m_isDone = false;
    gmk::GmkBattleChallenge::sm_targetGmkBdatId = m_key.m_id;
    unsigned int mode = GfBdatBtl::get()->getBTL_ChBtlType(m_key.m_id);
    if (pad_7C == 0) {
        if (mode == 3) {
            do {
                if (m_result == 2 || m_owner->isDestroyNow()) {
                    break;
                }
                m_owner->sleep(0);
            } while (pad_7C == 0);
        } else {
            do {
                if (m_result == 2 || m_owner->isDestroyNow()) {
                    break;
                }
                unsigned int wave = gmk::GmkBattleChallenge::sm_battleStatus.m_waveIndex;
                if (pad_A8 != wave) {
                    int result = gmk::GmkBattleChallenge::sm_battleStatus.m_result;
                    if (m_context != nullptr || (m_context = GfMenuCallContext::create()) != nullptr) {
                        m_context->reset();
                        GfMenuObjBtlchTelop::OpenParam param;
                        param.m_type = wave != 0 ? (result == 1 ? 2 : 1) : 0;
                        param.m_value = wave;
                        if (GfMenuObjBtlchTelop::open(m_context, param)) {
                            pad_A8 = wave;
                        }
                    }
                }
                m_owner->sleep(0);
            } while (pad_7C == 0);
        }
    }
    while (GfPlayComStartTutorial::s_activateCount > 0) {
        m_owner->sleep(0);
    }
    gmk::GmkBattleChallenge::terminate();
    pad_98 = false;
    m_isDone = true;
}

void GfArenaBattle::mapjumpForReturnFieldForObjCleanup() {
    m_owner->m_partySetup->setupLevelForBattleEnd();
    memcpy(GfGameUtilDiff::getUseSoundUiOption(), m_option, sizeof(m_option));
    GfEvent::callChangeGameDifficult();
}

GfArenaJingle::GfArenaJingle()
    : m_category(reinterpret_cast<GF_SE_CATEGORY_HANDLE*>(-1)), m_delay(0.0f), m_fadeTime(0.0f), m_bgm(0) {}

GfArenaJingle::~GfArenaJingle() {}

void GfArenaJingle::initialize() {
    if (GfSound* sound = GfSound::get()) {
        m_category = sound->createCategoryHandle();
    }
}

void GfArenaJingle::finalize() {
    if (GfSound* sound = GfSound::get()) {
        sound->releaseCategoryHandle(m_category);
    }
}

void GfArenaJingle::update(const fw::UpdateInfo& info) {
    GfSound* sound = GfSound::get();
    if (sound == nullptr) {
        return;
    }
    if (m_delay > 0.0f) {
        m_delay -= info.m_deltaTime;
        if (m_delay <= 0.0f) {
            m_delay = 0.0f;
            m_handle = sound->playBgm(m_bgm, m_fadeTime, false, 0, static_cast<fw::SoundCategory>(3));
            m_fadeTime = 0.0f;
            m_bgm = 0;
        }
    }
    if (m_handle.isValid() && !sound->isPlaying(m_handle)) {
        stop();
    }
}

void GfArenaJingle::playJingle(unsigned int bgm, float fadeTime, float delay) {
    if (m_handle.isValid()) {
        return;
    }
    if (GfSound* sound = GfSound::get()) {
        m_fadeTime = fadeTime;
        m_delay = delay + 0.001f;
        m_bgm = bgm;
        sound->setCategoryVolume(m_category, static_cast<fw::SoundCategory>(1), 0.0f, 1.0f);
    }
}

GfArenaParty::GfArenaParty(GfGameArena* owner) : m_owner(owner) {}

void GfArenaParty::setupLevelForBattleStart(const ArenaBattleStart& key) {
    GfArenaUtil::setupLevelForBattleStart(m_lists, key);
    for (const ArenaChanged::Entry38& entry : m_lists.m_list38) {
        GfDataDriver::setLevel(entry.m_driver, entry.m_challengeLevel);
    }
    m_owner->m_record.m_lists.m_list38 = m_lists.m_list38;
}

void GfArenaParty::setupWeaponParamForBattleStart(const ArenaBattleStart& key) {
    GfArenaUtil::setupRankForBattleStart(m_lists, key);
    m_owner->m_record.m_lists.m_listE0 = m_lists.m_listE0;
}

}  // namespace gf
