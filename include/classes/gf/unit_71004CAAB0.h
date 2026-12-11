#ifndef CLASSES_GF_UNIT_71004CAAB0_H
#define CLASSES_GF_UNIT_71004CAAB0_H

#include "classes/gf/GfMenuObject.h"
#include "classes/ui/UIObjectListener.h"
#include "gf/GfMenuSequence.h"
#include "mm/mtl/IntrusivePtr.h"

namespace fw { class UpdateInfo; }
namespace gf { class GfMenuCallContext; }
namespace gf { class GfMenuReferenceNumber; }
namespace gf { class GfMenuIDList; }
namespace ui { struct EventData; }

namespace gf {
// Switch 2 menu objects of unit_71004CAAB0 (no RTTI, no symbol, no Switch 1 counterpart). GfMenuManager's creator
// table news each one for the layout its comment names; only the constructor and size are known here.
// The class names are not the original's: they spell the layout's name.

// table lbl_7100E3A588, 0x28 bytes, layout "mnu302_time", constructor fn_71004CCC00
// LAY_time shows the wave battle's time: Switch 2's counterpart of GfMenuObjBtlTime's LAY_time (the same TimeListener
// events, TXT_time/TXT_time_shadow adapters and LAY_time_info cursor control), without its new record and ether box
class GfMenuObjMnu302Time : public ::gf::GfMenuObject {
public:
    class TimeListener;
    GfMenuObjMnu302Time(unsigned int handle);
    // the table's complete destructor is GfMenuObject's: nothing of its own to destroy
    virtual ~GfMenuObjMnu302Time() {}  // slot 0
    virtual void initialize();  // slot 2
    virtual void finalize();  // slot 3
    virtual void update(const fw::UpdateInfo& info);  // slot 4
    // static calls on the menu attached under 0x89, the id its initialize (fn_71004CCC70) attaches it under (each
    // finds its "LAY_time"): GfWaveBattleMenuContexts calls them (the names are placeholders)
    static void fn_71004CCE20();
    static void fn_71004CCEC0();
    static void fn_71004CCF40();
    static void fn_71004CCFC0();
};

// table lbl_7100E3A5D0: the listener initialize registers on LAY_time (0x28 bytes; the name is not the original's:
// it has the fields and events of GfMenuObjBtlTime::TimeListener, the open and close by startCtrl)
class GfMenuObjMnu302Time::TimeListener : public ::ui::UIObjectListener {
public:
    TimeListener(GfMenuObjMnu302Time* owner) : m_open(0), m_ctrl(0), m_closePending(0), m_first(0), m_owner(owner) {}
    virtual ~TimeListener() {}  // slot 0
    virtual void reciveEvent(ui::EventData const& event, unsigned int handle);  // slot 2
    // (the names below are GfMenuObjBtlTime::TimeListener's, not the original's)
    int m_open;          // 0xC: 1 while open (0x21) until closed (0x22)
    int m_ctrl;          // 0x10: the slot of its open/close control, -1 after event 1
    int m_closePending;  // 0x14: cleared by the open and close; set by none of this listener's code
    int m_first;         // 0x18: 1 after event 1 and 0x102, 0 after the open
    GfMenuObjMnu302Time* m_owner;  // 0x20
};

// table lbl_7100E3A518, 0x828 bytes, layout "mnu307_telop", constructor fn_71004CAC00. Switch 2's counterpart of
// GfMenuObjBtlchTelop (gf_menu_obj_btlch_telop.cpp: the same TXT_wave_title reference adapters, LAY_start/LAY_wave/
// LAY_result telops, cmn_fade_motion_* controls and job shapes), split into three channels, one per attached layout
// (LAY_start, LAY_excellent, LAY_fevertime), each with its own sequence
class GfMenuObjMnu307Telop : public ::gf::GfMenuObject {
public:
    class MainListener;
    GfMenuObjMnu307Telop(unsigned int handle);
    virtual ~GfMenuObjMnu307Telop();  // slot 0
    virtual void initialize();  // slot 2
    virtual void finalize();  // slot 3
    virtual void update(const fw::UpdateInfo& info);  // slot 4
    virtual void reloadParam();  // slot 5
    // static calls on a context: each passes fn_71004CAAC0 its channel (0-2), its telop type (1-7) and a value (the
    // wave number for type 2, else 0); GfWaveBattleMenuContexts calls them (the names are placeholders)
    static bool fn_71004CAAB0(GfMenuCallContext* context);
    static bool fn_71004CABA0(GfMenuCallContext* context, unsigned int wave);
    static bool fn_71004CABB0(GfMenuCallContext* context);
    static bool fn_71004CABC0(GfMenuCallContext* context);
    static bool fn_71004CABD0(GfMenuCallContext* context);
    static bool fn_71004CABE0(GfMenuCallContext* context);
    static bool fn_71004CABF0(GfMenuCallContext* context);
    // Placeholder name (no symbol): GfMenuObjBtlchTelop::open's Switch 2 form: when checkCCStart(context) holds and
    // the channel's attached object (0x8F, 0x90, 0x91: initialize attaches them) lives, sends it the open event
    // (0x21: channel, type, value) and starts the context on it (true); false otherwise (no abort)
    static bool fn_71004CAAC0(GfMenuCallContext* context, int channel, int type, unsigned int value);
    // Placeholder name (no symbol): hides LAY_start, LAY_start_title, LAY_start_bch, LAY_wave, LAY_wave_title,
    // LAY_result, LAY_success_title, LAY_failed_title, LAY_timeup_title, LAY_excellent and LAY_fevertime (the
    // constructor inlines it)
    void fn_71004CACC0();

    // one telop line: the state GfMenuObjBtlchTelop keeps once, per attached layout (the names are not the original's)
    class Channel {
    public:
        Channel();
        ~Channel();
        // Placeholder name (no symbol): queues the jobs of a telop type (MainListener's open event calls it)
        void fn_71004CB460(int type, int value, unsigned int handle);
        // Placeholder names (no symbol): the jobs fn_71004CB460 queues. Their GfMenuObjBtlchTelop counterparts:
        // fn_71004CB7D0 seqStartTitleOpen, fn_71004CB9A0 seqStartOpen, fn_71004CBB00 seqStartFadeout,
        // fn_71004CBCF0 seqWaveOpen, fn_71004CBE30 seqWaveFadeout, fn_71004CBF90 seqResultOpenSuccess,
        // fn_71004CC0C0 seqResultFadeoutSuccess, fn_71004CC220/fn_71004CC460 seqResultOpenFailed (LAY_failed_title,
        // LAY_timeup_title), fn_71004CC350/fn_71004CC590 seqResultFadeoutFailed, fn_71004CBC60 seqEnd (the close
        // event to the channel's attached object). fn_71004CB900 waits for m_animHandle's animation and m_ctrl's
        // control (seqAnimWait and seqCtrlWait in one); fn_71004CBC10, fn_71004CBF40, fn_71004CC1D0, fn_71004CC900
        // and fn_71004CCB80 hide LAY_start, LAY_wave, LAY_result, LAY_excellent and LAY_fevertime; fn_71004CC6A0 and
        // fn_71004CC950 show LAY_excellent/LAY_fevertime with their text and effect, fn_71004CC850 and fn_71004CCAD0
        // fade their text out; fn_71004CC820 sets a one-second wait that fn_71004CC830 counts down
        bool fn_71004CB7D0(float deltaTime);
        bool fn_71004CB900(float deltaTime);
        bool fn_71004CB9A0(float deltaTime);
        bool fn_71004CBB00(float deltaTime);
        bool fn_71004CBC10(float deltaTime);
        bool fn_71004CBC60(float deltaTime);
        bool fn_71004CBCF0(float deltaTime);
        bool fn_71004CBE30(float deltaTime);
        bool fn_71004CBF40(float deltaTime);
        bool fn_71004CBF90(float deltaTime);
        bool fn_71004CC0C0(float deltaTime);
        bool fn_71004CC1D0(float deltaTime);
        bool fn_71004CC220(float deltaTime);
        bool fn_71004CC350(float deltaTime);
        bool fn_71004CC460(float deltaTime);
        bool fn_71004CC590(float deltaTime);
        bool fn_71004CC6A0(float deltaTime);
        bool fn_71004CC820(float deltaTime);
        bool fn_71004CC830(float deltaTime);
        bool fn_71004CC850(float deltaTime);
        bool fn_71004CC900(float deltaTime);
        bool fn_71004CC950(float deltaTime);
        bool fn_71004CCAD0(float deltaTime);
        bool fn_71004CCB80(float deltaTime);

        int m_channel;              // 0x0: its index (the object's constructor sets 0, 1, 2)
        int m_type;                 // 0x4: the telop type of the open event
        int m_value;                // 0x8: its value (the wave number)
        unsigned int m_handle;      // 0xC: the menu object's handle its jobs search
        unsigned int m_animHandle;  // 0x10: the object whose animation a job waits on (0: none)
        int m_ctrl;                 // 0x14: the control a job waits on (-1: none)
        float m_waitTime;           // 0x18: the seconds fn_71004CC830 counts down
        GfMenuSequence<Channel, 8> m_seq;  // 0x20
    };

    Channel m_channels[3];  // 0x28
    mm::mtl::IntrusivePtr<GfMenuReferenceNumber> m_number;  // 0x820: the wave titles' reference number
};

// table lbl_7100E3A560: the listener initialize registers on each channel's layout (0x28 bytes; the name is not the
// original's: it has the shape and role of GfMenuObjBtlchTelop::MainListener)
class GfMenuObjMnu307Telop::MainListener : public ::ui::UIObjectListener {
public:
    // a 4-aligned aggregate the constructor zeroes (the names are not the original's)
    struct State {
        int m_open[3];  // per channel, 1 between its open (0x21) and close (0x22) events
        unsigned char pad_C[0x4];
    };
    MainListener(GfMenuObjMnu307Telop* owner) : m_state(), m_owner(owner) {}
    virtual ~MainListener() {}  // slot 0
    virtual void reciveEvent(ui::EventData const& event, unsigned int handle);  // slot 2
    // the events carry the channel as an int, the flags are indexed by its low byte (and x, #0xff before the load)
    int& open(unsigned char channel) { return m_state.m_open[channel]; }
    State m_state;                  // 0xC
    GfMenuObjMnu307Telop* m_owner;  // 0x20
};

// table lbl_7100E3A5F8, 0x48 bytes, layout "mnu323_tips", constructor fn_71004CD340. Switch 2's counterpart of
// GfMenuObjTips (gf_menu_obj_tips.cpp: the same LAY_list id list, scroll bar, list items and open/close events) for
// the wave battle's tips (BDAT 0x206 rows, their text in 0x207, seen flags in local game flag 1 from 0xE045 + id):
// LAY_list lists the seen tips, LAY_sub shows one tip's pages
class GfMenuObjMnu323Tips : public ::gf::GfMenuObject {
public:
    class SubListener;
    class ListListener;
    GfMenuObjMnu323Tips(unsigned int handle);
    virtual ~GfMenuObjMnu323Tips();  // slot 0
    virtual void initialize();  // slot 2
    virtual void finalize();  // slot 3
    virtual void update(const fw::UpdateInfo& info);  // slot 4
    // Placeholder names (no symbol). fn_71004CE5A0: for a tips id 1..29 not seen yet (local game flag 1, 0xE045 +
    // id), marks it seen and, when the menu attached under 0x9C lives, starts the context on it and sends LAY_sub
    // the open event (0x21) with the id; fn_71004CE680 starts the context and sends LAY_list the open event
    // (fn_710056CB50 calls both)
    static void fn_71004CE5A0(GfMenuCallContext* context, unsigned int id);
    static void fn_71004CE680(GfMenuCallContext* context);
    // Placeholder names (no symbol). fn_71004CDED0: the shown tip's page count (its "text1".."text4" up to the
    // first empty one) into m_page's maximum, page 0 shown; fn_71004CE2C0 refills m_idList with the seen tips of
    // BDAT 0x206, the first selected; fn_71004CE3A0 shows LAY_list's items (GfMenuObjTips::refreshList's twin)
    void fn_71004CDED0();
    void fn_71004CE2C0();
    void fn_71004CE3A0();

    // (the names below are not the original's)
    mm::mtl::IntrusivePtr<GfMenuReferenceNumber> m_tipsId;  // 0x28: the tips id LAY_sub shows (its open event's)
    // 0x30: the page LAY_sub shows (value) and the tip's page count (maximum)
    mm::mtl::IntrusivePtr<GfMenuReferenceNumber> m_page;
    GfMenuIDList* m_idList;  // 0x38: the constructor's create, the destructor releases it
    bool m_fromList;  // 0x40: LAY_sub was opened from LAY_list (set by the list's open, cleared by its close)
};

// table lbl_7100E3A640: LAY_sub's listener (initialize news it; the name is not the original's, it rests on the
// layout it is registered on)
class GfMenuObjMnu323Tips::SubListener : public ::ui::UIObjectListener {
public:
    SubListener(GfMenuObjMnu323Tips* owner) : m_fade(0), m_reserved(), m_owner(owner) {}
    virtual ~SubListener() {}  // slot 0: its D1 slot is the base's destructor
    virtual void reciveEvent(ui::EventData const& event, unsigned int handle);  // slot 2
    // (the names below are not the original's)
    int m_fade;  // 0xC: 1 while the open fade (0x21) runs, 2 while the close fade (0x22) runs, 0 after event 3
    unsigned int m_reserved[3];  // 0x10: the constructor clears them; nothing reads them
    GfMenuObjMnu323Tips* m_owner;  // 0x20
};

// table lbl_7100E3A668: LAY_list's listener (initialize news it; the name is GfMenuObjTips::ListListener's, whose
// events it has)
class GfMenuObjMnu323Tips::ListListener : public ::ui::UIObjectListener {
public:
    ListListener(GfMenuObjMnu323Tips* owner) : m_reserved(), m_owner(owner) {}
    virtual ~ListListener() {}  // slot 0: its D1 slot is the base's destructor
    virtual void reciveEvent(ui::EventData const& event, unsigned int handle);  // slot 2
    unsigned int m_reserved[4];  // 0xC: the constructor clears them; nothing reads them (the name is not the original's)
    GfMenuObjMnu323Tips* m_owner;  // 0x20
};
}  // namespace gf

#endif
