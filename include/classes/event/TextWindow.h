#ifndef CLASSES_EVENT_TEXTWINDOW_H
#define CLASSES_EVENT_TEXTWINDOW_H

#include "mm/mtl/FixStr.h"
#include "gf/SoundHandle.h"

namespace gf { class GF_OBJ_HANDLE; class GfMenuCallContext; }

namespace event {
// table 0x7100B3D610
class TextWindow {
public:
    // built in place by TextManager's constructor (inlined into every Singleton<TextManager>::getPtr); size 0x298
    // Switch 2's is out of line (0x710010CBA0) and 0x240 bytes: it ends with a sound handle (the constructor calls
    // SoundHandle's at 0x230) and the timers after it are TextManager's
    TextWindow() : m_flags(0), pad_218(-1), m_context(0) {}
    virtual ~TextWindow() {}  // slot 0
    void update();
    void erase();
    void render();
    void write(const char*, const char*, unsigned char*, unsigned int, gf::GF_OBJ_HANDLE*);
    // bit 0: a window is shown (render draws only then); bits 0-1 cleared together; the name is not the original's
    unsigned int m_flags;
    // the names are not the original's: render draws "[name]" and the text under "TEXTWIN"
    mm::mtl::FixStr<256> m_name;
    mm::mtl::FixStr<256> m_text;
    unsigned int pad_214;
    long pad_218;  // -1 after construction
    // the balloon's call context: erase closes it and releases the reference (the name is not the original's)
    gf::GfMenuCallContext* m_context;
    // update counts it down from 4 once the balloon reports result 1, then erases (the name is not the original's)
    int m_closeWait;
    unsigned char pad_22c[0x4];
    gf::SoundHandle pad_230;
};
}  // namespace event

#endif
