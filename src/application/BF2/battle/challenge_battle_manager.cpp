#include "btl/challenge_battle_manager.h"
#include "classes/btl/BattleGlobal.h"
#include "classes/btl/BtlSystemBalanceAccess.h"
#include "classes/btl/CharacterManager.h"
#include "classes/gf/GfReqSmallCom.h"
#include "btl/challenge_battle_manager.h"
#include "classes/btl/BattleCharacter.h"
#include "classes/gf/GfDataBdat.h"
#include "classes/gf/GfReqSmallCom.h"
#include "classes/gf/SCOM_ADD_ECUBE.h"
#include "plugin/Bdat.h"
#include "classes/btl/BattleGlobal.h"
#include "classes/btl/BtlSystemBalanceAccess.h"
#include "classes/btl/CharacterManager.h"
#include "classes/btl/TalkManager.h"
#include "classes/gf/GfAllocator.h"
#include "classes/gf/GfGameManager.h"
#include "classes/btl/DataManager.h"
#include "classes/btl/SpAttackManager.h"
#include "classes/btl/ChainAttackManager.h"
#include "classes/gf/GfMenuReference.h"
#include "classes/gf/GfMenuObjBtlTime.h"
#include "classes/gf/SCOM_ADD_SCORE.h"
#include "classes/gmk/GmkBattleChallenge.h"
#include "classes/btl/BladeChangeManager.h"
#include "classes/fw/PadManager.h"
#include "classes/gf/GfMenuManager.h"
#include "fw/PadData.h"
#include "classes/btl/CharacterParameter.h"
#include "classes/fw/FrameworkMemory.h"
#include "classes/gf/GfFobjDropitem.h"
#include "ml/MTRand.h"
#include "classes/gf/GfMenuCallContext.h"
#include "classes/gf/GfMenuObjBtlchTelop.h"
#include "classes/gf/GfGameArena.h"
#include "classes/gf/GfArenaBattle.h"
#include "classes/btl/UIManager.h"
#include "btl/Utility.h"
#include "classes/gf/SCOM_BATTLE_ARENA.h"
#include "classes/gf/SCOM_CLEAR_TIME.h"
#include "classes/gf/GfMenuObjSalvage.h"
#include <math.h>
#include "gf/FileStaticVec3.h"   // Switch 2: these units construct its two constants

namespace btl {

ChallengeBattleManager::ChallengeBattleManager()
    : m_telopContext(nullptr), m_time(0.0f), m_stateFrameTime(0.0f), m_stateTime(0.0f), m_narrationWait(0.0f),
      m_waveNum(0), m_waveIndex(0), m_bgmId(0), m_state(0), m_retireStep(0), m_retireResult(0), m_kind(4),
      m_challengeId(0), m_operate(0), m_failed(0), m_timeUp(0) {}

void ChallengeBattleManager::Create() {
#line 98
    new (gf::getAllocator(gf::ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) ChallengeBattleManager;
}

void ChallengeBattleManager::Destroy() {
    ChallengeBattleManager* manager = get();
    manager->Finalize();
    delete manager;
}

// 2.0.0 has it out of line (0x7100027470); 3.0.1 inlines it into Start, End and Retry.
inline void ChallengeBattleManager::ResetData() {
    if (m_telopContext != nullptr) {
        m_telopContext->release();
        m_telopContext = nullptr;
    }
    m_time = 0.0f;
    m_stateFrameTime = 0.0f;
    m_stateTime = 0.0f;
    m_narrationWait = 0.0f;
    gf::GfMenuReference::setBattleTime(0.0f);
    m_waveNum = 0;
    m_waveIndex = 0;
    DataManager::get()->SetPartyGauge(0, false);
    gf::GfMenuObjBtlTime::reset();
    m_bgmId = 0;
    m_retireResult = 0;
    m_kind = 4;
    m_challengeId = 0;
    m_operate = 0;
    m_failed = 0;
    m_timeUp = 0;
}

void ChallengeBattleManager::Start() {
    if (m_state != 0) {
        return;
    }
    ResetData();
    m_waveNum = gmk::GmkBattleChallenge::sm_battleStatus.m_waveNum;
    m_waveIndex = gmk::GmkBattleChallenge::sm_battleStatus.m_waveIndex;
    m_state = 1;
}

bool ChallengeBattleManager::IsProc() const {
    return m_state != 0;
}

void ChallengeBattleManager::End() {
    if (!IsProc()) {
        return;
    }
    ResetData();
    m_state = 0;
    DataManager::get()->RegisterUpdateAttackParam(true, false);
}

void ChallengeBattleManager::NotifyStartTelop() {
    TalkManager::get()->PlayNarrationVoice(TalkManager::NARRATION_TYPE(0x30), 0, 0);
    m_narrationWait = 2.75f;
}

void ChallengeBattleManager::Retry() {
    if (m_state == 0) {
        return;
    }
    ResetData();
    m_waveNum = gmk::GmkBattleChallenge::sm_battleStatus.m_waveNum;
    m_waveIndex = gmk::GmkBattleChallenge::sm_battleStatus.m_waveIndex;
    m_state = 1;
}

void ChallengeBattleManager::PreUpdate(const fw::UpdateInfo&) {
    ChallengeBattleManager* challengeMgr = get();
    if (challengeMgr->m_state == 0) {
        return;
    }
    int prev = challengeMgr->m_waveIndex;
    challengeMgr->m_waveNum = gmk::GmkBattleChallenge::sm_battleStatus.m_waveNum;
    challengeMgr->m_waveIndex = gmk::GmkBattleChallenge::sm_battleStatus.m_waveIndex;
    if (challengeMgr->m_waveIndex > prev) {
        if (challengeMgr->m_waveIndex >= 2) {
            BattleGlobal::get()->Tutorial(BTL_TUTORIAL_COND(0x12), 0, nullptr);
        }
        CharacterManager::get()->NotifyChallengeNextWave();
    }
    gf::ArenaMenuInfo* info = gf::GfGameManager::getBattleArenaMenuInfo();
    challengeMgr->m_kind = info->m_kind;
    challengeMgr->m_challengeId = info->m_id;
}

void ChallengeBattleManager::Update(const fw::UpdateInfo& info) {
    ChallengeBattleManager::get()->UpdateProc(info);
}

// whether a pause, a combo or special attack camera direction or a chain attack holds the challenge's progress (the
// checks CheckChallengeFailure makes too; the name is not the original's)
static inline bool IsProgressHeld() {
    if (BattleGlobal::get()->IsPause(-1)) {
        return true;
    }
    if (BattleGlobal::get()->m_uniteComboCamera || BattleGlobal::get()->pad_bit12 ||
        BattleGlobal::get()->m_elementalCombo.m_camera || SpAttackManager::get()->m_camera) {
        return true;
    }
    return ChainAttackManager::get()->IsProc(false);
}

void ChallengeBattleManager::UpdateProc(const fw::UpdateInfo& info) {
    unsigned char state = m_state;
    unsigned char next = state;
    bool operate = true;
    bool suspend = false;
    switch (state) {
    case 0:
        return;
    case 1:
        DataManager::get()->RegisterUpdateAttackParam(true, false);
        gf::GfMenuObjBtlTime::openFromChallengeBattle();
        operate = false;
        m_time = 0.0f;
        next = 2;
        m_failed = false;
        m_timeUp = false;
        break;
    case 2:
        m_time = 0.0f;
        m_failed = false;
        m_timeUp = false;
        operate = false;
        if (gf::GfGameManager::isFadeClear()) {
            next = 3;
        }
        break;
    case 3:
        m_time = 0.0f;
        m_failed = false;
        m_timeUp = false;
        operate = false;
        next = gf::GfGameArena::get()->m_msgObj->pad_98 ? 51 : 3;
        break;
    case 51:
        if (CheckChallengeFailure()) {
            next = 151;
            break;
        }
        if (m_kind == 2) {
            if (!CharacterManager::get()->IsExistChallengeBattleEnemy()) {
                next = 157;
            }
        } else if (m_kind == 3) {
            int need = (unsigned short)Bdat::getValCheck(gf::GfDataBdat::getFP(gf::BDAT_BTL_ChBtl), "NeedDefeat",
                                                         m_challengeId, 2);
            int score = IsProc() ? gf::GfGameManager::getBattleArenaScore() : 0;
            if (score >= need) {
                next = 157;
            }
        } else if (!CharacterManager::get()->IsExistChallengeBattleEnemy()) {
            next = gmk::GmkBattleChallenge::sm_battleStatus.m_isEnd ? 157 : 101;
        }
        break;
    case 101:
        if (CheckChallengeFailure()) {
            next = 151;
        } else {
            suspend = true;
            next = 102;
        }
        break;
    case 102:
        suspend = true;
        if (CheckChallengeFailure()) {
            next = 151;
            break;
        }
        next = 103;
        if (m_stateFrameTime < 10.0f) {
            for (int i = 0; i < 20; i++) {
                const BattleCharacter* character = CharacterManager::get()->GetCharacterConst(i);
                if (character != nullptr && character->IsDead(0)) {
                    next = 102;
                    break;
                }
            }
        }
        break;
    case 103: {
        suspend = true;
        if (CheckChallengeFailure()) {
            next = 151;
            break;
        }
        CharacterManager* manager = CharacterManager::get();
        next = 104;
        for (int i = 0; i < 20; i++) {
            const BattleCharacter* character = manager->GetCharacterConst(i);
            if (character != nullptr && character->IsBattle()) {
                BattleCharacter* control = manager->GetControlCharacter();
                if ((control != nullptr && !control->IsBattle() && m_stateFrameTime >= 5.0f) ||
                    m_stateFrameTime >= 10.0f) {
                    next = 104;
                } else {
                    next = 103;
                }
                break;
            }
        }
        break;
    }
    case 104:
        if (CheckChallengeFailure()) {
            next = 151;
        } else if (CharacterManager::get()->IsExistBattleEnemy(nullptr, reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1),
                                                                false)) {
            next = 51;
        } else if (gmk::GmkBattleChallenge::sm_battleStatus.m_isEnd && m_stateFrameTime >= 5.0f) {
            next = 157;
        }
        break;
    case 151: {
        operate = false;
        if (IsProgressHeld()) {
            break;
        }
        gf::GfMenuCallContext* context = m_telopContext;
        if (context != nullptr) {
            context->reset();
        } else {
            context = gf::GfMenuCallContext::create();
            m_telopContext = context;
        }
        if (context != nullptr) {
            gf::GfMenuObjBtlchTelop::OpenParam param;
            param.m_type = 3;
            param.m_value = m_timeUp ? 2 : 1;
            gf::GfMenuObjBtlchTelop::open(m_telopContext, param);
        }
        gf::SCOM_BATTLE_ARENA::createPlayJingle(130, 1.0f, 0.2f);
        DropLoseEtherCube();
        gf::SCOM_BATTLE_ARENA::createLoseStart();
        next = 152;
        break;
    }
    case 152: {
        operate = false;
        if (IsProgressHeld()) {
            break;
        }
        float time = m_stateFrameTime;
        gf::GfMenuCallContext* context = m_telopContext;
        bool closed = context == nullptr;
        if (time < 2.5f || !closed) {
            if (time <= 3.5f) {
                break;
            }
            if (!closed) {
                context->release();
                m_telopContext = nullptr;
            }
        }
        next = 153;
        break;
    }
    case 153:
        operate = false;
        if (IsProgressHeld()) {
            break;
        }
        BattleGlobal::get()->Tutorial(BTL_TUTORIAL_COND(15), 0, nullptr);
        next = 154;
        break;
    case 154:
        operate = false;
        if (IsProgressHeld() || BattleGlobal::get()->pad_bit43 || UIManager::get()->m_tutorials.size() != 0 ||
            UIManager::get()->m_tutorialWait > 0.0f) {
            break;
        }
        if (m_retireResult != 0) {
            next = 156;
            break;
        }
        TalkManager::get()->PlayNarrationVoice(TalkManager::NARRATION_TYPE(0x30), 3, 0);
        gf::GfMenuManager::openCommonWindow(280);
        next = 155;
        break;
    case 155:
        operate = false;
        if (gf::GfMenuManager::isOpenCommonWindow()) {
            break;
        }
        m_retireResult = (unsigned short)gf::GfMenuManager::getCommonWindowResult() == 0 ? 2 : 1;
        // fall through
    case 156:
        operate = false;
        next = 156;
        if (IsProgressHeld() || !Utility::IsEnableEventStart()) {
            break;
        }
        gf::GfMenuObjBtlTime::closeAll();
        if (m_retireResult == 2) {
            gf::SCOM_BATTLE_ARENA::createRetry();
            next = 201;
        } else if (m_retireResult == 3) {
            gf::SCOM_BATTLE_ARENA::createGiveUp();
            next = 202;
        } else {
            gf::SCOM_BATTLE_ARENA::createLose();
            next = 202;
        }
        break;
    case 157: {
        unsigned int time = m_time;
        time = time < 5999 ? time : 5999;
        gf::GfMenuObjSalvage::setBtlchNewRecord(time < gf::GfGameManager::getBattleArenaMenuInfo()->m_rule.m_value0);
        gf::SCOM_CLEAR_TIME::create(time);
        next = 158;
        break;
    }
    case 158: {
        if (IsProgressHeld()) {
            break;
        }
        BattleGlobal::get()->Tutorial(BTL_TUTORIAL_COND(16), 0, nullptr);
        gf::GfMenuCallContext* context = m_telopContext;
        if (context != nullptr) {
            context->reset();
        } else {
            context = gf::GfMenuCallContext::create();
            m_telopContext = context;
        }
        if (context != nullptr) {
            gf::GfMenuObjBtlchTelop::OpenParam param;
            param.m_type = 3;
            param.m_value = 0;
            gf::GfMenuObjBtlchTelop::open(m_telopContext, param);
        }
        TalkManager::get()->PlayNarrationVoice(TalkManager::NARRATION_TYPE(0x30), 2, 0);
        gf::SCOM_BATTLE_ARENA::createPlayJingle(113, 1.0f, 0.2f);
        next = 159;
        break;
    }
    case 159: {
        if (IsProgressHeld()) {
            break;
        }
        float time = m_stateFrameTime;
        gf::GfMenuCallContext* context = m_telopContext;
        bool closed = context == nullptr;
        if (time < 2.5f || !closed) {
            if (time <= 3.5f) {
                break;
            }
            if (!closed) {
                context->release();
                m_telopContext = nullptr;
            }
        }
        next = 160;
        break;
    }
    case 160: {
        if (m_stateTime < BtlSystemBalanceAccess::get()->pad_120 || IsProgressHeld() ||
            !Utility::IsEnableEventStart()) {
            break;
        }
        gf::GfMenuObjBtlTime::closeAll();
        UIManager* ui = UIManager::get();
        ui->m_battleTimeObj = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
        ui->m_recordObj = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
        ui->m_battleTimeOpen = 0;
        ui->m_timeLimitNoticed = 0;
        next = 161;
        break;
    }
    case 161:
        gf::SCOM_BATTLE_ARENA::createWin();
        next = 202;
        break;
    }
    if (BattleGlobal::get()->IsPause(-1) || ChainAttackManager::get()->IsProc(false) || m_state >= 150) {
        suspend = true;
    }
    gmk::GmkBattleChallenge::suspend(suspend);
    m_operate = operate && m_state < 200;
    bool pause = BattleGlobal::get()->IsPause(-1);
    if (!pause && next >= 50 && next < 150) {
        float time = m_time + info.m_frameTime;
        float limit = gf::GfGameManager::getBattleArenaMenuInfo()->m_value4;
        m_time = time < limit ? time : limit;
    }
    if (next == state) {
        m_stateFrameTime += info.m_frameTime;
        m_stateTime += info.m_deltaTime;
    } else {
        m_stateFrameTime = 0.0f;
        m_stateTime = 0.0f;
    }
    m_state = next;
    if (m_narrationWait > 0.0f) {
        m_narrationWait -= info.m_deltaTime;
        if (m_narrationWait <= 0.0f) {
            TalkManager::get()->PlayNarrationVoice(TalkManager::NARRATION_TYPE(0x30), 1, 0);
            BattleGlobal::get()->Tutorial(BTL_TUTORIAL_COND(13), 0, nullptr);
            if (m_kind >= 1 && m_kind <= 3) {
                BattleGlobal::get()->Tutorial(BTL_TUTORIAL_COND(m_kind + 0x12), 0, nullptr);
            }
        }
    }
    RetireProc(info);
    if (m_state < 150) {
        unsigned short id = m_bgmId;
        unsigned short current = BattleGlobal::get()->pad_8374[30];
        if (id == 0) {
            if (current != 0) {
                m_bgmId = current;
                goto bgm_done;
            }
            CharacterManager::get()->SetupBGM(false, false);
            id = BattleGlobal::get()->m_bgmID;
            m_bgmId = id;
            current = id;
        }
        if (m_bgmId != 0 && current == 0) {
            BattleGlobal::get()->SetBGM(id);
        }
    }
bgm_done:
    if (m_telopContext != nullptr && m_telopContext->isTerm()) {
        if (m_telopContext != nullptr) {
            m_telopContext->release();
            m_telopContext = nullptr;
        }
    }
}

bool ChallengeBattleManager::CheckChallengeFailure() const {
    if (m_failed != 0) {
        return true;
    }
    if (BattleGlobal::get()->IsPause(-1)) {
        return false;
    }
    if (BattleGlobal::get()->m_uniteComboCamera || BattleGlobal::get()->pad_bit12 ||
        BattleGlobal::get()->m_elementalCombo.m_camera || SpAttackManager::get()->m_camera) {
        return false;
    }
    if (ChainAttackManager::get()->IsProc(false)) {
        return false;
    }
    if (BattleGlobal::get()->IsGameOver()) {
        m_failed = true;
        return true;
    }
    if (m_timeUp != 0) {
        return false;
    }
    float limit = gf::GfGameManager::getBattleArenaMenuInfo()->m_value4;
    if (m_time >= limit) {
        m_failed = true;
        m_timeUp = true;
        return true;
    }
    return false;
}

bool ChallengeBattleManager::IsWaveFinished() const {
    return gmk::GmkBattleChallenge::sm_battleStatus.m_isEnd;
}

void ChallengeBattleManager::DropLoseEtherCube() {
    if (gf::GfGameManager::getBattleArenaMenuInfo()->m_ratios[1] <= 0.0f) {
        return;
    }
    BattleCharacter* character = CharacterManager::get()->GetControlCharacter();
    if (character == nullptr) {
        return;
    }
    const CharacterParameter* param = character->GetCharacterParameterConst(true);
    if (param == nullptr) {
        return;
    }
    mm::Vec3 pos = character->m_pos;
    pos.y += param->m_dispHeight;
    float angle = (ml::mtRandf1() - 0.5f) * 6.2831855f;
    float range = ml::mtRandf1() * 3.14159274f;
    range = fminf(fmaxf(range, 5.23598766f), 3.14159274f);
    gf::GfFobjDropitem::EmitInfo info;
    info.m_pos = pos;
    info.m_items.reserve(1);
    info.m_angle = angle;
    info.m_angleRange = range;
    gf::GfDropitemInfo item;
    item.m_itemId = 0;
    item.m_count = 10;
    item.m_weight = 100;
    item.m_gold = 0;
    item.m_etherCube = 10;
    item.m_setupValue = 0.0f;
    info.m_items.push_back(item);
    gf::GfFobjDropitem::emitDropitems(info);
}

bool ChallengeBattleManager::IsResult() const {
    return m_state > 149;
}

bool ChallengeBattleManager::IsExit() const {
    return m_state > 199;
}

void ChallengeBattleManager::RetireProc(const fw::UpdateInfo&) {
    int step = m_retireStep;
    switch (step) {
    case 0:
        if (m_state >= 50 && m_state < 150 && (fw::PadManager::getControlPadData(0).m_down & 0x200)) {
            BattleCharacter* character = CharacterManager::get()->GetControlCharacter();
            if ((character != nullptr && character->IsBattle()) || DataManager::get()->IsExistRequestPermit() ||
                BattleGlobal::get()->m_uniteComboCamera || BattleGlobal::get()->pad_bit12 ||
                BattleGlobal::get()->m_elementalCombo.m_camera || SpAttackManager::get()->m_camera ||
                BladeChangeManager::get()->IsProcDisableCancel(reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) ||
                BladeChangeManager::get()->IsProcKakusei() || BattleGlobal::get()->IsPause(-1)) {
                BattleGlobal::get()->PlayErrorSE();
            } else {
                BattleGlobal::get()->SetPause(7, true);
                step = 1;
                gf::GfMenuManager::openCommonWindow(290);
            }
        }
        break;
    case 1:
        if (!(m_state >= 50 && m_state < 150)) {
            gf::GfMenuManager::closeCommonWindow();
        } else {
            if (gf::GfMenuManager::isOpenCommonWindow()) {
                break;
            }
            switch ((unsigned short)gf::GfMenuManager::getCommonWindowResult()) {
            case 0:
                m_retireResult = 3;
                m_state = 153;
                break;
            case 2:
                m_retireResult = 2;
                m_state = 153;
                break;
            }
        }
        BattleGlobal::get()->SetPause(7, false);
        step = 0;
        break;
    }
    m_retireStep = step;
}

void ChallengeBattleManager::SetBGMID(unsigned int value) {
    if (m_state != 0) {
        m_bgmId = value;
    }
}

void ChallengeBattleManager::AddScoreByID(int id, BattleCharacter* character) {
    if (m_state == 0) {
        return;
    }
    AddScore((unsigned short)Bdat::getValCheck(gf::GfDataBdat::getFP(gf::BDAT_BTL_ChBtlScore), "Score", id, 2), false);
    if (character != nullptr) {
        character->DropEtherCubeByScoreID(id);
    }
}

void ChallengeBattleManager::AddScore(int score, bool always) {
    if (m_state == 0) {
        return;
    }
    bool enable = !(m_kind >= 2 && m_kind <= 3) || always;
    if (score != 0 && enable) {
        gf::SCOM_ADD_SCORE::create(score);
    }
}

void ChallengeBattleManager::AddEtherCube(int value) {
    if (value != 0 && m_state != 0) {
        gf::SCOM_ADD_ECUBE::create(value);
    }
}

float ChallengeBattleManager::GetDropEtherCubeRate() const {
    return BattleGlobal::get()->pad_5c50;
}

float ChallengeBattleManager::GetWinWalkRestTime(bool& flag) const {
    if (m_state != 160) {
        flag = false;
        return -1.0f;
    }
    float limit = BtlSystemBalanceAccess::get()->pad_120;
    float rest = limit - m_stateTime;
    bool low;
    if (rest <= 0.0f) {
        rest = 0.0f;
        low = true;
    } else if (rest >= limit) {
        rest = limit;
        low = false;
    } else {
        low = rest / limit < 0.3f;
    }
    flag = rest <= 5.0f || low;
    return rest;
}

bool ChallengeBattleManager::IsRetryProc() const {
    if (m_state == 201 && gf::GfGameManager::isFadeout()) {
        return true;
    }
    return false;
}

bool ChallengeBattleManager::IsWaveInterval() const {
    return m_state >= 100 && m_state < 150;
}

bool ChallengeBattleManager::IsEnableAutoHeal() const {
    if (m_state == 0) {
        return false;
    }
    if (m_kind == 3) {
        return !CharacterManager::get()->IsExistBattleEnemy(nullptr, reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1), false);
    }
    return IsWaveInterval();
}

bool ChallengeBattleManager::IsWin() const {
    return m_state >= 157 && m_state < 162;
}

bool ChallengeBattleManager::IsEnableOperate() const {
    if (m_state == 0) {
        return true;
    }
    return m_operate != 0;
}

bool ChallengeBattleManager::IsEnableEnemyBattle() const {
    if (!IsProc()) {
        return true;
    }
    bool result = false;
    if (!(m_state < 50)) {
        if (!IsResult()) {
            result = true;
        }
    }
    return result;
}

bool ChallengeBattleManager::IsEnableReturnHome() const {
    if (m_state == 0) {
        return true;
    }
    return m_kind == 3;
}

bool ChallengeBattleManager::IsChallengeTimeWarning() const {
    return gf::GfGameManager::getBattleArenaMenuInfo()->m_value4 - m_time <= 300.0f;
}

}  // namespace btl
