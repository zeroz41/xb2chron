#ifndef CLASSES_EVENT_VOLUMESKIP_H
#define CLASSES_EVENT_VOLUMESKIP_H

#include "mm/mtl/FixedArray.h"

namespace event {
// table 0x7100B3D8F0; VolumeManager's member at 0xa0 (its constructor stores this table there)
class VolumeSkip {
public:
    // out of line on Switch 2 (_ZN5event10VolumeSkipC1Ev, 0x7100114690; VolumeManager's constructor tail-calls
    // it); 1.0.0's VolumeSkip() at 0x71000FD960 stores what clear stores
    VolumeSkip();
    virtual ~VolumeSkip() {}  // slot 0
    // 1.0.0's VolumeSkip::clear (0x71000FD998): zero, every volume 1.0, zero
    void clear() {
        pad_8 = 0;
        m_volumes.assign(1.0f);
        pad_44 = 0;
    }
    // out of line (0x710010F608, 0x71001105F0); SkipManager::setSkipVolume calls start when the scene's skip
    // begins and end when it stops
    void start();
    void end();
    unsigned int pad_8;
    // one volume per sound category (1.0.0's set takes a const mm::mtl::FixedArray<float, 14>*); the name is not the original's
    mm::mtl::FixedArray<float, 14> m_volumes;  // 0xc
    unsigned int pad_44;
    // Switch 2's start (0x71001146D0) reads 0x44 and 0x48 as one pair and its end (0x7100115070) reads 0x4c; the
    // D0 deletes 0x50 bytes. (Switch 1's start and end read 0x48 and 0x4c too, but its D0 takes no size.)
    unsigned int pad_48;
    unsigned int pad_4c;
};
}  // namespace event

#endif
