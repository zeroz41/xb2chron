#ifndef CLASSES_ML_CACHEDRAW_DFONT_SHADOW_H
#define CLASSES_ML_CACHEDRAW_DFONT_SHADOW_H

#include "classes/ml/CacheDraw.h"

namespace ml { class DebDraw; }

namespace ml {
// table 0x7100B771F8
class CacheDraw::DFONT_SHADOW : public CacheDraw::CMD {
public:
#ifdef XC2_SW2
    // Switch 2 numbers every command from DRLINE on one higher than Switch 1
    DFONT_SHADOW(bool on) : CMD(0x3F, 0, sizeof(DFONT_SHADOW)), m_on(on) {}
#else
    DFONT_SHADOW(bool on) : CMD(0x3E, 0, sizeof(DFONT_SHADOW)), m_on(on) {}
#endif
    virtual void flush(ml::DebDraw*);  // slot 0

    unsigned char m_on;  // 0x0C read as a byte, tested != 0 (the name is not the original's)
};
}  // namespace ml

#endif
