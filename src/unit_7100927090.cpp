// The SMAA library linked into Switch 2's grlib (.rodata "SDK NMW+Nintendo+SMAA_For_NDSR-2-1_0-Release").
#include "unit_7100927090.h"

namespace grlib {

unsigned int NdsrSmaaContext::fn_7100927090() {
    return sizeof(NdsrSmaaContext);
}

unsigned int NdsrSmaaContext::fn_71009270A0() {
    return alignof(NdsrSmaaContext);
}

int NdsrSmaaContext::fn_7100927890() {
    return m_passes.m_modeNum;
}

NdsrSmaaRatio NdsrSmaaContext::fn_71009278A0(int mode) {
    NdsrSmaaRatio ratio;
    // the first of the mode's three passes keeps its ratio
    ratio.m_num = m_passes.m_passes[mode * 3].m_params.m_ratioNum;
    ratio.m_den = m_passes.m_passes[mode * 3].m_params.m_ratioDen;
    return ratio;
}

int fn_7100927A68(const NVNtexture* texture, const NVNtextureView* view, NdsrSmaaDescriptorHandler* handler) {
    return handler->fn_71008ED990(texture, view);
}

void fn_7100927A84(const NVNtexture* texture, int id, NdsrSmaaDescriptorHandler* handler) {
    handler->fn_71008EDA10(texture, 0, id);
}

}  // namespace grlib
