#ifndef CLASSES_GF_GFMENUMISSIONADAPTER_H
#define CLASSES_GF_GFMENUMISSIONADAPTER_H

#include "classes/gf/GfMenuAdapter.h"
#include "mm/mtl/Delegate.h"
#include "gf/GfDataMercenaries.h"
#include "mm/mtl/IntrusivePtr.h"
#include "mm/mtl/FixStr.h"

namespace fw { class UpdateInfo; }
namespace ui { class UIObjectPlugin; }
namespace gf { class GfMenuBladeList; class GfMenuIDList; class GfMenuReferenceNumber; }

namespace gf {
// table 0x7100B5D200; create constructs it as a GfMenuAdapter, then installs this table. A mercenary mission's
// display.
class GfMenuMissionAdapter : public ::gf::GfMenuAdapter {
public:
    // where update takes the mission from (1.0.0's IConverter; its slot 2 gives the mission id)
    class IConverter {
    public:
        virtual ~IConverter();  // slot 0
        virtual unsigned int getMissionId() = 0;  // slot 2
    };
    class ListConverter;
    class MissionListConverter;
    class ReferenceConverter;
    class ReferenceMissionConverter;
    // a display callback and the plugin create makes for it (the table at 0x7100B5D228, in create's type order)
    struct TypeSetup {
        bool (GfMenuMissionAdapter::*func)();
        GfMenuAdapter::PluginSetup plugin;
    };
    // Switch 2 has it out of line (0x71003B9C00, before create)
    GfMenuMissionAdapter(ui::UIObjectPlugin* plugin, bool changed);
    virtual ~GfMenuMissionAdapter();  // slot 0
    virtual void update(fw::UpdateInfo const&);  // slot 2
    // Switch 2 adds the last argument (the createFrom* functions pass false; set, create stores the flag at 0x7c and
    // finds the GfBdatBlade row whose value equals the mission, see pad_5c); 0x71003B9D40
    static GfMenuMissionAdapter* create(unsigned int handle, unsigned int type, unsigned int mission, bool changed,
                                        bool findRow);
    static GfMenuMissionAdapter* createFromList(unsigned int handle, unsigned int type, GfMenuIDList* list,
                                                unsigned int index, GfMenuBladeList* bladeList, bool changed);
    static GfMenuMissionAdapter* createFromReference(unsigned int handle, unsigned int type,
                                                     mm::mtl::IntrusivePtr<GfMenuReferenceNumber> reference,
                                                     bool changed);
    static GfMenuMissionAdapter* createFromReferenceMission(unsigned int handle, unsigned int type, unsigned int slot,
                                                            bool changed);
    // inline: 1.0.0 has it out of line (0x71003AE890, then complete was 2), 3.0.1 none. Where the mission stands:
    // 0 open, 1 a team (or with party, the party) is on it, 2 its team is back with the reward, 3 complete
    int getStat(unsigned int mission, bool party) {
        unsigned int team = GfDataMercenaries::getTeamIDByMissionID(mission);
        if (team == 0 && party && GfDataMercenaries::isMissionOrderParty(mission)) {
            return 1;
        }
        if (team != 0) {
            return GfDataMercenaries::isTeamStateReward(team) ? 2 : 1;
        }
        return GfDataMercenaries::isMissionComplete(mission) ? 3 : 0;
    }
    bool update_MissionName();
    // 2.0.0's symbols name them. What they do: show the mission's summary (GfDataMercenaries:: getMsgSummaryName) or,
    // for a complete mission or a team back with its reward, its quest's result (GfDataQuest::getResult of
    // GfDataMercenaries::getMissionQuestID); update_MissionSummary2 takes the result only for a complete mission with
    // no team.
    bool update_MissionSummary();
    bool update_MissionSummary2();
    bool update_MissionCategoryIcon();
    bool update_MissionTime();
    bool update_MissionTimeRemain();
    bool update_MissionStatusIcon();
    bool update_MissionStatus();
    bool update_MissionStatusColor();
    bool update_MissionRewardGold();
    bool update_MissionRewardGoldBonus();
    bool update_MissionRewardExp();
    bool update_MissionRewardZone();
    bool update_MissionRewardZonePoint();
    bool update_MissionRewardZonePointBonus();
    bool update_MissionRewardIdeaPoint();
    bool update_MissionRewardMerPoint();
    bool update_MissionFieldSkill();
    bool update_MissionCond();
    bool update_MissionCondIcon();
    bool update_MissionCondParam();
    bool update_MissionCondLv();
    bool update_MissionCondParamIcon();
    bool update_MissionCondBladeMax();
    bool update_MissionCondBladeCount();
    bool update_MissionCondCheckIcon();
    bool update_MissionCondCheckDisp();
    bool update_MissionTeamIcon();
    bool update_MissionPartyIcon();
    bool update_MissionStateIcon();
    bool update_MissionNewDisp();
    bool update_MissionProgressDisp();
    bool update_MissionFieldSkillDisp();
    bool update_MissionFieldSkillColor();
    bool update_MemberFieldSkillLv();
    bool update_MemberFieldSkillColor();
    bool update_MissionTimeOriginal();
    bool update_MissionTimeAdjust();
    bool update_MissionFieldSkillLevelCount();
    bool update_MissionFieldSkillBladeCount();
    bool update_MissionFieldSkillBladeMax();
    // Switch 2: m_missionRow = the MP_MissionList row whose "MerMissionID" is m_missionId (create and update inline
    // it; the name is not the original's)
    void findMissionRow();
    // the condition in slot m_slot: Switch 2 reads it from the mission's MP_MissionList row when create was asked to
    // find one (the condition callbacks all inline it; the name is not the original's)
    bool getCondition(GfRequestBladeData& data) {
        if (m_useMissionList == true && m_missionRow != 0) {
            return GfDataMercenaries::fn_71002A15F0(data, m_missionId, m_missionRow, m_slot);
        }
        return GfDataMercenaries::getRequestCondition(data, m_missionId, m_slot);
    }

    // the field names are not the original's: create sets the callback and the mission, update takes the
    // mission from the converter and keeps getStat's answer
    mm::mtl::Delegate<bool()> m_update;
    IConverter* m_converter;  // owned
    unsigned int m_missionId;
    // Switch 2: the MP_MissionList row whose "MerMissionID" (GfBdatMP::fn_7100238A00) is m_missionId, 0 for none;
    // create (when asked) and update look it up. The name is not the original's.
    unsigned int m_missionRow;
    int m_stat;  // getStat(m_missionId, false) as update last saw it
    // the team member (index into GfDataMercenaries::getTeamMember) the MemberFieldSkill callbacks show; the name is
    // not the original's
    unsigned int m_member;
    int m_condType;  // update_MissionCondParamIcon shows the condition only when it is of this type
    GfMenuBladeList* m_bladeList;  // referenced; the blades the condition callbacks count
    int m_slot;  // the condition or field skill slot the callbacks show (0..2)
    // Switch 2 (0xF8 bytes, constructor 0x71003B9C00): create's last argument; the condition and field skill
    // callbacks then read the m_missionRow row. The name is not the original's.
    bool m_useMissionList;
    // Switch 2: texts create copies from the object (the first: the object's text, for types 48-50 and 52); the
    // name is not the original's
    mm::mtl::FixStr<32> m_texts[3];
    bool m_reservedEC;  // the constructor clears it (not the original's name)
    int m_reservedF0;   // the constructor clears it; a Switch 2 callback (0x71003BC780) shows it (not the original's name)
};
}  // namespace gf

#endif
