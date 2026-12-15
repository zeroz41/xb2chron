#ifndef AKAUDIOLIB_COMMON_AKSYSTEMOUTPUTMETA_H
#define AKAUDIOLIB_COMMON_AKSYSTEMOUTPUTMETA_H

#include "AK/Plugin/PluginServices/AkFXParameterChangeHandler.h"
#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "AkAudiolib/Common/AkStatePoolList.h"
#include "unit_71009CF7B0.h"  // TUnk_9F3320

// The parameter object of the metadata plug-in 900 (vtable lbl_7100E5E858, 0x18 bytes): one integer parameter (id 0,
// a float rounded to nearest) behind a change bit set. The name is not the original's (none survives); constructor
// fn_7100A90080, copy constructor fn_7100A900E0, D2 fn_7100A900A0 and D0 fn_7100A900B0 sit at the end of the split
// before this unit (unit_7100A8C4F0).
class TUnk_E5E858 : public AK::IAkPluginParam {
public:
    TUnk_E5E858();
    TUnk_E5E858(const TUnk_E5E858& in_rCopy);
    virtual ~TUnk_E5E858();

    virtual AKRESULT SetParam(AkPluginParamID in_paramID, const void* in_pValue, AkUInt32 in_uParamSize);
    virtual AK::IAkPluginParam* Clone(AK::IAkPluginMemAlloc* in_pAllocator);
    virtual AKRESULT Init(AK::IAkPluginMemAlloc* in_pAllocator, const void* in_pParamsBlock, AkUInt32 in_ulBlockSize);
    virtual AKRESULT Term(AK::IAkPluginMemAlloc* in_pAllocator);
    virtual AKRESULT SetParamsBlock(const void* in_pParamsBlock, AkUInt32 in_ulBlockSize);

    AK::AkFXParameterChangeHandler<1> m_paramChangeHandler;  // 0x08
    AkInt32 m_iValue;                                        // 0x0C: parameter 0 (default 0)
    AkUInt8 pad_10[0x8];  // up to the 0x18 the factory and Clone allocate; no member reads or writes it
};

// "D:/wwise/SDK/source/SoundEngine/AkAudiolib/Common/AkSystemOutputMeta.cpp".
// AK_PLUGIN_NEW of the 0x18-byte parameter object (constructor fn_7100A90080): the parameter factory of the metadata
// plug-in 900 (its registration has no instance factory).
AK::IAkPluginParam* fn_7100A90250(AK::IAkPluginMemAlloc* in_pAllocator);

// The bank manager that runs its commands on a thread of its own, "AK::BankManager" (vtable lbl_7100E5E8A0, 0x1F0
// bytes, constructor fn_7100A902A0; inferred the SDK's CAkThreadedBankMgr). The split puts it at the end of this unit;
// it is likely a file of its own (inferred AkThreadedBankMgr.cpp). The names are not the original's.
class TUnk_E5E8A0 : public TUnk_9F3320 {
public:
    TUnk_E5E8A0();
    virtual ~TUnk_E5E8A0();
    // the base's set-up, the queue's pool of 10 commands (AK_InsufficientMemory without it), then the thread
    // (inferred Init)
    virtual AKRESULT fn_71009EBE60();
    // drops the commands left in the queue, then the queue and the base (inferred Term)
    virtual void fn_71009EBEC0();
    // queues a copy of a command and wakes the thread; with a callback its cookie is registered first, and when that
    // fails the copy is taken back out and its name freed (inferred QueueBankCommand)
    virtual AKRESULT fn_71009F3D20(TUnk_9EFBA0Item* in_pItem);
    virtual AKRESULT fn_71009F3DA0(TUnk_9D33D0SyncCaller& in_rCaller);
    virtual AKRESULT fn_71009F3DB0(TUnk_9D33D0SyncCaller& in_rCaller, AKRESULT in_eResult);
    // runs the queued commands one by one, each outside the queue's lock (inferred ExecuteCommand)
    virtual bool fn_71009F3DC0();
    // asks the thread to stop, wakes it, waits for it and frees it; then the event (inferred StopThread)
    virtual void fn_71009F3DD0();
    virtual void fn_71009F3DE0(void* in_pCookie);
    virtual AKRESULT fn_71009F3DF0(TUnk_9EB7D0* in_pSlot, TUnk_9F0040NotifyFunc in_pFunc, void* in_pCookie);

    // creates the event and the thread (AK_Fail when the thread is there already or could not be made; inferred
    // StartThread)
    AKRESULT fn_7100A90440();
    // the thread's routine: runs the queue each time the event wakes it, until the stop is asked (inferred
    // BankThreadFunc)
    static void fn_7100A907A0(TUnk_E5E8A0* in_pThis);

    // the bank thread (lbl_71011CB850, proposed name; inferred m_BankMgrThread)
    static TUnk_ThreadHandle s_thread;
    // the bank thread's id, set by its routine (lbl_71011CBA28, proposed name; inferred m_idThread)
    static nn::os::ThreadType* s_pThreadID;

private:
    nn::os::EventType m_eventQueue;              // +0x178: wakes the thread
    bool m_bStopThread;                          // +0x1A0
    CAkLock m_queueLock;                         // +0x1A8
    AkStatePoolList<TUnk_9EFBA0Item> m_queue;    // +0x1C8: the commands to run (inferred m_BankQueue)
};

#endif
