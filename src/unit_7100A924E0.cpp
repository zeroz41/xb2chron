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

AKRESULT TUnk_1CBA30::fn_7100A92740(TUnk_A4BE10* in_pNode) {
    TUnk_A4BE10** ppNode = s_nodes.addLast();
    if (!ppNode) {
        return AK_InsufficientMemory;
    }
    *ppNode = in_pNode;
    return AK_Success;
}

void TUnk_1CBA30::fn_7100A92920(TUnk_A4BE10* in_pNode) {
    NodeArray::Iterator it = s_nodes.FindEx(in_pNode);
    if (it != s_nodes.End()) {
        *it = NULL;
        s_bNodesDirty = true;
    }
}

void TUnk_1CBA30::fn_7100A929A0() {
    if (s_bNodesDirty) {
        AkUInt32 uLength = s_nodes.m_length;
        TUnk_A4BE10** pItems = s_nodes.m_items;
        for (AkUInt32 i = 0; i < uLength; ++i) {
            if (pItems[i] == NULL) {
                --uLength;
                pItems[i] = pItems[uLength];
            }
        }
        if (!s_nodes.Resize(uLength)) {
            s_bNodesDirty = false;
            return;
        }
        s_bNodesDirty = false;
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
