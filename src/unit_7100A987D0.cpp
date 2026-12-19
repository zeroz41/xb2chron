#include "unit_7100ACD620.h"
#include "AkAudiolib/Common/AkHashTable.h"
#include "unit_71009F7060.h"  // TUnk_E59980 (the bus of a node's output)
#include "unit_7100ABA820.h"
#include "unit_7100A987D0.h"

#include "AK/Tools/Common/AkAtomic.h"
#include "AK/Tools/Common/AkLock.h"
#include "unit_7100A9FDC0.h"
#include "unit_7100AB7B20.h"
#include "unit_7100ACC4D0.h"
#include "unit_710096A780.h"
#include "AK/Tools/NX/AkPlatformFuncs.h"
#include "unit_7100A3BD60.h"
#include "unit_7100A924E0.h"
#include "unit_71009CF7B0.h"
#include "unit_71009DB180.h"
#include "nn/os.h"
#include "unit_7100A227E0.h"
#include "unit_7100AA8E90.h"
#include "unit_7100A0C9D0.h"
#include "unit_7100A70AE0.h"
#include "unit_7100A276B0.h"
#include "unit_7100A06DD0.h"
#include "unit_71009699A0.h"

// Wwise (Audiokinetic) lower engine (inferred CAkLEngine, see the header). The static initializer builds the globals
// in this order: the node and voice lists, the bit matrix, the lock, the deferred list.
LEngineArray<TUnk_E5F2D0*, 5> g_lengineNodes;
LEngineArray<TUnk_E5F870*, 5> g_lengineVoices;
TUnk_A9FDF0 g_lengineVoiceMatrix;
bool g_bLengineReleaseFeedback;
bool g_bLengineSkipBusGraph;
TUnk_E5F870** g_ppLengineHwVoices;
TUnk_1CBB40 g_lengineVoiceJobs;
CAkLock g_lengineLock;
AkUInt32 g_uLengineMode;
LEngineArray<void*, 5> g_lengineDeferred;
bool g_bLengineVoiceJobsStarted;

AKRESULT fn_7100A98850() {
    TUnk_AA8F70::fn_7100AA8E90();
    fn_7100AA1740();
    if (!fn_710096C310() || g_pStreamMgr == 0) {
        return AK_Fail;
    }
    // Each step's own result is answered when it fails (the original returns it, not AK_Fail).
    AKRESULT eResult = fn_7100AD0370();
    if (eResult == AK_Success) {
        eResult = fn_7100A0CA80();
    }
    if (eResult == AK_Success) {
        eResult = fn_7100A21C00();
    }
    if (eResult == AK_Success) {
        fn_7100A769C0();
        eResult = fn_7100A3E170();
    }
    if (eResult == AK_Success) {
        eResult = g_lengineVoiceMatrix.fn_7100A9FE80(0x40, 0x40);
    }
    if (eResult == AK_Success) {
        fn_7100A29540();
    }
    return eResult;
}

void fn_7100A988F0() {
    fn_7100A769F0();
    g_lengineDeferred.Term();
    fn_7100A21C80();
    g_lengineNodes.Term();
    g_lengineVoices.Term();
    g_lengineVoiceMatrix.fn_7100A9FE40();
    fn_7100A0D1F0();
    fn_7100A072C0();
    fn_7100AD0480();
}

void fn_7100A99A70() {}

void fn_7100A99A80() {}

bool fn_7100A99AA0() {
    return fn_7100A214F0(1) > 1;
}

void fn_7100A9D710() {}

void fn_7100A9A6D0(AkUInt32 in_key) {
    if (g_uLengineMode != 2) {
        g_uLengineMode = 2;
    }
}

void fn_7100A9A6F0(bool in_bFull) {
    if (g_uLengineMode != 2) {
        g_uLengineMode = in_bFull ? 2 : 1;
    }
}

// A node without inputs is processed here when it has an output whose device has nothing attached (shared by
// fn_7100A9EDC0 and its job; the name is not the original's).
static void ProcessNode(TUnk_E5F2D0* in_pNode) {
    in_pNode->fn_7100AC1520();
    if (in_pNode->m_pInputs == 0) {
        if (in_pNode->m_output.m_pDevice == 0 || in_pNode->m_output.m_pDevice->m_pOutputBus == 0) {
            if (TUnk_A3FA40* pOutput = in_pNode->m_output.fn_7100A3FA40()) {
                fn_7100A989A0(in_pNode, pOutput);
            }
        }
    }
}

AkJobResult fn_7100A9EA40(AkJobResult in_dependency, TUnk_E5F870** in_ppVoices, AkInt32* io_pIndex,
                          AkUInt32 in_uCount, AkUInt32 in_uArg) {
    AkUInt32 uJobs = in_uCount;
    if (fn_7100A214F0(1) < in_uCount) {
        uJobs = fn_7100A214F0(1);
    }
    AkJob* pJobs = static_cast<AkJob*>(__builtin_alloca(uJobs * sizeof(AkJob)));
    AkJobBuilder builder(pJobs, uJobs, "VoiceGraph", 1);
    AkAtomicStore32(io_pIndex, in_uCount);
    auto func = [io_pIndex, in_ppVoices] {
        AkInt32 iIndex;
        while ((iIndex = AkAtomicDec32(io_pIndex)) >= 0) {
            TUnk_E5F870* pVoice = in_ppVoices[iIndex];
            if (pVoice->m_state.m_eState == 0x2B) {
                fn_7100A9DBA0(pVoice);
            }
        }
        return AkJobResult();
    };
    for (AkUInt32 i = 0; i < uJobs; i++) {
        void* pMem;
        fn_7100A208C0(&pMem, &builder.m_deps[i], sizeof(TUnk_9E44C0Job<decltype(func)>),
                      alignof(TUnk_9E44C0Job<decltype(func)>), 0, in_uArg, 1);
        if (pMem) {
            new (pMem) TUnk_9E44C0Job<decltype(func)>(func);
        }
        builder.fn_7100A21520(builder.m_deps[i].m_handle);
    }
    return builder.fn_7100A21800();
}

AkJobResult fn_7100A9EB70(AkUInt32 in_uArg) {
    AkUInt32 uCount = g_lengineVoices.m_uLength;
    bool bAgain = fn_7100AD0610(g_ppLengineHwVoices, &uCount, in_uArg);
    AkJobResult result(1);
    if (uCount) {
        g_lengineVoiceJobs.m_iNextHwVoice = 0;
        result = fn_7100A9EA40(static_cast<AkJobResult&&>(result), g_ppLengineHwVoices,
                               &g_lengineVoiceJobs.m_iNextHwVoice, uCount, 11);
    }
    if (bAgain) {
        result = result.AkMakeJobAfter([in_uArg] { return fn_7100A9EB70(in_uArg); }, "CAkLEngine::ProcessHwVoices");
    }
    return result;
}

AkJobResult fn_7100A9EDC0(AkUInt32 in_uIndex) {
    TUnk_E5F2D0* pNode = g_lengineNodes.m_pItems[in_uIndex];
    AkJobResult dependency = pNode->fn_7100AC0040();
    if (dependency.m_handle != (unsigned long long)-1) {
        return dependency.AkMakeJobAfter(
            [pNode] {
                ProcessNode(pNode);
                return AkJobResult();
            },
            0, 12);
    }
    ProcessNode(pNode);
    return AkJobResult();
}

AkJobResult fn_7100A9E450(bool in_bSoftware) {
    AkUInt32 uFirst = (AkUInt32)-1;
    AkUInt32 uEnd = (AkUInt32)-1;
    bool bJoin = false;
    fn_7100A9DF80(in_bSoftware, &uFirst, &uEnd, &bJoin);
    AkJobResult results[2] = {AkJobResult(1), AkJobResult(1)};
    results[1] = AkJobResult::AkMakeJobNow(
        [] {
            fn_7100AD05E0(false);
            return AkJobResult();
        },
        "CAkLEngine::SendHWSourcesCommands::PreProcess");
    g_bLengineVoiceJobsStarted = true;
    if (in_bSoftware) {
        AkUInt32 uCount = AkMin(AkMin(uFirst, uEnd), g_lengineVoices.m_uLength);
        if (uCount) {
            g_lengineVoiceJobs.m_iNextVoice = 0;
            results[0] = fn_7100A9EA40(AkJobResult(1), g_lengineVoices.m_pItems, &g_lengineVoiceJobs.m_iNextVoice,
                                       uCount, 10);
        }
        if (uCount != g_lengineVoices.m_uLength) {
            g_ppLengineHwVoices = static_cast<TUnk_E5F870**>(
                fn_710096CE40(0, 0, g_lengineVoices.m_uLength * sizeof(TUnk_E5F870*), 8, "ProcessVoicesAsync"));
            if (g_ppLengineHwVoices) {
                AKPLATFORM::AkMemSet(g_ppLengineHwVoices, 0, g_lengineVoices.m_uLength * sizeof(TUnk_E5F870*));
                results[1] = results[1].AkMakeJobAfter([uCount] { return fn_7100A9EB70(uCount); },
                                                       "CAkLEngine::ProcessHwVoices");
            }
        }
    }
    if (bJoin) {
        results[1] = fn_7100A21540(results, 2, "CAkLEngine::JoinSwHwVoices", 1);
    }
    results[1] = results[1].AkMakeJobAfter(
        [uFirst, uEnd] {
            for (AkUInt32 i = uFirst; i < g_lengineVoices.m_uLength && i < uEnd; i++) {
                if (g_lengineVoices.m_pItems[i]->m_pSource->fn_7100993C30() == 1) {
                    g_lengineVoices.m_pItems[i]->fn_7100ACA140();
                }
            }
            fn_7100AD05E0(true);
            return AkJobResult();
        },
        "CAkLEngine::SendHWSourcesCommands::PostProcess");
    return fn_7100A21540(results, 2, "ProcessVoices WhenAll", 1).AkMakeJobAfter(
        [] {
            fn_7100A9DD20();
            return AkJobResult();
        },
        "CAkLEngine::PostRunVpls");
}

AkJobResult fn_7100A9E780(AkJobResult in_dependency) {
    AkUInt32 uNodes = g_lengineNodes.m_uLength;
    if (uNodes == 0 || g_bLengineSkipBusGraph) {
        return static_cast<AkJobResult&&>(in_dependency);
    }
    AkJob* pJobs = static_cast<AkJob*>(__builtin_alloca(uNodes * sizeof(AkJob)));
    AkJobBuilder builder(pJobs, uNodes, "AK BusTask Graph", 1);
    for (AkInt32 i = 0; i < (AkInt32)uNodes; i++) {
        auto func = [i] { return fn_7100A9EDC0(i); };
        void* pMem;
        fn_7100A208C0(&pMem, &builder.m_deps[i], sizeof(TUnk_9E44C0Job<decltype(func)>),
                      alignof(TUnk_9E44C0Job<decltype(func)>), 0, 12, 1);
        if (pMem) {
            new (pMem) TUnk_9E44C0Job<decltype(func)>(func);
        }
        builder.fn_7100A21520(builder.m_deps[i].m_handle);
    }
    AkInt32* pEdges = static_cast<AkInt32*>(__builtin_alloca(uNodes * sizeof(AkInt32)));
    AKPLATFORM::AkMemSet(pEdges, 0, uNodes * sizeof(AkInt32));
    for (TUnk_A9FDF0Iter it = g_lengineVoiceMatrix.fn_7100A9FC40(); it != g_lengineVoiceMatrix.fn_7100A9FDA0();
         it.fn_7100A9FD20()) {
        builder.fn_7100A217C0(it.m_uRow, it.m_uCol);
        pEdges[it.m_uRow]++;
    }
    for (AkUInt32 i = 0; i < uNodes; i++) {
        if (pEdges[i] < g_lengineNodes.m_pItems[i]->m_cInputs) {
            builder.fn_7100A217E0(i, in_dependency);
        }
    }
    builder.fn_7100A217E0(0, in_dependency);
    return builder.fn_7100A21800().AkMakeJobAfter(
        [] {
            EngineOwnerLockScope lock;
            g_bLengineVoiceJobsStarted = false;
            for (AkInt32 i = g_lengineNodes.m_uLength - 1; i >= 0; i--) {
                TUnk_E5F2D0* pNode = g_lengineNodes.m_pItems[i];
                pNode->fn_7100ABFAE0();
                if (g_bLengineReleaseFeedback) {
                    pNode->fn_7100AC0640();
                }
            }
            return AkJobResult();
        },
        "CAkLEngine::ReleaseBuffersAndFeedback");
}

AkJobResult fn_7100A9DE40() {
    bool bSoftware = g_uOutputState != 2 || g_bOutputSignaled;
    TUnk_1CA660* pFrameTicked = g_pFrameTicked;
    if (pFrameTicked->m_items.m_length) {
        pFrameTicked->m_iFrameTick = nn::os::GetSystemTick().GetInt64Value();
    }
    fn_7100A22540(static_cast<AkUInt16>(g_uNumSamplesPerFrame));  // the original loads it with ldrh
    fn_7100A9C720();
    fn_7100A94BA0();
    for (TUnk_A3FA40* pDevice = g_outputDevices.m_pFirst; pDevice; pDevice = pDevice->m_pNextItem) {
        pDevice->fn_7100A3D320();
    }
    AkJobResult voices = fn_7100A9E450(bSoftware);
    AkJobResult graph = bSoftware ? fn_7100A9E780(static_cast<AkJobResult&&>(voices))
                                  : static_cast<AkJobResult&&>(voices);
    return graph.AkMakeJobAfter(
        [] {
            EngineOwnerLockScope lock;
            g_bLengineVoiceJobsStarted = false;
            fn_7100A9ECA0();
            for (TUnk_A3FA40* pDevice = g_outputDevices.m_pFirst; pDevice; pDevice = pDevice->m_pNextItem) {
                if (pDevice->m_pSink && pDevice->m_pSink->IsStarved()) {
                    pDevice->m_pSink->ResetStarved();
                    AkUInt32 uTick = g_pAudioMgr->GetBufferTick();
                    if (g_uLastStarvationTick == 0 || uTick - g_uLastStarvationTick >= 9) {
                        g_uLastStarvationTick = uTick;
                        break;
                    }
                }
            }
            fn_7100A404E0();
            fn_7100A9DA40();
            return AkJobResult();
        },
        "CAkLEngine::SoftwarePerformEpilogue");
}

void fn_7100A99C80() {
    for (TUnk_E5F2D0** ppNode = g_lengineNodes.m_pItems; ppNode != g_lengineNodes.m_pItems + g_lengineNodes.m_uLength;
         ++ppNode) {
        TUnk_9FA300* pCtx = (*ppNode)->m_pCtx;
        if (pCtx) {
            pCtx->m_bCacheValid = false;
        }
    }
    for (TUnk_E5F870** ppVoice = g_lengineVoices.m_pItems;
         ppVoice != g_lengineVoices.m_pItems + g_lengineVoices.m_uLength; ++ppVoice) {
        TUnk_9FA300* pCtx = (*ppVoice)->m_pCtx;
        if (pCtx) {
            pCtx->m_bCacheValid = false;
        }
    }
}

AKRESULT fn_7100A9B2C0(TUnk_E5BE80* in_pCtx, TUnk_E5F870* in_pVoice) {
    AKRESULT eResult = in_pVoice->fn_7100AC55F0(in_pCtx);
    if (eResult == AK_FormatNotReady) {
        return eResult;
    }
    g_lengineVoicesNotConnected.Remove(in_pVoice);
    if (eResult == AK_Success) {
        return fn_7100A9AB20(in_pVoice);
    }
    fn_7100A228D0(in_pVoice, 0, 0);
    return AK_Fail;
}

void fn_7100A9DD20() {
    void* pMark = fn_7100969C00();
    AkUInt32 uNumVoices = g_lengineVoices.m_uLength;
    TUnk_AAF810** ppFilters = static_cast<TUnk_AAF810**>(fn_710096A220(uNumVoices * sizeof(TUnk_AAF810*), 8));
    TUnk_E5F870State** ppStates =
        static_cast<TUnk_E5F870State**>(fn_710096A220(uNumVoices * sizeof(TUnk_E5F870State*), 8));
    if (ppFilters && ppStates) {
        AkUInt32 uCount = 0;
        for (AkUInt32 i = 0; i < uNumVoices; ++i) {
            TUnk_E5F870* pVoice = g_lengineVoices.m_pItems[i];
            if (pVoice->m_state.m_eState == 0x2D || pVoice->m_state.m_eState == 0x11) {
                if (pVoice->m_state.m_pData) {
                    pVoice->fn_7100AC8380();
                    pVoice->fn_7100ACA220(&pVoice->m_state);
                    ppFilters[uCount] = &pVoice->m_passThrough.m_state;
                    ppStates[uCount] = &pVoice->m_state;
                    uCount++;
                }
            }
        }
        fn_7100AB46C0(uCount, ppFilters, 0, ppStates);
    }
    fn_7100969E20(pMark);
}

void fn_7100A9ECA0() {
    LEngineArray<TUnk_E5F870*, 5>::Iterator it;
    it.pItem = g_lengineVoices.m_pItems;
    while (it.pItem != g_lengineVoices.m_pItems + g_lengineVoices.m_uLength) {
        TUnk_E5F870* pVoice = *it.pItem;
        if (pVoice->m_state.m_eState != 0x2C) {
            if (pVoice->m_state.m_eState == 0x2E) {
                pVoice->fn_7100ACA320(&pVoice->m_state);
            } else {
                pVoice->fn_7100AC86C0();
            }
        }
        pVoice->fn_7100AC86D0();
        pVoice->fn_7100AC7F40(&pVoice->m_state);
        if (pVoice->m_eReleaseState == 2) {
            it = g_lengineVoices.Erase(it);
            fn_7100A228D0(pVoice, 0, 0);
        } else {
            ++it.pItem;
        }
    }
    g_ppLengineHwVoices = 0;
}

TUnk_E5F2D0* fn_7100A9B3A0(const TUnk_A2AB10& in_key) {
    for (TUnk_E5F2D0 **it = g_lengineNodes.m_pItems, **end = it + g_lengineNodes.m_uLength; it != end; ++it) {
        if ((*it)->m_output == in_key) {
            return *it;
        }
    }
    return 0;
}

void fn_7100A9A720(AkUInt32 in_pluginID, AkUInt32 in_id, AkUInt8 in_index) {
    for (TUnk_A3FA40* pDevice = g_outputDevices.m_pFirst; pDevice; pDevice = pDevice->m_pNextItem) {
        if (pDevice->IsDevice(in_pluginID, in_id)) {
            pDevice->fn_7100A3DCA0(in_index);
        }
    }
}

void fn_7100A9A7A0(AkUInt32 in_pluginID, AkUInt32 in_id, bool in_bFlag) {
    for (TUnk_A3FA40* pDevice = g_outputDevices.m_pFirst; pDevice; pDevice = pDevice->m_pNextItem) {
        if (pDevice->IsDevice(in_pluginID, in_id)) {
            pDevice->fn_7100A3B730(in_bFlag);
        }
    }
}

void fn_7100A9A820(AkUInt32 in_pluginID, AkUInt32 in_id, AkUInt8 in_index, bool in_bValue) {
    for (TUnk_A3FA40* pDevice = g_outputDevices.m_pFirst; pDevice; pDevice = pDevice->m_pNextItem) {
        if (pDevice->IsDevice(in_pluginID, in_id)) {
            pDevice->fn_7100A3DDE0(in_index, in_bValue);
        }
    }
}

// The id of the bus a node outputs to, 0 without one (fn_7100A2A920's body, inlined here; the name is not the
// original's).
static inline AkUInt32 NodeBusKey(TUnk_E5F2D0* in_pNode) {
    TUnk_E59980* pBus = in_pNode->m_output.m_pDevice;
    return pBus ? pBus->m_key : 0;
}

// Whether a node outputs to bus in_busID for in_pGameObj (any game object when null; the name is not the original's).
static inline bool IsNodeOfBus(TUnk_E5F2D0* in_pNode, AkUInt32 in_busID, const TUnk_A70410* in_pGameObj) {
    return NodeBusKey(in_pNode) == in_busID &&
           (!in_pGameObj || in_pNode->m_output.fn_7100A2A940() == in_pGameObj->m_id);
}

void fn_7100A9A040(AkUInt32 in_busID, bool in_bFlag, TUnk_A70410* in_pGameObj) {
    for (TUnk_E5F2D0** it = g_lengineNodes.m_pItems; it != g_lengineNodes.m_pItems + g_lengineNodes.m_uLength; ++it) {
        TUnk_E5F358* pNode = static_cast<TUnk_E5F358*>(*it);
        if (IsNodeOfBus(pNode, in_busID, in_pGameObj)) {
            pNode->fn_7100ABCA60(in_bFlag);
        }
    }
}

void fn_7100A9A140(AkUInt32 in_busID, AkUInt32 in_uValue, bool in_bFlag, TUnk_A70410* in_pGameObj) {
    for (TUnk_E5F2D0** it = g_lengineNodes.m_pItems; it != g_lengineNodes.m_pItems + g_lengineNodes.m_uLength; ++it) {
        TUnk_E5F358* pNode = static_cast<TUnk_E5F358*>(*it);
        if (IsNodeOfBus(pNode, in_busID, in_pGameObj)) {
            pNode->fn_7100ABCAB0(in_uValue, in_bFlag);
        }
    }
}

void fn_7100A9A240(AkUInt32 in_busID, TUnk_A70410* in_pGameObj) {
    for (TUnk_E5F2D0** it = g_lengineNodes.m_pItems; it != g_lengineNodes.m_pItems + g_lengineNodes.m_uLength; ++it) {
        TUnk_E5F358* pNode = static_cast<TUnk_E5F358*>(*it);
        if (IsNodeOfBus(pNode, in_busID, in_pGameObj)) {
            pNode->fn_7100ABCC80();
        }
    }
}

void fn_7100A99FA0(AkUInt32 in_busID) {
    for (TUnk_E5F2D0** it = g_lengineNodes.m_pItems; it != g_lengineNodes.m_pItems + g_lengineNodes.m_uLength; ++it) {
        TUnk_E5F2D0* pNode = *it;
        if (NodeBusKey(pNode) == in_busID && pNode->m_pCtx) {
            pNode->m_pCtx->fn_710097BCA0(false, 4);
        }
    }
}

void fn_7100A9A340(AkUInt32 in_busID, AkUInt32 in_id, AkReal32 in_fValue) {
    for (TUnk_E5F2D0** it = g_lengineNodes.m_pItems; it != g_lengineNodes.m_pItems + g_lengineNodes.m_uLength; ++it) {
        TUnk_E5F2D0* pNode = *it;
        if (NodeBusKey(pNode) == in_busID && pNode->m_pCtx) {
            pNode->m_pCtx->fn_71009FA770(in_id, in_fValue);
        }
    }
}

// Whether a node's output is a top-level one: its bus has no output bus, or (no bus) it has a device id.
static inline bool IsTopLevelOutput(const TUnk_A2AB10& in_output) {
    return in_output.m_pDevice ? !in_output.m_pDevice->m_pOutputBus : in_output.m_idDevice != 0;
}

void fn_7100A99BA0() {
    for (AkInt32 i = g_lengineNodes.m_uLength - 1; i >= 0; --i) {
        TUnk_E5F5A8* pNode = static_cast<TUnk_E5F5A8*>(g_lengineNodes.m_pItems[i]);
        if (pNode) {
            if (!pNode->m_pInputs && IsTopLevelOutput(pNode->m_output)) {
                TUnk_A3FA40* pDevice = pNode->m_output.fn_7100A3FA40();
                if (pDevice && (pDevice->m_pCaptureNode == pNode || !pDevice->m_pCaptureNode)) {
                    pDevice->fn_7100A3B590();
                }
            }
            AkDelete(5, pNode);
        }
    }
    g_lengineNodes.m_uLength = 0;
}

void fn_7100A9A5E0(AkUInt32 in_busID, AkUInt8 in_index, const TUnk_A70410* in_pGameObj) {
    for (TUnk_E5F2D0** it = g_lengineNodes.m_pItems; it != g_lengineNodes.m_pItems + g_lengineNodes.m_uLength; ++it) {
        TUnk_E5F358* pNode = static_cast<TUnk_E5F358*>(*it);
        if (IsNodeOfBus(pNode, in_busID, in_pGameObj)) {
            pNode->fn_7100ABC280(in_index);
        }
    }
}

AKRESULT fn_7100A9AB20(TUnk_E5F870* in_pVoice) {
    if (!in_pVoice->m_bSourceEnded || in_pVoice->fn_7100AC7780() == AK_Success) {
        TUnk_E5F870** it = g_lengineVoices.m_pItems;
        for (; it != g_lengineVoices.m_pItems + g_lengineVoices.m_uLength; ++it) {
            // Signed values (the original compares with b.ge).
            AkInt32 iValue = (*it)->m_pSource->fn_7100993C20();
            AkInt32 iNewValue = in_pVoice->m_pSource->fn_7100993C20();
            if (iValue >= iNewValue) {
                break;
            }
        }
        TUnk_E5F870** ppSlot = g_lengineVoices.Insert(it - g_lengineVoices.m_pItems);
        if (ppSlot) {
            *ppSlot = in_pVoice;
            fn_7100A9AE20(in_pVoice);
            return AK_Success;
        }
    }
    fn_7100A228D0(in_pVoice, 0, 0);
    return AK_Fail;
}

void fn_7100A9A3E0(TUnk_9EB7D0* in_pSlot) {
    for (TUnk_E5F2D0** it = g_lengineNodes.m_pItems; it != g_lengineNodes.m_pItems + g_lengineNodes.m_uLength; ++it) {
        TUnk_E5F358* pNode = static_cast<TUnk_E5F358*>(*it);
        for (AkUInt32 i = 0; i < pNode->m_entries.m_uLength; ++i) {
            TUnk_ABBAA0* pFx = pNode->m_entries.m_pItems[i].m_pEffect;
            if (pFx && pFx->m_inputs.m_length) {
                TUnk_E5F808* pInput = pFx->m_inputs.m_items[0];
                if (pInput->m_pContext && pInput->m_pContext->fn_7100AA0480(in_pSlot, pInput->m_pPlugin)) {
                    pFx->fn_7100ABB190(0);
                    break;
                }
            }
        }
    }
}

void fn_7100A9A4E0(const AkUInt8* in_pData) {
    for (TUnk_E5F2D0** it = g_lengineNodes.m_pItems; it != g_lengineNodes.m_pItems + g_lengineNodes.m_uLength; ++it) {
        TUnk_E5F358* pNode = static_cast<TUnk_E5F358*>(*it);
        for (AkUInt32 i = 0; i < pNode->m_entries.m_uLength; ++i) {
            TUnk_ABBAA0* pFx = pNode->m_entries.m_pItems[i].m_pEffect;
            if (pFx && pFx->m_inputs.m_length) {
                TUnk_E5F808* pInput = pFx->m_inputs.m_items[0];
                if (pInput->m_pContext && pInput->m_pContext->fn_7100AA0540(in_pData, pInput->m_pPlugin, true)) {
                    pFx->fn_7100ABB190(0);
                    break;
                }
            }
        }
    }
}

void fn_7100A99AE0() {
    for (LEngineArray<TUnk_E5F870*, 5>::Iterator it = {g_lengineVoices.m_pItems};
         it.pItem != g_lengineVoices.m_pItems + g_lengineVoices.m_uLength;) {
        TUnk_E5F870* pVoice = *it.pItem;
        it = g_lengineVoices.Erase(it);
        fn_7100A228D0(pVoice, 0, 0);
    }
    fn_7100A99BA0();
    fn_7100A22760();
}
