#include "classes/movie/MoviePlayer.h"
#include "classes/ml/DevFileTh.h"
#include "nn/diag.h"
#include <new>

MoviePlayer::MoviePlayer() {
    nn::movie::Initialize();
}

MoviePlayer::~MoviePlayer() {
    fn_710071BC00();
    nn::movie::Finalize();
}

void MoviePlayer::fn_710071BC00() {
    if (m_finalized) {
        return;
    }
    if (m_callbacks != nullptr) {
        m_callbacks->fn_7100723C80();
    }
    if (m_extractor != nullptr) {
        m_extractor->Finalize();
    }
    if (m_hasVideo == true) {
        m_videoHandler->fn_7100721C60();
        m_videoDecoder->Finalize();
        m_eventSlots.remove(&m_videoEvent);
    }
    fn_710071C1C0();
    while (!m_pendingTasks.empty()) {
        m_pendingTasks.pop_back();
    }
    if (m_frameBuffer != nullptr) {
        m_allocator->deallocate(m_frameBuffer);
    }
    m_frameBuffer = nullptr;
    m_frameBufferB = nullptr;
    m_frameBufferC = nullptr;
    m_frameSize = 0;
    if (m_threadCreated == true) {
        if (m_threadRunning) {
            nn::os::WaitThread(&m_thread);
        }
        nn::os::DestroyThread(&m_thread);
        m_threadCreated = false;
        m_threadRunning = false;
    }
    if (m_threadStack != nullptr) {
        m_allocator->deallocate(m_threadStack);
        m_threadStack = nullptr;
    }
    while (!m_tasks.empty()) {
        m_tasks.pop_back();
    }
    m_finalized = true;
    m_hasAudio = false;
    m_audioDone = true;
    m_hasVideo = false;
    m_videoDone = true;
}

int MoviePlayer::fn_710071BDA0(mm::mtl::IAllocator* allocator) {
    m_allocator = allocator;
    m_ownEventSlots.add(&m_taskEvent);
    m_tasks.push_back([this] { m_ownEventSlots.remove(&m_taskEvent); });
    m_finished = false;
    m_finalized = false;
    m_videoConfigSize = 0;
    m_width = 0;
    m_height = 0;
    m_videoOutputBufferSize = 0;
    m_audioInput = nullptr;
    m_audioConfig = nullptr;
    m_audioDecoder = nullptr;
    m_audioHandler = nullptr;
    m_audioConfigSize = 0;
    m_videoTrackIndex = -1;
    m_audioProperty = nullptr;
    m_audioMimeType = static_cast<nn::movie::MediaMimeType>(-1);
    m_audioCodecMode = static_cast<movie::AudioCodecMode>(1);
    m_audioTrackIndex = -1;
    m_loop = false;
    m_threadStack = nullptr;
    m_threadCreated = false;
    m_trackCount = 0;
    m_extractorBuffer = nullptr;
    m_audioOutputBufferSize = 0;
    m_maxInputSize = 0;
    m_audioOutputFormat = static_cast<movie::AudioDecoderOutputFormat>(2);
    m_loopCount = 0;
    m_loopsDone = 0;
    m_extractor = nullptr;
    m_sync = nullptr;
    m_audioOut = nullptr;
    m_audioDuration = 0;
    m_videoDuration = 0;
    m_duration = 0;
    m_frameBuffer = nullptr;
    m_frameBufferB = nullptr;
    m_frameBufferC = nullptr;
    m_frameSize = 0;
    m_paused = false;
    m_prepared = false;
    m_started = false;
    m_threadRunning = false;
    m_threadStack = m_allocator->allocate(0x10000, 0x1000);
    if (m_threadStack == nullptr) {
        return 0x11;
    }
    if (nn::os::CreateThread(&m_thread, fn_710071C1B0, this, m_threadStack, 0x10000, 0x10, 4).IsFailure()) {
        return 0;
    }
    nn::os::SetThreadName(&m_thread, "MoviePlayerThread");
    m_threadCreated = true;
    return 0;
}

void MoviePlayer::fn_710071C1B0(void* arg) {
    static_cast<MoviePlayer*>(arg)->fn_710071C320();
}

int MoviePlayer::fn_710071C1C0() {
    if (m_hasAudio == true) {
        m_audioHandler->fn_710071A120();
        m_audioOut->fn_71007231C0();
        m_audioDecoder->Finalize();
        return m_eventSlots.remove(&m_audioEvent);
    }
    return 0;
}

int MoviePlayer::fn_710071C2C0(const char* path) {
    if (m_threadRunning) {
        nn::os::WaitThread(&m_thread);
    }
    ml::DevFileTh::getRealName(path, m_realPath);
    m_threadRunning = true;
    nn::os::StartThread(&m_thread);
    return 0;
}

void MoviePlayer::fn_710071C320() {
    fn_710071C3C0(m_realPath.m_str);
    fn_710071C870();
    fn_710071CCA0(true);
    {
        // a copy of the video track's description nothing reads (what used it is not in the build); it dies here,
        // before fn_710071D2F0
        VideoTrackInfo info;
        info = m_videoInfo;
    }
    fn_710071D2F0();
    m_threadRunning = false;
}

int MoviePlayer::fn_710071C3C0(const char* path) {
    m_width = 0;
    m_height = 0;
    void* memory = m_allocator->allocate(0x2A0, 4);
    if (memory == nullptr) {
        return 0x11;
    }
    m_callbacks = new (memory) MovieEventCallbacks();
    m_pendingTasks.push_back([this] {
        m_allocator->deallocate(m_callbacks);
        m_callbacks = nullptr;
    });
    m_pendingTasks.push_back([this] { m_callbacks->~MovieEventCallbacks(); });
    int result = m_callbacks->fn_7100723E20(m_allocator);
    if (result != 0) {
        return result;
    }
    result = fn_710071D6E0(path);
    if (result != 0) {
        return result;
    }
    memory = m_allocator->allocate(0x40, 4);
    if (memory == nullptr) {
        return 0x11;
    }
    m_sync = new (memory) TUnk_724E80();
    m_pendingTasks.push_back([this] {
        m_allocator->deallocate(m_sync);
        m_sync = nullptr;
    });
    m_pendingTasks.push_back([this] { m_sync->~TUnk_724E80(); });
    return 0;
}

int MoviePlayer::fn_710071C870() {
    if (m_audioTrackIndex < 0) {
        return 0;
    }
    if (m_extractor->SelectTrack(m_audioTrackIndex) != 0) {
        return 0xF;
    }
    if (m_extractor->GetTrackConfigurationSize(&m_audioConfigSize, m_audioTrackIndex) != 0) {
        return 0xF;
    }
    m_audioConfig = m_allocator->allocate(m_audioConfigSize, 0x1000);
    if (m_audioConfig == nullptr) {
        return 0x11;
    }
    m_pendingTasks.push_back([this] {
        m_allocator->deallocate(m_audioConfig);
        m_audioConfig = nullptr;
    });
    if (m_extractor->GetTrackConfiguration(m_audioConfig, m_audioConfigSize, m_audioTrackIndex) != 0) {
        return 0xF;
    }
    int result = fn_710071DF70();
    if (result != 0) {
        return result;
    }
    result = fn_710071E790();
    if (result != 0) {
        return result;
    }
    void* memory = m_allocator->allocate(1000, 4);
    if (memory == nullptr) {
        return 0x11;
    }
    m_audioHandler = new (memory) AudioHandler();
    m_pendingTasks.push_back([this] {
        m_allocator->deallocate(m_audioHandler);
        m_audioHandler = nullptr;
    });
    m_pendingTasks.push_back([this] { m_audioHandler->~AudioHandler(); });
    result = m_audioHandler->fn_710071A320(m_allocator, m_extractor, m_audioDecoder, m_audioTrackIndex, m_audioOut,
                                           m_sync, m_callbacks, m_audioFrameCount);
    if (result != 0) {
        return result;
    }
    nn::os::SystemEventType* inputEvent = nullptr;
    result = m_audioDecoder->GetInputReadyEvent(&inputEvent);
    if (result != 0) {
        return result;
    }
    result = m_callbacks->fn_7100724570(inputEvent, [this] { m_audioHandler->fn_710071A5F0(1); });
    if (result != 0) {
        return result;
    }
    nn::os::SystemEventType* outputEvent = nullptr;
    result = m_audioDecoder->GetOutputReadyEvent(&outputEvent);
    if (result != 0) {
        return result;
    }
    result = m_callbacks->fn_7100724570(outputEvent, [this] { m_audioHandler->fn_710071A5F0(2); });
    if (result != 0) {
        return result;
    }
    nn::os::SystemEvent* outEvent = nullptr;
    result = m_audioOut->fn_7100723B50(&outEvent);
    if (result != 0) {
        return result;
    }
    result = m_callbacks->fn_7100724850(outEvent, [this] { m_audioHandler->fn_710071A5F0(5); });
    if (result != 0) {
        return result;
    }
    m_hasAudio = true;
    return 0;
}

int MoviePlayer::fn_710071CCA0(bool flag) {
    if (m_videoTrackIndex < 0) {
        return 0;
    }
    if (m_extractor->SelectTrack(m_videoTrackIndex) != 0) {
        return 0xF;
    }
    if (m_extractor->GetTrackConfigurationSize(&m_videoConfigSize, m_videoTrackIndex) != 0) {
        return 0xF;
    }
    m_videoConfig = m_allocator->allocate(m_videoConfigSize, 0x1000);
    if (m_videoConfig == nullptr) {
        return 0x11;
    }
    m_pendingTasks.push_back([this] {
        m_allocator->deallocate(m_videoConfig);
        m_videoConfig = nullptr;
    });
    if (m_extractor->GetTrackConfiguration(m_videoConfig, m_videoConfigSize, m_videoTrackIndex) != 0) {
        return 0xF;
    }
    m_pixelStorageType = static_cast<movie::PixelStorageType>(flag ? 1 : 3);
    m_videoCodecMode = static_cast<movie::VideoCodecMode>(flag ? 1 : 2);
    m_videoOutputFormat = static_cast<movie::VideoDecoderOutputFormat>(flag ? 3 : 2);
    int result = fn_710071EA20();
    if (result != 0) {
        return result;
    }
    if (m_frameBuffer != nullptr) {
        m_allocator->deallocate(m_frameBuffer);
    }
    m_frameSize = m_width * m_height * 3 / 2;
    void* buffer = m_allocator->allocate(m_frameSize * 3, 4);
    long size = m_frameSize;
    m_frameBuffer = buffer;
    m_frameBufferB = static_cast<char*>(buffer) + size;
    m_frameBufferC = static_cast<char*>(buffer) + size * 2;
    if (m_videoProperty == nullptr) {
        return 0x11;
    }
    m_videoProperty->SetInt32("video-frame-count", m_videoFrameCount);
    result = m_videoDecoder->Configure(m_videoProperty, m_videoConfig, m_videoConfigSize);
    if (result != 0) {
        return result;
    }
    nn::movie::MediaProperty requirements;
    result = m_videoDecoder->GetVideoFrameRequirements(&requirements);
    if (result != 0) {
        return result;
    }
    if (!requirements.GetSize(&m_videoOutputBufferSize, "output-buf-size")) {
        nn::diag::detail::AbortImpl();
    }
    for (int i = 0; i < 4; i++) {
        m_videoFrames[i] = nullptr;
    }
    for (int i = 0; i < m_videoFrameCount; i++) {
        void* memory = m_allocator->allocate(0x90, 0x1000);
        if (memory == nullptr) {
            return 0x11;
        }
        movie::VideoFrame* frame = new (memory) movie::VideoFrame();
        m_pendingTasks.push_back([this, frame] { m_allocator->deallocate(frame); });
        result = frame->SetPixelStorageType(m_pixelStorageType);
        if (result != 0) {
            return result;
        }
        if (m_pixelStorageType == 1 && (result = frame->SetBuffer(buffer, size)) != 0) {
            return result;
        }
        m_videoFrames[i] = frame;
    }
    result = m_videoDecoder->RegisterVideoFrame(m_videoFrames, m_videoFrameCount);
    if (result != 0) {
        return result;
    }
    void* memory = m_allocator->allocate(0x3C8, 4);
    if (memory == nullptr) {
        return 0x11;
    }
    m_videoHandler = new (memory) VideoHandler();
    m_pendingTasks.push_back([this] {
        m_allocator->deallocate(m_videoHandler);
        m_videoHandler = nullptr;
    });
    m_pendingTasks.push_back([this] { m_videoHandler->~VideoHandler(); });
    int width = 0;
    int height = 0;
    if (!m_videoProperty->GetInt32(&width, "width")) {
        nn::diag::detail::AbortImpl();
    }
    if (!m_videoProperty->GetInt32(&height, "height")) {
        nn::diag::detail::AbortImpl();
    }
    result = m_videoHandler->fn_7100721D60(m_allocator, m_extractor, m_videoDecoder, m_videoTrackIndex,
                                           m_videoCodecMode, m_sync, m_callbacks, width, height, m_videoFrameCount,
                                           &m_frameBufferB, m_frameSize);
    if (result != 0) {
        return result;
    }
    nn::os::SystemEventType* inputEvent = nullptr;
    result = m_videoDecoder->GetInputReadyEvent(&inputEvent);
    if (result != 0) {
        return result;
    }
    result = m_callbacks->fn_7100724570(inputEvent, [this] { m_videoHandler->fn_7100721F50(1); });
    if (result != 0) {
        return result;
    }
    nn::os::SystemEventType* outputEvent = nullptr;
    result = m_videoDecoder->GetOutputReadyEvent(&outputEvent);
    if (result != 0) {
        return result;
    }
    result = m_callbacks->fn_7100724570(outputEvent, [this] { m_videoHandler->fn_7100721F50(2); });
    if (result != 0) {
        return result;
    }
    m_hasVideo = true;
    return 0;
}

int MoviePlayer::fn_710071D2F0() {
    if (m_hasVideo == true) {
        nn::os::SystemEventType* sampleEvent = nullptr;
        if (m_extractor->GetSampleAvailableEvent(&sampleEvent, m_videoTrackIndex) != 0) {
            return 0xF;
        }
        int result = m_callbacks->fn_7100724570(sampleEvent, [this] { m_videoHandler->fn_7100721F20(); });
        if (result != 0) {
            return result;
        }
        result = m_eventSlots.add(&m_videoEvent);
        if (result != 0) {
            return result;
        }
        result = m_callbacks->fn_7100723FC0(&m_videoEvent, [this] {
            if (m_videoDone) {
                return;
            }
            nn::os::ClearEvent(&m_videoEvent);
            m_videoDone = true;
            // the audio side is tested only when the video handler did not end it (the original's block order)
            if (!m_videoHandler->fn_7100722350()) {
                if (!m_audioDone) {
                    return;
                }
            } else {
                m_audioDone = true;
            }
            if (m_videoDone == true) {
                if (m_loop == true && ++m_loopsDone < m_loopCount) {
                    fn_710071F100();
                    m_finished = false;
                } else {
                    m_finished = true;
                }
            }
        });
        if (result != 0) {
            return result;
        }
    }
    if (m_hasAudio == true) {
        nn::os::SystemEventType* sampleEvent = nullptr;
        if (m_extractor->GetSampleAvailableEvent(&sampleEvent, m_audioTrackIndex) != 0) {
            return 0xF;
        }
        int result = m_callbacks->fn_7100724570(sampleEvent, [this] { m_audioHandler->fn_710071A5C0(); });
        if (result != 0) {
            return result;
        }
        result = m_eventSlots.add(&m_audioEvent);
        if (result != 0) {
            return result;
        }
        result = m_callbacks->fn_7100723FC0(&m_audioEvent, [this] {
            if (m_audioDone) {
                return;
            }
            nn::os::ClearEvent(&m_audioEvent);
            m_audioDone = true;
            if (m_audioHandler->fn_710071A9B0()) {
                m_videoDone = true;
            }
            if (m_audioDone == true && m_videoDone == true) {
                if (m_loop == true && ++m_loopsDone < m_loopCount) {
                    fn_710071F100();
                    m_finished = false;
                } else {
                    m_finished = true;
                }
            }
        });
        if (result != 0) {
            return result;
        }
    }
    int result = m_callbacks->fn_7100724B40();
    if (result != 0) {
        return result;
    }
    if (m_hasVideo == true) {
        m_videoDone = false;
        result = m_videoHandler->fn_7100721FA0(&m_videoEvent);
        if (result != 0) {
            return result;
        }
        result = m_videoHandler->fn_7100722020();
        if (result != 0) {
            return result;
        }
        result = m_videoHandler->fn_7100722130();
        if (result != 0) {
            return result;
        }
    }
    if (m_hasAudio == true) {
        m_audioDone = false;
        result = m_audioHandler->fn_710071A670(&m_audioEvent);
        if (result != 0) {
            return result;
        }
        result = m_audioHandler->fn_710071A680();
        if (result != 0) {
            return result;
        }
        result = m_audioHandler->fn_710071A790();
        if (result != 0) {
            return result;
        }
    }
    if (m_extractor->Start() != 0) {
        return 0xF;
    }
    m_started = false;
    m_finished = false;
    m_paused = true;
    m_prepared = true;
    return 0;
}

int MoviePlayer::fn_710071D6E0(const char* path) {
    m_path.assign(path);
    m_extractorBuffer = m_allocator->allocate(m_extractorBufferSize, 0x1000);
    if (m_extractorBuffer == nullptr) {
        return 0x11;
    }
    m_pendingTasks.push_back([this] {
        m_allocator->deallocate(m_extractorBuffer);
        m_extractorBuffer = nullptr;
    });
    void* memory = m_allocator->allocate(0x50, 4);
    if (memory == nullptr) {
        return 0x11;
    }
    m_extractor = new (memory) nn::movie::MediaExtractor();
    m_pendingTasks.push_back([this] {
        m_allocator->deallocate(m_extractor);
        m_extractor = nullptr;
    });
    m_pendingTasks.push_back([this] { m_extractor->~MediaExtractor(); });
    if (m_extractor->Initialize(m_extractorBuffer, m_extractorBufferSize, m_extractorCacheSize) != 0) {
        return 0xF;
    }
    if (m_extractor->SetUriMedia(m_path.c_str(), m_path.size()) != 0) {
        return 0xF;
    }
    if (m_extractor->GetTrackCount(&m_trackCount) != 0) {
        return 0xF;
    }
    nn::movie::MediaProperty property;
    for (int i = 0; i < m_trackCount; i++) {
        if (m_extractor->GetTrackProperties(&property, i) != 0) {
            return 0xF;
        }
        char mimeName[0x10];
        if (!property.GetString(mimeName, sizeof(mimeName), "mime")) {
            continue;
        }
        std::string mime(mimeName);
        std::string prefix = mime.substr(0, 6);
        if (prefix == "video/" && m_videoTrackIndex == -1) {
            m_videoTrackIndex = i;
            property.GetInt32(&m_width, "width");
            property.GetInt32(&m_height, "height");
            if (!property.GetSize(&m_maxInputSize, "max-input-size") || m_maxInputSize < m_defaultMaxInputSize) {
                m_maxInputSize = m_defaultMaxInputSize;
            }
            m_videoInfo.m_width = m_width;
            m_videoInfo.m_height = m_height;
            m_videoInfo.m_mime = mime;
            if (!property.GetInt64(&m_videoDuration, "duration-us")) {
                m_videoDuration = 0;
            }
        } else if (prefix == "audio/" && m_audioTrackIndex == -1) {
            property.GetInt32(&m_channelCount, "channel-count");
            property.GetInt32(&m_sampleRate, "sample-rate");
            m_audioTrackIndex = i;
            m_audioInfo.m_channelCount = m_channelCount;
            m_audioInfo.m_sampleRate = m_sampleRate;
            m_audioInfo.m_mime = mime;
            if (!property.GetInt64(&m_audioDuration, "duration-us")) {
                m_audioDuration = 0;
            }
        }
    }
    m_duration = m_audioDuration > 0 ? m_audioDuration : m_videoDuration;
    if (m_height < m_minSize || m_width < m_minSize || m_maxHeight < m_height || m_maxWidth < m_width) {
        m_videoTrackIndex = -1;
    } else if (m_videoTrackIndex >= 0) {
        if (m_extractor->GetTrackMimeType(&m_videoMimeType, m_videoTrackIndex) != 0) {
            return 0xF;
        }
        m_videoInfo.m_track = m_videoTrackIndex;
        memory = m_allocator->allocate(0x608, 4);
        if (memory == nullptr) {
            return 0x11;
        }
        m_videoProperty = new (memory) nn::movie::MediaProperty();
        m_pendingTasks.push_back([this] {
            m_allocator->deallocate(m_videoProperty);
            m_videoProperty = nullptr;
        });
        m_pendingTasks.push_back([this] { m_videoProperty->~MediaProperty(); });
        if (m_extractor->GetTrackProperties(m_videoProperty, m_videoTrackIndex) != 0) {
            return 0xF;
        }
    }
    if (m_audioTrackIndex < 0) {
        return 0;
    }
    if (m_extractor->GetTrackMimeType(&m_audioMimeType, m_audioTrackIndex) != 0) {
        return 0xF;
    }
    m_audioInfo.m_track = m_audioTrackIndex;
    memory = m_allocator->allocate(0x608, 4);
    if (memory == nullptr) {
        return 0x11;
    }
    m_audioProperty = new (memory) nn::movie::MediaProperty();
    m_pendingTasks.push_back([this] {
        m_allocator->deallocate(m_audioProperty);
        m_audioProperty = nullptr;
    });
    m_pendingTasks.push_back([this] { m_audioProperty->~MediaProperty(); });
    if (m_extractor->GetTrackProperties(m_audioProperty, m_audioTrackIndex) != 0) {
        return 0xF;
    }
    return 0;
}

int MoviePlayer::fn_710071DF70() {
    void* memory = m_allocator->allocate(0x50, 4);
    if (memory == nullptr) {
        return 0x11;
    }
    m_audioDecoder = new (memory) movie::AudioDecoder();
    m_pendingTasks.push_back([this] {
        m_allocator->deallocate(m_audioDecoder);
        m_audioDecoder = nullptr;
    });
    m_pendingTasks.push_back([this] { m_audioDecoder->~AudioDecoder(); });
    m_audioInput = m_allocator->allocate(m_audioInputSize, 0x1000);
    if (m_audioInput == nullptr) {
        return 0x11;
    }
    m_pendingTasks.push_back([this] {
        m_allocator->deallocate(m_audioInput);
        m_audioInput = nullptr;
    });
    int result = m_audioDecoder->Initialize(m_audioInput, m_audioInputSize, m_audioMimeType, m_audioOutputFormat,
                                            m_audioCodecMode);
    if (result != 0) {
        return result;
    }
    result = m_audioDecoder->Configure(m_audioProperty, m_audioConfig, m_audioConfigSize);
    if (result != 0) {
        return result;
    }
    nn::movie::MediaProperty requirements;
    result = m_audioDecoder->GetAudioFrameRequirements(&requirements);
    if (result != 0) {
        return result;
    }
    int channelCount = 0;
    int sampleRate = 0;
    unsigned long outputBufferSize = 0;
    if (!requirements.GetInt32(&channelCount, "channel-count")) {
        nn::diag::detail::AbortImpl();
    }
    if (!requirements.GetInt32(&sampleRate, "sample-rate")) {
        nn::diag::detail::AbortImpl();
    }
    if (!requirements.GetSize(&outputBufferSize, "output-buf-size")) {
        nn::diag::detail::AbortImpl();
    }
    for (int i = 0; i < 16; i++) {
        m_audioFrames[i] = nullptr;
    }
    m_sampleRate = sampleRate;
    m_channelCount = channelCount;
    m_audioOutputBufferSize = outputBufferSize;
    for (int i = 0; i < m_audioFrameCount; i++) {
        void* frameMemory = m_allocator->allocate(0x60, 0x1000);
        if (frameMemory == nullptr) {
            return 0x11;
        }
        movie::AudioFrame* frame = new (frameMemory) movie::AudioFrame();
        m_pendingTasks.push_back([this, frame] { m_allocator->deallocate(frame); });
        void* storage = m_allocator->allocate(m_audioOutputBufferSize, 0x1000);
        if (storage == nullptr) {
            return 0x11;
        }
        m_pendingTasks.push_back([this, storage] { m_allocator->deallocate(storage); });
        void* bufferMemory = m_allocator->allocate(0x28, 0x1000);
        if (bufferMemory == nullptr) {
            return 0x11;
        }
        nn::movie::Buffer* buffer = new (bufferMemory) nn::movie::Buffer();
        m_pendingTasks.push_back([this, buffer] { m_allocator->deallocate(buffer); });
        buffer->SetBuffer(storage, m_audioOutputBufferSize, 0);
        result = frame->SetBuffer(buffer);
        if (result != 0) {
            return result;
        }
        frame->SetChannelCount(channelCount);
        m_audioFrames[i] = frame;
    }
    return m_audioDecoder->RegisterAudioFrame(m_audioFrames, m_audioFrameCount);
}

int MoviePlayer::fn_710071E790() {
    void* memory = m_allocator->allocate(0x2F8, 4);
    if (memory == nullptr) {
        return 0x11;
    }
    m_audioOut = new (memory) TUnk_E4CB38();
    m_pendingTasks.push_back([this] {
        m_allocator->deallocate(m_audioOut);
        m_audioOut = nullptr;
    });
    m_pendingTasks.push_back([this] { m_audioOut->~TUnk_E4CB38(); });
    int result = m_audioOut->fn_71007231B0(m_allocator);
    if (result != 0) {
        return result;
    }
    return m_audioOut->fn_71007232F0(m_sampleRate, m_channelCount, m_audioOutputBufferSize);
}

int MoviePlayer::fn_710071EA20() {
    void* memory = m_allocator->allocate(0x50, 4);
    if (memory == nullptr) {
        return 0x11;
    }
    m_videoDecoder = new (memory) movie::VideoDecoder();
    m_pendingTasks.push_back([this] {
        m_allocator->deallocate(m_videoDecoder);
        m_videoDecoder = nullptr;
    });
    m_pendingTasks.push_back([this] { m_videoDecoder->~VideoDecoder(); });
    m_videoInput = m_allocator->allocate(m_videoInputSize, 0x1000);
    if (m_videoInput == nullptr) {
        return 0x11;
    }
    m_pendingTasks.push_back([this] {
        m_allocator->deallocate(m_videoInput);
        m_videoInput = nullptr;
    });
    return m_videoDecoder->Initialize(m_videoInput, m_videoInputSize, m_videoMimeType, m_videoOutputFormat,
                                      m_videoCodecMode);
}

int MoviePlayer::fn_710071EDC0() {
    if (m_paused == false) {
        return 0;
    }
    m_paused = false;
    m_finished = false;
    long start = nn::os::ConvertToTimeSpan(nn::os::GetSystemTick()).GetNanoSeconds() / 1000000;
    bool audioDone = true;
    bool videoDone = true;
    do {
        if (m_hasAudio) {
            audioDone = m_audioHandler->fn_710071A650();
        }
        if (m_hasVideo) {
            videoDone = m_videoHandler->fn_7100721FF0();
        }
        if (audioDone && videoDone) {
            break;
        }
        nn::os::SleepThread(nn::TimeSpan::FromMilliSeconds(1));
    } while (nn::os::ConvertToTimeSpan(nn::os::GetSystemTick()).GetNanoSeconds() / 1000000 - start <=
             m_waitTimeoutMs);
    if (m_hasAudio) {
        m_audioHandler->fn_710071A620();
    }
    if (m_hasVideo) {
        m_videoHandler->fn_7100721FB0();
    }
    m_started = true;
    return 0;
}

int MoviePlayer::fn_710071EF00() {
    if (m_prepared == true) {
        int result = m_callbacks->fn_7100724C00();
        if (result != 0) {
            return result;
        }
        if (m_hasVideo == true && (result = m_videoHandler->fn_7100722100()) != 0) {
            return result;
        }
        if (m_hasAudio == true && (result = m_audioHandler->fn_710071A760()) != 0) {
            return result;
        }
        m_prepared = false;
    }
    m_started = false;
    return 0;
}

int MoviePlayer::fn_710071EF80() {
    if (m_paused) {
        return 0;
    }
    int result;
    if (m_hasAudio && (result = m_audioHandler->fn_710071A7C0()) != 0) {
        return result;
    }
    if (m_hasVideo && (result = m_videoHandler->fn_7100722160()) != 0) {
        return result;
    }
    m_paused = true;
    return 0;
}

int MoviePlayer::fn_710071F000() {
    m_paused = false;
    int result;
    if (m_hasAudio && (result = m_audioHandler->fn_710071A8C0()) != 0) {
        return result;
    }
    if (m_hasVideo && (result = m_videoHandler->fn_7100722260()) != 0) {
        return result;
    }
    return 0;
}

int MoviePlayer::fn_710071F070(int count) {
    if (count >= 1) {
        m_loopCount = count;
        m_loop = true;
    }
    return 0;
}

int MoviePlayer::fn_710071F090(long* posUs) {
    if (m_videoHandler != nullptr && m_hasVideo == true) {
        m_videoHandler->fn_7100722450(posUs);
        return 0;
    }
    if (m_audioHandler != nullptr && m_hasAudio == true) {
        m_audioHandler->fn_710071AAB0(posUs);
        return 0;
    }
    *posUs = 0;
    return 0;
}

int MoviePlayer::fn_710071F100() {
    int result;
    if (m_hasVideo == true) {
        if ((result = m_videoHandler->fn_7100722360()) != 0) {
            return result;
        }
        if ((result = m_videoDecoder->Flush()) != 0) {
            return result;
        }
    }
    if (m_hasAudio == true) {
        if ((result = m_audioHandler->fn_710071A9C0()) != 0) {
            return result;
        }
        if ((result = m_audioDecoder->Flush()) != 0) {
            return result;
        }
    }
    if (m_extractor->SeekTo(nn::TimeSpan::FromMicroSeconds(0), static_cast<nn::movie::SeekMode>(0)) != 0) {
        return 0xF;
    }
    if (m_hasVideo == true) {
        m_videoDone = false;
        if ((result = m_videoDecoder->Start()) != 0) {
            return result;
        }
    }
    if (m_hasAudio == true) {
        m_audioDone = false;
        if ((result = m_audioDecoder->Start()) != 0) {
            return result;
        }
    }
    return 0;
}

bool MoviePlayer::fn_710071F1E0() {
    if (m_threadRunning) {
        return false;
    }
    bool audioDone = m_hasAudio ? m_audioHandler->fn_710071A650() : true;
    bool videoDone = m_hasVideo ? m_videoHandler->fn_7100721FF0() : true;
    return audioDone || videoDone;
}

unsigned char* MoviePlayer::fn_710071F280() {
    if (m_videoHandler != nullptr) {
        // the frame is NV12 bytes (CMovie's decode job converts it)
        return m_videoHandler->m_frames[m_videoHandler->m_frameIndex];
    }
    return nullptr;
}

bool MoviePlayer::fn_710071F2A0() {
    if (m_videoHandler != nullptr) {
        return m_videoHandler->m_frameFlags[m_videoHandler->m_frameIndex];
    }
    return false;
}

void MoviePlayer::fn_710071F2C0(bool value) {
    VideoHandler* video = m_videoHandler;
    if (video != nullptr) {
        video->m_stateFlag = false;
        video->m_atomicFlag = value;
    }
}
