// Wwise (Audiokinetic) code with no symbols: the engine's index-12 objects (vtable lbl_7100E5E928).
#include "unit_7100A96280.h"

#include <arm_neon.h>

#include "AkAudiolib/Common/AkVBAP.h"

// The VBAP map's gains (TUnk_A95170, AkAudiolib/Common/AkVBAP.h). They continue the SDK's AkVBAP.cpp; the current
// split starts this unit with them.

// Normalizes the raw gains to unit power: each gain over their sum, then its square root (estimates, four at a time).
void TUnk_A95170::fn_7100A96280(AkUInt32 in_uNumChannels, AkReal32* out_pVolumes, AkReal32 in_fAzimuth,
                                AkReal32 in_fElevation) {
    fn_7100A96440(in_uNumChannels, out_pVolumes, in_fAzimuth, in_fElevation);
    if (in_uNumChannels == 0) {
        return;
    }
    AkReal32 fSum = 0.0f;
    for (AkUInt32 i = 0; i < in_uNumChannels; i++) {
        fSum += out_pVolumes[i];
    }
    if (fSum > 0.0f) {
        AkReal32 fInv = 1.0f / fSum;
        for (AkUInt32 i = 0; i < in_uNumChannels; i++) {
            out_pVolumes[i] *= fInv;
        }
        // The square roots four at a time, over the channel count rounded up to a multiple of four.
        float32x4_t* pVolumes = reinterpret_cast<float32x4_t*>(out_pVolumes);
        float32x4_t* pEnd = reinterpret_cast<float32x4_t*>(out_pVolumes + ((in_uNumChannels + 3) & ~3));
        for (; pVolumes < pEnd; pVolumes++) {
            *pVolumes = vrecpeq_f32(vrsqrteq_f32(*pVolumes));
        }
    }
}

// fn_7100A96440, fn_7100A96680 and fn_7100A96780 (the gains themselves) are in the lane's wip: a few instructions
// differ (the 2D pair loop's induction variable, the scheduling of one constant).

TUnk_E5E928::TUnk_E5E928() {
    m_id = 0;
    m_fAbsorptionOffset = 0.0f;
    m_fAbsorptionLow = 0.0f;
    m_fAbsorptionMidLow = 0.0f;
    m_fAbsorptionMidHigh = 0.0f;
    m_fAbsorptionHigh = 0.0f;
    m_fScattering = 0.0f;
}

void TUnk_E5E928::fn_7100A96950(AkInt32 in_eParam, AkReal32 in_fValue) {
    switch (in_eParam) {
    case 0:
        m_fAbsorptionOffset = in_fValue;
        break;
    case 1:
        m_fAbsorptionLow = in_fValue;
        break;
    case 2:
        m_fAbsorptionMidLow = in_fValue;
        break;
    case 3:
        m_fAbsorptionMidHigh = in_fValue;
        break;
    case 4:
        m_fAbsorptionHigh = in_fValue;
        break;
    case 5:
        m_fScattering = in_fValue;
        break;
    }
}

void TUnk_E5E928::fn_7100A969C0() {
}

AKRESULT TUnk_E5E928::fn_7100A969E0(AkUInt32 in_id, const TUnk_E5E928Params* in_pParams) {
    AKRESULT eResult = AK_Success;
    TUnk_E5E928* pFound = g_pIndex->m_items[12].fn_71009E04C0<TUnk_E5E928>(in_id);
    if (!pFound) {
        TUnk_A1F540 lock;
        bool bExisted = false;
        TUnk_E5E928* pTexture = fn_7100A96D40(&g_pIndex->m_items[12], in_id, &bExisted);
        if (!pTexture) {
            // 91: no SDK enumerator is declared for it yet (inferred AK_DuplicateUniqueID)
            eResult = bExisted ? static_cast<AKRESULT>(91) : AK_InsufficientMemory;
        } else if (!bExisted) {
            *static_cast<TUnk_E5E928Params*>(pTexture) = *in_pParams;
        }
    }
    return eResult;
}

AkUInt32 TUnk_E5E928::fn_7100A083C0() {
    return 7;
}

AkUInt32 TUnk_E5E928::fn_7100A083D0() {
    return 23;
}

void TUnk_E5E928::fn_7100A08420() {
    fn_7100A1F340(this, 12);
}
