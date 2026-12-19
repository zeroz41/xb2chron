#include "unit_7100A89490.h"

// Wwise state manager (lead: AkStateMgr.cpp); see unit_7100A89490.h.

TUnk_A89490::TUnk_A89490() : m_bNotifying(false), m_bSwitchRemoved(false) {}

TUnk_A89490::~TUnk_A89490() {}

AKRESULT TUnk_A89490::fn_7100A894E0() {
    AKRESULT eResult = m_switches.Init(8);
    if (eResult == AK_Success) {
        eResult = m_triggers.Init(8);
    }
    return eResult;
}

void TUnk_A89490::fn_7100A895A0() {
    fn_7100A89680(false);
    m_stateGroups.Term();
    m_switches.Term();
    m_triggers.Term();
}

AKRESULT TUnk_A89490::fn_7100A89680(bool in_bOnlyUnused) {
    AkStateMap<AkUInt32, TUnk_StateGroupInfo*>::Iterator it = m_stateGroups.Begin();
    while (it != m_stateGroups.End()) {
        TUnk_StateGroupInfo* pInfo = (*it).item;
        if (!in_bOnlyUnused || !pInfo->m_pFirstMember) {
            pInfo->Term();
            AkDelete(2, pInfo);
            it = m_stateGroups.EraseSwap(it);
        } else {
            ++it;
        }
    }
    return AK_Success;
}

AKRESULT TUnk_A89490::fn_7100A89A40(AkUInt32 in_groupID) {
    if (m_stateGroups.Exists(in_groupID)) {
        return AK_Success;
    }
    TUnk_StateGroupInfo* pInfo = AkNew(2, TUnk_StateGroupInfo());
    if (!pInfo) {
        return AK_Fail;
    }
    if (!m_stateGroups.Set(in_groupID, pInfo)) {
        // The SDK's AkDelete tests the pointer (here read again after Set took its address); AkDelete of
        // unit_710096A780.h does not, hence the test.
        pInfo->Term();
        if (pInfo) {
            AkDelete(2, pInfo);
        }
        return AK_Fail;
    }
    return AK_Success;
}

AKRESULT TUnk_A89490::fn_7100A89DC0(AkUInt32 in_groupID, TUnk_StateAware* in_pMember) {
    TUnk_StateGroupInfo** ppInfo = m_stateGroups.Exists(in_groupID);
    if (!ppInfo) {
        return AK_InvalidStateGroup;
    }
    TUnk_StateGroupInfo* pInfo = *ppInfo;
    if (!pInfo->m_pFirstMember) {
        pInfo->m_pFirstMember = in_pMember;
        in_pMember->m_pNextItem = 0;
    } else {
        in_pMember->m_pNextItem = pInfo->m_pFirstMember;
        pInfo->m_pFirstMember = in_pMember;
    }
    return AK_Success;
}

AKRESULT TUnk_A89490::fn_7100A89E40(AkUInt32 in_groupID, AkInt32 in_transitionTime) {
    TUnk_StateGroupInfo** ppInfo = m_stateGroups.Exists(in_groupID);
    if (!ppInfo) {
        return AK_InvalidStateGroup;
    }
    (*ppInfo)->m_defaultTransitionTime = in_transitionTime;
    return AK_Success;
}

AKRESULT TUnk_A89490::fn_7100A89EC0(AkUInt32 in_groupID, TUnk_StateAware* in_pMember) {
    TUnk_StateGroupInfo** ppInfo = m_stateGroups.Exists(in_groupID);
    if (!ppInfo) {
        return AK_InvalidStateGroup;
    }
    TUnk_StateGroupInfo* pInfo = *ppInfo;
    TUnk_StateAware* pPrev = 0;
    TUnk_StateAware* pItem = pInfo->m_pFirstMember;
    while (pItem && pItem != in_pMember) {
        pPrev = pItem;
        pItem = pItem->m_pNextItem;
    }
    if (pItem) {
        TUnk_StateAware* pNext = pItem->m_pNextItem;
        if (pInfo->m_pFirstMember == pItem) {
            pInfo->m_pFirstMember = pNext;
        } else {
            pPrev->m_pNextItem = pNext;
        }
    }
    return AK_Success;
}

AKRESULT TUnk_A89490::fn_7100A89F80(AkUInt32 in_groupID, AkUInt32 in_stateFrom, AkUInt32 in_stateTo, AkInt32 in_time,
                                     bool in_bBothWays) {
    TUnk_StateGroupInfo** ppInfo = m_stateGroups.Exists(in_groupID);
    if (!ppInfo) {
        return AK_InvalidStateGroup;
    }
    TUnk_StateTransition transition;
    transition.m_stateFrom = in_stateFrom;
    transition.m_stateTo = in_stateTo;
    if (!(*ppInfo)->m_transitions.Set(transition, in_time)) {
        return AK_InsufficientMemory;
    }
    if (in_bBothWays) {
        transition.m_stateFrom = in_stateTo;
        transition.m_stateTo = in_stateFrom;
        if (!(*ppInfo)->m_transitions.Set(transition, in_time)) {
            return AK_InsufficientMemory;
        }
    }
    return AK_Success;
}

void TUnk_A89490::fn_7100A8A1C0(AkUInt32 in_groupID, AkUInt32 in_stateID, bool in_bSkipTransitionTime,
                                bool in_bSkipExtension) {
    TUnk_StateGroupInfo** ppInfo = m_stateGroups.Exists(in_groupID);
    if (!ppInfo) {
        return;
    }
    TUnk_StateGroupInfo* pInfo = *ppInfo;
    if (!in_bSkipExtension) {
        fn_7100A8A360(in_groupID, pInfo->m_actualState, in_stateID);
        if (g_pExternalStateHandler && !in_bSkipTransitionTime && g_pExternalStateHandler(in_groupID, in_stateID)) {
            return;
        }
    }
    AkInt32 transitionTime = 0;
    if (!in_bSkipTransitionTime) {
        if (pInfo->m_actualState == in_stateID) {
            return;
        }
        TUnk_StateTransition transition;
        transition.m_stateFrom = pInfo->m_actualState;
        transition.m_stateTo = in_stateID;
        AkInt32* pTime = pInfo->m_transitions.Exists(transition);
        transitionTime = pTime ? *pTime : pInfo->m_defaultTransitionTime;
    }
    for (TUnk_StateAware* pMember = pInfo->m_pFirstMember; pMember; pMember = pMember->m_pNextItem) {
        pMember->fn_7100A88660(in_groupID, in_stateID, transitionTime);
    }
    pInfo->m_actualState = in_stateID;
}

AKRESULT TUnk_A89490::fn_7100A8A360(AkUInt32 in_groupID, AkUInt32 in_stateFrom, AkUInt32 in_stateTo) {
    if (in_stateFrom == in_stateTo) {
        return AK_Success;
    }
    m_bNotifying = true;
    for (AkStatePoolList<TUnk_RegisteredSwitch>::ListItem* pItem = m_switches.m_pFirst; pItem;
         pItem = pItem->pNextItem) {
        if (pItem->Item.m_groupID != in_groupID) {
            continue;
        }
        TUnk_SwitchAware* pSwitch = pItem->Item.m_pSwitch;
        if (pSwitch) {
            // The switches take a default game-object key.
            TUnk_SwitchRtpcKey key;
            key.GameObj() = 0;
            key.PlayingID() = 0;
            key.Target() = 0;
            key.Channel() = 0xFF;
            key.Note() = 0xFF;
            key.Voice() = 0;
            AkUInt32 stateFrom = in_stateFrom;
            AkUInt32 stateTo = in_stateTo;
            TUnk_SwitchArg arg;
            arg.m_groupID = in_groupID;
            arg.m_eGroupType = 3;  // a state group
            pSwitch->fn_710097F0E0(arg, &key, &stateFrom, &stateTo);
        }
    }
    if (m_bSwitchRemoved) {
        AkStatePoolList<TUnk_RegisteredSwitch>::ListItem* pPrev = 0;
        AkStatePoolList<TUnk_RegisteredSwitch>::ListItem* pItem = m_switches.m_pFirst;
        while (pItem) {
            if (!pItem->Item.m_pSwitch) {
                pItem = m_switches.Erase(pItem, pPrev);
            } else {
                pPrev = pItem;
                pItem = pItem->pNextItem;
            }
        }
        m_bSwitchRemoved = false;
    }
    m_bNotifying = false;
    return AK_Success;
}

AkUInt32 TUnk_A89490::fn_7100A8A520(AkUInt32 in_groupID) {
    TUnk_StateGroupInfo** ppInfo = m_stateGroups.Exists(in_groupID);
    if (!ppInfo) {
        return 0;
    }
    return (*ppInfo)->m_actualState;
}

AKRESULT TUnk_A89490::fn_7100A8A580(TUnk_SwitchAware* in_pSwitch, AkUInt32 in_groupID) {
    if (!in_pSwitch) {
        return AK_InvalidParameter;
    }
    TUnk_RegisteredSwitch* pReg = m_switches.AddLast();
    if (!pReg) {
        return AK_InsufficientMemory;
    }
    pReg->m_pSwitch = in_pSwitch;
    pReg->m_groupID = in_groupID;
    return AK_Success;
}

AKRESULT TUnk_A89490::fn_7100A8A660(TUnk_SwitchAware* in_pSwitch) {
    AkStatePoolList<TUnk_RegisteredSwitch>::ListItem* pPrev = 0;
    AkStatePoolList<TUnk_RegisteredSwitch>::ListItem* pItem = m_switches.m_pFirst;
    while (pItem) {
        if (pItem->Item.m_pSwitch == in_pSwitch) {
            if (!m_bNotifying) {
                pItem = m_switches.RemoveItem(pItem, pPrev);
            } else {
                // Removed once the walk ends.
                AkStatePoolList<TUnk_RegisteredSwitch>::ListItem* pNext = pItem->pNextItem;
                pItem->Item.m_pSwitch = 0;
                m_bSwitchRemoved = true;
                pPrev = pItem;
                pItem = pNext;
            }
        } else {
            pPrev = pItem;
            pItem = pItem->pNextItem;
        }
    }
    return AK_Success;
}

AKRESULT TUnk_A89490::fn_7100A8A790(TUnk_TriggerAware* in_pTrigger, TUnk_A70410* in_pGameObj) {
    TUnk_RegisteredTrigger* pReg = m_triggers.AddLast();
    if (!pReg) {
        return AK_Fail;
    }
    pReg->m_pTrigger = in_pTrigger;
    pReg->m_triggerID = 0;
    pReg->m_pGameObj = in_pGameObj;
    return AK_Success;
}

AKRESULT TUnk_A89490::fn_7100A8A860(TUnk_TriggerAware* in_pTrigger) {
    AkStatePoolList<TUnk_RegisteredTrigger>::ListItem* pPrev = 0;
    AkStatePoolList<TUnk_RegisteredTrigger>::ListItem* pItem = m_triggers.m_pFirst;
    while (pItem) {
        if (pItem->Item.m_pTrigger == in_pTrigger) {
            pItem = m_triggers.Erase(pItem, pPrev);
        } else {
            pPrev = pItem;
            pItem = pItem->pNextItem;
        }
    }
    return AK_Success;
}

void TUnk_A89490::fn_7100A8A960(AkUInt32 in_triggerID, TUnk_A70410* in_pGameObj) {
    for (AkStatePoolList<TUnk_RegisteredTrigger>::ListItem* pItem = m_triggers.m_pFirst; pItem;
         pItem = pItem->pNextItem) {
        if ((pItem->Item.m_triggerID == 0 || pItem->Item.m_triggerID == in_triggerID) &&
            (!in_pGameObj || pItem->Item.m_pGameObj == in_pGameObj)) {
            pItem->Item.m_pTrigger->fn_7100972B80(in_triggerID);
        }
    }
}

// ---- The switch watchers (table lbl_7100E5E3F8); see TUnk_E5E3F8 in unit_7100A89490.h. The other members are
// not identical yet (lane a51b wip).

void TUnk_E5E3F8::fn_710097F0E0(TUnk_SwitchArg in_arg, TUnk_SwitchRtpcKey* in_pKey, const AkUInt32* in_pOldValue,
                                const AkUInt32* in_pValue) {
    AkAutoLock<CAkLock> lock(s_lock);
    TUnk_WatchedSwitchArray args;
    fn_7100A8ABC0(in_arg.m_groupID, *in_pValue, &args);
    fn_7100A8AF40(&args);
}

void fn_7100A8B220() {}

TUnk_SwitchRtpcKey* TUnk_E5E3F8::fn_710097F0C0() { return &m_key; }

AkUInt32* TUnk_PinnedIdArray::fn_7100A8C280(AkUInt32 in_uIndex) {
    AkUInt32 cItems = m_length;
    if (cItems >= m_reserved) {
        if (!GrowArray()) {
            return 0;
        }
    }
    if (cItems < m_reserved) {
        if (in_uIndex < m_length) {
            AKPLATFORM::AkMemMove(m_items + in_uIndex + 1, m_items + in_uIndex,
                                  (m_length - in_uIndex) * sizeof(AkUInt32));
        }
        ++m_length;
        return m_items + in_uIndex;
    }
    return 0;
}


CAkLock TUnk_E5E3F8::s_lock;
TUnk_SwitchWatcherList TUnk_E5E3F8::s_watchers;
