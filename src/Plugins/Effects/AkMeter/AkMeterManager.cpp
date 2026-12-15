// The split puts the end of "D:/wwise/SDK/source/SoundEngine/Plugins/Effects/AkMeter/AkMeterFX.cpp" (the effect's
// constructor and members) at the start of this unit, then AkMeterManager.cpp.
#include "Plugins/Effects/AkMeter/AkMeterFX.h"
#include "Plugins/Effects/AkMeter/AkMeterFXParams.h"
#include "Plugins/Effects/AkMeter/AkMeterManager.h"
#include "unit_710096F2D0.h"
#include "unit_71009CF7B0.h"  // fn_71009CF840

CAkMeterFX::CAkMeterFX()
    : m_pParams(NULL), m_pCtx(NULL), m_pAllocator(NULL), m_pMeterManager(NULL), m_bTerminated(false),
      m_fLastGain(1.0f), m_bFirstTime(true), m_bIsAmbisonic(false) {}

CAkMeterFX::~CAkMeterFX() {}

AKRESULT CAkMeterFX::Term(AK::IAkPluginMemAlloc* in_pAllocator) {
    if (m_pMeterManager) {
        // The manager deletes the meter on its next pass.
        m_bTerminated = true;
        return AK_Success;
    }
    AkPluginDelete(in_pAllocator, this);
    return AK_Success;
}

AKRESULT CAkMeterFX::Reset() {
    m_fHoldTime = 0.0f;
    m_fValue = m_fLastValue = m_pParams->m_ParamsRTPC.fMin;
    for (AkUInt32 i = 0; i < HOLD_MEMORY_SIZE; i += 2)
        m_fHoldMemory[i] = m_fHoldMemory[i + 1] = m_pParams->m_ParamsRTPC.fMin;
    return AK_Success;
}

AKRESULT CAkMeterFX::GetPluginInfo(AkPluginInfo& out_rPluginInfo) {
    out_rPluginInfo.eType = AkPluginTypeEffect;
    out_rPluginInfo.bIsInPlace = true;
    out_rPluginInfo.uBuildVersion = AK_WWISESDK_VERSION_COMBINED;
    out_rPluginInfo.bCanProcessObjects = true;
    out_rPluginInfo.bUsesGainAttribute = true;
    return AK_Success;
}

void fn_710096EBB0(AK::IAkGlobalPluginContext* in_pContext, AkGlobalCallbackLocation in_eLocation, void* in_pCookie) {
    if (in_eLocation == AkGlobalCallbackLocation_Register)
        in_pContext->fn_71009CF7B0(AkPluginTypeEffect, 0, 129, fn_710096EC10, 0xA0, NULL);
    else if (in_eLocation == AkGlobalCallbackLocation_Term)
        in_pContext->fn_71009CF820(fn_710096EC10, 0xA0);
}

// AkMeterManager.cpp

static const char s_file[] = "D:/wwise/SDK/source/SoundEngine/Plugins/Effects/AkMeter/AkMeterManager.cpp";

CAkMeterManager* CAkMeterManager::s_pInstance = NULL;

// The global callback the meter's registration registers (fn_710096EBB0, locations 0xA0).
void fn_710096EC10(AK::IAkGlobalPluginContext* in_pContext, AkGlobalCallbackLocation in_eLocation, void* in_pCookie) {
    CAkMeterManager* pManager = CAkMeterManager::s_pInstance;
    if (pManager) {
        pManager->m_pGlobalContext = in_pContext;
        pManager->Execute();
    }
}

CAkMeterManager::CAkMeterManager(AK::IAkPluginMemAlloc* in_pAllocator)
    : m_pAllocator(in_pAllocator), m_pGlobalContext(NULL), m_uNumMeters(0), m_pLast(NULL), m_pFirst(NULL) {
    s_pInstance = this;
}

CAkMeterManager::~CAkMeterManager() {
    m_uNumMeters = 0;
    m_pLast = NULL;
    m_pFirst = NULL;
    s_pInstance = NULL;
}

// Register (0x710096ECC0) is in the lane's wip: register allocation differs in the insert after the loop.

void CAkMeterManager::Unregister(CAkMeterFX* in_pFX) {
    AkAutoLock<CAkLock> lock(m_lock);
    CAkMeterFX* pPrev = NULL;
    CAkMeterFX* pItem = m_pFirst;
    while (pItem) {
        if (pItem == in_pFX) {
            if (pItem == m_pFirst)
                m_pFirst = pItem->pNextItem;
            else
                pPrev->pNextItem = pItem->pNextItem;
            if (pItem == m_pLast)
                m_pLast = pPrev;
            --m_uNumMeters;
            break;
        }
        pPrev = pItem;
        pItem = pItem->pNextItem;
    }
}

CAkMeterManager* CAkMeterManager::Instance(AK::IAkPluginMemAlloc* in_pAllocator) {
    if (!s_pInstance) {
        if (!new (in_pAllocator, s_file, 229) CAkMeterManager(in_pAllocator))
            return NULL;
    }
    return s_pInstance;
}

// The split continues with the music engine's TU (unit_710096F2D0.h; split lead).

// The music engine's TU includes the spatial audio classes: its first functions (0x710096F2D0, 0x710096F310, both in
// .init_array, guards lbl_71011CA240 / lbl_71011CA260 in this unit's .bss) are the guarded initializers of
// SpatialListedComponent<TUnk_E59930>::s_list and SpatialListedComponent<TUnk_E5D488>::s_list, which a TU emits once
// it instantiates them.
#include "classes/TUnk_E59930.h"
#include "classes/TUnk_E5D488.h"

void fn_710096F460(AK::IAkGlobalPluginContext* in_pContext, AkGlobalCallbackLocation in_eLocation, void* in_pCookie) {
    fn_710096F600();
}

void fn_710096F8D0(TUnk_96F8D0Settings& out_settings) {
    out_settings.m_fStreamingLookAheadRatio = 1.0f;
}

void fn_710096F8E0() {
    fn_71009CF840(fn_710096F360, 0x10);
    fn_71009CF840(fn_710096F460, 0x10);
}
