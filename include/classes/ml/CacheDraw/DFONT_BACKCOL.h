#ifndef CLASSES_ML_CACHEDRAW_DFONT_BACKCOL_H
#define CLASSES_ML_CACHEDRAW_DFONT_BACKCOL_H

#include "classes/ml/CacheDraw.h"
#include "mm/Col4.h"

namespace ml { class DebDraw; }

namespace ml {
// table _ZTVN2ml9CacheDraw13DFONT_BACKCOLE (Switch 2 only: CacheDraw::fontBack records it; it hands its colour to
// FontLayer::fontBack)
class CacheDraw::DFONT_BACKCOL : public CacheDraw::CMD {
public:
    DFONT_BACKCOL(const mm::Col4& col) : CMD(0x3E, 0, sizeof(DFONT_BACKCOL)), m_col(col) {}
    virtual void flush(ml::DebDraw*);  // slot 0

    mm::Col4 m_col;  // 0x0C (the name is not the original's)
};
}  // namespace ml

#endif
