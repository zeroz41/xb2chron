#include "AK/SoundEngine/unit_7100B28E90.h"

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

TUnk_E606C8::~TUnk_E606C8() { s_list.Remove(this); }

TUnk_E606F0::~TUnk_E606F0() { s_list.Remove(this); }
