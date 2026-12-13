#include "unit_71009F7060.h"
#include "unit_7100A54B80.h"
#include "unit_71009F6DB0.h"
#include "unit_7100A6FA10.h"
#include "unit_71009CF7B0.h"
#include "unit_71009F3A30.h"
#include "unit_7100A987D0.h"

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

AkUInt32 TUnk_E58FB0::fn_71009F7400() {
    return 0;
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

void TUnk_9FA300::fn_71009FA300() {
    m_pVoiceTracker = TUnk_E5DE88::fn_7100A70160(this);
}

void TUnk_9FA300::fn_7100A46000(TUnk_A55350* io_pTarget) {
    io_pTarget->fn_7100A55350(m_pNode->m_key);
}

void TUnk_9FA300::fn_7100A44420(TUnk_9FA500Record* io_pRecord, bool in_bFlag) {
    io_pRecord->m_pGameObj = m_pGameObj;
    io_pRecord->m_eKind = in_bFlag ? 1 : 2;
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
    return m_pGameObj->m_pPositions->m_eMultiPositionType;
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

AKRESULT TUnk_9FA300::fn_71009FAD10(AkUInt32 in_uIndex, TUnk_9FAD10Out& out_rRecord) {
    TUnk_A70410Positions* pPositions = m_pGameObj->m_pPositions;
    if (in_uIndex < pPositions->m_uNumPositions) {
        out_rRecord = pPositions->m_pEmitters[in_uIndex].m_transform;
        return AK_Success;
    }
    return AK_Fail;
}

void TUnk_9FA300::fn_710097BCA0(bool in_bFlag, AkUInt32 in_uValue) {
    m_bCacheValid = false;
}

void TUnk_9FA300::fn_710097BCB0(bool in_bFlag, const AkUInt64& in_uMask) {
    m_bCacheValid = false;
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

AkUInt32 TUnk_E59980::fn_7100A029A0() {
    return m_children.m_length + m_busChildren.m_length;
}

void TUnk_E59980::fn_7100A10380(AkUInt8 in_index, const void* in_pUnused) {
    fn_7100A9A5E0(m_key, in_index, in_pUnused);
}

void TUnk_E59980::fn_7100A4C490() {}

void TUnk_E59980::fn_7100976BA0(bool in_bFlag, TUnk_A70410* in_pGameObj) {
    fn_7100A9A040(m_key, in_bFlag, in_pGameObj);
}

void TUnk_E59980::fn_7100976CE0(AkUInt32 in_uValue, bool in_bFlag, TUnk_A70410* in_pGameObj) {
    fn_7100A9A140(m_key, in_uValue, in_bFlag, in_pGameObj);
}

void TUnk_E59980::fn_7100976E20(TUnk_A70410* in_pGameObj) {
    fn_7100A9A240(m_key, in_pGameObj);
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

void TUnk_E59980::fn_7100A52140(bool in_bBoth) {
    fn_7100A52220(true);
    if (m_pOutputBus) {
        m_pOutputBus->fn_7100A52140(true);
    }
}

AKRESULT TUnk_E59980::fn_7100A4A540(AkUInt8*& io_pData, AkUInt32& io_ulDataSize, bool in_bFlag) {
    AKRESULT eResult = m_childList.fn_7100A0B320(io_pData, io_ulDataSize);
    m_props.m_uMask |= 0x0003000000000000ull;
    return eResult;
}

AkUInt32 TUnk_E59408::fn_7100A083C0() {
    return 4;
}

AkUInt32 TUnk_E59408::fn_7100A083D0() {
    return 2;
}

AkNodeArray<TUnk_E59980*> TUnk_E59980::s_pendingBuses;
AkNodeArray<TUnk_E59980*> TUnk_E59980::s_buses;
bool TUnk_E59980::s_bBusesListed;
CAkLock TUnk_E59980::s_lock;

TUnk_E59980::TUnk_E59980()
    : m_pReserved(0), m_fMinVolumeDB(-96.3f), m_iBusId(-1), m_uBits0(0), m_bBit4(1), m_bBit5(1), m_bPending(0) {
    // The property bits this node class takes (cf. TUnk_9FA300's fn_71009FD660).
    m_props.m_uMask |= 0x0103FFF807FF1F00ull;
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
