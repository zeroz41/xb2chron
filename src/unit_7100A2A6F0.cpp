#include "AkAudiolib/Common/AkHashTable.h"
#include "unit_71009CF7B0.h"
#include "unit_71009F6DB0.h"
#include "unit_7100A66EA0.h"

// Wwise (Audiokinetic) 2024.1 code of unit_7100A2A6F0 (no symbols, no RTTI): the constructors and the destructor of a
// mixing node's output device handle (TUnk_A2AB10, AkHashTable.h).

TUnk_A2AB10::TUnk_A2AB10(TUnk_A2AB10OutDevice* in_pDevice, TUnk_A70410* in_pGameObj)
    : m_pDevice(in_pDevice), m_idDevice(0), m_pGameObj(in_pGameObj) {
    if (m_pGameObj) {
        m_pGameObj->addRef();
    }
}

TUnk_A2AB10::TUnk_A2AB10(AkUInt64 in_idDevice) : m_pDevice(0), m_idDevice(in_idDevice), m_pGameObj(0) {}

TUnk_A2AB10::TUnk_A2AB10(TUnk_A2AB10& io_other)
    : m_pDevice(io_other.m_pDevice), m_idDevice(io_other.m_idDevice), m_pGameObj(io_other.m_pGameObj) {
    io_other.m_pDevice = 0;
    io_other.m_idDevice = 0;
    io_other.m_pGameObj = 0;
}

TUnk_A2AB10::~TUnk_A2AB10() {
    if (m_pGameObj) {
        m_pGameObj->release();
        m_pGameObj = 0;
    }
}

TUnk_A2AB10 TUnk_A2AB10::fn_7100A2A800(TUnk_A70410* in_pGameObj, TUnk_A2AB10OutDevice* in_pDevice, AkUInt64 in_id) {
    TUnk_A2AB10 handle;
    handle.m_pDevice = in_pDevice;
    handle.m_idDevice = 0;
    if (in_pGameObj && in_pGameObj->m_id == in_id) {
        handle.m_pGameObj = in_pGameObj;
    } else {
        handle.m_pGameObj = g_pObjectRegistry->fn_7100A67720(in_id);
    }
    if (handle.m_pGameObj) {
        handle.m_pGameObj->addRef();
    }
    return handle;
}
