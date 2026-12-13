#include "Plugins/Effects/AkFDNReverb/AkFDNReverbFX.h"

#include "AK/Tools/NX/AkPlatformFuncs.h"

// AK_PLUGIN_NEW's __FILE__; the line number passed with it is the original's __LINE__.
static const char s_file[] = "D:/wwise/SDK/source/SoundEngine/Plugins/Effects/AkFDNReverb/AkFDNReverbFX.cpp";

AK::IAkPlugin* CreateAkFDNReverbFX(AK::IAkPluginMemAlloc* in_pAllocator) {
    return new (in_pAllocator, s_file, 115) CAkFDNReverbFX();
}

CAkFDNReverbFX::~CAkFDNReverbFX() {}

AKRESULT CAkFDNReverbFX::Term(AK::IAkPluginMemAlloc* in_pAllocator) {
    for (AkUInt32 i = 0; i < 4; i++) {
        if (m_pDelayLines[i]) {
            m_pAllocator->Free(m_pDelayLines[i]);
            m_pDelayLines[i] = NULL;
        }
    }
    if (m_pBuffer) {
        m_pAllocator->Free(m_pBuffer);
        m_pBuffer = NULL;
    }
    AkPluginDelete(in_pAllocator, this);
    return AK_Success;
}

AKRESULT CAkFDNReverbFX::Reset() {
    if (m_pBuffer)
        AKPLATFORM::AkMemSet(m_pBuffer, 0, m_uBufferLength * sizeof(AkReal32));
    m_uBufferPos = 0;
    for (AkUInt32 i = 0; i < m_pParams->m_ParamsNonRTPC.uNumberOfDelays / 4; i++) {
        m_vFilterMem[i] = vdupq_n_f32(0.0f);
        if (m_pDelayLines[i])
            AKPLATFORM::AkMemSet(m_pDelayLines[i], 0, m_uDelayLengths[i][3] * 4 * sizeof(AkReal32));
    }
    m_fDCxn1 = 0.0f;
    m_fDCyn1 = 0.0f;
    return AK_Success;
}

AKRESULT CAkFDNReverbFX::GetPluginInfo(AkPluginInfo& out_rPluginInfo) {
    out_rPluginInfo.eType = AkPluginTypeEffect;
    out_rPluginInfo.bIsInPlace = true;
    out_rPluginInfo.bCanRunOnObjectConfig = false;
    out_rPluginInfo.uBuildVersion = AK_WWISESDK_VERSION_COMBINED;
    return AK_Success;
}

int fn_71009691B0(const void* in_pA, const void* in_pB) {
    return *static_cast<const AkUInt32*>(in_pA) - *static_cast<const AkUInt32*>(in_pB);
}

AKRESULT CAkFDNReverbFX::fn_71009691C0() { return AK_DataReady; }
