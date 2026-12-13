#include "unit_7100A2B760.h"
#include "unit_7100A31FE0.h"  // TUnk_E5B720
#include "unit_710097EF80.h"  // TUnk_SwitchAware
#include "unit_7100A34280.h"  // g_pRenderHook's class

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

AKRESULT TUnk_E5B5A0::fn_7100A2BF40(TUnk_SwitchAware* in_pSubscriber) {
    TUnk_SwitchRtpcKey key = *in_pSubscriber->fn_710097F0C0();
    TUnk_E5B720** ppCtx = m_ctxs.Get(key);
    if (ppCtx && *ppCtx) {
        return (*ppCtx)->m_subscribers.Add(in_pSubscriber);
    }
    return m_listA.Add(in_pSubscriber);
}

AKRESULT TUnk_E5B5A0::fn_7100A2C220(TUnk_SwitchAware* in_pSubscriber) {
    TUnk_SwitchRtpcKey key = *in_pSubscriber->fn_710097F0C0();
    TUnk_E5B720** ppCtx = m_ctxs.Get(key);
    if (ppCtx && *ppCtx) {
        (*ppCtx)->m_subscribers.Remove(in_pSubscriber);
    } else {
        m_listA.Remove(in_pSubscriber);
    }
    return AK_Success;
}

void TUnk_E5B5A0::fn_7100A2CDE0(TUnk_E5B720* in_pCtx) {
    TUnk_E5B720** ppParent = 0;
    TUnk_E5B720** ppCtx = m_ctxs.GetExact(in_pCtx->m_rtpcKey, &ppParent, 0);
    if (ppCtx && *ppCtx) {
        TUnk_E5B720* pCtx = *ppCtx;
        TUnk_E5B5A0List<TUnk_SwitchAware>* pList = (ppParent && *ppParent) ? &(*ppParent)->m_subscribers : &m_listA;
        AkNodeArray<TUnk_E5B5A0ListItem<TUnk_SwitchAware> >& subscribers = pCtx->m_subscribers.m_items;
        for (AkNodeArray<TUnk_E5B5A0ListItem<TUnk_SwitchAware> >::Iterator it = subscribers.BeginIt();
             it != subscribers.EndIt();) {
            if (pList->m_items.FindEx(*it) == pList->m_items.EndIt()) {
                (*it).m_eState = pList->m_uFlags >> 2;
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
