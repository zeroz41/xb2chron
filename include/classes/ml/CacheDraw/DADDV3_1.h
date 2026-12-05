#ifndef CLASSES_ML_CACHEDRAW_DADDV3_1_H
#define CLASSES_ML_CACHEDRAW_DADDV3_1_H

#include "classes/ml/CacheDraw.h"
#include "mm/Vec3.h"
#include "mm/Vec3NA.h"

namespace ml { class DebDraw; }

namespace ml {
// table 0x7100B77168
class CacheDraw::DADDV3_1 : public CacheDraw::CMD {
public:
#ifdef XC2_SW2
    // Switch 2 numbers every command from DRLINE on one higher than Switch 1
    DADDV3_1(const mm::Vec3& v0) : CMD(0x35, 0, sizeof(DADDV3_1)), m_v0(na(v0)) {}
#else
    DADDV3_1(const mm::Vec3& v0) : CMD(0x34, 0, sizeof(DADDV3_1)), m_v0(na(v0)) {}
#endif
    virtual void flush(ml::DebDraw*);  // slot 0

    // the command keeps three floats unaligned (12-byte stride in its flush) and hands DebDraw::add a mm::Vec3 view of them
    static const mm::Vec3& vec(const mm::Vec3NA& v) { return reinterpret_cast<const mm::Vec3&>(v); }

    mm::Vec3NA m_v0;  // 0x0C (the name is not the original's)
};
}  // namespace ml

#endif
