#include "AK/SoundEngine/unit_7100B62F00.h"

TUnk_E60CD0::TUnk_E60CD0() {}

TUnk_E60CD0::~TUnk_E60CD0() {}

TUnk_StmStatus TUnk_E60CD0::fn_7100B67370() {
    AkAutoLock<CAkLock> lock(m_lockStatus);
    return m_pending.m_first != nullptr ? TUnk_StmStatusPending : m_status;
}
