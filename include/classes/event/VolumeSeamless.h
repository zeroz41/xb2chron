#ifndef CLASSES_EVENT_VOLUMESEAMLESS_H
#define CLASSES_EVENT_VOLUMESEAMLESS_H

#include "mm/mtl/FixedArray.h"

namespace event {
// table 0x7100B3D910; VolumeManager's member at 0x50 (its constructor stores this table there)
class VolumeSeamless {
public:
    // out of line on Switch 2 (_ZN5event14VolumeSeamlessC1Ev, 0x7100115A40; VolumeManager's constructor calls it);
    // 1.0.0's VolumeSeamless() at 0x71000FFA88
    VolumeSeamless();
    virtual ~VolumeSeamless() {}  // slot 0
    void start(float);  // out of line (0x7100111A18); SeqManager::start_fadeout passes SeqManager's pad_2794
    void update();  // 1.0.0's VolumeSeamless::update (0x71000FFAEC); inlined into VolumeManager's
    // bits 1 and 2: update counts m_timer down; bit 2 is cleared once it runs out (the name is not the original's)
    unsigned int m_flags;  // 0x8
    // 0xc, 0x10 and 0x48: written only (the constructor, VolumeManager's init and clear) in the source so far; the
    // names are not the original's
    unsigned int m_reserved0;  // 0xc
    unsigned int m_reserved1;  // 0x10
    // the ctor stores 1.0 to each (as VolumeSkip's m_volumes); the name is not the original's
    mm::mtl::FixedArray<float, 13> m_volumes;  // 0x14
    unsigned int m_reserved2;  // 0x48
    float m_timer;  // 0x4c frames left, update subtracts 1 each frame (the name is not the original's)
};
}  // namespace event

#endif
