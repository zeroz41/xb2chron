#include "unit_7100ACD620.h"
#include "AkAudiolib/Common/AkHashTable.h"
#include "unit_7100ABA820.h"
#include "unit_7100A987D0.h"

#include "AK/Tools/Common/AkAtomic.h"
#include "AK/Tools/Common/AkLock.h"
#include "unit_7100A9FDC0.h"
#include "unit_7100AB7B20.h"

// Wwise (Audiokinetic) lower engine (inferred CAkLEngine, see the header). The static initializer builds the globals
// in this order: the node and voice lists, the bit matrix, the lock, the deferred list.
LEngineArray<TUnk_E5F2D0*> g_lengineNodes;
LEngineArray<TUnk_1CBB20Item*> g_lengineVoices;
TUnk_A9FDF0 g_lengineVoiceMatrix;
TUnk_1CBB20Item** g_ppLengineHwVoices;
TUnk_1CBB40 g_lengineVoiceJobs;
CAkLock g_lengineLock;
LEngineArray<void*> g_lengineDeferred;

void fn_7100A99A70() {}

void fn_7100A99A80() {}

bool fn_7100A99AA0() {
    return fn_7100A214F0(1) > 1;
}

void fn_7100A9D710() {}

// A node without inputs is processed here when it has an output whose device has nothing attached (shared by
// fn_7100A9EDC0 and its job; the name is not the original's).
static void ProcessNode(TUnk_E5F2D0* in_pNode) {
    in_pNode->fn_7100AC1520();
    if (in_pNode->m_pInputs == 0) {
        if (in_pNode->m_output.m_pDevice == 0 || in_pNode->m_output.m_pDevice->m_pActive == 0) {
            if (TUnk_A3FA40* pOutput = in_pNode->m_output.fn_7100A3FA40()) {
                fn_7100A989A0(in_pNode, pOutput);
            }
        }
    }
}

AkJobResult fn_7100A9EA40(AkJobResult in_dependency, TUnk_1CBB20Item** in_ppVoices, AkInt32* io_pIndex,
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
            TUnk_1CBB20Item* pVoice = in_ppVoices[iIndex];
            if (pVoice->m_eState == 0x2B) {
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
