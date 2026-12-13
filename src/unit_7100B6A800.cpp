// The end of the Vorbis decoder unit: the Vorbis codec's descriptor and registration (id 4).
#include "AK/SoundEngine/unit_7100B6A800.h"

#include "AK/SoundEngine/unit_7100B66060.h"

TUnk_E617D8::TUnk_E617D8() : m_pIOThread(0) {}

TUnk_E617D8::~TUnk_E617D8() {
    AKASSERT(!m_pIOThread);
}

void TUnk_E617D8::fn_7100B6B7B0() {
    m_pIOThread = nn::os::GetCurrentThread();
}

TUnk_E617F8::TUnk_E617F8() {
    m_ioThread.Clear();
}

TUnk_E617F8::~TUnk_E617F8() {}

AKRESULT TUnk_E617F8::fn_7100B6B8E0(const TUnk_ThreadProperties& in_threadProperties, bool startIoThread) {
    m_uPendingStdStms = 0;
    m_uPendingAutoStms = 0;
    m_uIOInFlight = 0;
    m_threadProperties = in_threadProperties;
    m_bRunning = true;
    if (startIoThread) {
        // the routine takes the I/O thread base
        m_ioThread.Create(reinterpret_cast<nn::os::ThreadFunction>(fn_7100B6B9E0), this, in_threadProperties,
                          "AK::IOThread");
        if (!m_ioThread.IsValid())
            return AK_Fail;
    }
    return AK_Success;
}

void TUnk_E617F8::fn_7100B6B9E0(TUnk_E617F8* in_pThis) {
    fn_7100969920();
    in_pThis->fn_7100B656D0();
    while (true) {
        bool bRunning;
        {
            AkAutoLock<CAkLock> lock(in_pThis->m_lockScheduling);
            while ((in_pThis->m_uIOInFlight >= in_pThis->m_uMaxConcurrentIO ||
                    (in_pThis->m_uPendingStdStms == 0 &&
                     (in_pThis->m_uPendingAutoStms == 0 || in_pThis->m_bWaitForMemory))) &&
                   in_pThis->m_bRunning)
                in_pThis->m_ioReady.Wait(in_pThis->m_lockScheduling);
            bRunning = in_pThis->m_bRunning;
        }
        if (!bRunning) {
            if (in_pThis->fn_7100B653E0())
                break;
            nn::os::SleepThread(nn::TimeSpan::FromMilliSeconds(1));
        }
        in_pThis->fn_7100B62BE0();
    }
    fn_7100969940();
}

void TUnk_E617F8::fn_7100B6BAD0() {
    {
        AkAutoLock<CAkLock> lock(m_lockScheduling);
        m_bRunning = false;
        m_ioReady.Signal();
    }
    if (m_ioThread.IsValid()) {
        m_ioThread.Wait();
        m_ioThread.Close();
    }
}

void TUnk_E617F8::fn_7100B6BB30() {
    AkAutoLock<CAkLock> lock(m_lockScheduling);
    if (m_uPendingStdStms++ == 0)
        m_ioReady.Signal();
}

void TUnk_E617F8::fn_7100B6BB90() {
    AkAutoLock<CAkLock> lock(m_lockScheduling);
    m_uPendingStdStms--;
}

void TUnk_E617F8::fn_7100B6BBD0() {
    AkAutoLock<CAkLock> lock(m_lockScheduling);
    if (m_uPendingAutoStms++ == 0 && !m_bWaitForMemory)
        m_ioReady.Signal();
}

void TUnk_E617F8::fn_7100B6BC40() {
    AkAutoLock<CAkLock> lock(m_lockScheduling);
    m_uPendingAutoStms--;
}

void TUnk_E617F8::fn_7100B6BC80() {
    if (m_bWaitForMemory) {
        m_bWaitForMemory = false;
        m_ioReady.Signal();
    }
}

void TUnk_E617F8::fn_7100B6BCA0() {
    m_bWaitForMemory = true;
}

void TUnk_E617F8::fn_7100B6BCB0() {
    AkAutoLock<CAkLock> lock(m_lockScheduling);
    m_uIOInFlight++;
}

void TUnk_E617F8::fn_7100B6BCF0() {
    AkAutoLock<CAkLock> lock(m_lockScheduling);
    m_uIOInFlight--;
    m_ioReady.Signal();
}

AkUInt32 TUnk_E617F8::fn_7100B6BD40() {
    AkAutoLock<CAkLock> lock(m_lockScheduling);
    return m_uIOInFlight;
}

void TUnk_E617F8::fn_7100B6BD80(TUnk_E61378* task) {
    AkAutoLock<CAkLock> lock(m_lockTasks);
    while (task->m_pIOThread)
        m_taskDone.Wait(m_lockTasks);
}

void TUnk_E617F8::fn_7100B6BDD0(TUnk_E61378* task) {
    AkAutoLock<CAkLock> lock(m_lockTasks);
    task->m_pIOThread = 0;
    m_taskDone.Broadcast();
}

// lbl_7100E902F0 / lbl_71011CE9B0 (the names are not the original's).
AkCodecDescriptor AkVorbisCodecDescriptor = {fn_7100B6BE10, fn_7100B6BE10, fn_7100B6BE60, fn_7100B6BEA0};

AK::PluginRegistration AkVorbisCodecRegistration(AKCOMPANYID_AUDIOKINETIC, 4, AkVorbisCodecDescriptor);
