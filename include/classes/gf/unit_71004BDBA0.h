#ifndef CLASSES_GF_UNIT_71004BDBA0_H
#define CLASSES_GF_UNIT_71004BDBA0_H

#include "classes/gf/GfMenuObject.h"
#include "classes/ui/UIObjectListener.h"
#include "gf/MenuOffset.h"
#include "gf/GfMenuSequence.h"
#include "gf/GfMenuObjUtil.h"

namespace gf { class GF_OBJ_HANDLE; }
namespace gf { class GfMenuCallContext; }
namespace ui { struct EventData; }

namespace gf {
// Switch 2 menu objects of unit_71004BDBA0 (no RTTI, no symbol, no Switch 1 counterpart). GfMenuManager's creator
// table news each one for the layout its comment names; only the constructor and size are known here.
// The class names are not the original's: they spell the layout's name.

// table lbl_7100E3A200, 0x28 bytes, layout "mnu304_pcstatus", constructor fn_71004C0D60
class GfMenuObjMnu304PcStatus : public ::gf::GfMenuObject {
public:
    GfMenuObjMnu304PcStatus(unsigned int handle);
    virtual ~GfMenuObjMnu304PcStatus();  // slot 0
    virtual void initialize();  // slot 2
    virtual void finalize();  // slot 3
    virtual void update(const fw::UpdateInfo& info);  // slot 4
    virtual void reloadParam();  // slot 5
    // static calls on the menu attached under 0x8B, the id its initialize (fn_71004C0E10) attaches it under:
    // GfWaveBattleMenuContexts calls them (the names are placeholders)
    // opens it (event 0x21) and starts context on it; always true
    static bool fn_71004C0C70(GfMenuCallContext* context);
    // closes it (event 0x22) unless it is missing or terminated
    static void fn_71004C0CF0();
    class MainListener;
};

// table lbl_7100E3A248: LAY_main's listener, which initialize (fn_71004C0E10) registers (the name is not the
// original's): fades LAY_main in (0x21) and out (0x22), and plays IMG_pinch's wait_loop while event 0xD's level is
// 1 or 2
class GfMenuObjMnu304PcStatus::MainListener : public ::ui::UIObjectListener {
public:
    MainListener(GfMenuObjMnu304PcStatus* owner) : m_reserved0C(), m_owner(owner) {}
    virtual ~MainListener() {}  // slot 0
    virtual void reciveEvent(ui::EventData const& event, unsigned int handle);  // slot 2
    unsigned char m_reserved0C[0x10];  // zeroed by the constructor, read by none of this listener's code
    GfMenuObjMnu304PcStatus* m_owner;
};

// table lbl_7100E3A120, 0xE8 bytes, layout "mnu306_mission_details", constructor fn_71004BE9B0
class GfMenuObjMnu306MissionDetails : public ::gf::GfMenuObject {
public:
    GfMenuObjMnu306MissionDetails(unsigned int handle);
    virtual ~GfMenuObjMnu306MissionDetails();  // slot 0
    // static calls on the menu attached under 0x8E, the id its initialize (fn_71004BEA70) attaches it under:
    // GfWaveBattleMenuContexts calls them (the names are placeholders)
    class MainListener;
    virtual void initialize();  // slot 2
    virtual void finalize();  // slot 3
    virtual void update(const fw::UpdateInfo& info);  // slot 4
    // starts context on the attached menu and shows it (event 0x21) unless it is missing or terminated
    static void fn_71004BF060(GfMenuCallContext* context);
    // hides it (event 0x22) unless it is missing or terminated
    static void fn_71004BF0F0();
    // (the field names below are not the original's)
    unsigned int m_main;  // LAY_main, which initialize attaches under 0x8E
    GfMenuObjUtil::CtrlParam m_fadeIn;   // the listener's show (event 0x21): cmn_fade_motion_lr fade_in_r_early
    GfMenuObjUtil::CtrlParam m_fadeOut;  // the listener's hide (event 0x22): fade_out_r_early, start flags 10
};

// table lbl_7100E3A168: LAY_main's listener (the name is not the original's)
class GfMenuObjMnu306MissionDetails::MainListener : public ::ui::UIObjectListener {
public:
    MainListener(GfMenuObjMnu306MissionDetails* owner) : m_shown(0), m_reserved10(), m_owner(owner) {}
    virtual ~MainListener() {}  // slot 0
    virtual void reciveEvent(ui::EventData const& event, unsigned int handle);  // slot 2
    int m_shown;  // 1 from the show (0x21) until a hide (0x22) or event 1: events 3 and 0xC then hide LAY_main
    unsigned char m_reserved10[0xC];  // zeroed by the constructor, read by none of this listener's code
    GfMenuObjMnu306MissionDetails* m_owner;
};

// table lbl_7100E3A2E0, 0x378 bytes, layout "mnu308_mercenary_plus_rpt", constructor fn_71004C1660
class GfMenuObjMnu308MercenaryPlusRpt : public ::gf::GfMenuObject {
public:
    GfMenuObjMnu308MercenaryPlusRpt(unsigned int handle);
    virtual ~GfMenuObjMnu308MercenaryPlusRpt();  // slot 0
    unsigned char pad_28[0x350];  // its fields are not written yet
};

// table lbl_7100E3A270, 0x28 bytes, layout "mnu312_pctarget", constructor fn_71004C13C0
class GfMenuObjMnu312PcTarget : public ::gf::GfMenuObject {
public:
    class MainListener;
    // what fn_71004C11C0 opens an icon with (the names are not the original's)
    struct OpenParam {
        GF_OBJ_HANDLE* m_obj;  // the object the icon follows
        MenuOffset m_offset;
    };
    GfMenuObjMnu312PcTarget(unsigned int handle);
    virtual ~GfMenuObjMnu312PcTarget();  // slot 0
    virtual void initialize();  // slot 2
    virtual void finalize();  // slot 3
    virtual void update(const fw::UpdateInfo& info);  // slot 4
    virtual void reloadParam();  // slot 5
    // static calls on the menu attached under 0x95, the id its initialize (fn_71004C1470) attaches it under:
    // GfWaveBattleMenuContexts calls them (the names are placeholders)
    // duplicates LAY_icon, follows param's object with it and starts context on it; always true
    static bool fn_71004C11C0(GfMenuCallContext* context, const OpenParam& param);
    // closes the icon a running context opened (event 0x22 to LAY_main)
    static void fn_71004C12C0(GfMenuCallContext* context);
    static void fn_71004C1370(bool disp);
};

// table lbl_7100E3A2B8: LAY_main's listener (the name is not the original's)
class GfMenuObjMnu312PcTarget::MainListener : public ::ui::UIObjectListener {
public:
    MainListener(GfMenuObjMnu312PcTarget* owner) : m_reserved0C(), m_owner(owner) {}
    virtual ~MainListener() {}  // slot 0
    virtual void reciveEvent(ui::EventData const& event, unsigned int handle);  // slot 2
    unsigned char m_reserved0C[0x10];  // zeroed by the constructor, read by none of this listener's code
    GfMenuObjMnu312PcTarget* m_owner;
};

// table lbl_7100E3A028, 0x28 bytes, layout "mnu313_fieldgimmick", constructor fn_71004BDE40
// (attached object 0x96: LAY_main, whose duplicated LAY_escort_target, LAY_locked_target and LAY_unlockable_target
// children follow field objects; GfWaveBattleMenuContexts drives it)
class GfMenuObjMnu313FieldGimmick : public ::gf::GfMenuObject {
public:
    class MainListener;
    // what fn_71004BDBA0 opens a target with (the names are not the original's)
    struct OpenParam {
        GF_OBJ_HANDLE* m_obj;  // the object the target follows
        unsigned char m_kind;  // 0 escort (with IMG_hp_gauge), 1 locked, 2 unlockable (with IMG_face)
        MenuOffset m_offset;
    };
    GfMenuObjMnu313FieldGimmick(unsigned int handle);
    virtual ~GfMenuObjMnu313FieldGimmick();  // slot 0
    virtual void initialize();  // slot 2
    virtual void finalize();  // slot 3
    virtual void update(const fw::UpdateInfo& info);  // slot 4
    virtual void reloadParam();  // slot 5
    // duplicates the kind's target layout, follows param's object with it and starts context on it; false for a
    // kind past 2
    static bool fn_71004BDBA0(GfMenuCallContext* context, const OpenParam& param);
    // closes the target of that kind a running context opened (event 0x22 to LAY_main)
    static void fn_71004BDD30(GfMenuCallContext* context, unsigned char kind);
    // shows or hides LAY_main
    static void fn_71004BDDF0(bool disp);
};

// table lbl_7100E3A070: LAY_main's listener (the name is not the original's)
class GfMenuObjMnu313FieldGimmick::MainListener : public ::ui::UIObjectListener {
public:
    MainListener(GfMenuObjMnu313FieldGimmick* owner) : m_reserved0C(), m_owner(owner) {}
    virtual ~MainListener() {}  // slot 0
    virtual void reciveEvent(ui::EventData const& event, unsigned int handle);  // slot 2
    unsigned char m_reserved0C[0x10];  // zeroed by the constructor, read by none of this listener's code
    GfMenuObjMnu313FieldGimmick* m_owner;
};

// table lbl_7100E3A190, 0x18B8 bytes, layout "mnu314_pcgauge", constructor fn_71004BF380
class GfMenuObjMnu314PcGauge : public ::gf::GfMenuObject {
public:
    GfMenuObjMnu314PcGauge(unsigned int handle);
    virtual ~GfMenuObjMnu314PcGauge();  // slot 0
    // static calls on the menu attached under 0x97, the id its initialize (fn_71004BF640) attaches it under:
    // GfWaveBattleMenuContexts calls them (the names are placeholders)
    static void fn_71004BF1B0(GfMenuCallContext* context);
    static void fn_71004BF230();
    static void fn_71004BF2A0();
    static void fn_71004BF310();
    unsigned char pad_28[0x1890];  // its fields are not written yet
};

// table lbl_7100E3A0B0, 0x188 bytes, layout "mnu324_help_hud", constructor fn_71004BE1E0
// (attached object 0x98: LAY_main, whose LAY_help pages IMG_help; Switch 1's GfMenuObjHelpHud has the same parts)
class GfMenuObjMnu324HelpHud : public ::gf::GfMenuObject {
public:
    class MainListener;
    GfMenuObjMnu324HelpHud(unsigned int handle);
    virtual ~GfMenuObjMnu324HelpHud();  // slot 0
    virtual void initialize();  // slot 2
    virtual void finalize();  // slot 3
    virtual void update(const fw::UpdateInfo& info);  // slot 4
    virtual void reloadParam();  // slot 5
    // starts context on LAY_main (event 0x21: the listener opens LAY_help on page 1); false when it is missing or
    // terminated, or context does not start
    static bool fn_71004BE120(GfMenuCallContext* context);
    // m_seq's jobs (the listener queues them): IMG_help shows m_page, waits for it to stream, fades in, waits for the
    // fade; fades out, waits, closes LAY_help (event 0x22)
    bool fn_71004BE6D0(float deltaTime);
    bool fn_71004BE730(float deltaTime);
    bool fn_71004BE790(float deltaTime);
    bool fn_71004BE830(float deltaTime);
    bool fn_71004BE880(float deltaTime);
    bool fn_71004BE920(float deltaTime);

    GfMenuSequence<GfMenuObjMnu324HelpHud, 4> m_seq;
    int m_ctrl;  // the IMG_help fade fn_71004BE790 or fn_71004BE880 started, -1 once done (the name is not the original's)
    int m_page;  // the help page IMG_help shows: 0 none, 1 (the name is not the original's)
};

// table lbl_7100E3A0F8: LAY_main's listener (the name is not the original's)
class GfMenuObjMnu324HelpHud::MainListener : public ::ui::UIObjectListener {
public:
    MainListener(GfMenuObjMnu324HelpHud* owner) : m_open(0), m_reserved10(), m_owner(owner) {}
    virtual ~MainListener() {}  // slot 0
    virtual void reciveEvent(ui::EventData const& event, unsigned int handle);  // slot 2
    unsigned int m_open;  // 1 between its open (0x21) and close (0x22) events (the name is not the original's)
    unsigned char m_reserved10[0xC];  // zeroed by the constructor, read by none of this listener's code
    GfMenuObjMnu324HelpHud* m_owner;
};
}  // namespace gf

#endif
