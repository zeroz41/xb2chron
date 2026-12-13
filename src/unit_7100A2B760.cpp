#include "unit_7100A2B760.h"
#include "unit_7100A31FE0.h"  // TUnk_E5B720

bool TUnk_E5B600::fn_7100A2DD10(const TUnk_E5B5A0Trigger& in_trigger) {
    // Both bytes read up front: the parameter is tested before the type (tst, then ccmp with 0x90).
    AkUInt8 uType = in_trigger.m_uMidiType;
    AkUInt8 uParam = in_trigger.m_uMidiParam;
    if (uType == 0) {
        return true;
    }
    return uType == 0x90 && uParam != 0;
}

bool TUnk_E5B660::fn_7100A2DD10(const TUnk_E5B5A0Trigger& in_trigger) {
    AkInt32 eScope = m_props.GetPropValue(0x10, 1);
    AkUInt8 uType = in_trigger.m_uMidiType;
    if (uType == 0) {
        return eScope == 1;
    }
    if (in_trigger.m_eMode != 3 && eScope == 1 && uType != 0x80) {
        return true;
    }
    if (eScope == 2) {
        if (uType == 0x80) {
            return true;
        }
        if (uType == 0x90) {
            return in_trigger.m_uMidiParam == 0;
        }
    }
    return false;
}

bool TUnk_E5B6C0::fn_7100A2DD10(const TUnk_E5B5A0Trigger& in_trigger) {
    AkInt32 eScope = m_props.GetPropValue(0x10, 1);
    AkUInt8 uType = in_trigger.m_uMidiType;
    if (uType == 0) {
        return eScope == 1;
    }
    if (in_trigger.m_eMode != 3 && eScope == 1 && uType != 0x80) {
        return true;
    }
    if (eScope == 2) {
        if (uType == 0x80) {
            return true;
        }
        if (uType == 0x90) {
            return in_trigger.m_uMidiParam == 0;
        }
    }
    return false;
}

TUnk_E5B5A0::~TUnk_E5B5A0() {
    m_rtpcs.fn_7100A6ABC0();
    m_ctxs.Term();
}

bool TUnk_E5B5A0::fn_7100A2CC60() {
    if (m_eKind == 0) {
        return false;
    }
    return m_props.GetPropValue(1, 1) != 0;
}

bool TUnk_E5B5A0::fn_7100A2C460(TUnk_SwitchRtpcKey& io_key, AkReal32& out_fValue) {
    TUnk_E5B720** ppCtx = m_ctxs.Get(io_key);
    if (ppCtx && *ppCtx) {
        out_fValue = (*ppCtx)->m_fValue;
        return true;
    }
    out_fValue = 0.0f;
    return false;
}
