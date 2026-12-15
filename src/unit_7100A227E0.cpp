// Wwise (Audiokinetic) 2024.1 code with no symbols: the lower engine's platform functions and the layer container
// (see unit_7100A227E0.h and AkAudiolib/Common/TUnk_E5ACF8.h; the names are not the original's).
#include "unit_7100A227E0.h"

#include "AK/SoundEngine/unit_7100B60DF0.h"
#include "AkAudiolib/Common/TUnk_E5ACF8.h"
#include "unit_71009CF7B0.h"
#include "unit_7100A34280.h"  // TUnk_1CA668 (g_pRenderHook)
#include "unit_71009D4A80.h"  // TUnk_E58100
#include "unit_7100A3BD60.h"
#include "unit_7100A987D0.h"
#include "unit_7100ABA820.h"  // TUnk_A3FA40
#include "unit_7100ACD620.h"

// The third entry (priority 16) is filled first, then the others in a loop that skips it: the original stores the
// third's priority before every other field (an unrolled default-then-override puts it last).
void fn_7100A227E0(TUnk_ThreadProperties* out_pThreads) {
    out_pThreads[2].m_priority = 16;
    out_pThreads[2].m_stackSize = 0x20000;
    out_pThreads[2].m_idealCore = -1;
    out_pThreads[2].m_affinityMask = 0x3F;
    for (int i = 0; i < 4; i++) {
        if (i == 2)
            continue;
        out_pThreads[i].m_stackSize = 0x20000;
        out_pThreads[i].m_idealCore = -1;
        out_pThreads[i].m_affinityMask = 0x3F;
        out_pThreads[i].m_priority = 15;
    }
}

void fn_7100A22840() {}

void fn_7100A22850() {
    fn_7100A3E540();
}

void fn_7100A228D0(TUnk_E5F870* in_pVoice, AkUInt32 in_uUnused, AkUInt32 in_uArg) {
    in_pVoice->fn_7100AC54B0(in_uArg);
    AkDelete(5, in_pVoice);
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

void fn_7100A22920(AkUInt64 in_deviceID, AkUInt8 in_ePanningRule) {
    TUnk_A3FA40* pDevice = fn_7100A3FC40(in_deviceID);
    if (pDevice) {
        pDevice->m_panner.m_ePanningRule = in_ePanningRule;
        TUnk_E58100::fn_71009D4EE0();
    }
}

void fn_7100A22960(TUnk_A22960& out_settings) {
    out_settings.m_uShareSetID = 0;
    out_settings.m_uDeviceID = 0;
    out_settings.m_ePanningRule = 0;
    out_settings.m_channelConfig = AkChannelConfig();
}

void fn_7100A22970() {
    fn_7100A3ED70();
}

void fn_7100A22980() {}

// lbl_71011CB220 (proposed name, not the original's): the pool of the layer-container contexts. File-local: the
// original reaches it with adrp/add, not through the GOT.
static TUnk_1CB220Pool<TUnk_E5B118> s_layerContextPool;
// The pool's New: its only caller (fn_71009F7400) is not written yet.
template TUnk_E5B118* TUnk_1CB220Pool<TUnk_E5B118>::fn_7100A24880();

void TUnk_E5ACF8::fn_7100A4BFC0() {
    if (m_pChildData && (m_pChildData->m_iActiveCount > 0 || m_pChildData->m_iUserCount > 0)) {
        for (AkNodeArray<TUnk_E5B118*>::Iterator it = m_contexts.BeginIt(); it != m_contexts.EndIt();) {
            TUnk_E5B118* pContext = *it;
            m_contexts.Erase(it.pItem);
            if (pContext->m_pOwner->m_bContinuousValidation) {
                fn_7100A52140(true);
            }
            pContext->fn_7100A22F00();
            s_layerContextPool.fn_7100A24A40(pContext);
        }
    }
    TUnk_E5B8A0::fn_7100A4BFC0();
}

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

void TUnk_E5ACF8::fn_7100A4CE90(const TUnk_9FA500Record& in_params, const TUnk_A4CE90Scope& in_scope,
                                TUnk_A39CA0* io_pData) {
    for (TUnk_E5B138 **it = m_layers.m_items, **end = m_layers.m_items + m_layers.m_length; it != end; ++it) {
        TUnk_E5B138& layer = **it;
        if (layer.m_children.Exists(in_scope.m_uNodeID)) {
            bool bFound;
            BinarySearchChild(in_scope.m_uNodeID, bFound);
            if (bFound) {
                TUnk_E54410& owner = layer;  // the layer as the owner (a reference: no null test)
                TUnk_A34460Subscriber subscriber(this, &owner, 0);
                g_pRenderHook->fn_7100A34460(subscriber, &layer.m_rtpcs, in_params, io_pData);
                if (layer.m_group.m_eGroupType == 4) {
                    g_pRenderHook->fn_7100A34600(subscriber, layer.m_group.m_groupID, in_params, io_pData);
                }
            }
        }
    }
    TUnk_A4BE10::fn_7100A4CE90(in_params, in_scope, io_pData);
}

bool TUnk_E5ACF8::fn_71009772D0(AkNodeActionParams& io_params) {
    return fn_7100A25AE0(io_params);
}

bool TUnk_E5ACF8::fn_7100A52050(AkUInt16 in_uForwardFlags) {
    if (!TUnk_E5B8A0::fn_7100A52050(in_uForwardFlags)) {
        return false;
    }
    return fn_7100A4D340() == AK_Success;
}
