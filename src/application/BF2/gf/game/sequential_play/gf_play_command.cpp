#include "classes/gf/GfPlayComIraCampSave.h"
#include "gf/GfQuestUtil.h"
#include "classes/gf/GfPlayComChainAttack.h"
#include "classes/gf/GfPlayComMoverSwitch.h"
#include "classes/gf/GfPlayComFieldTbox.h"
#include "classes/gf/GfGameEvent.h"
#include "classes/gf/GfFieldBgm.h"
#include "classes/gf/GfPlayComEvent.h"
#include <string.h>
#include "classes/gf/GfComAsm.h"
#include "classes/tl/TitleMain.h"
#include "gf/GfGameUtil.h"
#include "classes/gmk/GmkTbox.h"
#include "classes/gmk/GmkManager.h"
#include "classes/gf/GfPlayComPlayerDead.h"
#include "classes/gf/GfPlayComTalk.h"
#include "gf/GfQuestUtil.h"
#include "gf/GfAchievStats.h"
#include "classes/gf/GfGameTalk.h"
#include "gf/GfObjInfo.h"
#include "classes/gf/GfObjManager.h"
#include "classes/gf/GfObjSetupNpc.h"
#include "classes/gf/GfManager.h"
#include "gf/GfDataBlade.h"
#include "classes/gf/GfDeadCamera.h"
#include "classes/gf/SCOM_CHAR_DEAD.h"
#include "gf/MsgObjectNotifyDead.h"
#include "gf/ParamObj.h"
#include "btl/Utility.h"
#include "classes/gf/GfGameScene.h"
#include "classes/gf/GfPlayComWaitBattleEnd.h"
#include "gf/MsgObjectHealHp.h"
#include "gf/GfObjUtil.h"
#include "classes/gf/GfObj.h"
#include "classes/gf/GfPlayComScriptTutorialSeq.h"
#include "classes/gf/GfPlayComMapjumpForLeaveMercenariesPlus.h"
#include "classes/gf/GfPlayComMapjumpForBattleMapFromMercenariesPlus.h"
#include "classes/gf/GfPlayComStartMercenariesPlus.h"
#include "classes/gf/unit_710054C580.h"
#include "gf/MsgGameWaveBattle.h"
#include "classes/gf/GfGameScene.h"
#include "classes/gf/GfFieldWeather.h"
#include "classes/gf/GfPlayComEventWeather.h"
#include "classes/fw/Framework.h"
#include "classes/ml/Scn.h"
#include "ml/ScnRenderDrSysParmAcc.h"
#include "fw/RenderParam.h"
#include "classes/gf/GfPlayComIraCampSave.h"
#include "gf/GfReqParam.h"
#include "gf/GfReqCommand.h"
#include "classes/gf/GfPlayComMapjump.h"
#include "classes/gf/GfMenuObjCommonText.h"
#include "classes/gf/GfPlayComResetBlade.h"
#include "classes/gf/GfPlayComMenuObjCommonText.h"
#include "classes/gf/GfGameParty.h"
#include "gf/GfReqCommand.h"
#include "algorithm"
#include "classes/gf/GfPlayComGmkCameraSeq.h"
#include "classes/gf/GfPlayComGmkTutorialSeq.h"
#include "classes/gf/GfMenuManager.h"
#include "classes/gf/MenuCommonWindowParam.h"
#include "classes/gf/GfPlayComMenuCommon.h"
#include "classes/gf/GfPlayComMenuCommonFromParam.h"
#include "classes/gf/GfPlayComQuestOrderUI.h"
#include "classes/gf/GfPlayComQuestCompleteUI.h"
#include "classes/gf/GfMenuObjQuestLog.h"
#include "classes/gf/GfQuestManager.h"
#include "classes/gf/GfGameScene.h"
#include "classes/gf/GfGameEvent.h"
#include "classes/gf/GfFieldGimmick.h"
#include "classes/gf/GfPlayComEventFade.h"
#include "classes/gf/GfGameScene.h"
#include "classes/gf/GfMenuManager.h"
#include "gf/GfDataUtil.h"
#include "classes/gf/GfPlayComMenuPrecious.h"
#include "classes/gf/GfPlayComMenuChapterSave.h"
#include "classes/gf/GfPlayComResetBladePlayerStop.h"
#include "classes/gf/GfPlayComEventPlayerStop.h"
#include "classes/gf/GfPlayComStartTutorial.h"
#include "classes/gf/GfPlayComAfterEventScript.h"
#include "gf/GfDataEvent.h"
#include "classes/gf/GfGameEvent.h"
#include "classes/gf/GfReqSmallCom.h"
#include "classes/gf/SCOM_SCRIPT.h"
#include "gf/GfReqCommand.h"
#include "classes/gf/DataParamAcc.h"
#include "classes/gf/GfFieldGmkTutorial.h"
#include "gf/GfGameUtil.h"
#include "classes/gf/GfPlayComWaitEvent.h"
#include "classes/gf/GfPlayComWaitPlayerToStartGmkTuto.h"
#include "classes/tl/TitleMain.h"
#include "gf/ParamReturnTitle.h"
#include "classes/gf/GfPlayComReturnTitle.h"
#include "classes/gf/GfGameManager.h"
#include "gf/ParamReturnTitle.h"
#include "classes/gf/SCOM_SCRIPT.h"
#include "classes/gf/GfReqSmallCom.h"
#include "classes/gf/GfGameEvent.h"
#include "gf/GfDataEvent.h"
#include "classes/tl/TitleMain.h"
#include "classes/gf/GfFieldGmkTutorial.h"
#include "classes/gf/GfGameParty.h"
#include "classes/gf/DataParamAcc.h"
#include "classes/gf/GfFobjManager.h"
#include "classes/gf/GfReqManager.h"
#include "gf/GfReqCommand.h"
#include "mm/Col4.h"
#include "classes/gf/GfScriptManager.h"
#include "plugin/Bdat.h"
#include "gf/GfMenuObjUtil.h"
#include "classes/gf/GfDataBdat.h"
#include "classes/gf/GfGameManager.h"
#include "classes/gf/GfMenuFade.h"
#include "gf/GfDataUtil.h"
#include "gf/GfPlayFactory.h"
#include "gf/GfDataBlade.h"
#include "classes/gf/GfManager.h"
#include "classes/gf/GfGameScene.h"
#include "gf/GfGameUtil.h"
#include "classes/gf/GfPlayComOpenMenu2.h"
#include "classes/gf/GfPlayComBattleStart.h"
#include "classes/gf/GfMenuObjPopup.h"
#include "classes/gf/GfFieldTbox.h"
#include "classes/gf/GfFieldCollect.h"
#include "classes/gf/SCOM_FIELD_VOICE.h"
#include "classes/gf/GfPlayComFieldSeq.h"
#include "classes/gf/GfPlayComFieldTbox.h"
#include "classes/gf/GfPlayComCollect.h"
#include "classes/gf/GfPlayComMPlusFieldGimmick.h"
#include "classes/gf/unit_710054E1A0.h"
#include "classes/gf/GfPlayComHoodHomuraBattou.h"
#include "classes/gf/GfGameObj.h"
#include "classes/gf/GfPlayComReturnTitle.h"
#include "classes/gf/GfPlayComOpenMenu.h"
#include "classes/gf/GfPlayComMenuDummyTutorial.h"
#include "classes/gf/GfPlayComMenuZone.h"
#include "classes/gf/GfPlayComMenuChapterEnd.h"
#include "classes/gf/GfMenuManager.h"
#include "classes/gf/GfPlayComMenuChapter.h"
#include "gf/FileStaticVec3.h"
#include "classes/gf/IFieldSeq.h"
#include "gf/GfGameUtil.h"
#include "classes/gf/GfMenuObjPopup.h"
#include "classes/gf/GfFieldCollect.h"
#include "classes/gf/SCOM_FIELD_VOICE.h"
#include "classes/gf/GfPlayCom.h"
#include "classes/gf/GfPlayComPause.h"
#include "classes/gf/GfSequentialPlay.h"
#include "classes/gf/GfAllocator.h"
#include "classes/gf/GfPlayComState.h"
#include "classes/gf/GfPlayComWait.h"
#include "classes/gmk/GmkSalvage.h"
#include "classes/gf/GfGameSalvage.h"
#include "classes/gf/GfGameSpeed.h"
#include "classes/gf/GfGameCond.h"
#include "classes/gf/GfPause.h"
#include "ml/ScnRenderDrSysParmAcc.h"
#include "classes/gf/SCOM_FADE.h"
#include "classes/gf/GfInfo.h"
#include "classes/gf/GfObjSetupBlade.h"
#include "gf/GfMenuObjUtil.h"
#include "classes/gf/GfPlayComChainAttack.h"
#include "classes/gf/GfPlayComCallbackEventSequence.h"
#include "classes/gf/GfPlayComMiniGame.h"
#include "classes/gf/GfPlayComExecuteSignal.h"
#include "classes/gf/GfPlayComGimmickTaskComplete.h"
#include "classes/gf/GfPlayComEventPlayerStop.h"
#include "classes/gf/GfEvent.h"
#include "classes/gf/GfMenuManager.h"
#include "classes/gf/GfGameState.h"
#include "classes/gf/GfChainAttack.h"
// hand4: begin #include "fw/UpdateInfo.h"
#include "gf/GfQuestTask.h"
#include "classes/gf/SCOM_FADE.h"
#include "classes/gf/GfMenuCallContext.h"
#include "classes/gf/GfMenuObjNpcTelop.h"
#include "classes/gf/GfQuestEvent.h"
#include "gf/GfQuestInfo.h"
#include "classes/gf/GfFieldGimmick.h"

// hand4: end
#include "fw/UpdateInfo.h"
#include "classes/gf/GfGameScene.h"
#include "classes/gf/GfArtsMovie.h"
#include "classes/gf/GfPlayComSalvage.h"
#include "classes/gf/GfPlayComArtsMovie.h"
#include "classes/gf/GfPlayComEventWeather.h"
#include "classes/gf/GfPlayComIraCampSave.h"
#include "classes/gf/GfPlayComOpenNpcEntry.h"
#include "classes/gf/GfPlayComMenuQuestList.h"
#include "classes/gf/GfPlayComMenuKizunaring.h"
#include "classes/gf/GfPlayComMenuCommon.h"
#include "classes/gf/GfPlayComMenuCommonFromParam.h"
#include "classes/gf/GfPlayComResetBlade.h"
#include "classes/gf/GfPlayComMoverSwitch.h"
#include "classes/gf/GfPlayComMapjumpForArena.h"
#include "classes/gf/GfPlayComMapjumpForLeaveArena.h"
#include "classes/gf/GfPlayComMapjumpForBattleMapFromArena.h"
#include "classes/gf/GfPlayComWaitArenaStateField.h"
#include "classes/gf/GfPlayComStartChallengeBattle.h"
#include "classes/gf/GfGameArena.h"
#include "gf/MsgGameBtlArena.h"
#include "classes/gf/GfPlayComScriptTutorialSeq.h"
#include "classes/gf/GfPlayCom.h"
#include "classes/gf/GfPlayComEventFade.h"
#include "classes/gf/GfPlayComWaitEvent.h"
#include "classes/gf/GfPlayComWaitBattleEnd.h"
#include "classes/gf/GfPlayComEventPlayerStop.h"
#include "classes/gf/GfPlayComResetBladePlayerStop.h"
#include "classes/gf/GfPlayComAfterEventScript.h"
#include "classes/gf/GfPlayComEvent.h"
#include "classes/gf/GfPlayComOpenMenu2.h"
#include "classes/gf/GfPlayComStartTutorial.h"
#include "classes/gf/GfPlayComMenuChapterSave.h"
#include "classes/gf/GfPlayComMenuPrecious.h"
#include "classes/gf/GfPlayComCollect.h"
#include "classes/gf/GfPlayComFieldTbox.h"
#include "classes/gf/GfPlayComFieldSeq.h"
#include "classes/gf/GfPlayComWaitPlayerToStartGmkTuto.h"
#include "classes/gf/GfPlayComGmkTutorialSeq.h"
#include "classes/gf/GfPlayComPlayerDead.h"
#include "classes/gf/GfPlayComTalk.h"
#include "classes/gf/GfPlayComQuestOrderUI.h"
#include "classes/gf/GfPlayComQuestCompleteUI.h"
#include "classes/gf/GfPlayComGimmickTaskComplete.h"
#include "classes/gf/GfPlayComReturnTitle.h"
#include "classes/gf/GfPlayComBattleStart.h"
#include "classes/gf/GfPlayComExecuteSignal.h"
#include "classes/gf/GfPlayComChainAttack.h"
#include "classes/gf/GfPlayComArtsMovie.h"
// hand5: begin #include "classes/gf/GfPlayComMenuObjCommonText.h"
#include "gf/GfObjAcc.h"
#include <algorithm>

// hand5: end
#include "classes/gf/GfPlayComMenuObjCommonText.h"
#include "classes/gf/GfPlayComCallbackEventSequence.h"
#include "classes/gf/GfPlayComGmkCameraSeq.h"
#include "classes/gf/GfPlayComHoodHomuraBattou.h"
#include "classes/gf/GfPlayComMapjump.h"
#include "classes/gf/GfPlayComMenuChapter.h"
#include "classes/gf/GfPlayComMenuChapterEnd.h"
#include "classes/gf/GfPlayComMenuCommon.h"
#include "classes/gf/GfPlayComMenuCommonFromParam.h"
#include "classes/gf/GfPlayComMenuDummyTutorial.h"
#include "classes/gf/GfPlayComMenuZone.h"
#include "classes/gf/GfPlayComMiniGame.h"
#include "classes/gf/GfPlayComOpenMenu.h"
#include "classes/gf/GfPlayComPause.h"
#include "classes/gf/GfPlayComResetBlade.h"
#include "classes/gf/GfPlayComSalvage.h"
#include "classes/gf/GfPlayComState.h"
#include "classes/gf/GfPlayComWait.h"
#include "gf/GfDataNpc.h"

namespace gf {

void GfPlayComPause::start() {
    if (m_pause != 0) {
        GfSequentialPlay::pauseOn(m_pause);
    } else {
        GfSequentialPlay::pauseOff();
    }
}

void GfPlayComPause::end() {}

bool GfPlayComPause::update(const fw::UpdateInfo& info, bool flag) { return true; }

GfPlayComPause* GfPlayComPause::create(unsigned int pause) {
#line 309
    return new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfPlayComPause(pause);
}

void GfPlayComState::start() {
    if (m_state != 0) {
        GfSequentialPlay::execPushState(m_state);
    } else {
        GfSequentialPlay::execPopState();
    }
}

void GfPlayComState::end() {}

bool GfPlayComState::update(const fw::UpdateInfo& info, bool flag) { return true; }

// check: set GfGameState's reserved state only when the reserve holds 3 (the name is not the original's)
GfPlayComState* GfPlayComState::create(GF_STATE state, bool check) {
#line 351
    GfPlayComState* com = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfPlayComState(state, check);
    if (!check || GfGameState::getStateReserve() == GF_STATE(3)) {
        GfGameState::setStateReserve(state);
    }
    return com;
}

void GfPlayComWait::start() {}

void GfPlayComWait::end() {}

bool GfPlayComWait::update(const fw::UpdateInfo& info, bool flag) {
    if (flag) {
        return true;
    }
    m_time -= info.m_frameTime;
    return m_time <= 0.0f;
}

GfPlayComWait* GfPlayComWait::create(float time) {
#line 393
    return new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfPlayComWait(time);
}

void GfPlayComMapjump::start() { m_req = GfReqCommand::reqMapjump(m_info); }

void GfPlayComMapjump::end() {}

bool GfPlayComMapjump::update(const fw::UpdateInfo& info, bool flag) {
    if (flag) {
        return true;
    }
    return !GfReqManager::isValid(m_req);
}

GfPlayComMapjump* GfPlayComMapjump::create(const GfMapjumpInfo& info) {
#line 501
    return new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfPlayComMapjump(info);
}

void GfPlayComWaitBattleEnd::start() {
    if (GfGameScene* scene = mm::mtl::PtrSingleton<GfGameScene>::sys()) {
        scene->setForceStopBattle(true);
        if (m_eventId != 0) {
            unsigned int type = GfDataEvent::getEventType(m_eventId) - 1;
            if (type < 3 && scene->isNeedResetBladeForBattleEndForBattleEnd()) {
                btl::Utility::NotifyNeedPutAwayWeapon();
            }
        }
    }
    m_time = 0.0f;
    s_activate++;
}

void GfPlayComWaitBattleEnd::end() {
    if (GfGameScene* scene = mm::mtl::PtrSingleton<GfGameScene>::sys()) {
        scene->setForceStopBattle(false);
    }
    s_activate--;
}

GfPlayComWaitBattleEnd* GfPlayComWaitBattleEnd::create(unsigned int eventId) {
#line 637
    return new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfPlayComWaitBattleEnd(eventId);
}

GfPlayComEvent::GfPlayComEvent(unsigned int id, unsigned int a, unsigned int b, const char* bgm, const mm::Vec3* pos,
                               float time)
    : GfPlayCom(9, false), m_event(id), pad_1C(a), pad_20(b), m_eventStarted(false), m_battle(false),
      m_pos(0.0f, 0.0f, 0.0f), m_time(0.0f) {
    m_activate++;
    GfObjAcc acc(GfGameManager::getPartyLeaderDriver());
    m_battle = acc.isBattle();
    if (!m_battle) {
        m_battle = GfGameManager::isExistBossEnemy();
    }
    if (m_battle) {
        if (GfGameScene* scene = mm::mtl::PtrSingleton<GfGameScene>::sys()) {
            scene->m_battleEventBgm = true;
        }
    }
    if (bgm != nullptr) {
        m_bgm = bgm;
    }
    if (pos != nullptr) {
        m_pos = *pos;
        m_time = time;
    }
}

GfPlayComEvent::~GfPlayComEvent() { m_activate--; }

void GfPlayComEvent::start() {
    GfEvent::addEventCallback(this);
    GfGameEvent::setAfterEventStartID(0);
    GfGameEvent::play(m_event, pad_1C, pad_20, m_pos, m_time);
}

void GfPlayComEvent::end() { GfEvent::removeEventCallback(this); }

bool GfPlayComEvent::update(const fw::UpdateInfo& info, bool flag) {
    if (flag) {
        return true;
    }
    if (!GfGameEvent::isPlaying()) {
        return true;
    }
    if (GfPlayComPlayerDead* dead = mm::mtl::PtrSingleton<GfPlayComPlayerDead>::sys()) {
        dead->m_eventPlaying = true;
        return false;
    }
    return false;
}

void GfPlayComEvent::gevPlayEvent(GEV gev, unsigned int id) {
    if (gev == GEV(10)) {
        m_eventStarted = true;
    } else if (gev == GEV(14)) {
        if (m_bgm.m_nLen != 0) {
            if (GfFieldBgm* bgm = mm::mtl::PtrSingleton<GfFieldBgm>::sys()) {
                bgm->playFieldBgmForce(m_bgm.m_str);
            }
            m_bgm.clear();
        }
    }
}

GfPlayComEvent* GfPlayComEvent::create(unsigned int id, unsigned int a, unsigned int b, const char* bgm,
                                       const mm::Vec3* pos, float time) {
#line 904
    return new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfPlayComEvent(id, a, b, bgm, pos, time);
}

void GfPlayComCallbackEventSequence::start() { GfEvent::callEventPlay(GEV(m_begin ? 12 : 13), m_id); }

void GfPlayComCallbackEventSequence::end() {}

bool GfPlayComCallbackEventSequence::update(const fw::UpdateInfo& info, bool flag) { return true; }

GfPlayComCallbackEventSequence* GfPlayComCallbackEventSequence::create(int id, bool begin) {
#line 942
    return new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfPlayComCallbackEventSequence(id, begin);
}

GfPlayComIraCampSave::GfPlayComIraCampSave(bool skip) : GfPlayCom(11, false), m_req(-1) {
    m_skip = skip && s_refCount <= 0;  // only when no other one is active
    s_refCount++;
}

GfPlayComIraCampSave::~GfPlayComIraCampSave() { s_refCount--; }

void GfPlayComIraCampSave::start() {
    if (s_refCount == 1 && !m_skip) {
        GfGameScene* scene = GfGameScene::get();
        if (scene != nullptr && scene->m_iraCampSave) {
            scene->m_iraCampSave = false;
            m_req = GfReqCommand::reqAutoSave(static_cast<SAVESLOT>(22));
        }
    }
}

void GfPlayComIraCampSave::end() {}

bool GfPlayComIraCampSave::update(const fw::UpdateInfo& info, bool flag) {
    if (GfReqManager::isValid(m_req)) {
        return false;
    }
    m_req = -1;
    return true;
}

GfPlayComIraCampSave* GfPlayComIraCampSave::createForEvent() {
#line 1006
    return new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfPlayComIraCampSave(false);
}

GfPlayComIraCampSave* GfPlayComIraCampSave::createForTutorial() {
#line 1012
    return new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfPlayComIraCampSave(true);
}

// hand: begin GfPlayComOpenMenu::~GfPlayComOpenMenu
// hand4: begin GfPlayComWaitEvent::~GfPlayComWaitEvent
void GfPlayComEventFade::start() {
    s_activate++;
    m_wait = GfGameEvent::getFadeInWaitSec();
    m_fadeTime = GfGameEvent::getFadeInSec();
    m_timeout = 10.0f;
    m_mapId = GfGameManager::getMapID();
}

void GfPlayComEventFade::end() {
    if (m_state >= 1) {
        if (GfGameScene* scene = mm::mtl::PtrSingleton<GfGameScene>::sys()) {
            scene->setPlayerTalkForce(false);
        }
        mm::mtl::PtrSingleton<GfFieldGimmick>::sys()->m_eventFade.m_active = false;
    }
    s_activate--;
}

bool GfPlayComEventFade::update(const fw::UpdateInfo& info, bool flag) {
    if (GfManager::isExecModeThater()) {
        GfGameEvent::destroyPlayingBgm();
        return true;
    }
    switch (m_state) {
    case 0:
        if (GfSequentialPlay::hasCommand(PCOMTYPE(36), this)) {
            return true;
        }
        if (!GfSequentialPlay::hasCommand(PCOMTYPE(16), this)) {
            if (GfSequentialPlay::hasCommand(PCOMTYPE(9), this)) {
                return true;
            }
            if (!GfPause::isPause(1)) {
                if (GfGameManager::isFadeClear()) {
                    return true;
                }
                if (GfGameManager::isEvent(false) && GfGameEvent::isStop()) {
                    return true;
                }
                if (GfGameEvent::getPlayEventId() != 41582) {
                    GfMenuFade::setFade(1, 0, mm::Col4::black);
                }
                m_state = 1;
                if (GfGameScene* scene = mm::mtl::PtrSingleton<GfGameScene>::sys()) {
                    scene->setPlayerTalkForce(true);
                }
                GfFieldGimmick* gimmick = mm::mtl::PtrSingleton<GfFieldGimmick>::sys();
                gimmick->m_eventFade.m_active = true;
                gimmick->m_eventFade.m_viewReady = false;
                gimmick->m_eventFade.m_gmkUpdated = false;
                gimmick->m_eventFade.m_time = 0.0f;
                return false;
            }
        }
        break;
    case 1:
        if (!mm::mtl::PtrSingleton<GfFieldGimmick>::sys()->m_eventFade.m_viewReady) {
            return false;
        }
        m_wait = GfGameEvent::getFadeInWaitSec();
        m_fadeTime = GfGameEvent::getFadeInSec();
        m_state = 2;
        return false;
    case 2:
        m_wait -= info.m_deltaTime;
        if (m_wait > 0.0f) {
            return false;
        }
        break;
    }
    if (GfGameManager::isFadeClear()) {
        return true;
    }
    if (!GfGameParty::isReadyObj()) {
        m_timeout -= info.m_deltaTime;
        if (m_timeout > 0.0f) {
            return false;
        }
    }
    m_time += info.m_deltaTime;
    if (m_time < 5.0f) {
        // Switch 2 sets DrMan's word at 0x1DC0 to 4 first and asks fw::RenderParam
        fw::RenderParam::fn_710018FA70(4);
        if (fw::RenderParam::isSeamMapRead()) {
            return false;
        }
    }
    unsigned int frames = m_fadeTime / GfInfo::fn_7100397F70();
    SCOM_FADE::create(0, frames, mm::Col4::zero);
    SCOM_FADE::create(1, frames, mm::Col4::zero);
    SCOM_FADE::create(2, frames, mm::Col4::zero);
    return true;
}

GfPlayComEventFade* GfPlayComEventFade::create() {
#line 254
    return new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfPlayComEventFade();
}

void GfPlayComEventWeather::start() {
    if (GfFieldWeather::get() == nullptr) {
        return;
    }
    if (m_weather != 0x15) {
        GfFieldWeather::setWeatherForEvent(m_weather, nullptr);
    }
    if (m_frmEnd) {
        ml::ScnRenderDrSysParmAcc acc(fw::Framework::sys()->m_env.m_scn->m_renderDrSys, 0);
        acc.weatherFrmEnd();
    }
}

GfPlayComEventWeather* GfPlayComEventWeather::create(WEATYPE weather, bool frmEnd) {
#line 276
    return new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfPlayComEventWeather(weather, frmEnd);
}

// hand4: end
GfPlayComWaitEvent::GfPlayComWaitEvent() : GfPlayCom(4, false) {
    s_activate++;
}

GfPlayComWaitEvent::~GfPlayComWaitEvent() { s_activate--; }

void GfPlayComWaitEvent::start() { m_req = GfReqCommand::reqWaitEvent(m_time, m_handle); }

void GfPlayComWaitEvent::end() {
    GfFobjManager* manager = mm::mtl::PtrSingleton<GfFobjManager>::sys();
    manager->m_waitEventValue = 0;
    manager->m_waitEvent = false;
}

bool GfPlayComWaitEvent::update(const fw::UpdateInfo& info, bool flag) {
    for (unsigned int i = 0; i < 3; i++) {
        DataParamAcc acc(GfGameParty::getHandleDriver(i, static_cast<PTPOS>(0)));
        if (acc.isValid() && acc.getHp() == 0) {
            GfGameUtil::setHp(acc.m_handle, 1);
        }
    }
    return !GfReqManager::isValid(m_req);
}

GfPlayComWaitEvent* GfPlayComWaitEvent::create(float time, GF_OBJ_HANDLE* handle) {
    GfPlayComWaitEvent* com = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfPlayComWaitEvent();
    com->m_time = time;
    com->m_handle = handle;
    com->m_req = -1;
    return com;
}

GfPlayComAfterEventScript::GfPlayComAfterEventScript(unsigned int id)
    : GfPlayCom(8, false), pad_10(0), m_id(id), m_script(reinterpret_cast<GF_SCOM_HANDLE*>(-1)) {
    s_activate++;
}

GfPlayComAfterEventScript::~GfPlayComAfterEventScript() { s_activate--; }

void GfPlayComAfterEventScript::start() {
    int startId = GfDataEvent::getEventAfterScriptStartID(m_id);
    const char* name = GfDataEvent::getEventAfterScriptName(m_id);
    if (name != nullptr && name[0] != '\0') {
        GfGameEvent::setAfterEventStartID(startId);
        m_script = SCOM_SCRIPT::create(3, name, true);
        if (GfGameScene* scene = mm::mtl::PtrSingleton<GfGameScene>::sys()) {
            scene->eventAfterScriptEvent(name);
        }
    }
}

void GfPlayComAfterEventScript::end() { GfGameEvent::setAfterEventStartID(0); }

bool GfPlayComAfterEventScript::update(const fw::UpdateInfo& info, bool flag) {
    if (flag) {
        SCOM_SCRIPT::create(3, nullptr, false);
        return true;
    }
    return !mm::mtl::PtrSingleton<GfReqSmallCom>::sys()->isValid(m_script);
}

GfPlayComAfterEventScript* GfPlayComAfterEventScript::create(unsigned int id) {
    if (GfGameManager::isAdvertize()) {
        GfMenuFade::setFade(1, 0, mm::Col4::black);
    }
#line 788
    return new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfPlayComAfterEventScript(id);
}

void GfPlayComEventPlayerStop::start() {
    if (!m_stop) {
        if (--s_stopRequests > 0) {
            return;
        }
        if (GfGameScene* scene = mm::mtl::PtrSingleton<GfGameScene>::sys()) {
            scene->setEventPlayerStop(false);
        }
    }
}

GfPlayComEventPlayerStop::GfPlayComEventPlayerStop(bool stop) : GfPlayCom(6, true), m_stop(stop) {
    if (stop) {
        if (GfGameScene* scene = mm::mtl::PtrSingleton<GfGameScene>::sys()) {
            scene->setEventPlayerStop(true);
        }
        s_stopRequests++;
    }
}

GfPlayComEventPlayerStop* GfPlayComEventPlayerStop::create(bool stop) {
#line 676
    return new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfPlayComEventPlayerStop(stop);
}

void GfPlayComResetBladePlayerStop::start() {
    if (!m_stop) {
        if (GfGameScene* scene = mm::mtl::PtrSingleton<GfGameScene>::sys()) {
            scene->setResetBladePlayerStop(false);
        }
    }
}

GfPlayComResetBladePlayerStop::GfPlayComResetBladePlayerStop(bool stop) : GfPlayCom(6, true), m_stop(stop) {
    if (stop) {
        if (GfGameScene* scene = mm::mtl::PtrSingleton<GfGameScene>::sys()) {
            scene->setResetBladePlayerStop(true);
        }
    }
}

GfPlayComResetBladePlayerStop* GfPlayComResetBladePlayerStop::create(bool stop) {
#line 706
    return new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfPlayComResetBladePlayerStop(stop);
}

// hand: end
GfPlayComOpenMenu::~GfPlayComOpenMenu() { s_active--; }

void GfPlayComOpenMenu::start() {
    GfMenuManager::openMenu(m_menu);
}

void GfPlayComOpenMenu::end() {}

bool GfPlayComOpenMenu::update(const fw::UpdateInfo& info, bool flag) {
    bool open = GfMenuManager::isOpenFullScreen();
    if (open && flag) {
        GfMenuManager::closeFullScreen(true, true);
    }
    return !open;
}

GfPlayComOpenMenu::GfPlayComOpenMenu() : GfPlayCom(11, false) { s_active++; }

GfPlayComOpenMenu* GfPlayComOpenMenu::create(unsigned int menu) {
#line 1064
    GfPlayComOpenMenu* com = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfPlayComOpenMenu();
    com->m_menu = menu;
    return com;
}

void GfPlayComMiniGame::start() { GfMenuManager::openFullScreen(4, true, true); }

void GfPlayComMiniGame::end() {}

bool GfPlayComMiniGame::update(const fw::UpdateInfo& info, bool flag) {
    bool open = GfMenuManager::isOpenFullScreen();
    if (open && flag) {
        GfMenuManager::closeFullScreen(true, true);
    }
    return !open;
}

GfPlayComMiniGame* GfPlayComMiniGame::create() {
#line 1321
    return new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfPlayComMiniGame();
}

// hand: begin GfPlayComMenuChapter::~GfPlayComMenuChapter
void GfPlayComStartTutorial::start() {
    unsigned char* fp = GfDataBdat::getFP(BDAT_MNU_Tutorial);
    if (GfMenuObjUtil::isValidExpansion(3)) {
        if (unsigned char* fpLayer = GfDataBdat::getFP(BDAT_MNU_Tutorial_Ira)) {
            Bdat::getIdTop(fpLayer);
            fp = fpLayer;
        }
    }
    if (fp != nullptr && m_id >= Bdat::getIdTop(fp) && m_id - Bdat::getIdTop(fp) < Bdat::getIdCount(fp)) {
        GfScriptManager::loadScript(4, reinterpret_cast<const char*>(Bdat::getVal(fp, "script_file", m_id)));
        GfScriptManager::startScript(4);
        s_activateCount++;
    }
}

void GfPlayComStartTutorial::end() { s_activateCount--; }

bool GfPlayComStartTutorial::update(const fw::UpdateInfo& info, bool flag) { return GfScriptManager::isScriptFinish(4); }

GfPlayComStartTutorial* GfPlayComStartTutorial::create(unsigned int id) {
#line 1229
    return new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfPlayComStartTutorial(id);
}

void GfPlayComOpenNpcEntry::start() {
    GfMenuObjNpcTelop::OpenParam param;
    for (unsigned int i = 0; i < m_entries.size(); i++) {
        GfMenuObjNpcTelop::OpenParam::Entry entry;
        entry.m_id = m_entries[i];
        entry.m_bdat = nullptr;
        entry.m_name = 0;
        param.m_entries.push_back(entry);
        if (param.m_entries.size() == param.m_entries.capacity()) {
            break;
        }
    }
    param.m_flag = 2;
    GfMenuObjNpcTelop::open(m_context, param);
}

void GfPlayComOpenNpcEntry::end() {
    if (m_context != nullptr) {
        m_context->release();
        m_context = nullptr;
    }
}

bool GfPlayComOpenNpcEntry::update(const fw::UpdateInfo& info, bool flag) { return m_context->isTerm(); }

GfPlayComOpenNpcEntry* GfPlayComOpenNpcEntry::create(const mm::mtl::FixedVector<unsigned short, 256>& entries) {
#line 1277
    GfPlayComOpenNpcEntry* com = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfPlayComOpenNpcEntry();
    com->m_entries = entries;
    com->m_context = GfMenuCallContext::create();
    return com;
}

void GfPlayComMenuChapterSave::start() {
    GfDataUtil::setChapterSave(m_id, GfDataUtil::getScenarioFlag());
    m_open = false;
}

void GfPlayComMenuChapterSave::end() {
    GfPlayFactory::createOneEvent(m_id);
    s_bExist = false;
}

bool GfPlayComMenuChapterSave::update(const fw::UpdateInfo& info, bool flag) {
    if (!m_open) {
        GfMenuManager::openSave();
        m_open = true;
        return false;
    }
    return !GfMenuManager::isOpenFullScreen();
}

bool GfPlayComMenuChapterSave::isDisp() { return s_bExist; }

GfPlayComMenuChapterSave* GfPlayComMenuChapterSave::create(unsigned int id) {
#line 1405
    return new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfPlayComMenuChapterSave(id);
}

// hand: end
GfPlayComMenuChapter::~GfPlayComMenuChapter() { s_activate--; }

void GfPlayComMenuChapter::start() {
    GfMenuManager::openChapterTelop(m_id);
}

void GfPlayComMenuChapter::end() {}

bool GfPlayComMenuChapter::update(const fw::UpdateInfo& info, bool flag) {
    return !GfMenuManager::isOpenChapterTelop();
}

GfPlayComMenuChapter::GfPlayComMenuChapter(unsigned int id) : GfPlayCom(14, false), m_id(id) {
    s_activate++;
}

GfPlayComMenuChapter* GfPlayComMenuChapter::create(unsigned int id) {
#line 1454
    return new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfPlayComMenuChapter(id);
}

GfPlayComMenuChapterEnd::~GfPlayComMenuChapterEnd() { s_activate--; }

void GfPlayComMenuChapterEnd::start() {
    GfMenuManager::openChapterEndTelop(m_id);
}

void GfPlayComMenuChapterEnd::end() {}

bool GfPlayComMenuChapterEnd::update(const fw::UpdateInfo& info, bool flag) {
    return !GfMenuManager::isOpenChapterTelop();
}

GfPlayComMenuChapterEnd::GfPlayComMenuChapterEnd(unsigned int id) : GfPlayCom(15, false), m_id(id) {
    s_activate++;
}

GfPlayComMenuChapterEnd* GfPlayComMenuChapterEnd::create(unsigned int id) {
#line 1502
    return new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfPlayComMenuChapterEnd(id);
}

GfPlayComMenuZone::~GfPlayComMenuZone() { s_activate--; }

void GfPlayComMenuZone::start() {
    GfMenuManager::openZoneTelop(m_id);
    m_time = 10.0f;
}

void GfPlayComMenuZone::end() {}

bool GfPlayComMenuZone::update(const fw::UpdateInfo& info, bool flag) {
    m_time -= info.m_deltaTime;
    if (m_time <= 0.0f) {
        return true;
    }
    return !GfMenuManager::isOpenZoneTelop();
}

GfPlayComMenuZone::GfPlayComMenuZone(unsigned int id) : GfPlayCom(16, false), m_id(id) {
    s_activate++;
}

GfPlayComMenuZone* GfPlayComMenuZone::create(unsigned int id) {
#line 1558
    return new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfPlayComMenuZone(id);
}

GfPlayComMenuDummyTutorial::~GfPlayComMenuDummyTutorial() { s_activate--; }

void GfPlayComMenuDummyTutorial::start() {
    GfMenuManager::openDummyTutorial(m_id);
}

void GfPlayComMenuDummyTutorial::end() {}

bool GfPlayComMenuDummyTutorial::update(const fw::UpdateInfo& info, bool flag) {
    return !GfMenuManager::isOpenDummyTutorial();
}

GfPlayComMenuDummyTutorial::GfPlayComMenuDummyTutorial(unsigned int id) : GfPlayCom(17, false), m_id(id) {
    s_activate++;
}

GfPlayComMenuDummyTutorial* GfPlayComMenuDummyTutorial::create(unsigned int id) {
#line 1602
    return new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfPlayComMenuDummyTutorial(id);
}

// hand: begin void GfPlayComMenuCommon::end
GfPlayComMenuPrecious::~GfPlayComMenuPrecious() { s_activate--; }

void GfPlayComMenuPrecious::start() {
    if (!GfManager::isExecModeThater()) {
        GfMenuManager::openPreciousWindow(m_id);
    }
    s_disp++;
}

void GfPlayComMenuPrecious::end() { s_disp--; }

bool GfPlayComMenuPrecious::update(const fw::UpdateInfo& info, bool flag) { return !GfMenuManager::isOpenPreciousWindow(); }

GfPlayComMenuPrecious::GfPlayComMenuPrecious(unsigned int id) : GfPlayCom(22, false), m_id(id) {
    s_activate++;
}

GfPlayComMenuPrecious* GfPlayComMenuPrecious::create(unsigned int id) {
#line 1739
    return new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfPlayComMenuPrecious(id);
}

// hand: end
// hand4: begin void GfPlayComMenuCommon::end
void GfPlayComMenuCommon::start() {
    if (!GfGameManager::isAdvertize()) {
        SCOM_FADE::create(1, 15, mm::Col4::zero);
    }
    GfMenuManager::openCommonWindow(m_id);
}

// hand4: end
void GfPlayComMenuCommon::end() {}

// hand4: begin void GfPlayComMenuCommonFromParam::end
bool GfPlayComMenuCommon::update(const fw::UpdateInfo& info, bool flag) {
    if (!flag && GfMenuManager::isOpenCommonWindow()) {
        if (!GfGameManager::isLeaveGameForDebug()) {
            return false;
        }
        GfMenuManager::closeCommonWindow();
    }
    return true;
}

GfPlayComMenuCommon::~GfPlayComMenuCommon() {
    for (mm::mtl::FixedQueue<unsigned int, 32>::iterator it = s_list.begin(); it != s_list.end(); ++it) {
        if ((*it & 0xFFFFFF) == m_handle) {
            *it = ((GfMenuManager::getCommonWindowResult() + 1) << 24) | m_handle;
            break;
        }
    }
}

bool GfPlayComMenuCommon::isDisp(unsigned int id) {
    for (mm::mtl::FixedQueue<unsigned int, 32>::iterator it = s_list.begin(); it != s_list.end(); ++it) {
        if ((*it & 0xFFFFFF) == id && (*it >> 24) == 0) {
            return true;
        }
    }
    return false;
}

int GfPlayComMenuCommon::getResult(unsigned int id) {
    for (mm::mtl::FixedQueue<unsigned int, 32>::iterator it = s_list.begin(); it != s_list.end(); ++it) {
        if ((*it & 0xFFFFFF) == id) {
            return *it >> 24;
        }
    }
    return 0;
}

GfPlayComMenuCommon::GfPlayComMenuCommon(unsigned int id, unsigned int handle)
    : GfPlayCom(23, false), m_id(id), m_handle(handle & 0xFFFFFF) {
    if (s_list.size() >= 32) {
        s_list.pop_front();
    }
    s_list.push_back(m_handle);
}

GfPlayComMenuCommon* GfPlayComMenuCommon::create(unsigned int id) {
    unsigned int handle = s_gblHandle++;
#line 1837
    return new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfPlayComMenuCommon(id, handle);
}

void GfPlayComMenuCommonFromParam::start() {
    if (!GfGameManager::isAdvertize()) {
        SCOM_FADE::create(1, 15, mm::Col4::zero);
    }
    GfMenuManager::openCommonWindow(m_param);
}

// hand4: end
void GfPlayComMenuCommonFromParam::end() {}

void GfPlayComSalvage::start() {}

// hand4: begin void GfPlayComSalvage::end
bool GfPlayComMenuCommonFromParam::update(const fw::UpdateInfo& info, bool flag) {
    if (!flag && GfMenuManager::isOpenCommonWindow()) {
        if (!GfGameManager::isLeaveGameForDebug()) {
            return false;
        }
        GfMenuManager::closeCommonWindow();
    }
    return true;
}

GfPlayComMenuCommonFromParam::~GfPlayComMenuCommonFromParam() {
    for (mm::mtl::FixedQueue<unsigned int, 32>::iterator it = s_list.begin(); it != s_list.end(); ++it) {
        if ((*it & 0xFFFFFF) == m_handle) {
            *it = ((GfMenuManager::getCommonWindowResult() + 1) << 24) | m_handle;
            break;
        }
    }
}

GfPlayComMenuCommonFromParam::GfPlayComMenuCommonFromParam(const MenuCommonWindowParam& param, unsigned int handle)
    : GfPlayCom(24, false), m_param(param), m_handle(handle & 0xFFFFFF) {
    if (s_list.size() >= 32) {
        s_list.pop_front();
    }
    s_list.push_back(m_handle);
}

GfPlayComMenuCommonFromParam* GfPlayComMenuCommonFromParam::create(const MenuCommonWindowParam& param) {
    unsigned int handle = s_gblHandle++;
#line 1935
    return new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfPlayComMenuCommonFromParam(param, handle);
}

// hand4: end
void GfPlayComSalvage::end() {
    if (GfGameScene* scene = mm::mtl::PtrSingleton<GfGameScene>::sys()) {
        scene->destroyPlayerPause(m_pause);
    }
}

bool GfPlayComSalvage::update(const fw::UpdateInfo& info, bool flag) {
    switch (m_step) {
    case 0:
        if (--m_wait > 0) {
            return false;
        }
        if (GfSequentialPlay::isSequenceSpecialAction() || GfPause::isPause(64)) {
            return true;
        }
        if (gmk::GmkSalvage* salvage = static_cast<gmk::GmkSalvage*>(gmk::getBindedGmkInst(m_handle))) {
            unsigned short cond = salvage->getBdatInfo()->m_condition;
            if (cond != 0 && GfGameCond::hasEnvCondition(cond)) {
                m_wait = 45;
                m_step = 1;
                return false;
            }
            m_step = 2;
            GfGameSalvage::startSalvage(m_handle);
            return false;
        }
        return true;
    case 1:
        if (--m_wait > 0) {
            return false;
        }
        if (!GfObjUtil::isValid(m_handle)) {
            return true;
        }
        m_step = 2;
        GfGameSalvage::startSalvage(m_handle);
        return false;
    case 2:
        if (flag) {
            GfGameSalvage::cancelSalvage();
        } else if (!GfGameSalvage::isStateWait()) {
            return false;
        }
        GfGameSpeed::setSalvageSpeed(1.0f);
        return true;
    }
    return false;
}

GfPlayComSalvage::GfPlayComSalvage(GF_OBJ_HANDLE* handle) : GfPlayCom(25, false), m_handle(handle), m_wait(3), m_step(0) {
    if (GfGameScene* scene = mm::mtl::PtrSingleton<GfGameScene>::sys()) {
        m_pause = scene->createPlayerPause();
    }
}

GfPlayComSalvage* GfPlayComSalvage::create(GF_OBJ_HANDLE* handle) {
    return new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfPlayComSalvage(handle);
}

// hand5: begin void GfPlayComGmkCameraSeq::start() {}
GfPlayComGmkCameraSeq::~GfPlayComGmkCameraSeq() {
    s_activate--;
}

// hand5: end
// hand5: begin void GfPlayComGmkCameraSeq::start() {}
GfPlayComGmkTutorialSeq::GfPlayComGmkTutorialSeq(const char* name, unsigned int id) : GfPlayCom(30, false) {
    m_name = name;
    m_id = id;
    if (GfGameScene* scene = mm::mtl::PtrSingleton<GfGameScene>::sys()) {
        m_pause = scene->createPlayerPause();
    }
    s_activate++;
}

GfPlayComGmkTutorialSeq::~GfPlayComGmkTutorialSeq() {
    s_activate--;
}

void GfPlayComGmkTutorialSeq::start() {
    GfFieldGmkTutorial* tutorial = mm::mtl::PtrSingleton<GfFieldGmkTutorial>::sys();
    if (!tutorial->m_waitMover) {
        tutorial->create(m_name.m_str, m_id);
    }
}

void GfPlayComGmkTutorialSeq::end() {
    mm::mtl::PtrSingleton<GfFieldGmkTutorial>::sys()->dispose();
    if (GfGameScene* scene = mm::mtl::PtrSingleton<GfGameScene>::sys()) {
        scene->destroyPlayerPause(m_pause);
    }
}

GfPlayComGmkTutorialSeq* GfPlayComGmkTutorialSeq::create(const char* name, unsigned int id) {
#line 2458
    return new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfPlayComGmkTutorialSeq(name, id);
}

bool GfPlayComPlayerDead::isDead() {
    if (GfPlayComPlayerDead* dead = mm::mtl::PtrSingleton<GfPlayComPlayerDead>::sys()) {
        return dead->m_dead;
    }
    return false;
}

inline void GfPlayComPlayerDead::setDeadType(GfPlayerDead dead) {
    m_deadType = dead;
#line 2562
    m_camera = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfDeadCamera(m_deadType);
    MsgObjectNotifyDead msg;
    msg.m_deadType = m_deadType;
    SCOM_CHAR_DEAD::create(GfGameManager::getControlMover(), msg);
}

bool GfPlayComPlayerDead::replaceDeadType(GfPlayerDead dead) {
    if (dead == GfPlayerDead(4)) {
        GfPlayComPlayerDead* com = mm::mtl::PtrSingleton<GfPlayComPlayerDead>::sys();
        // set only when the command exists: Switch 2 ands the null test into the result
        bool replaced;
        if (com) {
            if (com->m_deadType == GfPlayerDead(4) || com->m_mapjumpReq) {
                replaced = false;
            } else {
                com->setDeadType(GfPlayerDead(4));
                replaced = true;
            }
        }
        return com && replaced;
    }
    return false;
}

void GfPlayComPlayerDead::start() {
    GfEvent::addEventCallback(this);
    GfPlayerDead dead = m_deadType;
    m_waitTime = 3.0f;
    if (dead == GfPlayerDead(4)) {
        setDeadType(GfPlayerDead(4));
        SCOM_FIELD_VOICE::createFallDead(ParamObj(GfGameManager::getControlMover()));
    }
}

void GfPlayComPlayerDead::end() {
    if (GfGameScene* scene = mm::mtl::PtrSingleton<GfGameScene>::sys()) {
        scene->setDeadType(GfPlayerDead(0));
    }
    if (m_camera) {
        delete m_camera;
        m_camera = nullptr;
    }
    GfGameParty::setPartyGauge(0);
    GfEvent::removeEventCallback(this);
}


void GfPlayComPlayerDead::gevMapjump(gf::GEV gev, gf::MapjumpCallbackInfo const&) {
    if (gev == GEV(4)) {
        m_dead = false;
    } else if (gev == GEV(6)) {
        m_mapjumpDone = true;
    }
}

GfPlayComPlayerDead* GfPlayComPlayerDead::create(GfPlayerDead dead) {
#line 2705
    GfPlayComPlayerDead* com = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfPlayComPlayerDead(dead);
    if (GfGameScene* scene = mm::mtl::PtrSingleton<GfGameScene>::sys()) {
        scene->setDeadType(dead);
    }
    return com;
}

unsigned int GfPlayComTalk::s_questTargetNpc;
unsigned int GfPlayComTalk::s_questTargetCondID;

unsigned int GfPlayComTalk::getQuestTargetNpc(unsigned int condId) {
    return s_questTargetCondID == condId ? s_questTargetNpc : 0;
}

void GfPlayComTalk::start() {
    m_quest = GfQuestManager::getProgressCurrentQuest(QTYPE(0));
    m_lastOrder = GfQuestManager::getLastOrder();
    GfGameTalk::play(m_setup);
    if (GFOBJ_INFO* info = GfObjManager::getObjInfo(m_setup.m_handle)) {
        if (GfObjSetup* setup = info->m_setup) {
            if (setup->m_type == info->m_obj->m_type && info->m_obj->m_type == 6 &&
                setup->getRTTI()->isKindOf(&GfObjSetupNpc::m_rtti)) {
                m_npc = static_cast<GfObjSetupNpc*>(setup)->m_bdatId;
                if (m_npc) {
                    GfAchievStats::checkTalk(m_npc, m_setup.m_handle);
                    unsigned int condId;
                    if (GfQuestUtil::getTalkNpcInfo(condId, m_npc, m_quest)) {
                        s_questTargetNpc = m_npc;
                        s_questTargetCondID = condId;
                    }
                    if (!GfManager::isExecModeThater() && GfGameManager::isGameTypeIra()) {
                        bool met = GfDataNpc::isHitonowaMeetsFlag(m_npc);
                        GfDataNpc::setHitonowaMeetsFlag(m_npc, true);
                        if (met != GfDataNpc::isHitonowaMeetsFlag(m_npc)) {
                            m_newMeet = true;
                        }
                    }
                }
            }
        }
    }
}

void GfPlayComTalk::end() {
    if (GfGameScene* scene = mm::mtl::PtrSingleton<GfGameScene>::sys()) {
        scene->destroyPlayerPause(m_pause);
    }
    if (!GfGameEvent::isCancelFlag()) {
        QuestID quest = m_lastOrder == GfQuestManager::getLastOrder() ? QuestID() : GfQuestManager::getLastOrder();
        GfQuestUtil::finishTalkNpc(m_map, m_npc, quest);
    }
    if (!GfManager::isExecModeThater() && GfGameManager::isGameTypeIra() && m_newMeet == true) {
        GfMenuManager::requestNpcEntry(m_npc);
    }
    s_questTargetNpc = 0;
    s_questTargetCondID = 0;
}

bool GfPlayComTalk::update(const fw::UpdateInfo& info, bool flag) {
    if (flag) {
        GfGameTalk::end();
        return true;
    }
    return !GfGameTalk::isPlaying();
}

GfPlayComTalk::GfPlayComTalk(const GfSetupPfTalk& talk)
    : GfPlayCom(0x21, false), m_setup(talk), m_npc(talk.m_npc), m_quest(), m_lastOrder(), m_newMeet(false) {
    if (GfGameScene* scene = mm::mtl::PtrSingleton<GfGameScene>::sys()) {
        m_pause = scene->createPlayerPause();
    }
    m_map = GfGameManager::getMapID();
    s_questTargetNpc = 0;
    s_questTargetCondID = 0;
}

GfPlayComTalk* GfPlayComTalk::create(const GfSetupPfTalk& talk) {
#line 2844
    return new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfPlayComTalk(talk);
}

// hand5: end
void GfPlayComGmkCameraSeq::start() {}

// hand5: begin void GfPlayComResetBlade::end() {}
void GfPlayComResetBlade::start() {
    m_wait = 3;
}

bool GfPlayComResetBlade::update(const fw::UpdateInfo& info, bool flag) {
    switch (m_state) {
    case 0: {
        if (GfGameManager::isBattle()) {
            return true;
        }
        if (m_blade <= 2) {
            GfObjAcc acc(GfGameParty::getHandleDriver(m_blade, static_cast<PTPOS>(0)));
            if (acc.isBattle()) {
                return true;
            }
        }
        if (--m_wait > 0) {
            return false;
        }
        if (GfSequentialPlay::isSequenceSpecialAction()) {
            return true;
        }
        if (GfGameManager::isGameTypeIra()) {
            if (m_blade <= 2) {
                if (m_mode == 0) {
                    GfGameParty::switchFormationForIra(m_blade);
                } else if (m_mode == 1) {
                    GfGameParty::switchFormationForIraFR(m_blade);
                } else if (m_mode == 2) {
                    GfGameParty::switchFormationForIraBR(m_blade);
                }
                return true;
            }
            m_req = GfReqCommand::reqPartySwitchForIra();
        } else {
            m_req = GfReqCommand::reqChangeBladeWithSetId(m_blade, m_mode, true);
        }
        m_state = 1;
        return false;
    }
    case 1:
        if (GfReqManager::isValid(m_req)) {
            return false;
        }
        m_req = -1;
        return true;
    }
    return true;
}

GfPlayComResetBlade::GfPlayComResetBlade(unsigned int blade, int mode)
    : GfPlayCom(42, true), m_req(-1), m_blade(blade), m_mode(mode), m_wait(0), m_state(0) {
    if (blade <= 2) {
        s_execFlag.push_back(blade);
    }
}

GfPlayComResetBlade* GfPlayComResetBlade::create(unsigned int blade, int mode) {
#line 3349
    return new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfPlayComResetBlade(blade, mode);
}

GfPlayComResetBlade::~GfPlayComResetBlade() {
    signed char* it = std::find(s_execFlag.begin(), s_execFlag.end(), static_cast<signed char>(m_blade));
    if (it != s_execFlag.end()) {
        s_execFlag.erase(it);
    }
}

GfPlayComResetBlade* GfPlayComResetBlade::createPartySwitch() {
#line 3355
    return new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfPlayComResetBlade(3, -1);
}

bool GfPlayComResetBlade::isPlaying(unsigned int slot) {
    return std::find(s_execFlag.begin(), s_execFlag.end(), static_cast<signed char>(slot)) != s_execFlag.end();
}

void GfPlayComMenuObjCommonText::start() {
    m_context = GfMenuCallContext::create();
    GfMenuObjCommonText::openKizunaDialog(m_context, m_param);
}

void GfPlayComMenuObjCommonText::end() {
    if (m_context != nullptr) {
        GfMenuObjCommonText::close();
        if (m_context != nullptr) {
            m_context->release();
            m_context = nullptr;
        }
    }
}

bool GfPlayComMenuObjCommonText::update(const fw::UpdateInfo& info, bool flag) {
    if (flag) {
        return true;
    }
    return m_context->isTerm();
}


GfPlayComMenuObjCommonText::~GfPlayComMenuObjCommonText() {
    s_activate--;
}

GfPlayComMenuObjCommonText::GfPlayComMenuObjCommonText(GfMenuObjCommonText::OpenKizunaParam& param)
    : GfPlayCom(23, false), m_context(nullptr) {
    m_param = param;
    s_activate++;
}

GfPlayComMenuObjCommonText* GfPlayComMenuObjCommonText::create(GfMenuObjCommonText::OpenKizunaParam& param) {
#line 3577
    return new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfPlayComMenuObjCommonText(param);
}

void GfPlayComMapjumpForLeaveArena::start() {
    m_started = true;
    if (GfGameArena* arena = mm::mtl::PtrSingleton<GfGameArena>::sys()) {
        MsgGameBtlArena msg(9);
        static_cast<fw::MessageObject*>(arena)->recieveMessage(arena, msg);
    }
}

void GfPlayComMapjumpForLeaveArena::end() {
    if (GfGameArena* arena = mm::mtl::PtrSingleton<GfGameArena>::sys()) {
        MsgGameBtlArena msg(10);
        static_cast<fw::MessageObject*>(arena)->recieveMessage(arena, msg);
    }
}

bool GfPlayComMapjumpForLeaveArena::update(const fw::UpdateInfo& info, bool flag) {
    if (flag) {
        return true;
    }
    GfGameArena* arena = mm::mtl::PtrSingleton<GfGameArena>::sys();
    if (arena && !arena->isStateDestroy()) {
        return false;
    }
    if (m_req == -1) {
        m_req = GfReqCommand::reqMapjump(m_info);
    }
    return !GfReqManager::isValid(m_req);
}

GfPlayComMapjumpForLeaveArena* GfPlayComMapjumpForLeaveArena::create(const GfMapjumpInfo& info) {
#line 3707
    return new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfPlayComMapjumpForLeaveArena(info);
}

void GfPlayComMapjumpForBattleMapFromArena::start() {
    m_started = true;
    m_req = GfReqCommand::reqMapjump(m_info);
}

void GfPlayComMapjumpForBattleMapFromArena::end() {
    if (GfGameArena* arena = mm::mtl::PtrSingleton<GfGameArena>::sys()) {
        MsgGameBtlArena msg(1);
        static_cast<fw::MessageObject*>(arena)->recieveMessage(arena, msg);
    }
}

bool GfPlayComMapjumpForBattleMapFromArena::update(const fw::UpdateInfo& info, bool flag) {
    if (flag) {
        return true;
    }
    return !GfReqManager::isValid(m_req);
}

GfPlayComMapjumpForBattleMapFromArena* GfPlayComMapjumpForBattleMapFromArena::create(const GfMapjumpInfo& info) {
#line 3753
    return new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfPlayComMapjumpForBattleMapFromArena(info);
}

bool GfPlayComWaitArenaStateField::update(const fw::UpdateInfo& info, bool flag) {
    if (!flag) {
        GfGameArena* arena = mm::mtl::PtrSingleton<GfGameArena>::sys();
        if (arena && !arena->isEnableStartBattle()) {
            return false;
        }
    }
    return true;
}

GfPlayComWaitArenaStateField* GfPlayComWaitArenaStateField::create() {
#line 3785
    return new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfPlayComWaitArenaStateField();
}

void GfPlayComStartChallengeBattle::start() {
    GfEvent::addEventCallback(this);
    if (GfGameArena* arena = mm::mtl::PtrSingleton<GfGameArena>::sys()) {
        MsgGameBtlArena msg(13);
        msg.m_start = m_param;
        static_cast<fw::MessageObject*>(arena)->recieveMessage(arena, msg);
    }
}

void GfPlayComStartChallengeBattle::end() { GfEvent::removeEventCallback(this); }

bool GfPlayComStartChallengeBattle::update(const fw::UpdateInfo& info, bool flag) {
    if (flag) {
        return true;
    }
    if (GfGameArena* arena = mm::mtl::PtrSingleton<GfGameArena>::sys()) {
        if (arena->isPlayEvent()) {
            return true;
        }
    }
    return m_mapjumped;
}

void GfPlayComStartChallengeBattle::gevMapjump(GEV gev, const MapjumpCallbackInfo& info) {
    if (gev == 2) {
        m_mapjumped = true;
    }
}

GfPlayComStartChallengeBattle* GfPlayComStartChallengeBattle::create(const ArenaBattleStart& start) {
#line 3851
    return new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfPlayComStartChallengeBattle(start);
}

// hand5: end
// hand5: begin void GfPlayComResetBlade::end() {}
void GfPlayComGmkCameraSeq::end() {
    if (GfGameScene* scene = mm::mtl::PtrSingleton<GfGameScene>::sys()) {
        scene->destroyPlayerPause(m_pause);
    }
}

bool GfPlayComGmkCameraSeq::update(const fw::UpdateInfo& info, bool flag) {
    if (!flag && m_camera->m_pushed) {
        return false;
    }
    GfGameManager::setGmkTutorialSequenceOK(false);
    GfGameManager::setGmkTutorialMoverOK(false);
    return true;
}

GfPlayComGmkCameraSeq::GfPlayComGmkCameraSeq(mm::mtl::IntrusivePtr<fw::Camera> camera) : GfPlayCom(31, false), m_camera() {
    m_camera = camera;
    if (GfGameScene* scene = mm::mtl::PtrSingleton<GfGameScene>::sys()) {
        m_pause = scene->createPlayerPause();
    }
    s_activate++;
}

GfPlayComGmkCameraSeq* GfPlayComGmkCameraSeq::create(mm::mtl::IntrusivePtr<fw::Camera> camera) {
#line 2515
    return new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfPlayComGmkCameraSeq(camera);
}

// hand5: end
void GfPlayComResetBlade::end() {}

GfPlayComHoodHomuraBattou::GfPlayComHoodHomuraBattou() : GfPlayCom(43, true) {
    GfObjAcc acc(GfGameParty::getHandleBlade(0, -1));
    if (GFOBJ_INFO* info = GfObjManager::getObjInfo(acc.getHandle())) {
        if (GfObjSetup* setup = info->m_setup) {
            if (setup->m_type == info->m_obj->m_type && info->m_obj->m_type == 4 &&
                setup->getRTTI()->isKindOf(&GfObjSetupBlade::m_rtti)) {
                GfObjSetupBlade* blade = static_cast<GfObjSetupBlade*>(setup);
                blade->m_isCondBladeModel = false;
                GfObjUtil::rebuild(acc.getHandle());
                blade->m_alphaNormal = 1.0f;
                blade->m_fadeIn = true;
                blade->pad_64 = -1;
            }
        }
    }
}

GfPlayComHoodHomuraBattou::~GfPlayComHoodHomuraBattou() {}

void GfPlayComHoodHomuraBattou::start() {}

void GfPlayComHoodHomuraBattou::end() {}

bool GfPlayComHoodHomuraBattou::update(const fw::UpdateInfo& info, bool flag) {
    GfObjAcc acc(GfGameParty::getHandleBlade(0, -1));
    if (acc.m_obj) {
        if (acc.isRebuild() || !GfGameObj::isValidGameObj(acc.getHandle(), true, nullptr)) {
            return false;
        }
        if (GfGameManager::isEnableBattouWithHoodHomura(false)) {
            GfGameUtil::enterPlayerBattle(false, reinterpret_cast<GF_OBJ_HANDLE*>(-1), false);
        }
    }
    return true;
}

void GfPlayComChainAttack::start() { m_state = 3; }

void GfPlayComChainAttack::end() { GfChainAttack::destroy(); }

bool GfPlayComChainAttack::update(const fw::UpdateInfo& info, bool flag) {
    switch (m_step) {
    case 0:
        if (--m_state > 0) {
            return false;
        }
        if (GfSequentialPlay::isInnerState(GF_STATE(20))) {
            return true;
        }
        if (GfChainAttack* chain = GfChainAttack::get()) {
            chain->startSetup();
        }
        m_step = 1;
        return false;
    case 1:
        if (GfChainAttack* chain = GfChainAttack::get()) {
            chain->update(info);
            return false;
        }
        return true;
    }
    return true;
}

GfPlayComChainAttack::GfPlayComChainAttack() : GfPlayCom(40, true), m_step(0), m_state(0) {}

GfPlayComChainAttack* GfPlayComChainAttack::create() {
#line 3191
    return new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfPlayComChainAttack();
}

void GfPlayComArtsMovie::start() {
    if (GfArtsMovie* movie = mm::mtl::PtrSingleton<GfArtsMovie>::sys()) {
        movie->startSetup(m_name.m_str);
    }
}

void GfPlayComArtsMovie::end() { GfArtsMovie::destroy(); }

bool GfPlayComArtsMovie::update(const fw::UpdateInfo& info, bool flag) {
    if (GfArtsMovie* movie = mm::mtl::PtrSingleton<GfArtsMovie>::sys()) {
        movie->update(info);
        return false;
    }
    return true;
}

GfPlayComArtsMovie::GfPlayComArtsMovie(const char* name) : GfPlayCom(41, true) {
    if (name != nullptr) {
        m_name = name;
    }
}

GfPlayComArtsMovie* GfPlayComArtsMovie::create(const char* name) {
#line 3234
    return new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfPlayComArtsMovie(name);
}

void GfPlayComExecuteSignal::start() {
    if (!m_start) {
        m_signal->m_active = false;
    }
}

GfPlayComExecuteSignal::GfPlayComExecuteSignal(bool start, GfSequentialPlaySignal* signal)
    : GfPlayCom(38, true), m_start(start), m_signal(signal) {
    if (start) {
        signal->m_active = true;
    }
}

GfPlayComExecuteSignal* GfPlayComExecuteSignal::create(bool start, GfSequentialPlaySignal* signal) {
    if (signal == nullptr) {
        return nullptr;
    }
    return new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfPlayComExecuteSignal(start, signal);
}

// generated: GfPlayComReturnTitle
void GfPlayComReturnTitle::start() {
    GfMenuObjPopup::closeAll();
}

bool GfPlayComReturnTitle::update(const fw::UpdateInfo& info, bool flag) {
    if (m_param.m_waitVoice) {
        if (GfGameManager::isPlayEnemyVoice() || GfGameManager::isPartyMemberPlayVoice()) {
            m_wait = 19;
            return false;
        }
        if (m_wait > 0 && --m_wait != 0) {
            return false;
        }
    }
    if (m_param.m_gameClear) {
        GfGameUtil::incGameClearCount();
    }
    if (mm::mtl::PtrSingleton<tl::TitleMain>::sys() != nullptr) {
        tl::TitleMain::returnTitle(SAVESLOT(-1));
    }
    return true;
}

// hand4: begin GfPlayComReturnTitle* GfPlayComReturnTitle::create
bool GfPlayComGimmickTaskComplete::update(const fw::UpdateInfo& info, bool flag) {
    m_time -= info.m_deltaTime;
    if (m_time > 0.0f) {
        return false;
    }
    GfQuestTask::completeGimmickTask(m_type, m_id);
    return true;
}

GfPlayComGimmickTaskComplete::GfPlayComGimmickTaskComplete(gmk::GmkType type, unsigned int id, float time)
    : GfPlayCom(35, false), m_type(type), m_id(id), m_time(time) {}

GfPlayComGimmickTaskComplete* GfPlayComGimmickTaskComplete::create(gmk::GmkType type, unsigned int id, float time) {
#line 3004
    return new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfPlayComGimmickTaskComplete(type, id, time);
}

// hand4: end
// hand4: begin GfPlayComReturnTitle* GfPlayComReturnTitle::create
GfPlayComQuestOrderUI::~GfPlayComQuestOrderUI() {
    if (m_context != nullptr) {
        m_context->release();
        m_context = nullptr;
    }
}

void GfPlayComQuestOrderUI::start() {
    if (GfQuestInfo::isDispUI(m_id)) {
        m_context = GfMenuCallContext::create();
        GfMenuObjQuestLog::order(m_context, m_id);
    }
}

void GfPlayComQuestOrderUI::end() {
    if (GfGameScene* scene = mm::mtl::PtrSingleton<GfGameScene>::sys()) {
        scene->setPlayerTalkForce(false);
    }
}

bool GfPlayComQuestOrderUI::update(const fw::UpdateInfo& info, bool flag) {
    if (m_context != nullptr) {
        if (!m_context->isTerm()) {
            return false;
        }
        GfQuestEvent::clearDispUI();
    }
    return true;
}

GfPlayComQuestOrderUI::GfPlayComQuestOrderUI(QuestID id, bool flag)
    : GfPlayCom(34, false), m_id(id), m_flag(flag), m_context(nullptr) {
    if (GfGameScene* scene = mm::mtl::PtrSingleton<GfGameScene>::sys()) {
        scene->setPlayerTalkForce(true);
    }
}

GfPlayComQuestOrderUI* GfPlayComQuestOrderUI::create(QuestID id, bool flag) {
#line 2905
    return new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfPlayComQuestOrderUI(id, flag);
}

GfPlayComQuestCompleteUI::~GfPlayComQuestCompleteUI() {
    if (m_context != nullptr) {
        m_context->release();
        m_context = nullptr;
    }
    s_active--;
}

void GfPlayComQuestCompleteUI::start() {
    m_context = GfMenuCallContext::create();
    GfMenuObjQuestLog::complete(m_context, m_id);
    s_disp++;
}

void GfPlayComQuestCompleteUI::end() {
    s_disp--;
    GfQuestManager::requestRefreshQuestTaskState();
}

bool GfPlayComQuestCompleteUI::update(const fw::UpdateInfo& info, bool flag) {
    if (!m_context->isTerm()) {
        return false;
    }
    GfQuestEvent::clearDispUI();
    return true;
}

GfPlayComQuestCompleteUI::GfPlayComQuestCompleteUI(QuestID id, QuestID next, QSTATE state)
    : GfPlayCom(35, false), m_id(id), m_next(next), m_state(state), m_context(nullptr) {
    s_active++;
}

GfPlayComQuestCompleteUI* GfPlayComQuestCompleteUI::create(QuestID id, QuestID next, QSTATE state) {
#line 2969
    GfPlayComQuestCompleteUI* com = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfPlayComQuestCompleteUI(id, next, state);
    GfQuestManager::setCompleteQuest(id, next, state);
    return com;
}

// hand4: end
GfPlayComReturnTitle* GfPlayComReturnTitle::create(const ParamReturnTitle& param) {
#line 3058
    return new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfPlayComReturnTitle(param);
}
// end generated: GfPlayComReturnTitle

// generated: GfPlayComHoodHomuraBattou
GfPlayComHoodHomuraBattou* GfPlayComHoodHomuraBattou::create() {
#line 3519
    return new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfPlayComHoodHomuraBattou();
}
// end generated: GfPlayComHoodHomuraBattou

// generated: GfPlayComCollect
void GfPlayComCollect::start() {
    GfFieldCollect::get()->start(m_handle);
    SCOM_FIELD_VOICE::create(CV_FIELD(4), CV_PRIO(1));
}

void GfPlayComCollect::end() {
    if (GfGameScene* scene = mm::mtl::PtrSingleton<GfGameScene>::sys()) {
        scene->destroyPlayerPause(m_pause);
    }
}

bool GfPlayComCollect::update(const fw::UpdateInfo& info, bool flag) {
    if (flag) {
        return true;
    }
    if (!GfFieldCollect::get()->m_isUIEnd) {
        return false;
    }
    if (GfObj* obj = GfObjUtil::getObj(GfGameManager::getControlMover())) {
        if (strcmp(obj->getComponent<GfComAsm>(gf::GFCOM_SLOT_ANIM)->getStateName(AnimLayer(0)), "S_idle") != 0) {
            return false;
        }
    }
    return true;
}

GfPlayComCollect::GfPlayComCollect(GF_OBJ_HANDLE* handle) : GfPlayCom(26, false), m_handle(handle) {
    if (GfGameScene* scene = mm::mtl::PtrSingleton<GfGameScene>::sys()) {
        m_pause = scene->createPlayerPause();
    }
}

GfPlayComCollect* GfPlayComCollect::create(GF_OBJ_HANDLE* handle) {
    return new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfPlayComCollect(handle);
}

GfPlayComMPlusFieldGimmick::GfPlayComMPlusFieldGimmick(GF_OBJ_HANDLE* handle)
    : GfPlayCom(56, false), m_handle(handle), m_state(0), m_time(0.0f) {
    if (GfGameScene* scene = mm::mtl::PtrSingleton<GfGameScene>::sys()) {
        m_pause = scene->createPlayerPause();
    }
}

void GfPlayComMPlusFieldGimmick::start() {
    mm::mtl::PtrSingleton<GfFieldGmkDropitem>::sys()->fn_710054E2A0(m_handle);
}

void GfPlayComMPlusFieldGimmick::end() {
    if (GfGameScene* scene = mm::mtl::PtrSingleton<GfGameScene>::sys()) {
        scene->destroyPlayerPause(m_pause);
    }
}

bool GfPlayComMPlusFieldGimmick::update(const fw::UpdateInfo& info, bool flag) {
    if (flag) {
        return true;
    }
    switch (m_state) {
    case 0: {
        GfFieldGmkDropitem* drop = mm::mtl::PtrSingleton<GfFieldGmkDropitem>::sys();
        if (drop->m_step && drop->m_waitDone) {
            m_state = 1;
        }
        return false;
    }
    case 1:
        if (GfFieldGmkDropitem* drop = mm::mtl::PtrSingleton<GfFieldGmkDropitem>::sys()) {
            m_time += info.m_deltaTime;
            if (m_time < 5.0f && !drop->fn_710054E1F0()) {
                return false;
            }
        }
        return true;
    }
    return true;
}

GfPlayComMPlusFieldGimmick* GfPlayComMPlusFieldGimmick::create(GF_OBJ_HANDLE* handle) {
    return new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfPlayComMPlusFieldGimmick(handle);
}
// end generated: GfPlayComCollect

// generated: GfPlayComFieldTbox
GfPlayComFieldTbox::GfPlayComFieldTbox(GF_OBJ_HANDLE* handle)
    : GfPlayCom(27, false), m_handle(handle), m_quest(), m_step(0), m_time(0.0f) {
    if (GfGameScene* scene = mm::mtl::PtrSingleton<GfGameScene>::sys()) {
        m_pause = scene->createPlayerPause();
    }
    m_quest = GfQuestUtil::getCurrentTBoxWithEvent(handle);
    gmk::AGmkBase* gmk = gmk::getBindedGmkInst(handle);
    if (gmk != nullptr && gmk->getGmkType() == gmk::GmkTbox::TYPE) {
        gmk::GmkTbox* tbox = static_cast<gmk::GmkTbox*>(gmk);
        if (tbox->getBdatInfo()->m_dig && tbox->getProgress() == 0) {
            m_quest = QuestID();
        }
    }
}

void GfPlayComFieldTbox::start() {
    GfFieldTbox::get()->start(m_handle);
    SCOM_FIELD_VOICE::create(CV_FIELD(3), CV_PRIO(1));
}

void GfPlayComFieldTbox::end() {
    if (GfGameScene* scene = mm::mtl::PtrSingleton<GfGameScene>::sys()) {
        scene->destroyPlayerPause(m_pause);
    }
}

// Switch 2 keeps no copy of its own: only fn_71003861F0 calls it
inline bool GfPlayComFieldTbox::isOpenFinish() const {
    GfFieldTbox* tbox = GfFieldTbox::get();
    if (!tbox->m_seq) {
        return true;
    }
    if (!tbox->m_isUIEnd) {
        return false;
    }
    GfObj* obj = GfObjUtil::getObj(GfGameManager::getControlMover());
    if (obj == nullptr) {
        return true;
    }
    GfComAsm* com = obj->getComponent<GfComAsm>(gf::GFCOM_SLOT_ANIM);
    return strcmp(com->getStateName(AnimLayer(0)), "S_idle") == 0;
}

bool GfPlayComFieldTbox::fn_71003861F0() {
    if (!isOpenFinish()) {
        return false;
    }
    if (GfFieldTbox* tbox = GfFieldTbox::get()) {
        if (!tbox->m_isFsOK) {
            return true;
        }
    }
    m_step = m_quest.empty() ? 2 : 1;
    return false;
}

bool GfPlayComFieldTbox::update(const fw::UpdateInfo& info, bool flag) {
    if (flag) {
        return true;
    }
    switch (m_step) {
    case 0:
        if (!fn_71003861F0()) {
            return false;
        }
        break;
    case 1:
        m_time += info.m_deltaTime;
        if (m_time < 15.0f) {
            if (!GfQuestInfo::isQuestFin(m_quest)) {
                return false;
            }
        }
        return true;
    case 2:
        if (GfFieldTbox* tbox = GfFieldTbox::get()) {
            m_time += info.m_deltaTime;
            if (m_time < 5.0f) {
                if (!tbox->isDropitemsEmitted()) {
                    return false;
                }
            }
        }
        return true;
    }
    return true;
}

GfPlayComFieldTbox* GfPlayComFieldTbox::create(GF_OBJ_HANDLE* handle) {
#line 2258
    return new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfPlayComFieldTbox(handle);
}
// end generated: GfPlayComFieldTbox

// generated: GfPlayComFieldSeq
void GfPlayComFieldSeq::start() {
    m_seq->create(m_handle);
}

void GfPlayComFieldSeq::end() {
    m_seq->dispose();
    if (GfGameScene* scene = mm::mtl::PtrSingleton<GfGameScene>::sys()) {
        scene->destroyPlayerPause(m_pause);
    }
}

bool GfPlayComFieldSeq::update(const fw::UpdateInfo& info, bool flag) {
    if (flag) {
        return m_seq->cancel();
    }
    return m_seq->isEnd();
}

GfPlayComFieldSeq::GfPlayComFieldSeq(IFieldSeq* seq, GF_OBJ_HANDLE* handle)
    : GfPlayCom(28, false), m_seq(seq), m_handle(handle) {
    if (GfGameScene* scene = mm::mtl::PtrSingleton<GfGameScene>::sys()) {
        m_pause = scene->createPlayerPause();
    }
}

GfPlayComFieldSeq* GfPlayComFieldSeq::create(IFieldSeq* seq, GF_OBJ_HANDLE* handle) {
    if (get() != nullptr) {
        return nullptr;
    }
#line 2322
    return new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfPlayComFieldSeq(seq, handle);
}
// end generated: GfPlayComFieldSeq

// generated: GfPlayComBattleStart
bool GfPlayComBattleStart::update(const fw::UpdateInfo& info, bool flag) {
    switch (m_state) {
    case 0:
        if (!GfGameUtil::enterPlayerBattle(m_flag, reinterpret_cast<GF_OBJ_HANDLE*>(-1), false)) {
            m_time += info.m_deltaTime;
            if (m_time < 3.0f) {
                return false;
            }
        }
        m_time = 0.0f;
        m_state = 1;
        return false;
    case 1:
        m_time += info.m_deltaTime;
        if (m_time < 1.0f) {
            return false;
        }
        break;
    }
    if (GfGameScene* scene = mm::mtl::PtrSingleton<GfGameScene>::sys()) {
        scene->setAutoBattle(false);
    }
    return true;
}

GfPlayComBattleStart* GfPlayComBattleStart::create(bool flag) {
#line 3097
    GfPlayComBattleStart* com = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfPlayComBattleStart(flag);
    if (GfGameScene* scene = mm::mtl::PtrSingleton<GfGameScene>::sys()) {
        scene->setAutoBattle(true);
    }
    return com;
}
// end generated: GfPlayComBattleStart

// generated: GfPlayComOpenMenu2
void GfPlayComOpenMenu2::start() {
    m_wait = 3;
}

void GfPlayComOpenMenu2::end() {
    if (gmk::GmkManager* manager = mm::mtl::PtrSingleton<gmk::GmkManager>::sys()) {
        manager->updateImmediate();
    }
}

bool GfPlayComOpenMenu2::update(const fw::UpdateInfo& info, bool flag) {
    switch (m_step) {
    case 0:
        if (--m_wait > 0) {
            return false;
        }
        if (GfMenuObjUtil::isValidExpansion(3) && m_main == 3) {
            bool exist = false;
            if (mm::mtl::PtrSingleton<GfPlayComCollect>::get() || mm::mtl::PtrSingleton<GfPlayComFieldTbox>::get() ||
                mm::mtl::PtrSingleton<GfPlayComFieldSeq>::get()) {
                exist = true;
            }
            bool menu = GfPlayComMenuObjCommonText::s_activate > 0;
            if (menu || exist) {
                return true;
            }
        } else if (GfSequentialPlay::isSequenceSpecialAction()) {
            return true;
        }
        switch (m_main) {
        case 1:
            GfMenuManager::setMainmenuOpenSystem();
            break;
        case 2:
            GfMenuManager::setMainmenuOpenMap();
            break;
        case 3:
            GfMenuManager::setMainmenuOpenPtForm();
            break;
        case 4:
            if (!GfMenuObjUtil::isValidExpansion(3)) {
                return true;
            }
            GfMenuManager::setMainmenuOpenHitonowa();
            break;
        }
        GfMenuManager::openFullScreen(1, true, true);
        m_step = 1;
        return false;
    case 1: {
        bool result = true;
        if (GfMenuManager::isOpenFullScreen()) {
            result = false;
        }
        if (flag && !result) {
            GfMenuManager::closeFullScreen(true, true);
            result = false;
        }
        return result;
    }
    }
    return false;
}

GfPlayComOpenMenu2* GfPlayComOpenMenu2::create(unsigned int menu, MAINMENU main) {
#line 1161
    GfPlayComOpenMenu2* com = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfPlayComOpenMenu2();
    com->m_menu = menu;
    com->m_main = main;
    return com;
}

// end generated: GfPlayComOpenMenu2

// hand: begin mm::mtl::RTTI GfPlayCom::m_rtti(
bool GfPlayComWaitPlayerToStartGmkTuto::update(const fw::UpdateInfo& info, bool flag) {
    if (!flag) {
        m_time += info.m_deltaTime;
        if (!GfGameManager::isGmkTutorialMoverOK()) {
            if (m_time > 3.0f) {
                mm::mtl::PtrSingleton<GfFieldGmkTutorial>::sys()->m_waitMover = true;
                return true;
            }
            return false;
        }
        mm::mtl::PtrSingleton<GfFieldGmkTutorial>::sys()->m_waitMover = false;
    }
    return true;
}

GfPlayComWaitPlayerToStartGmkTuto* GfPlayComWaitPlayerToStartGmkTuto::create() {
#line 2361
    return new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfPlayComWaitPlayerToStartGmkTuto();
}

GfPlayComScriptTutorialSeq::~GfPlayComScriptTutorialSeq() { s_refCount--; }

void GfPlayComScriptTutorialSeq::start() {
    if (m_name.length() != 0) {
        if (GfGameScene* scene = mm::mtl::PtrSingleton<GfGameScene>::sys()) {
            scene->setEventPlayerStop(true);
        }
        GfGameEvent::setAfterEventStartID(m_startId);
        m_script = SCOM_SCRIPT::create(3, m_name.m_str, true);
    }
}

void GfPlayComScriptTutorialSeq::end() {
    if (GfGameScene* scene = mm::mtl::PtrSingleton<GfGameScene>::sys()) {
        scene->setEventPlayerStop(false);
    }
}

bool GfPlayComScriptTutorialSeq::update(const fw::UpdateInfo& info, bool flag) {
    if (flag) {
        SCOM_SCRIPT::create(3, nullptr, false);
        return true;
    }
    return !mm::mtl::PtrSingleton<GfReqSmallCom>::sys()->isValid(m_script);
}

GfPlayComScriptTutorialSeq::GfPlayComScriptTutorialSeq(const char* name, int startId)
    : GfPlayCom(30, false), m_script(reinterpret_cast<GF_SCOM_HANDLE*>(-1)) {
    s_refCount++;
    m_name = name;
    m_startId = startId;
}

GfPlayComScriptTutorialSeq* GfPlayComScriptTutorialSeq::create(const char* name, unsigned int startId) {
#line 3922
    return new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfPlayComScriptTutorialSeq(name, startId);
}

void GfPlayComMapjumpForLeaveMercenariesPlus::start() {
    m_started = true;
    if (GfGameWaveBattle* wave = mm::mtl::PtrSingleton<GfGameWaveBattle>::sys()) {
        MsgGameWaveBattle msg(2);
        wave->fn_710054CBC0(msg);
    }
}

void GfPlayComMapjumpForLeaveMercenariesPlus::end() {
    if (GfGameWaveBattle* wave = mm::mtl::PtrSingleton<GfGameWaveBattle>::sys()) {
        MsgGameWaveBattle msg(3);
        wave->fn_710054CBC0(msg);
    }
}

bool GfPlayComMapjumpForLeaveMercenariesPlus::update(const fw::UpdateInfo& info, bool flag) {
    if (flag) {
        return true;
    }
    if (m_req == -1) {
        m_req = GfReqCommand::reqMapjump(m_info);
    }
    return !GfReqManager::isValid(m_req);
}

GfPlayComMapjumpForLeaveMercenariesPlus* GfPlayComMapjumpForLeaveMercenariesPlus::create(const GfMapjumpInfo& info) {
    return new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfPlayComMapjumpForLeaveMercenariesPlus(info);
}

void GfPlayComMapjumpForBattleMapFromMercenariesPlus::start() {
    m_started = true;
    m_req = GfReqCommand::reqMapjump(m_info);
}

void GfPlayComMapjumpForBattleMapFromMercenariesPlus::end() {
    if (GfGameWaveBattle* wave = mm::mtl::PtrSingleton<GfGameWaveBattle>::sys()) {
        MsgGameWaveBattle msg(1);
        wave->fn_710054CBC0(msg);
    }
}

bool GfPlayComMapjumpForBattleMapFromMercenariesPlus::update(const fw::UpdateInfo& info, bool flag) {
    if (flag) {
        return true;
    }
    return !GfReqManager::isValid(m_req);
}

GfPlayComMapjumpForBattleMapFromMercenariesPlus* GfPlayComMapjumpForBattleMapFromMercenariesPlus::create(
    const GfMapjumpInfo& info) {
    return new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfPlayComMapjumpForBattleMapFromMercenariesPlus(info);
}

GfPlayComStartMercenariesPlus::GfPlayComStartMercenariesPlus(const unsigned int& param)
    : GfPlayCom(51, false), m_param(param), m_mapjumped(false) {
    mm::mtl::PtrSingleton<GfGameWaveBattle>::sys()->fn_710054D5F0(true);
}

GfPlayComStartMercenariesPlus::~GfPlayComStartMercenariesPlus() {
    mm::mtl::PtrSingleton<GfGameWaveBattle>::sys()->fn_710054D5F0(false);
}

void GfPlayComStartMercenariesPlus::start() {
    GfEvent::addEventCallback(this);
    if (GfGameWaveBattle* wave = mm::mtl::PtrSingleton<GfGameWaveBattle>::sys()) {
        MsgGameWaveBattle msg(4);
        // both payload words are set here, the zero after the value (the original stores it in this order)
        msg.m_value = m_param;
        msg.m_reserved10 = 0;
        wave->fn_710054CBC0(msg);
    }
}

void GfPlayComStartMercenariesPlus::end() { GfEvent::removeEventCallback(this); }

bool GfPlayComStartMercenariesPlus::update(const fw::UpdateInfo& info, bool flag) { return flag || m_mapjumped; }

void GfPlayComStartMercenariesPlus::gevMapjump(GEV gev, const MapjumpCallbackInfo& info) {
    if (gev == 2) {
        m_mapjumped = true;
    }
}

GfPlayComStartMercenariesPlus* GfPlayComStartMercenariesPlus::create(const unsigned int& param) {
    return new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfPlayComStartMercenariesPlus(param);
}

// hand: end
mm::mtl::RTTI GfPlayCom::m_rtti("GfPlayCom", nullptr, nullptr);
mm::mtl::RTTI GfPlayComEventFade::m_rtti("GfPlayComEventFade", &GfPlayCom::m_rtti, nullptr);
mm::mtl::RTTI GfPlayComEventWeather::m_rtti("GfPlayComEventWeather", &GfPlayCom::m_rtti, nullptr);
mm::mtl::RTTI GfPlayComPause::m_rtti("GfPlayComPause", &GfPlayCom::m_rtti, nullptr);
mm::mtl::RTTI GfPlayComState::m_rtti("GfPlayComState", &GfPlayCom::m_rtti, nullptr);
mm::mtl::RTTI GfPlayComWait::m_rtti("GfPlayComWait", &GfPlayCom::m_rtti, nullptr);
// hand4: begin mm::mtl::RTTI GfPlayComWaitEvent::m_rtti
int GfPlayComEventFade::s_activate;

// hand4: end
mm::mtl::RTTI GfPlayComWaitEvent::m_rtti("GfPlayComWaitEvent", &GfPlayCom::m_rtti, nullptr);
int GfPlayComWaitEvent::s_activate;
mm::mtl::RTTI GfPlayComMapjump::m_rtti("GfPlayComMapjump", &GfPlayCom::m_rtti, nullptr);
mm::mtl::RTTI GfPlayComWaitBattleEnd::m_rtti("GfPlayComWaitBattleEnd", &GfPlayCom::m_rtti, nullptr);
mm::mtl::RTTI GfPlayComEventPlayerStop::m_rtti("GfPlayComEventPlayerStop", &GfPlayCom::m_rtti, nullptr);
int GfPlayComEventPlayerStop::s_stopRequests;
mm::mtl::RTTI GfPlayComResetBladePlayerStop::m_rtti("GfPlayComResetBladePlayerStop", &GfPlayCom::m_rtti, nullptr);
mm::mtl::RTTI GfPlayComAfterEventScript::m_rtti("GfPlayComAfterEventScript", &GfPlayCom::m_rtti, nullptr);
int GfPlayComAfterEventScript::s_activate;
mm::mtl::RTTI GfPlayComEvent::m_rtti("GfPlayComEvent", &GfPlayCom::m_rtti, nullptr);
mm::mtl::RTTI GfPlayComCallbackEventSequence::m_rtti("GfPlayComCallbackEventSequence", &GfPlayCom::m_rtti, nullptr);
mm::mtl::RTTI GfPlayComIraCampSave::m_rtti("GfPlayComIraCampSave", &GfPlayCom::m_rtti, nullptr);
int GfPlayComIraCampSave::s_refCount;
int GfPlayComOpenMenu::s_active;
mm::mtl::RTTI GfPlayComOpenMenu::m_rtti("GfPlayComOpenMenu", &GfPlayCom::m_rtti, nullptr);
mm::mtl::RTTI GfPlayComOpenMenu2::m_rtti("GfPlayComOpenMenu2", &GfPlayCom::m_rtti, nullptr);
mm::mtl::RTTI GfPlayComStartTutorial::m_rtti("GfPlayComStartTutorial", &GfPlayCom::m_rtti, nullptr);
int GfPlayComStartTutorial::s_activateCount;
mm::mtl::RTTI GfPlayComOpenNpcEntry::m_rtti("GfPlayComOpenNpcEntry", &GfPlayCom::m_rtti, nullptr);
mm::mtl::RTTI GfPlayComMiniGame::m_rtti("GfPlayComMiniGame", &GfPlayCom::m_rtti, nullptr);
mm::mtl::RTTI GfPlayComMenuChapterSave::m_rtti("GfPlayComMenuChapterSave", &GfPlayCom::m_rtti, nullptr);
bool GfPlayComMenuChapterSave::s_bExist;
mm::mtl::RTTI GfPlayComMenuChapter::m_rtti("GfPlayComMenuChapter", &GfPlayCom::m_rtti, nullptr);
int GfPlayComMenuChapter::s_activate;
mm::mtl::RTTI GfPlayComMenuChapterEnd::m_rtti("GfPlayComMenuChapterEnd", &GfPlayCom::m_rtti, nullptr);
int GfPlayComMenuChapterEnd::s_activate;
mm::mtl::RTTI GfPlayComMenuZone::m_rtti("GfPlayComMenuZone", &GfPlayCom::m_rtti, nullptr);
int GfPlayComMenuZone::s_activate;
mm::mtl::RTTI GfPlayComMenuDummyTutorial::m_rtti("GfPlayComMenuDummyTutorial", &GfPlayCom::m_rtti, nullptr);
int GfPlayComMenuDummyTutorial::s_activate;
mm::mtl::RTTI GfPlayComMenuQuestList::m_rtti("GfPlayComMenuQuestList", &GfPlayCom::m_rtti, nullptr);
mm::mtl::RTTI GfPlayComMenuKizunaring::m_rtti("GfPlayComMenuKizunaring", &GfPlayCom::m_rtti, nullptr);
mm::mtl::RTTI GfPlayComMenuPrecious::m_rtti("GfPlayComMenuPrecious", &GfPlayCom::m_rtti, nullptr);
int GfPlayComMenuPrecious::s_activate;
int GfPlayComMenuPrecious::s_disp;
mm::mtl::RTTI GfPlayComMenuCommon::m_rtti("GfPlayComMenuCommon", &GfPlayCom::m_rtti, nullptr);
// hand4: begin mm::mtl::FixedQueue<unsigned int, 32> GfPlayComMenuCommon::s_list;
unsigned int GfPlayComMenuCommon::s_gblHandle;

// hand4: end
mm::mtl::FixedQueue<unsigned int, 32> GfPlayComMenuCommon::s_list;
mm::mtl::RTTI GfPlayComMenuCommonFromParam::m_rtti("GfPlayComMenuCommonFromParam", &GfPlayCom::m_rtti, nullptr);
// hand4: begin mm::mtl::FixedQueue<unsigned int, 32> GfPlayComMenuCommonFromParam::s_list;
unsigned int GfPlayComMenuCommonFromParam::s_gblHandle;

// hand4: end
mm::mtl::FixedQueue<unsigned int, 32> GfPlayComMenuCommonFromParam::s_list;
mm::mtl::RTTI GfPlayComSalvage::m_rtti("GfPlayComSalvage", &GfPlayCom::m_rtti, nullptr);
mm::mtl::RTTI GfPlayComCollect::m_rtti("GfPlayComCollect", &GfPlayCom::m_rtti, nullptr);
mm::mtl::RTTI GfPlayComMPlusFieldGimmick::m_rtti("GfPlayComMPlusFieldGimmick", &GfPlayCom::m_rtti, nullptr);
mm::mtl::RTTI GfPlayComFieldTbox::m_rtti("GfPlayComFieldTbox", &GfPlayCom::m_rtti, nullptr);
mm::mtl::RTTI GfPlayComFieldSeq::m_rtti("GfPlayComFieldSeq", &GfPlayCom::m_rtti, nullptr);
mm::mtl::RTTI GfPlayComWaitPlayerToStartGmkTuto::m_rtti("GfPlayComWaitPlayerToStartGmkTuto", &GfPlayCom::m_rtti, nullptr);
mm::mtl::RTTI GfPlayComGmkTutorialSeq::m_rtti("GfPlayComGmkTutorialSeq", &GfPlayCom::m_rtti, nullptr);
// hand5: begin mm::mtl::RTTI GfPlayComGmkCameraSeq::m_rtti
int GfPlayComGmkTutorialSeq::s_activate;

// hand5: end
mm::mtl::RTTI GfPlayComGmkCameraSeq::m_rtti("GfPlayComGmkCameraSeq", &GfPlayCom::m_rtti, nullptr);
// hand5: begin mm::mtl::RTTI GfPlayComPlayerDead::m_rtti
int GfPlayComGmkCameraSeq::s_activate;

// hand5: end
mm::mtl::RTTI GfPlayComPlayerDead::m_rtti("GfPlayComPlayerDead", &GfPlayCom::m_rtti, nullptr);
mm::mtl::RTTI GfPlayComTalk::m_rtti("GfPlayComTalk", &GfPlayCom::m_rtti, nullptr);
mm::mtl::RTTI GfPlayComQuestOrderUI::m_rtti("GfPlayComQuestOrderUI", &GfPlayCom::m_rtti, nullptr);
mm::mtl::RTTI GfPlayComQuestCompleteUI::m_rtti("GfPlayComQuestCompleteUI", &GfPlayCom::m_rtti, nullptr);
// hand4: begin mm::mtl::RTTI GfPlayComGimmickTaskComplete::m_rtti
int GfPlayComQuestCompleteUI::s_active;
int GfPlayComQuestCompleteUI::s_disp;

// hand4: end
mm::mtl::RTTI GfPlayComGimmickTaskComplete::m_rtti("GfPlayComGimmickTaskComplete", &GfPlayCom::m_rtti, nullptr);
mm::mtl::RTTI GfPlayComReturnTitle::m_rtti("GfPlayComReturnTitle", &GfPlayCom::m_rtti, nullptr);
mm::mtl::RTTI GfPlayComBattleStart::m_rtti("GfPlayComBattleStart", &GfPlayCom::m_rtti, nullptr);
mm::mtl::RTTI GfPlayComExecuteSignal::m_rtti("GfPlayComExecuteSignal", &GfPlayCom::m_rtti, nullptr);
mm::mtl::RTTI GfPlayComChainAttack::m_rtti("GfPlayComChainAttack", &GfPlayCom::m_rtti, nullptr);
mm::mtl::RTTI GfPlayComArtsMovie::m_rtti("GfPlayComArtsMovie", &GfPlayCom::m_rtti, nullptr);
mm::mtl::RTTI GfPlayComResetBlade::m_rtti("GfPlayComResetBlade", &GfPlayCom::m_rtti, nullptr);
mm::mtl::FixedVector<signed char, 3> GfPlayComResetBlade::s_execFlag;
mm::mtl::RTTI GfPlayComMoverSwitch::m_rtti("GfPlayComMoverSwitch", &GfPlayCom::m_rtti, nullptr);
mm::mtl::RTTI GfPlayComHoodHomuraBattou::m_rtti("GfPlayComHoodHomuraBattou", &GfPlayCom::m_rtti, nullptr);
mm::mtl::RTTI GfPlayComMenuObjCommonText::m_rtti("GfPlayComMenuObjCommonText", &GfPlayCom::m_rtti, nullptr);
// hand5: begin mm::mtl::RTTI GfPlayComMapjumpForArena::m_rtti
int GfPlayComMenuObjCommonText::s_activate;

// hand5: end
mm::mtl::RTTI GfPlayComMapjumpForArena::m_rtti("GfPlayComMapjumpForArena", &GfPlayCom::m_rtti, nullptr);
mm::mtl::RTTI GfPlayComMapjumpForLeaveArena::m_rtti("GfPlayComMapjumpForLeaveArena", &GfPlayCom::m_rtti, nullptr);
mm::mtl::RTTI GfPlayComMapjumpForBattleMapFromArena::m_rtti("GfPlayComMapjumpForBattleMapFromArena", &GfPlayCom::m_rtti, nullptr);
mm::mtl::RTTI GfPlayComWaitArenaStateField::m_rtti("GfPlayComWaitArenaStateField", &GfPlayCom::m_rtti, nullptr);
mm::mtl::RTTI GfPlayComStartChallengeBattle::m_rtti("GfPlayComStartChallengeBattle", &GfPlayCom::m_rtti, nullptr);
mm::mtl::RTTI GfPlayComScriptTutorialSeq::m_rtti("GfPlayComScriptTutorialSeq", &GfPlayCom::m_rtti, nullptr);
int GfPlayComScriptTutorialSeq::s_refCount;
mm::mtl::RTTI GfPlayComMapjumpForLeaveMercenariesPlus::m_rtti("GfPlayComMapjumpForLeaveMercenariesPlus", &GfPlayCom::m_rtti, nullptr);
mm::mtl::RTTI GfPlayComMapjumpForBattleMapFromMercenariesPlus::m_rtti("GfPlayComMapjumpForBattleMapFromMercenariesPlus", &GfPlayCom::m_rtti, nullptr);
mm::mtl::RTTI GfPlayComStartMercenariesPlus::m_rtti("GfPlayComStartMercenariesPlus", &GfPlayCom::m_rtti, nullptr);

}  // namespace gf
