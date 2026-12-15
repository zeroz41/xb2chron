#include "unit_7100A9FDC0.h"
#include "unit_7100A276B0.h"  // TUnk_A29DC0

#include <string.h>

#include "unit_710096A780.h"
#include "unit_71009F6DB0.h"
#include "unit_71009F7060.h"  // TUnk_E59980 (TUnk_E5EE00::GetBus)
#include "AK/Tools/Common/AkMath.h"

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

TUnk_E5ED38::TUnk_E5ED38(TUnk_E5F358* in_pOwner, AkUInt32 in_uID, TUnk_A2AB10* in_pTable)
    : m_pOwner(in_pOwner), m_pTable(in_pTable) {
    m_uID = in_uID;
}

TUnk_E5ED38::~TUnk_E5ED38() {}

void TUnk_E5EC78::fn_7100AA06B0(TUnk_E5F870* in_pOwner, AkUInt32 in_uID) {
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

bool TUnk_E5EBB8::fn_7100AA0480(TUnk_9EB7D0* in_pSlot, AK::IAkPlugin* in_pPlugin) {
    for (TUnk_E5EBB8Media* it = m_media.Begin(); it != m_media.End(); ++it) {
        if (it->m_media.m_pSlot == in_pSlot && !it->m_media.fn_7100AA0320(in_pPlugin)) {
            return true;
        }
    }
    return false;
}

bool TUnk_E5EBB8::fn_7100AA0540(const AkUInt8* in_pData, AK::IAkPlugin* in_pPlugin, bool in_bRelocate) {
    for (TUnk_E5EBB8Media* it = m_media.Begin(); it != m_media.End(); ++it) {
        if (it->m_media.m_pData == in_pData && (!in_bRelocate || !it->m_media.fn_7100AA0320(in_pPlugin))) {
            return true;
        }
    }
    return false;
}

AKRESULT TUnk_E5EBB8::fn_7100AA0650(TUnk_E5A620* in_pFx, AkUInt32 in_uArg) {
    return in_pFx->fn_7100A0FC80(m_media, in_uArg);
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

AkUInt32 TUnk_E5EC78::fn_7100AA06D0() {
    return m_pOwner->m_pCtx->fn_71009FAC30();
}

void TUnk_E5EC78::fn_7100AA0720(AkUInt32 in_uIndex, AkUInt8*& out_rpData, AkUInt32& out_rDataSize) {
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

void TUnk_E5EC78::fn_7100AA07D0(void*& out_rpData, AkUInt32& out_rDataSize) {
    out_rpData = 0;
    out_rDataSize = 0;
}

AkReal32 TUnk_E5EC78::fn_7100AA07E0() {
    return AK::FastdBToLin(m_pOwner->m_fVolumeDB);
}

AKRESULT TUnk_E5EC78::fn_7100AA0890(AkChannelConfig& out_channelConfig) {
    out_channelConfig = AkChannelConfig();
    TUnk_A29DC0* pInput = m_pOwner->fn_7100AB81A0();
    if (!pInput) {
        return AK_Fail;
    }
    out_channelConfig = pInput->fn_7100A29DC0();
    return AK_Success;
}

AKRESULT TUnk_E5EC78::fn_7100AA08E0(AkUInt32& out_uValue, TUnk_ACE5D0Out& out_rRecord) {
    out_uValue = 0;
    TUnk_A29DC0* pInput = m_pOwner->fn_7100AB81A0();
    if (pInput && pInput->m_pTarget) {
        TUnk_A3FA40* pDevice = pInput->m_pTarget->m_output.fn_7100A3FA40();
        if (pDevice) {
            out_uValue = pDevice->m_uValue;
            out_rRecord = pDevice->GetRecord();
            return AK_Success;
        }
    }
    return AK_Fail;
}

TUnk_E601B8* TUnk_E5EC78::fn_7100AA0960() {
    return m_pOwner;
}

TUnk_E60148* TUnk_E5EC78::fn_7100AA0980() {
    return m_pOwner;
}

AkUInt16 TUnk_E5ED38::fn_7100AA06C0() {
    return m_pTable->fn_7100A2AB10();
}

AkUInt32 TUnk_E5ED38::fn_7100AA06D0() {
    return m_pOwner->m_pCtx->fn_71009FAC30();
}

TUnk_AA0A00* TUnk_E5ED38::fn_7100AA0D00() {
    return m_pOwner;
}

void TUnk_E5ED38::fn_7100AA0D20(TUnk_ABDE80Objects& io_objects) {
    m_pOwner->fn_7100ABDE80(m_uID, io_objects);
}

void fn_7100AA0D60() {}

TUnk_E5EE00::TUnk_E5EE00(TUnk_A70410* in_pGameObj, TUnk_A4BE10* in_pNode)
    : TUnk_9FA300(in_pGameObj, in_pNode), m_pLinked(0), m_pPrev(0) {
    m_pNextVoice = 0;
}

TUnk_E5EE00::~TUnk_E5EE00() {}

inline TUnk_E59980* TUnk_E5EE00::GetBus() const {
    return static_cast<TUnk_E59980*>(m_pNode);
}

AKRESULT TUnk_E5EE00::fn_7100A422C0() {
    if (!m_pNode->fn_7100A52050(1)) {
        return AK_Fail;
    }
    TUnk_A4BE10* pNode = m_pNode;
    AkUInt64 uMask = fn_71009FD660();
    fn_7100A47620(pNode, &uMask, fn_71009CAE10());
    fn_71009FA300();
    return fn_71009FA140();
}

AkUInt64 TUnk_E5EE00::fn_71009FD660() const {
    return 0x0103FFF82FFFFF90ull;
}

void TUnk_E5EE00::fn_710097BCA0(bool in_bFlag, AkUInt32 in_uValue) {
    m_bCacheValid = false;
    TUnk_E59980* pBus = GetBus();
    pBus->m_bBit4 = true;
    pBus->m_bBit5 = true;
}

void TUnk_E5EE00::fn_710097BCB0(bool in_bFlag, const AkUInt64& in_uMask) {
    m_bCacheValid = false;
    TUnk_E59980* pBus = GetBus();
    pBus->m_bBit4 = true;
    pBus->m_bBit5 = true;
}

void TUnk_E5EE00::fn_7100A45020() {
    if (m_params.m_bOffsetsDirty) {
        if (g_uParamMode == 1) {
            m_params.m_fValues[2] = 0.0f;
            m_params.m_fValues[3] = 0.0f;
            for (AkUInt32 i = 12; i < 24; ++i) {
                m_params.m_fValues[i] = 0.0f;
            }
        }
        AkNodeArray<TUnk_9FA300ParamOffset>& offsets = m_params.m_offsets.m_items;
        for (TUnk_9FA300ParamOffset* it = offsets.Begin(); it != offsets.End(); ++it) {
            AkUInt32 uSlot = it->m_uID <= 30 ? g_aParamSlotOfId[it->m_uID] : 26;
            m_params.m_fValues[uSlot] = AkMax(m_params.m_fValues[uSlot], it->m_fValue);
        }
    }
    m_params.m_bOffsetsDirty = false;
}

AKRESULT TUnk_E5ED38::fn_7100AA06E0(AkUInt32& out_uOutputID, AkUInt32& out_uDevicePlugin) {
    m_pOwner->fn_7100ABAEF0(out_uOutputID, out_uDevicePlugin);
    return AK_Success;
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

void TUnk_E5ED38::fn_7100AA0720(AkUInt32 in_uIndex, AkUInt8*& out_rpData, AkUInt32& out_rDataSize) {
    TUnk_9EB340* pMedia = 0;
    TUnk_E5EBB8Media* pEntry = m_media.Find(in_uIndex);
    if (pEntry != m_media.End()) {
        pMedia = &pEntry->m_media;
    } else {
        AkUInt32 uMediaID = ~0u;
        m_pTable->fn_7100A2AAE0(m_uID, in_uIndex, uMediaID);
        if (uMediaID != ~0u) {
            pMedia = m_media.fn_7100AA00A0(in_uIndex, uMediaID, true);
        }
    }
    if (pMedia) {
        out_rDataSize = pMedia->m_uSize;
        out_rpData = pMedia->m_pData;
        if (fn_7100A0E820(out_rpData, out_rDataSize)) {
            return;
        }
    }
    out_rpData = 0;
    out_rDataSize = 0;
}

void TUnk_E5ED38::fn_7100AA07D0(void*& out_rpData, AkUInt32& out_rDataSize) {
    m_pOwner->fn_7100ABD220(m_uID, out_rpData, out_rDataSize);
}

AkReal32 TUnk_E5ED38::fn_7100AA07E0() {
    return AK::FastdBToLin(m_pOwner->m_fVolumeDB);
}

AKRESULT TUnk_E5ED38::fn_7100AA0890(AkChannelConfig& out_channelConfig) {
    return m_pOwner->fn_7100ABE140(out_channelConfig);
}

AKRESULT TUnk_E5ED38::fn_7100AA08E0(AkUInt32& out_uValue, TUnk_ACE5D0Out& out_rRecord) {
    return m_pOwner->fn_7100ABE280(out_uValue, out_rRecord);
}

TUnk_E60148* TUnk_E5ED38::fn_7100AA0980() {
    return m_pOwner;
}

void TUnk_E5ED38::fn_7100AA0CC0(AkUInt32 in_uArg1, AkUInt32 in_uArg2, AkUInt32 in_uArg3, TUnk_AA0CC0Arg* in_pArg4,
                                AkUInt32 in_uArg5) {
    m_pOwner->fn_7100ABEC80(in_uArg1, in_uArg2, in_uArg3, in_pArg4, in_uArg5);
}

AKRESULT TUnk_E5ED38::fn_7100AA0CD0(AkChannelConfig in_inputConfig, AkChannelConfig in_outputConfig,
                                     AkReal32 in_fCenterPerc, AkReal32* out_pVolumes) {
    return m_pOwner->fn_7100ABE440(in_inputConfig, in_outputConfig, in_fCenterPerc, out_pVolumes);
}

void fn_7100AA1930(void* in_pSrc, void* io_pDst, AkUInt32 in_uNumFrames, AkReal32 in_fGain, AkReal32 in_fStep) {
    fn_7100AA4260(in_pSrc, io_pDst, in_uNumFrames, in_fGain, in_fStep);
}

void fn_7100AA1950(AkAudioBuffer* in_pInput, AkAudioBuffer* in_pOutput, const AkRamp& in_gain,
                   AkReal32 in_fOneOverNumFrames) {
    fn_7100AA37A0(in_pInput, in_pOutput, in_gain, in_fOneOverNumFrames);
}

void fn_7100AA1960(void* in_pArg0, void* in_pArg1, void* in_pArg2, void* in_pArg3, void* in_pArg4, AkUInt32 in_uArg5,
                   AkUInt32 in_uArg6, AkUInt32 in_uArg7) {
    fn_7100AA3AE0(in_pArg0, in_pArg1, in_pArg2, in_pArg3, in_pArg4, in_uArg5, in_uArg6, in_uArg7);
}

void fn_7100AA1B80(void* in_pArg0, void* in_pArg1, void* in_pArg2, void* in_pArg3, void* in_pArg4, AkUInt32 in_uArg5,
                   AkUInt32 in_uArg6) {
    fn_7100AA5F00(in_pArg0, in_pArg1, in_pArg2, in_pArg3, in_pArg4, in_uArg5, in_uArg6);
}

TUnk_A9FDF0Iter::TUnk_A9FDF0Iter(const TUnk_A9FDF0& in_matrix, AkUInt32 in_uRow, AkUInt32 in_uCol, AkUInt32 in_uWord,
                                 AkUInt32 in_uBitsLeft)
    : m_uRow(in_uRow), m_uCol(in_uCol), m_uRows(in_matrix.m_uRows), m_uCols(in_matrix.m_uCols), m_uWord(in_uWord),
      m_uBitsLeft(in_uBitsLeft), m_pBits(in_matrix.m_pBits) {}

void fn_7100AA1920(AkAudioBuffer* in_pSrc, AkAudioBuffer* io_pDst, bool in_bFlag) {
    if (in_bFlag) {
        fn_7100AA3320(in_pSrc, io_pDst);
    } else {
        fn_7100AA34E0(in_pSrc, io_pDst);
    }
}

void fn_7100AA1940(AkAudioBuffer* in_pInput, AkAudioBuffer* in_pOutput, AkChannelConfig in_channelConfig,
                   const AkRamp& in_gain, void* in_pArg4, void* in_pArg5, AkReal32 in_fOneOverNumFrames) {
    fn_7100AA4140(in_pInput, in_pOutput, in_channelConfig, in_gain, in_pArg4, in_pArg5, in_fOneOverNumFrames);
}

// fn_7100AA1810's routines by source layout, destination layout and flag (lbl_71011CBB90; the name is not the
// original's).
static TUnk_AA1810Fn s_mixRoutines[5][5][2];

// The table index of a channel mask: mono, stereo, 5.1, 7.1, any other.
static inline AkUInt32 MixLayoutIndex(AkUInt32 in_uChannelMask) {
    switch (in_uChannelMask) {
    case 0x4:
        return 0;
    case 0x3:
        return 1;
    case 0x60F:
        return 2;
    case 0x63F:
        return 3;
    default:
        return 4;
    }
}

void fn_7100AA1740() {
    for (AkUInt32 i = 0; i < 5; ++i) {
        for (AkUInt32 j = 0; j < 5; ++j) {
            s_mixRoutines[i][j][0] = fn_7100AA2500;
            s_mixRoutines[i][j][1] = fn_7100AA1EA0;
        }
    }
    s_mixRoutines[0][0][0] = fn_7100AA2A40;
    s_mixRoutines[0][0][1] = fn_7100AA3320;
    s_mixRoutines[1][1][0] = fn_7100AA2C60;
    s_mixRoutines[1][1][1] = fn_7100AA2B00;
    s_mixRoutines[2][2][0] = fn_7100AA2D60;
    s_mixRoutines[1][2][0] = fn_7100AA2FA0;
    s_mixRoutines[3][3][0] = fn_7100AA31E0;
    s_mixRoutines[2][3][0] = fn_7100AA30E0;
    s_mixRoutines[1][3][0] = fn_7100AA2E60;
}

void fn_7100AA1810(AkAudioBuffer* in_pSrc, AkAudioBuffer* io_pDst, bool in_bFlag) {
    s_mixRoutines[MixLayoutIndex(in_pSrc->channelConfig.uChannelMask)]
                 [MixLayoutIndex(io_pDst->channelConfig.uChannelMask)][in_bFlag](in_pSrc, io_pDst);
}
