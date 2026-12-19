// Wwise (Audiokinetic) code of unit_7100AB7B20 with no symbols, no RTTI. The names are not the original's.

// unit_7100ACD620.h first: it defines TUnk_E60148 before its include chain reaches unit_7100ABA820.h, whose classes
// derive from TUnk_E5F250 (unit_7100AB7B20.h included first would meet that chain before TUnk_E5F250 is defined).
#include "unit_7100ACD620.h"
#include "unit_7100AB7B20.h"

#include "AK/Tools/Common/AkMath.h"
#include "unit_71009F6DB0.h"  // TUnk_9FA300
#include "unit_7100A66EA0.h"  // TUnk_A70410
#include "unit_7100A64F90.h"  // TUnk_E5D3F0 (TUnk_A70410::m_pPositions)
#include "unit_7100A276B0.h"  // TUnk_A29DC0 (the inputs)
#include "unit_7100AA8E90.h"  // TUnk_E5F1C0 (the ADPCM codec)

AkUInt64 TUnk_E5F250::fn_7100ACEA20() {
    return m_pCtx->m_rtpcKey.GameObj()->m_id;
}

AkUInt32 TUnk_E5F250::fn_7100ACEA30() {
    return m_pCtx->m_rtpcKey.GameObj()->fn_7100A65650();
}

AKRESULT TUnk_E5F250::fn_7100ACEA40(AkUInt32 in_uIndex, TUnk_9FAEF0Out& out_rRecord) {
    return m_pCtx->fn_71009FAEF0(in_uIndex, out_rRecord);
}

AkUInt16 TUnk_E5F250::fn_7100ACEA50() {
    return m_pCtx->m_rtpcKey.GameObj()->m_pPositions->m_set.m_uNumPositions;
}

AKRESULT TUnk_E5F250::fn_7100ACEAB0(AkUInt32 in_uIndex, TUnk_9FAD10Out& out_rRecord) {
    return m_pCtx->fn_71009FAD10(in_uIndex, out_rRecord);
}

AkUInt32 TUnk_E5F250::fn_7100ACEA70() {
    return m_pCtx->m_rtpcKey.GameObj()->m_pPositions->m_set.m_eMultiPositionType;
}

AkReal32 TUnk_E5F250::fn_7100ACEA90() {
    return m_pCtx->m_rtpcKey.GameObj()->m_pPositions->m_fScaling;
}

bool TUnk_E5F250::fn_7100ACEAC0(AkUInt64* out_aListenerIDs, AkUInt32& io_uSize) {
    TUnk_A65590* pSet = m_pCtx->m_rtpcKey.GameObj()->fn_7100A65590();
    AkUInt32 uNumListeners = pSet->m_listeners.m_length;
    if (!out_aListenerIDs) {
        io_uSize = uNumListeners;
        return true;
    }
    io_uSize = AkMin(uNumListeners, io_uSize);
    for (AkUInt32 i = 0; i < io_uSize; ++i) {
        out_aListenerIDs[i] = pSet->m_listeners.m_items[i];
    }
    return io_uSize == pSet->m_listeners.m_length;
}

AKRESULT TUnk_E5F250::fn_7100ACEB50(AkUInt64 in_listenerID, TUnk_9FAD60Out& out_rRecord) {
    return m_pCtx->fn_71009FAD60(in_listenerID, out_rRecord);
}

AKRESULT TUnk_E5F250::fn_7100ACEB60(AkUInt64 in_listenerID, TUnk_9FAE20Out& out_rRecord) {
    return m_pCtx->fn_71009FAE20(in_listenerID, out_rRecord);
}

TUnk_E601B8* TUnk_E5F250::fn_7100ABA7F0() {
    return 0;
}

AkReal32 TUnk_E5F250::fn_7100ABA800() {
    return 0.0f;
}

SourceCodec* fn_7100AB7B20() {
    return AkNew(5, TUnk_E5F1C0());
}

bool fn_7100AB7B60(const TUnk_WaveFormatEx* in_pFormat) {
    if (in_pFormat->wFormatTag != 2)
        return false;
    // both read before the tests (the original loads them together)
    AkUInt16 uChannels = in_pFormat->nChannels;
    AkUInt16 uBitsPerSample = in_pFormat->wBitsPerSample;
    if (uChannels == 0 || uBitsPerSample != 4)
        return false;
    return (AkUInt16)(uChannels * 36) == in_pFormat->nBlockAlign;
}

TUnk_A29DC0* TUnk_E5F250::fn_7100AB81A0() {
    for (TUnk_A29DC0* pInput = m_pInputs; pInput; pInput = pInput->m_pNext) {
        if (pInput->m_uState == 0)
            return pInput;
    }
    return 0;
}

void TUnk_E5F250::fn_7100ABA600(bool in_bFlag) {
    for (TUnk_A29DC0* pInput = m_pInputs; pInput; pInput = pInput->m_pNext)
        pInput->m_bFlagB = in_bFlag;
}
