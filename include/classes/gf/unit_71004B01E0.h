#ifndef CLASSES_GF_UNIT_71004B01E0_H
#define CLASSES_GF_UNIT_71004B01E0_H

#include "classes/gf/GfMenuObject.h"
#include "classes/gf/GfMenuGfObjAdapter.h"
#include "classes/ui/UIObjectListener.h"
#include "gf/GfMenuObjUtil.h"
#include "gf/GfMenuSequence.h"
#include "mm/Pnt.h"
#include "mm/mtl/FixedVector.h"
#include "mm/mtl/Vector.h"

namespace fw { class UpdateInfo; }
namespace gf { class GF_OBJ_HANDLE; class GfMenuCallContext; }

namespace gf {
// Switch 2 menu objects of unit_71004B01E0 (no RTTI, no symbol, no Switch 1 counterpart). GfMenuManager's creator
// table news each one for the layout its comment names; only the constructor and size are known here.
// The class names are not the original's: they spell the layout's name.

// table lbl_7100E39AC0, 0x8F8 bytes, layout "mnu300_bonus", constructor fn_71004B01E0
// LAY_main shows the wave battle's power, armor and haste bonus: a gauge and a number of each, and three sub gauges
// per bonus that open as its level reaches theirs (initialize's adapters of types 3-8 call the lambdas)
class GfMenuObjMnu300Bonus : public ::gf::GfMenuObject {
public:
    class MainListener;
    // one sub gauge, IMG_<bonus>_gauge_sub<level> (0xD0 bytes, constructor fn_71004B1860 and destructor fn_71004B18B0
    // out of line; the names are not the original's): opened when the bonus rises to its level, closed when it
    // falls from it, by m_seq
    struct SubGauge {
        SubGauge();
        ~SubGauge();

        // the gauge's lambda: on a change of the bonus level while no job is queued, queues the open (fn_71004B18C0)
        // or close (fn_71004B19C0) and the wait for it (fn_71004B1970) when the change crosses m_level
        void setValue(int value) {
            if (m_value != value && m_seq.m_jobs.empty()) {
                if (m_value < value && m_level == value) {
                    m_seq.addJob(&SubGauge::fn_71004B18C0);
                    m_seq.addJob(&SubGauge::fn_71004B1970);
                } else if (value < m_value && m_level == m_value) {
                    m_seq.addJob(&SubGauge::fn_71004B19C0);
                    m_seq.addJob(&SubGauge::fn_71004B1970);
                }
                m_value = value;
            }
        }
        // initialize's set-up of the gauge on handle, hidden
        void setup(unsigned int handle, int level) {
            m_handle = handle;
            m_level = level;
            ui::UIObjectAcc acc(m_handle);
            if (acc.m_object != nullptr) {
                acc.setDisp(false);
            }
        }
        // the listener's reset (event 0x100): level 0, hidden
        void reset() {
            m_value = 0;
            ui::UIObjectAcc acc(m_handle);
            if (acc.m_object != nullptr) {
                acc.setDisp(false);
            }
        }
        // m_seq's jobs: the open (the sound of levels 1-3, then cmn_fade_motion_zoom_2 fade_in), the wait for the
        // control, the close (fade_out), each keeping its control in m_ctrl
        bool fn_71004B18C0(float deltaTime);
        bool fn_71004B1970(float deltaTime);
        bool fn_71004B19C0(float deltaTime);

        unsigned int m_handle;  // 0x0: IMG_<bonus>_gauge_sub<level>
        int m_level;            // 0x4: 1-3
        int m_value;            // 0x8: the bonus level last set
        int m_ctrl;             // 0xC: the control the last job started (-1: none)
        GfMenuSequence<SubGauge, 2> m_seq;  // 0x10
    };

    GfMenuObjMnu300Bonus(unsigned int handle);
    virtual ~GfMenuObjMnu300Bonus() {}  // slot 0
    virtual void initialize();  // slot 2
    virtual void finalize();  // slot 3
    virtual void update(const fw::UpdateInfo& info);  // slot 4
    // static calls on the menu attached under 0x87, the id its initialize (fn_71004B0370) attaches it under:
    // GfWaveBattleMenuContexts calls them (the names are placeholders). fn_71004B16D0 starts context on it and opens
    // it (event 0x21), fn_71004B1760 closes it (0x22), fn_71004B17E0 resets the sub gauges (0x100); none does
    // anything when it is missing or terminated.
    static void fn_71004B16D0(GfMenuCallContext* context);
    static void fn_71004B1760();
    static void fn_71004B17E0();
    // the listener's event 0x100 (the name is a placeholder): every sub gauge back to level 0, hidden
    void fn_71004B1510();

    // (the field names below are not the original's)
    unsigned int m_main;  // 0x24: LAY_main, which initialize attaches under 0x87
    // TXT_<bonus>_num and TXT_<bonus>_unit, faded by m_textFade when the bonus's number changes (the lambdas of
    // adapter types 6-8)
    mm::mtl::Vector<unsigned int> m_powerTexts;  // 0x28
    mm::mtl::Vector<unsigned int> m_armorTexts;  // 0x48
    mm::mtl::Vector<unsigned int> m_hasteTexts;  // 0x68
    GfMenuObjUtil::CtrlParam m_textFade;  // 0x88: cmn_fade_emotion fade_in_select, start flags 8
    GfMenuObjUtil::CtrlParam m_fadeIn;    // 0xE8: the listener's open (0x21): cmn_fade_motion_lr fade_in_l
    GfMenuObjUtil::CtrlParam m_fadeOut;   // 0x148: the listener's close (0x22): fade_out_l, start flags 10
    SubGauge m_subGauges[3][3];           // 0x1A8: power, armor, haste; levels 1-3
};

// table lbl_7100E39B08: LAY_main's listener (the name is not the original's)
class GfMenuObjMnu300Bonus::MainListener : public ::ui::UIObjectListener {
public:
    MainListener(GfMenuObjMnu300Bonus* owner) : m_open(0), m_reserved(), m_owner(owner) {}
    virtual ~MainListener() {}  // slot 0
    virtual void reciveEvent(ui::EventData const& event, unsigned int handle);  // slot 2
    int m_open;  // 1 from the open (0x21) until a close (0x22) or event 1: events 3 and 0xC then hide LAY_main
    unsigned char m_reserved[0xC];  // zeroed by the constructor, read by none of this listener's code
    GfMenuObjMnu300Bonus* m_owner;
};

// table lbl_7100E39CE0, 0x2B8 bytes, layout "mnu305_enemystatus", constructor fn_71004B25B0
// It is GfMenuObjEnemyStatus's Switch 2 sibling: the same target, adapter list and LAY_main events, with a row of
// status elements and an indicator of its own.
class GfMenuObjMnu305EnemyStatus : public ::gf::GfMenuObject {
public:
    // the adapters initialize creates, that update hands each new target (as GfMenuObjEnemyStatus's; the name is not
    // the original's): an aggregate the constructor value-initializes
    struct AdapterList {
        mm::mtl::FixedVector<TUnk_B5C118*, 27> m_list;
    };
    // a UI object update shows, animates and hides through a sequence of its own (the name is not the original's):
    // the sequence's jobs are its members, and update queues them by the enemy's state
    struct Indicator {
        Indicator() : m_handle(0), m_state(0), m_seq(this) {}
        // Placeholder names: jobs update queues (no symbol). fn_71004B4550 shows it and loops "down_loop";
        // fn_71004B45B0 shows it and plays "recover"; fn_71004B4610 waits while it plays; fn_71004B4670 hides it.
        bool fn_71004B4550(float deltaTime);
        bool fn_71004B45B0(float deltaTime);
        bool fn_71004B4610(float deltaTime);
        bool fn_71004B4670(float deltaTime);

        unsigned int m_handle;  // 0x0: the UI object
        int m_state;            // 0x4: the job set update queued last (0: none, hidden)
        GfMenuSequence<Indicator, 4> m_seq;  // 0x8
    };
    class TUnk_E39D50;
    GfMenuObjMnu305EnemyStatus(unsigned int handle);
    virtual ~GfMenuObjMnu305EnemyStatus();  // slot 0
    virtual void initialize();  // slot 2
    virtual void finalize();  // slot 3
    virtual void update(const fw::UpdateInfo& info);  // slot 4

    // Placeholder names (no symbol): they request an event of LAY_main (attached call 0x8C) when it exists and is
    // not terminated, as GfMenuObjEnemyStatus's open and close do for theirs. fn_71004B2670 sends 0x102 (called by
    // GfMenuManager::gevChangeTarget for an enemy target), fn_71004B2710 0x103 (for any other), fn_71004B2820 0x105
    // with its argument as the first parameter.
    static void fn_71004B2670();
    static void fn_71004B2710();
    static void fn_71004B2820(unsigned int value);
    // Placeholder name: shows or hides the object attached as 0x8D (initialize attaches its root), as
    // GfMenuObjEnemyStatus::disp does.
    static void fn_71004B27B0(bool disp);

    GF_OBJ_HANDLE* m_target;      // 0x28: the target update last handed the adapters (-1: none)
    AdapterList m_adapters;       // 0x30
    bool m_active;                // 0x110: update does its work only while set
    int m_ctrl;                   // 0x114: (-1: none)
    int m_elemCount;              // 0x118: the enemy property's element count update laid the row out for
    int m_elemSlot[3];            // 0x11C: per element, the offset row update used
    // the element offsets for a row of one, two and three (update reads m_elemOffsets[slot][element])
    mm::Pnt<short> m_elemOffsets1[1];  // 0x128
    mm::Pnt<short> m_elemOffsets2[2];  // 0x12C
    mm::Pnt<short> m_elemOffsets3[3];  // 0x134
    mm::Pnt<short>* m_elemOffsets[3];  // 0x140
    Indicator m_indicator;        // 0x158
};

// table lbl_7100E39D50 (0x28 bytes, fn_71004B32B0 stores it): the status element listener, GfMenuObjEnemyStatus::
// ElemListener's Switch 2 sibling (inferred ElemListener; the name is not the original's): the same layout, and
// reciveEvent keeps the suspend control in the owner's m_ctrl
class GfMenuObjMnu305EnemyStatus::TUnk_E39D50 : public ::ui::UIObjectListener {
public:
    // a 4-aligned aggregate at 0xC, as GfMenuObjEnemyStatus::ElemListener's (the name is not the original's)
    struct State {
        unsigned int pad_0[4];  // nothing in this unit reads it
    };
    TUnk_E39D50(GfMenuObjMnu305EnemyStatus* owner) : m_state(), m_owner(owner) {}
    virtual ~TUnk_E39D50() {}  // slot 0: weak (D0 fn_71004B4750; the D1 slot is the base's destructor)
    // slot 2: event 1 hides the element; 0xD with a first parameter of 5 flashes it (param1 1) or starts the
    // suspend fade (param1 2, stopped for any other value); the rest go to UIObjectListener
    virtual void reciveEvent(const ui::EventData& event, unsigned int handle);

    State m_state;
    GfMenuObjMnu305EnemyStatus* m_owner;  // 0x20
};
}  // namespace gf

#endif
