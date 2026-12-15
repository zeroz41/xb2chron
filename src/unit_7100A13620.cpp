// Wwise (Audiokinetic) 2024.1 code of unit_7100A13620 (no symbols, no RTTI): the switch watchers (unit_7100A13620.h)
// and the game object's registry hand-offs. The names are not the original's.
#include "unit_7100A13620.h"
#include "unit_71009F6DB0.h"  // TUnk_A70410
#include "unit_7100A66EA0.h"  // TUnk_1CA628
#include "unit_71009CF7B0.h"  // g_pObjectRegistry
#include "unit_710096A780.h"  // AkDelete
#include "unit_7100A70AE0.h"  // SpatialComponentBase
#include "unit_710097EF80.h"  // g_pSwitchMgr
#include "classes/TUnk_A17B50.h"  // TUnk_A17170

// The component slots are cleared in the body: the original stores the count and the flag first.
TUnk_A70410::TUnk_A70410(AkUInt64 in_id) : m_id(in_id), m_lRef(1), m_bInRegistry(true) {
    m_pPositions = 0;
    m_pOtherComponent = 0;
    m_pLinkedComp = 0;
    for (AkUInt32 i = 0; i < 2; ++i) {
        m_pMidComponents[i] = 0;
    }
    m_pKeyedValues = 0;
    m_pTracker = 0;
    m_pLateComponents[0] = 0;
    m_pLateComponents[1] = 0;
    m_pTracked = 0;
}

void fn_7100A13660(SpatialComponentBase*& io_pComponent) {
    if (io_pComponent) {
        AkDelete(4, io_pComponent);
    }
    io_pComponent = 0;
}

void TUnk_A70410::fn_7100A138A0() {
    g_pObjectRegistry->fn_7100A67C20(this);
}

void TUnk_A70410::fn_7100A138C0() {
    g_pObjectRegistry->fn_7100A67D20(this);
}

TUnk_E5ACA8::~TUnk_E5ACA8() {
    for (TUnk_WatchedSwitchArray::Iterator it = m_args.BeginIt(); it != m_args.EndIt(); ++it) {
        g_pSwitchMgr->fn_7100A14860(*it, this);
    }
    m_args.term();
}

void TUnk_E5ACA8::fn_7100A16DE0(TUnk_SwitchArg in_arg) {
    if (m_args.Exists(in_arg)) {
        g_pSwitchMgr->fn_7100A14860(in_arg, this);
        m_args.Unset(in_arg);
    }
}

void TUnk_E5ACA8::fn_7100A16EE0() {
    for (TUnk_WatchedSwitchArray::Iterator it = m_args.BeginIt(); it != m_args.EndIt(); ++it) {
        g_pSwitchMgr->fn_7100A14860(*it, this);
    }
    m_args.m_length = 0;
}

TUnk_A17170::~TUnk_A17170() {
    if (m_pTransition) {
        g_pTransitionManager->fn_7100A91EC0(m_pTransition, this);
        m_pTransition = 0;
    }
    m_bReleaseAtEnd = false;
    m_pEntry = 0;
}

AkUInt32 TUnk_SwitchMgr::fn_7100A16260(TUnk_SwitchRtpcKey* in_pKey, TUnk_SwitchArg in_arg) {
    if (in_arg.m_eGroupType == 3) {
        return g_pStateMgr->fn_7100A8A520(in_arg.m_groupID);
    }
    TUnk_SwitchArg arg;
    arg.m_groupID = in_arg.m_groupID;
    arg.m_eGroupType = 2;
    // The switch value is kept in the float's bits (read back unconverted).
    union {
        AkReal32 fValue;
        AkUInt32 uValue;
    } value;
    AKRESULT eResult = fn_7100A14C60(arg, in_pKey, value.fValue, 0);
    return eResult == AK_Success ? value.uValue : 0;
}
