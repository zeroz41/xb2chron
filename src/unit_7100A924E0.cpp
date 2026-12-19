#include "unit_7100A924E0.h"
#include "AkAudiolib/Common/AkHashTable.h"  // fn_7100A21DE0
#include "unit_71009DB180.h"  // g_pAudioMgr, fn_7100AD0460
#include "unit_7100A987D0.h"  // fn_7100A9A3E0, fn_7100A9A4E0

void fn_7100A924E0() {}

void fn_7100A924F0() {}

void fn_7100A92500() {}

void fn_7100A92510() {}

void fn_7100A92520() {}

TUnk_1CBA30::VoiceList TUnk_1CBA30::s_voices;
TUnk_1CBA30::NodeArray TUnk_1CBA30::s_nodes;
bool TUnk_1CBA30::s_bNodesDirty;
AkStatePoolList<TUnk_1CBA30::VoiceCmd> TUnk_1CBA30::s_cmds;
CAkLock TUnk_1CBA30::s_lock;
AkUInt32 TUnk_1CBA30::s_uVirtualCount;
AkUInt32 TUnk_1CBA30::s_uCountB;
AkUInt32 TUnk_1CBA30::s_uMaxDangerousVoices;
AkNodeGrowArray<TUnk_1CBAC8*> TUnk_1CBA30::s_limiters;
TUnk_1CBAC8 TUnk_1CBA30::s_globalLimiter(256, true, true);

void TUnk_1CBA30::fn_7100A92B80() {
    fn_7100AD0460();
    while (TUnk_E5BE80* pVoice = s_voices.m_pFirst) {
        if (!pVoice->m_pNextVoice) {
            s_voices.m_pLast = NULL;
        }
        s_voices.m_pFirst = pVoice->m_pNextVoice;
        pVoice->m_pNextVoice = NULL;
        --s_voices.m_uCount;
        fn_7100A21DE0(pVoice);
        pVoice->fn_7100A425A0(false);
        AkDelete(0, pVoice);
    }
    s_voices.m_uCount = 0;
    s_voices.m_pLast = NULL;
    s_voices.m_pFirst = NULL;
    s_nodes.term();
    s_cmds.Term();
    s_globalLimiter.m_voices.term();
    s_limiters.term();
}

AKRESULT TUnk_1CBA30::fn_7100A92740(TUnk_A4BE10* in_pNode) {
    TUnk_A4BE10** ppNode = s_nodes.addLast();
    if (!ppNode) {
        return AK_InsufficientMemory;
    }
    *ppNode = in_pNode;
    return AK_Success;
}

void TUnk_1CBA30::fn_7100A92920(TUnk_A4BE10* in_pNode) {
    NodeArray::Iterator it = s_nodes.FindEx(in_pNode);
    if (it != s_nodes.End()) {
        *it = NULL;
        s_bNodesDirty = true;
    }
}

void TUnk_1CBA30::fn_7100A929A0() {
    if (s_bNodesDirty) {
        AkUInt32 uLength = s_nodes.m_length;
        TUnk_A4BE10** pItems = s_nodes.m_items;
        for (AkUInt32 i = 0; i < uLength; ++i) {
            if (pItems[i] == NULL) {
                --uLength;
                pItems[i] = pItems[uLength];
            }
        }
        if (!s_nodes.Resize(uLength)) {
            s_bNodesDirty = false;
            return;
        }
        s_bNodesDirty = false;
    }
}

bool TUnk_1CBA30::fn_7100A93350(TUnk_E5C258* in_pNode, TUnk_E54428* in_pInstigator, AkUInt32* out_eBehavior) {
    AkUInt32 eQueue;
    AkUInt32 eBehavior = in_pNode->fn_7100A4A820(eQueue);
    *out_eBehavior = eBehavior;
    if (eBehavior == 3) {
        if (!in_pInstigator || in_pNode->fn_7100A083C0() == 3) {
            eBehavior = 2;
        } else {
            eBehavior = in_pNode->fn_7100A53120(in_pInstigator) ? 2 : 1;
        }
        *out_eBehavior = eBehavior;
    }
    return eBehavior != 1;
}

void TUnk_1CBA30::fn_7100A934D0(TUnk_E5C258* in_pNode, TUnk_E5BE80** io_ppVoice, bool in_bCounted,
                                TUnk_A70410* in_pGameObj) {
    if (*io_ppVoice) {
        if (!in_bCounted) {
            (*io_ppVoice)->m_bPlayCountReleased = true;
        }
        (*io_ppVoice)->fn_7100A425A0(true);
        if (*io_ppVoice) {
            AkDelete(0, *io_ppVoice);
        }
        *io_ppVoice = NULL;
    } else if (in_bCounted) {
        TUnk_A4ACF0Params params;
        params.m_pGameObj = in_pGameObj;
        in_pNode->fn_7100A4AE90(params);
    }
}

AKRESULT TUnk_1CBA30::fn_7100A933F0(TUnk_A4BE10* in_pNode, TUnk_A70410* in_pGameObj, AKRESULT in_eCheck,
                                     bool in_bVirtualOk, AkUInt32* out_eReason, TUnk_E5BE80* in_pVoice,
                                     bool in_bAllowKick, AkReal32 in_fPriority) {
    TUnk_A4ACF0Params params;
    params.m_fPriority = in_fPriority;
    params.m_pVoice = in_pVoice;
    params.m_bAllowKick = !in_pVoice->m_bNoKick && in_bAllowKick;
    params.m_pGameObj = in_pGameObj;
    params.m_pLimiters = &in_pVoice->m_limiters;
    AKRESULT eResult = in_pNode->fn_7100A4ACF0(params, true, false);
    if (eResult == AK_Fail) {
        *out_eReason = 28;
        return AK_PartialSuccess;
    }
    if (in_eCheck == AK_MustBeVirtualized || eResult == AK_MustBeVirtualized) {
        in_pVoice->m_bForceVirtual = true;
        if (!in_bVirtualOk) {
            *out_eReason = 28;
            return AK_PartialSuccess;
        }
    }
    return in_pVoice->fn_7100A422C0();
}

AKRESULT TUnk_1CBA30::fn_7100A93B60(AkUInt32* out_eReason, AkReal32 in_fPriority) {
    *out_eReason = 29;
    return fn_7100A94560(in_fPriority);
}

void TUnk_1CBA30::fn_7100A93B70(TUnk_E5BE80* in_pVoice) {
    in_pVoice->m_pNextVoice = NULL;
    if (s_voices.m_pFirst == NULL) {
        s_voices.m_pFirst = in_pVoice;
    } else {
        s_voices.m_pLast->m_pNextVoice = in_pVoice;
    }
    s_voices.m_pLast = in_pVoice;
    ++s_voices.m_uCount;
}

void TUnk_1CBA30::fn_7100A93FE0() {
    --s_uVirtualCount;
}

void TUnk_1CBA30::fn_7100A94000() {
    ++s_uCountB;
}

void TUnk_1CBA30::fn_7100A94020() {
    --s_uCountB;
}

void TUnk_1CBA30::fn_7100A94AE0(TUnk_1CBAC8* in_pLimiter) {
    AkNodeGrowArray<TUnk_1CBAC8*>::Iterator it = s_limiters.FindEx(in_pLimiter);
    if (it != s_limiters.End()) {
        s_limiters.Erase(it);
    }
}

void TUnk_1CBA30::fn_7100A949A0(TUnk_9EB7D0* in_pSlot) {
    for (TUnk_E5BE80* pVoice = s_voices.m_pFirst; pVoice; pVoice = pVoice->m_pNextVoice) {
        if (pVoice->fn_7100A45840(in_pSlot)) {
            TUnk_CtxTransition trans = {0, 4};
            pVoice->fn_7100A42E70(trans, true);
            g_pAudioMgr->fn_71009E1280(pVoice->m_pNode, nullptr, 0);
        }
    }
    fn_7100A9A3E0(in_pSlot);
}

void TUnk_1CBA30::fn_7100A94A40(const AkUInt8* in_pData) {
    for (TUnk_E5BE80* pVoice = s_voices.m_pFirst; pVoice; pVoice = pVoice->m_pNextVoice) {
        pVoice->fn_7100A459F0(in_pData, true, false);
    }
    fn_7100A9A4E0(in_pData);
}

void fn_7100A94BA0() {
    if (g_bVoiceRecountPending) {
        for (TUnk_E5BE80* pVoice = TUnk_1CBA30::s_voices.m_pFirst; pVoice; pVoice = pVoice->m_pNextVoice) {
            pVoice->fn_7100A42980(false);
            pVoice->m_bForceVirtual = false;
        }
        g_bVoiceRecountPending = false;
    } else {
        for (TUnk_E5BE80* pVoice = TUnk_1CBA30::s_voices.m_pFirst; pVoice; pVoice = pVoice->m_pNextVoice) {
            pVoice->m_bForceVirtual = false;
        }
    }
    for (AkNodeGrowArray<TUnk_1CBAC8*>::Iterator it = TUnk_1CBA30::s_limiters.Begin();
         it != TUnk_1CBA30::s_limiters.End(); ++it) {
        if (*it) {
            (*it)->fn_7100A4BC60();
        }
    }
}

void TUnk_1CBA30::fn_7100A94700(TUnk_E5BE80* in_pVoice, AkUInt32 in_eCommand, AkUInt32 in_uArg, AkReal32 in_fArg) {
    AkAutoLock<CAkLock> lock(s_lock);
    VoiceCmd* pCmd = s_cmds.AddLast();
    if (!pCmd) {
        fn_7100A947E0();
        // Not tested again: the original writes through the second answer unchecked.
        pCmd = s_cmds.AddLast();
    }
    pCmd->m_pVoice = in_pVoice;
    pCmd->m_eCommand = in_eCommand;
    pCmd->m_uArg = in_uArg;
    pCmd->m_fArg = in_fArg;
}

void TUnk_1CBA30::fn_7100A947E0() {
    AkAutoLock<CAkLock> lock(s_lock);
    while (s_cmds.m_ulNumListItems != 0) {
        VoiceCmd& cmd = s_cmds.m_pFirst->Item;
        cmd.m_pVoice->fn_7100A44330(cmd.m_eCommand, cmd.m_uArg, cmd.m_fArg);
        if (cmd.m_eCommand == 4) {
            s_voices.Remove(cmd.m_pVoice);
            TUnk_E5BE80* pVoice = cmd.m_pVoice;
            fn_7100A21DE0(pVoice);
            pVoice->fn_7100A425A0(false);
            AkDelete(0, pVoice);
        }
        s_cmds.RemoveFirst();
    }
}
