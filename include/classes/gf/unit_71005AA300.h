#ifndef CLASSES_GF_UNIT_71005AA300_H
#define CLASSES_GF_UNIT_71005AA300_H

#include "classes/fw/ParamList.h"
#include "classes/gf/GfAllocator.h"
#include "classes/gf/Plugin.h"
#include "mm/mtl/IntrusivePtr.h"

namespace fw { class UpdateInfo; }
namespace gf { class GF_OBJ_HANDLE; }
namespace gf { class GfComBehavior; }
namespace gf { class TUnk_E3FD40; }

namespace gf {
// Switch 2 only (Mercenaries Plus): the wave player behavior's plugin 5 (0x28 bytes, table lbl_7100E3ED78, m_rtti
// lbl_71011B2770 naming Plugin's as its base). It is AccessPlugin's twin for the wave battle: the same param list
// (the param manager's list 5, AccessParam), the same reach test with MsgPcFieldGetAccessType, and changes of its
// target passed on with SCOM_ACCESS_TARGET; the wave player's idle and move states read its target to pick the
// gimmick state. Switch 2 keeps no class names (its m_rtti names ""), and no symbol or donor names it (the name is
// not the original's: it rests on that twin).
class WavePlayerAccessPlugin : public ::gf::Plugin {
public:
    WavePlayerAccessPlugin();
    // its index in the wave player behavior's plugins (the idle and move states read it there)
    enum { PLUGIN_ID = 5 };
    // what the wave player behavior's plugin manager makes it with (fn_71005A96B0)
    static Plugin* create() {
        return new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) WavePlayerAccessPlugin;
    }
    // the order of the unit's code (ctor, dtors, onActivate, onDeactivate, fn_71005AAD80, getRTTI, onSetup,
    // onCleanup, onUpdate) is the order of their definitions: none of them is inline
    virtual const mm::mtl::RTTI* getRTTI() const;  // slot 0
    // puts the action window back (SCOM_ACTION_WINDOW_POS 0)
    virtual ~WavePlayerAccessPlugin();  // slot 1
    virtual void onActivate();    // slot 3
    virtual void onDeactivate();  // slot 4: forgets the target and the property
    // finds the property, takes the param list and moves the action window (SCOM_ACTION_WINDOW_POS -64)
    virtual bool onSetup(GfComBehavior& behavior);  // slot 5
    virtual void onCleanup(GfComBehavior& behavior);  // slot 6: forgets the target and passes it on
    virtual void onUpdate(GfComBehavior& behavior, const fw::UpdateInfo& info);  // slot 7: fn_71005AAD80
    // AccessPlugin::update's twin: the gimmick the battle's fsm control gives the member, while it is in reach and
    // answers MsgPcFieldGetAccessType, a gimmick (type 8) that lists the member's chara (fn_71005608B0) becomes the
    // target; a change is passed on with SCOM_ACCESS_TARGET unless another member still targets the old one
    void fn_71005AAD80(GfComBehavior& behavior, const fw::UpdateInfo& info);

    static mm::mtl::RTTI m_rtti;

    // (the names below are not the original's, after AccessPlugin's)
    GF_OBJ_HANDLE* m_target;  // 0x10: the gimmick the member can access (-1: none)
    TUnk_E3FD40* m_property;  // 0x18: the member's wave property (onSetup's)
    mm::mtl::IntrusivePtr<fw::ParamList> m_paramList;  // 0x20: onSetup's: the param manager's list 5 (AccessParam)
};
}  // namespace gf

#endif
