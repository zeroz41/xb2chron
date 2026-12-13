#include "AkAudiolib/Common/AkHashTable.h"
#include "unit_71009F6DB0.h"

// Wwise (Audiokinetic) 2024.1 code of unit_7100A2A8B0 (no symbols, no RTTI): members of a mixing node's output
// device handle (TUnk_A2AB10, AkHashTable.h).

AkUInt32 TUnk_A2AB10::fn_7100A2A920() {
    if (m_pDevice) {
        return m_pDevice->m_uValue;
    }
    return 0;
}

AkUInt64 TUnk_A2AB10::fn_7100A2A940() {
    if (m_pGameObj) {
        return m_pGameObj->m_id;
    }
    return (AkUInt64)-1;
}

TUnk_A2AB10& TUnk_A2AB10::fn_7100A2A960(TUnk_A2AB10& io_other) {
    if (m_pGameObj) {
        m_pGameObj->release();
    }
    m_pDevice = io_other.m_pDevice;
    m_idDevice = io_other.m_idDevice;
    m_pGameObj = io_other.m_pGameObj;
    io_other.m_pDevice = 0;
    io_other.m_idDevice = 0;
    io_other.m_pGameObj = 0;
    return *this;
}

AkChannelConfig TUnk_A2AB10::fn_7100A2AA20() {
    if (m_pDevice) {
        return m_pDevice->m_channelConfig;
    }
    return AkChannelConfig();
}
