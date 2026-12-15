#include "unit_7100ABA820.h"

#include "unit_710096A780.h"   // fn_710096C380 / fn_710096C3B0
#include "unit_71009CF7B0.h"   // g_uSampleRate
#include "unit_7100979E10.h"   // TUnk_E5BE80
#include "unit_7100ACC4D0.h"   // TUnk_ACD4B0State

// Wwise (Audiokinetic) voice pipeline: the in-place effect node TUnk_E5FB18 and its subclass TUnk_E5FBC8 (unit
// unit_7100ACBCC0, which emits both tables). The names are not the original's.

// Slot 3: gives the pool-5 buffer back; without one, the input's.
void TUnk_E5FB18::fn_7100AAE5A0() {
    if (m_pData) {
        fn_710096C3B0(5, m_pData);
        m_pData = 0;
    } else if (m_pInput) {
        m_pInput->fn_7100AAE5A0();
    }
}

// Slot 7: resets the plug-in, then seeks the input.
AKRESULT TUnk_E5FB18::fn_7100ACD470() {
    m_pEffect->Reset();
    m_bEnded = false;
    return m_pInput->fn_7100ACD470();
}

// Slot 5: resets the plug-in unless in_eBehavior is 2.
void TUnk_E5FB18::fn_7100AAE5B0(AkUInt32 in_eBehavior) {
    if (in_eBehavior != 2) {
        m_pEffect->Reset();
    }
    TUnk_E5FA68::fn_7100AAE5B0(in_eBehavior);
}

void fn_7100ACBF90(TUnk_E5BE80* in_pVoice, AKRESULT in_eResult, AkUInt32 in_uPluginID) {}

// Slot 12: keeps the plug-in and the format's channel configuration, then starts the plug-in.
AKRESULT TUnk_E5FB18::fn_7100ACBAD0(AK::IAkPlugin* in_pPlugin, const TUnk_A4AA70Result& in_fxDesc,
                                    AkUInt32 in_uFXIndex, TUnk_E5F870* in_pCbx, AkAudioFormat& io_format) {
    m_channelConfig = io_format.channelConfig;
    m_pEffect = static_cast<AK::IAkInPlaceEffectPlugin*>(in_pPlugin);
    m_pData = 0;
    AKRESULT eResult = TUnk_E5FA68::fn_7100ACBAD0(in_pPlugin, in_fxDesc, in_uFXIndex, in_pCbx, io_format);
    if (eResult != AK_Success) {
        // A plug-in whose media is not ready yet starts later (slot 17).
        if (eResult == AK_FormatNotReady) {
            eResult = AK_Success;
        }
        return eResult;
    }
    eResult = m_pEffect->Init(&g_pool6PluginAlloc, &m_ctx, m_fx.m_pParam, io_format);
    if (eResult == AK_Success) {
        eResult = m_pEffect->Reset();
        if (eResult == AK_Success) {
            return eResult;
        }
    }
    fn_7100ACBF90(static_cast<TUnk_E5BE80*>(in_pCbx->m_pCtx), eResult, m_fx.m_uID);
    return eResult;
}

// Slot 13: terms the plug-in (slot 14) and the context.
void TUnk_E5FB18::fn_7100ACC030() {
    fn_7100ACC070();
    fn_7100ACBBF0();
}

// Slot 14: terms the plug-in and gives the pool-5 buffer back.
void TUnk_E5FB18::fn_7100ACC070() {
    if (m_pEffect) {
        m_pEffect->Term(&g_pool6PluginAlloc);
        m_pEffect = 0;
    }
    if (m_pData) {
        fn_710096C3B0(5, m_pData);
        m_pData = 0;
    }
}

AkChannelConfig TUnk_E5FB18::fn_7100ACC170() {
    return m_channelConfig;
}

AKRESULT TUnk_E5FB18::fn_7100ACC210() {
    return AK_NotImplemented;
}

AK::IAkPlugin* TUnk_E5FB18::fn_7100ACC220() {
    return m_pEffect;
}

// Slot 4: AK_NoMoreData once ended, else the input's.
AKRESULT TUnk_E5FBC8::fn_7100ACD4B0(AkUInt32& io_uFrames) {
    if (m_bEnded) {
        return AK_NoMoreData;
    }
    return m_pInput->fn_7100ACD4B0(io_uFrames);
}
