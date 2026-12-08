#ifndef CLASSES_GF_UNIT_710054E1A0_H
#define CLASSES_GF_UNIT_710054E1A0_H

#include "classes/mm/mtl/PtrSingleton.h"

namespace fw { class UpdateInfo; }
namespace gf { class GfSetupParam; }
namespace gf { class MapjumpCallbackInfo; }
namespace gf { enum GEV : int; }

namespace gf {
// Switch 2 only: a field singleton of unit_710054E1A0 that GfFieldManager builds, updates, tells of map jumps and
// destroys like GfFieldTbox (table lbl_7100E3CCC0, base PtrSingleton table lbl_7100E3CCE0, 0x38 bytes, instance in
// PtrSingleton::sys()'s s_instance at lbl_7101070A18). Its big step (fn_710054E6E0) drops the items itm%dID/itm%dNum/
// itm%dPer of a bound gimmick, reading baseHeight, box_distance, initWaitTime and disposeWaitTime from bdat 0xB8.
// No symbol, RTTI or donor names it (the name is not the original's); the functions keep their placeholders.
class GfFieldGmkDropitem : public ::mm::mtl::PtrSingleton< ::gf::GfFieldGmkDropitem> {
public:
    virtual ~GfFieldGmkDropitem();  // slot 0: fn_710054E1A0
    // builds the instance (operator new(0x38) from allocator 1, constructor fn_710054E160): GfFieldTbox::build's twin
    static void fn_710054E510(const GfSetupParam& param);
    // resets the drop (fades its effect out) and deletes the instance: GfFieldTbox::destroy's twin
    static void fn_710054E560();
    // runs the current step (a member function pointer) while the instance is active: GfFieldTbox::update's twin
    static void fn_710054E5E0(const fw::UpdateInfo& info);
    // on GEV 1 resets the drop and fades its effect out: GfFieldTbox::gevMapjump's twin
    void fn_710054E230(GEV gev, const MapjumpCallbackInfo& info);
};
}  // namespace gf

#endif
