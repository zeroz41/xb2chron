#ifndef CLASSES_GF_GF_MENU_OBJ_EXP_GET_H
#define CLASSES_GF_GF_MENU_OBJ_EXP_GET_H

#include "classes/gf/GfMenuObject.h"
#include "classes/ui/UIObjectListener.h"

namespace gf { class GfMenuCallContext; }
namespace ui { class UICtrlCursorSelect; }
namespace ui { class UISelectObjList; }
namespace ui { struct EventData; }

namespace gf {
// table lbl_7100E38850 (no RTTI, no symbol, no Switch 1 counterpart): a Switch 2 menu object of gf_menu_obj_exp_get,
// 0x50 bytes, attached object 0x9A. The name is not the original's: it pages the ExTips texts (bdat table 0x208,
// MNU_ExTipsPage, and 0x209, menu_extips_ms); the title's ExTips and Information states open it as full-screen menu 8
// (TitleMenu::fn_710014E600/fn_710014E720), GfMenuManager's creator for it news 0x50 bytes.
class GfMenuObjExTips : public ::gf::GfMenuObject {
public:
    // the listeners initialize registers (the names are not the original's; their tables are listed below)
    class BodyListener;
    class TopListener;
    class PageListener;
    class TitleListener;
    class TitleIndexListener;
    GfMenuObjExTips(unsigned int handle);
    virtual ~GfMenuObjExTips();  // slot 0
    virtual void initialize();  // slot 2
    virtual void finalize();  // slot 3
    virtual void update(const fw::UpdateInfo& info);  // slot 4
    // plays "in%02d" (out false) or "out%02d" (out true) with the page's animation number on LAY_body's IMG_content
    void fn_7100482FD0(int out, unsigned int anim);
    // plays "in" or "out" on LAY_title's IMG_title_content
    void fn_71004830A0(int out);

    // 0x28-0x48: the constructor zeroes them (the names are not the original's)
    ui::UISelectObjList* m_topList;  // initialize's, over LAY_body's LAY_top_item@%02d
    ui::UICtrlCursorSelect* m_topCursor;  // initialize's, on LAY_top_list_cursor over m_topList
    int m_topIndex;  // the top list's selected item (the page is its id + 1 in table 0x208)
    unsigned int m_pageCount;  // table 0x208's id count
    unsigned int m_animNo;  // the selected page's "anim_no"
    unsigned int m_openHandle;  // the top list's or page's handle from its open event, cleared by the body's close
    bool m_isAdvertize;  // GfManager::isExecModeAdvertize at initialize
};

// table lbl_7100E38898: LAY_body's listener
class GfMenuObjExTips::BodyListener : public ::ui::UIObjectListener {
public:
    BodyListener(GfMenuObjExTips* owner) : m_reserved0C(), m_owner(owner) {}
    virtual ~BodyListener() {}  // slot 0
    virtual void reciveEvent(ui::EventData const& event, unsigned int handle);  // slot 2
    unsigned char m_reserved0C[0x10];  // zeroed by the constructor, read by none of this listener's code
    GfMenuObjExTips* m_owner;
};
// table lbl_7100E388C0: LAY_top's listener
class GfMenuObjExTips::TopListener : public ::ui::UIObjectListener {
public:
    TopListener(GfMenuObjExTips* owner) : m_reserved0C(), m_owner(owner) {}
    virtual ~TopListener() {}  // slot 0
    virtual void reciveEvent(ui::EventData const& event, unsigned int handle);  // slot 2
    unsigned char m_reserved0C[0x10];  // zeroed by the constructor, read by none of this listener's code
    GfMenuObjExTips* m_owner;
};
// table lbl_7100E388E8: LAY_page's listener
class GfMenuObjExTips::PageListener : public ::ui::UIObjectListener {
public:
    PageListener(GfMenuObjExTips* owner) : m_reserved0C(), m_owner(owner) {}
    virtual ~PageListener() {}  // slot 0
    virtual void reciveEvent(ui::EventData const& event, unsigned int handle);  // slot 2
    unsigned char m_reserved0C[0x10];  // zeroed by the constructor, read by none of this listener's code
    GfMenuObjExTips* m_owner;
};
// table lbl_7100E38910: LAY_title's listener (the ExTips mode's)
class GfMenuObjExTips::TitleListener : public ::ui::UIObjectListener {
public:
    TitleListener(GfMenuObjExTips* owner) : m_reserved0C(), m_owner(owner) {}
    virtual ~TitleListener() {}  // slot 0
    virtual void reciveEvent(ui::EventData const& event, unsigned int handle);  // slot 2
    unsigned char m_reserved0C[0x10];  // zeroed by the constructor, read by none of this listener's code
    GfMenuObjExTips* m_owner;
};
// table lbl_7100E38938: LAY_title_index's listener (the ExTips mode's)
class GfMenuObjExTips::TitleIndexListener : public ::ui::UIObjectListener {
public:
    TitleIndexListener(GfMenuObjExTips* owner) : m_reserved0C(), m_owner(owner) {}
    virtual ~TitleIndexListener() {}  // slot 0
    virtual void reciveEvent(ui::EventData const& event, unsigned int handle);  // slot 2
    unsigned char m_reserved0C[0x10];  // zeroed by the constructor, read by none of this listener's code
    GfMenuObjExTips* m_owner;
};

// Like GfMenuObjOption::attach for object 0x86: starts `context` on attached object 0x9A; true when the object is there.
bool fn_7100482A60(GfMenuCallContext* context);

// The class's mode byte (lbl_71011B1390): TitleMenu::fn_710014E600 sets it before opening the menu for ExTips,
// fn_710014E720 clears it for Information, the destructor clears it; with it set the setup shows LAY_title and
// LAY_title_index (the name is not the original's).
extern bool g_menuExTipsMode;
}  // namespace gf

#endif
