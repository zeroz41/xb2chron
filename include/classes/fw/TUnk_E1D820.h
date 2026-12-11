#ifndef CLASSES_FW_TUNK_E1D820_H
#define CLASSES_FW_TUNK_E1D820_H

#include "classes/fw/ManagerObject.h"
#include "classes/mm/mtl/PtrSingleton.h"

namespace fw {
// table 0x7100E1D820 (unit fw/ManagerObject): a manager Switch 2 adds. Framework::createManager makes it last
// (0x378 bytes, constructor fn_7100154260), destroyManager deletes it first. Like CameraManager, its base at 0x10
// is its singleton (the constructor stores this in lbl_7100F26AE0, PtrSingleton's instance). The class name is a
// placeholder: no donor names it.
class TUnk_E1D820 : public ::fw::ManagerObject, public ::mm::mtl::PtrSingleton< ::fw::TUnk_E1D820> {
public:
    TUnk_E1D820();  // fn_7100154260 (out of line: the vtables, an EventWait at 0x318, zeroed fields)
    virtual ~TUnk_E1D820();  // slot 0 (fn_7100154300; deleting fn_71001543F0)

    unsigned char pad_18[0x360];
};
}  // namespace fw

#endif
