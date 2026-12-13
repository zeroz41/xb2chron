#include "unit_71009743E0.h"
#include "unit_7100979E10.h"
#include "unit_71009CF7B0.h"

// Wwise (Audiokinetic) 2024.1 interactive music: the child/music context bases and the music node base
// (TUnk_E54108), plus the out-of-line copies of the node bases' inline members this unit emits. No symbols, RTTI or
// donor: names are placeholders.

TUnk_E54098::TUnk_E54098(TUnk_E565A0* in_pParent) : m_pParent(in_pParent) {}

TUnk_E54098::~TUnk_E54098() {}

void TUnk_E54098::fn_7100974420() {
    m_pParent->fn_7100973690(this);
}

void TUnk_E54098::fn_7100974430() {
    m_pParent->fn_71009736E0(this);
}

TUnk_E54108::TUnk_E54108()
    : m_bOwnProp48(0), m_bOwnProp49(0), m_bOwnTiming(0), m_bProp49Extra(0), m_pEntries(0) {}

TUnk_E54108::~TUnk_E54108() {
    releaseEntries();
}

void TUnk_E54108::fn_7100A4CC40() {}

void TUnk_E54108::fn_7100A4CC50() {}

void TUnk_E54108::fn_7100A48740(AkUInt32 in_id, AkUInt8 in_value) {
    TUnk_E5C258::fn_7100A48740(in_id, in_value);
}

void TUnk_E54108::fn_7100A4F200(AkUInt32 in_id, AkNodeParamTarget* io_pTarget, AkReal32 in_fValue,
                                AkReal32 in_fDelta) {
    if (in_id == 0x21) {
        fn_7100970940(false);
        return;
    }
    TUnk_E5C258::fn_7100A4F200(in_id, io_pTarget, in_fValue, in_fDelta);
}

void TUnk_E54108::fn_71009772E0(AkUInt32 in_id) {
    if (in_id == 0x21) {
        fn_7100970940(false);
    }
}

void TUnk_E54108::fn_7100A4F2E0(bool in_bFlag, AkUInt32 in_uValue) {
    fn_71009772F0(in_bFlag, in_uValue);
}

void TUnk_E54108::fn_7100A4F380(bool in_bFlag, const AkUInt64& in_uMask) {
    fn_7100977300(in_bFlag, in_uMask);
}

AkUInt32 TUnk_E54108::fn_7100A083C0() {
    return 3;
}

// The node bases' inline members, emitted in this unit.

AkUInt16 TUnk_E54528::fn_71009771A0() {
    return m_children.m_length;
}

void TUnk_E54428::fn_7100A08420() {
    fn_7100A1F340(this, 0);
}

AkNodeArray<TUnk_A13410Entry>* TUnk_E54470::fn_7100A12E20() {
    return m_pBlock ? &m_pBlock->m_entries : 0;
}

AkNodeArray<TUnk_A13410Entry>* TUnk_E54470::fn_7100A12E40() {
    return m_pBlock ? &m_pBlock->m_entries : 0;
}

bool TUnk_E54470::fn_7100A12E60() {
    return m_pBlock != 0;
}

TUnk_NodeStateBlock* TUnk_E54470::fn_7100A12E70() {
    return m_pBlock;
}

TUnk_NodeStateBlock* TUnk_E54470::fn_7100A12E80() {
    return m_pBlock;
}

void TUnk_A4BE10::fn_71009772E0(AkUInt32 in_id) {}

void TUnk_A4BE10::fn_71009772F0(bool in_bFlag, AkUInt32 in_uValue) {}

void TUnk_A4BE10::fn_7100977300(bool in_bFlag, const AkUInt64& in_uMask) {}

void TUnk_A4BE10::fn_7100977340(AkUInt32 in_uA, AkUInt32 in_uB) {}

TUnk_E54930::TUnk_E54930(TUnk_E565A0* in_pParent) : TUnk_E53FC0(in_pParent), m_pShared(0), m_uOffset(0) {}

TUnk_E54930::~TUnk_E54930() {}

void TUnk_E54930::fn_7100973B40() {
    TUnk_E53FC0::fn_7100973B40();
    if (!m_pParent && m_pShared) {
        m_pShared->fn_71009723C0();
    }
}

TUnk_A4BE10* fn_7100978260(const AkNodeObjectKey& in_key) {
    TUnk_A1F340* pItem;
    if (!in_key.m_bIsBus) {
        pItem = g_pIndex->m_items[0].GetPtrAndAddRef(in_key.m_id);
    } else {
        pItem = g_pIndex->m_items[1].GetPtrAndAddRef(in_key.m_id);
    }
    return static_cast<TUnk_A4BE10*>(pItem);
}

void TUnk_E54930::fn_71009785A0(TUnk_971F40* in_pShared) {
    m_pShared = in_pShared;
}

void TUnk_E54930::fn_71009785B0() {}

AkInt32 TUnk_E54930::fn_71009785C0() {
    AkUInt64 uFirst;
    AkUInt64 uSecond;
    fn_710098B800(&uFirst, &uSecond);
    return static_cast<AkInt32>(uSecond - uFirst);
}

AkUInt32 TUnk_E54930::fn_7100978600() {
    return 2;
}

AkUInt32 TUnk_E54930::fn_7100978610() {
    return 2;
}

void TUnk_E54930::fn_71009787E0(AkUInt32 in_uValue) {
    m_uValue = in_uValue;
}

void TUnk_E54930::fn_71009787F0() {
    if (!m_pParent) {
        m_pShared->fn_7100972460();
    }
    fn_7100973740();
}

AkUInt32 TUnk_E54930::fn_7100978830() {
    return 0;
}

bool TUnk_E54930::fn_7100978840(AkUInt32 in_key, AkUInt32 in_uA, AkUInt32 in_uB) {
    return false;
}

bool TUnk_E54930::fn_7100978850(AkUInt32 in_key, const TUnk_CtxBlock* in_pBlock) {
    return false;
}

TUnk_CtxValue* TUnk_E54930::fn_7100978860(AkUInt32 in_key) {
    return 0;
}

void TUnk_A4BE10::fn_7100A12F10() {
    fn_7100977340(0, 0);
}

AkUInt32 TUnk_A4BE10::fn_7100976490() {
    return 1;
}

bool TUnk_A4BE10::fn_7100977330(AkNodeActionParams& io_params) {
    return false;
}

AkUInt32 TUnk_A4BE10::fn_71009772D0(AkNodeActionParams& io_params) {
    return 0;
}

TUnk_A4BE10* TUnk_A4BE10::fn_7100975EB0() {
    return m_pParent;
}

void TUnk_A4BE10::fn_7100977110(AkUInt32 in_id, TUnk_A70410* in_pGameObj, AkReal32 in_fValue) {
    if (m_props.m_uMask & 0x0100FFF800000000ull) {
        fn_7100976840(in_id, in_pGameObj, in_fValue);
    }
}
