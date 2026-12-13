#ifndef CLASSES_GF_TUNK_E31EF0_H
#define CLASSES_GF_TUNK_E31EF0_H

#include "classes/gf/GfMenuAdapter.h"
#include "classes/gf/GfMenuReferenceNumber.h"
#include "mm/mtl/Delegate.h"
#include "mm/mtl/FixStr.h"
#include "mm/mtl/IntrusivePtr.h"

namespace fw { class UpdateInfo; }
namespace ui { class UIObjectPlugin; }

namespace gf {
// Switch 2 (no RTTI, no symbol; table lbl_7100E31F18, 0x10 bytes): what TUnk_E31EF0 reads a reference number
// through; gf::fn_71003B9850 makes two over its references. Like GfMenuBtlchAdapter::ReferenceConverter (the same
// destructor), without a getter: the adapter reads m_reference itself. Placeholder name
class TUnk_E31F18 {
public:
    TUnk_E31F18(mm::mtl::IntrusivePtr<GfMenuReferenceNumber> reference) : m_reference(reference) {}
    virtual ~TUnk_E31F18() { m_reference = nullptr; }  // slot 0 (fn_71003B9AA0, deleting fn_71003B9B40)
    mm::mtl::IntrusivePtr<GfMenuReferenceNumber> m_reference;
};

// Switch 2 adapter (no RTTI, no symbol; table lbl_7100E31EF0, 0x90 bytes): a tip's title, message, page
// ("<page>/<pages>") or thumbnail of the tips table (BDAT 0x206; its texts in 0x207), by the tip id and page
// GfMenuObjMnu323Tips::initialize hands gf::fn_71003B9850 (inferred a tips adapter; placeholder name). The class lies
// between TUnk_E31EA8 and GfMenuMissionAdapter in gf_menu_mission_adapter's split range (0x71003B93B0..0x71003B9C00)
class TUnk_E31EF0 : public ::gf::GfMenuAdapter {
public:
    // a display callback (with the tip id, page and page count) and the plugin create makes for it (the table
    // lbl_7100E88E90: title, message, page, thumbnail)
    struct TypeSetup {
        bool (TUnk_E31EF0::*func)(int id, int page, int pages);
        GfMenuAdapter::PluginSetup plugin;
    };
    TUnk_E31EF0(ui::UIObjectPlugin* plugin, bool changed);  // fn_71003B93B0 (out of line, before create)
    virtual ~TUnk_E31EF0();  // slot 0 (fn_71003B9410, deleting fn_71003B9480)
    virtual void update(fw::UpdateInfo const&);  // slot 2 (fn_71003B99C0)
    // the adapter it makes for a UI object (by its handle), of a type (fn_71003B94B0)
    static TUnk_E31EF0* create(unsigned int handle, unsigned int type, bool changed);
    bool fn_71003B95A0(int id, int page, int pages);  // the tip's "title" text
    bool fn_71003B9660(int id, int page, int pages);  // the page's message ("text<page + 1>")
    bool fn_71003B9730(int id, int page, int pages);  // "<page + 1>/<pages>", when there is more than one page
    bool fn_71003B97B0(int id, int page, int pages);  // the page's thumbnail image ("image<page + 1>")
    mm::mtl::Delegate<bool(int, int, int)> m_update;  // 0x30: its type's callback; update shows what it returns
    // 0x50..0x58: what update last read from the references (the names are not the original's)
    int m_id;
    int m_page;
    int m_pages;
    mm::mtl::FixStr<32> m_pageText;  // 0x5C: fn_71003B9730's text
    TUnk_E31F18* m_idReference;  // 0x80: the tip id's value (the name is not the original's)
    TUnk_E31F18* m_pageReference;  // 0x88: the page's value and, as its maximum, the page count
};
}  // namespace gf

#endif
