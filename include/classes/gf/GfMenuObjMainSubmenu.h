#ifndef CLASSES_GF_GFMENUOBJMAINSUBMENU_H
#define CLASSES_GF_GFMENUOBJMAINSUBMENU_H

#include "classes/gf/GfMenuObject.h"
#include "mm/mtl/FixedVector.h"

namespace ui { class UISelectObjList; }

namespace gf {
class GfMenuCallContext;

// table 0x7100B632B8: the main menu's submenus (its object is named mnu094_submenu_book, _crystal or _system), a
// list of items, each opening a menu layer
class GfMenuObjMainSubmenu : public ::gf::GfMenuObject {
public:
    class ListListener;
    class MainListener;
    // a submenu item: the menu layer it opens, the menu condition that shows it and its info text (an index into
    // message list 0x164; 0 for none) (the names are not the original's)
    struct SubmenuItem {
        unsigned int m_layer;
        unsigned int m_condition;
        unsigned short m_text;
    };
    GfMenuObjMainSubmenu(unsigned int handle);
    virtual ~GfMenuObjMainSubmenu();  // slot 0
    virtual void initialize();  // slot 2
    virtual void finalize();  // slot 3
    virtual void update(const fw::UpdateInfo& info);  // slot 4
    // Switch 2 (absent in 2.0.0): update's first step. While m_returnTitle is set it waits for the common window
    // to close, then clears the flag and, on result 0, fades the field BGM in, closes the full-screen layer and
    // returns to the title (GfPlayFactory::createReturnTitle)
    void fn_71004A9770();
    // Switch 2: false for map 10 while the scenario flag is 0xFBD-0xFC8 (ListListener asks it)
    static bool isEnableSkipTime();
    // (the field names below are not the original's)
    unsigned int m_kind;          // 1 book, 2 crystal, 3 system, 4 mercenary (Switch 2): which item table initialize picked
    unsigned int m_guideText;     // GfMenuObjOperationInfo::setGuideText's when the list opens
    unsigned int m_subIndexText;  // GfMenuObjMainMenu2::setSubIndexText's when the list opens
    ui::UISelectObjList* m_list;  // the shown items' objects
    mm::mtl::FixedVector<unsigned int, 8> m_items;  // the shown items' indexes in the kind's table
    unsigned int m_select;        // the list's first selection: the full-screen layer's parameter on open
    bool m_fadeOnClose;           // closing fades the list out first (event 0x24 clears it)
    // Switch 2: a return-to-title confirm is open (fn_71004A9770 acts on its result); a byte, not a bool:
    // fn_71004A9770 tests it with cbz (a bool reads as cmp #1)
    unsigned char m_returnTitle;
    GfMenuCallContext* m_context; // what the common texts open with
    int m_growCtrl[6];            // the items' glow controls (startCtrl's slots), -1 for none (Switch 2: six, the
                                  // ctor fills 0x70-0x87; the object is still 0x88)
};
}  // namespace gf

#endif
