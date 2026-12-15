// Wwise (Audiokinetic) code of unit_7100A03900 (no symbols): the capture file (TUnk_A03900), the pipeline buffers' per-channel-count cache and
// the channel index functions. The names are not the original's.
#include "unit_7100A03900.h"
#include "unit_7100A02D00.h"
#include "unit_71009CF7B0.h"  // g_uNumSamplesPerFrame
#include "unit_7100A06DD0.h"  // TUnk_A06E20
#include "AK/Tools/Common/AkAtomic.h"
#include "AkAudiolib/Common/TUnk_E5B198.h"  // TUnk_E5B8A0 (TUnk_A06E20Item::m_pNode)
#include "classes/TUnk_E59930.h"
#include "unit_7100A5D500.h"  // TUnk_PlaylistInfo
#include "unit_7100A61E00.h"  // TUnk_E5CEB0
#include <string.h>

TUnk_A03900::TUnk_A03900(TUnk_A03900Writer* in_pWriter)
    : m_markers(), m_uMarkerCount(0), m_uDataSize(0), m_pWriter(in_pWriter) {
    memset(&m_header, 0, sizeof(m_header));
}

TUnk_A03900::~TUnk_A03900() {
    for (AkUInt64 i = 0; i < m_markers.m_length; i++) {
        fn_710096C3B0(0, m_markers.m_items[i].m_pszLabel);
    }
    m_markers.term();
}

AKRESULT TUnk_A03900::fn_7100A03DB0(void* in_pData, AkUInt32 in_uSize) {
    AKRESULT eResult = AK_Fail;
    if (m_pWriter && in_pData) {
        eResult = m_pWriter->fn_7100A98790(in_pData, in_uSize);
        if (eResult == AK_Success) {
            m_uDataSize += in_uSize;
        }
    }
    return eResult;
}

AKRESULT TUnk_A03900::fn_7100A03E10(const char* in_pszLabel, AkUInt32 in_uSize) {
    if (!m_pWriter) {
        return AK_Fail;
    }
    char* pszLabel = static_cast<char*>(fn_710096C370(0, in_uSize));
    if (!pszLabel) {
        return AK_InsufficientMemory;
    }
    memcpy(pszLabel, in_pszLabel, in_uSize);
    TUnk_A03900Marker marker;
    marker.m_uPosition = m_uDataSize / m_header.nBlockAlign;
    marker.m_uID = ++m_uMarkerCount;
    marker.m_pszLabel = pszLabel;
    marker.m_uLabelSize = in_uSize;
    if (!m_markers.AddLast(marker)) {
        fn_710096C3B0(0, pszLabel);
        return AK_InsufficientMemory;
    }
    return AK_Success;
}

// lbl_71011CABB0: the cache's lists, by channel count - 1 (proposed name; not the original's).
static TUnk_CachedBuffer* s_apCachedBuffers[36];

void fn_7100A04090() {
    memset(s_apCachedBuffers, 0, sizeof(s_apCachedBuffers));
}

void fn_7100A040C0() {
    for (AkUInt64 i = 0; i < 36; i++) {
        TUnk_CachedBuffer* pPrev = 0;
        TUnk_CachedBuffer* pItem = s_apCachedBuffers[i];
        while (pItem) {
            TUnk_CachedBuffer* pNext = AkAtomicLoadPtr(&pItem->m_pNext);
            if (++pItem->m_uAge > 3) {
                if (pPrev) {
                    pPrev->m_pNext = pNext;
                } else {
                    s_apCachedBuffers[i] = pNext;
                }
                fn_710096C3B0(5, pItem);
            } else {
                pPrev = pItem;
            }
            pItem = pNext;
        }
    }
}

void fn_7100A04160() {
    for (AkUInt64 i = 0; i < 36; i++) {
        TUnk_CachedBuffer* pItem = s_apCachedBuffers[i];
        while (pItem) {
            TUnk_CachedBuffer* pNext = AkAtomicLoadPtr(&pItem->m_pNext);
            fn_710096C3B0(5, pItem);
            pItem = pNext;
        }
        s_apCachedBuffers[i] = 0;
    }
}

AkUInt8 fn_7100A04430(const AkChannelConfig& in_config, AkUInt8 in_uIndex) {
    return in_uIndex;
}

// lbl_7100C4489A: the pipeline index of each channel, by channel count - 1 (proposed name; not the original's).
static const AkUInt8 s_aChannelIndices[8][8] = {
    {0, 0, 0, 0, 0, 0, 0, 0}, {0, 1, 0, 0, 0, 0, 0, 0}, {0, 2, 1, 0, 0, 0, 0, 0}, {0, 1, 2, 3, 0, 0, 0, 0},
    {0, 2, 1, 3, 4, 0, 0, 0}, {0, 2, 1, 3, 4, 5, 0, 0}, {0, 2, 1, 3, 4, 5, 6, 0}, {0, 2, 1, 5, 6, 3, 4, 7},
};

AkUInt8 fn_7100A044A0(const AkChannelConfig& in_config, AkUInt8 in_uIndex) {
    return s_aChannelIndices[in_config.uNumChannels - 1][in_uIndex];
}

TUnk_A06E20::TUnk_A06E20() : m_iRefCount(1) {}

TUnk_A04610::~TUnk_A04610() {
    m_listA.Term();
    m_listB.Term();
}

void TUnk_E59930::fn_7100A05280() {
    m_listsA.m_listA.Term();
    m_listsA.m_listB.Term();
    m_listsB.m_listA.Term();
    m_listsB.m_listB.Term();
    m_listC.Term();
    m_bCurrent = s_pShared == this;
}

void TUnk_E59930::fn_7100A05DC0(const SpatialHybridArray<AkUInt64, 2, 4>& in_ids) {
    bool bWasActive = m_bActive;
    m_bActive = true;
    if (m_listsA.fn_7100A04DE0(in_ids) || !bWasActive) {
        fn_7100A054E0();
    }
}

void TUnk_E59930::fn_7100A06150() {
    m_bActive = false;
    m_listsA.m_listA.m_length = 0;
    m_listsA.m_listB.m_length = 0;
    fn_7100A054E0();
}

TUnk_A06E20Item::TUnk_A06E20Item() : m_pContainerInfo(0), m_pAltList(0) {}

TUnk_A06E20Item::~TUnk_A06E20Item() {
    if (m_pContainerInfo) {
        m_pContainerInfo->fn_7100A60260();
        m_pContainerInfo = 0;
    }
}

