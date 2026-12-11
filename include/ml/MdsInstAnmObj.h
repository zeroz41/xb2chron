#ifndef ML_MDSINSTANMOBJ_H
#define ML_MDSINSTANMOBJ_H

namespace ml {
// A position animation's header in the model resource (0x54 bytes: DrResMdoInstAnmObj's setup strides by it). 2.0.0
// names the type (DrResMdoPosInstAnm's constructor's first argument). Field names are not the original's; SW2's
// getAnmMatrix (0x710087A900) also reads the start translation, rotation and scale (floats from 0x0), flags at 0x30
// and the key table's offset and count at 0x34 and 0x38.
struct MdsInstAnmObj {
    unsigned char pad_0[0x3E];
    unsigned short frameMax;  // 0x3E: DrResMdoPosInstAnm's constructor copies it to its m_frameMax
    unsigned char pad_40[0x14];
};
}  // namespace ml

#endif
