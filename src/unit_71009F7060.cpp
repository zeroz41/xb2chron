#include "unit_71009CF7B0.h"
#include "unit_71009F6DB0.h"
#include "unit_71009F7060.h"
#include "unit_7100A64F90.h"  // TUnk_E5D3F0 (TUnk_A70410::m_pPositions)
#include "unit_7100A54B80.h"
#include "unit_7100A6FA10.h"
#include "unit_71009F3A30.h"
#include "unit_7100A987D0.h"
#include "AK/SoundEngine/unit_7100B66060.h"  // TUnk_E614D0
#include "unit_7100A0C9D0.h"  // TUnk_E5AA88 (TUnk_9FA300::m_fxContexts)
#include "AK/SoundEngine/Common/AkBankReadHelpers.h"
#include "unit_71009D4A80.h"  // TUnk_E58100 (fn_71009FAE20)
#include "classes/TUnk_E59930.h"
#include "AK/Tools/Common/AkMath.h"
#include "unit_7100A02D00.h"
#include "unit_71009DB180.h"

TUnk_E58FB0::TUnk_E58FB0() {}

TUnk_E58FB0::~TUnk_E58FB0() {}

TUnk_E58FB0* TUnk_E58FB0::fn_71009F7300() {
    return AkNew(2, TUnk_E58FB0());
}

// Whether in_pChild can become a child (inferred: the SDK's CAkParentNode::CanAddChild): not while it has a parent,
// not when m_children already holds its key, not itself.
AKRESULT TUnk_E58FB0::fn_71009F7340(TUnk_A4BE10* child) {
    if (child->fn_7100975EB0()) {
        return AK_ChildAlreadyHasAParent;
    }
    AkUInt32 key = child->m_key;
    bool bFound;
    BinarySearchChild(key, bFound);
    if (bFound) {
        return AK_AlreadyConnected;
    }
    if (m_key == key) {
        return AK_CannotAddItseflAsAChild;
    }
    return AK_Success;
}

AKRESULT TUnk_E58FB0::fn_71009F7400(TUnk_97A5F0Params& in_rParams) {
    return AK_NotImplemented;
}

bool TUnk_975C60::fn_7100977330(AkNodeActionParams& io_params) {
    bool bPlayingFound = false;
    if (m_pChildData && (m_pChildData->m_iActiveCount > 0 || m_pChildData->m_iUserCount > 0)) {
        for (AkUInt32 i = m_children.m_length; i > 0; --i) {
            TUnk_A4BE10* pChild = m_children[i - 1];
            if (!io_params.m_bIsFromBus || !pChild->m_pOutputBus) {
                if (pChild->fn_7100977330(io_params)) {
                    bPlayingFound = true;
                }
            }
        }
    }
    return bPlayingFound;
}

TUnk_9DA4A0* TUnk_9DA4A0::fn_71009F7630() {
    return AkNew(2, TUnk_9DA4A0());
}

TUnk_9DA4A0::TUnk_9DA4A0() {
    for (AkUInt32 i = 0; i < 19; i++) {
        m_aCurveToUse[i] = 0xFF;
    }
}

TUnk_9DA4A0::~TUnk_9DA4A0() {
    m_list.fn_7100A6ABC0();
    for (AkUInt32 i = 0; i < 19; i++) {
        m_aCurves[i].Unset();
    }
}

AkUInt32 TUnk_9DA4A0::fn_7100A083C0() {
    return 0;
}

AkUInt32 TUnk_9DA4A0::fn_7100A083D0() {
    return 24;
}

void TUnk_9DA4A0::fn_7100A08420() {
    fn_7100A1F340(this, 5);
}

TUnk_9F8B00::TUnk_9F8B00()
    : m_uCurBuffer(0), m_uBufferSize(0), m_pBufferAlloc(NULL), m_uBlockSize(0), m_pTempData(NULL), m_pStream(NULL),
      m_fThroughput(1048.576f), m_priority(50) {
    m_pInMemory = NULL;
    m_pBuffers[0] = NULL;
    m_pBuffers[1] = NULL;
    m_pReadPtr = NULL;
    m_uSizeAvail[0] = 0;
    m_uSizeAvail[1] = 0;
}

void TUnk_9F8B00::fn_71009F8B30() {
    if (m_pStream) {
        m_pStream->fn_7100B63610();
        m_pStream = NULL;
    }
    m_pInMemory = NULL;
    m_pBuffers[0] = NULL;
    m_pBuffers[1] = NULL;
    m_pReadPtr = NULL;
    m_uSizeAvail[0] = 0;
    m_uSizeAvail[1] = 0;
    if (m_pBufferAlloc) {
        fn_710096C3B0(0, m_pBufferAlloc);
        m_pBufferAlloc = NULL;
    }
}

TUnk_9F8B00::~TUnk_9F8B00() {
    fn_71009F8B30();
}

AKRESULT TUnk_9F8B00::fn_71009F8BF0(const AkUInt8* in_pInMemoryFile, AkUInt32 in_uFileSize) {
    m_pInMemory = in_pInMemoryFile;
    m_uSizeAvail[0] = in_uFileSize;
    m_uCurBuffer = 0;
    return AK_Success;
}

const void* TUnk_9F8B00::fn_71009F8DC0(AkUInt32 in_uSize) {
    AkUInt32 uAvail = m_uSizeAvail[m_uCurBuffer];
    if (in_uSize <= uAvail) {
        m_uSizeAvail[m_uCurBuffer] = uAvail - in_uSize;
        const AkUInt8* pData;
        if (m_pInMemory) {
            pData = m_pInMemory;
            m_pInMemory += in_uSize;
        } else {
            pData = m_pReadPtr;
            m_pReadPtr += in_uSize;
        }
        return pData;
    }
    AkUInt32 uMisalign = uAvail & 0x1F;
    m_pTempData = (AkUInt8*)fn_710096C380(0, uMisalign ? in_uSize + 0x1F : in_uSize, 0x20);
    if (m_pTempData) {
        AkUInt8* pData = m_pTempData + (uMisalign ? 0x20 - uMisalign : 0);
        AkUInt32 uRead;
        if (fn_71009F8EE0(pData, in_uSize, uRead, (AkUInt32)-1) == AK_Success && uRead == in_uSize) {
            return pData;
        }
        fn_710096C3B0(0, m_pTempData);
        m_pTempData = NULL;
    }
    return NULL;
}

void TUnk_9F8B00::fn_71009F91B0() {
    if (m_pTempData) {
        fn_710096C3B0(0, m_pTempData);
        m_pTempData = NULL;
    }
}

AKRESULT TUnk_9F8B00::fn_71009F91F0(void* in_pBuffer, AkUInt32 in_uSize) {
    AkUInt32 uRead = 0;
    AKRESULT eResult = fn_71009F8EE0(in_pBuffer, in_uSize, uRead, (AkUInt32)-1);
    if (eResult == AK_Success && uRead != in_uSize) {
        eResult = AK_BankReadError;
    }
    return eResult;
}

AKRESULT TUnk_9F8B00::fn_71009F9240(AkUInt32 in_uSize, AkUInt32& out_uSkipped) {
    AKRESULT eResult = AK_Success;
    AkUInt32 uSkipped = 0;
    AkUInt32 uLeft = in_uSize;
    while (uSkipped < in_uSize) {
        AkUInt32 uAvail = m_uSizeAvail[m_uCurBuffer];
        if (uAvail) {
            AkUInt32 uStep = uAvail < uLeft ? uAvail : uLeft;
            if (m_pInMemory) {
                m_pInMemory += uStep;
            } else {
                m_pReadPtr += uStep;
            }
            uSkipped += uStep;
            uLeft -= uStep;
            m_uSizeAvail[m_uCurBuffer] -= uStep;
        } else {
            if (!m_pStream) {
                break;
            }
            if (m_pStream->fn_7100B67390() == TUnk_StmStatusError) {
                eResult = AK_BankReadError;
                break;
            }
            AkUInt32 uOther = m_uCurBuffer == 0;
            if (m_uSizeAvail[uOther]) {
                m_uCurBuffer = uOther;
                m_pReadPtr = m_pBuffers[uOther];
            } else {
                if (m_pStream->fn_7100B66B00(uLeft, TUnk_MoveCurrent) != AK_Success) {
                    eResult = AK_BankReadError;
                    break;
                }
                uSkipped += uLeft;
                uLeft = 0;
            }
        }
    }
    out_uSkipped = uSkipped;
    return eResult;
}

void TUnk_9F8B00::fn_71009F9380(TUnk_StreamInfo& out_info) {
    m_pStream->fn_7100B669C0(out_info);
}

TUnk_9FA300::~TUnk_9FA300() {
    // declared first: the mask then takes the frame's free slot and the flag the local area, as in the original
    AkUInt64 uMask;
    bool bGroupUsed = true;
    for (TUnk_A6B620Item* pEntry = m_ownedEntries.Begin(); pEntry != m_ownedEntries.End(); ++pEntry) {
        m_entries.fn_7100A6B620(pEntry->m_pItem, &bGroupUsed);
        if (!bGroupUsed) {
            fn_7100A16DE0(pEntry->m_group);
        }
    }
    m_ownedEntries.removeAll();
    uMask = fn_71009FD660();
    fn_7100A47790(&uMask, fn_71009CAE10());
    fn_7100A16EE0();
    m_listA.term();
    m_listB.term();
    m_fxContexts.term();
    m_ownedEntries.term();
}

void TUnk_9FA300::fn_71009FA300() {
    m_pVoiceTracker = TUnk_E5DE88::fn_7100A70160(this);
}

void TUnk_9FA300::fn_71009FA480() {
    if (m_pPath) {
        g_pTickedArray->fn_7100A56190(m_pPath, m_pNode->fn_7100A537C0());
    }
}

void TUnk_9FA300::fn_71009FA520() {
    if (m_paramSet.m_pShared) {
        m_paramSet.m_pShared->fn_7100A39560(0);
    } else {
        m_paramSet.m_iId = 0;
    }
}

void TUnk_9FA300::fn_7100A46000(TUnk_A55350* io_pTarget) {
    io_pTarget->fn_7100A55350(m_pNode->m_key);
}

void TUnk_9FA300::fn_7100A44420(TUnk_9FA500Record* io_pRecord, bool in_bFlag) {
    io_pRecord->m_pGameObj = m_rtpcKey.GameObj();
    io_pRecord->m_eKind = in_bFlag ? 1 : 2;
}

// Slot 11: lists the voice first among its node's voices, lists the context with the node again (fn_7100A47620 with
// slot 7's mask and slot 8's answer), then answers the second half (fn_71009FA140).
AKRESULT TUnk_9FA300::fn_7100A422C0() {
    AkNodeChildData* pData = m_pNode->m_pChildData;
    if (pData) {
        TUnk_A44420* pVoice = AsVoice();
        if (pData->m_pPendingList) {
            m_pNextVoice = pData->m_pPendingList;
            pData->m_pPendingList = pVoice;
        } else {
            pData->m_pPendingList = pVoice;
            m_pNextVoice = 0;
        }
    }
    TUnk_A4BE10* pNode = m_pNode;
    AkUInt64 uMask = fn_71009FD660();
    fn_7100A47620(pNode, &uMask, fn_71009CAE10());
    return fn_71009FA140();
}

void TUnk_9FA300::fn_71009FAA30() {
    if (m_pVoiceTracker) {
        m_pVoiceTracker->fn_7100A702C0();
    }
}

void TUnk_9FA300::fn_71009FAA50(bool in_bFlag, bool in_bUnused) {
    m_bCacheValid = false;
    if (in_bFlag) {
        m_bHeld = true;
    }
}

void TUnk_9FA300::fn_7100A43D40() {
    m_bBit4 = false;
}

AkUInt32 TUnk_9FA300::fn_71009FAC30() {
    return m_pNode->m_key;
}

void TUnk_9FA300::fn_71009FAC40() {
    m_pNode->fn_7100A4CDF0();
}

AkUInt32 TUnk_9FA300::fn_71009FAC50() {
    if (m_pVoiceTracker && m_pVoiceTracker->fn_7100A702F0()) {
        return 2;
    }
    return m_rtpcKey.GameObj()->m_pPositions->m_set.m_eMultiPositionType;
}

bool TUnk_9FA300::fn_71009FACB0() {
    if (m_pVoiceTracker) {
        return m_pVoiceTracker->fn_7100A702F0();
    }
    return false;
}

bool TUnk_9FA300::fn_71009FACD0() {
    if (m_pVoiceTracker) {
        return m_pVoiceTracker->fn_7100A70A30();
    }
    return false;
}

bool TUnk_9FA300::fn_71009FACF0() {
    if (m_pVoiceTracker) {
        return m_pVoiceTracker->fn_7100A70A20();
    }
    return false;
}

bool TUnk_9FA300::fn_71009F9F80(TUnk_A445A0Params* in_pParams) {
    if (!m_bCacheValid) {
        fn_7100A445A0(in_pParams);
    } else {
        fn_7100A45020();
        if (m_bBit4) {
            fn_7100A43D40();
        }
    }
    return (AK::FastdBToLin(m_params.m_fValues[0]) * m_params.m_fFadeRatio) <= g_fVolumeThreshold;
}

AKRESULT TUnk_9FA300::fn_71009FAD10(AkUInt32 in_uIndex, TUnk_9FAD10Out& out_rRecord) {
    TUnk_A66440& positions = m_rtpcKey.GameObj()->m_pPositions->m_set;
    if (in_uIndex < positions.m_uNumPositions) {
        out_rRecord = positions.m_pEmitters[in_uIndex].m_transform;
        return AK_Success;
    }
    return AK_Fail;
}

// Listener in_id's transform, scaling and flag, when in_id is one of this voice's listeners (role from the body).
AKRESULT TUnk_9FA300::fn_71009FAD60(AkUInt64 in_id, TUnk_9FAD60Out& out_rRecord) {
    if (m_rtpcKey.GameObj()->fn_7100A65590()->Exists(in_id)) {
        TUnk_E58100* pListener = TUnk_E58100::fn_71009D4E50(in_id);
        if (pListener) {
            out_rRecord = pListener->m_listener;
            return AK_Success;
        }
    }
    return AK_Fail;
}

// The transform of the first position of the game object that listener in_id follows, when in_id is one of this
// voice's listeners (role from the body).
AKRESULT TUnk_9FA300::fn_71009FAE20(AkUInt64 in_id, TUnk_9FAE20Out& out_rRecord) {
    if (m_rtpcKey.GameObj()->fn_7100A65590()->Exists(in_id)) {
        TUnk_E58100* pListener = TUnk_E58100::fn_71009D4E50(in_id);
        if (pListener) {
            TUnk_A70410* pFollowed = pListener->fn_71009D5120();
            if (pFollowed) {
                TUnk_A66440& positions = pFollowed->m_pPositions->m_set;
                if (positions.m_uNumPositions) {
                    out_rRecord.m_transform = positions.m_pEmitters[0].m_transform;
                    return AK_Success;
                }
            }
        }
    }
    return AK_Fail;
}

AkReal32 TUnk_9FA300::fn_71009FB080(AkReal32 in_fDistance) {
    TUnk_9DA4A0* pAttenuation = fn_71009DA4A0();
    if (pAttenuation) {
        AkUInt8 uCurve = pAttenuation->m_aCurveToUse[5];
        if (uCurve != 0xFF) {
            return pAttenuation->m_aCurves[uCurve].Convert(in_fDistance);
        }
    }
    return 0.0f;
}

AkReal32 TUnk_9FA300::fn_71009FB100(AkReal32 in_fDistance) {
    TUnk_9DA4A0* pAttenuation = fn_71009DA4A0();
    if (pAttenuation) {
        AkUInt8 uCurve = pAttenuation->m_aCurveToUse[6];
        if (uCurve != 0xFF) {
            return pAttenuation->m_aCurves[uCurve].Convert(in_fDistance);
        }
    }
    return 0.0f;
}

void TUnk_9FA300::fn_710097BCA0(bool in_bFlag, AkUInt32 in_uValue) {
    m_bCacheValid = false;
}

void TUnk_9FA300::fn_710097BCB0(bool in_bFlag, const AkUInt64& in_uMask) {
    m_bCacheValid = false;
}

// Not identical: 2 words differ (the epilogue restores x25 before x24/x23; the original the other way round, a post-RA
// schedule). Kept because it is the only function here that builds a TUnk_E59930 inline, so it emits the table and
// the four inline destructors (fn_71009FD6C0, fn_71009FD760, fn_71009FD800, fn_71009FD870), all identical.
void TUnk_E59930::fn_71009FCD60(TUnk_A047E0List& io_list, AkReal32 in_fVolume, AkReal32 in_fA, AkReal32 in_fB) {
    TUnk_E59930* pCurrent = ForCurrent();
    TUnk_E59930* pActive = ForActive();
    pCurrent->m_listsB.fn_7100A047E0(io_list, pActive->m_listsA.m_listB, in_fVolume, in_fA, in_fB);
}

void fn_71009FD6B0() {}

void fn_71009FDE00() {}

void TUnk_9FA300::fn_71009FD5A0(TUnk_9FD5A0Item* out_pItems, AkUInt32 in_uUnused) {
    for (AkInt32 i = 0; i < static_cast<AkInt32>(m_fxContexts.m_length); ++i) {
        out_pItems[i].m_uID = m_fxContexts.m_items[i].fn_7100A126A0();
        out_pItems[i].m_pParam = m_fxContexts.m_items[i].m_pParam;
        out_pItems[i].m_uReserved = 0;
    }
}

void TUnk_9FA300::fn_71009FD4A0(bool in_bPause) {
    if (m_pPath) {
        if (in_bPause) {
            g_pTickedArray->fn_7100A56320(m_pPath);
        } else {
            g_pTickedArray->fn_7100A56370(m_pPath);
        }
    }
}

AkUInt64 TUnk_9FA300::fn_71009FD660() const {
    return 0x0103FFFA47FFFFFFull;
}

void TUnk_9FA300::fn_7100A45200(AkReal32 in_fDistance, TUnk_9DA4A0* in_pAttenuation) {}

AkUInt32 TUnk_E58FB0::fn_7100A083C0() {
    return 0;
}

AkUInt32 TUnk_E58FB0::fn_7100A083D0() {
    return 4;
}

// Empty: a tail call of TUnk_E59980's (never an alias: that destructor is another file's, see the constructor's note in
// the header).
TUnk_E59408::~TUnk_E59408() {}

TUnk_E59408* TUnk_E59408::fn_71009F8180() {
    return AkNew(2, TUnk_E59408());
}

void TUnk_E59980::fn_7100A4CB80(AkNodeObjectKey in_id) {
    TUnk_A4BE10** ppChild;
    if (in_id.m_bIsBus) {
        ppChild = m_busChildren.Exists(in_id.m_id);
    } else {
        ppChild = m_children.Exists(in_id.m_id);
    }
    if (ppChild) {
        fn_7100A4CB70(*ppChild);
    }
}

AkUInt32 TUnk_E59980::fn_7100A029A0() {
    return m_children.m_length + m_busChildren.m_length;
}

void TUnk_E59980::fn_7100A10380(AkUInt32 in_index, const TUnk_A70410* in_pGameObj) {
    fn_7100A9A5E0(m_key, in_index, in_pGameObj);
}

void TUnk_E59980::fn_7100A4C490(TUnk_A4BE10* in_pParent) {}

void TUnk_E59980::fn_7100976BA0(bool in_bFlag, TUnk_A70410* in_pGameObj) {
    fn_7100A9A040(m_key, in_bFlag, in_pGameObj);
}

void TUnk_E59980::fn_7100976CE0(AkUInt32 in_uValue, bool in_bFlag, TUnk_A70410* in_pGameObj) {
    fn_7100A9A140(m_key, in_uValue, in_bFlag, in_pGameObj);
}

void TUnk_E59980::fn_7100976E20(TUnk_A70410* in_pGameObj) {
    fn_7100A9A240(m_key, in_pGameObj);
}

// As TUnk_E5C258's slot 49, but the bus keeps a game object's entry for property 4 only (the global one otherwise).
void TUnk_E59980::fn_7100A49250(AkUInt32 in_propID, TUnk_A70410* in_pGameObj, AkUInt32 in_eValueMeaning,
                                AkReal32 in_fTargetValue, AkUInt32 in_eFadeCurve, AkInt32 in_transitionTime) {
    TUnk_A6C680* pEntry = fn_7100A4E110(in_propID == 4 ? in_pGameObj : NULL, true);
    if (pEntry) {
        fn_7100A4D400(pEntry, in_propID, in_fTargetValue, in_eValueMeaning, in_eFadeCurve, in_transitionTime);
    }
}

void TUnk_E59980::fn_7100A51460(TUnk_A70410* in_pGameObj, AkUInt32 in_eFadeCurve, AkInt32 in_transitionTime) {
    TUnk_A4BE10::fn_7100A51460(in_pGameObj, in_eFadeCurve, in_transitionTime);
}

void TUnk_E59980::fn_7100A49450(AkUInt32 in_eFadeCurve, AkInt32 in_transitionTime) {
    fn_7100A51460(NULL, in_eFadeCurve, in_transitionTime);
}

TUnk_E59980* TUnk_E59980::fn_71009FE520() {
    return AkNew(2, TUnk_E59980());
}

void TUnk_E59980::fn_7100976840(AkUInt32 in_id, TUnk_A70410* in_pGameObj, AkReal32 in_fValue) {
    if (m_pOutputBus) {
        fn_7100A9A340(m_key, in_id, in_fValue);
    }
}

void TUnk_E59980::fn_7100A4F200(AkUInt32 in_id, AkNodeParamTarget* io_pTarget, AkReal32 in_fValue,
                                AkReal32 in_fDelta) {
    if (in_id == 0x1D) {
        m_bBit4 = 1;
    } else if (in_id == 0x1B || in_id == 0x1C) {
        m_bBit5 = 1;
    } else {
        TUnk_A4BE10::fn_7100A4F200(in_id, io_pTarget, in_fValue, in_fDelta);
    }
}

void TUnk_E59980::fn_7100A4F2E0(bool in_bFlag, AkUInt32 in_uValue) {
    if (in_uValue == 0x1D) {
        m_bBit4 = 1;
    } else if (in_uValue == 0x1B || in_uValue == 0x1C) {
        m_bBit5 = 1;
    }
    TUnk_A4BE10::fn_7100A4F2E0(in_bFlag, in_uValue);
}

void TUnk_E59980::fn_7100A4F380(bool in_bFlag, const AkUInt64& in_uMask) {
    if (in_uMask & (1ull << 0x1D)) {
        m_bBit4 = 1;
    }
    if (in_uMask & ((1ull << 0x1B) | (1ull << 0x1C))) {
        m_bBit5 = 1;
    }
    TUnk_A4BE10::fn_7100A4F380(in_bFlag, in_uMask);
}

void TUnk_E59980::fn_7100A4AF80(AkUInt16 in_uMax) {
    if (m_pChildData) {
        m_pChildData->m_uMaxInstances = in_uMax;
    }
    m_uMaxInstances = in_uMax;
}

bool TUnk_E59980::fn_71009FE770() const {
    return !m_pOutputBus;
}

bool TUnk_E59980::fn_7100A52050(AkUInt16 in_uForwardFlags) {
    bool bResult = fn_7100A520F0(true);
    if (m_pOutputBus) {
        bResult &= m_pOutputBus->fn_7100A52050(1);
    }
    return bResult;
}

void TUnk_E59980::fn_7100A52140(AkUInt16 in_uForwardFlags) {
    fn_7100A52220(true);
    if (m_pOutputBus) {
        m_pOutputBus->fn_7100A52140(1);
    }
}

AKRESULT TUnk_E59980::fn_7100A4A540(AkUInt8*& io_pData, AkUInt32& io_ulDataSize, bool in_bFlag) {
    AKRESULT eResult = m_childList.fn_7100A0B320(io_pData, io_ulDataSize);
    m_props.m_uMask |= 0x0003000000000000ull;
    return eResult;
}

// Slot 75: the effect entries (index, id, flag) after their count; entries without an id are skipped. Marks mask bit
// 54 whatever the result.
AKRESULT TUnk_E59980::fn_7100A4A720(AkUInt8*& io_pData, AkUInt32& io_ulDataSize) {
    AKRESULT eResult = AK_Success;
    AkUInt8 uNumFx = AK::ReadBankData<AkUInt8>(io_pData);
    if (uNumFx) {
        eResult = fn_7100A4D780(uNumFx, 0);
        if (eResult == AK_Success) {
            for (AkUInt32 i = 0; i < uNumFx; ++i) {
                AkUInt8 uIndex = AK::ReadBankData<AkUInt8>(io_pData);
                AkUInt32 id = AK::ReadBankData<AkUInt32>(io_pData);
                AkUInt8 uFlag = AK::ReadBankData<AkUInt8>(io_pData);
                if (id) {
                    eResult = fn_7100A4D850(uIndex, id, uFlag != 0, 0);
                    if (eResult != AK_Success) {
                        break;
                    }
                }
            }
        }
    }
    m_props.m_uMask |= 0x0040000000000000ull;
    return eResult;
}

bool TUnk_E59980::fn_7100977330(AkNodeActionParams& io_params) {
    bool bPlayingFound = false;
    // Tested here, not through AkNodeChildData::IsInUse: that member's form loads both counts up front.
    if (m_pChildData && (m_pChildData->m_iActiveCount > 0 || m_pChildData->m_iUserCount > 0)) {
        io_params.m_bIsFromBus = true;
        // From the last child: a child may leave the array while it runs.
        AkUInt32 uIndex = m_children.m_length;
        while (uIndex > 0) {
            if (m_children[--uIndex]->fn_7100977330(io_params)) {
                bPlayingFound = true;
            }
            uIndex = AkMin(uIndex, m_children.m_length);
        }
        uIndex = m_busChildren.m_length;
        while (uIndex > 0) {
            if (m_busChildren[--uIndex]->fn_7100977330(io_params)) {
                bPlayingFound = true;
            }
            uIndex = AkMin(uIndex, m_busChildren.m_length);
        }
    }
    return bPlayingFound;
}

AkReal32 TUnk_E59980::fn_71009FE9E0(AkUInt32 in_uList) {
    AkStatePoolList<TUnk_E59980KeyedFade>& fades = in_uList == 0 ? m_fadesA : m_fadesB;
    AkReal32 fSum = 0.0f;
    for (AkStatePoolList<TUnk_E59980KeyedFade>::ListItem* pItem = fades.m_pFirst; pItem; pItem = pItem->pNextItem) {
        fSum += pItem->Item.m_fade.m_fValue;
    }
    return fSum > m_fMinVolumeDB ? fSum : m_fMinVolumeDB;
}

void TUnk_E59980::fn_7100A00A50() {}

void TUnk_E59980::fn_7100A00A60(AkUInt32 in_uKey) {
    TUnk_E5A348* pFadeA = NULL;
    for (AkStatePoolList<TUnk_E59980KeyedFade>::ListItem* pItem = m_fadesA.m_pFirst; pItem; pItem = pItem->pNextItem) {
        if (pItem->Item.m_uKey == in_uKey) {
            pFadeA = &pItem->Item.m_fade;
            break;
        }
    }
    if (pFadeA) {
        pFadeA->m_bActive = false;
        if (g_pTransitionManager) {
            if (pFadeA->m_pTransition) {
                g_pTransitionManager->fn_7100A91FA0(pFadeA->m_pTransition, 0, pFadeA->m_fValue, 0, 4, 1);
            } else {
                pFadeA->fn_7100A43E80(0, pFadeA->m_fValue, true);
            }
        }
    }
    TUnk_E5A348* pFadeB = NULL;
    for (AkStatePoolList<TUnk_E59980KeyedFade>::ListItem* pItem = m_fadesB.m_pFirst; pItem; pItem = pItem->pNextItem) {
        if (pItem->Item.m_uKey == in_uKey) {
            pFadeB = &pItem->Item.m_fade;
            break;
        }
    }
    if (pFadeB) {
        pFadeB->m_bActive = false;
        if (g_pTransitionManager) {
            if (pFadeB->m_pTransition) {
                g_pTransitionManager->fn_7100A91FA0(pFadeB->m_pTransition, 4, pFadeB->m_fValue, 0, 4, 1);
            } else {
                pFadeB->fn_7100A43E80(4, pFadeB->m_fValue, true);
            }
        }
    }
}

void TUnk_E59980::fn_7100A00BC0() {
    for (AkStatePoolList<TUnk_E59980Entry>::ListItem* pItem = m_entries.m_pFirst; pItem; pItem = pItem->pNextItem) {
        AkIndexablePtr<TUnk_A1F340> pTarget;
        pTarget.Attach(g_pIndex->m_items[1].fn_71009E04C0<TUnk_A1F340>(pItem->Item.m_uBusID));
        if (pTarget) {
            TUnk_E59980* pBus = static_cast<TUnk_E59980*>(static_cast<TUnk_A1F340*>(pTarget));
            switch (m_uState) {
            case 0:
                pBus->fn_7100A00900(m_key, pItem->Item.m_iTimeB, pItem->Item.m_eCurve, pItem->Item.m_uList);
                break;
            case 1:
                pBus->fn_7100A006E0(m_key, pItem->Item.m_fTargetValue, pItem->Item.m_iTimeA, pItem->Item.m_eCurve,
                                    pItem->Item.m_uList);
                break;
            case 2:
                pBus->fn_7100A00A60(m_key);
                break;
            }
        }
    }
}

void TUnk_E59980::fn_7100A01190() {
    if (m_uState == 2) {
        m_uState = 0;
        fn_7100A00BC0();
    }
}

AKRESULT TUnk_E59980::fn_7100A4ACF0(TUnk_A4ACF0Params& io_params, bool in_bNewInstance, bool in_bSwitchingBus) {
    AKRESULT eResult = AK_Success;
    if (in_bNewInstance) {
        eResult = fn_7100A52D80(true, io_params.m_pFromNode);
    }
    if (!in_bSwitchingBus && !io_params.m_bMaxConsidered) {
        fn_7100A522A0(io_params, in_bNewInstance);
        io_params.m_bMaxConsidered = m_bStateBit9;
    }
    if (m_pOutputBus) {
        io_params.m_pFromNode = this;
        AKRESULT eBusResult = m_pOutputBus->fn_7100A4ACF0(io_params, in_bNewInstance, in_bSwitchingBus);
        if (eBusResult == AK_MustBeVirtualized) {
            if (eResult == AK_Success) {
                eResult = AK_MustBeVirtualized;
            }
        } else if (eBusResult != AK_Success) {
            eResult = eBusResult;
        }
    }
    if (m_pChildData && m_pChildData->m_iActiveCount == 1) {
        m_uState = 1;
        fn_7100A00BC0();
    }
    return eResult;
}

AKRESULT TUnk_E59980::fn_7100A00DC0() {
    TUnk_E5A180* pAction = AkNew(1, TUnk_E5A180(0x1820));
    if (!pAction) {
        return AK_Fail;
    }
    AKRESULT eResult = AK_Fail;
    if (pAction->fn_71009E5D80(0x3A, m_uReserved, 0, 0) == AK_Success) {
        AkNodeObjectKey key;
        key.m_id = m_key;
        key.m_bIsBus = true;
        pAction->fn_71009E5AB0(key);
        AkActionPending* pPending = AkNew(0, AkActionPending(0));
        if (pPending) {
            pPending->m_pAction = pAction;
            g_pAudioMgr->fn_71009DF360(pPending, 0, false);
            eResult = AK_Success;
        }
    }
    pAction->Release();
    return eResult;
}

void TUnk_E59980::fn_7100A4AE90(TUnk_A4ACF0Params& io_params) {
    fn_7100A52EC0(true, io_params.m_pFromNode);
    fn_7100A52470();
    if (m_pOutputBus) {
        io_params.m_pFromNode = this;
        m_pOutputBus->fn_7100A4AE90(io_params);
    }
    if (m_pChildData && m_pChildData->m_iActiveCount != 0) {
        return;
    }
    if (m_uReserved != 0 && m_entries.m_ulNumListItems != 0) {
        if (fn_7100A00DC0() == AK_Success) {
            m_uState = 2;
        } else {
            m_uState = 0;
        }
    } else {
        m_uState = 0;
    }
    fn_7100A00BC0();
}

bool TUnk_E59980::fn_7100A01160(TUnk_A4BE10* in_pBus) {
    for (TUnk_A4BE10* pBus = this; pBus; pBus = pBus->m_pOutputBus) {
        if (pBus == in_pBus) {
            return true;
        }
    }
    return false;
}

void TUnk_E59980::fn_7100A01540() {
    AkAutoLock<CAkLock> lock(s_lock);
    if (!m_bPending) {
        if (s_pendingBuses.AddLast(this)) {
            m_bPending = 1;
            if (s_bBGMMuted) {
                TUnk_A43A80Arg item;
                item.m_pBus = this;
                item.m_eKind = 0x71;
                fn_7100976540(0.0f, &item, true);
            }
        }
    }
}

bool TUnk_E59980::fn_7100A01D20(AkUInt32 in_id, AkNodeArray<AkUInt32>& io_ids) {
    for (TUnk_A4BE10* pBus = this; pBus; pBus = pBus->m_pOutputBus) {
        if (pBus->fn_7100A88260(in_id, io_ids)) {
            return true;
        }
    }
    return false;
}

void TUnk_E59980::fn_7100A011B0(AkChannelConfig in_channelConfig) {
    AkChannelConfig oldConfig = m_channelConfig;
    if (in_channelConfig.eConfigType == 1) {
        AkUInt32 uChannelMask = in_channelConfig.uChannelMask & 0x3FF3F;
        m_channelConfig = AkChannelConfig(GetNumNonZeroBits(uChannelMask), uChannelMask);
    } else {
        m_channelConfig = in_channelConfig;
    }
    if (!(oldConfig == m_channelConfig)) {
        fn_7100A9A6D0(m_key);
    }
}

AKRESULT TUnk_E59980::fn_71009FFFE0(TUnk_A4BE10* in_pChild) {
    AkUInt32 uType = in_pChild->fn_7100A083C0();
    if (in_pChild->m_pOutputBus) {
        return AK_ChildAlreadyHasAParent;
    }
    AkUInt32 key = in_pChild->m_key;
    if (uType != 4) {
        return m_children.Exists(key) ? AK_AlreadyConnected : AK_Success;
    } else {
        if (m_busChildren.Exists(key)) {
            return AK_AlreadyConnected;
        }
        return m_key == key ? AK_CannotAddItseflAsAChild : AK_Success;
    }
}

AKRESULT TUnk_E59980::fn_7100A4CB50(TUnk_A4BE10* in_pChild) {
    TUnk_A4BE10* pOldBus = in_pChild->m_pOutputBus;
    if (pOldBus) {
        if (pOldBus == this) {
            return AK_Success;
        }
        pOldBus->fn_7100A4CB70(in_pChild);
    }
    AKRESULT eResult = fn_71009FFFE0(in_pChild);
    if (eResult != AK_Success) {
        return eResult;
    }
    AkUInt32 uType = in_pChild->fn_7100A083C0();
    AkUInt32 uKey = in_pChild->m_key;
    TUnk_A4BE10** ppSlot;
    if (uType != 4) {
        bool bUnused;
        ppSlot = m_children.fn_71009780C0(uKey, bUnused);
    } else {
        bool bUnused;
        ppSlot = m_busChildren.fn_71009780C0(uKey, bUnused);
    }
    if (!ppSlot) {
        return AK_InsufficientMemory;
    }
    *ppSlot = in_pChild;
    in_pChild->fn_7100A4C530(this);
    AddRef();
    return AK_Success;
}

void TUnk_E59980::fn_7100A4CB70(TUnk_A4BE10* in_pChild) {
    if (in_pChild->m_pOutputBus == this) {
        in_pChild->fn_7100A4C530(NULL);
        if (in_pChild->fn_7100A083C0() == 4) {
            m_busChildren.Unset(in_pChild->m_key);
        } else {
            m_children.Unset(in_pChild->m_key);
        }
        fn_7100A4CBA0(in_pChild);
        Release();
    }
}

TUnk_A0B8D0* TUnk_E59980::fn_7100A4A9F0(const void* in_pGameObj) {
    return m_childIndex.fn_7100A6D000(in_pGameObj);
}

void TUnk_E59980::fn_7100A492F0(TUnk_A70410* in_pGameObj, AkUInt32 in_eFadeCurve, AkInt32 in_transitionTime) {
    if (in_pGameObj) {
        return;
    }
    TUnk_A6C680* pEntry = fn_7100A4E110(in_pGameObj, true);
    if (pEntry) {
        fn_7100A4D670(pEntry, 0.0f, in_eFadeCurve, in_transitionTime);
    }
}

// Slot 64: entry in_uIndex's plug-in parameters for in_pGameObj (the reference moves into out_result) with the
// root's slot value for it; an empty result when there is none (as the root's slot 66 finds the entry).
TUnk_A4BE10* TUnk_E59980::fn_7100A4AA70(AkUInt32 in_uIndex, TUnk_A4AA70Result& out_result,
                                         TUnk_A70410* in_pGameObj) {
    TUnk_A0B8D0Entry* pEntry = m_childIndex.fn_7100A6D080(in_uIndex, in_pGameObj);
    AkIndexablePtr<TUnk_E5A620> pParams = pEntry ? pEntry->fn_7100A0B060() : AkIndexablePtr<TUnk_E5A620>();
    if (pParams) {
        TUnk_A1F340* pOld = out_result.m_pObject;
        out_result.m_pObject = pParams.Detach();
        if (pOld) {
            pOld->Release();
        }
        out_result.m_uValue = fn_7100A51290(in_uIndex, in_pGameObj);
    } else {
        TUnk_A1F340* pOld = out_result.m_pObject;
        out_result.m_pObject = 0;
        if (pOld) {
            pOld->Release();
        }
        out_result.m_uValue = 0;
    }
    return this;
}

// Slot 66: the id at in_uDataIndex of the media ids of the plug-in parameters that entry in_uIndex names for
// in_pGameObj, -1 when there is none (as the root's slot 64 finds the entry; role from the body).
void TUnk_E59980::fn_7100A4ABE0(AkUInt32 in_uIndex, AkUInt32 in_uDataIndex, AkUInt32& out_uDataID,
                                const void* in_pGameObj) {
    out_uDataID = (AkUInt32)-1;
    TUnk_A0B8D0Entry* pEntry = m_childIndex.fn_7100A6D080(in_uIndex, in_pGameObj);
    if (pEntry) {
        AkIndexablePtr<TUnk_E5A620> pParams = pEntry->fn_7100A0B060();
        if (pParams) {
            out_uDataID =
                in_uDataIndex < pParams->m_mediaIDs.m_length ? pParams->m_mediaIDs.m_items[in_uDataIndex] : (AkUInt32)-1;
        }
    }
}

AkUInt32 TUnk_E59980::fn_7100A02220() {
    AkUInt32* pValue = m_props.FindProp<AkUInt32>(0x3E);
    return pValue ? *pValue : 0;
}

void TUnk_E59980::fn_7100A02280(AkReal32& io_fValue) {
    AkReal32* pMin = m_props.FindProp<AkReal32>(0x3F);
    AkReal32 fMin = pMin ? *pMin : 0.0f;
    AkReal32* pMax = m_props.FindProp<AkReal32>(0x40);
    AkReal32 fMax = pMax ? *pMax : 100.0f;
    io_fValue = io_fValue < fMin ? fMin : (io_fValue > fMax ? fMax : io_fValue);
}

void TUnk_E59980::fn_7100A02340() {
    if (!s_bBGMMuted) {
        s_bBGMMuted = true;
        AkAutoLock<CAkLock> lock(s_lock);
        for (AkUInt32 i = 0; i < s_pendingBuses.m_length; ++i) {
            TUnk_E59980* pBus = s_pendingBuses.m_items[i];
            TUnk_A43A80Arg item;
            item.m_pBus = pBus;
            item.m_eKind = 0x71;
            pBus->fn_7100976540(0.0f, &item, true);
        }
        if (g_initSettings.BGMCallback) {
            g_initSettings.BGMCallback(s_bBGMMuted, g_initSettings.BGMCallbackCookie);
        }
    }
}

void TUnk_E59980::fn_7100A02420() {
    if (s_bBGMMuted) {
        s_bBGMMuted = false;
        AkAutoLock<CAkLock> lock(s_lock);
        for (AkUInt32 i = 0; i < s_pendingBuses.m_length; ++i) {
            TUnk_E59980* pBus = s_pendingBuses.m_items[i];
            TUnk_A43A80Arg item;
            item.m_pBus = pBus;
            item.m_eKind = 0x71;
            AkReal32 fMuteRatio = 1.0f;
            TUnk_A6C680* pGlobal = pBus->m_childIndex.m_pTarget;
            if (pGlobal) {
                TUnk_A6C680Value* pValue = pGlobal->m_values.FindProp(7);
                if (pValue) {
                    fMuteRatio = pValue->m_fValue;
                }
            }
            pBus->fn_7100976540(fMuteRatio, &item, true);
        }
        if (g_initSettings.BGMCallback) {
            g_initSettings.BGMCallback(s_bBGMMuted, g_initSettings.BGMCallbackCookie);
        }
    }
}

AkUInt32 TUnk_E59408::fn_7100A083C0() {
    return 4;
}

AkUInt32 TUnk_E59408::fn_7100A083D0() {
    return 2;
}

AkNodeArray<TUnk_E59980*> TUnk_E59980::s_pendingBuses;
AkNodeArray<TUnk_E59980*> TUnk_E59980::s_buses;
bool TUnk_E59980::s_bBGMMuted;
bool TUnk_E59980::s_bBusesListed;
CAkLock TUnk_E59980::s_lock;

TUnk_E59980::TUnk_E59980()
    : m_uReserved(0), m_channelConfig(), m_fMinVolumeDB(-96.3f), m_iBusId(-1), m_uState(0), m_bBit3(0), m_bBit4(1), m_bBit5(1), m_bPending(0) {
    // The property bits this node class takes (cf. TUnk_9FA300's fn_71009FD660).
    m_props.m_uMask |= 0x0103FFF807FF1F00ull;
}

void TUnk_E59980::fn_71009FE0A0() {
    AkAutoLock<CAkLock> lock(s_lock);
    if (m_bPending) {
        s_pendingBuses.RemoveSwap(this);
        m_bPending = 0;
        TUnk_A43A80Arg item;
        item.m_pBus = this;
        item.m_eKind = 0x71;
        AkReal32 fMuteRatio = 1.0f;
        TUnk_A6C680* pGlobal = m_childIndex.m_pTarget;
        if (pGlobal) {
            TUnk_A6C680Value* pValue = pGlobal->m_values.FindProp(7);
            if (pValue) {
                fMuteRatio = pValue->m_fValue;
            }
        }
        fn_7100976540(fMuteRatio, &item, true);
        if (s_pendingBuses.m_length == 0) {
            s_pendingBuses.term();
        }
    }
}

TUnk_E59980::~TUnk_E59980() {
    fn_71009FE0A0();
    for (AkStatePoolList<TUnk_E59980KeyedFade>::ListItem* pItem = m_fadesA.m_pFirst; pItem; pItem = pItem->pNextItem) {
        pItem->Item.m_fade.fn_7100A08430();
    }
    m_fadesA.Term();
    for (AkStatePoolList<TUnk_E59980KeyedFade>::ListItem* pItem = m_fadesB.m_pFirst; pItem; pItem = pItem->pNextItem) {
        pItem->Item.m_fade.fn_7100A08430();
    }
    m_fadesB.Term();
    m_entries.Term();
    TUnk_A1F540 lock;
    if (s_buses.Remove(this) == AK_Success && s_buses.m_length == 0) {
        s_buses.term();
        s_bBusesListed = false;
        fn_71009F3A30();
    }
}

void TUnk_E59980::fn_7100A02540(AkInt32 in_iBusId) {
    if (m_iBusId != in_iBusId) {
        m_iBusId = in_iBusId;
        for (AkUInt32 i = 0; i < m_busChildren.m_length; ++i) {
            static_cast<TUnk_E59980*>(m_busChildren.m_items[i])->fn_7100A02540(in_iBusId);
        }
    }
    if (!m_pOutputBus) {
        fn_7100A9A6F0(true);
    }
}

void TUnk_E59980::fn_7100A025E0(AkInt32 in_iOldId, AkInt32 in_iNewId) {
    for (TUnk_E59980** ppBus = s_buses.Begin(); ppBus != s_buses.End(); ++ppBus) {
        if ((*ppBus)->ResolveBusId() == in_iOldId) {
            (*ppBus)->fn_7100A02540(in_iNewId);
        }
    }
}
