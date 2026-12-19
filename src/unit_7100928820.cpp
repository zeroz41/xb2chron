// The SMAA library's passes (see TUnk_9270C0Passes in CGLibSystemContext.h; .rodata of the library names it "SDK
// NMW+Nintendo+SMAA_For_NDSR-2-1_0-Release").
#include "unit_7100927090.h"

namespace grlib {

// fn_7100928820 (the passes' init) and fn_710092897C (a pass's init) are not written yet: near misses in
// wip/unit_7100928820_full.cpp.

void TUnk_9270C0Passes::fn_7100928920() {
    for (unsigned long i = 0; i < m_modeNum * 3; i++) {
        m_passes[i].fn_7100928A60();
    }
    m_modeNum = 0;
}

}  // namespace grlib
