#include "unit_71009CCCF0.h"

TUnk_E57CE8::TUnk_E57CE8() {}

TUnk_E57CE8::~TUnk_E57CE8() {}

AkUInt32 TUnk_9CD6A0::fn_71009CD910() {
    return ++m_iRef;
}

AkUInt32 TUnk_9CD6A0::fn_71009CD930() {
    AkInt32 iRef = --m_iRef;
    if (iRef == 0) {
        this->~TUnk_9CD6A0();
        fn_710096C3B0(0, this);
        return 0;
    }
    return iRef;
}

TUnk_9CD990::TUnk_9CD990(TUnk_E57C70* in_pCtx, TUnk_A4BE10* in_pNode)
    : m_iRef(1), m_pVoices(0), m_pCtx(in_pCtx), m_pNode(in_pNode) {
    m_event.m_byType = 0;
    m_event.m_byChan = 0xFF;
    m_bNoteOnPending = 0;
    m_eState = 0;
    m_bHeld = 0;
    if (m_pCtx) {
        m_pCtx->fn_71009CB350();
    }
    if (m_pNode) {
        m_pNode->addRef();
    }
}

TUnk_9CD990::~TUnk_9CD990() {
    if (m_pCtx) {
        m_pCtx->fn_71009CB370();
    }
    if (m_pNode) {
        m_pNode->release();
    }
    if (m_pVoices) {
        m_pVoices->fn_71009CD930();
    }
}

AkUInt32 TUnk_9CD990::fn_71009CDA90() {
    AkInt32 iRef = --m_iRef;
    if (iRef == 0) {
        this->~TUnk_9CD990();
        fn_710096C3B0(0, this);
        return 0;
    }
    return iRef;
}

bool TUnk_9CD990::fn_71009CE600() {
    if (m_event.m_byType == 0x90 && m_event.m_byVelocity != 0 && m_eState == 1) {
        m_bNoteOnPending = 0;
        m_eState = 2;
        m_event.m_byType = 0x80;
        return true;
    }
    return false;
}

void TUnk_9CD990::fn_71009CE900() {
    for (TUnk_9CD6A0Voice* pLink = m_pVoices->m_pVoices; pLink; pLink = pLink->m_pNext) {
        TUnk_E5BE80* pVoice = pLink->m_pVoice;
        pVoice->m_uPendingOffset = -1;
        TUnk_A42E70Arg arg;
        arg.m_uValue = 0;
        arg.m_eKind = 4;
        pVoice->fn_7100A42E70(&arg, true);
    }
}

TUnk_E57D08::~TUnk_E57D08() {}
