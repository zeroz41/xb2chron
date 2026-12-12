#ifndef CLASSES_GF_UNIT_71003FF6F0_H
#define CLASSES_GF_UNIT_71003FF6F0_H

#include "classes/gf/GfMenuObject.h"
#include "classes/ui/UIManager.h"
#include "classes/ui/UIObjectListener.h"
#include "gf/GfMenuObjUtil.h"
#include "gf/GfMenuSequence.h"
#include "gf/GfUtil.h"
#include "ui/EventData.h"
#include "mm/mtl/FixedVector.h"

namespace gf { class GfMenuCallContext; }
namespace ui { class UIObjectNumberPlugin; }

namespace gf {
// Switch 2 menu objects of unit_71003FF6F0 (no RTTI, no symbol, no Switch 1 counterpart). GfMenuManager's creator
// table news each one for the layout its comment names.
// The class names are not the original's: they spell the layout's name.

// table lbl_7100E36088, 0x318 bytes, layout "mnu320_amiibo", constructor fn_71003FF6F0: reads an amiibo figure
// (gf::util's fw::TUnk_E1D820 helpers) and gives what AMB_SpecialAmiibo / AMB_ItemLot list for it
class GfMenuObjMnu320Amiibo : public ::gf::GfMenuObject {
public:
    class MainListener;
    class ReadListener;
    // one item of an AMB_ItemLot row ("Item%d" / "Num%d", 1..5; the names are not the original's)
    struct LotItem {
        unsigned short m_item;
        unsigned char m_num;
    };
    // what a figure gives (fn_71004006E0 fills it, fn_7100400200 shows it, fn_7100400AE0 adds it; the names are not
    // the original's)
    struct Reward {
        // the object's constructor zeroes all but m_reserved
        Reward() : m_kind(0), m_values(), m_lot(0) {}
        // 0 nothing, 1-4 m_values[m_kind - 1] (menu_ms 0x758-0x75B show them), 5 the items of the AMB_ItemLot row m_lot
        int m_kind;
        int m_values[4];
        unsigned int m_reserved;  // written and read by none of this unit's code
        unsigned short m_lot;
        mm::mtl::FixedVector<LotItem, 5> m_items;
    };
    // inline helpers like the other menu objects' (GfMenuObjBladeSet2's setFadeIn/setFadeOut and sendEvent): the
    // callers' stack order shows them inlined. The zoom fade (cmn_fade_motion_zoom_2) of an object with its end event
    // hooked, and an event of that type and first parameter to an object (the names are not the original's)
    static void setFadeIn(unsigned int handle, int eventId) {
        GfMenuObjUtil::CtrlParam param;
        // why this order: it gives fn_71004004C0's constant registers (eventId in w10 first, the methods later)
        param.m_methods = 0x10000000;
        param.m_motionLib = "cmn_fade_motion_zoom_2";
        param.m_eventId = eventId;
        param.m_setDefault = true;
        param.m_motion = "fade_in";
        GfMenuObject::hookCtrlEvent(handle, GfMenuObjUtil::startCtrl(handle, param, nullptr));
    }
    static void setFadeOut(unsigned int handle, int eventId) {
        GfMenuObjUtil::CtrlParam param;
        // why this order: setFadeIn's, with m_startFlags before the motion (fn_71004000C0's constant registers)
        param.m_methods = 0x10000000;
        param.m_motionLib = "cmn_fade_motion_zoom_2";
        param.m_eventId = eventId;
        param.m_setDefault = true;
        param.m_startFlags = 10;
        param.m_motion = "fade_out";
        GfMenuObject::hookCtrlEvent(handle, GfMenuObjUtil::startCtrl(handle, param, nullptr));
    }
    static void sendEvent(unsigned int handle, unsigned int type, unsigned int param) {
        ui::EventData event;
        event.m_type = type;
        event.m_param0 = param;
        ui::UIManager::get()->requestObjectEvent(handle, event, 0.0f);
    }
    // MainListener's open (0x101) and LAY_main's fade-in end (3, 1): starts reading and queues the wait for it; inline
    // (both copies keep the owner across gf::util::fn_71006602A0; the name is not the original's)
    void startRead() {
        util::fn_71006602A0();
        m_seq.clear();
        m_seq.addJob(&GfMenuObjMnu320Amiibo::fn_71004004C0);
    }
    // fn_71004004C0's and fn_71004006E0's error path, inline in both (same stores, same order): drops the queued jobs,
    // shows GfMenuObjCommonText error `error` and closes LAY_main (0x102); defined in the unit (the name is not the
    // original's)
    void showError(unsigned int error);
    GfMenuObjMnu320Amiibo(unsigned int handle);
    virtual ~GfMenuObjMnu320Amiibo();  // slot 0
    virtual void initialize();  // slot 2
    virtual void finalize();  // slot 3
    virtual void update(const fw::UpdateInfo& info);  // slot 4
    // fn_71003FFE70: job: once m_callContext has ended, opens LAY_main again (0x101)
    bool fn_71003FFE70(float deltaTime);
    // fn_71004000C0: job: fills TXT_read_num / IMG_read_gauge up to 100 over a second, then fades LAY_read out
    bool fn_71004000C0(float deltaTime);
    // fn_7100400200: job: looks the reward up (fn_71004006E0) and shows it in m_callContext
    bool fn_7100400200(float deltaTime);
    // fn_7100400360: job: once m_callContext has ended, adds the reward (fn_7100400AE0)
    bool fn_7100400360(float deltaTime);
    // fn_71004003D0: job: when the figure has a special item and fn_710052F7D0 is clear, gives item 0x6273 and opens
    // GfMenuObjSpecialAmiibo on m_amiiboContext
    bool fn_71004003D0(float deltaTime);
    // fn_7100400420: job: once m_amiiboContext has ended, opens LAY_main again (0x101)
    bool fn_7100400420(float deltaTime);
    // fn_71004004C0: job: waits for the reading (gf::util::fn_71006602D0): its errors close LAY_main, a figure read
    // fades LAY_read in
    bool fn_71004004C0(float deltaTime);
    // fn_71004006E0: the reward of the figure read; false (with an error shown) when it cannot be given
    bool fn_71004006E0(Reward& reward);
    // fn_7100400A10: shows menu_ms row `message` formatted with `value` in m_callContext
    void fn_7100400A10(unsigned int message, int value);
    // fn_7100400AE0: adds the reward
    void fn_7100400AE0(const Reward& reward);
    // fn_7100400BB0: the items of AMB_ItemLot row `lot`; false when it has none
    bool fn_7100400BB0(mm::mtl::FixedVector<LotItem, 5>& items, unsigned short lot);
    GfMenuSequence<GfMenuObjMnu320Amiibo, 8> m_seq;
    // the call context of the reward's and the errors' texts (the name is not the original's)
    GfMenuCallContext* m_callContext;
    // TXT_read_num's and IMG_read_gauge's numbers (0..100; the names are not the original's)
    ui::UIObjectNumberPlugin* m_readNumber;
    ui::UIObjectNumberPlugin* m_readGauge;
    Reward m_reward;
    float m_readTime;  // fn_71004000C0's seconds (the name is not the original's)
    // GfMenuObjSpecialAmiibo's call context (the name is not the original's)
    GfMenuCallContext* m_amiiboContext;
};

// table lbl_7100E360D0: LAY_main's listener, which initialize registers (the name is not the original's)
class GfMenuObjMnu320Amiibo::MainListener : public ::ui::UIObjectListener {
public:
    MainListener(GfMenuObjMnu320Amiibo* owner) : m_reserved0C(), m_owner(owner) {}
    virtual ~MainListener() {}  // slot 0
    virtual void reciveEvent(ui::EventData const& event, unsigned int handle);  // slot 2
    unsigned char m_reserved0C[0x10];  // zeroed by the constructor, read by none of this listener's code
    GfMenuObjMnu320Amiibo* m_owner;
};

// table lbl_7100E360F8: LAY_read's listener, which initialize registers: the end of its fade-in (event 3, 3) queues
// the read gauge's job, the end of its fade-out (3, 4) the reward's (the name is not the original's)
class GfMenuObjMnu320Amiibo::ReadListener : public ::ui::UIObjectListener {
public:
    ReadListener(GfMenuObjMnu320Amiibo* owner) : m_reserved0C(), m_owner(owner) {}
    virtual ~ReadListener() {}  // slot 0
    virtual void reciveEvent(ui::EventData const& event, unsigned int handle);  // slot 2
    unsigned char m_reserved0C[0x10];  // zeroed by the constructor, read by none of this listener's code
    GfMenuObjMnu320Amiibo* m_owner;
};
}  // namespace gf

#endif
