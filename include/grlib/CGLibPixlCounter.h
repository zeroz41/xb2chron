#ifndef GRLIB_CGLIBPIXLCOUNTER_H
#define GRLIB_CGLIBPIXLCOUNTER_H

#include "grlib/CGLibMemHandle.h"
#include "nvn/nvn.h"

namespace grlib {

// a samples-passed counter the GPU reports into a uniform block (0x18 bytes, Switch 2: 0x20; the field names are not
// the original's)
class CGLibPixlCounter {
public:
    CGLibPixlCounter();
    // inline: cloud::CloudObjReduction's destructor releases each counter again after its own releases
    ~CGLibPixlCounter() { release(); }
    void release();
#ifdef XC2_SW2
    // Switch 2 takes the counter type (its callers pass 1, samples passed), keeps it for endCounter and resets that
    // counter; the parameter type is inferred (it goes straight to nvnCommandBufferResetCounter)
    void beginCounter(NVNcounterType type);
#else
    void beginCounter();
#endif
    void endCounter();
    void setUniformBlock(unsigned int location);

    unsigned long m_gpuAddress;  // 0x00: the report's uniform block, 0 until endCounter allocates it
    CGLibMemType m_mem;          // 0x08
#ifdef XC2_SW2
    // 0x18: the type beginCounter reset; endCounter reports it, then sets it back to 1 (the constructor's)
    NVNcounterType m_counterType;
#endif
};

}  // namespace grlib

#endif
