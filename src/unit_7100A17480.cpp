#include "unit_7100A17480.h"
#include "unit_71009F6DB0.h"  // TUnk_9DA4A0

TUnk_A1ECE0::TUnk_A1ECE0() : m_pAttenuation(NULL) {}

TUnk_A1ECE0::~TUnk_A1ECE0() {
    fn_7100A1ED50();
}

void TUnk_A1ECE0::fn_7100A1ED50() {
    if (m_pAttenuation) {
        m_pAttenuation->Release();
        m_pAttenuation = NULL;
    }
}
