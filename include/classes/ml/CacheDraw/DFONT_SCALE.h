#ifndef CLASSES_ML_CACHEDRAW_DFONT_SCALE_H
#define CLASSES_ML_CACHEDRAW_DFONT_SCALE_H

#include "classes/ml/CacheDraw.h"

namespace ml { class DebDraw; }

namespace ml {
// table 0x7100B77228
class CacheDraw::DFONT_SCALE : public CacheDraw::CMD {
public:
#ifdef XC2_SW2
    // Switch 2 numbers every command from DRLINE on one higher than Switch 1
    DFONT_SCALE(float x, float y) : CMD(0x41, 0, sizeof(DFONT_SCALE)), m_x(x), m_y(y) {}
#else
    DFONT_SCALE(float x, float y) : CMD(0x40, 0, sizeof(DFONT_SCALE)), m_x(x), m_y(y) {}
#endif
    virtual void flush(ml::DebDraw*);  // slot 0

    float m_x;  // 0x0C (the name is not the original's)
    float m_y;  // 0x10 (the name is not the original's)
};
}  // namespace ml

#endif
