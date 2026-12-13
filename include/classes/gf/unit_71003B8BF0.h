#ifndef CLASSES_GF_UNIT_71003B8BF0_H
#define CLASSES_GF_UNIT_71003B8BF0_H

#include "classes/gf/GfMenuGfObjAdapter.h"

namespace fw { class UpdateInfo; }
namespace ui { class UIObjectPlugin; }
namespace gf { class GF_OBJ_HANDLE; }
namespace gf { class GfMenuAdapter; }
namespace gf { class TUnk_E31EA8; }

namespace gf {
// Switch 2 adapter factory of unit_71003B8BF0 (no RTTI, no symbol, no Switch 1 counterpart), shaped like
// fn_71003B8920: the display plugin of its type's entry on handle's object and an adapter over it for obj, nullptr when
// either is missing. It makes a TUnk_E31EA8 (GfMenuObjMnu314PcGauge's fn_71004C0380 calls that class's changeGfObj,
// slot 3, on what it returns). Its class is not known yet, so it stays a placeholder free function.
TUnk_E31EA8* fn_71003B8DB0(unsigned int handle, unsigned int type, GF_OBJ_HANDLE* obj, bool changed);

// Switch 2 adapter class of unit_71003B8BF0 (no RTTI, no symbol, no Switch 1 counterpart; table lbl_7100E31D60,
// 0x60 bytes): GfMenuGfObjAdapter's shape without the converters. fn_71003B8920 news one for its type's entry and
// passes the entry's callback; update shows that callback's result for m_handle. Placeholder name.
class TUnk_E31D60 : public GfMenuAdapter, public TUnk_B5C118 {
public:
    TUnk_E31D60(ui::UIObjectPlugin* plugin, bool changed, GF_OBJ_HANDLE* obj,
                bool (TUnk_E31D60::*func)(GF_OBJ_HANDLE*));  // fn_71003B8CA0
    virtual ~TUnk_E31D60();  // slot 0
    virtual void update(fw::UpdateInfo const&);  // slot 2
    virtual void changeGfObj(GF_OBJ_HANDLE* handle);  // slot 3
    GF_OBJ_HANDLE* m_handle;  // 0x38: the object shown (-1: none), as GfMenuGfObjAdapter's (the name is not the original's)
    // 0x40: the type entry's callback, called with m_handle (the name is not the original's)
    mm::mtl::Delegate<bool(GF_OBJ_HANDLE*)> m_update;
};
}  // namespace gf

#endif
