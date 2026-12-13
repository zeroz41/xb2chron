#include "AkAudiolib/Common/AkHashTable.h"
#include "unit_71009F6DB0.h"
#include "unit_71009F7060.h"  // TUnk_E59980 (the bus)

// Wwise (Audiokinetic) 2024.1 code of unit_7100A2A8B0 (no symbols, no RTTI): members of a mixing node's bus handle
// (TUnk_A2AB10, AkHashTable.h).

TUnk_A2AB10 TUnk_A2AB10::fn_7100A2A8B0() {
    if (m_pDevice && m_pDevice->m_pOutputBus) {
        if (TUnk_E59980* pBus = m_pDevice->m_pOutputBus->fn_7100A4CDF0()) {
            TUnk_A2AB10 handle(pBus, m_pGameObj);
            return handle;
        }
    }
    TUnk_A2AB10 handle;
    return handle;
}

AkUInt32 TUnk_A2AB10::fn_7100A2A920() {
    if (m_pDevice) {
        return m_pDevice->m_key;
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

TUnk_A6D000Item* TUnk_A2AB10::fn_7100A2AA40() {
    if (m_pDevice) {
        return m_pDevice->fn_7100A4A9F0(m_pGameObj);
    }
    return 0;
}

void TUnk_A2AB10::fn_7100A2AA60(AkUInt32 in_uIndex, TUnk_A4AA70Result& out_result) {
    if (m_pDevice) {
        m_pDevice->fn_7100A4AA70(in_uIndex, out_result, m_pGameObj);
        return;
    }
    TUnk_A1F340* pObject = out_result.m_pObject;
    out_result.m_pObject = 0;
    if (pObject) {
        pObject->Release();
    }
    out_result.m_uValue = 0;
}

void TUnk_A2AB10::fn_7100A2AAE0(AkUInt32 in_uID, AkUInt32 in_uIndex, AkUInt32& out_uMediaID) {
    if (m_pDevice) {
        m_pDevice->fn_7100A4ABE0(in_uID, in_uIndex, out_uMediaID, m_pGameObj);
        return;
    }
    out_uMediaID = (AkUInt32)-1;
}

AkUInt16 TUnk_A2AB10::fn_7100A2AB10() {
    if (m_pDevice) {
        return m_pDevice->fn_7100A083D0() == 2;
    }
    return 0;
}
