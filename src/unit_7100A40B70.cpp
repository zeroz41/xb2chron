#include "AkAudiolib/Common/AkHashTable.h"

#include "unit_7100979E10.h"
#include "unit_71009CF7B0.h"
#include "unit_7100A02D00.h"
#include "unit_7100A54B80.h"
#include "unit_7100A924E0.h"  // TUnk_1CBA30::fn_7100A94700
#include "unit_7100ABA820.h"  // TUnk_E5F870

TUnk_A40B70::TUnk_A40B70() {}

unsigned int TUnk_A40B70::fn_7100A40BA0() {
    fn_7100A2B210(&m_tableA, &g_pool6PluginAlloc, 0, 0xB0, 8);
    fn_7100A2B210(&m_tableB, &g_pool6PluginAlloc, 0, 0xB0, 8);
    fn_7100A2B210(&m_tableC, &g_pool6PluginAlloc, 0, 0xB0, 8);
    return AK_Success;
}

AkUInt32 g_uNextVoiceSerial = 1;

AkUInt32 fn_7100A41EA0() {
    if (++g_uNextVoiceSerial == 0) {
        g_uNextVoiceSerial = 1;
    }
    return g_uNextVoiceSerial;
}

void TUnk_E5BE80::fn_7100A43650() {
    m_uLoopCount = 1;
    fn_7100A21EE0(4, this);
}

void TUnk_E5BE80::fn_7100A44200() {}

void TUnk_E5BE80::fn_7100A44230(bool in_bFlag) {}

void TUnk_E5BE80::fn_7100A44240() {}

void TUnk_E5BE80::fn_7100A44250() {}

void TUnk_E5BE80::fn_7100A44260() {}

void TUnk_E5BE80::fn_7100A43E40(bool in_bFlag) {
    m_uSourceFlag = in_bFlag;
}

void TUnk_E5BE80::fn_7100A43E50(AkUInt32 in_uValue, bool in_bFlag) {
    if (m_pSourceNode) {
        m_pSourceNode->fn_7100AC9320(in_uValue, in_bFlag);
    }
}

void TUnk_E5BE80::fn_7100A43E70() {
    if (m_pSourceNode) {
        m_pSourceNode->fn_7100AC9420();
    }
}

void TUnk_E5BE80::fn_7100A44270(AkUInt32 in_eArg) {
    m_pSourceNode = NULL;
    if (in_eArg != 3) {
        TUnk_1CBA30::fn_7100A94700(this, 4, in_eArg, 0.0f);
    }
}

void TUnk_E5BE80::fn_7100A44290(AkReal32 in_fArg) {
    m_eSourceState = 3;
    TUnk_1CBA30::fn_7100A94700(this, 3, 0, in_fArg);
}

void TUnk_E5BE80::fn_7100A442B0() {
    m_eSourceState = 0;
}

void TUnk_E5BE80::fn_7100A442D0() {
    m_eSourceState = 1;
}

void TUnk_E5BE80::fn_7100A442F0() {
    m_eSourceState = 3;
}

void TUnk_E5BE80::fn_7100A44310() {
    m_eSourceState = 3;
}

void TUnk_A44420::fn_7100A44420(TUnk_9FA500Record* io_pRecord, bool in_bFlag) {
    TUnk_E5BE80* pVoice = GetVoice();
    io_pRecord->m_event = pVoice->m_event;
    io_pRecord->m_pNote = pVoice->m_pNote;
    io_pRecord->m_uTargetKey = m_rtpcKey.m_uTarget;
    io_pRecord->m_pGameObj = m_rtpcKey.m_pGameObj;
    io_pRecord->m_uSeekPosition = pVoice->m_uSeekPosition;
    io_pRecord->m_playingID = pVoice->m_playingID;
    io_pRecord->m_pVoice = pVoice;
    io_pRecord->m_eKind = pVoice->m_bKeepsKind ? (in_bFlag ? 1 : 2) : 0;
}

AKRESULT TUnk_E5BE80::fn_7100A45810() {
    return AK_NotImplemented;
}

void TUnk_E5BE80::fn_7100A45830() {
    if (m_pSourceNode) {
        m_pSourceNode->fn_7100AC9B20();
    }
}

void TUnk_E5BE80::fn_7100A45F40() {
    for (TUnk_1CBAC8** ppLimiter = m_limiters.m_pItems; ppLimiter != m_limiters.m_pItems + m_limiters.m_uLength;
         ++ppLimiter) {
        (*ppLimiter)->fn_7100A4B700(this);
        if (m_bCountedInLimiters) {
            (*ppLimiter)->m_uCountedVoices--;
        }
    }
    m_limiters.m_uLength = 0;
}

void TUnk_E5BE80::fn_7100A45FC0(TUnk_A55350* io_pTarget) {
    io_pTarget->fn_7100A55350(m_pNode->m_key);
    io_pTarget->fn_7100A55360(m_playingID);
}

void TUnk_A44420::fn_7100A46000(TUnk_A55350* io_pTarget) {
    io_pTarget->fn_7100A55350(m_pNode->m_key);
    io_pTarget->fn_7100A55360(GetVoice()->m_playingID);
}

TUnk_E5C0B0::~TUnk_E5C0B0() {}
