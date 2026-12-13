#include "unit_7100A924E0.h"

void fn_7100A924E0() {}

void fn_7100A924F0() {}

void fn_7100A92500() {}

void fn_7100A92510() {}

void fn_7100A92520() {}

TUnk_1CBA30::VoiceList TUnk_1CBA30::s_voices;
TUnk_1CBA30::NodeArray TUnk_1CBA30::s_nodes;
bool TUnk_1CBA30::s_bNodesDirty;
AkUInt32 TUnk_1CBA30::s_uVirtualCount;
AkUInt32 TUnk_1CBA30::s_uCountB;
AkNodeGrowArray<TUnk_1CBAC8*> TUnk_1CBA30::s_limiters;

void TUnk_1CBA30::fn_7100A92920(TUnk_A4BE10* in_pNode) {
    NodeArray::Iterator it = s_nodes.FindEx(in_pNode);
    if (it != s_nodes.End()) {
        *it = NULL;
        s_bNodesDirty = true;
    }
}

AKRESULT TUnk_1CBA30::fn_7100A93B60(AkUInt32* out_eReason, AkReal32 in_fPriority) {
    *out_eReason = 29;
    return fn_7100A94560(in_fPriority);
}

void TUnk_1CBA30::fn_7100A93B70(TUnk_E5BE80* in_pVoice) {
    in_pVoice->m_pNextVoice = NULL;
    if (s_voices.m_pFirst == NULL) {
        s_voices.m_pFirst = in_pVoice;
    } else {
        s_voices.m_pLast->m_pNextVoice = in_pVoice;
    }
    s_voices.m_pLast = in_pVoice;
    ++s_voices.m_uCount;
}

void TUnk_1CBA30::fn_7100A93FE0() {
    --s_uVirtualCount;
}

void TUnk_1CBA30::fn_7100A94000() {
    ++s_uCountB;
}

void TUnk_1CBA30::fn_7100A94020() {
    --s_uCountB;
}

void TUnk_1CBA30::fn_7100A94AE0(TUnk_1CBAC8* in_pLimiter) {
    AkNodeGrowArray<TUnk_1CBAC8*>::Iterator it = s_limiters.FindEx(in_pLimiter);
    if (it != s_limiters.End()) {
        s_limiters.Erase(it);
    }
}
