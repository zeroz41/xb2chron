// Wwise (Audiokinetic) voice pipeline mixing nodes (no symbols, no RTTI): TUnk_E5F2D0 and TUnk_E5F358. The names
// are not the original's.
#include "unit_7100ABA820.h"
#include "unit_71009F7060.h"  // TUnk_E59980 (the bus of m_output)
#include "unit_7100A987D0.h"
#include "AK/Tools/Common/AkMath.h"  // FastdBToLin

TUnk_E5F2D0::~TUnk_E5F2D0() {}

void TUnk_E5F2D0::fn_7100ABAEF0(AkUInt32& out_uOutputID, AkUInt32& out_uDevicePlugin) {
    out_uOutputID = out_uDevicePlugin = ~0u;
    TUnk_A3FA40* pOutput = m_output.fn_7100A3FA40();
    if (pOutput) {
        pOutput->fn_7100A3CA30(out_uOutputID, out_uDevicePlugin);
    }
}

AKRESULT TUnk_E5F358::fn_7100ABD050(AkUInt32& out_uOutputID, AkUInt32& out_uDevicePlugin) {
    fn_7100ABAEF0(out_uOutputID, out_uDevicePlugin);
    return AK_Success;
}

void TUnk_E5F358::fn_7100ABD100(AkUInt32 in_uIndex, AkUInt8*& out_rpData, AkUInt32& out_rDataSize) {
    TUnk_E5EBB8Media* pEntry = m_media.Find(in_uIndex);
    if (pEntry != m_media.End()) {
        out_rDataSize = pEntry->m_media.m_uSize;
        out_rpData = pEntry->m_media.m_pData;
        return;
    }
    out_rpData = 0;
    out_rDataSize = 0;
}

void TUnk_E5F358::fn_7100ABD1F0(void*& out_rpData, AkUInt32& out_rDataSize) {
    out_rpData = 0;
    out_rDataSize = 0;
}

AKRESULT TUnk_E5F358::fn_7100ABDF90(void* in_pData, AkUInt32 in_uDataSize) {
    return AK_Fail;
}

bool TUnk_E5F358::fn_7100ABDFB0() {
    return false;
}

AKRESULT TUnk_E5F358::fn_7100ABDFD0(const char* in_pszError, AkUInt32 in_eErrorLevel) {
    return AK_Fail;
}

AkReal32 TUnk_E5F358::fn_7100ABDFF0() {
    return AK::FastdBToLin(m_fVolumeDB);
}

TUnk_A6C1C0* TUnk_E5F358::fn_7100ABE340() {
    return fn_7100A6C150();
}

AkUInt32 TUnk_E5F358::fn_7100AC3D10() {
    TUnk_E59980* pDevice = m_output.m_pDevice;
    return pDevice ? pDevice->m_key : 0;
}

void TUnk_E5F358::fn_7100AC3D40(AkUInt32 in_uValue) {
    m_uMixerSetting = in_uValue;
}

AkUInt16 TUnk_E5F358::fn_7100ABE360() {
    return 0;
}

AkUInt64 TUnk_E5F358::fn_7100ACEA20() {
    return m_output.fn_7100A2A940();
}

AK::IAkGlobalPluginContext* TUnk_E5F358::GlobalContext() const {
    return fn_71009D2040();
}

AkUInt32 TUnk_E5F358::fn_7100AC3D00() {
    return g_uNumSamplesPerFrame;
}

TUnk_E60148* TUnk_E5F358::fn_7100AC3D30() {
    return this;
}

TUnk_E601B8* TUnk_E5F870::fn_7100ABA7F0() {
    return this;
}

// The voice context of these nodes is the third base of a voice (TUnk_E5BE80).
AkUInt32 TUnk_E5F870::fn_7100ACE9F0() {
    TUnk_E5BE80* pVoice = static_cast<TUnk_E5BE80*>(m_pCtx);
    return pVoice->m_playingID;
}

AkInt32 TUnk_E5F870::fn_7100ACEA00() {
    TUnk_E5BE80* pVoice = static_cast<TUnk_E5BE80*>(m_pCtx);
    return (AkInt32)pVoice->m_fPriority;
}

AkInt32 TUnk_E5F870::fn_7100ACEA10(AkReal32 in_fDistance) {
    TUnk_E5BE80* pVoice = static_cast<TUnk_E5BE80*>(m_pCtx);
    return pVoice->fn_7100A45320(in_fDistance);
}

void TUnk_E5F870::fn_7100AC9320(AkUInt32 in_uID, AkUInt16 in_uValue) {
    OutputEntry* pEntry = m_outputs.Exists((AkUInt8)in_uID);
    if (pEntry && pEntry->m_pOutput) {
        pEntry->m_pOutput->m_uValue = in_uValue;
    }
}

TUnk_E5F870::~TUnk_E5F870() {
    m_outputs.Term();
}

void TUnk_E5F870::fn_7100AC86C0() {
    // Through a node pointer: the original calls slot 3 virtually (a call on the member itself is devirtualized).
    TUnk_ACADC0* pNode = &m_passThrough;
    pNode->fn_7100AAE5A0();
}

void TUnk_E5F870::fn_7100AC86D0() {
    fn_7100AB8000();
}

void TUnk_E5F870::fn_7100ACA320(TUnk_E5F870State* in_pState) {
    m_pCtx->m_fStoppedValue = 101.0f;
}
