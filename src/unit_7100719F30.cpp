#include "classes/movie/AudioHandler.h"
#include <algorithm>

AudioHandler::AudioHandler() {}

int AudioHandler::fn_710071A320(mm::mtl::IAllocator* allocator, void* valueA, void* audioDecoder, int index,
                                void* valueB, void* valueC, MovieEventCallbacks* callbacks, int frameLimit) {
    m_allocator = allocator;
    m_initValueA = valueA;
    m_audioDecoder = audioDecoder;
    m_initIndex = index;
    m_initValueB = valueB;
    m_initValueC = valueC;
    m_callbacks = callbacks;
    m_frameLimit = frameLimit;
    int result = m_eventSlots.add(&m_ownEvent);
    if (result != 0) {
        return result;
    }
    result = m_eventSlots.add(&m_callbackEvent);
    if (result != 0) {
        return result;
    }
    result = m_callbacks->fn_7100723FC0(&m_callbackEvent, [this] {
        nn::os::ClearEvent(&m_callbackEvent);
        nn::os::SendMessageQueue(&m_queue, 8);
    });
    if (result != 0) {
        return result;
    }
    m_queueBuffer = static_cast<unsigned long*>(m_allocator->allocate(0x800, 0x1000));
    if (m_queueBuffer == nullptr) {
        return 0x11;
    }
    nn::os::InitializeMessageQueue(&m_queue, m_queueBuffer, 0x100);
    m_threadStack = m_allocator->allocate(0x10000, 0x1000);
    if (m_threadStack == nullptr) {
        return 0x11;
    }
    if (nn::os::CreateThread(&m_thread, fn_710071A5B0, this, m_threadStack, 0x10000, 0x10, 4).IsFailure()) {
        return 0x1F;
    }
    nn::os::SetThreadName(&m_thread, "AudioHandler");
    m_threadCreated = true;
    return 0;
}

void AudioHandler::fn_710071A5B0(void* arg) {
    static_cast<AudioHandler*>(arg)->fn_710071AAC0();
}

int AudioHandler::fn_710071A5C0() {
    nn::os::SendMessageQueue(&m_queue, 0);
    return 0;
}

int AudioHandler::fn_710071A5F0(unsigned int command) {
    nn::os::SendMessageQueue(&m_queue, command);
    return 0;
}

int AudioHandler::fn_710071A620() {
    nn::os::SendMessageQueue(&m_queue, 9);
    return 0;
}

bool AudioHandler::fn_710071A650() {
    int limit = std::min(m_frameLimitMax, m_frameLimit);
    return m_frameCount >= limit;
}

int AudioHandler::fn_710071A670(void* value) {
    m_userData = value;
    return 0;
}

int AudioHandler::fn_710071A680() {
    nn::os::StartThread(&m_thread);
    int timeout = m_waitTimeoutMs;
    if (m_waitStepMs > timeout) {
        timeout = m_waitStepMs;
    }
    long start = nn::os::ConvertToTimeSpan(nn::os::GetSystemTick()).GetNanoSeconds() / 1000000;
    while (!m_threadRunning) {
        nn::os::SleepThread(nn::TimeSpan::FromMilliSeconds(m_waitStepMs));
        if (nn::os::ConvertToTimeSpan(nn::os::GetSystemTick()).GetNanoSeconds() / 1000000 - start >= timeout) {
            break;
        }
    }
    return m_threadRunning ? 0 : 0x12;
}

int AudioHandler::fn_710071A760() {
    nn::os::SendMessageQueue(&m_queue, 4);
    return 0;
}

int AudioHandler::fn_710071A790() {
    nn::os::SendMessageQueue(&m_queue, 3);
    return 0;
}

int AudioHandler::fn_710071A7C0() {
    m_waitMutex.Lock();
    m_ackCommand6 = false;
    nn::os::SendMessageQueue(&m_queue, 6);
    int timeout = m_waitTimeoutMs;
    if (m_waitStepMs > timeout) {
        timeout = m_waitStepMs;
    }
    long start = nn::os::ConvertToTimeSpan(nn::os::GetSystemTick()).GetNanoSeconds() / 1000000;
    while (!m_ackCommand6) {
        nn::os::SleepThread(nn::TimeSpan::FromMilliSeconds(m_waitStepMs));
        if (nn::os::ConvertToTimeSpan(nn::os::GetSystemTick()).GetNanoSeconds() / 1000000 - start >= timeout) {
            break;
        }
    }
    int result = m_ackCommand6 ? 0 : 0x12;
    m_waitMutex.Unlock();
    return result;
}

int AudioHandler::fn_710071A8C0() {
    m_waitMutex.Lock();
    m_ackCommand7 = false;
    nn::os::SendMessageQueue(&m_queue, 7);
    int timeout = m_waitTimeoutMs;
    if (m_waitStepMs > timeout) {
        timeout = m_waitStepMs;
    }
    long start = nn::os::ConvertToTimeSpan(nn::os::GetSystemTick()).GetNanoSeconds() / 1000000;
    while (!m_ackCommand7) {
        nn::os::SleepThread(nn::TimeSpan::FromMilliSeconds(m_waitStepMs));
        if (nn::os::ConvertToTimeSpan(nn::os::GetSystemTick()).GetNanoSeconds() / 1000000 - start >= timeout) {
            break;
        }
    }
    int result = m_ackCommand7 ? 0 : 0x12;
    m_waitMutex.Unlock();
    return result;
}

int AudioHandler::fn_710071A9B0() {
    return m_state;
}

int AudioHandler::fn_710071A9C0() {
    m_waitMutex.Lock();
    m_ackCommand11 = false;
    nn::os::SendMessageQueue(&m_queue, 11);
    int timeout = m_waitTimeoutMs;
    if (m_waitStepMs > timeout) {
        timeout = m_waitStepMs;
    }
    long start = nn::os::ConvertToTimeSpan(nn::os::GetSystemTick()).GetNanoSeconds() / 1000000;
    while (!m_ackCommand11) {
        nn::os::SleepThread(nn::TimeSpan::FromMilliSeconds(m_waitStepMs));
        if (nn::os::ConvertToTimeSpan(nn::os::GetSystemTick()).GetNanoSeconds() / 1000000 - start >= timeout) {
            break;
        }
    }
    int result = m_ackCommand11 ? 0 : 0x12;
    m_waitMutex.Unlock();
    return result;
}

int AudioHandler::fn_710071AAB0(long* posUs) {
    *posUs = m_positionUs;
    return 0;
}

AudioHandler::~AudioHandler() {
    fn_710071A120();
}

void AudioHandler::fn_710071A120() {
    if (m_finalized) {
        return;
    }
    if (m_threadCreated) {
        if (m_threadRunning) {
            nn::os::SendMessageQueue(&m_queue, 10);
            nn::os::WaitThread(&m_thread);
        }
        nn::os::DestroyThread(&m_thread);
    }
    m_eventSlots.remove(&m_ownEvent);
    m_eventSlots.remove(&m_callbackEvent);
    if (m_threadStack != nullptr) {
        m_allocator->deallocate(m_threadStack);
        m_threadStack = nullptr;
    }
    nn::os::FinalizeMessageQueue(&m_queue);
    if (m_queueBuffer != nullptr) {
        m_allocator->deallocate(m_queueBuffer);
        m_queueBuffer = nullptr;
    }
    if (m_buffer != nullptr) {
        void* base = nullptr;
        unsigned long size = 0;
        unsigned long capacity = 0;
        m_buffer->GetBuffer(&base, &capacity, &size);
        if (base != nullptr) {
            m_allocator->deallocate(base);
        }
        m_allocator->deallocate(m_buffer);
        m_buffer = nullptr;
    }
    m_finalized = true;
}
