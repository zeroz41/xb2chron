#include "unit_7100ACD620.h"

#include "AK/Tools/NX/AkPlatformFuncs.h"
#include "unit_71009CF7B0.h"
#include "unit_7100A54B80.h"

void TUnk_E5FE50::fn_7100AAE5A0() {
    if (m_pOutput) {
        fn_710096C3B0(5, m_pOutput);
        m_pOutput = 0;
    }
}

AKRESULT TUnk_E5FE50::fn_7100ACD4B0(AkUInt32& io_uFrames) {
    if (!m_pEffect) {
        return AK_DataReady;
    }
    AKRESULT eResult = m_pEffect->TimeSkip(io_uFrames);
    if (eResult == AK_NotImplemented) {
        return TUnk_E5FD28::fn_7100ACD4B0(io_uFrames);
    }
    return eResult;
}

void TUnk_E5FE50::fn_7100AAE5B0(AkUInt32 in_eBehavior) {
    if (in_eBehavior == 0 && m_pEffect) {
        m_pEffect->Reset();
    }
}

AkReal32 TUnk_E5FE50::fn_7100AAE050() {
    if (m_pEffect) {
        return m_pEffect->GetDuration();
    }
    return 0.0f;
}

AKRESULT TUnk_E5FE50::fn_7100AADEC0() {
    if (m_pEffect) {
        return m_pEffect->StopLooping();
    }
    return AK_Fail;
}

void TUnk_E5FE50::fn_7100AAE550(TUnk_BufferPosInfo& out_info) {}

void* TUnk_E5FE50::fn_7100ACE610() {
    if (g_pPlayingIdRegistry && m_pCtx) {
        return g_pPlayingIdRegistry->fn_7100A57E20(m_pCtx->m_playingID);
    }
    return 0;
}

TUnk_A6C1C0* TUnk_E5FE50::fn_7100ACE670() {
    return fn_7100A6C150();
}

AKRESULT TUnk_E5FE50::fn_7100ACE5D0(AkUInt32& out_uValue, TUnk_ACE5D0Out& out_rRecord) {
    out_uValue = 0;
    out_rRecord = TUnk_ACE5D0Out();
    return AK_Fail;
}

AkUInt16 TUnk_E5FE50::fn_7100ACE970() {
    return m_pCtx->m_uLoopCount;
}

TUnk_E5BE80Event TUnk_E5FE50::fn_7100ACE980() {
    return m_pCtx->m_event;
}

AK::IAkGlobalPluginContext* TUnk_E5FE50::GlobalContext() const {
    return fn_71009D2040();
}

AkUInt32 TUnk_E5FE50::fn_7100ACE9B0() {
    return g_uNumSamplesPerFrame;
}

AkUInt32 TUnk_E5FE50::fn_7100ACE9C0() {
    return 4;
}

// The secondary-table entry fn_7100ACE3C0 is this function's this-adjusting thunk with the body inlined.
void TUnk_E5FE50::fn_7100ACE300(AkUInt32 in_uIndex, AkUInt8*& out_rpData, AkUInt32& out_rDataSize) {
    TUnk_E5EBB8Media* pMedia = m_media.Find(in_uIndex);
    if (pMedia != m_media.End()) {
        out_rDataSize = pMedia->m_media.m_uSize;
        out_rpData = pMedia->m_media.m_pData;
        if (fn_7100A0E820(out_rpData, out_rDataSize)) {
            return;
        }
    }
    out_rpData = 0;
    out_rDataSize = 0;
}

AKRESULT TUnk_E5FE50::fn_7100ACE530(void* in_pData, AkUInt32 in_uDataSize) {
    return AK_Fail;
}

bool TUnk_E5FE50::fn_7100ACE550() {
    return false;
}

AKRESULT TUnk_E5FE50::fn_7100ACE570(const char* in_pszMessage, AkUInt32 in_eLevel) {
    return AK_Fail;
}

AkReal32 TUnk_E5FE50::fn_7100ACE590() {
    return 1.0f;
}

AKRESULT TUnk_E5FE50::fn_7100ACE5B0(AkUInt32& out_uValue) {
    out_uValue = 0;
    return AK_Fail;
}

TUnk_E601B8* TUnk_E5FE50::fn_7100ACE9D0() {
    return this;
}

TUnk_E60148* TUnk_E5FE50::fn_7100ACE9E0() {
    return this;
}

AkUInt32 TUnk_E5FE50::fn_7100ACE9F0() {
    return m_pCtx->m_playingID;
}

AkInt32 TUnk_E5FE50::fn_7100ACEA00() {
    return (AkInt32)m_pCtx->m_fPriority;
}

AkInt32 TUnk_E5FE50::fn_7100ACEA10(AkReal32 in_fDistance) {
    return m_pCtx->fn_7100A45320(in_fDistance);
}

AkUInt32 TUnk_E5FE50::fn_7100ACE110() {
    return m_pCtx->fn_71009FAC30();
}

AkUInt64 TUnk_E5FE50::fn_7100ACEA20() {
    return m_pCtx->m_pGameObj->m_id;
}

AkUInt32 TUnk_E5FE50::fn_7100ACEA30() {
    return m_pCtx->m_pGameObj->fn_7100A65650();
}

AKRESULT TUnk_E5FE50::fn_7100ACEA40(AkUInt32 in_uIndex, TUnk_9FAEF0Out& out_rRecord) {
    return m_pCtx->fn_71009FAEF0(in_uIndex, out_rRecord);
}

AkUInt16 TUnk_E5FE50::fn_7100ACEA50() {
    return m_pCtx->m_pGameObj->m_pPositions->m_uNumPositions;
}

AkUInt32 TUnk_E5FE50::fn_7100ACEA70() {
    return m_pCtx->m_pGameObj->m_pPositions->m_eMultiPositionType;
}

AkReal32 TUnk_E5FE50::fn_7100ACEA90() {
    return m_pCtx->m_pGameObj->m_pPositions->m_fScaling;
}

AKRESULT TUnk_E5FE50::fn_7100ACEAB0(AkUInt32 in_uIndex, TUnk_9FAD10Out& out_rRecord) {
    return m_pCtx->fn_71009FAD10(in_uIndex, out_rRecord);
}

bool TUnk_E5FE50::fn_7100ACEAC0(AkUInt64* out_aListenerIDs, AkUInt32& io_uSize) {
    TUnk_A65590* pSet = m_pCtx->m_pGameObj->fn_7100A65590();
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

AKRESULT TUnk_E5FE50::fn_7100ACEB50(AkUInt64 in_listenerID, TUnk_9FAD60Out& out_rRecord) {
    return m_pCtx->fn_71009FAD60(in_listenerID, out_rRecord);
}

AKRESULT TUnk_E5FE50::fn_7100ACEB60(AkUInt64 in_listenerID, TUnk_9FAE20Out& out_rRecord) {
    return m_pCtx->fn_71009FAE20(in_listenerID, out_rRecord);
}
