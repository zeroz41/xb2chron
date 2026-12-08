#ifndef CLASSES_ML_CACHEDRAW_DFONT_SHADOW_H
#define CLASSES_ML_CACHEDRAW_DFONT_SHADOW_H

#include "classes/ml/CacheDraw.h"

namespace ml { class DebDraw; }

namespace ml {
// table 0x7100B771F8
class CacheDraw::DFONT_SHADOW : public CacheDraw::CMD {
public:
    // Switch 2 numbers every command from DRLINE on one higher than Switch 1
    DFONT_SHADOW(bool on) : CMD(0x3F, 0, sizeof(DFONT_SHADOW)), m_on(on) {}
    virtual void flush(ml::DebDraw*);  // slot 0

    bool m_on;  // 0x0C (SW2 passes the byte on as a bool; the name is not the original's)
};
}  // namespace ml

#endif
