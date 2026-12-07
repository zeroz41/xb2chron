#ifndef CLASSES_ML_CACHEDRAW_DEND_H
#define CLASSES_ML_CACHEDRAW_DEND_H

#include "classes/ml/CacheDraw.h"

namespace ml { class DebDraw; }

namespace ml {
// table 0x7100B77120
class CacheDraw::DEND : public CacheDraw::CMD {
public:
    // Switch 2 numbers every command from DRLINE on one higher than Switch 1
    DEND() : CMD(0x34, 0, sizeof(DEND)) {}
    virtual void flush(ml::DebDraw*);  // slot 0
};
}  // namespace ml

#endif
