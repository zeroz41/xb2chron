#ifndef CLASSES_GF_UNIT_71004B47C0_H
#define CLASSES_GF_UNIT_71004B47C0_H

#include "classes/gf/GfMenuObject.h"
#include "classes/ui/UIObjectListener.h"
#include "gf/GfMenuSequence.h"

namespace fw { class UpdateInfo; }
namespace gf { class GfMenuCallContext; }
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

// table lbl_7100E39E78, 0x9F8 bytes, layout "mnu308_mercenary_plus_form", constructor fn_71004B5550
class GfMenuObjMnu308MercenaryPlusForm : public ::gf::GfMenuObject {
public:
    GfMenuObjMnu308MercenaryPlusForm(unsigned int handle);
    virtual ~GfMenuObjMnu308MercenaryPlusForm();  // slot 0
    unsigned char pad_28[0x9D0];  // its fields are not written yet
};
}  // namespace gf

#endif
