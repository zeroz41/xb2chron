#include "AK/SoundEngine/unit_7100B28E90.h"

TUnk_E60678::~TUnk_E60678() {
    if (m_pLinked) {
        --m_pLinked->m_uLinkCount;
        m_pLinked = 0;
    }
    m_secondArray.Term();
    m_part.fn_7100B2A640(this);
    m_records.Term();
    TUnk_E5E978* pComp = m_pGameObj->m_pLinkedComp;
    if (pComp) {
        pComp->fn_7100A96F30();
        pComp->fn_7100A97E40(0);
    }
    m_blocks.fn_7100B0EA20();
    m_slots[2].fn_7100B3E0C0();
    m_slots[1].fn_7100B3E0C0();
    m_slots[0].fn_7100B3E0C0();
    m_firstArray.Term();
}

AkUInt32 TUnk_E60678::fn_7100B3CC80() {
    AkUInt32 uLimit = m_iLimit == -1 ? g_spatialSettings.m_uDefaultLimit : m_iLimit;
    return uLimit < 32 ? uLimit : 32;
}

bool TUnk_E60678::fn_7100B3CE60() {
    AkUInt32 uLimit = m_iLimit == -1 ? g_spatialSettings.m_uDefaultLimit : m_iLimit;
    if (uLimit == 0)
        return false;
    return m_pGameObj->m_pTracker->fn_7100A71D70();
}

AkReal32 TUnk_E60678::fn_7100B3CE90() { return m_pGameObj->m_pTracker->fn_7100A71F20() + m_fOffset; }

bool TUnk_E60678::fn_7100B3CED0() { return m_pGameObj->m_pTracker->fn_7100A71D80(); }

void TUnk_E60678::fn_7100B3CEE0() {
    m_part.fn_7100B2A790();
    m_pGameObj->m_pTracker->fn_7100A737C0();
}

void TUnk_E60678::fn_7100B3CF20() {
    m_part.fn_7100B2A8C0();
    m_pGameObj->m_pTracker->fn_7100A737C0();
}

void TUnk_E60678::fn_7100B3CF60() {
    m_part.fn_7100B2A940();
    m_pGameObj->m_pTracker->fn_7100A737C0();
}

bool TUnk_E60678::fn_7100B3CFA0() {
    if (g_spatialSettings.m_uTrackerTest == 0)
        return false;
    return m_pGameObj->m_pTracker->fn_7100A71D30();
}

void TUnk_E606A0::fn_7100B3D700(AkUInt32 in_uFrames) {
    SpatialItemQueue& rQueue = m_queues[m_uCurrent];
    if (++rQueue.m_uFrames >= in_uFrames) {
        rQueue.RemoveAll();
        rQueue.m_uTaken = 0;
        rQueue.m_uFrames = 0;
        m_uCurrent ^= 1;
    }
}

TUnk_E606F0::~TUnk_E606F0() { s_list.Remove(this); }
