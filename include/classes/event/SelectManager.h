#ifndef CLASSES_EVENT_SELECTMANAGER_H
#define CLASSES_EVENT_SELECTMANAGER_H

#include "mm/mtl/FixedVector.h"

namespace event { enum MSG_TYPE : int; class CharaObj; }

#include "classes/event/SelectWindow.h"
#include "classes/event/IManager.h"
#include "classes/mm/mtl/Singleton.h"

namespace event {
// what kind of selection evt_sel.play shows (its begin entry's parameter); 1.0.0's mangled names spell the type
// event::SELECT_TYPE, its values are not known
enum SELECT_TYPE {};
}  // namespace event

namespace event {
// table 0x7100B3D748; base at 0x0 event::IManager, base at 0x8 mm::mtl::Singleton<event::SelectManager>
class SelectManager : public IManager, public mm::mtl::Singleton<SelectManager> {
public:
    // out of line: Singleton<SelectManager>::getPtr registers it with __cxa_atexit (see DofManager.h)
#ifdef XC2_SW2
    // inline on Switch 2: its D0 and thunks follow the unit's last function (emitted with the vtable), D0 inlines
    // the empty body and getPtr's __cxa_atexit registration is gone (the D1 has no code references)
    virtual ~SelectManager() {}  // slot 0
#else
    virtual ~SelectManager();  // slot 0
#endif
    SelectManager();  // out of line (Singleton<SelectManager>::getPtr calls it)
    // evt_sel.play: returns false while the script has to wait
    bool play(SELECT_TYPE type, const char* text, mm::mtl::FixedVector<const char*, 16>& items, CharaObj* chara);
    virtual void OnEventProc(event::MSG_TYPE);  // slot 2
    int getResult() const;
    // 1.0.0's SelectManager::clear (0x71000F5EC0) and update (0x71000F5F48); 3.0.1 inlines them into OnEventProc
    void clear() {
        m_window.clear();
        pad_38 = 0;
        m_result = 0;
        pad_10 = 0;
        pad_14 = 0;
    }
    void update() {
        if (pad_10 & 1) {
            m_window.update();
        }
    }

private:
    // two 32-bit words, not one 64-bit field: the constructor's lone 8-byte zero store comes first, before the tables,
    // only when the compiler merges two words (a long gives the tables first)
    unsigned int pad_10;  // bit 0: a window is open (1.0.0 update and isActive test it)
    unsigned int pad_14;
    SelectWindow m_window;  // 0x18 (the name is not the original's)
    unsigned int pad_38;
    // what getResult returns; the name is not the original's
    int m_result;  // 0x3c
    unsigned char pad_40[0x8];
};
}  // namespace event

#endif
