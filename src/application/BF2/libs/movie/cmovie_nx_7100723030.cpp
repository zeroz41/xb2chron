#include "classes/movie/AudioHandler.h"
#include <string.h>
#include <new>

// The Switch 2 movie player's audio out (TUnk_E4CB38) and its event thread (MovieEventCallbacks): new Switch 2
// code with no Switch 1 counterpart (Switch 1's cmovie_nx.cpp has an older AudioOutRenderer of its own).

TUnk_E4CB38::TUnk_E4CB38() : m_allocator(nullptr) {}

TUnk_E4CB38::~TUnk_E4CB38() {
    fn_71007231C0();
}

int TUnk_E4CB38::fn_71007231B0(mm::mtl::IAllocator* allocator) {
    m_allocator = allocator;
    m_userData = nullptr;
    return 0;
}

void TUnk_E4CB38::fn_71007231C0() {
    if (m_finalized) {
        return;
    }
    fn_7100723200();
    m_finalized = true;
}

int TUnk_E4CB38::fn_7100723200() {
    if (m_opened == true) {
        nn::audio::CloseAudioOut(&m_audioOut);
        m_opened = false;
    }
    if (m_resamplerBuffer != nullptr) {
        m_allocator->deallocate(m_resamplerBuffer);
        m_resamplerBuffer = nullptr;
    }
    if (m_widenBuffer != nullptr) {
        m_allocator->deallocate(m_widenBuffer);
        m_widenBuffer = nullptr;
    }
    for (int i = 0; i < 4; i++) {
        if (m_bufferData[i] != nullptr) {
            m_allocator->deallocate(m_bufferData[i]);
            m_bufferData[i] = nullptr;
        }
    }
    return 0;
}

int TUnk_E4CB38::fn_7100723640(short* output, short* input, unsigned long size, unsigned long* outSize) {
    if (m_widen == true) {
        short* out = static_cast<short*>(m_widenBuffer);
        unsigned long samples = size / m_sampleSize;
        for (unsigned long i = 0; i < samples; i++) {
            for (int c = 0; c < m_channelCount; c++) {
                out[c] = input[i];
            }
            out += m_channelCount;
        }
        size = m_channelCount * size;
        if (size > m_bufferSize) {
            return 6;
        }
        memcpy(input, m_widenBuffer, size);
    }
    int outSamples = 0;
    if (m_resample == true) {
        if (nn::audio::ProcessResamplerBuffer(&m_resampler, &outSamples, output, m_resampleSize,
                                              input, size / (m_outChannelCount * 2))
                .IsFailure()) {
            return 1;
        }
        int written = outSamples * m_outChannelCount * nn::audio::GetSampleByteSize(m_sampleFormat);
        size = written;
    } else {
        if (size > m_bufferSize) {
            return 6;
        }
        memcpy(output, input, size);
    }
    *outSize = size;
    return 0;
}

int TUnk_E4CB38::fn_71007239A0() {
    nn::Result result = nn::audio::StartAudioOut(&m_audioOut);
    int status = result.IsSuccess() ? 0 : 0x12;
    m_started = result.IsSuccess();
    return status;
}

int TUnk_E4CB38::fn_71007239E0(nn::audio::AudioOutBuffer** buffer, void** data, unsigned long* size) {
    if (m_started == true) {
        *buffer = nn::audio::GetReleasedAudioOutBuffer(&m_audioOut);
        if (*buffer == nullptr) {
            *data = nullptr;
            *size = 0;
            return 0x17;
        }
        *data = nn::audio::GetAudioOutBufferDataPointer(*buffer);
        *size = nn::audio::GetAudioOutBufferDataSize(*buffer);
        return *data != nullptr && *size != 0 ? 0 : 0x17;
    }
    return 7;
}

int TUnk_E4CB38::fn_7100723A80(nn::audio::AudioOutBuffer* buffer, void* data, void* check, unsigned long size) {
    if (m_started == true) {
        if (check != nullptr && size != 0) {
            nn::audio::SetAudioOutBufferInfo(buffer, data, m_bufferSize, size);
            if (!nn::audio::AppendAudioOutBuffer(&m_audioOut, buffer)) {
                return 1;
            }
        }
        return 0;
    }
    return 7;
}

int TUnk_E4CB38::fn_7100723B00() {
    if (m_opened == true && m_started == true) {
        nn::audio::StopAudioOut(&m_audioOut);
        m_started = false;
    }
    return 0;
}

int TUnk_E4CB38::fn_7100723B50(nn::os::SystemEvent** event) {
    *event = &m_event;
    return 0;
}

MovieEventCallbacks::MovieEventCallbacks() {}

MovieEventCallbacks::~MovieEventCallbacks() {
    fn_7100723C80();
}

void MovieEventCallbacks::fn_7100723C80() {
    if (m_finalized) {
        return;
    }
    if (m_threadCreated == true) {
        if (m_threadRunning) {
            nn::os::SignalEvent(&m_exitEvent);
            nn::os::WaitThread(&m_thread);
        }
        nn::os::DestroyThread(&m_thread);
    }
    for (unsigned long i = 0; i < m_entries.size(); i++) {
        if (m_entries[i] != nullptr) {
            m_allocator->deallocate(m_entries[i]);
            m_entries[i] = nullptr;
        }
    }
    for (unsigned long i = 0; i < m_holders.size(); i++) {
        if (m_holders[i] != nullptr) {
            nn::os::UnlinkMultiWaitHolder(m_holders[i]);
            nn::os::FinalizeMultiWaitHolder(m_holders[i]);
            m_allocator->deallocate(m_holders[i]);
            m_holders[i] = nullptr;
        }
    }
    m_eventSlots.remove(&m_exitEvent);
    nn::os::FinalizeMultiWait(&m_multiWait);
    if (m_threadStack != nullptr) {
        m_allocator->deallocate(m_threadStack);
        m_threadStack = nullptr;
    }
    m_entries.clear();
    m_holders.clear();
    m_finalized = true;
}

int MovieEventCallbacks::fn_7100723E20(mm::mtl::IAllocator* allocator) {
    m_allocator = allocator;
    nn::os::InitializeMultiWait(&m_multiWait);
    int result = m_eventSlots.add(&m_exitEvent);
    if (result != 0) {
        return result;
    }
    result = fn_7100723FC0(&m_exitEvent, [this] {
        m_exit = true;
        nn::os::SignalEvent(&m_exitEvent);
    });
    if (result != 0) {
        return result;
    }
    m_threadStack = m_allocator->allocate(0x10000, 0x1000);
    if (m_threadStack == nullptr) {
        return 0x11;
    }
    if (nn::os::CreateThread(&m_thread, fn_7100724290, this, m_threadStack, 0x10000, 0x10, 4).IsFailure()) {
        return 0x1F;
    }
    nn::os::SetThreadName(&m_thread, "MovieEventHandler");
    m_threadCreated = true;
    return 0;
}

void MovieEventCallbacks::fn_7100724290(void* arg) {
    static_cast<MovieEventCallbacks*>(arg)->fn_7100724C20();
}

int MovieEventCallbacks::fn_7100724B40() {
    nn::os::StartThread(&m_thread);
    long start = nn::os::ConvertToTimeSpan(nn::os::GetSystemTick()).GetNanoSeconds() / 1000000;
    while (!m_threadRunning) {
        nn::os::SleepThread(nn::TimeSpan::FromMilliSeconds(m_waitStepMs));
        if (nn::os::ConvertToTimeSpan(nn::os::GetSystemTick()).GetNanoSeconds() / 1000000 - start >= m_waitTimeoutMs) {
            break;
        }
    }
    return m_threadRunning ? 0 : 0x12;
}

int MovieEventCallbacks::fn_7100724C00() {
    return 0;
}

void MovieEventCallbacks::fn_7100724C20() {
    m_threadRunning = true;
    do {
        nn::os::MultiWaitHolderType* holder = nn::os::WaitAny(&m_multiWait);
        Entry* entry = reinterpret_cast<Entry*>(nn::os::GetMultiWaitHolderUserData(holder));
        if (entry != nullptr) {
            std::function<void()> callback = entry->m_callback;
            if (entry->m_clearSystemEvent == true) {
                nn::os::ClearSystemEvent(entry->m_systemEvent);
            }
            callback();
        }
    } while (!m_exit);
}
