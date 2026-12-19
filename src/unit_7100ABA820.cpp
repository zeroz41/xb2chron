// Wwise (Audiokinetic) voice pipeline mixing nodes (no symbols, no RTTI): TUnk_E5F2D0 and TUnk_E5F358. The names
// are not the original's.
#include "unit_7100ABA820.h"
#include "unit_71009F7060.h"  // TUnk_E59980 (the bus of m_output)
#include "unit_7100A987D0.h"
#include "unit_7100A276B0.h"  // TUnk_A29DC0 (the feeds fn_7100AC0040 walks)
#include "AK/Tools/Common/AkMath.h"  // FastdBToLin
#include "AkAudiolib/Common/AkVBAP.h"
#include "unit_7100A03900.h"  // GetNumNonZeroBits
#include <math.h>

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

// The plug-in data block of the effect in_uID for this node's bus and game object (lead: the SDK's
// GetPluginCustomGameData).
void TUnk_E5F358::fn_7100ABD220(AkUInt32 in_uID, void*& out_rpData, AkUInt32& out_rDataSize) {
    AkUInt64 gameObjID = m_output.m_pDevice ? m_output.fn_7100A2A940() : (AkUInt64)-1;
    TUnk_E5F358Key key = {(AkUInt8)in_uID, false};
    TUnk_E5F358Item* pEntry = m_entries.Exists(key);
    AkUInt32 fxID = (pEntry && pEntry->m_pEffect) ? pEntry->m_pEffect->m_fxID : 0;
    AkUInt32 busID = m_output.m_pDevice ? m_output.m_pDevice->m_key : 0;
    fn_7100A071C0(busID, gameObjID, fxID, out_rpData, out_rDataSize);
}

// Hands out the objects of the effect in_uID when it processes objects: their count when io_objects asks for none,
// else up to io_objects.uNumObjects buffers and records (lead: the SDK's GetOutputObjects).
void TUnk_E5F358::fn_7100ABDE80(AkUInt32 in_uID, TUnk_ABDE80Objects& io_objects) {
    TUnk_E5F358Key key = {(AkUInt8)in_uID, false};
    TUnk_E5F358Item* pEntry = m_entries.Exists(key);
    if (pEntry && pEntry->m_pEffect->m_bCanProcessObjects) {
        TUnk_ABBAA0* pEffect = pEntry->m_pEffect;
        AkUInt32 uMaxObjects = io_objects.uNumObjects;
        AkUInt32 uNumObjects = pEffect->m_items.m_uLength;
        if (uMaxObjects == 0) {
            io_objects.uNumObjects = uNumObjects;
            return;
        }
        if (uMaxObjects > uNumObjects) {
            io_objects.uNumObjects = uNumObjects;
        }
        for (AkUInt32 i = 0; i < io_objects.uNumObjects; ++i) {
            io_objects.ppObjectBuffers[i] = &pEffect->m_items.m_pItems[i].m_buffer;
            io_objects.ppObjects[i] = pEffect->m_items.m_pItems[i].m_pRecord;
        }
        return;
    }
    io_objects.uNumObjects = 0;
}

// Empty (an input starting and ending to feed the node; roles inferred).
void TUnk_E5F358::fn_7100AC0010(TUnk_A29DC0* in_pInput) {}

void TUnk_E5F358::fn_7100AC0020(TUnk_A29DC0* in_pInput) {}

// The feeds still active (not both flags A and B, not flag C) on the stack, then the node's job over them.
AkJobResult TUnk_E5F2D0::fn_7100AC0040() {
    AkUInt32 uMaxFeeds = m_cInputs;
    TUnk_A29DC0* ppFeeds[uMaxFeeds];  // on the stack (the SDK's AkAlloca role)
    AkUInt32 uNumEntries = 0;
    AkUInt32 uNumFeeds = 0;
    for (TUnk_A29DC0* pFeed = m_pFirstFeed; pFeed; pFeed = pFeed->m_pNextFeed) {
        if (!(pFeed->m_bFlagA && pFeed->m_bFlagB) && !pFeed->m_bFlagC) {
            uNumEntries += pFeed->m_entries.Length();
            ppFeeds[uNumFeeds++] = pFeed;
        }
    }
    return fn_7100AC00E0(uNumEntries, uNumFeeds, ppFeeds, true);
}

void TUnk_E5F358::fn_7100ABCD40(AkUInt32 in_uStart, AkUInt32 in_uPrev) {
    m_entries.m_pItems[in_uPrev].m_uIndex = in_uPrev;
    if (in_uStart == 0 || in_uStart >= m_entries.m_uLength) {
        return;
    }
    bool bObjectConfig;
    TUnk_ABBAA0ItemList* pItems;
    if (in_uPrev != 0) {
        TUnk_ABBAA0* pEffect = m_entries.m_pItems[in_uPrev].m_pEffect;
        bObjectConfig = pEffect->m_bObjectConfig;
        pItems = &pEffect->m_items;
    } else {
        bObjectConfig = m_channelConfig.eConfigType == 3;  // an objects configuration
        pItems = &m_items;
    }
    for (AkUInt32 i = in_uStart; i < m_entries.m_uLength; ++i) {
        m_entries.m_pItems[i].m_uIndex = i;
        m_entries.m_pItems[i].m_pEffect->fn_7100ABB9C0();
        m_entries.m_pItems[i].m_pEffect->m_bSetupFailed = false;
    }
    for (TUnk_ABBAA0Item* it = pItems->m_pItems; it != pItems->m_pItems + pItems->m_uLength; ++it) {
        fn_7100ABCE80(in_uPrev, in_uStart, bObjectConfig, it);
    }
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

AKRESULT TUnk_E5F358::fn_7100ABE380(AkReal32* io_pfSpeakerAngles, AkUInt32& io_uNumAngles,
                                    AkReal32& out_fHeightAngle) {
    TUnk_A3FA40* pDevice = m_output.fn_7100A3FA40();
    if (pDevice) {
        return pDevice->fn_7100A3CA00(io_pfSpeakerAngles, io_uNumAngles, out_fHeightAngle);
    }
    return AK_Fail;
}

AKRESULT TUnk_E5F358::fn_7100ABE280(AkUInt32& out_uValue, TUnk_ACE5D0Out& out_rRecord) {
    TUnk_A3FA40* pDevice = m_output.fn_7100A3FA40();
    if (pDevice) {
        out_uValue = pDevice->m_uValue;
        out_rRecord = pDevice->GetRecord();
        return AK_Success;
    }
    return AK_Fail;
}

AKRESULT TUnk_E5F358::fn_7100ABE7A0(AkReal32 in_fAngle, AkChannelConfig in_outputConfig, AkReal32 in_fCenterPerc,
                                    AkReal32* out_pVolumes) {
    TUnk_A3FA40* pDevice = m_output.fn_7100A3FA40();
    if (pDevice) {
        return pDevice->m_panner.fn_7100A81720(in_fAngle, in_outputConfig, in_fCenterPerc, out_pVolumes);
    }
    return AK_Fail;
}

AKRESULT TUnk_E5F358::fn_7100ABE880(AK::IAkPluginMemAlloc* in_pAllocator, const void* in_pPoints,
                                    AkUInt32 in_uNumPoints, TUnk_A95170*& out_pPannerData) {
    // AK_PLUGIN_NEW: the original passes this file name and line (the string is in this unit's .rodata).
    TUnk_A95170* pPannerData = new (in_pAllocator, "../Common\\AkVBAP.h", 193) TUnk_A95170;
    if (pPannerData && pPannerData->fn_7100A959C0(in_pAllocator, in_pPoints, in_uNumPoints, true) != AK_Success) {
        AkPluginDelete(in_pAllocator, pPannerData);
        pPannerData = 0;
    }
    out_pPannerData = pPannerData;
    return pPannerData ? AK_Success : AK_Fail;
}

AKRESULT TUnk_E5F358::fn_7100ABEA00(TUnk_A95170* in_pPannerData, AkReal32 in_fAzimuth, AkReal32 in_fElevation,
                                    AkUInt32 in_uNumChannels, AkReal32* out_pVolumes) {
    in_pPannerData->fn_7100A96280(in_uNumChannels, out_pVolumes, in_fAzimuth, in_fElevation);
    return AK_Success;
}

AKRESULT TUnk_E5F358::fn_7100ABEA60(AK::IAkPluginMemAlloc* in_pAllocator, TUnk_A95170* in_pPannerData) {
    in_pPannerData->fn_7100A95E50(in_pAllocator);
    AkPluginDelete(in_pAllocator, in_pPannerData);
    return AK_Success;
}

AKRESULT TUnk_E5F358::fn_7100ABEB00(AkUInt32 in_uKey, const void* in_pLayout) {
    TUnk_A3FA40* pDevice = m_output.fn_7100A3FA40();
    if (pDevice) {
        return pDevice->m_panner.fn_7100A833C0(in_uKey, in_pLayout, m_pCtx->m_uPannerKey);
    }
    return AK_Fail;
}

void TUnk_E5F358::fn_7100ABEBE0(AkUInt32 in_uKey) {
    TUnk_A3FA40* pDevice = m_output.fn_7100A3FA40();
    if (pDevice) {
        pDevice->m_panner.fn_7100A83920(in_uKey, m_pCtx->m_uPannerKey);
    }
}

// The speaker volumes of in_emitter's position for the plane speakers of in_inputConfig, then the LFE to the LFE
// (both last in their configurations); inline in slots 18 and 19 (it takes the configurations by value: the LFE
// index is recomputed from them). Lead: the SDK's 3D panning entry; the name is not the original's.
static inline void ComputeSpeakerVolumes3D(const TUnk_A77D40Transform& in_emitter, AkReal32 in_fCenterPerc,
                                           AkReal32 in_fSpread, AkReal32 in_fFocus, AkReal32* out_pVolumes,
                                           AkChannelConfig in_inputConfig, AkUInt32 in_uInputChanSel,
                                           AkChannelConfig in_outputConfig, TUnk_A82990* in_pPanner) {
    // Only the plane speakers of a standard input pan (the SDK's AK_SPEAKER_SETUP_7 mask).
    AkChannelConfig supportedConfig = in_inputConfig;
    if (in_inputConfig.eConfigType == 1) {
        AkUInt32 uChannelMask = in_inputConfig.uChannelMask & 0x637;
        supportedConfig = AkChannelConfig(GetNumNonZeroBits(uChannelMask), uChannelMask);
    }
    if (supportedConfig.uNumChannels) {
        fn_7100A77D40(in_emitter, in_fCenterPerc, in_fSpread, in_fFocus, out_pVolumes, supportedConfig,
                      in_uInputChanSel, in_outputConfig, 0, in_pPanner);
    }
    if (in_inputConfig.HasLFE() && in_outputConfig.HasLFE()) {
        AkReal32* pLFEChannel =
            out_pVolumes + (in_inputConfig.uNumChannels - 1) * ((in_outputConfig.uNumChannels + 3) & ~3u);
        pLFEChannel[in_outputConfig.uNumChannels - 1] = 1.0f;
    }
}

// Slot 18 (lead: the SDK's Compute3DPositioning from an angle and an elevation).
AKRESULT TUnk_E5F358::fn_7100ABEDE0(AkReal32 in_fAngle, AkReal32 in_fElevation, AkReal32 in_fSpread, AkReal32 in_fFocus,
                                    AkChannelConfig in_inputConfig, AkUInt32 in_uInputChanSel,
                                    AkChannelConfig in_outputConfig, AkReal32 in_fCenterPerc, AkReal32* out_pVolumes) {
    if (in_fSpread < 0.0f || in_fFocus < 0.0f || in_fSpread > 1.0f || in_fFocus > 1.0f) {
        return AK_InvalidParameter;
    }
    // A matrix of in_inputConfig's channels by the output's channels padded to 4 (the SDK's SpeakerVolumes::Matrix).
    AkUInt32 uNumElements = ((in_outputConfig.uNumChannels + 3) & ~3u) * in_inputConfig.uNumChannels;
    if (uNumElements) {
        AKPLATFORM::AkMemSet(out_pVolumes, 0, uNumElements * sizeof(AkReal32));
    }
    AkReal32 fCosElevation = cosf(in_fElevation);
    AkReal32 fX = fCosElevation * sinf(in_fAngle);
    AkReal32 fY = sinf(in_fElevation);
    AkReal32 fZ = fCosElevation * cosf(in_fAngle);
    TUnk_A77D40Transform emitter;
    emitter.position[0] = fX;
    emitter.position[1] = fY;
    emitter.position[2] = fZ;
    emitter.orientationFront[0] = 0.0f;
    emitter.orientationFront[1] = 0.0f;
    emitter.orientationFront[2] = 1.0f;
    emitter.orientationTop[0] = 0.0f;
    emitter.orientationTop[1] = 1.0f;
    emitter.orientationTop[2] = 0.0f;
    TUnk_A3FA40* pDevice = m_output.fn_7100A3FA40();
    if (!pDevice) {
        return AK_Fail;
    }
    if (pDevice->m_panner.fn_7100A81A00(in_outputConfig) == AK_Success) {
        ComputeSpeakerVolumes3D(emitter, in_fCenterPerc, in_fSpread, in_fFocus, out_pVolumes, in_inputConfig,
                                in_uInputChanSel, in_outputConfig, &pDevice->m_panner);
    }
    return AK_Success;
}

AKRESULT TUnk_E5F358::fn_7100ABF270(const void* in_pSource, AkChannelConfig in_inputConfig,
                                    AkChannelConfig in_outputConfig, AkReal32* out_pVolumes) {
    TUnk_A3FA40* pDevice = m_output.fn_7100A3FA40();
    AkUInt32 uPannerKey = in_outputConfig.eConfigType == 0 ? m_pCtx->m_uPannerKey : 0;
    return fn_7100A76BC0(in_pSource, in_inputConfig, in_outputConfig, uPannerKey, pDevice ? &pDevice->m_panner : 0,
                         out_pVolumes);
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

TUnk_AC3DC0::~TUnk_AC3DC0() {
    if (m_pfPeak) {
        fn_710096C3B0(5, m_pfPeak);
        m_pfPeak = 0;
    }
    if (m_pfMaxPeak) {
        fn_710096C3B0(5, m_pfMaxPeak);
        m_pfMaxPeak = 0;
    }
    if (m_pfTruePeak) {
        fn_710096C3B0(5, m_pfTruePeak);
        m_pfTruePeak = 0;
    }
    if (m_pfAmbisonicBuf) {
        fn_710096C3B0(5, m_pfAmbisonicBuf);
        m_pfAmbisonicBuf = 0;
    }
    if (m_pTruePeakHistory) {
        fn_710096C3B0(5, m_pTruePeakHistory);
    }
    if (m_pKFilterState1) {
        fn_710096C3B0(5, m_pKFilterState1);
    }
    if (m_pKFilterState2) {
        fn_710096C3B0(5, m_pKFilterState2);
    }
}

TUnk_E601B8* TUnk_E5F870::fn_7100ABA7F0() {
    return this;
}

// The source's analysis value before the frames the resampling node still buffers (inferred the SDK's
// GetAnalyzedEnvelope).
AkReal32 TUnk_E5F870::fn_7100ABA800() {
    return m_pSource->fn_7100ACD610(m_pPitchNode ? m_pPitchNode->m_inputBuffer.uValidFrames : 0);
}

// The voice context of these nodes is the third base of a voice (TUnk_E5BE80).
AkUInt32 TUnk_E5F870::fn_7100ACE9F0() {
    TUnk_E5BE80* pVoice = static_cast<TUnk_E5BE80*>(m_pCtx);
    return pVoice->GetPlayingID();
}

AkInt32 TUnk_E5F870::fn_7100ACEA00() {
    TUnk_E5BE80* pVoice = static_cast<TUnk_E5BE80*>(m_pCtx);
    return (AkInt32)pVoice->m_fPriority;
}

AkInt32 TUnk_E5F870::fn_7100ACEA10(AkReal32 in_fDistance) {
    TUnk_E5BE80* pVoice = static_cast<TUnk_E5BE80*>(m_pCtx);
    return pVoice->fn_7100A45320(in_fDistance);
}

void TUnk_E5F870::fn_7100AC88A0(AkUInt32 in_uID) {
    if (in_uID == (AkUInt32)-1 || m_eReleaseState == 0) {
        return;
    }
    bool bExists;
    TUnk_A4AA70Result fxDesc;
    fxDesc.m_pObject = 0;
    TUnk_E5BE80* pCtx = m_pSource->m_pCtx;
    pCtx->m_pNode->fn_7100A4AA70(in_uID, fxDesc, pCtx->m_rtpcKey.GameObj());
    AkUInt8 uKey = (AkUInt8)in_uID;
    OutputEntry* pEntry;
    if (fxDesc.m_pObject) {
        pEntry = m_outputs.Set(uKey, &bExists);
    } else {
        pEntry = m_outputs.Exists(uKey);
    }
    if (pEntry) {
        fn_7100AC89C0(pEntry - m_outputs.m_pItems, fxDesc);
    }
    if (fxDesc.m_pObject) {
        fxDesc.m_pObject->Release();
    }
}

void TUnk_E5F870::fn_7100AC9320(AkUInt32 in_uID, AkUInt16 in_uValue) {
    OutputEntry* pEntry = m_outputs.Exists((AkUInt8)in_uID);
    if (pEntry && pEntry->m_pOutput) {
        pEntry->m_pOutput->m_uBypass = in_uValue;
    }
}

void TUnk_E5F870::fn_7100AC93A0(AkUInt32 in_uID, AkUInt16 in_uDelta) {
    OutputEntry* pEntry = m_outputs.Exists((AkUInt8)in_uID);
    if (pEntry && pEntry->m_pOutput) {
        pEntry->m_pOutput->m_uBypass += in_uDelta;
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

// Hands the voice over to its next source: the first node of the chain takes it as its input, the labels of the
// pending markers become the voice's own (the old source's buffers go away), the old source is stopped and deleted
// (inferred the SDK's CAkVPLSrcCbxNode::SwitchToNextSrc).
void TUnk_E5F870::fn_7100AC86E0() {
    if (m_pPitchNode) {
        m_pPitchNode->fn_7100ACB950(m_pNextSource);
    } else {
        bool bConnected = false;
        for (AkUInt32 i = 0; i < m_outputs.m_uLength; ++i) {
            TUnk_E5FA68* pNode = m_outputs.m_pItems[i].m_pOutput;
            if (pNode) {
                pNode->fn_7100ACD490(m_pNextSource);
                bConnected = true;
                break;
            }
        }
        if (!bConnected) {
            m_passThrough.fn_7100ACD490(m_pNextSource);
        }
    }
    for (AkInt32 i = 0; i < (AkInt32)m_markers.m_uLength; ++i) {
        TUnk_A56450::MarkerNotification& notif = m_markers.m_pItems[i];
        if (notif.marker.strLabel && !notif.bLabelOwned) {
            // The size goes through a second reference to the marker (the original keeps two address registers).
            TUnk_A56450::Marker& marker = m_markers.m_pItems[i].marker;
            char* pLabel = static_cast<char*>(fn_710096C370(5, marker.dwLabelSize));
            if (pLabel) {
                memcpy(pLabel, notif.marker.strLabel, marker.dwLabelSize);
                m_markers.m_pItems[i].bLabelOwned = true;
            } else {
                marker.dwLabelSize = 0;
            }
            notif.marker.strLabel = pLabel;
        }
    }
    m_pSource->fn_7100ACD170(0);
    if (m_pSource) {
        AkDelete(5, m_pSource);
    }
    m_pSource = m_pNextSource;
    m_pCtx = m_pSource->m_pCtx;
    m_pNextSource = 0;
    m_pSource->fn_7100ACD1F0();
    m_voiceNode.m_pCtx = m_pSource->m_pCtx;
    m_voiceNode.m_pCtx->m_bNoKick = false;
}

void TUnk_E5F870::fn_7100AC76B0() {
    if (m_eVirtualQueueBehavior == 0 && m_eBelowThresholdBehavior == 2) {
        if (m_pCtx) {
            TUnk_E5BE80* pVoice = static_cast<TUnk_E5BE80*>(m_pCtx);
            pVoice->m_uFrameOffset = 0;
            pVoice->m_eOffsetState = 0;
            pVoice->m_bOffsetsStale = 0;
        }
        return;
    }
    if (m_pSource && m_pSource->m_bIOReady) {
        TUnk_ACADC0* pNode = &m_passThrough;
        pNode->fn_7100AAE5A0();
        if (pNode->fn_7100ACD470() != AK_Success) {
            if (m_pSource) {
                m_pSource->fn_7100ACD340();
            }
            m_eReleaseState = 2;
            m_state.m_uStopCode = 0x11;
        }
    }
}

void TUnk_E5F870::fn_7100AC7EA0(TUnk_E5F870State* io_pState) {
    TUnk_E5FD28* pSource = m_pSource;
    TUnk_E5BE80* pVoice = pSource->m_pCtx;
    if ((pVoice->m_uRegisteredNotif & 0x100000) && io_pState->m_posInfo.m_uStartPos != 0xFFFFFFFF) {
        g_pFrameTicked->fn_7100A5A800(pVoice->GetPlayingID(), io_pState->m_posInfo, pSource);
    }
    AkUInt32 uDuration = pVoice->fn_7100A099C0();
    if (uDuration != 0xFFFFFFFF) {
        if (uDuration < io_pState->m_uValidFrames) {
            io_pState->m_uValidFrames = uDuration;
        }
        m_eReleaseState = 2;
    }
}

void TUnk_E5F870::fn_7100AC91A0() {
    if (m_pPitchNode) {
        m_pPitchNode->fn_7100ACB8E0();
        if (m_pPitchNode) {
            AkDelete(5, m_pPitchNode);
        }
        m_pPitchNode = 0;
    }
    for (AkUInt32 i = 0; i < m_outputs.m_uLength; ++i) {
        OutputEntry& entry = m_outputs.m_pItems[i];
        if (entry.m_pOutput) {
            entry.m_pOutput->fn_7100ACC030();
            if (entry.m_pOutput) {
                AkDelete(5, entry.m_pOutput);
            }
            entry.m_pOutput = 0;
        }
    }
    m_outputs.m_uLength = 0;
    m_passThrough.m_state.fn_7100AAF8E0();
    m_passThrough.fn_7100ACADD0();
    m_bNodesBuilt = 0;
    if (m_markers.m_pItems) {
        for (AkInt32 i = 0; i < (AkInt32)m_markers.m_uLength; ++i) {
            if (m_markers.m_pItems[i].bLabelOwned == 1) {
                fn_710096C3B0(5, const_cast<char*>(m_markers.m_pItems[i].marker.strLabel));
                m_markers.m_pItems[i].marker.strLabel = 0;
            }
        }
        fn_710096C3B0(5, m_markers.m_pItems);
        m_markers.m_pItems = 0;
    }
    m_markers.m_uLength = 0;
    m_markers.m_uReserved = 0;
}

TUnk_E5FB18::TUnk_E5FB18() {}

TUnk_E5FBC8::TUnk_E5FBC8() {}

void TUnk_E5F870::fn_7100ACA320(TUnk_E5F870State* in_pState) {
    m_pCtx->m_fStoppedValue = 101.0f;
}

void TUnk_E5F870::fn_7100AC5570() {
    if (m_eReleaseState != 0) {
        if (m_eReleaseState != 2) {
            if (m_pSource)
                m_pSource->fn_7100ACD340();
            m_eReleaseState = 2;
            m_state.m_uStopCode = 0x11;
        }
        return;
    }
    m_pSource->fn_7100ACD1F0();
    m_eReleaseState = 1;
}

TUnk_AC3DC0* TUnk_AC3DC0Item::fn_7100AC23E0() {
    TUnk_AC3DC0* pMeter = m_pMeter;
    AkUInt8 eFlags = m_eMeteringFlags;
    if (pMeter) {
        if (eFlags == pMeter->m_eMeteringFlags) {
            // The meter's layout is read before the item's (the original's load order).
            AkUInt32 uMeterConfig = pMeter->m_channelConfig.Serialize();
            if (m_channelConfig.Serialize() == uMeterConfig) {
                return pMeter;
            }
        }
        AkDelete(5, pMeter);
        eFlags = m_eMeteringFlags;
        m_pMeter = 0;
    }
    if (!eFlags) {
        return 0;
    }
    m_pMeter = AkNew(5, TUnk_AC3DC0(m_channelConfig));
    if (m_pMeter) {
        if (m_pMeter->fn_7100AC3F00(g_uSampleRate, m_eMeteringFlags) == AK_Success) {
            return m_pMeter;
        }
        if (m_pMeter) {
            AkDelete(5, m_pMeter);
        }
    }
    m_pMeter = 0;
    return 0;
}

AKRESULT TUnk_E5F870::fn_7100AC55F0(TUnk_E5BE80* in_pCtx) {
    AKRESULT eResult = m_pSource->fn_7100ACD560();
    if (eResult == AK_FormatNotReady) {
        if ((AkInt32)in_pCtx->m_uSeekPosition >= 0 || m_pSource->m_bWaitBuffering) {
            return AK_FormatNotReady;
        }
    } else if (eResult == AK_Success) {
        // The voice must not seek past what one frame plus the refills cover at its rate (rounded).
        AkReal32 fRate = in_pCtx->GetRate();
        AkInt32 iSeekPosition = in_pCtx->m_uSeekPosition;
        AkReal32 fLookAhead = fRate * (AkReal32)((1 + g_initSettings.uNumRefillsInVoice) * (AkUInt16)g_uNumSamplesPerFrame);
        AkInt32 iLookAhead = (AkInt32)(fLookAhead + (fLookAhead > 0.0f ? 0.5f : -0.5f));
        if (iSeekPosition >= iLookAhead) {
            return AK_FormatNotReady;
        }
        if (iSeekPosition >= 0 || m_pSource->m_bWaitBuffering) {
            return AK_Success;
        }
    } else {
        return AK_Fail;
    }
    m_bStarved = true;
    TUnk_E5BE80* pVoice = static_cast<TUnk_E5BE80*>(m_pCtx);
    g_pPlayingIdRegistry->fn_7100A57760(pVoice->GetPlayingID(), pVoice->fn_71009FAC30());
    return eResult;
}

void TUnk_E5F870::fn_7100AC5730() {
    if (m_eReleaseState == 3)
        return;
    if (m_eReleaseState == 1) {
        m_pSource->fn_7100ACD3A0();
        m_eReleaseState = 3;
    } else {
        if (m_pSource)
            m_pSource->fn_7100ACD340();
        m_eReleaseState = 2;
        m_state.m_uStopCode = 0x11;
    }
}

void TUnk_E5F870::fn_7100AC57B0() {
    if (m_eReleaseState == 1)
        return;
    if (m_eReleaseState == 3) {
        m_pSource->fn_7100ACD400(m_pPitchNode ? m_pPitchNode->m_resampler.fn_7100AA8F80() : 1.0f);
        m_eReleaseState = 1;
    } else {
        if (m_pSource)
            m_pSource->fn_7100ACD340();
        m_eReleaseState = 2;
        m_state.m_uStopCode = 0x11;
    }
}

bool TUnk_E5F870::fn_7100ACA600(TUnk_E5BE80* in_pVoice) {
    if (m_pSource && m_pSource->m_pCtx == in_pVoice && m_pSource->fn_7100AAE5D0())
        return true;
    if (m_pNextSource && m_pNextSource->m_pCtx == in_pVoice && m_pNextSource->fn_7100AAE5D0())
        return true;
    return false;
}

bool TUnk_E5F870::fn_7100ACA400(TUnk_9EB7D0* in_pSlot) {
    for (AkUInt32 i = 0; i < m_outputs.m_uLength; ++i) {
        TUnk_E5FA68* pNode = m_outputs.m_pItems[i].m_pOutput;
        if (pNode && pNode->m_ctx.fn_7100AA0480(in_pSlot, pNode->fn_7100ACC220())) {
            return true;
        }
    }
    if (m_pSource && m_pSource->fn_7100993BB0(in_pSlot)) {
        return true;
    }
    if (m_pNextSource && m_pNextSource->fn_7100993BB0(in_pSlot)) {
        return true;
    }
    return false;
}

bool TUnk_E5F870::fn_7100ACA500(const AkUInt8* in_pData, bool in_bRelocate) {
    for (AkUInt32 i = 0; i < m_outputs.m_uLength; ++i) {
        TUnk_E5FA68* pNode = m_outputs.m_pItems[i].m_pOutput;
        if (pNode && pNode->m_ctx.fn_7100AA0540(in_pData, pNode->fn_7100ACC220(), in_bRelocate)) {
            return true;
        }
    }
    if (m_pSource && m_pSource->fn_7100993BC0(in_pData, in_bRelocate)) {
        return true;
    }
    if (m_pNextSource && m_pNextSource->fn_7100993BC0(in_pData, in_bRelocate)) {
        return true;
    }
    return false;
}

void TUnk_E5F870::fn_7100ACA330(TUnk_E5BE80* in_pVoice) {
    if (m_pSource && m_pSource->m_pCtx == in_pVoice) {
        if (m_pSource->m_bIOReady && m_pSource->fn_7100AADEC0() == AK_Success)
            return;
        if (m_pSource)
            m_pSource->fn_7100ACD340();
        m_eReleaseState = 2;
        m_state.m_uStopCode = 0x11;
    } else if (m_pNextSource && m_pNextSource->m_pCtx == in_pVoice) {
        m_pNextSource->fn_7100ACD170(0);
        if (m_pNextSource)
            AkDelete(5, m_pNextSource);
        m_pNextSource = 0;
    }
}

AkReal32 TUnk_E5F870::fn_7100ACA7C0() {
    TUnk_E5FD28* pSource = m_pSource;
    TUnk_E5BE80* pVoice = pSource->m_pCtx;
    AkReal32 fParamDB = pVoice->m_params.m_fValues[5];
    AkReal32 fMakeUpGainDB = pVoice->m_fMakeUpGainDB + fParamDB;
    if (fMakeUpGainDB != m_fLastMakeUpGainDB) {
        AkReal32 fGain = 1.0f;
        TUnk_AnalysisData* pAnalysis = pSource->m_pAnalysis;
        if (pAnalysis) {
            fGain = pAnalysis->m_fDownmixGain;
            if (pVoice->m_params.m_bNormalizeLoudness)
                fGain = pAnalysis->m_fLoudnessGain * fGain;
        }
        fGain = AK::FastdBToLin(fMakeUpGainDB) * fGain;
        m_fLastMakeUpGainDB = fMakeUpGainDB;
        m_fMakeUpGain = fGain;
    }
    return m_fMakeUpGain;
}

void TUnk_E5F870::fn_7100ACA140() {
    if (!m_pSource->fn_7100993C20())
        return;
    if (m_eReleaseState == 1 || (m_eReleaseState == 2 && m_pSource->m_pCtx->m_uPendingOffset != (AkUInt32)-1)) {
        if (m_bNodesBuilt && m_state.m_eState != 2 && m_state.m_eState != 0x34) {
            m_pSource->fn_7100993C70(m_pNextSource != 0);
            if (m_pNextSource && m_pSource->m_bFlag2) {
                m_pSource->fn_7100993BE0(m_pNextSource);
                m_pNextSource->fn_7100993C70(false);
            }
        }
    }
}

void TUnk_E5F870::fn_7100ACA220(TUnk_E5F870State* io_pState) {
    AkUInt32 uNumMarkers = io_pState->m_uNumMarkers;
    if (uNumMarkers == 0)
        return;

    TUnk_A56450::MarkerNotification* pMarkers = m_markers.m_uLength ? m_markers.m_pItems : 0;
    g_pPlayingIdRegistry->fn_7100A57440(pMarkers + io_pState->m_uFirstMarker, uNumMarkers);
    // Through a node pointer: the original calls slot 9 virtually (a call on the member itself is devirtualized).
    TUnk_ACADC0* pNode = &m_passThrough;
    pNode->fn_7100993B70(uNumMarkers);
    for (AkInt32 i = 0; i < (AkInt32)uNumMarkers; ++i) {
        if (m_markers.m_pItems[i].bLabelOwned) {
            fn_710096C3B0(5, const_cast<char*>(m_markers.m_pItems[i].marker.strLabel));
            m_markers.m_pItems[i].marker.strLabel = 0;
        }
    }
    AkUInt32 uRemaining = m_markers.m_uLength - uNumMarkers;
    if (uRemaining)
        memmove(m_markers.m_pItems, m_markers.m_pItems + uNumMarkers,
                uRemaining * sizeof(TUnk_A56450::MarkerNotification));
    m_markers.m_uLength = uRemaining;
    io_pState->m_uFirstMarker = 0;
    io_pState->m_uNumMarkers = 0;
}

AKRESULT TUnk_E5F358::fn_7100ABD600() {
    TUnk_A0B8D0* pList = m_output.fn_7100A2AA40();
    AkUInt32 uNumEntries = pList ? pList->m_entries.m_length : 0;
    AkUInt32 uReserve = uNumEntries + 1;
    if (uReserve > m_entries.m_uReserved && !m_entries.fn_7100AC51A0(uReserve - m_entries.m_uReserved)) {
        m_entries.Term();
        return AK_InsufficientMemory;
    }
    TUnk_E5F358Key key = {0xFF, true};
    if (!m_entries.fn_7100ABC2E0(key)) {
        m_entries.Term();
        return AK_InsufficientMemory;
    }
    for (AkUInt32 i = 0; i < uNumEntries; ++i) {
        TUnk_E5F358Key entryKey = {pList->fn_7100A0B8D0(i)->m_index, false};
        if (!m_entries.fn_7100ABC2E0(entryKey)) {
            return AK_InsufficientMemory;
        }
    }
    return AK_Success;
}

TUnk_ABBAA0ItemList::Iterator TUnk_ABBAA0ItemList::fn_7100AC4F00(Iterator& in_rIter) {
    if (in_rIter.pItem < m_pItems + m_uLength - 1) {
        in_rIter.pItem->Transfer(Last());
    }
    Last().~TUnk_ABBAA0Item();
    m_uLength--;
    return in_rIter;
}

bool TUnk_E5F358List::fn_7100AC51A0(AkUInt32 in_uGrowBy) {
    AkUInt32 ulNewReserve = m_uReserved + in_uGrowBy;
    TUnk_E5F358Item* pNewItems;
    size_t cItems = m_uLength;
    if (m_pItems) {
        pNewItems = static_cast<TUnk_E5F358Item*>(
            fn_710096C390(5, m_pItems, sizeof(TUnk_E5F358Item) * ulNewReserve));
        if (!pNewItems) {
            return false;
        }
    } else {
        pNewItems = static_cast<TUnk_E5F358Item*>(fn_710096C370(5, sizeof(TUnk_E5F358Item) * ulNewReserve));
        if (!pNewItems) {
            return false;
        }
        if (m_pItems && m_pItems != pNewItems) {
            for (size_t i = 0; i < cItems; ++i) {
                AkPlacementNew(pNewItems + i) TUnk_E5F358Item;
                pNewItems[i] = m_pItems[i];
                m_pItems[i].~TUnk_E5F358Item();
            }
            fn_710096C3B0(5, m_pItems);
        }
    }
    m_pItems = pNewItems;
    m_uReserved = ulNewReserve;
    return true;
}

void TUnk_E5F870::fn_7100AC54B0(AkUInt32 in_uArg) {
    if (m_pSource) {
        m_pSource->fn_7100ACD170(in_uArg);
        if (m_pSource)
            AkDelete(5, m_pSource);
        m_pSource = 0;
    }
    fn_7100AC91A0();
    m_bSourceEnded = true;
    if (m_pNextSource) {
        m_pNextSource->fn_7100ACD170(in_uArg);
        if (m_pNextSource)
            AkDelete(5, m_pNextSource);
        m_pNextSource = 0;
    }
}

AkChannelConfig TUnk_E5F358::fn_7100ABCFC0() {
    AkChannelConfig config = m_channelConfig;
    if (m_uAllEntriesSwitch == 0) {
        for (AkUInt32 i = m_entries.m_uLength - 1; i > 0; --i) {
            TUnk_ABBAA0* pEffect = m_entries.m_pItems[i].m_pEffect;
            if (pEffect->m_bInPlace || pEffect->m_uBypass != 0) {
                continue;
            }
            if (!pEffect->m_bObjectConfig && pEffect->m_items.m_uLength == 1) {
                config = pEffect->m_items.m_pItems[0].m_buffer.channelConfig;
            } else {
                config = AkChannelConfig();
                config.eConfigType = 3;  // an objects configuration (the SDK's AkChannelConfig::SetObject)
            }
            break;
        }
    }
    return config;
}

void TUnk_E5F358::fn_7100ABCA60(bool in_bValue) {
    AkUInt16 uValue = in_bValue;
    if (in_bValue != (m_uAllEntriesSwitch != 0))
        m_bSwitchChanged = true;
    m_uAllEntriesSwitch = uValue;
    if (m_bSwitchChanged && m_pCtx)
        m_pCtx->m_fStoppedValue = 101.0f;
}

void TUnk_E5F358::fn_7100ABCC80() {
    for (AkUInt32 i = 0; i < m_entries.m_uLength; ++i) {
        TUnk_E5F358Key key = m_entries.m_pItems[i].m_key;
        TUnk_ABBAA0* pEffect = m_entries.m_pItems[i].m_pEffect;
        if (!key.m_bFlag && pEffect && pEffect->fn_7100ABC140(key.m_uIndex, this)) {
            m_bSwitchChanged = true;
        }
    }
    if (m_bSwitchChanged && m_pCtx) {
        m_pCtx->m_fStoppedValue = 101.0f;
    }
}

void TUnk_E5F358::fn_7100ABCAB0(AkUInt8 in_uIndex, bool in_bValue) {
    fn_7100ABCAC0(in_uIndex, in_bValue);
}

void TUnk_E5F358::fn_7100ABCAC0(AkUInt8 in_uIndex, AkUInt16 in_uValue) {
    TUnk_E5F358Key key = {in_uIndex, false};
    TUnk_E5F358Item* pEntry = (in_uValue != 0) ? m_entries.fn_7100ABC2E0(key) : m_entries.Exists(key);
    if (!pEntry)
        return;
    TUnk_ABBAA0* pEffect = pEntry->m_pEffect;
    if ((in_uValue == 0) != (pEffect->m_uBypass == 0)) {
        m_bSwitchChanged = true;
    }
    pEffect->m_uBypass = in_uValue;
    if (m_bSwitchChanged) {
        if (m_pCtx) {
            m_pCtx->m_fStoppedValue = 101.0f;
        }
        if (in_uValue != 0) {
            pEffect->fn_7100ABB440();
        }
    }
}

TUnk_E5F358::~TUnk_E5F358() {
    AkUInt32 uPrevious = 0;
    for (AkUInt32 i = 1; i < m_entries.m_uLength; ++i) {
        TUnk_ABBAA0* pEffect = m_entries.m_pItems[i].m_pEffect;
        bool bActive = !pEffect->m_bInPlace && pEffect->m_uBypass == 0 && m_uAllEntriesSwitch == 0;
        m_entries.m_pItems[uPrevious].m_uIndex = uPrevious;
        if (m_entries.m_pItems[i].m_pEffect) {
            m_entries.m_pItems[i].m_pEffect->fn_7100ABB9C0();
        }
        if (bActive) {
            uPrevious = i;
        }
    }
    m_bFlag0 = false;
    m_bSwitchChanged = false;
}

TUnk_ABBAA0::~TUnk_ABBAA0() {
    m_inputs.term();
    m_items.Term();
    fn_7100A2B310(&m_table, &g_pool6PluginAlloc);
}

void TUnk_ABBAA0::fn_7100ABB9C0() {
    for (AkUInt32 i = m_inputs.m_length; i > 0; --i) {
        fn_7100ABB190(i - 1);
    }
    m_items.RemoveAll();
    m_fxID = 0xFFFFFFFFu;  // the SDK's AK_INVALID_PLUGINID
    m_bCanProcessObjects = false;
    m_bObjectConfig = false;
    m_bUsesGainAttribute = false;
    m_bInPlace = true;
    m_items.Term();
    m_inputs.term();
    fn_7100A2B310(&m_table, &g_pool6PluginAlloc);
}

void TUnk_ABBAA0::fn_7100ABB190(AkUInt32 in_uIndex) {
    TUnk_E5F808* pInput = m_inputs.m_items[in_uIndex];
    if (pInput) {
        pInput->Release();
        if (m_inputs.m_items[in_uIndex]) {
            AkDelete(5, m_inputs.m_items[in_uIndex]);
        }
    }
    AkNodeArray<TUnk_E5F808*>::Iterator it;
    it.pItem = m_inputs.m_items + in_uIndex;
    m_inputs.EraseSwap(it);
    m_bCanProcessObjects = false;
}

AKRESULT TUnk_ABBAA0::fn_7100ABC0D0() {
    if (m_bMediaReady || m_inputs.m_length == 0) {
        return AK_Success;
    }
    TUnk_E5F808* pInput = m_inputs.m_items[0];
    if (!pInput->m_pContext) {
        return AK_Success;
    }
    AKRESULT eResult = pInput->m_pContext->fn_7100AA0650(pInput->m_pFx, 1);
    if (eResult == AK_Success) {
        m_bMediaReady = true;
    }
    return eResult;
}

bool TUnk_ABBAA0::fn_7100ABC140(AkUInt32 in_uIndex, TUnk_E5F358* in_pNode) {
    AkUInt16 uOldBypass = m_uBypass;
    TUnk_A4AA70Result fxDesc;
    fxDesc.m_pObject = 0;
    in_pNode->m_output.fn_7100A2AA60(in_uIndex, fxDesc);
    AkUInt16 uNewBypass = fxDesc.m_pObject ? fxDesc.m_uValue : 0;
    m_uBypass = uNewBypass;
    if (uNewBypass) {
        fn_7100ABB440();
    }
    if (fxDesc.m_pObject) {
        fxDesc.m_pObject->Release();
    }
    return (uOldBypass != 0) ^ (uNewBypass != 0);
}

TUnk_ABBAA0Item::~TUnk_ABBAA0Item() {
    if (m_pRecord) {
        AkDelete(5, m_pRecord);
        m_pRecord = 0;
    }
}

void TUnk_ABBAA0::fn_7100ABB440() {
    if (m_bInPlace) {
        return;
    }
    AkUInt32 uNumItems = m_items.m_uLength;
    for (AkUInt32 i = 0; i < uNumItems; ++i) {
        TUnk_ABBAA0Item& item = m_items.m_pItems[i];
        TUnk_ABF600Record* pRecord = item.m_pRecord;
        item.m_buffer.pData = 0;
        item.m_buffer.uValidFrames = 0;
        item.m_buffer.eState = AK_NoMoreData;
        pRecord->m_fGains[0] = 1.0f;
        pRecord->m_fGains[1] = 1.0f;
        pRecord->TermItems();
        if (!pRecord->m_bOwnsBuffer) {
            pRecord->m_pBuffer = 0;
        }
    }
}
