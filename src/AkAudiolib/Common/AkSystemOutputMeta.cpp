#include "AkAudiolib/Common/AkSystemOutputMeta.h"

// The split puts the parameter object's constructors and destructors at the end of unit_7100A8C4F0; its other
// members start this unit.

AK::IAkPluginParam* TUnk_E5E858::Clone(AK::IAkPluginMemAlloc* in_pAllocator) {
    return new (in_pAllocator, "D:/wwise/SDK/source/SoundEngine/AkAudiolib/Common/AkSystemOutputMeta.cpp", 39)
        TUnk_E5E858(*this);
}

AKRESULT TUnk_E5E858::Init(AK::IAkPluginMemAlloc* in_pAllocator, const void* in_pParamsBlock, AkUInt32 in_ulBlockSize) {
    if (in_ulBlockSize == 0) {
        m_iValue = 0;
        m_paramChangeHandler.SetAllParamChanges();
        return AK_Success;
    }
    return SetParamsBlock(in_pParamsBlock, in_ulBlockSize);
}

AKRESULT TUnk_E5E858::Term(AK::IAkPluginMemAlloc* in_pAllocator) {
    AkPluginDelete(in_pAllocator, this);
    return AK_Success;
}

AKRESULT TUnk_E5E858::SetParamsBlock(const void* in_pParamsBlock, AkUInt32 in_ulBlockSize) {
    m_iValue = *static_cast<const AkInt32*>(in_pParamsBlock);
    m_paramChangeHandler.SetAllParamChanges();
    return AK_Success;
}

AKRESULT TUnk_E5E858::SetParam(AkPluginParamID in_paramID, const void* in_pValue, AkUInt32 in_uParamSize) {
    if (in_paramID != 0 || !in_pValue)
        return AK_InvalidParameter;
    m_iValue = (AkInt32)(*static_cast<const AkReal32*>(in_pValue) + 0.5f);
    m_paramChangeHandler.SetParamChange(in_paramID);
    return AK_Success;
}

AK::IAkPluginParam* fn_7100A90250(AK::IAkPluginMemAlloc* in_pAllocator) {
    return new (in_pAllocator, "D:/wwise/SDK/source/SoundEngine/AkAudiolib/Common/AkSystemOutputMeta.cpp", 109)
        TUnk_E5E858();
}

// The threaded bank manager (TUnk_E5E8A0, inferred CAkThreadedBankMgr).

TUnk_ThreadHandle TUnk_E5E8A0::s_thread;
nn::os::ThreadType* TUnk_E5E8A0::s_pThreadID;

TUnk_E5E8A0::TUnk_E5E8A0() : m_bStopThread(false) {
    m_eventQueue = nn::os::EventType();
    s_thread.Clear();
}

TUnk_E5E8A0::~TUnk_E5E8A0() {}

AKRESULT TUnk_E5E8A0::fn_71009EBE60() {
    AKRESULT eResult = TUnk_9F3320::fn_71009EBE60();
    if (eResult != AK_Success) {
        return eResult;
    }
    eResult = m_queue.Init(10);
    if (eResult != AK_Success) {
        return eResult;
    }
    return fn_7100A90440();
}

AKRESULT TUnk_E5E8A0::fn_7100A90440() {
    if (s_thread.IsValid()) {
        return AK_Fail;
    }
    m_bStopThread = false;
    nn::os::InitializeEvent(&m_eventQueue, false, nn::os::EventClearMode_AutoClear);
    // the routine takes the bank manager
    s_thread.Create(reinterpret_cast<nn::os::ThreadFunction>(fn_7100A907A0), this,
                    g_platformInitSettings.threadBankManager, "AK::BankManager");
    return s_thread.IsValid() ? AK_Success : AK_Fail;
}

void TUnk_E5E8A0::fn_71009EBEC0() {
    while (m_queue.m_ulNumListItems != 0) {
        AkStatePoolList<TUnk_9EFBA0Item>::ListItem* pItem = m_queue.m_pFirst;
        TUnk_9EFBA0Item item = pItem->Item;
        m_queue.m_pFirst = pItem->pNextItem;
        if (m_queue.m_pLast == pItem) {
            m_queue.m_pLast = 0;
        }
        m_queue.FreeItem(pItem);
        item.m_name.fn_71009EB0A0();
    }
    m_queue.Term();
    TUnk_9F3320::fn_71009EBEC0();
}

void TUnk_E5E8A0::fn_7100A907A0(TUnk_E5E8A0* in_pThis) {
    fn_7100969920();
    s_pThreadID = nn::os::GetCurrentThread();
    nn::os::WaitEvent(&in_pThis->m_eventQueue);
    while (!in_pThis->m_bStopThread) {
        in_pThis->fn_71009F3DC0();
        fn_7100969970();
        nn::os::WaitEvent(&in_pThis->m_eventQueue);
    }
    fn_7100969940();
}

void TUnk_E5E8A0::fn_71009F3DD0() {
    m_bStopThread = true;
    if (s_thread.IsValid()) {
        nn::os::SignalEvent(&m_eventQueue);
        s_thread.Wait();
        s_thread.Close();
    }
    if (m_eventQueue._state == 1) {
        nn::os::FinalizeEvent(&m_eventQueue);
    }
}

AKRESULT TUnk_E5E8A0::fn_71009F3D20(TUnk_9EFBA0Item* in_pItem) {
    AkAutoLock<CAkLock> lock(m_queueLock);
    AKRESULT eResult;
    TUnk_9EFBA0Item* pQueued = m_queue.AddLast();
    if (!pQueued) {
        eResult = AK_InsufficientMemory;
    } else {
        *pQueued = *in_pItem;
        eResult = AK_Success;
        if (in_pItem->m_callback.m_pFunc) {
            eResult = m_aux.fn_71009F6DD0(in_pItem->m_callback.m_pCookie);
        }
        if (eResult == AK_Success) {
            fn_71009ED520(in_pItem);
            nn::os::SignalEvent(&m_eventQueue);
            return AK_Success;
        }
        // take the copy back out: the last item
        AkUInt32 uCount = m_queue.m_ulNumListItems;
        if (uCount != 0) {
            AkStatePoolList<TUnk_9EFBA0Item>::ListItem* pPrev = 0;
            AkStatePoolList<TUnk_9EFBA0Item>::ListItem* pLast = 0;
            AkStatePoolList<TUnk_9EFBA0Item>::ListItem** ppNext = &m_queue.m_pFirst;
            for (AkUInt32 i = uCount; i != 0; --i) {
                pPrev = pLast;
                pLast = *ppNext;
                ppNext = &pLast->pNextItem;
            }
            m_queue.RemoveItem(pLast, pPrev);
        }
    }
    in_pItem->m_name.fn_71009EB0A0();
    return eResult;
}

AKRESULT TUnk_E5E8A0::fn_71009F3DA0(TUnk_9D33D0SyncCaller& in_rCaller) {
    nn::os::InitializeEvent(&in_rCaller.m_hEvent, false, nn::os::EventClearMode_AutoClear);
    return AK_Success;
}

AKRESULT TUnk_E5E8A0::fn_71009F3DB0(TUnk_9D33D0SyncCaller& in_rCaller, AKRESULT in_eResult) {
    if (in_eResult == AK_Success) {
        nn::os::WaitEvent(&in_rCaller.m_hEvent);
        if (in_rCaller.m_hEvent._state == 1) {
            nn::os::FinalizeEvent(&in_rCaller.m_hEvent);
        }
        return in_rCaller.m_eResult;
    }
    if (in_rCaller.m_hEvent._state == 1) {
        nn::os::FinalizeEvent(&in_rCaller.m_hEvent);
    }
    return in_eResult;
}

bool TUnk_E5E8A0::fn_71009F3DC0() {
    m_queueLock.Lock();
    while (m_queue.m_ulNumListItems != 0) {
        AkStatePoolList<TUnk_9EFBA0Item>::ListItem* pItem = m_queue.m_pFirst;
        TUnk_9EFBA0Item item = pItem->Item;
        m_queue.m_pFirst = pItem->pNextItem;
        if (m_queue.m_pLast == pItem) {
            m_queue.m_pLast = 0;
        }
        m_queue.FreeItem(pItem);
        m_queueLock.Unlock();
        fn_71009EC270(&item);
        item.m_name.fn_71009EB0A0();
        m_queueLock.Lock();
    }
    m_queueLock.Unlock();
    return true;
}

void TUnk_E5E8A0::fn_71009F3DE0(void* in_pCookie) {
    m_aux.fn_71009F6DE0(in_pCookie);
}

AKRESULT TUnk_E5E8A0::fn_71009F3DF0(TUnk_9EB7D0* in_pSlot, TUnk_9F0040NotifyFunc in_pFunc, void* in_pCookie) {
    return fn_71009F3BA0(in_pSlot, in_pFunc, in_pCookie);
}
