#ifndef CLASSES_EVENT_FADEMANAGER_H
#define CLASSES_EVENT_FADEMANAGER_H

#include "classes/event/FadeCtrl.h"
#include "classes/event/FadePlanner.h"
#include "classes/event/IManager.h"
#include "classes/mm/mtl/Singleton.h"

namespace event { enum MSG_TYPE : int; }
namespace mm { class Col4; }

namespace event {
// table 0x7100B3CF60; base at 0x0 event::IManager, base at 0x8 mm::mtl::Singleton<event::FadeManager>
class FadeManager : public IManager, public mm::mtl::Singleton<FadeManager> {
public:
    // out of line: Singleton<FadeManager>::getPtr registers it with __cxa_atexit (see DofManager.h)
#ifdef XC2_SW2
    // inline on Switch 2: its D0 and thunks follow the unit's last function (emitted with the vtable), D0 inlines
    // the empty body and getPtr's __cxa_atexit registration is gone (the D1 has no code references)
    virtual ~FadeManager() {}  // slot 0
#else
    virtual ~FadeManager();  // slot 0
#endif
    FadeManager();  // out of line at 0x71000F54E4; Singleton<FadeManager>::getPtr inlines it in its own unit
    // the symbol _ZNK5event11FadeManager8isFadingEv (SeqManager::end_fadewait::update waits while it is true)
    bool isFading() const;
    // color null: the fade keeps its color
    // out: FadeCtrl::fadeout on prio's layer, else FadeCtrl::fadein on every layer; nothing while fades are
    // disabled (pad_10 bit 0), frame 0 while event::SkipManager skips
    void play(bool out, unsigned int frame, FadeCtrl::PRIO prio, const mm::Col4* color);
    void update();  // FadePlanner::update by FrameManager's step, then FadeCtrl::update
    // 1.0.0's name (out of line there at 0x71000E0648); inline in 3.0.1
    void request(FadePlanner::TYPE type) {
        if (!(pad_10 & 1)) pad_18.request(type);
    }
    virtual void OnEventProc(event::MSG_TYPE);  // slot 2

    unsigned int pad_10;  // 0x10 (the constructor zeroes it): bit 0 disables fades (setDisableFade)
    unsigned int pad_14;  // 0x14 (the constructor zeroes it)
    FadePlanner pad_18;  // 0x18 (update calls its update)
};
}  // namespace event

#endif
