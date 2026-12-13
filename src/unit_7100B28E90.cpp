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

void SpatialTaskSlot::fn_7100B3E0C0() {
    TUnk_E60718* task = m_task;
    if (task) {
        task->m_state = 4;
        if (task->m_slot) {
            task->m_slot->m_task = 0;
            task->m_slot = 0;
        }
    }
}

void SpatialTaskSlot::fn_7100B3E0F0(TUnk_E60718* task) { m_task = task; }

TUnk_E60718::~TUnk_E60718() {
    if (m_slot) {
        m_slot->m_task = 0;
        m_slot = 0;
    }
}

void TUnk_E60718::fn_7100B3E140(AkUInt32 in_uValue) {
    if (m_slot)
        m_slot->m_value = in_uValue;
}

void TUnk_E607D0::fn_7100B3F800(SpatialTaskTally* io_pTally) {
    TUnk_E60678* pSubject = m_pSubject;
    if (pSubject->fn_7100B3CFA0() || pSubject->fn_7100B3CE60())
        io_pTally->m_counts[2] += m_pSubject->m_pGameObj->m_pPositions->m_uNumPositions;
}

void TUnk_E60838::fn_7100B3F800(SpatialTaskTally* io_pTally) {
    TUnk_E60678* pSubject = m_pSubject;
    if (pSubject->fn_7100B3CFA0() || pSubject->fn_7100B3CE60())
        io_pTally->m_counts[2] += m_pSubject->m_pGameObj->m_pPositions->m_uNumPositions;
}

void TUnk_E60970::fn_7100B3F800(SpatialTaskTally* io_pTally) { ++io_pTally->m_counts[0]; }
void TUnk_E609D8::fn_7100B3F800(SpatialTaskTally* io_pTally) { ++io_pTally->m_counts[4]; }
void TUnk_E60A40::fn_7100B3F800(SpatialTaskTally* io_pTally) { ++io_pTally->m_counts[3]; }
void TUnk_E60AA8::fn_7100B3F800(SpatialTaskTally* io_pTally) { ++io_pTally->m_counts[5]; }
void TUnk_E60B10::fn_7100B3F800(SpatialTaskTally* io_pTally) { ++io_pTally->m_counts[1]; }

TUnk_E606C8::~TUnk_E606C8() { s_list.Remove(this); }

TUnk_E606F0::~TUnk_E606F0() { s_list.Remove(this); }
