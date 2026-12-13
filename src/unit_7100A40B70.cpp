#include "AkAudiolib/Common/AkHashTable.h"

#include "unit_7100979E10.h"
#include "unit_71009CF7B0.h"
#include "unit_7100A02D00.h"

TUnk_A40B70::TUnk_A40B70() {}

unsigned int TUnk_A40B70::fn_7100A40BA0() {
    fn_7100A2B210(&m_tableA, &g_pool6PluginAlloc, 0, 0xB0, 8);
    fn_7100A2B210(&m_tableB, &g_pool6PluginAlloc, 0, 0xB0, 8);
    fn_7100A2B210(&m_tableC, &g_pool6PluginAlloc, 0, 0xB0, 8);
    return AK_Success;
}

AkUInt32 g_uNextVoiceSerial = 1;

AkUInt32 fn_7100A41EA0() {
    if (++g_uNextVoiceSerial == 0) {
        g_uNextVoiceSerial = 1;
    }
    return g_uNextVoiceSerial;
}

void TUnk_E5BE80::fn_7100A43650() {
    m_uLoopCount = 1;
    fn_7100A21EE0(4, this);
}

void TUnk_E5BE80::fn_7100A44200() {}

void TUnk_E5BE80::fn_7100A44230() {}

void TUnk_E5BE80::fn_7100A44240() {}

void TUnk_E5BE80::fn_7100A44250() {}

void TUnk_E5BE80::fn_7100A44260() {}

void TUnk_E5BE80::fn_7100A442B0() {
    m_eSourceState = 0;
}

void TUnk_E5BE80::fn_7100A442D0() {
    m_eSourceState = 1;
}

void TUnk_E5BE80::fn_7100A442F0() {
    m_eSourceState = 3;
}

void TUnk_E5BE80::fn_7100A44310() {
    m_eSourceState = 3;
}

AKRESULT TUnk_E5BE80::fn_7100A45810() {
    return AK_NotImplemented;
}

TUnk_E5C0B0::~TUnk_E5C0B0() {}
