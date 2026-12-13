// Wwise (Audiokinetic) 2024.1 code with no symbols: the lower engine's platform functions and the layer container
// (see unit_7100A227E0.h and AkAudiolib/Common/TUnk_E5ACF8.h; the names are not the original's).
#include "unit_7100A227E0.h"

#include "AK/SoundEngine/unit_7100B60DF0.h"
#include "AkAudiolib/Common/TUnk_E5ACF8.h"
#include "unit_71009CF7B0.h"
#include "unit_7100A3BD60.h"
#include "unit_7100ACD620.h"

void fn_7100A22840() {}

void fn_7100A22850() {
    fn_7100A3E540();
}

void fn_7100A22860(TUnk_1CB120* io_pSettings) {
    if (io_pSettings) {
        g_platformInitSettings = *io_pSettings;
        if (g_platformInitSettings.uMaxBuffersPerPerform == 0) {
            g_platformInitSettings.uMaxBuffersPerPerform = 4;
        }
        *io_pSettings = g_platformInitSettings;
    } else {
        fn_7100AD0220(g_platformInitSettings);
    }
}

void fn_7100A22960(TUnk_A22960& out_settings) {
    out_settings.m_uShareSetID = 0;
    out_settings.m_uDeviceID = 0;
    out_settings.m_ePanningRule = 0;
    out_settings.m_channelConfig = AkChannelConfig();
}

void fn_7100A22980() {}

TUnk_E5ACF8::TUnk_E5ACF8() : m_bContinuousValidation(false) {}

TUnk_E5ACF8::~TUnk_E5ACF8() {
    for (TUnk_E5B138 **it = m_layers.m_items, **end = m_layers.m_items + m_layers.m_length; it != end; ++it) {
        (*it)->fn_7100A28200(0);
        (*it)->Release();
    }
    m_layers.term();
    m_contexts.term();
}

TUnk_E5ACF8* TUnk_E5ACF8::fn_7100A25970() {
    return AkNew(2, TUnk_E5ACF8());
}
