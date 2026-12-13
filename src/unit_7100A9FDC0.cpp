#include "unit_7100A9FDC0.h"

#include <string.h>

#include "unit_710096A780.h"

// Wwise (Audiokinetic) code of unit_7100A9FDC0 with no symbols, no RTTI: a bit matrix, the plug-in contexts of the
// effect and mixer nodes, and mixing routines. The names are not the original's.

TUnk_A9FDF0::TUnk_A9FDF0() : m_uRows(0), m_uCols(0), m_pBits(0) {}

TUnk_A9FDF0::~TUnk_A9FDF0() {
    fn_7100A9FE40();
}

void TUnk_A9FDF0::fn_7100A9FE40() {
    if (m_pBits) {
        fn_710096C3B0(5, m_pBits);
        m_pBits = 0;
    }
    m_uRows = 0;
    m_uCols = 0;
}

AKRESULT TUnk_A9FDF0::fn_7100A9FE80(AkUInt32 in_uRows, AkUInt32 in_uCols) {
    if (in_uRows == 0 || in_uCols == 0) {
        return AK_InvalidParameter;
    }
    m_uRows = in_uRows;
    m_uCols = in_uCols;
    AkUInt32 uSize = SizeOf(in_uRows, in_uCols);
    m_pBits = static_cast<AkUInt32*>(fn_710096C370(5, uSize));
    if (!m_pBits) {
        return AK_InsufficientMemory;
    }
    memset(m_pBits, 0, uSize);
    return AK_Success;
}

void TUnk_A9FDF0::fn_7100A9FF00(AkUInt32 in_uRow, AkUInt32 in_uCol) {
    AkUInt32 uBit = in_uRow * m_uCols + in_uCol;
    AkUInt32 uWord = uBit / 32;
    m_pBits[uWord] |= 1 << (uBit % 32);
}

void TUnk_A9FDF0::fn_7100A9FF30() {
    memset(m_pBits, 0, SizeOf(m_uRows, m_uCols));
}

AKRESULT TUnk_A9FDF0::fn_7100A9FF60(AkUInt32 in_uRows, AkUInt32 in_uCols) {
    AkUInt32 uSize = SizeOf(in_uRows, in_uCols);
    AkUInt32* pBits = static_cast<AkUInt32*>(fn_710096C390(5, m_pBits, uSize));
    if (!pBits) {
        fn_7100A9FE40();
        return AK_InsufficientMemory;
    }
    memset(pBits, 0, uSize);
    m_uRows = in_uRows;
    m_uCols = in_uCols;
    m_pBits = pBits;
    return AK_Success;
}

TUnk_AA0020::~TUnk_AA0020() {
    term();
}

TUnk_E5ED38::TUnk_E5ED38(TUnk_AA0990* in_pOwner, AkUInt32 in_uID, TUnk_A2AB10* in_pTable)
    : m_pOwner(in_pOwner), m_pTable(in_pTable) {
    m_uID = in_uID;
}

TUnk_E5ED38::~TUnk_E5ED38() {}

void TUnk_E5EC78::fn_7100AA06B0(TUnk_AA06B0* in_pOwner, AkUInt32 in_uID) {
    m_pOwner = in_pOwner;
    m_uID = in_uID;
}

TUnk_E5EBB8::~TUnk_E5EBB8() {}

AK::IAkStreamMgr* TUnk_E5EBB8::fn_7100AA02E0() {
    return g_pStreamMgr;
}

bool TUnk_E5EBB8::fn_7100AA02F0() {
    return g_bOfflineRendering;
}

AKRESULT TUnk_E5EBB8::fn_7100AA0300(const char* in_pszError, AkUInt32 in_eErrorLevel) {
    return fn_71009D4340(in_pszError, in_eErrorLevel, 0, ~0ull, 0, false);
}

TUnk_A6C1C0* TUnk_E5EBB8::fn_7100AA0640() {
    return fn_7100A6C150();
}

TUnk_E5EC78::TUnk_E5EC78() : m_pOwner(0) {}

TUnk_E5EC78::~TUnk_E5EC78() {}

AkUInt16 TUnk_E5EC78::fn_7100AA06C0() {
    return 0;
}

AKRESULT TUnk_E5EC78::fn_7100AA06E0(AkUInt32& out_uOutputID, AkUInt32& out_uDevicePlugin) {
    return AK_NotCompatible;
}

AKRESULT TUnk_E5EC78::fn_7100AA06F0(void* in_pData, AkUInt32 in_uDataSize) {
    return AK_Fail;
}

bool TUnk_E5EC78::fn_7100AA0700() {
    return false;
}

AKRESULT TUnk_E5EC78::fn_7100AA0300(const char* in_pszError, AkUInt32 in_eErrorLevel) {
    return AK_Fail;
}

void TUnk_E5EC78::fn_7100AA07D0(void*& out_rpData, AkUInt32& out_rDataSize) {
    out_rpData = 0;
    out_rDataSize = 0;
}

AKRESULT TUnk_E5ED38::fn_7100AA06F0(void* in_pData, AkUInt32 in_uDataSize) {
    return AK_Fail;
}

bool TUnk_E5ED38::fn_7100AA0700() {
    return false;
}

AKRESULT TUnk_E5ED38::fn_7100AA0300(const char* in_pszError, AkUInt32 in_eErrorLevel) {
    return AK_Fail;
}

void fn_7100AA1930(void* in_pSrc, void* io_pDst, AkUInt32 in_uNumFrames, AkReal32 in_fGain, AkReal32 in_fStep) {
    fn_7100AA4260(in_pSrc, io_pDst, in_uNumFrames, in_fGain, in_fStep);
}

void fn_7100AA1950(AkAudioBuffer* in_pInput, AkAudioBuffer* in_pOutput, const AkRamp& in_gain,
                   AkReal32 in_fOneOverNumFrames) {
    fn_7100AA37A0(in_pInput, in_pOutput, in_gain, in_fOneOverNumFrames);
}

void fn_7100AA1B80(void* in_pArg0, void* in_pArg1, void* in_pArg2, void* in_pArg3, void* in_pArg4, AkUInt32 in_uArg5,
                   AkUInt32 in_uArg6) {
    fn_7100AA5F00(in_pArg0, in_pArg1, in_pArg2, in_pArg3, in_pArg4, in_uArg5, in_uArg6);
}
