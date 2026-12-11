#ifndef ML_MDSPOSKEEPDATA_H
#define ML_MDSPOSKEEPDATA_H

#include "mm/Mat44.h"

namespace ml {
// A position's keep data in the model resource (0x70 bytes: DrResMdoInstAnmObj's setup strides by it). 2.0.0 names
// the type (DrResMdoPos(const MdsPosKeepData*), DrResMdoPosInstAnm's constructor's third argument); the position
// animation keeps a copy that a DrResMdoPos points at. Field names are not the original's.
struct MdsPosKeepData {
    mm::Mat44 matrix;               // 0x0
    unsigned char pad_40[0xC];
    float radius;                   // 0x4C: times the matrix's z-axis length gives the copy's radius
    // 0x50: setup/update transform it by the matrix into the copy's center. Plain floats, not an mm::Vec3: the
    // constructor 0x710087A230 copies the whole keep data in 8-byte words, where an mm::Vec3 copies x, y, z apart
    float center[3];
    unsigned char pad_5C[0x14];
};
}  // namespace ml

#endif
