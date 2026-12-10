#ifndef CLASSES_ML_DEVTOUCHNX_H
#define CLASSES_ML_DEVTOUCHNX_H

#include "classes/ml/DevTouch.h"
#include "ml/WorkUtil.h"
#include "mm/mtl/UniquePtr.h"

namespace ml {
// table 0x7100B768A8
class DevTouchNx : public ::ml::DevTouch {
public:
    // the SDK side: the touch screen's last states (0x290 bytes: update copies them in whole). The layout is
    // nn::hid::TouchScreenState<16>'s: update loops over the count at 0x8 and 0x28-byte touches from 0x10
    struct Impl {
        // reads the touch screen's states and reports the touches' downs, moves and ups to dev
        void update(DevTouchNx* dev);
        long m_samplingNumber;  // 0x0 (the name is not the original's)
        int m_count = 0;  // 0x8 the touches in the state; DevTouchNx's constructor clears it (the name is not the original's)
        int m_reserved;  // 0xC (the name is not the original's)
        unsigned char m_touches[16][0x28];  // 0x10 (the name is not the original's)
    };

    // inline: the original keeps its copies in the weak tail (updateDevice is the key function)
    // WorkUtil::createWork<DevTouchNx> builds it (Switch 2 keeps it out of line, th_dev_file_nx.cpp)
    DevTouchNx(const char* name, WorkObj* parent);
    virtual ~DevTouchNx() {}  // slot 0
    virtual void updateDevice();  // slot 20
    virtual bool createDevice();  // slot 21
    virtual void releaseDevice();  // slot 22

    mm::mtl::UniquePtr<Impl> m_impl;  // 0x7D0
};
}  // namespace ml

#endif
