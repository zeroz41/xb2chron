// Wwise spatial-audio code of unit_7100A96F30 with no symbols or RTTI: the game object's component of table
// 0x7100E5E978 and a capture file (table 0x7100E5E9C8). The names are not the original's.
#include "unit_7100A96F30.h"
#include "unit_71009F6DB0.h"  // TUnk_A70410
#include "unit_7100A64F90.h"  // TUnk_E5D3F0
#include "AK/SoundEngine/Common/IAkStreamMgr.h"  // g_pStreamMgr
#include "AK/SoundEngine/unit_7100B66060.h"  // TUnk_E614D0

void TUnk_E5E978::fn_7100A96F30() {
    m_records.RemoveAll();
    m_recordFlags.RemoveAll();
}

TUnk_E5E978::~TUnk_E5E978() {
    m_records.Term();
    m_recordFlags.Term();
}

void TUnk_E5E978::fn_7100A97E40(TUnk_E5E978Handler in_pHandler) {
    if (m_pHandler != in_pHandler) {
        m_pHandler = in_pHandler;
        if (m_pGameObj->m_pPositions) {
            m_pGameObj->m_pPositions->m_bFlag = 1;
        }
    }
}

AkUInt8 g_uRecordIncludeMask = 0x10;
AkUInt8 g_uRecordExcludeMask;

void fn_7100A97E70(AkUInt8 in_uIncludeMask, AkUInt8 in_uExcludeMask) {
    g_uRecordIncludeMask = in_uIncludeMask;
    g_uRecordExcludeMask = in_uExcludeMask;
}

TUnk_E5E9C8::TUnk_E5E9C8() : m_pStream(0) {}

TUnk_E5E9C8::~TUnk_E5E9C8() {
    if (m_pStream) {
        m_pStream->fn_7100B63610();
        m_pStream = 0;
    }
}

AKRESULT TUnk_E5E9C8::fn_7100A986A0(void* in_pHeader, AkUInt32 in_uHeaderSize) {
    if (!m_pStream) {
        return AK_Fail;
    }
    AKRESULT eResult = m_pStream->fn_7100B66B00(0, TUnk_MoveBegin);
    if (eResult == AK_Success) {
        AkUInt32 uWritten;
        eResult = m_pStream->fn_7100B67220(in_pHeader, in_uHeaderSize, true, 100, 0.0f, uWritten);
    }
    m_pStream->fn_7100B63610();
    m_pStream = 0;
    return eResult;
}

AKRESULT TUnk_E5E9C8::fn_7100A98790(void* in_pData, AkUInt32 in_uSize) {
    AkUInt32 uWritten;
    return m_pStream->fn_7100B67220(in_pData, in_uSize, true, 100, 0.0f, uWritten);
}

AKRESULT TUnk_E5E9C8::fn_7100A98750(void* in_pData, AkUInt32 in_uSize) {
    AkUInt32 uWritten;
    return m_pStream->fn_7100B67220(in_pData, in_uSize, true, 100, 0.0f, uWritten);
}
