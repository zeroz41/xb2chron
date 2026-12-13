#ifndef CLASSES_GF_UNIT_71003B8DB0_H
#define CLASSES_GF_UNIT_71003B8DB0_H

#include "classes/gf/GfMenuGfObjAdapter.h"

namespace fw { class UpdateInfo; }
namespace ui { class UIObjectPlugin; }
namespace gf { class GF_OBJ_HANDLE; }

namespace gf {
// Switch 2 adapter class (no RTTI, no symbol, no Switch 1 counterpart; table lbl_7100E31EA8, 0x60 bytes), the same
// shape as TUnk_E31D60: fn_71003B8DB0 news one for its type's entry (table lbl_7100E31DA8) and passes the entry's
// callback, a member below that shows something of m_handle's wave battle property (TUnk_E3FD40). Its constructor,
// virtuals, invoker and last three callbacks lie in gf_menu_mission_adapter's split range (session61 d71: that range's
// fn_71003B9xxx belong to this unit). Placeholder names.
class TUnk_E31EA8 : public GfMenuAdapter, public TUnk_B5C118 {
public:
    // a display callback and the plugin fn_71003B8DB0 makes for it (0x20 bytes)
    struct TypeSetup {
        bool (TUnk_E31EA8::*func)(GF_OBJ_HANDLE*);
        GfMenuAdapter::PluginSetup plugin;
    };
    TUnk_E31EA8(ui::UIObjectPlugin* plugin, bool changed, GF_OBJ_HANDLE* obj,
                bool (TUnk_E31EA8::*func)(GF_OBJ_HANDLE*));  // fn_71003B92E0
    virtual ~TUnk_E31EA8();  // slot 0 (fn_71003B9350)
    virtual void update(fw::UpdateInfo const&);  // slot 2 (fn_71003B9240)
    virtual void changeGfObj(GF_OBJ_HANDLE* handle);  // slot 3 (fn_71003B92A0)
    // the type callbacks, in table order
    bool fn_71003B8EB0(GF_OBJ_HANDLE* handle);  // whether there is an object (handle not -1)
    bool fn_71003B8EC0(GF_OBJ_HANDLE* handle);  // whether there is none
    // whether the property's state bit 0 is set, its fn_71005BC0F0 and fn_71005BB7B0 hold and its fn_71005BB7A0 is 0
    bool fn_71003B8ED0(GF_OBJ_HANDLE* handle);
    bool fn_71003B8F70(GF_OBJ_HANDLE* handle);  // the number: the property's fn_71005BBFA0
    // the number: the icon image of the face of the object (type 4) whose id is the property's fn_71005BB1C0
    bool fn_71003B8FF0(GF_OBJ_HANDLE* handle);
    bool fn_71003B90A0(GF_OBJ_HANDLE* handle);  // the number: the property's fn_71005BBFB0
    bool fn_71003B9140(GF_OBJ_HANDLE* handle);  // the number: the property's fn_71005BC950
    bool fn_71003B91C0(GF_OBJ_HANDLE* handle);
    GF_OBJ_HANDLE* m_handle;  // 0x38: the object shown (-1: none) (the name is not the original's)
    // 0x40: the type entry's callback, called with m_handle (the name is not the original's)
    mm::mtl::Delegate<bool(GF_OBJ_HANDLE*)> m_update;
};
}  // namespace gf

#endif
