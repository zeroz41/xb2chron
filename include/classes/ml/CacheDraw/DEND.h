#ifndef CLASSES_ML_CACHEDRAW_DEND_H
#define CLASSES_ML_CACHEDRAW_DEND_H

#include "classes/ml/CacheDraw.h"

namespace ml { class DebDraw; }

namespace ml {
// table 0x7100B77120
class CacheDraw::DEND : public CacheDraw::CMD {
public:
#ifdef XC2_SW2
    // Switch 2 numbers every command from DRLINE on one higher than Switch 1
    DEND() : CMD(0x34, 0, sizeof(DEND)) {}
#else
    DEND() : CMD(0x33, 0, sizeof(DEND)) {}
#endif
    virtual void flush(ml::DebDraw*);  // slot 0
};
}  // namespace ml

#endif
