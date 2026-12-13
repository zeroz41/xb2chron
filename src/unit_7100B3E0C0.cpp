#include "AK/SoundEngine/unit_7100B28E90.h"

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
