#ifndef CLASSES_GF_UNIT_71004B47C0_H
#define CLASSES_GF_UNIT_71004B47C0_H

#include "classes/gf/GfMenuObject.h"
#include "classes/ui/UIObjectListener.h"
#include "gf/GfMenuSequence.h"
#include "mm/mtl/FixedVector.h"
#include "mm/mtl/IntrusivePtr.h"
#include <array>

namespace fw { class UpdateInfo; }
namespace gf { class GfMenuBladeList; }
namespace gf { class GfMenuCallContext; }
namespace gf { class GfMenuIDList; }
namespace gf { class GfMenuReferenceNumber; }
namespace gf { class GF_SCOM_HANDLE; }
namespace gf { class GAME_VOICE_HANDLE; }
namespace ui { class UICtrlCursorSelect; }
namespace ui { class UISelectObjList; }
namespace ui { struct EventData; }

namespace gf {
// Switch 2 menu objects of unit_71004B47C0 (no RTTI, no symbol, no Switch 1 counterpart). GfMenuManager's creator
// table news each one for the layout its comment names; only the constructor and size are known here.
// The class names are not the original's: they spell the layout's name.

// table lbl_7100E39D78, 0xF0 bytes, layout "mnu303_fever", constructor fn_71004B4920
class GfMenuObjMnu303Fever : public ::gf::GfMenuObject {
public:
    GfMenuObjMnu303Fever(unsigned int handle);
    virtual ~GfMenuObjMnu303Fever();  // slot 0
    virtual void initialize();  // slot 2
    virtual void finalize();  // slot 3
    virtual void update(const fw::UpdateInfo& info);  // slot 4
    virtual void reloadParam();  // slot 5

    // Placeholder names (no symbol). fn_71004B47C0 sends the open event (0x21) to LAY_main (attached call 0x8A,
    // initialize attaches it) and starts the context on it (gf::GfWaveBattleMenuContexts calls it);
    // fn_71004B4840 sends it the close event (0x22), fn_71004B48B0 event 0x101, when it exists and is not
    // terminated.
    static bool fn_71004B47C0(GfMenuCallContext* context);
    static void fn_71004B4840();
    static void fn_71004B48B0();
    // Placeholder name (no symbol): the reaction to event 0x101 while open (MainListener calls it); it shows LAY_bg
    // and animates IMG_bg.
    void fn_71004B4E70();
    // Placeholder names (no symbol). fn_71004B4FF0 shows (nonzero) or hides (0) LAY_button with the common fade,
    // once per change of the state (initialize's first IMG_gauge adapter callback calls it); fn_71004B5110 is the
    // job that waits for IMG_bg's animation (m_animHandle) to stop, fn_71004B5180 the job that then hides LAY_bg and
    // starts IMG_bg's "non" (initialize's second IMG_gauge callback queues both after IMG_bg's "out").
    void fn_71004B4FF0(int state);
    bool fn_71004B5110(float deltaTime);
    bool fn_71004B5180(float deltaTime);

    // initialize registers it on LAY_main (table lbl_7100E39DC0, 0x28 bytes; the name is not the original's: it
    // has the shape and role of GfMenuObjEnemyStatus::MainListener)
    class MainListener : public ::ui::UIObjectListener {
    public:
        // a 4-aligned aggregate the constructor zeroes (the names are not the original's)
        struct State {
            int m_open;  // 1 between the open (0x21) and close (0x22) events
            unsigned char pad_4[0xC];
        };
        MainListener(GfMenuObjMnu303Fever* owner) : m_state(), m_owner(owner) {}
        virtual ~MainListener() {}  // slot 0: weak, and its D1 slot is the base's destructor
        virtual void reciveEvent(const ui::EventData& event, unsigned int handle);  // slot 2

        State m_state;                  // 0xC
        GfMenuObjMnu303Fever* m_owner;  // 0x20
    };

    // the names are not the original's
    unsigned int m_animHandle;  // 0x24: the object whose animation a job waits on (IMG_bg's; 0: none)
    int m_buttonState;          // 0x28: the LAY_button display state fn_71004B4FF0 set last (-1: none)
    GfMenuSequence<GfMenuObjMnu303Fever, 2> m_seq;  // 0x30
};

// table lbl_7100E39E78, 0x9F8 bytes, layout "mnu308_mercenary_plus_form", constructor fn_71004B5550.
// A Switch 2 copy of GfMenuObjMercenaryForm: its functions are that class's code with every field 8 bytes later
// (m_pairList is new at 0x38), plus the blade pair lists at the end. The member and listener names follow the twin
// GfMenuObjMercenaryForm's (same code, same strings); they are not the original's (this class has no symbols).
class GfMenuObjMnu308MercenaryPlusForm : public ::gf::GfMenuObject {
public:
    class ApplyListener;
    class BlImgListener;
    class FormListener;
    class LeaderListener;
    class ListListener;
    class MainListener;
    class PresetListener;
    class StartListener;
    class UnitListener;
    // a blade of m_pairList and the Blade2ID its bdat 0x1EC row pairs it with (-1: none or not usable); the names
    // are not the original's
    struct BladePair {
        unsigned int m_blade;
        unsigned int m_pair;
    };
    GfMenuObjMnu308MercenaryPlusForm(unsigned int handle);
    virtual ~GfMenuObjMnu308MercenaryPlusForm();  // slot 0
    virtual void initialize();  // slot 2
    virtual void finalize();  // slot 3
    virtual void update(const fw::UpdateInfo& info);  // slot 4
    // the twin's sequence jobs and helpers (see the class comment)
    bool seqLeaveBlade(float deltaTime);
    bool seqReturnMissionSelect(float deltaTime);
    bool seqPresetSave(float deltaTime);
    bool seqPresetLoad(float deltaTime);
    bool seqConfirmStart(float deltaTime);
    bool seqOpenImage(float deltaTime);
    bool seqDepartureStart(float deltaTime);
    bool seqApperBlade(float deltaTime);
    bool seqDepartureEnd(float deltaTime);
    bool seqPresetEnd(float deltaTime);
    bool chkUnitBladeList(unsigned int blade);
    bool seqConfirmHana(float deltaTime);
    bool seqConfirmRemoveBladeSet(float deltaTime);
    void setDetailBladePos(unsigned int index);
    void updateBladeCount(bool, bool);
    void refreshBladeList();
    void sendOpenEvent(unsigned int handle, int param, float delay);
    void sendCloseEvent(unsigned int handle, int param, float delay);
    // Placeholder names (no symbol), Switch 2 only. fn_71004B7800 refills m_bladePairs from m_pairList (each
    // blade's Blade2ID in bdat 0x1EC); fn_71004BCF60 refills m_antiAttributes with the anti-attribute of each team
    // blade's attribute (once each); fn_71004BD060 refills m_teamPairs with the Blade2ID of each team blade (once
    // each).
    void fn_71004B7800();
    void fn_71004BCF60();
    void fn_71004BD060();
    // Placeholder names (no symbol), Switch 2 only. fn_71004B88C0: operation 0xC (the favourite) of handle enabled
    // for a valid blade and its text by the blade's lock, disabled without a blade (the twin repeats this inline in
    // its listeners). fn_71004B9B00: the team refilled with the blades fn_7100562260 picks from m_pairList for the
    // referenced mission, then updateBladeCount(false, apply) and refreshBladeList (ListListener calls it).
    static void fn_71004B88C0(unsigned int handle, unsigned int blade);
    void fn_71004B9B00(bool apply);

    unsigned int m_teamId;                    // 0x24: GfMenuReference::getReferenceTeamID's
    GfMenuBladeList* m_unitBlades;            // 0x28: the team's blades (initialize)
    GfMenuBladeList* m_listBlades;            // 0x30: the blade list's (initialize)
    GfMenuBladeList* m_pairList;              // 0x38: initialize's third list, fn_71004B7800 pairs its blades
    GfMenuBladeList* m_presetBlades[3];       // 0x40
    GfMenuBladeList* m_presetLists[3];        // 0x58
    GfMenuIDList* m_idList;                   // 0x70
    unsigned int m_spare[2];                  // 0x78: the constructor zeroes it; no code seen reads it (the name is
                                              // not the original's)
    ui::UISelectObjList* m_unitSelect;        // 0x80: on "LAY_form_unit_bl"
    ui::UICtrlCursorSelect* m_unitCursor;     // 0x88
    ui::UISelectObjList* m_formSelect;        // 0x90
    ui::UICtrlCursorSelect* m_formCursor;     // 0x98
    ui::UISelectObjList* m_listSelect;        // 0xA0: on "LAY_form_list_bl"
    ui::UICtrlCursorSelect* m_listCursor;     // 0xA8
    ui::UISelectObjList* m_presetSelect;      // 0xB0: on "LAY_preset"
    ui::UICtrlCursorSelect* m_presetCursor;   // 0xB8
    GfMenuCallContext* m_context;             // 0xC0
    // 0xC8: a std::array on Switch 2 (its destructor fn_71004B5ED0 is a function of its own, unlike the twin's)
    std::array<mm::mtl::IntrusivePtr<GfMenuReferenceNumber>, 8> m_numbers;
    unsigned int m_sortType;                  // 0x108: the blade list's sort (GfMenuObjSort's index)
    unsigned int m_waitFrames;                // 0x10C: update counts it down
    GfMenuSequence<GfMenuObjMnu308MercenaryPlusForm, 10> m_seq;    // 0x110
    bool m_seqStep;                           // 0x430: a job's first step done
    GfMenuSequence<GfMenuObjMnu308MercenaryPlusForm, 4> m_subSeq;  // 0x438
    bool m_formReady;                         // 0x590: updateBladeCount: every condition is met
    GAME_VOICE_HANDLE* m_voice;               // 0x598: seqApperBlade stops it
    GF_SCOM_HANDLE* m_leaveVoice;             // 0x5A0: -1 for none; update and seqLeaveBlade stop it
    bool m_leaveRequest;                      // 0x5A8: update queues seqLeaveBlade with it
    bool m_voiceStopped;                      // 0x5A9: seqApperBlade sets it as it stops m_voice
    bool m_unitOpen;                          // 0x5AA: UnitListener sets it (the name is not the original's)
    // 0x5AB: finalize jumps to the map (GfMenuObjMainMenu2::execMapJump) only when it is clear; no code of this unit
    // sets it. A byte, not a bool: finalize tests all its bits (the name is not the original's)
    unsigned char m_noMapJump;
    mm::mtl::FixedVector<BladePair, 128> m_bladePairs;        // 0x5B0: fn_71004B7800's
    mm::mtl::FixedVector<unsigned int, 6> m_antiAttributes;   // 0x9B8: fn_71004BCF60's
    mm::mtl::FixedVector<unsigned int, 6> m_teamPairs;        // 0x9D8: fn_71004BD060's
};

// The listeners initialize news (0x28 bytes each; the constructor zeroes 0xC-0x1B, then stores the owner). Their
// names follow the twin GfMenuObjMercenaryForm's listeners, whose code theirs repeats; they are not the original's.
// table: see initialize; MainListener's twin
class GfMenuObjMnu308MercenaryPlusForm::MainListener : public ::ui::UIObjectListener {
public:
    MainListener(GfMenuObjMnu308MercenaryPlusForm* owner) : m_state(), m_owner(owner) {}
    virtual ~MainListener() {}  // slot 0: weak (its D0 is in the unit's tail)
    virtual void reciveEvent(const ui::EventData& event, unsigned int handle);  // slot 2
    unsigned char m_state[0x10];  // 0xC: the constructor zeroes it (the name is not the original's)
    GfMenuObjMnu308MercenaryPlusForm* m_owner;  // 0x20
};

// table: see initialize; on LAY_form_main
class GfMenuObjMnu308MercenaryPlusForm::FormListener : public ::ui::UIObjectListener {
public:
    FormListener(GfMenuObjMnu308MercenaryPlusForm* owner) : m_openState(), m_state(), m_owner(owner) {}
    virtual ~FormListener() {}  // slot 0: weak (its D0 is in the unit's tail)
    virtual void reciveEvent(const ui::EventData& event, unsigned int handle);  // slot 2
    int m_openState[2];  // 0xC: its open (event 1) clears both (the name is not the original's)
    unsigned char m_state[8];  // 0x14 (the name is not the original's)
    GfMenuObjMnu308MercenaryPlusForm* m_owner;  // 0x20
};

// table: see initialize; on LAY_form_unit_bl
class GfMenuObjMnu308MercenaryPlusForm::UnitListener : public ::ui::UIObjectListener {
public:
    UnitListener(GfMenuObjMnu308MercenaryPlusForm* owner) : m_state(), m_owner(owner) {}
    virtual ~UnitListener() {}  // slot 0: weak (its D0 is in the unit's tail)
    virtual void reciveEvent(const ui::EventData& event, unsigned int handle);  // slot 2
    unsigned char m_state[0x10];  // 0xC: the constructor zeroes it (the name is not the original's)
    GfMenuObjMnu308MercenaryPlusForm* m_owner;  // 0x20
};

// table: see initialize; on LAY_form_list_bl
class GfMenuObjMnu308MercenaryPlusForm::ListListener : public ::ui::UIObjectListener {
public:
    ListListener(GfMenuObjMnu308MercenaryPlusForm* owner) : m_index(0), m_state(), m_owner(owner) {}
    virtual ~ListListener() {}  // slot 0: weak (its D0 is in the unit's tail)
    virtual void reciveEvent(const ui::EventData& event, unsigned int handle);  // slot 2
    int m_index;  // 0xC: the blade list's selected index (the name is not the original's)
    unsigned char m_state[0xC];  // 0x10 (the name is not the original's)
    GfMenuObjMnu308MercenaryPlusForm* m_owner;  // 0x20
};

// table: see initialize; on LAY_preset
class GfMenuObjMnu308MercenaryPlusForm::PresetListener : public ::ui::UIObjectListener {
public:
    PresetListener(GfMenuObjMnu308MercenaryPlusForm* owner) : m_load(), m_state(), m_owner(owner) {}
    virtual ~PresetListener() {}  // slot 0: weak (its D0 is in the unit's tail)
    virtual void reciveEvent(const ui::EventData& event, unsigned int handle);  // slot 2
    int m_load;  // 0xC: the open event's first parameter (0: save) (the name is not the original's)
    unsigned char m_state[0xC];  // 0x10 (the name is not the original's)
    GfMenuObjMnu308MercenaryPlusForm* m_owner;  // 0x20
};

// table: see initialize; ApplyListener's twin
class GfMenuObjMnu308MercenaryPlusForm::ApplyListener : public ::ui::UIObjectListener {
public:
    ApplyListener(GfMenuObjMnu308MercenaryPlusForm* owner) : m_open(), m_state(), m_owner(owner) {}
    virtual ~ApplyListener() {}  // slot 0: weak (its D0 is in the unit's tail)
    virtual void reciveEvent(const ui::EventData& event, unsigned int handle);  // slot 2
    int m_open;  // 0xC: 1 once its open (0x21) ran (the name is not the original's)
    unsigned char m_state[0xC];  // 0x10 (the name is not the original's)
    GfMenuObjMnu308MercenaryPlusForm* m_owner;  // 0x20
};

// table: see initialize; on LAY_leader
class GfMenuObjMnu308MercenaryPlusForm::LeaderListener : public ::ui::UIObjectListener {
public:
    LeaderListener(GfMenuObjMnu308MercenaryPlusForm* owner) : m_state(), m_owner(owner) {}
    virtual ~LeaderListener() {}  // slot 0: weak (its D0 is in the unit's tail)
    virtual void reciveEvent(const ui::EventData& event, unsigned int handle);  // slot 2
    unsigned char m_state[0x10];  // 0xC: the constructor zeroes it (the name is not the original's)
    GfMenuObjMnu308MercenaryPlusForm* m_owner;  // 0x20
};

// table: see initialize; on LAY_bl_img
class GfMenuObjMnu308MercenaryPlusForm::BlImgListener : public ::ui::UIObjectListener {
public:
    BlImgListener(GfMenuObjMnu308MercenaryPlusForm* owner) : m_state(), m_owner(owner) {}
    virtual ~BlImgListener() {}  // slot 0: weak (its D0 is in the unit's tail)
    virtual void reciveEvent(const ui::EventData& event, unsigned int handle);  // slot 2
    unsigned char m_state[0x10];  // 0xC: the constructor zeroes it (the name is not the original's)
    GfMenuObjMnu308MercenaryPlusForm* m_owner;  // 0x20
};

// table: see initialize; StartListener's twin
class GfMenuObjMnu308MercenaryPlusForm::StartListener : public ::ui::UIObjectListener {
public:
    StartListener(GfMenuObjMnu308MercenaryPlusForm* owner) : m_state(), m_owner(owner) {}
    virtual ~StartListener() {}  // slot 0: weak (its D0 is in the unit's tail)
    virtual void reciveEvent(const ui::EventData& event, unsigned int handle);  // slot 2
    unsigned char m_state[0x10];  // 0xC: the constructor zeroes it (the name is not the original's)
    GfMenuObjMnu308MercenaryPlusForm* m_owner;  // 0x20
};

}  // namespace gf

#endif
