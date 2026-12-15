// Wwise (Audiokinetic) 2024.1 code of unit_7100A13620 (no symbols, no RTTI): the switch watchers (unit_7100A13620.h)
// and the game object's registry hand-offs. The names are not the original's.
#include "unit_7100A13620.h"
#include "unit_71009F6DB0.h"  // TUnk_A70410
#include "classes/TUnk_1CA628.h"
#include "unit_71009CF7B0.h"  // g_pObjectRegistry
#include "unit_710096A780.h"  // AkDelete
#include "unit_7100A70AE0.h"  // SpatialComponentBase
#include "unit_710097EF80.h"  // g_pSwitchMgr
#include "classes/TUnk_A17B50.h"  // TUnk_A17170
#include "unit_7100A13620_ptr.h"  // TUnk_A14340Ptr (file-local)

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

AKRESULT TUnk_SwitchMgr::fn_7100A138E0() {
    m_lock.fn_710096A5E0();
    AKRESULT eResult = AK_InsufficientMemory;
    if (m_entries[0].fn_7100A13A40(g_akHashPrimes[5]) && m_entries[1].fn_7100A13A40(g_akHashPrimes[1]) &&
        m_entries[2].fn_7100A13A40(g_akHashPrimes[3])) {
        TUnk_SwitchArg arg;
        arg.m_groupID = 0x83;
        arg.m_eGroupType = 1;
        if (fn_7100A15200(arg, 64.0f)) {
            eResult = AK_Success;
        }
    }
    m_lock.UnlockWrite();
    return eResult;
}

AKRESULT TUnk_SwitchMgr::fn_7100A140C0(TUnk_SwitchArg in_arg, TUnk_E5ACE0* in_pWatcher) {
    m_lock.fn_710096A5E0();
    AKRESULT eResult;
    if (in_arg.m_eGroupType != 4) {
        TUnk_A17B50* pEntry = m_entries[in_arg.m_eGroupType].Exists(in_arg.m_groupID);
        if (!pEntry) {
            pEntry = fn_7100A15550(in_arg);
        }
        if (pEntry) {
            eResult = pEntry->m_listeners.Add(in_pWatcher);
        } else {
            eResult = AK_IDNotFound;
        }
    } else {
        TUnk_A14340Ptr pParam(in_arg.m_groupID);
        if (pParam) {
            eResult = pParam->m_listB.Add(in_pWatcher);
        } else {
            eResult = AK_IDNotFound;
        }
    }
    m_lock.UnlockWrite();
    return eResult;
}

AkUInt32 TUnk_SwitchMgr::fn_7100A144C0(TUnk_SwitchArg in_arg, TUnk_SwitchAware* in_pMonitor) {
    m_lock.fn_710096A5E0();
    AKRESULT eResult;
    if (in_arg.m_eGroupType == 4) {
        // The original takes the lock again around the parameter's part (an inlined helper's own lock).
        m_lock.fn_710096A5E0();
        {
            TUnk_A14340Ptr pParam(in_arg.m_groupID);
            if (pParam) {
                eResult = pParam->fn_7100A2BF40(in_pMonitor);
            } else {
                eResult = AK_IDNotFound;
            }
        }
        m_lock.UnlockWrite();
    } else if (in_arg.m_eGroupType == 3) {
        eResult = g_pStateMgr->fn_7100A8A580(in_pMonitor, in_arg.m_groupID);
    } else {
        TUnk_A17B50* pEntry = m_entries[in_arg.m_eGroupType].Exists(in_arg.m_groupID);
        if (!pEntry) {
            pEntry = fn_7100A15550(in_arg);
        }
        if (pEntry) {
            eResult = pEntry->fn_7100A17E80(in_pMonitor);
        } else {
            eResult = AK_IDNotFound;
        }
    }
    m_lock.UnlockWrite();
    return eResult;
}

AKRESULT TUnk_SwitchMgr::fn_7100A14680(TUnk_SwitchArg in_arg, TUnk_E5ACE0* in_pWatcher) {
    m_lock.fn_710096A5E0();
    AKRESULT eResult;
    if (in_arg.m_eGroupType != 4) {
        TUnk_A17B50* pEntry = m_entries[in_arg.m_eGroupType].Exists(in_arg.m_groupID);
        if (pEntry) {
            pEntry->m_listeners.Remove(in_pWatcher);
            eResult = AK_Success;
        } else {
            eResult = AK_IDNotFound;
        }
    } else {
        TUnk_A14340Ptr pParam(in_arg.m_groupID);
        if (pParam) {
            pParam->m_listB.Remove(in_pWatcher);
            eResult = AK_Success;
        } else {
            eResult = AK_IDNotFound;
        }
    }
    m_lock.UnlockWrite();
    return eResult;
}

AKRESULT TUnk_SwitchMgr::fn_7100A14860(TUnk_SwitchArg in_arg, TUnk_SwitchAware* in_pMonitor) {
    m_lock.fn_710096A5E0();
    AKRESULT eResult;
    if (in_arg.m_eGroupType == 4) {
        // The original takes the lock again around the parameter's part (an inlined helper's own lock).
        m_lock.fn_710096A5E0();
        {
            TUnk_A14340Ptr pParam(in_arg.m_groupID);
            if (pParam) {
                eResult = pParam->fn_7100A2C220(in_pMonitor);
            } else {
                eResult = AK_IDNotFound;
            }
        }
        m_lock.UnlockWrite();
    } else if (in_arg.m_eGroupType == 3) {
        eResult = g_pStateMgr->fn_7100A8A660(in_pMonitor);
    } else {
        TUnk_A17B50* pEntry = m_entries[in_arg.m_eGroupType].Exists(in_arg.m_groupID);
        if (pEntry) {
            eResult = pEntry->fn_7100A18060(in_pMonitor);
        } else {
            eResult = AK_IDNotFound;
        }
    }
    m_lock.UnlockWrite();
    return eResult;
}

AKRESULT TUnk_SwitchMgr::fn_7100A14A00(TUnk_SwitchArg in_arg, TUnk_SwitchRtpcKey& in_key, AkReal32 in_fValue,
                                       const TUnk_A179A0Options* in_pOptions, AkUInt32 in_uFlags, bool in_bRelease) {
    m_lock.fn_710096A5E0();
    AKRESULT eResult;
    TUnk_A17B50* pEntry = m_entries[in_arg.m_eGroupType].Exists(in_arg.m_groupID);
    if (!pEntry) {
        pEntry = fn_7100A15550(in_arg);
    }
    if (pEntry) {
        if (!pEntry->m_pWatcher) {
            bool bExists = false;
            TUnk_A177E0Number value;
            value.m_fValue = in_fValue;
            eResult = pEntry->fn_7100A17480(in_key, &value, &bExists, in_pOptions, in_uFlags, in_bRelease);
        } else {
            eResult = AK_Fail;
        }
    } else {
        eResult = AK_InsufficientMemory;
    }
    m_lock.UnlockWrite();
    return eResult;
}

AKRESULT TUnk_SwitchMgr::fn_7100A14B60(TUnk_SwitchArg in_arg, TUnk_SwitchRtpcKey& in_key,
                                       const TUnk_A179A0Options* in_pOptions, bool in_bNotify) {
    m_lock.fn_710096A5E0();
    AKRESULT eResult;
    if (m_sRemoveDepth <= 0) {
        TUnk_A17B50* pEntry = m_entries[in_arg.m_eGroupType].Exists(in_arg.m_groupID);
        if (pEntry) {
            ++m_sRemoveDepth;
            eResult = pEntry->fn_7100A185F0(in_key, in_pOptions, in_bNotify);
            --m_sRemoveDepth;
        } else {
            eResult = AK_IDNotFound;
        }
    } else {
        eResult = AK_Fail;
    }
    m_lock.UnlockWrite();
    return eResult;
}

AKRESULT TUnk_SwitchMgr::fn_7100A15060(AkUInt32 in_id, const TUnk_SwitchRtpcKey* in_pKey, AkReal32& out_fValue,
                                       TUnk_SwitchRtpcKey* io_pKey) {
    m_lock.LockRead();
    AKRESULT eResult;
    {
        TUnk_A14340Ptr pParam(in_id);
        if (pParam) {
            eResult = pParam->GetValue(in_pKey, out_fValue, io_pKey) ? AK_Success : AK_PartialSuccess;
        } else {
            eResult = AK_IDNotFound;
        }
    }
    m_lock.UnlockRead();
    return eResult;
}

bool TUnk_SwitchMgr::fn_7100A15200(TUnk_SwitchArg in_arg, AkReal32 in_fValue) {
    m_lock.fn_710096A5E0();
    bool bResult;
    TUnk_A17B50* pEntry = GetOrAddEntry(in_arg);
    if (pEntry) {
        TUnk_A177E0Number value;
        value.m_fValue = in_fValue;
        pEntry->fn_7100A181C0(&value);
        bResult = true;
    } else {
        bResult = false;
    }
    m_lock.UnlockWrite();
    return bResult;
}

bool TUnk_SwitchMgr::fn_7100A15460(TUnk_SwitchArg in_arg, const TUnk_A171C0Ramp& in_ramp) {
    m_lock.fn_710096A5E0();
    bool bResult;
    TUnk_A17B50* pEntry = GetOrAddEntry(in_arg);
    if (pEntry) {
        pEntry->m_ramp = in_ramp;
        bResult = true;
    } else {
        bResult = false;
    }
    m_lock.UnlockWrite();
    return bResult;
}

void TUnk_SwitchMgr::fn_7100A15660(TUnk_SwitchArg in_arg, AkUInt32 in_uParam) {
    m_lock.fn_710096A5E0();
    TUnk_A17B50* pEntry = GetOrAddEntry(in_arg);
    if (pEntry) {
        pEntry->m_uBuiltInParam = in_uParam;
        fn_7100A15780(in_arg);
        if (in_uParam) {
            m_builtInBindings[in_uParam].AddLast(in_arg);
        }
    }
    m_lock.UnlockWrite();
}

TUnk_A17B50* TUnk_SwitchMgr::fn_7100A15550(TUnk_SwitchArg in_arg) {
    if (in_arg.m_eGroupType == 8 || in_arg.m_groupID == 0) {
        return 0;
    }
    TUnk_A17B50* pEntry = AkNew(16, TUnk_A17B50(in_arg));
    if (!pEntry) {
        return 0;
    }
    if (!m_entries[in_arg.m_eGroupType].Set(pEntry)) {
        AkDelete(16, pEntry);
        return 0;
    }
    return pEntry;
}

AKRESULT TUnk_SwitchMgr::fn_7100A15C20(TUnk_SwitchArg in_param, TUnk_SwitchArg in_arg, TUnk_9DA4A0::Point* in_pPoints,
                                       AkUInt32 in_uNumPoints) {
    if (in_param.m_eGroupType == 8 || in_param.m_groupID == 0) {
        return AK_InvalidParameter;
    }
    if (in_arg.m_eGroupType == 8 || in_arg.m_groupID == 0) {
        return AK_InvalidParameter;
    }
    m_lock.fn_710096A5E0();
    AKRESULT eResult;
    TUnk_A17B50* pEntry = GetOrAddEntry(in_arg);
    if (pEntry) {
        pEntry->fn_7100A18950(TUnk_E5ACE0::fn_7100A19340(in_param, pEntry, in_pPoints, in_uNumPoints));
        eResult = AK_Success;
    } else {
        eResult = AK_InsufficientMemory;
    }
    m_lock.UnlockWrite();
    return eResult;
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

TUnk_A17170::TUnk_A17170(TUnk_A17B50* in_pEntry, TUnk_SwitchRtpcKey& in_key) : m_pEntry(in_pEntry) {
    m_key.m_key = in_key.GameObj();
    m_key.m_next.m_key = in_key.PlayingID();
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
