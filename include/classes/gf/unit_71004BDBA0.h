#ifndef CLASSES_GF_UNIT_71004BDBA0_H
#define CLASSES_GF_UNIT_71004BDBA0_H

#include "classes/gf/GfMenuObject.h"
#include "classes/ui/UIObjectListener.h"
#include "gf/MenuOffset.h"
#include "gf/GfMenuSequence.h"
#include "gf/GfMenuObjUtil.h"
#include "mm/mtl/IntrusivePtr.h"

namespace gf { class GF_OBJ_HANDLE; }
namespace gf { class GfMenuCallContext; }
namespace gf { class GfMenuAdapter; }
namespace gf { class GfMenuBladeList; }
namespace gf { class GfMenuReferenceNumber; }
namespace gf { class GF_SCOM_HANDLE; }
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
// GfMenuObjMercenaryReport's twin: every function has the twin's code word for word (same fields and size), except
// that initialize sets sub index text 0x22 (the twin 0x10), seqStart opens GfMenuObjMnu308MercenaryPlusRoot's
// background and seqEnd changes to sub layer 0x4C (the twin 0x34). The member, listener and field names are the
// twin's (they are not the original's).
class GfMenuObjMnu308MercenaryPlusRpt : public ::gf::GfMenuObject {
public:
    class MainListener;
    class RewardListener;
    GfMenuObjMnu308MercenaryPlusRpt(unsigned int handle);
    virtual ~GfMenuObjMnu308MercenaryPlusRpt();  // slot 0
    virtual void initialize();  // slot 2
    virtual void finalize();  // slot 3
    virtual void update(const fw::UpdateInfo& info);  // slot 4
    // its sequence's jobs (the twin's names)
    bool seqDispReward(float deltaTime);
    bool seqStart(float deltaTime);
    bool seqEnd(float deltaTime);
    bool seqDispBlade(float deltaTime);
    bool seqDispInfo(float deltaTime);
    bool seqClose(float deltaTime);
    bool seqCheckAchive(float deltaTime);
    bool seqWaitLoadKizuna(float deltaTime);
    bool seqWaitEndKizuna(float deltaTime);
    unsigned int m_teamId;           // GfMenuReference::setReferenceTeamID's
    GfMenuBladeList* m_bladeList;    // the team's blades for the adapters
    GfMenuSequence<GfMenuObjMnu308MercenaryPlusRpt, 10> m_seq;
    // seqDispReward's steps: the reward shown, then closed
    bool m_rewardShown;
    bool m_rewardClosed;
    bool m_waitVoice;  // update waits for the voice, then shows the reward
    mm::mtl::IntrusivePtr<GfMenuReferenceNumber> m_number;  // the reference adapters' number
    GfMenuCallContext* m_rewardContext;  // GfMenuObjQuestReward's
    GfMenuCallContext* m_kizunaContext;  // GfMenuObjBlKizunaRing's
    GF_SCOM_HANDLE* m_voice;  // the voice update stops, -1 for none
};

// table lbl_7100E3A328: LAY_main's listener (the twin's MainListener; the name is not the original's)
class GfMenuObjMnu308MercenaryPlusRpt::MainListener : public ::ui::UIObjectListener {
public:
    MainListener(GfMenuObjMnu308MercenaryPlusRpt* owner) : m_reserved0C(), m_owner(owner) {}
    virtual ~MainListener() {}  // slot 0
    virtual void reciveEvent(ui::EventData const& event, unsigned int handle);  // slot 2
    unsigned char m_reserved0C[0x10];  // zeroed by the constructor, read by none of this listener's code
    GfMenuObjMnu308MercenaryPlusRpt* m_owner;
};

// table lbl_7100E3A350: LAY_reward's listener (the twin's RewardListener; the name is not the original's)
class GfMenuObjMnu308MercenaryPlusRpt::RewardListener : public ::ui::UIObjectListener {
public:
    RewardListener(GfMenuObjMnu308MercenaryPlusRpt* owner) : m_reserved0C(), m_owner(owner) {}
    virtual ~RewardListener() {}  // slot 0
    virtual void reciveEvent(ui::EventData const& event, unsigned int handle);  // slot 2
    unsigned char m_reserved0C[0x10];  // zeroed by the constructor, read by none of this listener's code
    GfMenuObjMnu308MercenaryPlusRpt* m_owner;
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
    class MainListener;

    // one of a party member's four parts (0xF8 bytes, constructor fn_71004BF380's out-of-line fn_71004C0940,
    // destructor fn_71004C09A0): a layout shown while m_check holds for the member's object, faded or scaled in and
    // out by m_seq when that changes (the names are not the original's)
    struct DispItem {
        typedef mm::mtl::Delegate<bool(GF_OBJ_HANDLE*)> Check;

        DispItem();
        ~DispItem();

        // initialize's set-up of the part on handle
        void setup(unsigned int handle, bool disp, bool scale, bool (*check)(GF_OBJ_HANDLE*)) {
            m_handle = handle;
            m_disp = disp;
            m_scale = scale;
            m_check.set(check);
            ui::UIObjectAcc(m_handle).setDisp(m_disp);
        }
        // the menu's update: on a change of m_check's answer it queues the scale (m_scale) or fade in or out and the
        // wait for it, then runs m_seq
        void update(float deltaTime) {
            bool disp = m_check(m_obj);
            if (m_disp != disp) {
                m_disp = disp;
                m_seq.clear();
                if (m_scale) {
                    m_seq.addJob(disp ? &DispItem::fn_71004C09B0 : &DispItem::fn_71004C0A90);
                } else {
                    m_seq.addJob(disp ? &DispItem::fn_71004C0B10 : &DispItem::fn_71004C0BA0);
                }
                m_seq.addJob(&DispItem::fn_71004C0A40);
            }
            m_seq.update(deltaTime);
        }
        // m_seq's jobs: scale up to 1.3 (fn_71004C09B0) or back to 1.0 (fn_71004C0A90) in 0.1 s, the common fade in
        // (fn_71004C0B10) or out (fn_71004C0BA0), each keeping its control in m_ctrl; fn_71004C0A40 waits for it
        bool fn_71004C09B0(float deltaTime);
        bool fn_71004C0A40(float deltaTime);
        bool fn_71004C0A90(float deltaTime);
        bool fn_71004C0B10(float deltaTime);
        bool fn_71004C0BA0(float deltaTime);

        GF_OBJ_HANDLE* m_obj = reinterpret_cast<GF_OBJ_HANDLE*>(-1);  // 0x0: the member's object (-1: none)
        unsigned int m_handle = 0;  // 0x8: the layout
        bool m_disp = false;        // 0xC: shown
        bool m_scale = false;       // 0xD: scaled instead of faded (the status part)
        int m_ctrl = -1;            // 0x10: the control the last job started (-1: none)
        Check m_check;              // 0x18
        GfMenuSequence<DispItem, 2> m_seq;  // 0x38
    };
    // a party member's parts: LAY_status@NN (scaled, shown at first), LAY_role_btn@NN, LAY_special@NN and
    // LAY_special_btn@NN (the names are not the original's)
    struct PcParts {
        DispItem m_status;
        DispItem m_roleButton;
        DispItem m_special;
        DispItem m_specialButton;
    };

    GfMenuObjMnu314PcGauge(unsigned int handle);
    virtual ~GfMenuObjMnu314PcGauge();  // slot 0
    virtual void initialize();  // slot 2
    virtual void finalize();  // slot 3
    virtual void update(const fw::UpdateInfo& info);  // slot 4
    virtual void reloadParam();  // slot 5
    // static calls on the menu attached under 0x97, the id its initialize (fn_71004BF640) attaches it under:
    // GfWaveBattleMenuContexts calls them (the names are placeholders). fn_71004BF1B0 opens it (event 0x21) and
    // starts context on it; the others send the close (0x22), bind (0x100) and unbind (0x101) events when it exists
    // and is not terminated.
    static bool fn_71004BF1B0(GfMenuCallContext* context);
    static void fn_71004BF230();
    static void fn_71004BF2A0();
    static void fn_71004BF310();
    // the listener's events 0x100 and 0x101 (not written: they call slot 3 of fn_71003B8DB0's adapter class, which
    // is not declared yet): bind the battle watcher's party members to their parts' adapters and objects through
    // the layout table lbl_7100C31D20, or unbind all (-1)
    void fn_71004C0380();
    void fn_71004C0570();

    // (the names are not the original's)
    GfMenuAdapter* m_adapters[6][7];  // 0x28: per member, the adapters initialize made (fn_71003B8DB0), in order
    PcParts m_pcs[6];                 // 0x178
};

// table lbl_7100E3A1D8: LAY_main's listener (the name is not the original's): fades LAY_main in (0x21) and out
// (0x22), and binds (0x100) or unbinds (0x101) the party members
class GfMenuObjMnu314PcGauge::MainListener : public ::ui::UIObjectListener {
public:
    MainListener(GfMenuObjMnu314PcGauge* owner) : m_reserved0C(), m_owner(owner) {}
    virtual ~MainListener() {}  // slot 0
    virtual void reciveEvent(ui::EventData const& event, unsigned int handle);  // slot 2
    unsigned char m_reserved0C[0x10];  // zeroed by the constructor, read by none of this listener's code
    GfMenuObjMnu314PcGauge* m_owner;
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
