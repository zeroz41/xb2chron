#include "unit_7100A48490.h"
#include "unit_71009CF7B0.h"  // g_pRenderHook
#include "unit_71009F6DB0.h"  // TUnk_9FA500Record
#include "unit_7100A34280.h"  // TUnk_1CA668
#include "unit_71009743E0.h"  // AkNodeObjectKey (slots 12/14 take one by value)
#include "unit_7100A924E0.h"  // g_bVoiceRecountPending

// Wwise (Audiokinetic) 2024.1 sound engine: the node hierarchy's root TUnk_A4BE10 (it reads like the SDK's
// CAkParameterNodeBase; inferred). No symbols, RTTI or donor: names are placeholders. Its own translation unit: in
// one file with TUnk_E5C258's constructor and destructor, clang inlines the root's into them, the original calls them.

TUnk_A4BE10::TUnk_A4BE10()
    : m_pAuxData(0), m_pAuxList(0), m_pSubscriber(0), m_pChildData(0), m_pParent(0), m_pOutputBus(0),
      m_pPositioning(0), m_childList(this), m_childIndex(&m_childList), m_uMaxInstances(0), m_uNodeFlags(0),
      m_bOverrideParent(0), m_bActive(1), m_bPending(0), m_bStateBit0(0), m_bStateBit1(0), m_uStateBits2(0),
      m_bOverrideInherited(0), m_bOverrideProp41(0), m_bProp41Flag(0), m_bInherited(0), m_bStateBit9(0), m_bDestroying(0) {}

TUnk_A4BE10::~TUnk_A4BE10() {}

void TUnk_A4BE10::fn_7100A083E0() {
    m_bDestroying = 1;
    fn_7100A4BFC0();
    this->~TUnk_A4BE10();
    fn_710096C3B0(2, this);
}

void TUnk_A4BE10::fn_7100A4C710() {
    if (m_pChildData) {
        fn_7100976980();
        g_bVoiceRecountPending = true;
    }
}

AKRESULT TUnk_A4BE10::fn_7100A4CB50(TUnk_A4BE10* in_pChild) {
    return AK_NotImplemented;
}

AKRESULT TUnk_A4BE10::fn_7100A4CB60(AkNodeObjectKey in_id) {
    return AK_NotImplemented;
}

void TUnk_A4BE10::fn_7100A4CB70(TUnk_A4BE10* in_pChild) {}

void TUnk_A4BE10::fn_7100A4CB80(AkNodeObjectKey in_id) {}

void TUnk_A4BE10::fn_7100A4CC30(const AkNodeObjectKey* in_pKeys, AkUInt32 in_uCount) {}

void TUnk_A4BE10::fn_7100A4CC40() {}

void TUnk_A4BE10::fn_7100A4CC50() {}

void TUnk_A4BE10::fn_7100A4CC60() {
    if (m_pOutputBus) {
        m_pOutputBus->fn_7100A4CB70(this);
    }
}

void TUnk_A4BE10::fn_7100A4CC80(AkUInt32& io_uNumItems, TUnk_A4CC80Info* out_pInfos, AkUInt32& io_uIndex,
                                AkUInt32 in_iDepth) {}

bool TUnk_A4BE10::fn_7100A4CC90(TUnk_A70410* in_pGameObj, AkUInt32 in_playingID, AkInt32 in_transitionTime,
                                AkUInt32 in_eFadeCurve) {
    AkNodeActionParams params;
    params.m_pGameObj = in_pGameObj;
    params.m_pTargetNode = 0;
    params.m_bApplyToDynamicSequence = false;
    params.m_bIsFromBus = false;
    params.m_bIsMasterCall = false;
    params.m_bIsMasterResume = false;
    params.m_bApplyToStateTransitions = false;
    params.m_eFadeCurve = in_eFadeCurve;
    // The kind before the ids here (not in the two siblings): the original stores it before them.
    params.m_eType = 0;
    params.m_playingID = in_playingID;
    params.m_transitionTime = in_transitionTime;
    return fn_7100977330(params);
}

bool TUnk_A4BE10::fn_7100A4CCE0(TUnk_A70410* in_pGameObj, AkUInt32 in_playingID, AkInt32 in_transitionTime,
                                AkUInt32 in_eFadeCurve) {
    AkNodeActionParams params;
    params.m_pGameObj = in_pGameObj;
    params.m_pTargetNode = 0;
    params.m_bApplyToDynamicSequence = false;
    params.m_eFadeCurve = in_eFadeCurve;
    params.m_bIsFromBus = false;
    params.m_bIsMasterCall = false;
    params.m_bIsMasterResume = false;
    params.m_bApplyToStateTransitions = false;
    params.m_playingID = in_playingID;
    params.m_transitionTime = in_transitionTime;
    params.m_eType = 1;
    return fn_7100977330(params);
}

bool TUnk_A4BE10::fn_7100A4CD30(TUnk_A70410* in_pGameObj, AkUInt32 in_playingID, AkInt32 in_transitionTime,
                                AkUInt32 in_eFadeCurve) {
    AkNodeActionParams params;
    params.m_pGameObj = in_pGameObj;
    params.m_pTargetNode = 0;
    params.m_bApplyToDynamicSequence = false;
    params.m_eFadeCurve = in_eFadeCurve;
    params.m_bIsFromBus = false;
    params.m_bIsMasterCall = false;
    params.m_bIsMasterResume = false;
    params.m_bApplyToStateTransitions = false;
    params.m_playingID = in_playingID;
    params.m_transitionTime = in_transitionTime;
    params.m_eType = 2;
    return fn_7100977330(params);
}

void TUnk_A4BE10::fn_7100A4CD80(AkUInt32 in_id, AkReal32 in_fDelta, AkReal32 in_fValue) {
    if (fn_7100977080(in_id)) {
        TUnk_975C60Params params;
        params.m_eType = in_id;
        params.m_uValue = m_key;
        params.m_bIsFromBus = false;
        params.m_fDelta = in_fDelta;
        params.m_fValue = in_fValue;
        fn_7100975180(params);
    }
}

TUnk_E59980* TUnk_A4BE10::fn_7100A4CDF0() {
    if (m_pOutputBus) {
        return m_pOutputBus->fn_7100A4CDF0();
    }
    if (m_pParent) {
        return m_pParent->fn_7100A4CDF0();
    }
    return 0;
}

AkNodeAndBus TUnk_A4BE10::fn_7100A4CE20() {
    if (m_pOutputBus) {
        AkNodeAndBus result = {this, m_pOutputBus};
        return result;
    }
    if (m_pParent) {
        return m_pParent->fn_7100A4CE20();
    }
    AkNodeAndBus none = {0, 0};
    return none;
}

void TUnk_A4BE10::fn_7100A4CE60() {
    m_childList.fn_7100A0C220();
}

AkUInt32 TUnk_A4BE10::fn_7100A4CE70() {
    return 1;
}

AkUInt32 TUnk_A4BE10::fn_7100A4CE80() {
    return 2;
}

void TUnk_A4BE10::fn_7100A4CE90(const TUnk_9FA500Record& in_params, const TUnk_A4CE90Scope& in_scope,
                                TUnk_A39CA0* io_pData) {
    {  // the subscriber's own block: the original gives its stack slot to the scope copy below
        TUnk_A34460Subscriber subscriber(this, this, 0);
        g_pRenderHook->fn_7100A34460(subscriber, &m_ownedEntries, in_params, io_pData);
    }
    TUnk_A4CE90Scope scope = in_scope;
    scope.m_uNodeID = m_key;
    scope.m_bIsTarget = m_key == in_params.m_uTargetNodeID;
    TUnk_A4BE10* pParent = fn_7100975EB0();
    if (in_scope.m_bBusCheck && m_pOutputBus) {
        scope.m_bBusCheck = false;
        if (pParent) {
            pParent->fn_7100A4CE90(in_params, scope, io_pData);
        }
        m_pOutputBus->fn_7100A4CE90(in_params, scope, io_pData);
    } else if (pParent) {
        pParent->fn_7100A4CE90(in_params, scope, io_pData);
    }
}

AKRESULT TUnk_A4BE10::fn_7100A4CFA0(AkNodeArray<TUnk_A34BC0Item>* io_pOut, AkUInt32 in_uID) {
    m_ownedEntries.fn_7100A34BC0(in_uID, io_pOut);
    return AK_Success;
}
