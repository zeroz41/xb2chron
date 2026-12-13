// The unit's name is a placeholder (splits fw/ManagerObject): it holds fw::TUnk_E1D820, an amiibo (nn::nfp) reader
// Switch 2 adds, whose vtable (and with it fw::ManagerObject's inline virtuals) this file emits.
#include <string.h>
#include "classes/fw/TUnk_E1D820.h"
#include "classes/fw/FrameworkMemory.h"
#include "classes/ml/DevFileNxTh.h"
#include "ml/SystemErrorApplet.h"
#include "classes/ml/WorkCpu.h"
#include "classes/mm/mtl/IAllocator.h"
#include "classes/mm/threading/Thread.h"

namespace fw {

// the reading states (m_state; the names are not the original's)
enum {
    STATE_IDLE = 0,
    STATE_START = 1,
    STATE_LIST = 2,
    STATE_ATTACH = 3,
    STATE_ATTACHED = 4,
    STATE_DETECT = 5,
    STATE_WAIT = 9,
    STATE_AVAILABILITY = 10,
    STATE_READ = 22,
    STATE_FAILED = 23,
};

TUnk_E1D820::TUnk_E1D820()
    : m_deviceCount(0), m_deviceIndex(0), m_availabilityChangeEvent(nullptr), m_failed(false), m_read(false),
      m_stopRequested(false), m_errorShown(false), m_state(STATE_IDLE), m_thread(nullptr), m_event(false, true) {
    for (int i = 0; i < 9; i++) {
        m_activateEvents[i] = nullptr;
        m_deactivateEvents[i] = nullptr;
    }
}

inline void TUnk_E1D820::stopThread() {
    if (m_thread != nullptr) {
        m_stopRequested = true;
        while (!m_thread->isTerminated()) {
            nn::os::SleepThread(nn::TimeSpan::FromMilliSeconds(1));
        }
        if (m_thread != nullptr) {
            m_thread->release();
            m_thread = nullptr;
        }
    }
}

TUnk_E1D820::~TUnk_E1D820() {
    m_stopRequested = true;
    stopThread();
}

inline void TUnk_E1D820::setFailed(nn::Result result) {
    m_failed = true;
    m_state = STATE_FAILED;
    m_result = result;
}

inline void TUnk_E1D820::finalizeNfp() {
    if (m_state != STATE_IDLE) {
        m_state = STATE_IDLE;
        if (nn::nfp::GetState() == nn::nfp::State_Init) {
            fn_7100154E60();
            if (m_availabilityChangeEvent != nullptr) {
                delete m_availabilityChangeEvent;
                m_availabilityChangeEvent = nullptr;
            }
            nn::nfp::Finalize();
        }
    }
}

inline void TUnk_E1D820::listDevices() {
    if (nn::nfp::GetState() == nn::nfp::State_Init) {
        nn::Result result = nn::nfp::ListDevices(m_devices, &m_deviceCount, 9);
        if (result.IsFailure()) {
            setFailed(result);
            return;
        }
    }
    m_state = STATE_ATTACH;
}

void TUnk_E1D820::fn_7100154460() {
    switch (m_state) {
    case STATE_START:
        m_state = STATE_LIST;
        break;
    case STATE_LIST:
        listDevices();
        break;
    case STATE_ATTACH:
        fn_71001546C0();
        break;
    case STATE_ATTACHED:
        m_state = STATE_DETECT;
        break;
    case STATE_DETECT:
        fn_7100154860();
        break;
    case STATE_WAIT:
        if (nn::os::TimedWaitSystemEvent(m_activateEvents[m_deviceIndex]->GetBase(),
                                         nn::TimeSpan::FromMicroSeconds(100))) {
            fn_7100154D70();
            if (m_failed == true) {
                m_state = STATE_FAILED;
            } else {
                m_state = STATE_READ;
                m_read = true;
            }
        }
        if (nn::os::TryWaitSystemEvent(m_availabilityChangeEvent->GetBase())) {
            m_deviceState = nn::nfp::GetDeviceState(m_devices[m_deviceIndex]);
            m_state = STATE_AVAILABILITY;
        }
        break;
    case STATE_AVAILABILITY:
        if (m_deviceState != nn::nfp::DeviceState_Search && m_deviceState != nn::nfp::DeviceState_Active) {
            m_state = STATE_FAILED;
            if (m_deviceState != nn::nfp::DeviceState_Init && m_deviceState != nn::nfp::DeviceState_Deactive) {
                m_result.m_value = 0x8073;
            } else {
                m_result.m_value = 0xC073;
            }
        } else {
            m_state = STATE_WAIT;
        }
        break;
    case STATE_READ:
        finalizeNfp();
        break;
    }
}

void TUnk_E1D820::fn_71001546C0() {
    if (m_deviceCount == 0) {
        m_state = STATE_IDLE;
        return;
    }
    for (int i = 0; i < m_deviceCount; i++) {
        m_activateEvents[i] = new (FrameworkMemory::getAllocator(5), 0x10, MM_NEW_FILE, MM_NEW_LINE) nn::os::SystemEvent;
        m_deactivateEvents[i] =
            new (FrameworkMemory::getAllocator(5), 0x10, MM_NEW_FILE, MM_NEW_LINE) nn::os::SystemEvent;
    }
    memset(m_npadIds, 0, sizeof(m_npadIds));
    if (nn::nfp::GetState() == nn::nfp::State_Init) {
        for (int i = 0; i < m_deviceCount; i++) {
            nn::Result result = nn::nfp::GetNpadId(&m_npadIds[i], m_devices[i]);
            if (result.IsFailure()) {
                setFailed(result);
                return;
            }
            result = nn::nfp::AttachActivateEvent(m_activateEvents[i]->GetBase(), m_devices[i]);
            if (result.IsFailure()) {
                setFailed(result);
                return;
            }
            result = nn::nfp::AttachDeactivateEvent(m_deactivateEvents[i]->GetBase(), m_devices[i]);
            if (result.IsFailure()) {
                setFailed(result);
                return;
            }
            if (m_npadIds[i] == 0 && m_deviceCount > 1) {
                m_deviceIndex = i;
            }
        }
    }
    m_state = STATE_ATTACHED;
}

void TUnk_E1D820::fn_7100154860() {
    nn::os::ClearSystemEvent(m_activateEvents[m_deviceIndex]->GetBase());
    nn::os::ClearSystemEvent(m_deactivateEvents[m_deviceIndex]->GetBase());
    nn::os::ClearSystemEvent(m_availabilityChangeEvent->GetBase());
    if (nn::nfp::GetState() == nn::nfp::State_Init) {
        nn::Result result;
        nn::nfp::DeviceState state = nn::nfp::GetDeviceState(m_devices[m_deviceIndex]);
        if (state == nn::nfp::DeviceState_Deactive || state == nn::nfp::DeviceState_Init) {
            result = nn::nfp::StartDetection(m_devices[m_deviceIndex]);
            nn::nfp::GetDeviceState(m_devices[m_deviceIndex]);
        }
        if ((state == nn::nfp::DeviceState_Deactive || state == nn::nfp::DeviceState_Init) && result.IsFailure()) {
            setFailed(result);
            return;
        }
    }
    m_state = STATE_WAIT;
}

unsigned int TUnk_E1D820::fn_7100154950(void* argument) {
    TUnk_E1D820* manager = static_cast<TUnk_E1D820*>(argument);
    while (manager->m_state != STATE_FAILED) {
        if (manager->m_state == STATE_IDLE || manager->m_failed || manager->m_read || manager->m_stopRequested) {
            return 0;
        }
        manager->fn_7100154460();
    }
    if (manager->fn_7100154A30()) {
        nn::Result result = {0x16073};
        manager->m_errorShown = true;
        ml::SystemErrorApplet::showApplet(result);
    } else if (manager->fn_7100154A50()) {
        nn::Result result = {0x8073};
        manager->m_errorShown = true;
        ml::SystemErrorApplet::showApplet(result);
    } else if (manager->fn_7100154A70()) {
        nn::Result result = {0xA073};
        manager->m_errorShown = true;
        ml::SystemErrorApplet::showApplet(result);
    }
    return 0;
}

bool TUnk_E1D820::fn_7100154A30() const {
    return (m_result.m_value & 0x3FF1FF) == 0x16073;
}

bool TUnk_E1D820::fn_7100154A50() const {
    return (m_result.m_value & 0x3FE1FF) == 0x8073;
}

bool TUnk_E1D820::fn_7100154A70() const {
    return (m_result.m_value & 0x3FFFFF) == 0xA073;
}

bool TUnk_E1D820::fn_7100154A90() const {
    if (m_state == STATE_FAILED || m_failed) {
        return true;
    }
    if (m_thread != nullptr && m_thread->isTerminated()) {
        return false;
    }
    return false;
}

void TUnk_E1D820::fn_7100154B00() {
    stopThread();
    if (nn::nfp::GetState() == nn::nfp::State_None) {
        nn::nfp::Initialize();
        nn::nfp::GetState();
    }
    m_availabilityChangeEvent = new (FrameworkMemory::getAllocator(5), 0x10, MM_NEW_FILE, MM_NEW_LINE) nn::os::SystemEvent;
    if (nn::nfp::GetState() == nn::nfp::State_Init) {
        nn::nfp::AttachAvailabilityChangeEvent(m_availabilityChangeEvent->GetBase());
    }
    m_failed = false;
    m_read = false;
    m_stopRequested = false;
    m_errorShown = false;
    m_state = STATE_START;
    // the thread's name is empty on Switch 2 (lbl_7100C0A041)
    m_thread = ::mm::threading::Thread::create(FrameworkMemory::getAllocator(5), "", fn_7100154950, this, 0x40000,
                                               static_cast< ::mm::threading::CPUID>(ml::WorkCpu::getSubWorkCPUID()), 0);
    m_thread->resume();
    m_event.setSignal(true);
}

void TUnk_E1D820::fn_7100154C60() {
    stopThread();
    finalizeNfp();
}

void TUnk_E1D820::fn_7100154D70() {
    if (nn::nfp::GetState() == nn::nfp::State_Init) {
        nn::nfp::GetTagInfo(&m_tagInfo, m_devices[m_deviceIndex]);
    }
    nn::Result result = fn_7100154F70();
    if (result.IsFailure()) {
        m_result = result;
        m_failed = true;
        return;
    }
    if (nn::nfp::GetState() == nn::nfp::State_Init) {
        nn::nfp::GetModelInfo(&m_modelInfo, m_devices[m_deviceIndex]);
    }
    if (nn::nfp::GetState() == nn::nfp::State_Init) {
        nn::nfp::GetCommonInfo(&m_commonInfo, m_devices[m_deviceIndex]);
    }
    if (nn::nfp::GetState() == nn::nfp::State_Init) {
        nn::nfp::Unmount(m_devices[m_deviceIndex]);
        nn::nfp::GetDeviceState(m_devices[m_deviceIndex]);
    }
}

void TUnk_E1D820::fn_7100154E60() {
    if (m_activateEvents[0] != nullptr) {
        for (int i = 0; i < m_deviceCount; i++) {
            if (m_activateEvents[i] != nullptr) {
                delete m_activateEvents[i];
                m_activateEvents[i] = nullptr;
            }
        }
    }
    if (m_deactivateEvents[0] != nullptr) {
        for (int i = 0; i < m_deviceCount; i++) {
            if (m_deactivateEvents[i] != nullptr) {
                delete m_deactivateEvents[i];
                m_deactivateEvents[i] = nullptr;
            }
        }
    }
    m_deviceIndex = 0;
    memset(m_devices, 0, sizeof(m_devices));
    memset(m_npadIds, 0, sizeof(m_npadIds));
    m_deviceCount = 0;
}

nn::Result TUnk_E1D820::fn_7100154F70() {
    nn::Result result = {0};
    if (nn::nfp::GetState() != nn::nfp::State_Init) {
        return result;
    }
    for (int i = 0; i < 5; i++) {
        result = nn::nfp::Mount(m_devices[m_deviceIndex], nn::nfp::ModelType_Amiibo, nn::nfp::MountTarget_Rom);
        if ((result.m_value & 0x3FF1FF) != 0xB073) {
            break;
        }
        nn::os::SleepThread(nn::TimeSpan::FromMilliSeconds(200));
    }
    nn::nfp::GetDeviceState(m_devices[m_deviceIndex]);
    return result;
}

unsigned int TUnk_E1D820::fn_71001550D0() const {
    return m_modelInfo.characterId[0] << 16 | m_modelInfo.characterId[1] << 8 | m_modelInfo.characterId[2];
}

}  // namespace fw
