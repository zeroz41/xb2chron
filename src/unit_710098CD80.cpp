#include "unit_7100979E10.h"

AKRESULT TUnk_CtxRuleList::fn_710098CE20(AkInt32 in_iTime, AkInt32 in_iFrames, TUnk_CtxRuleBase*& out_pRule) {
    if (m_pFirst && m_pFirst->m_iPosition <= in_iTime + in_iFrames) {
        out_pRule = m_pFirst;
        if (m_pFirst) {
            RemoveFirst();
        }
        return AK_DataReady;
    }
    out_pRule = 0;
    return AK_NoMoreData;
}

void TUnk_CtxRuleList::fn_710098CE80() {
    while (TUnk_CtxRuleBase* pRule = m_pFirst) {
        RemoveFirst();
        AkDelete(0, pRule);
    }
}
