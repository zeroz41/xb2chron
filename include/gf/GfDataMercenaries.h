#ifndef GF_GFDATAMERCENARIES_H
#define GF_GFDATAMERCENARIES_H

namespace mm { namespace mtl { template <typename, unsigned long> class FixedVector; }}
#include "classes/gf/GfFieldTime.h"
#include "gf/QuestID.h"

namespace gf {
// a mission's blade condition (GfDataMercenaries::getRequestCondition fills it; the field names are not the
// original's, they follow GfMenuMissionAdapter's update_MissionCond* callbacks)
struct GfRequestBladeData {
    int m_type;   // 1..7 (update_MissionCondIcon shows m_type - 1)
    int m_param;  // update_MissionCondParamIcon's icon (types 1, 3, 4)
    int m_level;  // update_MissionCondParam (type 2), update_MissionCondLv (types 5, 6)
    int m_count;  // the blades it needs (0 counts as 1)
};

// the mercenary team's data (functions, by its symbols)
class GfDataMercenaries {
public:
    // SCOM_POPUP::createMercenaryAdd puts it in its popup
    static unsigned int getMissionMapID(unsigned int mission);
    // a team, as the game data keeps them (0x28 bytes); the name is not the original's
    struct Team {
        // inline: addTeam pushes a new team with only its id set; Switch 1's copy carries the temporary's unset
        // bytes after m_missionEnd along, so the fields are set one by one
        explicit Team(unsigned int teamId)
            : m_members(), m_quest(), m_teamId(teamId), m_mission(0), m_secondCount(0), m_missionTime(),
              m_missionTimeTotal(), m_missionEnd(false) {}
        unsigned short m_members[6];  // its blades (getTeamMember; getTeamLeader reads the first)
        // the mission's quest (GfGameMercenaries::orderMission stores getMissionQuestID; the name is not the original's)
        QuestID m_quest;
        unsigned int m_teamId;  // what the functions that take a team id are given for it
        unsigned int m_mission;  // the mission it is on, 0 for none (getTeamMission; the name is not the original's)
        // the seconds decTeamMissionTime counts toward m_missionTime (orderMission zeroes it; the name is not the
        // original's)
        float m_secondCount;
        ElapseTime m_missionTime;  // getTeamMissionTime(teamId) (the name is not the original's)
        // the mission's whole time (GfGameMercenaries::orderMission stores it with m_missionTime; the name is not
        // the original's)
        ElapseTime m_missionTimeTotal;
        // GfGameMercenaries::checkTeamMissionComplete clears it as it completes the mission (the name is not the
        // original's)
        bool m_missionEnd;
        unsigned char pad_25[0x3];
    };
    static int getLevel();  // up to 5 (GfMenuGameAdapter::update_MercenariesPoint shows no points at 5)
    static int getPoint();
    static int getPointMax();
    static unsigned int getTeamNum();
    static Team* getTeamByIndex(unsigned int index);
    static Team* getTeamByTeamID(unsigned int teamId);
    static Team* getTeamByMissionID(unsigned int mission);
    static bool isTeamStateEmpty(unsigned int teamId);
    static bool isTeamStateReward(unsigned int teamId);  // the team is back with a reward to collect
    // the teams on a zone's missions, working on them or done with them
    static bool getTeamByZoneMissionWorking(mm::mtl::FixedVector<unsigned short, 3>& teams, unsigned int zone);
    static bool getTeamByZoneMissionComplete(mm::mtl::FixedVector<unsigned short, 3>& teams, unsigned int zone);
    static bool isTeamStateExpedition(unsigned int teamId);  // the team is away on a mission
    static int getMissionCategory(unsigned int mission);
    static bool isNewMission(unsigned int mission);
    static unsigned int getTeamIDByMissionID(unsigned int mission);  // 0 when no team is on it
    static bool isMissionComplete(unsigned int mission);
    static bool isMissionCompleteFlag(unsigned int mission);
    static bool isMissionOrderParty(unsigned int mission);
    static bool isMissionOrderTeam(unsigned int mission);
    static bool isOrderOnlyOne(unsigned int mission);
    // a mission's message ids: its title, its zone
    static bool getMsgTitleName(unsigned char*& bdat, unsigned int& id, unsigned int mission);
    static bool getMsgZoneName(unsigned char*& bdat, unsigned int& id, unsigned int mission);
    static bool getMsgSummaryName(unsigned char*& bdat, unsigned int& id, unsigned int mission);
    static bool getFieldSkillInfo(unsigned char*& bdat, unsigned int& id, unsigned int mission, unsigned int slot);
    // Switch 2: getFieldSkillInfo for a mission's MP_MissionList row (it follows getFieldSkillInfo; the mission
    // adapter's callbacks call it with the row when the adapter has one, see GfMenuMissionAdapter::m_missionRow)
    // Switch 2: the field skill of a mission's slot (0-2): its MP_MissionList row's "FSkillID1-3" when the row has
    // one, else getFieldSkill1-3 of the mission; 0 for another slot. fn_71002A11D0 and two menu callers call it
    static unsigned int fn_71002A0FD0(unsigned int mission, unsigned int row, unsigned int slot);
    static bool fn_71002A11D0(unsigned char*& bdat, unsigned int& id, unsigned int mission, unsigned int row,
                              unsigned int slot);
    static unsigned int getFieldSkill(unsigned int mission, unsigned int slot);
    static unsigned int getFieldSkill1(unsigned int mission);
    static unsigned int getFieldSkill2(unsigned int mission);
    static unsigned int getFieldSkill3(unsigned int mission);
    static unsigned int getStartMissionID();
    static QuestID getMissionQuestID(unsigned int mission);
    static unsigned int getMissionTime(unsigned int mission);
    static bool getRequestCondition(GfRequestBladeData& data, unsigned int mission, unsigned int slot);
    // Switch 2: getRequestCondition for a mission's MP_MissionList row (it follows getRequestCondition: the task's
    // "TaskType%d"/"TaskID%d" of the row, then the same Request* columns); same callers as fn_71002A11D0
    static bool fn_71002A15F0(GfRequestBladeData& data, unsigned int mission, unsigned int row, unsigned int slot);
    // the first blade (1001-1422) a party condition of the task after the mission's quest names, 0 for none
    static unsigned int getBladeWithLeader(unsigned int mission);
    static bool isValidTeamID(unsigned int teamId);
    static unsigned int getTeamLeader(unsigned int teamId);  // the team's leader blade, 0 for none
    static unsigned int getTeamMission(unsigned int teamId);  // the mission the team is on, 0 for none
    static unsigned int getMissionZoneID(unsigned int mission);
    static ElapseTime getTeamMissionTime(unsigned int teamId);  // the time the team's mission still takes
    static unsigned int getTeamPower(unsigned int teamId);
    static int getTeamMaleNum(unsigned int teamId);
    static int getTeamFemaleNum(unsigned int teamId);
    static int getTeamAnimalNum(unsigned int teamId);
    static unsigned short* getTeamMember(unsigned int teamId);  // the team's six blades
    static unsigned int getTeamID(unsigned int blade);  // the team the blade is in, 0 for none
    static unsigned int getMissionIdByBlade(unsigned int blade);  // (symbols)
    static unsigned int getPointLimit();
    static void setLevel(unsigned int level);
    static void setPoint(unsigned int point);
    static unsigned int getMissionFlag(unsigned int mission);
    static void setMissionCompleteFlag(unsigned int mission);
    static void clearNewMission(unsigned int mission);
    static unsigned int getLevelMax();
    static unsigned int getEndMissionID();  // QuestListAcc::getFLD_MercenariesMissionEnd
    static bool getReserver(mm::mtl::FixedVector<unsigned short, 422>& list);  // false for none
    static unsigned int getTeamMax();
    static void addTeam();
    // counts the frame time toward the team's mission time; true when that time just ran out
    static bool decTeamMissionTime(unsigned int teamId, float time);
    static void setMissionFlag(unsigned int mission, unsigned int flag);
    static int getMissionTaskType(unsigned int mission);
    // the reward set of the mission's quest: B once the mission was completed and is repeatable, else A
    static unsigned int getMissionRewardID(unsigned int mission);
    // the purpose of the quest that follows the mission's quest (0 for none)
    static unsigned int getMissionPurposeID(unsigned int mission);
    // the time (minutes) the team would take for the mission
    static unsigned int getTeamMissionTime(unsigned int teamId, unsigned int mission);
    static unsigned int getMissionByQuestID(QuestID quest);  // 0 for none
    // a team preset (12 bytes: GfMenuObjMercenaryForm::seqPresetSave stores six blades, steps by 12); the name is not
    // the original's
    struct Preset {
        unsigned short m_blades[6];
    };
    static Preset* getPreset(unsigned int index);
    // QuestListAcc's mercenaries config value 16 plus five times local flag (4, 2)
    static unsigned int getRewardAchievmentRatio();
    // 24 per mercenary level (local flag (4, 2)) plus 24, and 48 more once the game was cleared
    static unsigned int getReserverMax();
    // whether a mission can be ordered: true while its local flag (type 4, mission + 5) is 0 (and for mission 0),
    // at state 4 whether it is repeatable, else false
    static bool isEnableOrder(unsigned int mission);
};
}  // namespace gf

#endif
