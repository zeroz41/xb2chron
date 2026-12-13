#include "unit_7100A02D00.h"

#include <string.h>

#include "AK/Tools/NX/AkPlatformFuncs.h"
#include "unit_710096A780.h"
#include "unit_71009CF7B0.h"
#include "unit_7100A987D0.h"
#include "unit_7100979E10.h"  // TUnk_E5A360
#include "unit_7100A06DD0.h"  // TUnk_A06E20

TUnk_E5A360::~TUnk_E5A360() {
    m_pInstigator->Release();
    if (m_pContinuationList) {
        m_pContinuationList->fn_7100A06E20();
        m_pContinuationList = 0;
    }
}

void TUnk_E5A360::fn_7100A433C0(AkUInt32 in_eReason, bool in_bFlag) {
    if (m_bWasStopped) {
        return;
    }
    m_uItemValue = 0;
    m_bListReleased = true;
    TUnk_A06E20* pList = m_pContinuationList;
    m_pContinuationList = 0;
    if (pList) {
        pList->fn_7100A06E20();
    }
    TUnk_E5BE80::fn_7100A433C0(in_eReason, in_bFlag);
}

AkUInt32 TUnk_E5BE80::fn_7100A099C0() {
    AkUInt32 uOffset = m_uPendingOffset;
    m_uPendingOffset = (AkUInt32)-1;
    return uOffset;
}

void TUnk_E5A360::fn_7100A436B0(AkInt32 in_iTimeMs, bool in_bFlag) {
    if (fn_7100A0A360()) {
        TUnk_E5BE80::fn_7100A436B0(in_iTimeMs, in_bFlag);
    }
}

void TUnk_E5A360::fn_7100A43720(AkReal32 in_fRatio, bool in_bFlag) {
    if (fn_7100A0A360()) {
        TUnk_E5BE80::fn_7100A43720(in_fRatio, in_bFlag);
    }
}

void TUnk_E5A360::fn_7100A44230(bool in_bFlag) {
    m_bSlot16Flag = in_bFlag;
}

bool TUnk_E5A360::fn_710097BC00() {
    return true;
}

TUnk_A0B2C0::~TUnk_A0B2C0() {
    if (m_pBlock) {
        AkDelete(2, m_pBlock);
        m_pBlock = 0;
    }
}

// The original calls this getter from TUnk_E5A830::fn_7100A103C0 (another SDK source file there): kept out of line.
__attribute__((noinline)) TUnk_A0B8D0Entry* TUnk_A0B8D0::fn_7100A0B8D0(AkUInt32 in_uIndex) {
    return in_uIndex < m_entries.m_length ? m_entries.m_items + in_uIndex : 0;
}
