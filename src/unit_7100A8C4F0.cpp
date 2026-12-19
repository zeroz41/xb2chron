// Wwise (Audiokinetic) 2024.1 code with no symbols: the switch container (see unit_7100A8C4F0.h; the names are not
// the original's).
#include "unit_7100A8C4F0.h"

#include "AkAudiolib/Common/AkSystemOutputMeta.h"

TUnk_E5E418::TUnk_E5E418()
    : m_ulGroupID(0), m_eGroupType(2), m_ulDefaultSwitch(0), m_bContinuousValidation(0), m_bFlag(false),
      m_uContextCount(0), m_pFirstContext(0) {}

TUnk_E5E418::~TUnk_E5E418() {
    m_pFirstContext = 0;
    m_uContextCount = 0;
    m_params.term();
    m_switchList.fn_7100A8C600();
}

TUnk_E5E418* TUnk_E5E418::fn_7100A8D7E0() {
    return AkNew(2, TUnk_E5E418());
}

bool TUnk_E5E418::fn_71009772D0(AkNodeActionParams& io_params) {
    return fn_7100A8E3E0(io_params);
}

bool TUnk_E5E418::fn_7100A3A190() {
    return m_bFlag;
}

bool TUnk_E5E418::fn_7100A53120(TUnk_E54428* in_pNode) {
    if (m_bFlag) {
        return true;
    }
    return TUnk_E5B8A0::fn_7100A53120(in_pNode);
}

// The metadata plug-in's parameter object (AkSystemOutputMeta.h): its constructors, destructor and table are in
// this unit's split (the rest of its members start AkSystemOutputMeta.cpp).
TUnk_E5E858::TUnk_E5E858() {}

TUnk_E5E858::~TUnk_E5E858() {}

TUnk_E5E858::TUnk_E5E858(const TUnk_E5E858& in_rCopy) {
    m_iValue = in_rCopy.m_iValue;
    m_paramChangeHandler.SetAllParamChanges();
}
