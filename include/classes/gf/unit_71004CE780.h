#ifndef CLASSES_GF_UNIT_71004CE780_H
#define CLASSES_GF_UNIT_71004CE780_H

#include "classes/gf/GfMenuObject.h"
#include "classes/ui/UIObjectListener.h"
#include "gf/GfMenuSequence.h"
#include "mm/mtl/IntrusivePtr.h"
#include "mm/mtl/UniquePtr.h"

namespace ui { struct EventData; }
namespace ui { class UICtrlRevolveSelect; class UISelectObjList; }

namespace gf {
class GfMenuBladeList;
class GfMenuCallContext;
class GfMenuIDList;
class GfMenuItemList;
class GfMenuReferenceNumber;
class GfMenuReferenceQuest;

// Switch 2 menu objects of unit_71004CE780 (no RTTI, no symbol, no Switch 1 counterpart). GfMenuManager's creator
// table news each one for the layout its comment names.
// The class names are not the original's: they spell the layout's name.

// table lbl_7100E3A690, 0x350 bytes, layout "mnu308_mercenary_plus_top", constructor fn_71004CE780
// GfMenuObjMercenaryTop's twin: the twin's fields at the twin's offsets (0x28-0x339) and the twin's code, plus a
// reward item list (0x340), a third blade list (0x348), a map-jump flag (0x33A) and the sequence step
// seqMapJump. The member, listener and field names are the twin's (they are not the original's).
class GfMenuObjMnu308MercenaryPlusTop : public ::gf::GfMenuObject {
public:
    class MainListener;
    class MissionListener;
    class ZoneListener;
    GfMenuObjMnu308MercenaryPlusTop(unsigned int handle);
    virtual ~GfMenuObjMnu308MercenaryPlusTop();  // slot 0
    virtual void initialize();  // slot 2
    virtual void finalize();  // slot 3
    virtual void update(const fw::UpdateInfo& info);  // slot 4
    void updateMissionList();  // the twin's: lists the zone's missions and shows the zone notice icons
    void refreshMissionList();  // the twin's: restyles the mission rows shown
    static void setDispUnitReady(unsigned int handle, unsigned int index);
    static void setDispUnitProgress(unsigned int handle, unsigned int index);
    static void setDispUnitReturn(unsigned int handle, unsigned int index);
    bool seqUnitBreak(float deltaTime);
    // fn_71004D1F50: asks common window 0x146 and on yes jumps (GfMenuObjMainMenu2::execMapJump) and closes
    // m_exitHandle (event 2), setting m_mapJumped (the name is not the original's)
    bool seqMapJump(float deltaTime);
    bool seqExit(float deltaTime);
    // the twin's inlined open helper (see GfMenuObjMercenaryTop::sendOpenOrMain; the name is not the original's)
    void sendOpenOrMain(unsigned int handle, int param);

    unsigned char pad_24[4];
    GfMenuIDList* m_zoneList;                  // 0x28
    GfMenuIDList* m_missionList;               // 0x30
    GfMenuBladeList* m_bladeList;              // 0x38
    GfMenuBladeList* m_bladeList2;             // 0x40
    ui::UISelectObjList* m_zoneSelect;         // 0x48
    ui::UICtrlRevolveSelect* m_zoneRevolve;    // 0x50
    float m_revolveStep;                       // 0x58
    ui::UISelectObjList* m_flagIcons;          // 0x60
    ui::UISelectObjList* m_noticeIcons;        // 0x68
    ui::UISelectObjList* m_missionSelect;      // 0x70
    // 0x78: the constructor zeroes it (Switch 2; the twin leaves it), no code of the class reads it
    unsigned char m_reserved[8];
    mm::mtl::IntrusivePtr<GfMenuReferenceNumber> m_zoneNumber;    // 0x80
    mm::mtl::IntrusivePtr<GfMenuReferenceNumber> m_rewardNumber;  // 0x88
    mm::mtl::IntrusivePtr<GfMenuReferenceQuest> m_quest;          // 0x90
    GfMenuCallContext* m_callContext;          // 0x98
    GfMenuSequence<GfMenuObjMnu308MercenaryPlusTop, 8> m_seq;  // 0xA0
    bool m_jobStarted;              // 0x328
    unsigned int m_exitHandle;      // 0x32C
    GfMenuCallContext* m_callContext2;  // 0x330
    bool m_canClose;                // 0x338
    bool m_formOpened;              // 0x339
    bool m_mapJumped;               // 0x33A: seqMapJump sets it; ZoneListener reads it (the name is not the original's)
    // 0x340: the list initialize's TXT_reward_item_* adapters show (the name is not the original's)
    mm::mtl::UniquePtr<GfMenuItemList> m_rewardItems;
    // 0x348: initialize creates and fills it (fn_71003EAD00) for the mission adapters (the name is not the original's)
    mm::mtl::UniquePtr<GfMenuBladeList> m_bladeList3;
};

// table lbl_7100E3A6D8: LAY_main's listener (the twin's MainListener; the name is not the original's)
class GfMenuObjMnu308MercenaryPlusTop::MainListener : public ::ui::UIObjectListener {
public:
    MainListener(GfMenuObjMnu308MercenaryPlusTop* owner) : m_reserved0C(), m_owner(owner) {}
    virtual ~MainListener() {}  // slot 0
    virtual void reciveEvent(ui::EventData const& event, unsigned int handle);  // slot 2
    unsigned char m_reserved0C[0x10];  // zeroed by the constructor
    GfMenuObjMnu308MercenaryPlusTop* m_owner;
};

// table lbl_7100E3A728: LAY_mis_sel's listener (the twin's MissionListener; the name is not the original's)
class GfMenuObjMnu308MercenaryPlusTop::MissionListener : public ::ui::UIObjectListener {
public:
    MissionListener(GfMenuObjMnu308MercenaryPlusTop* owner) : m_reserved0C(), m_owner(owner) {}
    virtual ~MissionListener() {}  // slot 0
    virtual void reciveEvent(ui::EventData const& event, unsigned int handle);  // slot 2
    unsigned char m_reserved0C[0x10];  // zeroed by the constructor
    GfMenuObjMnu308MercenaryPlusTop* m_owner;
};

// table lbl_7100E3A700: LAY_zone's listener (the twin's ZoneListener; the name is not the original's)
class GfMenuObjMnu308MercenaryPlusTop::ZoneListener : public ::ui::UIObjectListener {
public:
    ZoneListener(GfMenuObjMnu308MercenaryPlusTop* owner) : m_cursorMoved(0), m_reserved10(), m_owner(owner) {}
    virtual ~ZoneListener() {}  // slot 0
    virtual void reciveEvent(ui::EventData const& event, unsigned int handle);  // slot 2
    // 1 after a cursor move (6), 0 on 1 and 0xB; at 2 the selected zone's background reopens while it is 1 (the
    // twin's pad_0C; the name is not the original's)
    int m_cursorMoved;
    unsigned char m_reserved10[0xC];
    GfMenuObjMnu308MercenaryPlusTop* m_owner;
};
}  // namespace gf

#endif
