#include "AkAudiolib/Common/AkPluginServices.h"
#include <new>

TUnk_E5CAE8* fn_7100A58290() {
    static TUnk_E5CAE8 s_service;
    return &s_service;
}

TUnk_E5CB50* fn_7100A582F0() {
    static TUnk_E5CB50 s_service;
    return &s_service;
}

TUnk_E5CB80* fn_7100A58350() {
    static TUnk_E5CB80 s_service;
    return &s_service;
}

TUnk_E5CBD8* fn_7100A583B0() {
    static TUnk_E5CBD8 s_service;
    return &s_service;
}

TUnk_E5CCA0* fn_7100A58410() {
    static TUnk_E5CCA0 s_service;
    return &s_service;
}

TUnk_E5CC08* fn_7100A58470() {
    static TUnk_E5CC08 s_service;
    return &s_service;
}

TUnk_E5CD18* fn_7100A584D0() {
    static TUnk_E5CD18 s_service;
    return &s_service;
}

TUnk_E5CC58* fn_7100A58530() {
    static TUnk_E5CC58 s_service;
    return &s_service;
}

TUnk_E5CCD0* TUnk_E5CCA0::fn_7100A58F80() {
    void* pPoolMemory = fn_710096C370(6, sizeof(TUnk_A40B70));
    if (!pPoolMemory) {
        return NULL;
    }
    TUnk_A40B70* pPool = new (pPoolMemory) TUnk_A40B70;
    if (pPool->fn_7100A40BA0() != AK_Success) {
        return NULL;
    }
    void* pObjectMemory = fn_710096C370(6, sizeof(TUnk_E5CCD0));
    if (!pObjectMemory) {
        pPool->~TUnk_A40B70();
        fn_710096C3B0(6, pPool);
        return NULL;
    }
    return new (pObjectMemory) TUnk_E5CCD0(pPool);
}

void TUnk_E5CCA0::fn_7100A59020(TUnk_E5CCD0* in_pObject) {
    if (in_pObject->m_pPool) {
        in_pObject->m_pPool->fn_7100A40C20();
        TUnk_A40B70* pPool = in_pObject->m_pPool;
        if (pPool) {
            pPool->~TUnk_A40B70();
            fn_710096C3B0(6, pPool);
        }
        in_pObject->m_pPool = NULL;
    }
    in_pObject->~TUnk_E5CCD0();
    fn_710096C3B0(6, in_pObject);
}

TUnk_E5CCD0::~TUnk_E5CCD0() {}

void TUnk_E5CCD0::fn_7100A59140() {
    m_pPool->fn_7100A40F40();
}
