#ifndef CLASSES_GF_UNIT_71004C2FC0_H
#define CLASSES_GF_UNIT_71004C2FC0_H

#include "classes/gf/GfMenuObject.h"
#include "gf/GfMenuSequence.h"
#include "classes/ui/UIObjectListener.h"

namespace gf { class GfMenuCallContext; class GfMenuItemList; class GfMenuMissionAdapter; }
namespace ui { struct EventData; }

namespace gf {
// Switch 2 menu objects of unit_71004C2FC0 (no RTTI, no symbol, no Switch 1 counterpart). GfMenuManager's creator
// table news each one for the layout its comment names; only the constructor and size are known here.
// The class names are not the original's: they spell the layout's name.

// table lbl_7100E3A378, 0x320 bytes, layout "mnu311_result", constructor fn_71004C2FC0: the wave battle's result
// window (GfWaveBattleMenuContexts::fn_710055FD90 opens it with the battle's points through fn_71004C3100)
class GfMenuObjMnu311Result : public ::gf::GfMenuObject {
public:
    class RewardListener;
    class BonusListener;
    // what fn_71004C3100 hands LAY_reward's listener (event 0x101, a heap copy it frees). The caller value-initialises
    // it (0x25 bytes cleared) and fn_710056E8D0 fills it. The names are not the original's
    struct OpenParam {
        OpenParam() : m_missionRow(0), m_basePoints(), m_points(), m_amiiboBonus(false) {}
        unsigned int m_missionRow;     // the GfBdatMP MP_MissionList row (fn_71002389B0 up to fn_71002389C0)
        unsigned int m_basePoints[4];  // the points before the amiibo bonus (the bonus adapters show m_points over them)
        unsigned int m_points[4];      // the points earned (fn_7100367350 adds them)
        bool m_amiiboBonus;            // the amiibo bonus applies
    };
    GfMenuObjMnu311Result(unsigned int handle);
    virtual ~GfMenuObjMnu311Result();  // slot 0
    virtual void initialize();  // slot 2
    virtual void finalize();  // slot 3
    virtual void update(const fw::UpdateInfo& info);  // slot 4
    // fn_71004C3100: once GfMenuObjUtil::checkCCStart allows it and the attached object (0x94) is suspended, sends
    // LAY_reward a copy of the param (event 0x101), starts the context on it and opens it (0x21)
    static void fn_71004C3100(GfMenuCallContext* context, const OpenParam& param);
    // fn_71004C35A0: hides LAY_reward_bonus@01..03 (alpha 0, not displayed); initialize calls it
    void fn_71004C35A0();
    // fn_71004C3730: zeroes every point and bonus adapter (the point adapters without interpolation)
    void fn_71004C3730();
    // fn_71004C37E0: fades LAY_reward_bonus@01..03 in one after another (cmn_fade_motion_lr fade_in_l)
    void fn_71004C37E0();
    // fn_71004C38D0: counts the point adapters up to m_points (BonusListener, once the bonus has faded in)
    void fn_71004C38D0();
    // fn_71004C4480: job: with the amiibo bonus and fn_710052F7D0 still clear, gives item 0x6273 and opens
    // GfMenuObjSpecialAmiibo (fn_71004C4590 waits for it); else queues fn_71004C4630
    bool fn_71004C4480(float deltaTime);
    // fn_71004C46F0: job: queues fn_71004C4630
    bool fn_71004C46F0(float deltaTime);
    // fn_71004C4590: job: waits while the amiibo call context is active, then releases it and queues fn_71004C46F0
    bool fn_71004C4590(float deltaTime);
    // fn_71004C4630: job: adds the result (GfGameMercenaries::fn_7100367350), sets the mission's flag 1 when it can be
    // ordered, and closes LAY_reward (0x102)
    bool fn_71004C4630(float deltaTime);
    // LAY_reward's listener creates it on the result event (GfMenuItemList::create) and releases it on close; the
    // destructor does not (the name is not the original's)
    GfMenuItemList* m_itemList;
    GfMenuSequence<GfMenuObjMnu311Result, 8> m_seq;
    // set while LAY_reward closes (its fade-out's end), cleared when it opens; nothing reads it (the name is not the
    // original's)
    bool m_closing;
    // the OpenParam LAY_reward's listener stores (event 0x101): m_mission is the row's "MerMissionID"
    // (GfBdatMP::fn_7100238A00), 1 when the row is out of range (the names are not the original's)
    unsigned int m_missionRow;
    unsigned int m_mission;
    unsigned int m_basePoints[4];
    unsigned int m_points[4];
    bool m_amiiboBonus;
    GfMenuCallContext* m_callContext;  // the amiibo bonus's call context (the name is not the original's)
    // TXT_reward_point_list_num@01..03's and TXT_reward_bonus@01..03's adapters (the names are not the original's)
    GfMenuMissionAdapter* m_pointAdapters[3];
    GfMenuMissionAdapter* m_bonusAdapters[3];
};

// table lbl_7100E3A3C0: LAY_reward's listener, which initialize registers (the twin GfMenuObjMercenaryReport's
// RewardListener; the name is not the original's)
class GfMenuObjMnu311Result::RewardListener : public ::ui::UIObjectListener {
public:
    RewardListener(GfMenuObjMnu311Result* owner) : m_reserved0C(), m_owner(owner) {}
    virtual ~RewardListener() {}  // slot 0
    virtual void reciveEvent(ui::EventData const& event, unsigned int handle);  // slot 2
    unsigned char m_reserved0C[0x10];  // zeroed by the constructor, read by none of this listener's code
    GfMenuObjMnu311Result* m_owner;
};

// table lbl_7100E3A3E8: LAY_reward_bonus@03's listener, which initialize registers: the end of its fade-in (event 3,
// 1) counts the points up (the name is not the original's)
class GfMenuObjMnu311Result::BonusListener : public ::ui::UIObjectListener {
public:
    BonusListener(GfMenuObjMnu311Result* owner) : m_reserved0C(), m_owner(owner) {}
    virtual ~BonusListener() {}  // slot 0
    virtual void reciveEvent(ui::EventData const& event, unsigned int handle);  // slot 2
    unsigned char m_reserved0C[0x10];  // zeroed by the constructor, read by none of this listener's code
    GfMenuObjMnu311Result* m_owner;
};
}  // namespace gf

#endif
