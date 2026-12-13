#include "AkAudiolib/Common/AkHashTable.h"
#include "unit_71009CF7B0.h"
#include "unit_71009F6DB0.h"
#include "unit_7100A66EA0.h"
#include "unit_710096A780.h"

// Wwise (Audiokinetic) 2024.1 code of unit_7100A2A600 (no symbols, no RTTI): a float matrix pair's allocation
// (TUnk_A2A600), then the constructors and the destructor of a mixing node's output device handle (TUnk_A2AB10,
// AkHashTable.h).

AKRESULT TUnk_A2A600::fn_7100A2A600(AkUInt32 in_uNumOut, AkUInt32 in_uNumIn) {
    // A row of in_uNumIn floats padded to 16 bytes; both matrices. Why this form: the original adds 12 (not 15) and
    // halves the total with a shift, which only the factor 2 between the row count and the row size gives.
    AkUInt32 uRowSize = ((in_uNumIn + 3) * 4) & ~15;
    AkUInt32 uSize = in_uNumOut * 2 * uRowSize;
    if (uSize == m_uSize)
        return AK_Success;
    if (m_uSize) {
        if (m_pBuffer)
            fn_710096C3B0(5, m_pBuffer);
        m_pBuffer = 0;
        m_uSize = 0;
        m_pFirst = 0;
        m_pSecond = 0;
    }
    if (uSize) {
        m_pBuffer = fn_710096C380(5, uSize, 16);
        if (!m_pBuffer)
            return AK_Fail;
        m_uSize = uSize;
        m_pFirst = static_cast<float*>(m_pBuffer);
        m_pSecond = reinterpret_cast<float*>(static_cast<AkUInt8*>(m_pBuffer) + uSize / 2);
    }
    return AK_Success;
}

void TUnk_A2A600::fn_7100A2A6A0() {
    if (m_pBuffer)
        fn_710096C3B0(5, m_pBuffer);
    m_pBuffer = 0;
    m_uSize = 0;
    m_pFirst = 0;
    m_pSecond = 0;
}

TUnk_A2AB10::TUnk_A2AB10() : m_pDevice(0), m_idDevice(0), m_pGameObj(0) {}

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
