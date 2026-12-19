#include "unit_7100A2B760.h"
#include "unit_7100A31FE0.h"  // TUnk_E5B720
#include "unit_710097EF80.h"  // TUnk_SwitchAware
#include "unit_7100A34280.h"  // g_pRenderHook's class
#include "unit_7100A39CA0.h"  // TUnk_A39CA0
#include "unit_71009F6DB0.h"  // TUnk_9FA500Record

bool TUnk_E5B600::fn_7100A2DD10(const TUnk_9FA500Record& in_trigger) {
    // Both bytes read up front: the parameter is tested before the type (tst, then ccmp with 0x90).
    AkUInt8 uType = in_trigger.m_event.m_byType;
    AkUInt8 uParam = in_trigger.m_event.m_byVelocity;
    if (uType == 0) {
        return true;
    }
    return uType == 0x90 && uParam != 0;
}

bool TUnk_E5B660::fn_7100A2DD10(const TUnk_9FA500Record& in_trigger) {
    AkInt32 eScope = m_props.GetPropValue(0x10, 1);
    AkUInt8 uType = in_trigger.m_event.m_byType;
    if (uType == 0) {
        return eScope == 1;
    }
    if (in_trigger.m_eKind != 3 && eScope == 1 && uType != 0x80) {
        return true;
    }
    if (eScope == 2) {
        if (uType == 0x80) {
            return true;
        }
        if (uType == 0x90) {
            return in_trigger.m_event.m_byVelocity == 0;
        }
    }
    return false;
}

bool TUnk_E5B6C0::fn_7100A2DD10(const TUnk_9FA500Record& in_trigger) {
    AkInt32 eScope = m_props.GetPropValue(0x10, 1);
    AkUInt8 uType = in_trigger.m_event.m_byType;
    if (uType == 0) {
        return eScope == 1;
    }
    if (in_trigger.m_eKind != 3 && eScope == 1 && uType != 0x80) {
        return true;
    }
    if (eScope == 2) {
        if (uType == 0x80) {
            return true;
        }
        if (uType == 0x90) {
            return in_trigger.m_event.m_byVelocity == 0;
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
    TUnk_E5B720Ptr* ppCtx = m_ctxs.Get(io_key);
    if (ppCtx && *ppCtx) {
        out_fValue = (*ppCtx)->m_fValue;
        return true;
    }
    out_fValue = 0.0f;
    return false;
}

AKRESULT TUnk_E5B5A0::fn_7100A2BF40(TUnk_SwitchAware* in_pSubscriber) {
    TUnk_SwitchRtpcKey key = *in_pSubscriber->fn_710097F0C0();
    TUnk_E5B720Ptr* ppCtx = m_ctxs.Get(key);
    if (ppCtx && *ppCtx) {
        return (*ppCtx)->m_subscribers.Add(in_pSubscriber);
    }
    return m_listA.Add(in_pSubscriber);
}

AKRESULT TUnk_E5B5A0::fn_7100A2C220(TUnk_SwitchAware* in_pSubscriber) {
    TUnk_SwitchRtpcKey key = *in_pSubscriber->fn_710097F0C0();
    TUnk_E5B720Ptr* ppCtx = m_ctxs.Get(key);
    if (ppCtx && *ppCtx) {
        (*ppCtx)->m_subscribers.Remove(in_pSubscriber);
    } else {
        m_listA.Remove(in_pSubscriber);
    }
    return AK_Success;
}

void TUnk_E5B5A0::fn_7100A2CDE0(TUnk_E5B720* in_pCtx) {
    TUnk_E5B720Ptr* ppParent = 0;
    TUnk_E5B720Ptr* ppCtx = m_ctxs.GetExact(in_pCtx->m_rtpcKey, &ppParent, 0);
    if (ppCtx && *ppCtx) {
        TUnk_E5B720* pCtx = *ppCtx;
        TUnk_E5B5A0List<TUnk_SwitchAware>* pList = (ppParent && *ppParent) ? &(*ppParent)->m_subscribers : &m_listA;
        AkNodeArray<TUnk_E5B5A0ListItem<TUnk_SwitchAware> >& subscribers = pCtx->m_subscribers.m_items;
        for (AkNodeArray<TUnk_E5B5A0ListItem<TUnk_SwitchAware> >::Iterator it = subscribers.BeginIt();
             it != subscribers.EndIt();) {
            if (pList->m_items.FindEx(*it) == pList->m_items.EndIt()) {
                (*it).m_eState = pList->m_uPass;
                pList->m_items.AddLast(*it);
            }
            subscribers.EraseSwap(it);
        }
        if (m_ctxs.Unset(in_pCtx->m_rtpcKey)) {
            g_pRenderHook->fn_7100A34EA0(m_key, &in_pCtx->m_rtpcKey, 0);
            if (--in_pCtx->m_iRefCount == 0) {
                AkDelete(0, in_pCtx);
            }
        }
    }
}

// Not identical (about 14 words: the original loads the children count once before the key test, ours in each
// branch); kept as the only emitter of the walk's object/playing/target level instances (fn_7100A31920,
// fn_7100A31A80, fn_7100A31BC0: identical). The lambda gives the instances internal linkage, which lets the root
// level inline here as in the original.
void TUnk_E5B5A0::fn_7100A2CCE0(TUnk_SwitchRtpcKey& in_key) {
    TUnk_SwitchRtpcKey key;
    m_ctxs.ForEach(in_key, key, key, [](TUnk_E5B720* in_pCtx, const TUnk_SwitchRtpcKey& in_rKey) {
        if (in_rKey.m_key) {
            in_pCtx->fn_7100A330A0();
        }
    });
}

// Not identical (about 230 words: the original inlines fn_7100A2C8D0, whose own body is not matched yet, so it is
// called here); kept as the only emitter of the tree's Set instances (fn_7100A2F900, fn_7100A30D60, fn_7100A30FE0
// identical).
AKRESULT TUnk_E5B5A0::fn_7100A2C4C0(const TUnk_A34460Subscriber& in_subscriber, const TUnk_9FA500Record& in_params,
                                    TUnk_A39CA0* io_pData, TUnk_E5B720** out_ppCtx, bool* out_pbMoved,
                                    bool* out_pbStarted) {
    *out_pbMoved = false;
    *out_pbStarted = false;
    AkInt32 eScope = m_props.GetPropValue(0, 0);
    if ((AkInt32)in_subscriber.m_eKind > eScope) {
        eScope = in_subscriber.m_eKind;
    }
    TUnk_SwitchRtpcKey key;
    key.GameObj() = in_params.m_pGameObj;
    key.PlayingID() = in_params.m_playingID;
    key.Target() = in_params.m_uTargetKey;
    in_params.m_event.GetNoteAndChannel(key.Note(), key.Channel());
    key.Voice() = in_params.m_pVoice;
    fn_7100A2C8D0(eScope, key);

    bool bExists = false;
    TUnk_E5B720Ptr* ppParent = 0;
    TUnk_E5B720Ptr* ppCtx = m_ctxs.Set(key, &bExists, &ppParent);
    if (!ppCtx) {
        m_ctxs.Unset(key);
        return AK_InsufficientMemory;
    }
    TUnk_E5B720* pCtx = fn_7100A2C9B0(*ppCtx, in_params, in_subscriber, eScope, key, out_pbMoved, out_pbStarted);
    if (!pCtx) {
        if (!*ppCtx) {
            m_ctxs.Unset(key);
        }
        *out_ppCtx = 0;
        return AK_Fail;
    }
    if (*ppCtx != pCtx) {
        ++pCtx->m_iRefCount;
        if (TUnk_E5B720* pOld = *ppCtx) {
            if (--pOld->m_iRefCount == 0) {
                AkDelete(0, pOld);
            }
        }
        *ppCtx = pCtx;
    }
    AKRESULT eResult = AK_Success;
    if (io_pData) {
        if (!io_pData->m_pShared) {
            io_pData->fn_7100A39E40();
            if (!io_pData->m_pShared) {
                eResult = AK_Fail;
            }
        }
        if (io_pData->m_pShared) {
            eResult = io_pData->m_pShared->fn_7100A393C0(pCtx, in_params, in_subscriber);
            if (eResult == AK_Success) {
                if (io_pData->m_iId != -1 && io_pData->m_pShared) {
                    io_pData->m_pShared->fn_7100A39560(io_pData->m_iId);
                }
            }
        }
    }
    *out_ppCtx = pCtx;
    if (*out_pbMoved) {
        TUnk_E5B5A0List<TUnk_SwitchAware>& rFrom = (ppParent && *ppParent) ? (*ppParent)->m_subscribers : m_listA;
        rFrom.fn_7100A194E0((*ppCtx)->m_subscribers, key);
    }
    if (*out_pbStarted) {
        pCtx->fn_7100A32AA0();
    }
    return eResult;
}
