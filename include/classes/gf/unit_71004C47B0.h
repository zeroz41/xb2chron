#ifndef CLASSES_GF_UNIT_71004C47B0_H
#define CLASSES_GF_UNIT_71004C47B0_H

#include "classes/gf/GfMenuObject.h"
#include "classes/ui/UIObjectListener.h"
#include "gf/GfMenuSequence.h"
#include "gf/SoundHandle.h"

namespace ui { struct EventData; }
namespace ui { class UISelectObjList; }
namespace ui { class UICtrlRadarGraph; }

namespace gf {
// Switch 2 menu objects of unit_71004C47B0 (no RTTI, no symbol, no Switch 1 counterpart). GfMenuManager's creator
// table news each one for the layout its comment names.
// The class names are not the original's: they spell the layout's name.

// table lbl_7100E3A410, 0x188 bytes, layout "mnu308_mercenary_plus_root", constructor fn_71004C47B0
// GfMenuObjMercenaryRoot's twin: the same fields and size and the twin's code, except that it attaches as call 0x92
// (the twin 0x4D), changes to sub layers 0x4E/0x4C (the twin 0x37/0x34) and its close also handles a direct open
// (GfMenuObjMainMenu2::isOpenDirect) unless s_keepLayer is set. The member, listener and field names are the twin's
// (they are not the original's).
class GfMenuObjMnu308MercenaryPlusRoot : public ::gf::GfMenuObject {
public:
    class MainListener;
    GfMenuObjMnu308MercenaryPlusRoot(unsigned int handle);
    // in-class: its D1/D0 follow the unit's last function (the twin's are out of line after its constructor)
    virtual ~GfMenuObjMnu308MercenaryPlusRoot() {}  // slot 0
    // fn_71004C4810: GfMenuObjMercenaryRoot::openBg's twin (the same code, attached object 0x92 for the twin's
    // 0x4D): sends event 0x21 with the image to the background; GfMenuObjMnu308MercenaryPlusRpt::seqStart calls it
    // where the twin's report calls GfMenuObjMercenaryRoot::openBg (the name is the twin's, not the original's)
    static void openBg(int image);
    // fn_71004C4880: GfMenuObjMercenaryRoot::closeBg's twin (event 2 with 1 to attached object 0x92) (the name is the
    // twin's, not the original's)
    static void closeBg();
    // fn_71004C48F0: sets s_keepLayer (no caller found in code; a function pointer elsewhere may hold it)
    static void fn_71004C48F0();
    virtual void initialize();  // slot 2
    virtual void finalize();  // slot 3
    virtual void update(const fw::UpdateInfo& info);  // slot 4
    bool seqWaitBGStream(float deltaTime);  // the twin's name
    // lbl_71011B16C0: when set, the main listener's close (event 2) neither returns the sub layer nor closes the
    // direct-open layer; its open (event 1) clears it (the name is not the original's)
    static bool s_keepLayer;
    // the image IMG_bg shows: -1 until openBg's first, which fades it in, then each one fades in over it on
    // IMG_bg_front (the twin's field; the name is not the original's)
    int m_bgImage;
    GfMenuSequence<GfMenuObjMnu308MercenaryPlusRoot, 4> m_seq;
    // the menu's music, from GfMenuObjUtil::playBGM; kNone when none plays (the name is not the original's)
    SoundHandle::Id m_bgm;
};

// table lbl_7100E3A458: LAY_main's listener (the twin's MainListener; the name is not the original's)
class GfMenuObjMnu308MercenaryPlusRoot::MainListener : public ::ui::UIObjectListener {
public:
    MainListener(GfMenuObjMnu308MercenaryPlusRoot* owner) : m_reserved0C(), m_owner(owner) {}
    virtual ~MainListener() {}  // slot 0
    virtual void reciveEvent(ui::EventData const& event, unsigned int handle);  // slot 2
    unsigned char m_reserved0C[0x10];  // zeroed by the constructor, read by none of this listener's code
    GfMenuObjMnu308MercenaryPlusRoot* m_owner;
};

// table lbl_7100E3A480, 0x40 bytes, layout "mnu308_mercenary_plus_stats", constructor fn_71004C4FD0
// GfMenuObjCmnStatus's twin: the same fields and size and the twin's code, attached as call 0x93 (the twin 0x52);
// of the twin's static page calls only openBlStatus and closeBlStatus exist. The member, listener and field names
// are the twin's (they are not the original's).
class GfMenuObjMnu308MercenaryPlusStats : public ::gf::GfMenuObject {
public:
    class CharStatusListener;
    class MainListener;
    GfMenuObjMnu308MercenaryPlusStats(unsigned int handle);
    virtual ~GfMenuObjMnu308MercenaryPlusStats();  // slot 0
    // fn_71004C5140 / fn_71004C51D0: GfMenuObjCmnStatus::openBlStatus/closeBlStatus's twins: open (0x21, with both
    // parameters as the event's m_param0/m_param1; callers pass 0 and -1) and close (0x22) LAY_status_bl of the
    // object attached as call 0x93 (GfMenuObjMnu308MercenaryPlusForm's FormListener calls both where the twin
    // GfMenuObjMercenaryForm's calls GfMenuObjCmnStatus's) (the names are the twin's, not the original's)
    static void openBlStatus(unsigned int eventKind, int eventIndex);
    static void closeBlStatus();
    virtual void initialize();  // slot 2
    virtual void finalize();  // slot 3
    virtual void update(const fw::UpdateInfo& info);  // slot 4
    // the twin's page fillers (see GfMenuObjCmnStatus; the names are the twin's)
    void updateBladeBase(unsigned int id);
    void setDrPageParam(unsigned int handle);
    void setDrPageParamIra(unsigned int handle);
    void setBlPageParamIra(unsigned int handle);
    void setBlPageParam(unsigned int handle);
    void updateDriverBase(unsigned int id);
    // lbl_71011B16C1: whether the driver's [0] and the blade's [1] page is open (the twin's)
    static bool s_DispFlag[2];
    // lbl_71011B16C3: whether the driver page shows the team's name (the twin's; the constructor clears it)
    static bool s_IraFrontMode;
    // the driver's [0] and the blade's [1] parameter lists (the twin's fields; the names are not the original's)
    ui::UISelectObjList* m_paramLists[2];
    ui::UICtrlRadarGraph* m_ideaGraph;  // POL_status_dr_idea_graph's (the name is not the original's)
};

// table lbl_7100E3A4C8: LAY_main's listener (the twin's MainListener; the name is not the original's)
class GfMenuObjMnu308MercenaryPlusStats::MainListener : public ::ui::UIObjectListener {
public:
    MainListener(GfMenuObjMnu308MercenaryPlusStats* owner) : m_reserved0C(), m_owner(owner) {}
    virtual ~MainListener() {}  // slot 0
    virtual void reciveEvent(ui::EventData const& event, unsigned int handle);  // slot 2
    unsigned char m_reserved0C[0x10];  // zeroed by the constructor, read by none of this listener's code
    GfMenuObjMnu308MercenaryPlusStats* m_owner;
};

// table lbl_7100E3A4F0: LAY_status_dr's and LAY_status_bl's listener (the twin's CharStatusListener; the name is not
// the original's)
class GfMenuObjMnu308MercenaryPlusStats::CharStatusListener : public ::ui::UIObjectListener {
public:
    CharStatusListener(GfMenuObjMnu308MercenaryPlusStats* owner) : m_reserved0C(), m_owner(owner) {}
    virtual ~CharStatusListener() {}  // slot 0
    virtual void reciveEvent(ui::EventData const& event, unsigned int handle);  // slot 2
    unsigned char m_reserved0C[0x10];  // zeroed by the constructor
    GfMenuObjMnu308MercenaryPlusStats* m_owner;
};
}  // namespace gf

#endif
