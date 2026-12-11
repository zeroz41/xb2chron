#ifndef CLASSES_GF_UNIT_71004C2FC0_H
#define CLASSES_GF_UNIT_71004C2FC0_H

#include "classes/gf/GfMenuObject.h"
#include "gf/GfMenuSequence.h"

namespace gf { class GfMenuCallContext; class GfMenuItemList; class GfMenuMissionAdapter; }

namespace gf {
// Switch 2 menu objects of unit_71004C2FC0 (no RTTI, no symbol, no Switch 1 counterpart). GfMenuManager's creator
// table news each one for the layout its comment names; only the constructor and size are known here.
// The class names are not the original's: they spell the layout's name.

// table lbl_7100E3A378, 0x320 bytes, layout "mnu311_result", constructor fn_71004C2FC0
class GfMenuObjMnu311Result : public ::gf::GfMenuObject {
public:
    GfMenuObjMnu311Result(unsigned int handle);
    virtual ~GfMenuObjMnu311Result();  // slot 0
    virtual void initialize();  // slot 2 (fn_71004C3230, not written yet)
    virtual void finalize();  // slot 3
    virtual void update(const fw::UpdateInfo& info);  // slot 4
    // fn_71004C46F0: job: queues fn_71004C4630
    bool fn_71004C46F0(float deltaTime);
    // fn_71004C4590: job: waits while the amiibo call context is active, then releases it and queues fn_71004C46F0
    bool fn_71004C4590(float deltaTime);
    // fn_71004C4630: job: hands the result to the mercenary mission's reward and closes LAY_reward (not written yet)
    bool fn_71004C4630(float deltaTime);
    // LAY_reward's listener creates it on the result event (GfMenuItemList::create) and releases it on close; the
    // destructor does not (the name is not the original's)
    GfMenuItemList* m_itemList;
    GfMenuSequence<GfMenuObjMnu311Result, 8> m_seq;
    bool m_listenerFlag;  // cleared by LAY_reward's listener (its meaning is not known; the name is not the original's)
    // the result event's parameter block (fn_71004C3100 copies it; LAY_reward's listener stores it here): the first
    // word, the mission (GfDataMercenaries::isEnableOrder), four more words and the four point values the reward
    // adapters show, and whether the amiibo bonus applies (the names are not the original's)
    int m_resultKind;
    unsigned int m_mission;
    int m_resultValues[4];
    int m_points[4];
    bool m_amiiboBonus;
    GfMenuCallContext* m_callContext;  // the amiibo bonus's call context (the name is not the original's)
    // TXT_reward_point_list_num@01..03's and TXT_reward_bonus@01..03's adapters (the names are not the original's)
    GfMenuMissionAdapter* m_pointAdapters[3];
    GfMenuMissionAdapter* m_bonusAdapters[3];
};
}  // namespace gf

#endif
