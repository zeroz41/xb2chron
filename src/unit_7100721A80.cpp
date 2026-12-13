#include "classes/movie/VideoHandler.h"
#include <algorithm>

VideoHandler::VideoHandler() {}

VideoHandler::~VideoHandler() {
    fn_7100721C60();
}

void VideoHandler::fn_7100721C60() {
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

int VideoHandler::fn_7100721D60(mm::mtl::IAllocator* allocator, void* valueA, movie::VideoDecoder* videoDecoder, int index,
                                int mode, void* valueB, MovieEventCallbacks* callbacks, int width, int height,
                                int frameLimit, void* const* frames, long frameSize) {
    m_allocator = allocator;
    m_initValueA = valueA;
    m_videoDecoder = videoDecoder;
    m_initIndex = index;
    m_mode = mode;
    m_initValueB = valueB;
    m_callbacks = callbacks;
    m_frameLimit = frameLimit;
    m_width = width;
    m_height = height;
    m_writeIndex = 0;
    m_frameIndex = 1;
    m_frames[0] = static_cast<unsigned char*>(frames[0]);
    m_frames[1] = static_cast<unsigned char*>(frames[1]);
    m_frameFlags[0] = false;
    m_frameFlags[1] = false;
    m_frameSize = frameSize;
    if (mode == 1) {
        m_modeFormatA = 1;
        m_modeFormatB = 3;
    }
    nn::os::InitializeTimerEvent(&m_timerEvent, nn::os::EventClearMode_AutoClear);
    int result = m_callbacks->fn_71007242A0(&m_timerEvent, [this] {
        nn::os::ClearTimerEvent(&m_timerEvent);
        nn::os::SendMessageQueue(&m_queue, 9);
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
    if (nn::os::CreateThread(&m_thread, fn_7100721F10, this, m_threadStack, 0x10000, 0x10, 4).IsFailure()) {
        return 0x1F;
    }
    nn::os::SetThreadName(&m_thread, "RenderThread");
    m_threadCreated = true;
    return 0;
}

void VideoHandler::fn_7100721F10(void* arg) {
    static_cast<VideoHandler*>(arg)->fn_7100722460();
}

int VideoHandler::fn_7100721F20() {
    nn::os::SendMessageQueue(&m_queue, 0);
    return 0;
}

int VideoHandler::fn_7100721F50(unsigned int command) {
    if (command == 9) {
        nn::os::ClearTimerEvent(&m_timerEvent);
    }
    nn::os::SendMessageQueue(&m_queue, command);
    return 0;
}

int VideoHandler::fn_7100721FA0(void* value) {
    m_userData = value;
    return 0;
}

int VideoHandler::fn_7100721FB0() {
    nn::os::SendMessageQueue(&m_queue, 8);
    m_writeIndex = 0;
    m_frameIndex = 1;
    m_frameFlags[0] = false;
    m_frameFlags[1] = false;
    return 0;
}

bool VideoHandler::fn_7100721FF0() {
    int limit = std::min(m_frameLimitMax, m_frameLimit);
    return m_frameCount >= limit;
}

int VideoHandler::fn_7100722020() {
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

int VideoHandler::fn_7100722100() {
    nn::os::SendMessageQueue(&m_queue, 4);
    return 0;
}

int VideoHandler::fn_7100722130() {
    nn::os::SendMessageQueue(&m_queue, 3);
    return 0;
}

int VideoHandler::fn_7100722160() {
    m_waitMutex.Lock();
    m_ackCommand5 = false;
    nn::os::SendMessageQueue(&m_queue, 5);
    int timeout = m_waitTimeoutMs;
    if (m_waitStepMs > timeout) {
        timeout = m_waitStepMs;
    }
    long start = nn::os::ConvertToTimeSpan(nn::os::GetSystemTick()).GetNanoSeconds() / 1000000;
    while (!m_ackCommand5) {
        nn::os::SleepThread(nn::TimeSpan::FromMilliSeconds(m_waitStepMs));
        if (nn::os::ConvertToTimeSpan(nn::os::GetSystemTick()).GetNanoSeconds() / 1000000 - start >= timeout) {
            break;
        }
    }
    int result = m_ackCommand5 ? 0 : 0x12;
    m_waitMutex.Unlock();
    return result;
}

int VideoHandler::fn_7100722260() {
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

int VideoHandler::fn_7100722350() {
    return m_state;
}

int VideoHandler::fn_7100722360() {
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

int VideoHandler::fn_7100722450(long* posUs) {
    *posUs = m_positionUs;
    return 0;
}

int VideoHandler::fn_7100722A50() {
    if (m_endOfStream) {
        return 0;
    }
    movie::VideoFrame* frame = nullptr;
    int result = m_videoDecoder->AcquireVideoFrame(&frame);
    if (result == 0x7B) {
        return 0;
    }
    if (result == 0) {
        result = frame->GetEndOfStreamState(&m_endOfStream);
        if (result == 0) {
            m_frameQueue.push_back(frame);
            m_frameCount++;
        }
    }
    return result;
}
