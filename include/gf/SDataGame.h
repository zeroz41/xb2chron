#ifndef GF_SDATAGAME_H
#define GF_SDATAGAME_H

#include "classes/gf/GfFieldTime.h"
#include "classes/gf/GfGameArena.h"
#include "gf/SaveChBtl.h"
#include "gf/GameFlag.h"
#include "gf/SDataBlade.h"
#include "gf/SDataDriver.h"
#include "gf/GfDataMercenaries.h"
#include "gf/GfDataParty.h"
#include "gf/ItemBox.h"
#include "gf/QuestID.h"
#include "mm/mtl/FixedVector.h"
#include "mm/Vec3.h"
#include "gf/SDataWeather.h"

namespace gf {
// one of the game data's task achievements: 12 bytes (GfGameUtilSaveData::setupGameSaveDataForIra steps them by 12; the type name is not the
// original's). GfAchievManager::incAchiev reads the fields (the field names are not the original's).
struct TaskAchieve {
    unsigned short m_questId;    // the quest (QuestTaskParam's)
    unsigned short m_purposeId;  // QuestListAcc::getTaskTaskID's purpose
    unsigned short m_task;       // and task
    unsigned char pad_6[0x2];
    unsigned int m_count;  // the achievement count so far
};

// a queued achievement popup, 4 bytes: SCOM_POPUP::createAchievement's blade, line and level (GfGameUtil::
// setupSaveAchievementPopup; the type and field names are not the original's)
struct SDataGameAchievementPopup {
    unsigned short m_blade;
    unsigned char m_line;
    unsigned char m_level;

    bool operator==(const SDataGameAchievementPopup& other) const {
        return m_blade == other.m_blade && m_line == other.m_line && m_level == other.m_level;
    }
};

// the game's data, as GfDataManager::getDataGame hands it out (1.0.0's GfGameUtil::setupNewGameParam takes one;
// that getDataGame's is one is inferred)
// a saved event row of the game data, 0x64 bytes (GfDataEvent::isSavedEvent; the names are not the original's)
struct SDataGameSavedEvent {
    unsigned short m_event;
    unsigned char pad_2[0xC];
    // 0xE / 0x2E: drivers 1-9's equipped weapon and blade (DataParamAcc getEquipWeapon / getBlade) when the event
    // was saved (fn_71002EEDC0 fills them; the names are not the original's)
    unsigned short m_weapons[9];
    unsigned char pad_20[0xE];
    unsigned short m_blades[9];
    unsigned char pad_40[0xC];
    // 0x4C: the time of day (GfFieldTime::getGameTime, fn_71002EEDC0); its hour is the one the event plays at
    // (title_main's TitleMain::getEventTheaterTime returns it, 12 for an event not saved; GfMenuObjEvTheater::getEvthSettingParam uses it when the event's bdat
    // row has no fixed_time; the name is not the original's)
    GameTime m_time;
    // 0x50: the map's weather id (GfFieldWeather::getCurrentMapWeatherID, fn_71002EEDC0; the name is not the
    // original's)
    unsigned short m_mapWeather;
    // 0x52: the weather (title_main's TitleMain::getEventTheaterWeather returns it, 0 for an event not saved; GfMenuObjEvTheater::getEvthSettingParam uses it unless
    // the row has a fixed_weather; the name is not the original's)
    unsigned short m_weather;
    unsigned char pad_54[0x10];
};

class SDataGame {
public:
    // out of line in title_main's unit (0x710014FDE0); SDataSaveIra() and TitleMain::createSaveBuffer call it
    SDataGame();
    unsigned int m_money;  // 0x0 (named after its accessors; the name is not the original's)
    // 0x4-0x24: the landmark point, its position and Y rotation (1.0.0's GfFieldManager::setLandmarkPoint stores them,
    // getLandmarkPoint/Pos/RotY read them; the names are not the original's)
    unsigned int m_landmarkPoint;
    unsigned char pad_8[0x8];
    mm::Vec3 m_landmarkPos;
    float m_landmarkRotY;
    // 0x24: GfFieldTime::setupGame stops the time of day when it is not 0 (the name is not the original's)
    unsigned short m_timeStop;
    // 0x26: GfDataUtil::setChapterSave's second argument (stored before m_eventChapterSave, its first; the name
    // is not the original's)
    unsigned short m_chapterSaveValue;
    unsigned short m_eventChapterSave;  // 0x28 (named after its accessors; the name is not the original's)
    unsigned char pad_2A[0x2];
    // by GfDataDriver::getSDataDriver (rows 1-16; the name is not the original's)
    SDataDriver m_drivers[16];
    // by GfDataBlade::getBladeIndex (the name is not the original's; the count is the indexes it hands out)
    SDataBlade m_blades[422];
    SDataParty m_party;  // 0xE9884: GfDataParty::getSDataParty (the name is not the original's)
    unsigned char pad_E98D4[0x4];  // (m_party is 0x50 bytes: m_leader aligns it to 4)
    // 0xE98D8: GfDataItem::getItemBox returns it; GfItemBox::initialize keeps it at +0x308 and clears its
    // 0x122EC bytes (the type is 1.0.0's, see ItemBox; named after its accessor, the name is not the original's)
    ItemBox m_itemBox;
    GameFlag m_gameFlag;  // GfGameFlag's (the name is not the original's)
    QuestID m_scenario;  // 0x1097E4 (setScenario stores its halves one by one) (named after its accessors; the name is not the original's)
    QuestID m_select;  // 0x1097E8 (setSelect stores its halves one by one) (named after its accessors; the name is not the original's)
    unsigned char pad_1097EC[0x4];
    // 0x1097F0-0x1098B0: the saved positions and rotations, three each (GfDataParty::getSavePos/getSaveRot pick the
    // first array of each for a true flag, the second for false; the names are not the original's)
    mm::Vec3 m_savePos[3];
    mm::Vec3 m_savePos2[3];
    mm::Vec3 m_saveRot[3];
    mm::Vec3 m_saveRot2[3];
    unsigned int m_skipTravelID;  // 0x1098B0 (named after its accessors; the name is not the original's)
    unsigned char pad_1098B4[0xC];
    // 0x1098C0: the time of day (GfFieldTime::clear stores it, setupGame reads it; the name is not the original's)
    GameTime m_gameTime;
    // 0x1098C4: the play time (GfFieldTime::setupGame reads it; the name is not the original's)
    ElapseTime m_playTime;
    // 0x1098C8: the mercenary teams (GfDataMercenaries' team functions search them; getTeamByIndex asserts in
    // fixed_vector.h's operator[]; the capacity is the room before the count at 0x109940; the name is not the original's)
    mm::mtl::FixedVector<GfDataMercenaries::Team, 3> m_teams;
    // 0x109948: the mercenary team presets (GfDataMercenaries::getPreset; 8 of them: the reserve slots follow; the
    // name is not the original's)
    GfDataMercenaries::Preset m_mercenaryPresets[8];
    // 0x1099A8: the blade reserve slots, 0 for an empty one (GfDataBlade::getEnableCountForCreateBlade counts the empty
    // ones among the first GfDataMercenaries::getReserverMax(); the count is the room up to m_playerCameraDistance; the
    // name is not the original's)
    unsigned short m_reserveBlades[192];
    float m_playerCameraDistance;  // 0x109B28 (named after its accessors; the name is not the original's)
    // 0x109B2C: how many times the game was cleared (GfGameUtil::incGameClearCount counts it up to 9999; the name is
    // not the original's)
    unsigned int m_gameClearCount;
    // 0x109B30: the task achievements (GfDataQuest::getTaskAchieve returns them; GfGameUtilSaveData::setupGameSaveDataForIra copies them, its end
    // is begin + count * 12; the count sits at 0x10A130, room for 128; ~SDataSaveIra clears it after none other than
    // m_teams; the name is not the original's)
    mm::mtl::FixedVector<TaskAchieve, 128> m_taskAchieve;
    // 0x10A138: the parent quests in the order they were taken, the last one latest (GfQuestUtil's
    // add/remove/getLastOrderParentQuest; room for 256) and (0x10A538) their count. The names are not the original's.
    QuestID m_orderParentQuests[256];
    unsigned int m_orderParentQuestCount;
    SDataWeather m_weather;  // 0x10A53C (SDataGame::SDataGame calls its clear(); the name is not the original's)
    unsigned int m_ether;  // 0x10AD3C (named after its accessors; the name is not the original's)
    // 0x10AD40: GfDataUtil::getMoveDistance/setMoveDistance, [0] for AMOVE 0, [1] for 1 (the name is not the
    // original's)
    float m_moveDistance[2];
    unsigned int m_assurePoint;  // 0x10AD48 (named after its accessors; the name is not the original's)
    unsigned int m_assureCount;  // 0x10AD4C (named after its accessors; the name is not the original's)
    unsigned short m_rareBladeAppearType;  // 0x10AD50 (named after its accessors; the name is not the original's)
    unsigned char pad_10AD52[0x2];
    unsigned int m_coin;  // 0x10AD54 (named after its accessors; the name is not the original's)
    // 0x10AD58: saved enemy HP (GfDataEnemy::getSavedHp reads [type - 4], setSavedHp writes [type - 1]; the name is
    // not the original's)
    unsigned int m_enemySavedHp[6];
    float m_cameraHeight;  // 0x10AD70 (named after its accessors; the name is not the original's)
    // 0x10AD74: the tora minigame's saved block (minigame::finalize copies its 0xD0-byte m_save here and clears
    // the 0x30 bytes after it; the names are not the original's)
    unsigned char m_toraSave[0xD0];
    unsigned char m_toraSaveExtra[0x30];  // 0x10AE44
    float m_cameraYaw;  // 0x10AE74 (named after its accessors; the name is not the original's)
    float m_cameraPitch;  // 0x10AE78 (named after its accessors; the name is not the original's)
    unsigned char m_cameraFreeMode;  // 0x10AE7C (named after its accessors; the name is not the original's)
    unsigned char m_hikariCurrent;  // 0x10AE7D (named after its accessors; the name is not the original's)
    unsigned short m_autoEventAfterLoad;  // 0x10AE7E (named after its accessors; the name is not the original's)
    unsigned char m_collectFlagNewVersion;  // 0x10AE80 (named after its accessors; the name is not the original's)
    unsigned char pad_10AE81[0x1];
    unsigned char m_cameraSide;  // 0x10AE82 (named after its accessors; the name is not the original's)
    // to 0x126D80: SDataGame::SDataGame's last store (a 0x8000-byte clear at 0x11ED80); GfDataStore keeps its
    // SDataOption right after its SDataGame (0x20 + 0x126D80 = getDataOption's 0x126DA0)
    // 0x10AE83 (Switch 2): which of the paired blades 1113/1114 is out, as m_hikariCurrent is for Pyra/Mythra
    // (GfDataBlade::fn_710027DA90/fn_710027DAC0; GfGameUtil::isBladeInVillage keeps 1113 out of the village while it
    // is set, 1114 while it is clear; creating blade 1113 clears it). The name is not the original's.
    unsigned char m_pairBladeCurrent;
    // 0x10AE84: the saved events and (0x1171D4) their count (GfDataEvent::isSavedEvent searches the first count rows'
    // event ids; the names are not the original's)
    SDataGameSavedEvent m_savedEvents[500];
    unsigned int m_savedEventCount;
    // 0x1171D8: the achievement popups queued while their blade could not show them (GfGameUtil::setupSaveAchievementPopup
    // queues up to 100, execSaveAchievementPopup shows and removes a blade's; the names are not the original's)
    SDataGameAchievementPopup m_achievementPopups[100];
    // 0x117368: 0x3E9F2CB8 once m_stampedArea was cleared: GfGameLoad's game loads (and
    // GfDataStore::checkAndReplaceGameData) store it and clear the area when it differs (the name is not the original's)
    unsigned int m_areaStamp;
    // 0x11736C: the add-on ids + 1 the game was saved with (GfDataUtil::saveAocVersion stores
    // GfDataAoc::getContentVersion(n) + 1, GfDataUtil::isInvalidVersionAoc compares; the name is not the original's)
    int m_aocIds[5];
    unsigned char pad_117380[0x2];
    // 0x117382: cleared whenever m_areaStamp is not 0x3E9F2CB8 (what it holds is not known; the name is not the
    // original's)
    unsigned char m_stampedArea[0x306];
    unsigned int m_achievementPopupCount;  // 0x117688: m_achievementPopups' count (the name is not the original's)
    // 0x11768C: the 16 drivers' arts records past the ones their data keeps (GfDataDriver::getDriverWeaponType and
    // getDriverArtsLevel index it like getSDataDriver's m_drivers; the name is not the original's)
    SDataDriverArtsEx m_driverArtsEx[16];
    // 0x11A8CC: the challenge battle records (GfGameArena::getSaveInfo() returns it, getSaveInfo(id, diff) a ChBtlDiff
    // of it, setupGame / getMenuInfo read and mark its rows; the constructor runs its clear; the name is not the
    // original's)
    SaveChBtl m_ruleTable;
    // 0x11B4CC: one record per row of GfBdatChrEnArrange's named-enemy range (gf::GfGameUtil::getNamedListIndex gives the row, 0 for
    // none): four times (the columns of modes 0, 1, 2 and 4: gf::GfGameUtil::getClearNamedTime / GfGameUtil::getClearNamedTime) and a flag byte with
    // one bit per mode (gf::GfGameUtil::isDefeatNamed). The type and names are not the original's.
    struct NamedRecord {
        unsigned int m_time[4];
        unsigned char m_flags;
        unsigned char pad_11[0x3];
    };
    NamedRecord m_namedRecords[300];
    // 0x11CC3C: the count GfDataEnemy::incEnemySuppress raises for enemies (arrange ids) 1500 and up, at [enemy - 1500]
    // (below 1500 the count is a 16-bit local flag; GfGameUtil::incEnemySuppress reads it through GfDataEnemy::getEnemySuppress). The
    // name is not the original's.
    unsigned short m_enemySuppressCount[800];
    // 0x11D27C: GfDataItem::getItemBoxExtend returns it; GfItemBox::initialize keeps it at +0x310 and clears its 0x1B04
    // bytes (named after its accessor; the type and name are not the original's)
    ItemBoxEx m_itemBoxExtend;
    // 0x11ED80 (Switch 2): a byte per wave battle that GfGameWaveBattle (unit_710054C580) moves 0 -> 1 -> 2
    // (fn_710054D520, fn_710054D4E0) for its wave index; the name is not the original's
    unsigned char m_waveBattleState[0x8000];
};
}  // namespace gf

#endif
