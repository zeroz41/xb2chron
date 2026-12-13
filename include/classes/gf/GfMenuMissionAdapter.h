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
    // Switch 2 adds the last argument (the createFrom* functions pass false, their fn_ twins true): create keeps it
    // in m_useMissionList and, when set, finds m_missionRow and copies the object's text into m_texts[0]; 0x71003B9D40
    static GfMenuMissionAdapter* create(unsigned int handle, unsigned int type, unsigned int mission, bool changed,
                                        bool findRow);
    static GfMenuMissionAdapter* createFromList(unsigned int handle, unsigned int type, GfMenuIDList* list,
                                                unsigned int index, GfMenuBladeList* bladeList, bool changed);
    static GfMenuMissionAdapter* createFromReference(unsigned int handle, unsigned int type,
                                                     mm::mtl::IntrusivePtr<GfMenuReferenceNumber> reference,
                                                     bool changed);
    static GfMenuMissionAdapter* createFromReferenceMission(unsigned int handle, unsigned int type, unsigned int slot,
                                                            bool changed);
    // Switch 2: createFromList, createFromReference and createFromReferenceMission that have create find the
    // MP_MissionList row (create's last argument true), and a ReferenceMission one that keeps a blade list
    static GfMenuMissionAdapter* fn_71003BCCB0(unsigned int handle, unsigned int type, GfMenuIDList* list,
                                               unsigned int index, GfMenuBladeList* bladeList, bool changed);
    static GfMenuMissionAdapter* fn_71003BCE90(unsigned int handle, unsigned int type,
                                               mm::mtl::IntrusivePtr<GfMenuReferenceNumber> reference, bool changed);
    static GfMenuMissionAdapter* fn_71003BD030(unsigned int handle, unsigned int type, unsigned int slot,
                                               bool changed);
    // 2.0.0's createFromReferenceMissionBladeList has the same shape but also takes a slot (Switch 2 has none), so
    // the name is not taken
    static GfMenuMissionAdapter* fn_71003BD0D0(unsigned int handle, unsigned int type, GfMenuBladeList* bladeList,
                                               bool changed);
    // Switch 2: sets m_reservedF0, asks for an update and clears a number plugin's update bit 1
    void fn_71003BD180(unsigned int value);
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
    // Switch 2's display callbacks after update_MissionFieldSkillBladeMax (no symbols name them):
    // the MP_MissionList row's kind: menu_ms 0x76B with a "CollectionMissionID", 0x76A with a "DefenseMissionID",
    // else 0x769
    bool fn_71003BC160();
    // update_MissionSummary2 with the MP_MissionList row's "Summary" (menu_mercenaries_plus_ms) first
    bool fn_71003BC230();
    // 2 complete (isMissionCompleteFlag), 0 new, 1 a team is on it; nothing otherwise
    bool fn_71003BC350();
    // the MP_MissionList row's difficulty (fn_7100562200) as 2n-1, for the blades of m_bladeList
    bool fn_71003BC3D0();
    // three numbers of the MP_MissionList row (fn_710056E590, fn_710056E6A0, fn_710056E930)
    bool fn_71003BC480();
    bool fn_71003BC4C0();
    bool fn_71003BC500();
    // the same numbers with a second (fn_710056EA10, fn_710056EB60, fn_710056ECB0) formatted by m_texts[0] into
    // m_texts[1] or [2], the two taking turns (m_textFlip)
    bool fn_71003BC540();
    bool fn_71003BC600();
    bool fn_71003BC6C0();
    bool fn_71003BC780();  // shows m_reservedF0
    bool fn_71003BC7A0();  // m_reservedF0 / 10 as "n.d" by m_texts[0] (a comma for some languages)
    // formats whole and decimal as "whole.decimal" by m_texts[0] into m_texts[idx] (a decimal comma for the
    // languages that write one), empties m_texts[otherIdx] and returns the text (inline: fn_71003BC7A0 inlines it
    // once per m_textFlip value; the name is not the original's)
    const char* setDecimalText(int idx, int otherIdx, unsigned int whole, unsigned int decimal);
    // formats value and bonus by m_texts[0] into m_texts[idx], empties m_texts[otherIdx] and returns the text (inline:
    // fn_71003BC540, fn_71003BC600 and fn_71003BC6C0 inline it once per m_textFlip value; the name is not the original's)
    const char* setPairText(int idx, int otherIdx, unsigned int value, unsigned int bonus);
    // fn_71005633C0's rate for the row and m_bladeList: scaled by fn_7100563C00() / 150, its message below 100, its
    // message from 100 on
    bool fn_71003BCA20();
    bool fn_71003BCA90();
    bool fn_71003BCB30();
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
    // which of m_texts[1] and [2] the formatting callbacks fill next (they flip it); the name is not the original's
    bool m_textFlip;
    // the constructor clears it, fn_71003BD180 sets it, fn_71003BC780 and fn_71003BC7A0 show it (not the original's name)
    unsigned int m_reservedF0;
};

// Switch 2, placeholder name (no symbol; free or a static member of the adapter class fn_71003B94B0 makes, table
// lbl_7100E31EA8, which no header declares yet): makes that adapter on handle for type (flag passed on) and gives it
// two converters of table lbl_7100E31F18 over the references (its 0x80 and 0x88). GfMenuObjMnu323Tips::initialize
// calls it for TXT_title, TXT_mes, TXT_page and IMG_thumb with the tips id and page references.
void fn_71003B9850(unsigned int handle, unsigned int type, mm::mtl::IntrusivePtr<GfMenuReferenceNumber> first,
                   mm::mtl::IntrusivePtr<GfMenuReferenceNumber> second, bool flag);
}  // namespace gf

#endif
