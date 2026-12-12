#include "classes/gf/GfGameScene.h"
#include "classes/gf/GfGameScene.h"
#include "gf/GfGameUtil.h"
#include "mm/mtl/Bitflag.h"
#include "classes/gf/GfGameScene.h"
#include "gf/GfObjAcc.h"
#include "gf/GfDataParty.h"
#include "gf/GfDataAchievement.h"
#include "classes/gf/GfFieldBgm.h"
#include "classes/gf/SCOM_FIELD_VOICE.h"
#include "classes/gf/GfGameScene.h"
#include "classes/gf/GfFieldBgm.h"
#include "classes/gf/GfAllocator.h"
#include "classes/gf/GfAssetManager.h"
#include "classes/gf/GfAppendWire.h"
#include "gf/GfSetupParam.h"
#include "classes/gf/GfGameManager.h"
#include "classes/gf/GfGameParty.h"
#include "classes/gf/GfGameState.h"
#include "classes/gf/GfManager.h"
#include "classes/gf/GfPause.h"
#include "classes/gf/GfPlayComResetBlade.h"
#include "classes/gf/GfGameFlag.h"
#include "classes/gf/GfObjProperty.h"
#include "classes/gf/SCOM_FIELD_VOICE.h"
#include "gf/GfDataAchievement.h"
#include "gf/GfDataBlade.h"
#include "gf/GfDataParty.h"
#include "gf/GfDataShop.h"
#include "gf/GfGameUtil.h"
#include "gf/GfGameUtilNanakoori.h"
#include "gf/GfObjAcc.h"
#include "gf/GfObjUtil.h"
#include "gf/GfSelectBlade.h"
#include "gf/GfTargetProperty.h"
#include "classes/gf/GfEvent.h"
#include "gf/GfPartySelect.h"
#include "classes/gf/DataParamAcc.h"
#include "classes/gf/GfObjSetup.h"
#include "gf/GfDataEnemy.h"
#include "classes/gf/GfGameRide.h"
#include "classes/gf/GfSound.h"
#include "classes/gf/GfSlowAttack.h"
#include "classes/gf/GfTrinityAttack.h"
#include "classes/gf/GfPlayComEventFade.h"
#include "string.h"
#include "math.h"
#include <algorithm>
#include "classes/gf/GfMenuObjExpGet.h"
#include "classes/gf/GfGameObj.h"
#include "classes/gf/GfObj.h"
#include "gf/MsgObjectHealHp.h"
#include "gf/MsgObjectSetHp.h"
#include "classes/gf/GfObjManager.h"
#include "classes/gf/GfObjSetupEnemy.h"
#include "classes/fw/MessageObject.h"
#include "gf/MapjumpCallbackInfo.h"
#include "classes/gf/SCOM_ZONE.h"
#include "classes/gf/GfWeapon.h"
#include "classes/gf/SCOM_HOMURI_PARTS.h"
#include "gf/GfEquipUtil.h"
#include "gf/SDataDriver.h"
#include "gf/GfDataDriver.h"
#include "gf/GfItemUtil.h"
#include "classes/gf/GfGameTarget.h"
#include "classes/gf/GfArtsMovie.h"
#include "classes/gf/GfChainAttack.h"
#include "gf/GfUtil.h"
#include "fw/Transform.h"
#include "classes/fw/CameraManager.h"
#include "classes/fw/SoundManager.h"
#include "mm/Mat44.h"
#include "classes/fw/EffectManager.h"
#include "effect/SendParam.h"
#include "classes/gf/GfGameEvent.h"
#include "classes/gf/GfGameArena.h"
#include "classes/gf/GfSequentialPlay.h"
#include "classes/gf/GfPlayComQuestCompleteUI.h"
#include "classes/gf/GfPlayComGmkTutorialSeq.h"
#include "gf/QuestListAcc.h"
#include "classes/gf/GfQuestManager.h"
#include "fw/UpdateInfo.h"
#include "btl/Utility.h"
#include "classes/gf/GfLayerPause.h"
#include "classes/gf/GfItemBox.h"
#include "classes/gf/GfGameInsideBattleLock.h"
#include "classes/gf/GfPlayComWaitBattleEnd.h"
#include "gf/GfPouchUtil.h"
#include "classes/gf/SCOM_ACHIEV_INC.h"
#include "gf/MsgObjectDamage.h"
#include "gf/MsgUnk_100003A.h"
#include "gf/MsgUnk_100005A.h"
#include "gf/GfReqCommand.h"
#include "classes/gf/GfReqManager.h"
#include "gf/GfReqParam.h"
#include "gf/GfPlayFactory.h"
#include "classes/gf/GfMountManager.h"
#include "classes/gf/GfBdatItem.h"
#include "classes/gf/GfGameCond.h"
#include "classes/gf/SCOM_POPUP.h"
#include "classes/gf/GfQuestTarget.h"
#include "gf/GfDataUtil.h"
#include "classes/gf/GfComPropertyPc.h"
#include "classes/gf/GfFieldGimmick.h"
#include "gf/GfEnvProperty.h"
#include "fw/ColiDamage.h"
#include "classes/gf/GfObjSetupDriver.h"
#include "gf/GfObjInfo.h"
#include "gf/SDataBlade.h"
#include "gf/GfDataItem.h"
#include "gf/GfQuestUtil.h"
#include "classes/gf/GfBdatChrEnArrange.h"
#include "classes/gf/GfComAsm.h"
#include "classes/gf/GfComCollider.h"
#include "classes/fw/ColiObject.h"
#include "classes/gf/GfAppendHandles.h"
#include "classes/gf/GfInfo.h"
#include "classes/gf/SCOM_OBJ_ALPHA.h"
#include "classes/gf/SCOM_OBJ_VFADE.h"
#include "classes/gf/SCOM_OBJ_WARP_POS.h"
#include "classes/gf/SCOM_BC_PARTICLE.h"
#include "gf/AchievQuest.h"
#include "gf/GfDataQuest.h"
#include "gf/GfQuestInfo.h"
#include "gf/GfQuestTask.h"
#include "gf/QuestTaskParam.h"
#include "gf/FileStaticVec3.h"   // Switch 2: these units construct its two constants

namespace gf {

namespace _gfgsc {
bool isPartyMemberGetFieldDamage(unsigned int index) {
    GfObj* obj = GfObjUtil::getObj(GfGameParty::getHandleMover(index));
    if (obj == nullptr) {
        return false;
    }
    if (GfComPropertyPc* property = obj->getComponent<GfComPropertyPc>(gf::GFCOM_SLOT_PROPERTY)) {
        if (const GfEnvProperty* env = property->m_env.get()) {
            if ((env->m_flags & 1) != 0 && env->m_water.m_damageId != fw::COLI_INVALID_DAMAGE_ID) {
                return true;
            }
        }
    }
    GfFieldGimmick* gimmick = GfFieldGimmick::get();
    if (gimmick != nullptr && gimmick->m_dmgPhantomMgr.isGobInstInsideDmgPhantom(obj->m_handle)) {
        return true;
    }
    return false;
}
}  // namespace _gfgsc

void GfGameScene::setPlayerStopFlag(PLSTOP flag, bool stop) {
    m_playerStopQueue.push_back(flag | (stop ? 0x80 : 0));
}

bool GfGameScene::isPlayerStopFlag(PLSTOP flag) {
    return m_playerStopFlag.test(flag);
}

void GfGameScene::EvtPlayerStop::setPlayerStop(bool stop) {
    if (GfManager::isExecModeThater()) {
        return;
    }
    if (stop) {
        if (m_state != 1) {
            m_scene->setPlayerStopFlag(m_type, true);
            m_state = 1;
        }
    } else {
        if (m_scene->isPlayerStopFlag(m_type)) {
            m_scene->setPlayerStopFlag(m_type, false);
            GfGameManager::setGmkTutorialMoverOK(false);
        }
        m_state = 0;
    }
}

void GfGameScene::BattleAchievement::addDamage(GF_OBJ_HANDLE* handle, const MsgObjectNotifyDamage& msg) {
    switch (GfObjUtil::getObjType(handle)) {
    case 5: {
        unsigned int party = GfObjUtil::getPartyID(msg.m_handle);
        if (party != 0xFFFFFFFF) {
            GF_OBJ_HANDLE* blade = GfGameParty::getHandleBlade(party, -1);
            if (blade != reinterpret_cast<GF_OBJ_HANDLE*>(-1)) {
                SCOM_ACHIEV_INC::createDamageMax(blade, msg.m_damage->m_damage);
            }
        }
        SCOM_ACHIEV_INC::createDamageAdd(msg.m_handle, msg.m_damage->m_damage);
        if (msg.m_damage->m_attackFlags & 2) {
            SCOM_ACHIEV_INC::createCriticalHit(msg.m_handle);
        }
        break;
    }
    case 3:
        SCOM_ACHIEV_INC::createDamageGet(handle, msg.m_damage->m_damage);
        if (msg.m_damage->m_attackFlags & 2) {
            SCOM_ACHIEV_INC::createCriticalGet(handle);
        }
        break;
    default:
        return;
    }
    m_damageCount++;
}

GfGameScene::~GfGameScene() {}

void GfGameScene::build(const GfSetupParam& param) {
#line 461
    new (getAllocator(ALLOCATOR(1)), GF_NEW_FILE, GF_NEW_LINE, 8) GfGameScene(param);
}

void GfGameScene::destroy() {
    GfGameScene* scene = get();
    if (GfSound* sound = GfSound::get()) {
        sound->releaseCategoryHandle(scene->m_seCategoryHandles[0]);
        sound->releaseCategoryHandle(scene->m_seCategoryHandles[1]);
        sound->releaseCategoryHandle(scene->m_seCategoryHandles[2]);
    }
    GfSlowAttack::destroy();
    GfTrinityAttack::destroy();
    scene->m_alive = false;
    delete scene;
}

bool GfGameScene::isPlayerSwimOnCloud() {
    GfObjProperty* property = GfObjUtil::getProperty(GfGameManager::getControlMover());
    return property != nullptr && property->m_target->m_state == 2;
}

bool GfGameScene::isPlayerWalkAndRun() {
    GfObjProperty* property = GfObjUtil::getProperty(GfGameManager::getControlMover());
    return property != nullptr && property->m_target->m_state == 0;
}

bool GfGameScene::isPlayEvent() const {
    return m_playEvent;
}

bool GfGameScene::isMaskMainMenu() const {
    return m_maskMainMenu;
}

bool GfGameScene::isMoverGetFieldDamage() const {
    return _gfgsc::isPartyMemberGetFieldDamage(0);
}

void GfGameScene::setEventPlayerStop(bool stop) {
    m_eventPlayerStop.setPlayerStop(stop);
}

void GfGameScene::setResetBladePlayerStop(bool stop) {
    m_resetBladePlayerStop.setPlayerStop(stop);
}

void GfGameScene::setArenaPlayerStop(bool stop) {
    m_gimmickPlayerStop.setPlayerStop(stop);
}

void GfGameScene::setEraseQuestEnemyForEventStart(QuestID quest) {
    mm::mtl::FixedList<GF_OBJ_HANDLE*, 1024>* list = GfGameObj::getList(5);
    for (mm::mtl::FixedList<GF_OBJ_HANDLE*, 1024>::iterator it = list->begin(); it != list->end(); ++it) {
        DataParamAcc acc(*it);
        if (acc.getHp() == 0) {
            if (m_eraseQuestEnemies.size() != m_eraseQuestEnemies.capacity()) {
                m_eraseQuestEnemies.push_back(*it);
            }
        } else if (!quest.empty() && GfQuestTarget::getIconType(*it, quest) != 0) {
            if (m_eraseQuestEnemies.size() != m_eraseQuestEnemies.capacity()) {
                m_eraseQuestEnemies.push_back(*it);
            }
        }
    }
    m_forceBossBattleBgm = true;
}

bool GfGameScene::isControlFree() const {
    if (GfGameState::getState() == static_cast<GF_STATE>(3) && GfGameManager::getState() == static_cast<GF_STATE>(3) &&
        m_playerPause == 0) {
        return GfGameState::getStateReserve() == static_cast<GF_STATE>(3);
    }
    return false;
}

void GfGameScene::setHomuriWeaponExtraMesh(bool flag, float value) {
    if (GfGameManager::isClearGame()) {
        unsigned int party = GfGameParty::getPartyId(3, 1);
        if (party != 0xFFFFFFFF) {
            DataParamAcc acc(GfGameParty::getHandleBlade(party, -1));
            if (acc.isValid() && acc.getBdatId() == 1003) {
                SCOM_HOMURI_PARTS::create(party, flag, value);
            }
        }
    }
}

bool GfGameScene::isEnableFieldBladeChange() const {
    if (m_fieldBladeChangeTime >= 0.5f && GfGameManager::isEnableOpenMainMenu()) {
        return GfGameManager::isControlFree();
    }
    return false;
}

bool GfGameScene::requestFieldBladeChange() {
    if (!isEnableFieldBladeChange()) {
        return false;
    }
    GF_OBJ_HANDLE* leader = GfGameManager::getPartyLeaderDriver();
    unsigned int partyId = GfGameParty::getPartyId(leader);
    if (partyId > 2) {
        return false;
    }
    DataParamAcc acc(leader);
    int setId = acc.getBladeSet(false);
    mm::mtl::FixedVector<unsigned short, 3> blades;
    for (int i = 0; i < 3; i++) {
        unsigned short blade = acc.getBlade(i, false);
        if (blade == 1001 && GfDataBlade::isHikariCurrent() && GfDataBlade::isActivateParty(1002)) {
            if (acc.getBladeSet(false) == 3) {
                setId = i;
            }
            blade = 1002;
        }
        blades.push_back(blade);
    }
    for (int i = 0; i < 3; i++) {
        setId = static_cast<unsigned int>(setId + 1) >= 3 ? 0 : setId + 1;
        unsigned short blade = blades[setId];
        if (blade != 0 && blade != 1003 && !GfDataBlade::isDisableHomuraHikari(blade) &&
            !GfDataBlade::isDummyBlade(blade)) {
            unsigned int driver = acc.isValid() && acc.getObjType() == 3 ? acc.getBdatId() : 0;
            GfPlayFactory::createResetBladeForBladeSwitch(partyId, GfDataDriver::getSetIdByBlade(driver, blade));
            return true;
        }
    }
    return false;
}

// whether party driver index stands out of battle with a battle start blade set other than its current one
// (GfGameManager::isEnableFieldAccess and update ask)
bool GfGameScene::isNeedFieldBladeChange(unsigned int index) const {
    if ((GfGameInsideBattleLock::get() != nullptr && GfGameInsideBattleLock::get()->m_hasLock) || GfManager::isDestroyNow() ||
        (GfGameManager::isEvent(false) && GfPlayComWaitBattleEnd::s_activate <= 0)) {
        return false;
    }
    GfObjAcc acc(GfGameParty::getHandleDriver(index, static_cast<PTPOS>(0)));
    if (!acc.isBattle()) {
        int setId = GfSelectBlade::getStartBattleSetId(index);
        if (setId >= 0) {
            DataParamAcc driver(GfGameParty::getHandleDriver(index, static_cast<PTPOS>(0)));
            if (setId != driver.getBladeSet(false)) {
                return true;
            }
        }
    }
    return false;
}

void GfGameScene::checkFieldBladeChange() {
    if (GfManager::isDestroyNow() || GfGameManager::isBattle() || GfGameManager::isGameOver() ||
        GfGameManager::isPlayerDeadSequence()) {
        return;
    }
    for (unsigned int i = 0; i < 3; i++) {
        GfObjAcc acc(GfGameParty::getHandleDriver(i, static_cast<PTPOS>(0)));
        if (acc.isBattle()) {
            continue;
        }
        DataParamAcc param(acc.getHandle());
        if (param.getHp() == 0) {
            continue;
        }
        int setId = GfSelectBlade::getStartBattleSetId(i);
        if (setId >= 0) {
            DataParamAcc driver(GfGameParty::getHandleDriver(i, static_cast<PTPOS>(0)));
            if (setId != driver.getBladeSet(false)) {
                if (isEnableRideCondition(i)) {
                    GfPlayFactory::createResetBladeForBattleEnd(i, setId, false);
                }
                continue;
            }
        }
        m_partyBattleStartCount[i] = 0;
    }
}

bool GfGameScene::isEnableRideCondition(unsigned int id) const {
    if (id != 0) {
        return true;
    }
    if (GfGameRide::testRideOn()) {
        return false;
    }
    if (GfGameManager::isPlayerDeadSequence()) {
        return false;
    }
    GfObjAcc acc(GfGameManager::getPartyLeaderDriver());
    if (acc.isBattle()) {
        return false;
    }
    if (acc.getPartyID() != 0) {
        return true;
    }
    if (!GfDataParty::isRideChar(acc.getDriverId())) {
        return true;
    }
    if (m_partyStates[0].m_count < 3) {
        return false;
    }
    if (GfLayerPause::isLayerPause(4)) {
        return false;
    }
    return m_partyStates[0].m_state != 2;
}

void GfGameScene::checkFieldBladeChangeForRide() {
    if ((GfGameInsideBattleLock::get() != nullptr && GfGameInsideBattleLock::get()->m_hasLock) || GfManager::isDestroyNow() ||
        GfGameManager::isGameOver() || GfGameManager::isPlayerDeadSequence() || GfGameRide::testRideOn()) {
        m_rideActive = false;
        return;
    }
    bool ride = false;
    int setId = GfSelectBlade::getStartBattleSetId(0);
    if (setId >= 0) {
        DataParamAcc acc(GfGameParty::getHandleDriver(0, static_cast<PTPOS>(0)));
        if (GfDataParty::isRideChar(acc.isValid() && acc.getObjType() == 3 ? acc.getBdatId() : 0)) {
            ride = GfDataParty::isRideChar(
                GfDataDriver::getBlade(acc.isValid() && acc.getObjType() == 3 ? acc.getBdatId() : 0, setId));
        }
    }
    if (!m_rideActive && ride) {
        m_rideActive = true;
    } else if (m_rideActive && !ride) {
        m_rideActive = false;
    }
}

void GfGameScene::setForceBossBattleBgm(bool force) {
    m_forceBossBattleBgm = force;
}

bool GfGameScene::isForceBossBattleBgm() const {
    return m_forceBossBattleBgm;
}

void GfGameScene::setForceEventBgm(float time) {
    m_forceEventBgm = time;
}

bool GfGameScene::isForceEventBgm() const {
    return m_forceEventBgm > 0.0f;
}

bool GfGameScene::isPlayerTalkForce() {
    return m_playerTalkForce[0] || m_playerTalkForce[1];
}

void GfGameScene::setPlayerTalkForce(bool force) {
    m_playerTalkForce[0] = force;
}

void GfGameScene::refreshGimmickFlag() {}

void GfGameScene::setAutoBattle(bool flag) {
    m_autoBattle = flag;
}

bool GfGameScene::isRide(unsigned int id) const {
    if (id == 0xFFFFFFFF) {
        return false;
    }
    GfObjAcc acc(GfGameParty::getHandleDriver(id, static_cast<PTPOS>(0)));
    return GfDataParty::isNiaByakko(id) && !acc.isBattle();
}

bool GfGameScene::isRideObj(GF_OBJ_HANDLE* handle) const {
    GfObjAcc acc(handle);
    if (acc.getPartyID() == 0xFFFFFFFF) {
        return false;
    }
    return GfDataParty::isRideChar(acc.getBdatId());
}

bool GfGameScene::isRideParty(unsigned int id) const {
    return GfDataParty::isNiaByakko(id);
}

unsigned int GfGameScene::createPlayerPause() {
    unsigned int bit = 1;
    for (unsigned int i = 0; i < 32; i++, bit <<= 1) {
        if ((m_playerPause & bit) == 0) {
            m_playerPause |= bit;
            return i;
        }
    }
    return 0xFFFFFFFF;
}

void GfGameScene::destroyPlayerPause(unsigned int pause) {
    m_playerPause &= ~(1 << pause);
}

bool GfGameScene::isPlayerPause() const {
    if (GfGameManager::getState() == static_cast<GF_STATE>(3)) {
        return m_playerPause != 0;
    }
    return true;
}

bool GfGameScene::isPlayerPauseForBattle() const {
    if (GfGameManager::getState() == static_cast<GF_STATE>(3) || GfGameManager::getState() == static_cast<GF_STATE>(24)) {
        return m_playerPause != 0;
    }
    return true;
}

void GfGameScene::setDeadType(GfPlayerDead type) {
    m_deadType = type;
}

GfPlayerDead GfGameScene::getDeadType() {
    return m_deadType;
}

void GfGameScene::setDamageCharacter(GF_OBJ_HANDLE* handle) {
    for (DamageCharacter& character : m_damageCharacters) {
        if (character.m_handle == handle) {
            character.m_time = 0;
            return;
        }
    }
}

void GfGameScene::destroyDriverAppendModelControl(GF_OBJ_HANDLE* handle) {
    mm::mtl::FixedList<GfAppendWire*, 8>::iterator it = m_appendWires.find_if(
        [handle](GfAppendWire* wire) { return wire->m_wire == handle || wire->m_owner == handle; });
    if (it != m_appendWires.end()) {
        delete *it;
        m_appendWires.erase(it);
    }
}

void GfGameScene::enterExtraControlForHanaJS(GF_OBJ_HANDLE* handle) {
    if (m_hanaJSObjs.size() == m_hanaJSObjs.capacity()) {
        return;
    }
    GfObjAcc acc(handle);
    if (acc.getBdatId() != 1005) {
        return;
    }
    GfObjSetup* setup = GfObjUtil::getObjSetup(handle);
    if (setup == nullptr) {
        return;
    }
    bool skip = false;
    switch (setup->m_createType) {
    case GF_CREATE_TYPE_EVENT:
    case GF_CREATE_TYPE_EVENT_CS:
    case GF_CREATE_TYPE_EVENT_MODEL:
        skip = true;
        break;
    default:
        break;
    }
    if (skip) {
        return;
    }
    m_hanaJSObjs.push_back(handle);
}

void GfGameScene::createDriverAppendModelControl(GF_OBJ_HANDLE* handle) {
    GfObjAcc acc(handle);
    if (!acc.isValidModel()) {
        return;
    }
    GF_OBJ_HANDLE* owner = GfMountManager::getHandle(handle, static_cast<GFATTACH>(2), static_cast<OPTMNT>(2));
    if (GfObjUtil::getObjType(owner) != 3) {
        return;
    }
#line 1342
    m_appendWires.push_back(new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfAppendWire(owner, handle));
}

GfAppendWire* GfGameScene::getAppendControl(GF_OBJ_HANDLE* handle) {
    // Switch 2 walks with std::find_if (the found path compares the iterator to end() again and reloads *it)
    mm::mtl::FixedList<GfAppendWire*, 8>::iterator it = std::find_if(
        m_appendWires.begin(), m_appendWires.end(),
        [handle](GfAppendWire* wire) { return wire->m_wire == handle || wire->m_owner == handle; });
    if (it == m_appendWires.end()) {
        return nullptr;
    }
    return *it;
}

void GfGameScene::saveBattleHpForEnemy(GF_OBJ_HANDLE* handle) {
    if (!GfGameManager::isScenarioGame()) {
        return;
    }
    DataParamAcc acc(handle);
    GfObjSetup* setup = GfObjUtil::getObjSetup(handle);
    bool skip = false;
    if (setup != nullptr) {
        switch (setup->m_createType) {
        case GF_CREATE_TYPE_EVENT:
        case GF_CREATE_TYPE_EVENT_CS:
        case GF_CREATE_TYPE_EVENT_MODEL:
            skip = true;
            break;
        default:
            break;
        }
    }
    if (!skip) {
        unsigned int hp = acc.getHp();
        if (hp != 0) {
            unsigned int type = GfDataEnemy::getSavedHpType(acc.isValid() ? acc.getBdatId() : 0);
            if (type >= 1 && type <= 3) {
                GfDataEnemy::setSavedHp(type, hp);
            }
        }
    }
}

const mm::Vec3& GfGameScene::getEnableSavePos() const {
    int i = 0;
    for (;;) {
        if (i < 7) {
            if (m_savePos[i++].m_enable) {
                break;
            }
        } else {
            return GfGameManager::getControlMoverPosition();
        }
    }
    return m_savePos[i].m_pos;
}

bool GfGameScene::isDisableJumpForRide() const {
    if (m_frameCount690 < 30) {
        return true;
    }
    if (!m_rideActive) {
        return false;
    }
    GfObjAcc acc(GfGameParty::getHandleDriver(0, static_cast<PTPOS>(0)));
    if (isBattle() && !acc.isBattle() && m_partyStates[0].m_state != 2) {
        return false;
    }
    return m_rideActive;
}

bool GfGameScene::isFullScreenMenuAfter() const {
    return m_frameCount690 < 30;
}

namespace _gfgsc {
// whether blade 1001 (Homura) needs its blade reset: it is being rebuilt, or the game condition of its alternate
// model holds while it does not show that model; never while GfGameManager forces normal Homura (a file inline: the
// original inlines a helper here, as the false block it shares shows; the name is not the original's)
static inline bool isNeedResetHomura() {
    if (GfGameManager::isChangeNormalHomuraForce(1001)) {
        return false;
    }
    GfObjAcc acc(GfGameParty::getHandleBladeByBdatID(1001));
    if (!acc.isRebuild()) {
        if (!GfGameCond::isGameCond(GfDataBlade::getSDataBlade(1001)->m_modelCondition) ||
            GfGameUtil::isCondBladeModel(1001)) {
            return false;
        }
    }
    return true;
}
}  // namespace _gfgsc

bool GfGameScene::isNeedResetBladeForBattleEndForMenuOpen() const {
    if (GfGameManager::isGameTypeIra()) {
        return GfGameParty::isNeedResetBladeForIra();
    }
    for (unsigned int i = 0; i < 3; i++) {
        int setId = GfSelectBlade::getStartBattleSetId(i);
        if (setId >= 0) {
            DataParamAcc driver(GfGameParty::getHandleDriver(i, static_cast<PTPOS>(0)));
            if (setId != driver.getBladeSet(false)) {
                return true;
            }
        }
    }
    if (_gfgsc::isNeedResetHomura()) {
        return true;
    }
    return false;
}

bool GfGameScene::isNeedResetBladeForBattleEndForBattleEnd() const {
    if (isNeedResetBladeForBattleEndForMenuOpen()) {
        return true;
    }
    for (unsigned int i = 0; i < 3; i++) {
        bool homura;  // Rex (driver 1) with blade 1003
        if (GfGameParty::getDriverBdatId(i, static_cast<PTPOS>(0)) == 1) {
            homura = GfDataDriver::getBlade(1, -1) == 1003;
        } else {
            continue;
        }
        if (homura) {
            return true;
        }
    }
    return false;
}

bool GfGameScene::isBattle() const {
    GfGameScene* scene = get();
    return scene != nullptr && scene->m_battle;
}

bool GfGameScene::isOpenPreciousMenu() const {
    return m_value698 < 2;
}

bool GfGameScene::isResetBladePlay() const {
    return GfPlayComResetBlade::isPlaying(0) || GfPlayComResetBlade::isPlaying(1) || GfPlayComResetBlade::isPlaying(2);
}

void GfGameScene::eventAfterScriptEvent(const char* name) {
    if (strstr(name, "aoc_tut24") != nullptr || strstr(name, "aoc_tut04") != nullptr ||
        strstr(name, "aoc_tut10") != nullptr) {
        m_tutorialPlayerControl = true;
    }
}

void GfGameScene::eventTutorialSequence() {
    if (m_tutorialPlayerControl) {
        m_tutorialPlayerControl = false;
        GfEvent::callPlayerControl(GEV(15));
    }
}

bool GfGameScene::isSepiaFilter() const {
    return m_value68C != 0;
}

void GfGameScene::setIraBoneMount(GF_OBJ_HANDLE* handle, GF_OBJ_HANDLE* target, bool flag, IRA_MOUNT kind) {
    if (flag) {
        GfObjAcc acc(handle);
        GfObjAcc targetAcc(target);
        bool match = false;
        int value = 2;
        if (acc.getDriverId() == 0x13) {
            match = targetAcc.getDriverId() == 0x19;
            if (kind == 1 && match) {
                value = 0;
            }
        }
        AppendRecord record;
        record.m_handle = handle;
        record.m_target = target;
        record.m_kind = kind;
        record.m_flag = match;
        record.m_value18 = value;
        m_appendRecords.push_back(record);
    } else {
        for (AppendRecord* it = m_appendRecords.begin(); it != m_appendRecords.end(); ++it) {
            if (it->m_handle == handle && it->m_kind == kind) {
                m_appendRecords.erase(it);
                break;
            }
        }
    }
    GfAppendHandles* handles = GfMountManager::getAppendHandles(target, GFATTACH(0));
    if (handles == nullptr) {
        return;
    }
    MsgUnk_100005A msg(flag);
    switch (kind) {
    case 0:
    case 1: {
        GfObj* obj = GfObjUtil::getObj(handles->getObjHandles()[kind]);
        if (obj == nullptr) {
            obj = GfObjUtil::getObj(handles->getObjHandles()[kind != 1]);
        }
        if (obj != nullptr) {
            static_cast<fw::MessageObject*>(obj)->recieveMessage(obj, msg);
        }
        break;
    }
    case 2:
        for (int i = 0; i < 10; i++) {
            if (GfObj* obj = GfObjUtil::getObj(handles->getObjHandles()[i])) {
                static_cast<fw::MessageObject*>(obj)->recieveMessage(obj, msg);
            }
        }
        break;
    }
}

void GfGameScene::applyMapjumpForStart(const MapjumpCallbackInfo&) {
    for (unsigned int i = 0; i < 3; i++) {
        GF_OBJ_HANDLE* handle = GfGameParty::getHandleDriver(i, static_cast<PTPOS>(0));
        if (handle != reinterpret_cast<GF_OBJ_HANDLE*>(-1)) {
            DataParamAcc acc(handle);
            if (acc.isValid()) {
                if (GfObj* obj = GfObjUtil::getObj(handle)) {
                    MsgObjectHealHp msg(0, 1);
                    msg.m_flags = MsgObjectHealHp::Flags();
                    fw::MessageObject* object = obj;
                    object->recieveMessage(object, msg);
                }
            }
        }
    }
    for (int i = 0; i < 8; i++) {
        m_savePos[i].m_pos = mm::Vec3::zero;
        m_savePos[i].m_enable = false;
    }
}

void GfGameScene::applyMapjumpForEnd(const MapjumpCallbackInfo& info) {
    SCOM_ZONE::create(info.m_mapId);
    if (GfSound* sound = mm::mtl::PtrSingleton<GfSound>::sys()) {
        sound->setCategoryVolume(m_seCategoryHandles[1], static_cast<fw::SoundCategory>(8), 1.0f, 1.0f);
        sound->setCategoryVolume(m_seCategoryHandles[1], static_cast<fw::SoundCategory>(1), 1.0f, 1.0f);
        sound->setCategoryVolume(m_seCategoryHandles[1], static_cast<fw::SoundCategory>(10), 1.0f, 1.0f);
        sound->setCategoryVolume(m_seCategoryHandles[1], static_cast<fw::SoundCategory>(5), 1.0f, 1.0f);
        sound->setCategoryVolume(m_seCategoryHandles[1], static_cast<fw::SoundCategory>(6), 1.0f, 1.0f);
        sound->setCategoryVolume(m_seCategoryHandles[1], static_cast<fw::SoundCategory>(7), 1.0f, 1.0f);
    }
    if (m_flag6A0) {
        m_flag6A0 = false;
        m_flag6A1 = true;
    }
}

void GfGameScene::gevExecBuy(unsigned int, unsigned int, unsigned int shop) {
    if (shop == 39 && GfGameFlag::getLocal(1, 50547) == 0 && GfDataShop::getPrivilegeItem(39) != 0) {
        GfGameFlag::setLocal(1, 50547, 1);
    }
}

void GfGameScene::gevChangeParty() {
    GfSelectBlade::resetStartBattleSetId(0);
    GfSelectBlade::resetStartBattleSetId(1);
    GfSelectBlade::resetStartBattleSetId(2);
}

void GfGameScene::gevHanaCondenser(unsigned int value, bool, unsigned int) {
    fn_7100327570(value);
}

void GfGameScene::gevOrbParam(unsigned int value, unsigned int) {
    fn_7100327570(value);
}

void GfGameScene::gevAcceParam(unsigned int driver, unsigned int) {
    if (!GfGameManager::isFullScreenMenu()) {
        return;
    }
    if (GfManager::isExecModeAdvertize() || GfManager::isExecModeThater()) {
        return;
    }
    if (GfGameManager::getMapID() == 0) {
        return;
    }
    const char* model = GfGameUtil::getDriverModel(driver, false, false);
    mm::mtl::FixStr<64> name;
    name.format("%s%s", model, ".wimdo");
    GF_ASSET_HANDLE* asset = GfObjUtil::getAssetHandle(GfGameParty::getHandleDriverByBdatID(driver));
    if (GfAssetManager::isExistResourceName(asset, name.m_str)) {
        return;
    }
    RQ_SETUP_PARTY party;
    GfGameParty::getCurrentPartyInfo(party);
    GfGameParty::getPartyPosition(party.m_posInfo);
    GfReqCommand::reqChangeParty(party);
}

void GfGameScene::gevChangeGameDifficult() {
    mm::mtl::FixedList<GF_OBJ_HANDLE*, 1024>& list = *GfGameObj::getList(5);
    for (mm::mtl::FixedList<GF_OBJ_HANDLE*, 1024>::iterator it = list.begin(); it != list.end(); ++it) {
        GfGameUtil::refreshEnemyHp(*it);
    }
}

void GfGameScene::gevDriverActivate(unsigned int driver, ActivateType from, ActivateType to) {
    if (from != 0 && to == 0) {
        switch (driver) {
        case 5:
            if (GfDataUtil::isVandammeDead()) {
                GfGameUtil::execDriverDead(5);
            }
            break;
        case 12: {
            unsigned int acce = GfEquipUtil::getEquipDriverAcce(12, 0);
            GfGameUtil::execDriverDead(12);
            if (acce != 0) {
                GfItemUtil::addItemBox(acce, -1);
            }
            GfDataDriver::getSDataDriver(12).m_defaultAcceDone = false;
            break;
        }
        }
    } else if (from == 0 && to != 0) {
        GfGameUtil::execEquipDriverDefaultAcce(driver);
        GfGameUtil::execEquipIraDefaultWpnAcce(driver);
    }
}

void GfGameScene::gevBladeActivate(unsigned int blade, ActivateType from, ActivateType to) {
    if (blade == 1008 && from != 0 && to == 0) {
        if (GfDataUtil::getScenarioFlag() == 3048 && GfDataBlade::getEquipOrbMax(1008) != 0) {
            unsigned int slot = 0;
            do {
                GfEquipUtil::equipBladeOrb(1008, 0, slot, GfItemHandle());
                slot++;
            } while (slot < GfDataBlade::getEquipOrbMax(1008));
        }
    }
    if (from == 0 && to != 0 && !GfDataBlade::isUnselect(blade)) {
        GfGameUtil::execSaveAchievementPopup(blade);
    }
}

void GfGameScene::gevBladeUnselect(unsigned int blade, bool flag) {
    if (!flag && !GfDataBlade::isActivateUnuse(blade)) {
        GfGameUtil::execSaveAchievementPopup(blade);
    }
}

void GfGameScene::gevDriverLevel(unsigned int driver, unsigned int level, unsigned int) {
    GF_OBJ_HANDLE* handle = GfGameParty::getHandleDriverByBdatID(driver);
    if (handle != reinterpret_cast<GF_OBJ_HANDLE*>(-1) && !GfGameManager::isStartGame()) {
        GfMenuObjExpGet::OpenParam param;
        param.m_extra = 0;
        param.m_type = 3;
        param.m_value = level;
        param.m_object = handle;
        GfMenuObjExpGet::open(param);
    }
}

void GfGameScene::gevMapjump(GEV gev, const MapjumpCallbackInfo& info) {
    switch (gev) {
    case 4:
        m_forceStopBattle = false;
        if (info.m_mapId != 0 && info.m_mapId != info.pad_8) {
            m_forceBossBattleBgm = false;
            m_bossBattleBgm = false;
            m_forceEventBgm = 0.0f;
        }
        break;
    case 1:
        applyMapjumpForStart(info);
        break;
    case 7:
        applyMapjumpForEnd(info);
        break;
    }
}

void GfGameScene::gevItemAdd(unsigned int item, int count) {
    if (GfItemUtil::isPrecious(item)) {
        m_ownerBonusDirty = true;
    }
    m_completeQuest = true;
    GfBdatItem* bdat = GfBdatItem::get();
    unsigned int crystals = 0;
    for (unsigned int id = bdat->getCrystalListStart(), end = bdat->getCrystalListEnd(); id < end; id++) {
        crystals += GfItemUtil::getItemBoxCount(id);
    }
    GfGameFlag::setLocal(8, 0x855, crystals < 256 ? crystals : 255);
    if (count > 0) {
        if (GfDataItem::isHomuraCookItem(item)) {
            for (int i = 0; i < count; i++) {
                SCOM_ACHIEV_INC::addTotalCount(70, 1);
                SCOM_ACHIEV_INC::create(70, 1, 0);
            }
        } else if (GfDataItem::isYuohCookItem(item)) {
            for (int i = 0; i < count; i++) {
                SCOM_ACHIEV_INC::addTotalCount(71, 1);
                SCOM_ACHIEV_INC::create(71, 1, 0);
            }
        } else if (GfDataItem::isMusubiCookItem(item)) {
            for (int i = 0; i < count; i++) {
                SCOM_ACHIEV_INC::addTotalCount(72, 1);
                SCOM_ACHIEV_INC::create(72, 1, 0);
            }
        } else if (GfDataItem::isMayItem(item)) {
            for (int i = 0; i < count; i++) {
                SCOM_ACHIEV_INC::addTotalCount(73, 1);
                SCOM_ACHIEV_INC::create(73, 1, 0);
            }
        } else if (GfDataItem::isTukiItem(item)) {
            for (int i = 0; i < count; i++) {
                SCOM_ACHIEV_INC::addTotalCount(74, 1);
                SCOM_ACHIEV_INC::create(74, 1, 0);
            }
        }
    }
    unsigned int max = GfQuestManager::getOrderQuestMax();
    for (unsigned int i = 0; i < max; i++) {
        QuestID quest = GfQuestManager::getOrderQuest(i);
        if (quest.m_id > 5000 && quest.m_id < 6000) {
            GfQuestUtil::applyNeedFollowQuestTask(quest);
        }
    }
    if (GfGameManager::isGameTypeIra()) {
        switch (GfItemUtil::getType(item)) {
        case 6:
        case 14:
            GfGameManager::reqestCraftPopupForIra();
            break;
        }
    }
}

void GfGameScene::gevGameObjEnter(GF_OBJ_HANDLE* handle) {
    GfObjAcc acc(handle);
    switch (acc.getType()) {
    case 13:
        createDriverAppendModelControl(handle);
        break;
    case 6:
        enterExtraControlForHanaJS(handle);
        break;
    case 4: {
        enterExtraControlForHanaJS(handle);
        ActivateType type = GfDataBlade::getBladeActivateType(acc.getBladeId());
        GfEvent::callBladeActivate(acc.getBladeId(), type, type);
        break;
    }
    }
}

void GfGameScene::gevGameObjLeave(GF_OBJ_HANDLE* handle) {
    switch (GfObjUtil::getObjType(handle)) {
    case 4:
    case 6: {
        GF_OBJ_HANDLE** it = std::find(m_hanaJSObjs.begin(), m_hanaJSObjs.end(), handle);
        if (it != m_hanaJSObjs.end()) {
            m_hanaJSObjs.erase(it);
        }
        break;
    }
    case 3: {
        GFOBJ_INFO* info = GfObjManager::getObjInfo(handle);
        if (info != nullptr && info->m_setup != nullptr && info->m_setup->m_type == info->m_obj->m_type &&
            info->m_obj->m_type == 3) {
            GfObjSetupDriver* setup = mm::mtl::rttiCast<GfObjSetupDriver>(info->m_setup);
            if (setup != nullptr && setup->m_partyId != static_cast<unsigned int>(-1)) {
                m_partyBattleStartCount[setup->m_partyId] = 0;
            }
        }
        break;
    }
    case 13:
        destroyDriverAppendModelControl(handle);
        break;
    }
}

void GfGameScene::gevChangeWeather(unsigned int weather, unsigned int arg) {
    int controlFree = GfGameManager::isControlFree();
    if (weather - 3 <= 2 && arg == 0 && controlFree) {
        SCOM_FIELD_VOICE::createBadWeather();
    }
}

void GfGameScene::gevChangeTimeRange(unsigned int range) {
    if (GfGameManager::isControlFree()) {
        if (range == 3) {
            SCOM_FIELD_VOICE::createTime(static_cast<CV_FIELD>(32));
        } else if (range == 0) {
            SCOM_FIELD_VOICE::createTime(static_cast<CV_FIELD>(31));
        }
    }
}

void GfGameScene::gevControllFree(bool) {}

void GfGameScene::gevBattleStart() {
    m_battleAchievement.m_battleStarted = true;
    GfDataAchievement::clearTotalCount(146);
    if (m_forceBossBattleBgm) {
        if (GfGameManager::isExistBossEnemy() || GfFieldBgm::get()->isBossBgmCopied()) {
            m_bossBattleBgm = true;
        } else {
            m_forceBossBattleBgm = false;
        }
    }
    m_forceEventBgm = 0.0f;
}

void GfGameScene::gevBattleEnd() {
    if (!GfGameManager::isPlayerDeadSequence()) {
        for (unsigned int i = 0; i < 3; i++) {
            DataParamAcc acc(GfGameParty::getHandleDriver(i, static_cast<PTPOS>(0)));
            if (acc.isValid() && acc.getHp() == 0) {
                if (GfObj* obj = GfObjUtil::getObj(acc.m_handle)) {
                    MsgObjectHealHp msg(1, 0);
                    msg.m_flags = MsgObjectHealHp::Flags();
                    fw::MessageObject* object = obj;
                    object->recieveMessage(object, msg);
                }
            }
        }
    }
    if (m_battleAchievement.m_damageCount != 0) {
        SCOM_ACHIEV_INC::createBattle();
    }
    GfDataAchievement::clearTotalCount(146);
    m_battleAchievement.m_battleStarted = false;
    m_battleAchievement.m_damageCount = 0;
    if (m_battleEventBgm) {
        m_forceBossBattleBgm = true;
    } else {
        m_forceBossBattleBgm = false;
        m_bossBattleBgm = false;
    }
}

void GfGameScene::gevMercenariesMissionFlag(unsigned int mission, unsigned int flag, unsigned int) {
    if (GfGameUtilNanakoori::checkCompleteMission(mission, flag)) {
        m_completeQuest = true;
    }
}

void GfGameScene::playEventSequenceEnd(unsigned int id) {
    if (id == 30053) {
        GfGameUtil::addTrusuPointByLastKizunaTalk();
    }
    m_playEvent = false;
    if (GfSound* sound = GfSound::get()) {
        sound->setCategoryVolume(m_seCategoryHandles[0], static_cast<fw::SoundCategory>(13), 1.0f, 0.2f);
        sound->setCategoryVolume(m_seCategoryHandles[0], static_cast<fw::SoundCategory>(14), 1.0f, 0.2f);
        sound->setCategoryVolume(m_seCategoryHandles[2], static_cast<fw::SoundCategory>(7), 1.0f, 0.2f);
        sound->setCategoryVolume(m_seCategoryHandles[2], static_cast<fw::SoundCategory>(6), 1.0f, 0.2f);
        sound->setCategoryVolume(m_seCategoryHandles[2], static_cast<fw::SoundCategory>(8), 1.0f, 0.2f);
        sound->setCategoryVolume(m_seCategoryHandles[2], static_cast<fw::SoundCategory>(1), 1.0f, 0.2f);
    }
    if (!GfManager::isExecModeThater()) {
        GfGameUtil::setWatchedEvent(id);
    }
    SCOM_ACHIEV_INC::createKizunaTalk();
    if (GfGameEvent::getPlayEventId() == 21671) {
        m_flag6A1 = false;
    }
    GfGameManager::reqestCraftPopupForIra();
    pad_8BC = 0;
    GfGameManager::setControlMoverPositionForNoPlayer(mm::Vec3::zero);
}

void GfGameScene::gevPlayEvent(GEV gev, unsigned int id) {
    // case 12 comes first: Switch 2 tests 14, 13, then 12 (its body is the block after the switch)
    switch (gev) {
    case 12:
        playEventSequenceStart(id);
        break;
    case 8:
        if (!GfManager::isExecModeThater()) {
            GfGameUtil::setWatchedEvent(id);
        }
        break;
    case 10:
        if (!m_eraseQuestEnemies.empty()) {
            for (GF_OBJ_HANDLE* handle : m_eraseQuestEnemies) {
                GfObjUtil::destroy(handle);
            }
            m_eraseQuestEnemies.clear();
        }
        m_playEvent = true;
        break;
    case 11:
        playEventPlayEnd(id);
        break;
    case 13:
        playEventSequenceEnd(id);
        break;
    case 14:
        playEventStartFrame(id);
        break;
    default:
        break;
    }
}

void GfGameScene::createSepiaFilter() {
    fw::EffectManager* manager = fw::EffectManager::get();
    if (manager == nullptr) {
        return;
    }
    if (m_value68C != 0) {
        if (manager->isExist(m_value68C)) {
            return;
        }
        m_value68C = 0;
    }
    GfGameEvent::setColorFilter(true, 5000, 5000, 0.0f);
    unsigned int handle = fw::EffectManager::get()->create("cmn_205_000", nullptr, true);
    m_value68C = handle;
    // the matrix, scale, colour, first range and first flag set again: the original stores them after the matrix
    // copy, where the default constructor's stores would sit before it
    effect::SendParam param;
    param.m_mtx = mm::Mat44::identity;
    param.m_scale.x = 1.0f;
    param.m_scale.y = 1.0f;
    param.m_scale.z = 1.0f;
    param.m_color[0] = 1.0f;
    param.m_color[1] = 1.0f;
    param.m_color[2] = 1.0f;
    param.m_color[3] = 1.0f;
    param.m_rangeA = 1.0f;
    param.m_valueA = 0.0f;
    param.m_flagA = false;
    manager->setViewnum(handle, 0);
    manager->setParam(m_value68C, &param);
}

void GfGameScene::updatePlayerState() {
    for (PartyState& state : m_partyStates) {
        state.m_state = 0;
        state.m_targetValueSet = false;
        GfObjProperty* property = GfObjUtil::getProperty(GfGameParty::getHandleMover(state.m_id));
        if (property != nullptr && property->m_target != nullptr) {
            GfObjProperty::TargetInfo* target = property->m_target;
            state.m_state = 1;
            switch (target->m_state) {
            case 1:
                state.m_state = 2;
                break;
            case 3:
                state.m_state = 3;
                break;
            case 4:
                state.m_state = 5;
                break;
            }
            if (target->m_blocksFollowWarp) {
                state.m_state = 4;
            }
            if (target->pad_C0 != -1) {
                state.m_state = 5;
            }
            if (target->pad_C8 != 0.0f) {
                state.m_targetValueSet = true;
            }
        }
        if (state.m_state == 1 && !GfGameManager::isControlFree()) {
            state.m_state = 5;
        }
        state.m_fieldDamage = _gfgsc::isPartyMemberGetFieldDamage(state.m_id);
        GfObjAcc acc(GfGameParty::getHandleMover(state.m_id));
        state.m_count = acc.isBattle() ? 0 : state.m_count + 1;
    }
}

void GfGameScene::gevSelectHikari(bool) {
    if (GfDataBlade::getSetDriver(1001) != 1 || GfDataBlade::getSetDriver(1002) != 1) {
        return;
    }
    if ((GfDataBlade::isHikariCurrent() && GfDataDriver::getBlade(1, -1) == 1001) ||
        (!GfDataBlade::isHikariCurrent() && GfDataDriver::getBlade(1, -1) == 1002)) {
        int setId = GfDataDriver::getSetIdByBlade(1, GfDataBlade::isHikariCurrent() ? 1002 : 1001);
        GF_OBJ_HANDLE* handle = GfGameParty::getHandleDriverByBdatID(1);
        if (GfObjUtil::isValid(handle)) {
            GfGameUtil::setBladeSelect(handle, setId);
            RQ_SETUP_PARTY party;
            GfGameParty::getCurrentPartyInfo(party);
            GfReqCommand::reqChangeParty(party);
        } else {
            DataParamAcc acc(3, 1, GimmickType(0));
            acc.setBladeSet(setId);
        }
    }
}

void GfGameScene::gevOpenPortal() {
    if (m_flag6A0) {
        return;
    }
    m_flag6A0 = true;
    unsigned int leader = GfGameParty::getDriverBdatId(0, PTPOS(0));
    if (leader == 0) {
        return;
    }
    GF_OBJ_HANDLE* other = reinterpret_cast<GF_OBJ_HANDLE*>(-1);
    GF_OBJ_HANDLE* blade = reinterpret_cast<GF_OBJ_HANDLE*>(-1);
    GF_OBJ_HANDLE* driver = reinterpret_cast<GF_OBJ_HANDLE*>(-1);
    auto isWeapon = [](int type) {
        switch (type) {
        case GF_CREATE_TYPE_EVENT:
        case GF_CREATE_TYPE_EVENT_CS:
        case GF_CREATE_TYPE_EVENT_MODEL:
            return true;
        default:
            return false;
        }
    };
    mm::mtl::FixedList<GF_OBJ_HANDLE*, 1024>* list = GfGameObj::getList(3);
    for (mm::mtl::FixedList<GF_OBJ_HANDLE*, 1024>::iterator it = list->begin(); it != list->end(); ++it) {
        GF_OBJ_HANDLE* const& handle = *it;
        GfObjSetup* setup = GfObjUtil::getObjSetup(handle);
        if (setup == nullptr) {
            continue;
        }
        GfObjAcc acc(handle);
        unsigned int id = acc.getDriverId();
        bool weapon = isWeapon(setup->m_createType);
        if (id == leader) {
            if (weapon) {
                blade = handle;
            } else {
                driver = handle;
            }
        } else if (weapon && acc.getDriverId() == 1) {
            other = handle;
        }
    }
    GF_OBJ_HANDLE* portal = driver;
    if (blade != reinterpret_cast<GF_OBJ_HANDLE*>(-1)) {
        portal = blade;
    }
    if (other != reinterpret_cast<GF_OBJ_HANDLE*>(-1)) {
        portal = other;
    }
    auto open = [](GF_OBJ_HANDLE* obj) {
        if (obj != reinterpret_cast<GF_OBJ_HANDLE*>(-1)) {
            SCOM_BC_PARTICLE::createPortalEvt(obj, 2.0f);
            SCOM_OBJ_ALPHA::createEventPause(obj, 2.5f, 0.0f);
        }
    };
    open(portal);
    open(GfGameParty::getHandleBlade(0, -1));
    open(GfGameParty::getHandleDriver(1, PTPOS(0)));
    open(GfGameParty::getHandleBlade(1, -1));
    open(GfGameParty::getHandleDriver(2, PTPOS(0)));
    open(GfGameParty::getHandleBlade(2, -1));
}

void GfGameScene::gevOpenMainMenu() {
    if (GfGameManager::isGameTypeIra()) {
        return;
    }
    if (GfDataUtil::getScenarioFlag() >= 8003 && GfGameFlag::getLocal(1, 52962) == 0) {
        GfGameFlag::setLocal(1, 52962, 1);
    }
}

void GfGameScene::qevCompleteQuest(const QuestCompleteParam&) {
    m_completeQuest = true;
}

void GfGameScene::postUpdateAppendModel(const fw::UpdateInfo& info) {
    for (mm::mtl::FixedList<GfAppendWire*, 8>::iterator it = m_appendWires.begin(); it != m_appendWires.end(); ++it) {
        (*it)->update(info);
    }
    for (mm::mtl::FixedList<GfAppendWire*, 8>::iterator it = m_appendWires.begin(); it != m_appendWires.end();) {
        GfAppendWire*& wire = *it;
        if (!GfObjUtil::isValid(wire->m_wire)) {
            delete wire;
            it = m_appendWires.erase(it);
        } else {
            ++it;
        }
    }
}

void GfGameScene::postUpdate(const fw::UpdateInfo& info) {
    postUpdateAppendModel(info);
    if (GfPause::isPause(1) || GfPlayComEventFade::s_activate != 0) {
        m_frameCount690 = 0;
    } else if (m_frameCount690 < 999) {
        m_frameCount690++;
    }
}

const OwnerBonus* GfGameScene::getOwnerBonus() const {
    return &m_ownerBonus;
}

void GfGameScene::setCameraAvtivateOneTime() {
    m_cameraActivateOneTime = true;
}

bool GfGameScene::isPlayerCameraPause() {
    if (m_playerCameraPause) {
        return true;
    }
    if (m_cameraActivateOneTime) {
        m_cameraActivateOneTime = false;
        return false;
    }
    return GfPause::isPause(1);
}

void GfGameScene::setPlayerCameraPause(bool pause) {
    if (pause) {
        m_playerCameraPause = true;
    } else {
        m_playerCameraPause = false;
    }
}

void GfGameScene::enterBattle(bool battle) {
    if (battle != m_battle) {
        if (battle) {
            m_battle = true;
            GfEvent::callBattleStart();
        } else {
            m_battle = false;
            GfEvent::callBattleEnd();
        }
    }
    m_homuraBattle = false;
    if (battle) {
        unsigned int party = GfGameParty::getPartyId(3, 1);
        if (party != 0xFFFFFFFF) {
            DataParamAcc acc(GfGameParty::getHandleBlade(party, -1));
            if (acc.isValid() && acc.getBdatId() == 1003) {
                m_homuraBattle = true;
            }
        }
    }
    for (unsigned int i = 0; i < 3; i++) {
        GfObjUtil::setDisableAutoHeal(GfGameParty::getHandleDriver(i, static_cast<PTPOS>(0)), false);
    }
}

void GfGameScene::setForceBattleTime(float time) {
    GfGameScene* scene = get();
    if (scene != nullptr) {
        scene->m_forceBattleTime = time;
    }
}

void GfGameScene::setForceStopBattle(bool stop) {
    GfGameScene* scene = get();
    if (scene != nullptr) {
        scene->m_forceStopBattle = stop;
    }
}

void GfGameScene::addDamage(GF_OBJ_HANDLE* handle, const MsgObjectNotifyDamage& msg) {
    m_battleAchievement.addDamage(handle, msg);
    setDamageCharacter(handle);
    if (GfObjUtil::getObjType(handle) == 5) {
        saveBattleHpForEnemy(handle);
    }
}

void GfGameScene::addMoneyLog() {
    m_moneyLogTime = 0.5f;
}

QuestID GfGameScene::getQuestIdForTaskLog() const {
    return m_questIdForTaskLog;
}

void GfGameScene::updateParam(const fw::UpdateInfo&) {
    if (m_ownerBonusDirty) {
        m_ownerBonusDirty = false;
        GfGameUtil::getOwnerBonus(m_ownerBonus);
    }
    {
        mm::mtl::FixedVector<unsigned short, 32> drivers;
        GfPartySelect::getDriverList(drivers, GfPartySelect::LIST_TYPE(1), 0);
        GfPartySelect::getDriverList(drivers, GfPartySelect::LIST_TYPE(0), 0);
        for (unsigned short driver : drivers) {
            GfGameUtil::refreshEnhanceState(driver);
        }
    }
    updatePlayerState();
}

void GfGameScene::updatePartyBattle(const fw::UpdateInfo&) {
    for (unsigned int i = 0; i < 3; i++) {
        GfObjAcc acc(GfGameParty::getHandleDriver(i, static_cast<PTPOS>(0)));
        if (acc.isBattle() && m_partyBattleStartCount[i] < 3) {
            m_partyBattleStartCount[i]++;
            GfGameParty::setupBattleStart(i);
            GfObjUtil::setDisableAutoHeal(acc.getHandle(), false);
        }
    }
}

// once per game: when a battle enemy carries the arrangement's Homuri flag while blade 1003 (Homura) is not party
// slot 3's blade but stands set to driver 1, requests the change to blade set 4 (only under free control)
void GfGameScene::updateBattleMomuri(const fw::UpdateInfo&) {
    if (GfGameManager::isGameTypeIra()) {
        return;
    }
    if (m_momuriRequest != 0xFFFFFFFF && !GfReqManager::isValid(m_momuriRequest)) {
        m_momuriRequest = 0xFFFFFFFF;
    }
    if (m_homuraBattle || GfGameManager::isMapjump()) {
        return;
    }
    unsigned int party = GfGameParty::getPartyId(3, 1);
    if (party == 0xFFFFFFFF) {
        return;
    }
    {
        DataParamAcc acc(GfGameParty::getHandleBlade(party, -1));
        if ((acc.isValid() && acc.getBdatId() == 1003) || GfDataBlade::getSetDriver(1003) != 1) {
            return;
        }
    }
    GfBdatChrEnArrange* arrange = GfBdatChrEnArrange::get();
    mm::mtl::FixedList<GF_OBJ_HANDLE*, 1024>* list = GfGameObj::getList(5);
    for (mm::mtl::FixedList<GF_OBJ_HANDLE*, 1024>::iterator it = list->begin(); it != list->end(); ++it) {
        GfObjAcc acc(*it);
        if (acc.isBattle() && arrange->isChrEnArrangeFlagHomuri(acc.getEnArrangeId())) {
            if (GfGameManager::isControlFree()) {
                m_homuraBattle = true;
                m_momuriRequest = GfReqCommand::reqChangeBladeWithSetId(GfGameParty::getPartyId(3, 1), 4, false);
            }
            return;
        }
    }
}

void GfGameScene::updateHikariLv4Room(const fw::UpdateInfo&) {
    if (GfGameManager::isGameTypeIra()) {
        return;
    }
    m_enableRoomForHikariLv4 = false;
    if (GfGameManager::isMapjump()) {
        return;
    }
    unsigned int party = GfGameParty::getPartyId(3, 1);
    if (party == static_cast<unsigned int>(-1)) {
        return;
    }
    {
        DataParamAcc acc(GfGameParty::getHandleBlade(party, -1));
        if (!acc.isValid() || acc.getBdatId() != 1002) {
            return;
        }
    }
    if (!GfGameManager::isRoom()) {
        GfObjAcc acc(GfGameParty::getHandleDriver(0, static_cast<PTPOS>(0)));
        mm::Vec3 hit;
        // declared, then assigned: the sum's x, y and z are copied (str d + st1 lane 2), not stored as four lanes
        mm::Vec3 from;
        from = acc.getWorldTransform().position + mm::Vec3(0.0f, 1.0f, 0.0f);
        if (!util::getUpperHitCollision(hit, from, 100.0f)) {
            m_enableRoomForHikariLv4 = true;
        }
    }
}

void GfGameScene::updateControlFreeEvent(const fw::UpdateInfo&) {
    if (GfManager::isDestroyNow() || GfManager::isExecModeThater()) {
        return;
    }
    // whether the player has free control (written as a lambda: the original's early returns are threaded into the
    // branches; the helper's name, if it had one, is not known)
    bool controlFree = [] {
        if (GfGameArena::get() != nullptr && GfGameArena::get()->isBusy()) {
            return false;
        }
        if (GfPlayComQuestCompleteUI::s_active > 0) {
            return false;
        }
        if (GfPlayComGmkTutorialSeq::s_activate > 0) {
            return true;
        }
        if (GfGameManager::isBladeChange() && !GfSequentialPlay::isInnerState(static_cast<GF_STATE>(11))) {
            return true;
        }
        return GfGameManager::isControlFree();
    }();
    if (controlFree) {
        if (GfManager::isExecModeAdvertize()) {
            return;
        }
        if (m_controlFreeCount < 10) {
            if (++m_controlFreeCount == 10 && m_controlFreeEvent != 15) {
                m_controlFreeEvent = 15;
                GfEvent::callPlayerControl(GEV(15));
            }
        }
    } else {
        if (m_controlFreeCount > 0) {
            if (--m_controlFreeCount == 0 && m_controlFreeEvent != 16) {
                m_controlFreeEvent = 16;
                GfEvent::callPlayerControl(GEV(16));
            }
        }
    }
}

void GfGameScene::updatePartyObjFlag(const fw::UpdateInfo&) {
    mm::mtl::FixedList<GF_OBJ_HANDLE*, 1024>* list = GfGameObj::getList(3);
    for (mm::mtl::FixedList<GF_OBJ_HANDLE*, 1024>::iterator it = list->begin(); it != list->end(); ++it) {
        GfObjUtil::applyExecUpdate(*it);
    }
    list = GfGameObj::getList(4);
    for (mm::mtl::FixedList<GF_OBJ_HANDLE*, 1024>::iterator it = list->begin(); it != list->end(); ++it) {
        GfObjUtil::applyExecUpdate(*it);
    }
    list = GfGameObj::getList(10);
    for (mm::mtl::FixedList<GF_OBJ_HANDLE*, 1024>::iterator it = list->begin(); it != list->end(); ++it) {
        GfObjUtil::applyExecUpdate(*it);
    }
}

void GfGameScene::updateBladeChangeInField(const fw::UpdateInfo& info) {
    float time = m_fieldBladeChangeTime;
    m_fieldBladeChangeTime = 0.0f;
    if (!GfGameManager::isControlFree() || GfGameManager::isBattle() || GfManager::isDestroyNow() ||
        !btl::Utility::IsEnableFieldBladeChange()) {
        return;
    }
    GfObjAcc acc(GfGameManager::getPartyLeaderDriver());
    if (acc.isBattle()) {
        return;
    }
    if (!GfGameObj::isValidGameObj(acc.getHandle(), false, nullptr)) {
        return;
    }
    if (!GfGameObj::isValidGameObj(GfGameParty::getHandleBlade(GfGameParty::getPartyId(acc.getHandle()), -1), false,
                                   nullptr)) {
        return;
    }
    m_fieldBladeChangeTime = time + info.m_deltaTime;
}

// Placeholder name: what updateColiPrio runs on each party member's driver and blade (or Ira's second driver). With
// a valid object whose info has a priority (its m_attachIndex) and whose collision object is not at it: while it is
// down (not in party state 2) and dead in a dead pose, its collision gets priority 900 and loses state 1; once it is
// alive again, it gets its priority back (and collision state 1)
// whether the anim layer 0 state is S_dead or S_downpose (Switch 2 keeps it out of line)
static bool fn_710032F770(GfComAsm* com) {
    const char* name = com->getStateName(AnimLayer(0));
    if (name == nullptr) {
        return false;
    }
    return strcmp(name, "S_dead") == 0 || strcmp(name, "S_downpose") == 0;
}

static void fn_710032C610(const DataParamAcc& acc, bool dead, bool keep) {
    if (!acc.isValid()) {
        return;
    }
    GfObj* obj = GfObjUtil::getObj(acc.m_handle);
    if (obj == nullptr) {
        return;
    }
    int priority = obj->m_info->m_attachIndex;
    if (priority < 0) {
        return;
    }
    GfComAsm* com = obj->getComponent<GfComAsm>(gf::GFCOM_SLOT_ANIM);
    if (com == nullptr) {
        return;
    }
    GfComCollider* collider = obj->getComponent<GfComCollider>(gf::GFCOM_SLOT_COLLIDER);
    if (collider == nullptr) {
        return;
    }
    fw::ColiObject* coli = collider->getColiObject(0);
    if (coli == nullptr) {
        return;
    }
    int current = coli->getPriority();
    if (dead && priority == current && !keep) {
        const char* name = com->getStateName(AnimLayer(0));
        if (name == nullptr || (strcmp(name, "S_waterdead_00") != 0 && strcmp(name, "S_waterdead_01") != 0)) {
            if (!com->isEnd(AnimLayer(0)) && !com->isLoop(AnimLayer(0))) {
                return;
            }
            if (!fn_710032F770(com)) {
                return;
            }
        }
        coli->setPriority(900);
        coli->clearState(fw::ColiState(1));
    }
    if (priority != current && !dead) {
        coli->setPriority(priority);
        coli->setState(fw::ColiState(1));
    }
}

void GfGameScene::updateColiPrio(const fw::UpdateInfo&) {
    for (unsigned int i = 0; i < 3; i++) {
        DataParamAcc driver(GfGameParty::getHandleDriver(i, static_cast<PTPOS>(0)));
        fn_710032C610(driver, driver.getHp() == 0, m_partyStates[i].m_state == 2);
        if (GfGameManager::isGameTypeIra()) {
            DataParamAcc partner(GfGameParty::getHandleDriver(i, static_cast<PTPOS>(1)));
            fn_710032C610(partner, partner.getHp() == 0, m_partyStates[i].m_state == 2);
        } else {
            DataParamAcc blade(GfGameParty::getHandleBlade(i, -1));
            fn_710032C610(blade, driver.getHp() == 0, m_partyStates[i].m_state == 2);
        }
    }
}

void GfGameScene::updateMaxHp(const fw::UpdateInfo&) {
    for (unsigned int i = 0; i < 3; i++) {
        GfObj* obj = GfObjUtil::getObj(GfGameParty::getHandleDriver(i, static_cast<PTPOS>(0)));
        if (obj == nullptr) {
            continue;
        }
        DataParamAcc acc(obj->m_handle);
        unsigned int hp = acc.getHp();
        unsigned int hpMax = acc.getHpMax(false);
        if (acc.getHp() > acc.getHpMax(false)) {
            MsgObjectHealHp msg(0, 1);
            msg.m_flags = MsgObjectHealHp::Flags();
            fw::MessageObject* object = obj;
            object->recieveMessage(object, msg);
        }
    }
}

void GfGameScene::updateListeningPoint(const fw::UpdateInfo&) {
    mm::Mat44 mtx;
    if (m_setListener) {
        mtx.setTrans(m_setListenerPos);
        m_setListener = false;
    } else {
        fw::CameraManager::get()->m_layers[0].getMtx(mtx);
        GfObjAcc acc(GfGameManager::getControlMover());
        if (acc.isValidTransform()) {
            const mm::Vec3& pos = acc.getWorldTransform().position;
            mtx.setTransRow(mm::Vec3(pos.x, pos.y + 1.5f, pos.z));
        }
    }
    fw::SoundManager::get()->setListeningPoint(mtx);
    mm::Vec3 pos = reinterpret_cast<const mm::Vec3&>(mtx.m[3]);
    m_listenerPos = pos;
}

void GfGameScene::updateQuestTaskLog(const fw::UpdateInfo&) {
    QuestID id = GfQuestManager::getProgressCurrentQuest(QTYPE(0));
    if (m_questIdForTaskLog.empty()) {
        if (!id.empty()) {
            m_questIdForTaskLog = id;
        }
        return;
    }
    if (m_questIdForTaskLog == id) {
        return;
    }
    if (GfGameManager::isFadeout() ||
        (GfGameManager::isControlFree() && !GfGameManager::isTalking() && !GfGameManager::isEvent(false)) ||
        GfGameManager::isFullScreenMenu()) {
        m_questIdForTaskLog = id;
    }
}

void GfGameScene::updateMoveAchievement(const fw::UpdateInfo&) {
    GfObjAcc acc(GfGameManager::getControlMover());
    if (!acc.isValidTransform()) {
        return;
    }
    if (GfGameManager::fn_7100305E50()) {
        return;
    }
    if (!GfPause::isPause(1) && GfGameManager::isControlFree()) {
        float dist = (acc.getWorldTransform().position - m_moverPos).length();
        if (dist < 0.01f) {
            m_moverPos = acc.getWorldTransform().position;
            return;
        }
        for (PlayerStateCheck& check : m_playerStateChecks) {
            if (check.m_test()) {
                float total = GfDataUtil::getMoveDistance(static_cast<AMOVE>(check.m_value));
                if (dist < 5.0f) {
                    total += dist;
                }
                unsigned int count = total;
                if (count != 0) {
                    total -= count;
                    SCOM_ACHIEV_INC::addTotalCount(check.m_state, 1);
                    SCOM_ACHIEV_INC::create(check.m_state, 1, 0);
                    SCOM_ACHIEV_INC::createCurrentBlade(GfGameManager::getPartyLeaderDriver(), check.m_state + 1, 1);
                }
                GfDataUtil::setMoveDistance(static_cast<AMOVE>(check.m_value), total);
            }
        }
    }
    m_moverPos = acc.getWorldTransform().position;
}

void GfGameScene::updateCrystalPopup(const fw::UpdateInfo&) {
    GfBdatItem* item = GfBdatItem::get();
    if (GfGameFlag::getLocal(1, 54665) == 0) {
        unsigned short condition = item->getCrystalListCondition(45005);
        if (condition != 0 && GfGameCond::isGameCond(condition)) {
            SCOM_POPUP::createCrystalOK(38);
            GfGameFlag::setLocal(1, 54665, 1);
        }
    }
    if (GfGameFlag::getLocal(1, 54666) == 0) {
        unsigned short condition = item->getCrystalListCondition(45006);
        if (condition != 0 && GfGameCond::isGameCond(condition)) {
            SCOM_POPUP::createCrystalOK(40);
            GfGameFlag::setLocal(1, 54666, 1);
        }
    }
    if (GfGameFlag::getLocal(1, 54667) == 0) {
        unsigned short condition = item->getCrystalListCondition(45007);
        if (condition != 0 && GfGameCond::isGameCond(condition)) {
            SCOM_POPUP::createCrystalOK(42);
            GfGameFlag::setLocal(1, 54667, 1);
        }
    }
    if (GfGameFlag::getLocal(1, 54668) == 0) {
        unsigned short condition = item->getCrystalListCondition(45008);
        if (condition != 0 && GfGameCond::isGameCond(condition)) {
            SCOM_POPUP::createCrystalOK(44);
            GfGameFlag::setLocal(1, 54668, 1);
        }
    }
}

void GfGameScene::updateEnableSavePos(const fw::UpdateInfo&) {
    for (int i = 7; i > 0; i--) {
        m_savePos[i] = m_savePos[i - 1];
    }
    bool enable;
    if (!GfGameManager::isEnableOpenMainMenu() || GfPause::isPause(1)) {
        enable = false;
    } else if (GfSequentialPlay::isPlay()) {
        enable = false;
    } else {
        enable = !_gfgsc::isPartyMemberGetFieldDamage(0);
    }
    m_savePos[0].m_pos = GfGameManager::getControlMoverPosition();
    m_savePos[0].m_enable = enable;
}

void GfGameScene::updateRideRequest(const fw::UpdateInfo&) {
    if (!m_rideRequest) {
        return;
    }
    if (!GfGameRide::testRideOn() && isRide(0)) {
        if (isEnableRideCondition(0)) {
            m_rideRequest = false;
            GfGameRide::setRideOn(true);
        }
    } else {
        m_rideRequest = false;
    }
}

namespace _gfgsc {
// an enemy's setup when its info holds one of its own kind (5), as DataParamAcc.cpp's _gfdac::getEnemySetup (inline,
// the name is not the original's)
static inline GfObjSetupEnemy* getEnemySetup(GF_OBJ_HANDLE* handle) {
    GFOBJ_INFO* info = GfObjManager::getObjInfo(handle);
    if (info != nullptr && info->m_setup != nullptr && info->m_setup->m_type == info->m_obj->m_type &&
        info->m_obj->m_type == 5) {
        return mm::mtl::rttiCast<GfObjSetupEnemy>(info->m_setup);
    }
    return nullptr;
}
}  // namespace _gfgsc

void GfGameScene::updateEnemySaveHp(const fw::UpdateInfo&) {
    mm::mtl::FixedList<GF_OBJ_HANDLE*, 1024>* list = GfGameObj::getList(5);
    for (mm::mtl::FixedList<GF_OBJ_HANDLE*, 1024>::iterator it = list->begin(); it != list->end(); ++it) {
        GfObjSetupEnemy* setup = _gfgsc::getEnemySetup(*it);
        if (setup != nullptr && setup->pad_b4 != 0) {
            GfObjAcc acc(*it);
            if (acc.isBattle()) {
                MsgObjectSetHp msg(setup->pad_b4);
                acc.getObj()->sendMessage(acc.getObj(), msg);
                setup->pad_b4 = 0;
            }
        }
    }
}

void GfGameScene::setRideOn(unsigned int id) {
    if (id == 0xFFFFFFFF) {
        return;
    }
    GfObjAcc acc(GfGameParty::getHandleDriver(id, static_cast<PTPOS>(0)));
    if (GfDataParty::isNiaByakko(id) && !acc.isBattle()) {
        m_rideRequest = false;
        if (!GfGameRide::testRideOn()) {
            m_rideRequest = true;
        }
    }
}

void GfGameScene::updateWeaponFadeForIra(const fw::UpdateInfo&) {
    if (!GfGameManager::isGameTypeIra()) {
        return;
    }
    for (unsigned int i = 0; i < 3; i++) {
        for (int party = 0; party < 3; party++) {
            if (!GfDataDriver::isIraHideWeaponOnField(GfGameParty::getDriverBdatId(i, static_cast<PTPOS>(party)))) {
                continue;
            }
            GfObjAcc acc(GfGameParty::getHandleDriver(i, static_cast<PTPOS>(party)));
            if (acc.m_obj == nullptr) {
                continue;
            }
            GfAppendHandles* handles = GfMountManager::getAppendHandles(acc.getHandle(), static_cast<GFATTACH>(0));
            if (handles == nullptr) {
                continue;
            }
            DataParamAcc param(acc.getHandle());
            bool battle = acc.isBattle();
            for (int j = 0; j < 10; j++) {
                GF_OBJ_HANDLE* handle = handles->getObjHandles()[j];
                if (GfGameObj::isValidGameObj(handle, true, nullptr)) {
                    GfObjAcc weapon(handle);
                    if (battle) {
                        if (weapon.getAlphaNormal() <= 0.0f) {
                            SCOM_OBJ_VFADE::createBattle(handle, 1.0f, param.getAttribute(-1, false));
                            SCOM_OBJ_ALPHA::create(handle, 0.5f, 1.0f);
                        }
                    } else if (weapon.getAlphaNormal() >= 1.0f) {
                        SCOM_OBJ_ALPHA::create(handle, 0.5f, 0.0f);
                    }
                }
            }
        }
    }
}

void GfGameScene::updateReserverFollowForIra(const fw::UpdateInfo&) {
    if (!GfGameManager::isGameTypeIra() || GfGameManager::isBattle()) {
        return;
    }
    for (unsigned int i = 0; i < 3; i++) {
        GfObjAcc reserver(GfGameParty::getHandleDriver(i, static_cast<PTPOS>(2)));
        if (!reserver.isValidTransform()) {
            continue;
        }
        GfObjAcc driver(GfGameParty::getHandleDriver(i, static_cast<PTPOS>(1)));
        if (!driver.isValidTransform()) {
            continue;
        }
        if ((driver.getWorldTransform().position - reserver.getWorldTransform().position).length() < 10.0f) {
            continue;
        }
        if ((GfInfo::getFrameCount32() + i * 30) % 90 == 0) {
            fw::Transform transform = driver.getWorldTransform();
            transform.position += mm::Vec3(0.01f, 0.0f, 0.0f);
            SCOM_OBJ_WARP_POS::create(reserver.getHandle(), transform, false);
        }
    }
}

void GfGameScene::updatePortalFade(const fw::UpdateInfo&) {
    if (!m_flag6A1 || !GfGameManager::isControlFree() || m_frameCount690 <= 5) {
        return;
    }
    m_flag6A1 = false;
    for (unsigned int i = 0; i < 3; i++) {
        GF_OBJ_HANDLE* driver = GfGameParty::getHandleDriver(i, static_cast<PTPOS>(0));
        SCOM_OBJ_ALPHA::create(driver, 0.0f, 0.2f);
        SCOM_OBJ_ALPHA::create(driver, 2.0f, 1.0f);
        SCOM_BC_PARTICLE::createPortal(driver, 2.0f);
        GF_OBJ_HANDLE* blade = GfGameParty::getHandleBlade(i, -1);
        SCOM_OBJ_ALPHA::create(blade, 0.0f, 0.2f);
        SCOM_OBJ_ALPHA::create(blade, 2.0f, 1.0f);
        SCOM_BC_PARTICLE::createPortal(blade, 2.0f);
    }
    mm::mtl::FixStr<64> se;
    switch (GfGameManager::getMapID()) {
    case 3:
        se = "se_fld_ma07a_17";
        break;
    case 9:
        se = "se_fld_ma07a_17";
        break;
    case 58:
        se = "se_fld_ma49c_03";
        break;
    default:
        return;
    }
    if (GfSound* sound = GfSound::get()) {
        sound->playSe(se.m_str, static_cast<fw::SoundCategory>(5));
    }
}

namespace _gfgsc {
// updateCollectKizunaRingWithContition's blades and the affinity chart quest each one waits for (the names are not
// the original's)
struct KizunaRingQuest {
    unsigned int m_blade;
    unsigned int m_quest;
};
static const KizunaRingQuest s_kizunaRingQuests[13] = {
    {0x457, 0x3325}, {0x457, 0x3327}, {0x457, 0x3329}, {0x457, 0x332B}, {0x457, 0x332D},
    {0x454, 0x3265}, {0x454, 0x326B}, {0x454, 0x3271}, {0x454, 0x3281}, {0x454, 0x3283},
    {0x454, 0x3285}, {0x454, 0x3287}, {0x454, 0x3289},
};
}  // namespace _gfgsc

void GfGameScene::updateCollectKizunaRingWithContition(const fw::UpdateInfo&) {
    for (int i = 0; i < 13; i++) {
        unsigned int blade = _gfgsc::s_kizunaRingQuests[i].m_blade;
        if (GfDataBlade::isActivateUnuse(blade)) {
            continue;
        }
        if (GfGameFlag::getLocal(1, 0xDFC2 + i) != 0) {
            continue;
        }
        unsigned int quest = _gfgsc::s_kizunaRingQuests[i].m_quest;
        for (unsigned int line = 0; line < 10; line++) {
            AchievInfo* info = GfDataBlade::getAchievInfo(blade, line);
            if (info->m_achievementId == 0) {
                continue;
            }
            AchievQuest* found = nullptr;
            for (int level = 0; level < 5; level++) {
                if (info->m_quests[level].m_questId.m_id == quest) {
                    found = &info->m_quests[level];
                    break;
                }
            }
            if (found == nullptr) {
                continue;
            }
            QuestTaskParam param(GfDataQuest::getListNextQuestA(found->m_questId), 0, static_cast<TASK_STATE>(0));
            if (GfQuestTask::isEnableTaskCondition(param)) {
                if (GfQuestInfo::isQuestOrder(found->m_questId)) {
                    GfQuestTask::setupOrderTask(found->m_questId);
                }
                GfGameFlag::setLocal(1, 0xDFC2 + i, 1);
            }
            break;
        }
    }
}

void GfGameScene::updateAfterLayer(const fw::UpdateInfo& info) {
    updaterAfterLayerIraWeaponAttach(info);
}

void GfGameScene::fn_710032F7E0(unsigned int driver, const fw::UpdateInfo& info) {
    if (GfGameManager::isEvent(false) || GfGameManager::isTalking() || GfGameManager::isMapjump() ||
        GfGameManager::isStartGame()) {
        return;
    }
    for (unsigned int i = 0; i < 3; i++) {
        GfPouchUtil::updatePouch(driver, i, GfPouchUtil::getPouch(driver, i), info);
    }
}

}  // namespace gf
