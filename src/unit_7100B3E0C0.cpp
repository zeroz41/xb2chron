#include "AK/SoundEngine/unit_7100B28E90.h"
#include "unit_7100AD42F0.h"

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

bool TUnk_B3E7C0::fn_7100B3E7C0(TUnk_E60718* in_pTask) {
    TUnk_E60718** ppTask = m_tasks.AddLast();
    if (!ppTask) {
        return false;
    }
    *ppTask = in_pTask;
    return true;
}

bool SpatialManager::fn_7100B3F550(AkInt32 in_iPriority, TUnk_E60718* in_pTask) {
    TUnk_B3F5A0Item* pItem = m_tasks.fn_7100B3F5A0(in_iPriority);
    if (pItem) {
        in_pTask->m_state = 1;
        pItem->m_pTask = in_pTask;
    }
    return pItem != 0;
}

TUnk_B3F5A0Item* TUnk_B3F5A0::fn_7100B3F5A0(AkUInt32 in_uPriority) {
    TUnk_B3F5A0Item* pItem = m_items.AddLast();
    if (!pItem) {
        return 0;
    }
    AkInt32 i = m_items.m_uLength - 1;
    while (i != 0) {
        AkUInt32 iParent = (AkUInt32)(i - 1) / 2;
        if (m_items.m_pItems[iParent].m_uPriority <= in_uPriority) {
            break;
        }
        m_items.m_pItems[i] = m_items.m_pItems[iParent];
        i = iParent;
    }
    pItem = &m_items.m_pItems[i];
    pItem->m_uPriority = in_uPriority;
    return pItem;
}
