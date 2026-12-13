#include "unit_7100979E10.h"
#include "AK/SoundEngine/unit_710098CF00.h"  // TUnk_E56BF8

#include <new>

TUnk_E551D8::TUnk_E551D8() : m_count(0) {}

TUnk_E551D8::~TUnk_E551D8() {
    m_items.term();
}

TUnk_E551D8* TUnk_E551D8::fn_710097C3A0() {
    void* block = fn_710096C370(2, sizeof(TUnk_E551D8));
    if (!block) {
        return 0;
    }
    return new (block) TUnk_E551D8;
}

// Slot 91 (fn_710097CB00): whether child may be added (TUnk_E5B198::fn_71009F7340's check for this class): not past
// 0xFFFF children, only category 9, not while it has a parent, not when m_children already holds its key, not itself.
AKRESULT TUnk_E551D8::fn_71009F7340(TUnk_A4BE10* child) {
    AkUInt32 category = child->fn_7100A083D0();
    if (fn_71009771A0() >= 0xFFFF) {
        return AK_MaxReached;
    }
    if (category != 9) {
        return AK_NotCompatible;
    }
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

AkUInt32 TUnk_E551D8::fn_710097D390() {
    return m_items.m_items[0].m_uPosition;
}

AkUInt32 TUnk_E551D8::fn_710097D3A0() {
    return m_count - m_items.Last().m_uPosition;
}

AkUInt32 TUnk_E551D8::fn_710097D3C0() {
    return m_items.Last().m_uPosition - m_items.m_items[0].m_uPosition;
}

AkUInt32 TUnk_E551D8::fn_7100A083C0() {
    return 3;
}

AkUInt32 TUnk_E551D8::fn_7100A083D0() {
    return 10;
}

TUnk_E55600::TUnk_E55600() : m_pArguments(0), m_uArgumentCount(0), m_flag(true) {}

TUnk_E55600::~TUnk_E55600() {
    if (m_pArguments) {
        fn_710096C3B0(2, m_pArguments);
        m_pArguments = 0;
        m_uArgumentCount = 0;
    }
    m_contexts.term();
}

TUnk_E55600* TUnk_E55600::fn_710097DB10() {
    void* block = fn_710096C370(2, sizeof(TUnk_E55600));
    if (!block) {
        return 0;
    }
    return new (block) TUnk_E55600;
}

// Slot 58: forwards to the base slot unchanged.
void TUnk_E55600::fn_7100A485C0() {
    TUnk_E56158::fn_7100A485C0();
}

void TUnk_E55600::fn_7100A48740(AkUInt32 in_id, AkUInt8 in_value) {
    if (in_id == 0x3D) {
        m_aux.m_value = in_value;
        return;
    }
    TUnk_E56158::fn_7100A48740(in_id, in_value);
}

AkUInt32 TUnk_E55600::fn_7100A083C0() {
    return 3;
}

AkUInt32 TUnk_E55600::fn_7100A083D0() {
    return 12;
}

AkUInt32 TUnk_E54EB8::fn_710097AFB0() {
    return 1;
}

// A body that compiles to nothing: the original keeps the table stores an empty body would drop.
TUnk_E54EE0::~TUnk_E54EE0() {
    ;
}

void TUnk_E54EE0::fn_7100A425A0(bool in_bFlag) {
    if (m_pParent) {
        // A voice's parent is the track context that plays it (TUnk_E56BF8: fn_710098FE80 drops its rules and list
        // entries for the voice).
        static_cast<TUnk_E56BF8*>(m_pParent)->fn_710098FE80(this);
    }
    fn_7100974430();
    TUnk_E5BE80::fn_7100A425A0(in_bFlag);
}

AKRESULT TUnk_E54EE0::fn_7100A422C0() {
    fn_7100974420();
    return TUnk_E5BE80::fn_7100A422C0();
}

void TUnk_E54EE0::fn_7100A436B0(AkInt32 in_iTimeMs, bool in_bFlag) {}

void TUnk_E54EE0::fn_7100A43720(AkReal32 in_fRatio, bool in_bFlag) {}

void TUnk_E54EE0::fn_710097B6B0() {
    fn_7100A434F0(true);
}

void TUnk_E54EE0::fn_710097B6E0() {
    fn_7100A435C0();
    m_fLevel = 1.0f;
    fn_7100A43C40();
}

void TUnk_E54EE0::fn_710097B780() {}

void TUnk_E54EE0::fn_710097B7A0() {}

void TUnk_E54EE0::fn_710097B7C0(AkUInt32 in_uTime) {
    fn_710097B590(in_uTime);
}

void TUnk_E54EE0::fn_710097B7E0(AkUInt64 in_uKey, AkReal32 in_fValue) {
    // The key's value is read and not used (kept: the call stays in the original).
    fn_71009FAC30();
    TUnk_A43A80Arg arg;
    arg.m_uKey = in_uKey;
    arg.m_eKind = 0x76;
    fn_7100A43A80(&arg, in_fValue);
}

void TUnk_E54EE0::fn_710097B8A0(AkUInt32 in_paramID, AkReal32 in_fValue) {
    if (in_paramID == 0x21) {
        m_fRate = in_fValue;
        m_bCacheValid = false;
    }
}

void TUnk_E54EE0::fn_7100A43800(AkNodeParamTarget* io_pTarget, AkUInt32 in_paramID, AkUInt32 in_uArg2, AkReal32 in_fValue,
                                AkReal32 in_fArg) {
    if (in_paramID == 0x21) {
        fn_7100970940(false);
        return;
    }
    TUnk_E5BE80::fn_7100A43800(io_pTarget, in_paramID, in_uArg2, in_fValue, in_fArg);
}

AkUInt32 TUnk_E54EE0::fn_7100A099C0() {
    AkUInt32 uOffset = m_uPendingOffset;
    m_uPendingOffset = (AkUInt32)-1;
    return m_bNoPendingOffset ? (AkUInt32)-1 : uOffset;
}

AkUInt64 TUnk_E54EE0::fn_71009FD660() const {
    return 0x0103FFFA47FFFFFDull;
}

void TUnk_E54EE0::fn_710097BC70() {}

void TUnk_E54EE0::fn_710097BC80() {}

TUnk_E55A28::~TUnk_E55A28() {}

void TUnk_E55A28::fn_7100973B40() {
    ++m_uCount;
    if (m_bPending) {
        m_bPending = false;
        fn_7100973740();
    }
    TUnk_E565A0::fn_7100973B40();
    fn_7100973740();
}

void* TUnk_E55A28::fn_710097EED0() {
    return 0;
}

AkUInt32 TUnk_E55A28::fn_710097EEE0(AkUInt32 in_uValue) {
    if (m_pParent) {
        return m_pParent->fn_710097EEE0(in_uValue);
    }
    return in_uValue;
}
