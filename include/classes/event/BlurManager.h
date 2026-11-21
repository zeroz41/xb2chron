#ifndef CLASSES_EVENT_BLURMANAGER_H
#define CLASSES_EVENT_BLURMANAGER_H
#include "classes/event/IManager.h"
#include "classes/mm/mtl/Singleton.h"

namespace event { enum MSG_TYPE : int; }

namespace event {
// table 0x7100B3CE08; base at 0x0 event::IManager, base at 0x8 mm::mtl::Singleton<event::BlurManager>
class BlurManager : public IManager, public mm::mtl::Singleton<BlurManager> {
public:
#ifdef XC2_SW2
    // Switch 2's constructor (0x71000F64B0, out of line; Manager's constructor calls it) zeroes 8 bytes at 0x10;
    // the D0 deletes 0x18 bytes
    BlurManager() : pad_10(0) {}
#endif
    virtual ~BlurManager() {}  // slot 0
    virtual void OnEventProc(event::MSG_TYPE);  // slot 2
#ifdef XC2_SW2
    unsigned long pad_10;
#endif
};
}  // namespace event

#endif
