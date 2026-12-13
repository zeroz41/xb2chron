#ifndef CLASSES_MOVIE_MOVIEPLAYER_H
#define CLASSES_MOVIE_MOVIEPLAYER_H

#include <atomic>
#include <deque>
#include <functional>
#include <string>
#include <utility>
#include "classes/movie/AudioHandler.h"
#include "classes/movie/VideoHandler.h"
#include "movie/Decoder.h"
#include "nn/movie.h"
#include "nn/os.h"
#include "mm/mtl/FixStr.h"

// The Switch 2 movie player (unit 0x7100719F30, after AudioHandler). The class name comes from the name its
// Initialize (fn_710071BDA0) gives the thread it creates on itself ("MoviePlayerThread"); no symbol names it.
// CMovieNX::CMovie keeps it at 0x8 (its forwarders fn_71007196F0.. call these members). Function names are
// placeholders; fields are named by role (the names are not the original's).
// A track's description: its "mime" and the numbers the player read for it. Role name; the name is not the original's.
struct AudioTrackInfo {
    std::string m_mime;
    int m_track = -1;
    int m_sampleRate = 0;
    int m_channelCount = 0;
};
struct VideoTrackInfo {
    std::string m_mime;
    int m_track = -1;
    int m_width = 0;
    int m_height = 0;
};

class MoviePlayer {
public:
    // A queued call that runs when the task is destroyed while still armed (~Task, fn_710071C120). Moving swaps the
    // call and the flag with a fresh unarmed task (the deque's push_back, fn_710071C060). Role name.
    struct Task {
        template <class F>
        Task(F func) : m_func(func), m_armed(true) {}
        Task(Task&& other) : m_func([] {}), m_armed(false) {
            m_func.swap(other.m_func);
            std::swap(m_armed, other.m_armed);
        }
        ~Task() {
            if (m_armed) {
                m_func();
            }
        }

        std::function<void()> m_func;
        bool m_armed;
    };

    MoviePlayer();  // fn_710071B820: CMovieNX::CMovie's constructor news it (0x6E8 bytes)
    ~MoviePlayer();  // fn_710071BAA0
    int fn_710071BDA0(mm::mtl::IAllocator* allocator);  // Initialize: creates "MoviePlayerThread"
    void fn_710071BC00();  // Finalize
    static void fn_710071C1B0(void* arg);  // the thread entry: runs fn_710071C320
    int fn_710071C1C0();  // finalizes the audio side
    // CMovie::set_file's: waits for the previous run, resolves path into m_realPath and starts the thread on it
    int fn_710071C2C0(const char* path);
    void fn_710071C320();  // the thread's body
    int fn_710071C3C0(const char* path);  // creates the callbacks object, opens path (fn_710071D6E0), the 0x268 object
    int fn_710071C870();  // sets up the audio track: config, decoder (fn_710071DF70), AudioHandler, events
    int fn_710071CCA0(bool flag);  // sets up the video track: config, decoder (fn_710071EA20), frames, VideoHandler
    int fn_710071D2F0();  // registers both sides' events and starts the handlers and the extractor
    int fn_710071D6E0(const char* path);  // creates the extractor on path and picks the first video and audio tracks
    int fn_710071DF70();  // creates and configures the audio decoder and its frames
    int fn_710071E790();  // creates the 0x270 object (TUnk_E4CB38) for the audio track
    int fn_710071EA20();  // creates the video decoder
    int fn_710071EDC0();
    int fn_710071EF00();  // stops both sides (CMovie::stop's)
    int fn_710071EF80();  // pauses both sides
    int fn_710071F000();  // resumes both sides
    int fn_710071F070(int count);
    int fn_710071F090(long* posUs);  // CMovie::pos's: the position in microseconds (video's, else audio's, else 0)
    int fn_710071F100();  // restarts playback for the next loop (the end-of-stream callbacks call it)
    bool fn_710071F1E0();
    unsigned char* fn_710071F280();  // CMovie::update's: the frame its decode job converts
    bool fn_710071F2A0();
    void fn_710071F2C0(bool value);

    // Fields are named by role (the names are not the original's); the values in comments are the constructor's.
    MovieEventCallbacks* m_callbacks = nullptr;     // 0x0
    mm::mtl::IAllocator* m_allocator = nullptr;     // 0x8: Initialize's argument
    bool m_hasAudio = false;                        // 0x10
    bool m_audioDone = true;                        // 0x11: the audio end-of-stream callback sets it
    bool m_hasVideo = false;                        // 0x12
    bool m_videoDone = true;                        // 0x13: the video end-of-stream callback sets it
    unsigned char pad_14[0x4];
    nn::os::EventType m_audioEvent{};               // 0x18
    nn::os::EventType m_videoEvent{};               // 0x40
    MovieEventSlots<4> m_eventSlots;                // 0x68
    int m_waitTimeoutMs = 200;                      // 0xB0 (200)
    unsigned char pad_b4[0x4];
    unsigned long m_extractorCacheSize = 0x4000000; // 0xB8 (0x4000000): MediaExtractor::Initialize's last argument
    unsigned long m_defaultMaxInputSize = 0x10000;  // 0xC0 (0x10000): when the video track has no max-input-size
    int m_extractorBufferSize = 0x6400000;          // 0xC8 (0x6400000)
    unsigned char pad_cc[0x4];
    unsigned long m_videoInputSize = 0x14000000;    // 0xD0 (0x14000000)
    void* m_videoConfig = nullptr;                  // 0xD8: the video track's configuration
    void* m_videoInput = nullptr;                   // 0xE0: the video decoder's buffer
    nn::movie::MediaMimeType m_videoMimeType = static_cast<nn::movie::MediaMimeType>(-1); // 0xE8 (-1)
    unsigned char pad_ec[0x4];
    nn::movie::MediaProperty* m_videoProperty = nullptr; // 0xF0
    movie::VideoCodecMode m_videoCodecMode = static_cast<movie::VideoCodecMode>(2); // 0xF8 (2)
    movie::VideoDecoderOutputFormat m_videoOutputFormat = static_cast<movie::VideoDecoderOutputFormat>(2); // 0xFC (2)
    movie::VideoDecoder* m_videoDecoder = nullptr;  // 0x100
    movie::VideoFrame* m_videoFrames[4]{};          // 0x108
    movie::PixelStorageType m_pixelStorageType = static_cast<movie::PixelStorageType>(3); // 0x128 (3)
    int m_minSize = 0x80;                           // 0x12C (0x80): smaller videos are not played
    int m_maxWidth = 3840;                          // 0x130 (3840)
    int m_maxHeight = 2160;                         // 0x134 (2160)
    VideoHandler* m_videoHandler = nullptr;         // 0x138
    unsigned long m_videoConfigSize = 0;            // 0x140
    int m_width = 0;                                // 0x148
    int m_height = 0;                               // 0x14C
    int m_videoTrackIndex = -1;                     // 0x150: -1 = none
    int m_videoFrameCount = 1;                      // 0x154 (1)
    int m_videoRate = 60;                           // 0x158 (60; role inferred)
    unsigned char pad_15c[0x4];
    unsigned long m_videoOutputBufferSize = 0;      // 0x160: "output-buf-size"
    int m_audioInputSize = 0x1400000;               // 0x168 (0x1400000)
    unsigned char pad_16c[0x4];
    void* m_audioInput = nullptr;                   // 0x170: the audio decoder's buffer
    void* m_audioConfig = nullptr;                  // 0x178: the audio track's configuration
    nn::movie::MediaProperty* m_audioProperty = nullptr; // 0x180
    nn::movie::MediaMimeType m_audioMimeType = static_cast<nn::movie::MediaMimeType>(-1); // 0x188 (-1)
    movie::AudioCodecMode m_audioCodecMode = static_cast<movie::AudioCodecMode>(1); // 0x18C (1)
    movie::AudioDecoderOutputFormat m_audioOutputFormat = static_cast<movie::AudioDecoderOutputFormat>(2); // 0x190 (2)
    unsigned char pad_194[0x4];
    movie::AudioDecoder* m_audioDecoder = nullptr;  // 0x198
    movie::AudioFrame* m_audioFrames[16]{};         // 0x1A0
    AudioHandler* m_audioHandler = nullptr;         // 0x220
    unsigned long m_audioConfigSize = 0;            // 0x228
    int m_audioTrackIndex = -1;                     // 0x230: -1 = none (AudioHandler's index)
    int m_audioFrameCount = 8;                      // 0x234 (8; AudioHandler's frame limit)
    int m_sampleRate = 48000;                       // 0x238 (48000)
    int m_channelCount = 2;                         // 0x23C (2)
    unsigned long m_audioOutputBufferSize = 0;      // 0x240: "output-buf-size"
    void* m_extractorBuffer = nullptr;              // 0x248
    int m_trackCount = 0;                           // 0x250
    unsigned char pad_254[0x4];
    unsigned long m_maxInputSize = 0;               // 0x258: the video track's "max-input-size"
    nn::movie::MediaExtractor* m_extractor = nullptr; // 0x260
    TUnk_724E80* m_sync = nullptr;                  // 0x268: AudioHandler's and VideoHandler's valueC
    TUnk_E4CB38* m_audioOut = nullptr;              // 0x270: AudioHandler's valueB
    std::string m_path;                             // 0x278
    // set by the constructor and read by no function of the unit (roles unknown; the names are not the original's)
    long m_presetValue = 0;                         // 0x290
    bool m_presetFlagA = false;                     // 0x298
    bool m_presetFlagB = false;                     // 0x299
    bool m_presetFlagC = false;                     // 0x29A
    bool m_finalized = false;                       // 0x29B: Finalize sets it and does nothing once it is set
    unsigned char pad_29c[0x4];
    std::deque<Task> m_pendingTasks;                // 0x2A0: cleanups of what an open created
    AudioTrackInfo m_audioInfo;                     // 0x2D0
    VideoTrackInfo m_videoInfo;                     // 0x2F8
    bool m_loop = false;                            // 0x320: fn_710071F070 sets it with the count
    unsigned char pad_321[0x3];
    int m_loopCount = 0;                            // 0x324
    int m_loopsDone = 0;                            // 0x328: the end-of-stream callbacks count it up to 0x324
    unsigned char pad_32c[0x4];
    // set by the constructor (250 ms and 100 ms in microseconds, the unit of the durations that follow) and read by no
    // function of the unit (roles unknown; the names are not the original's)
    long m_presetTimeUsA = 250000;                  // 0x330
    long m_presetTimeUsB = 100000;                  // 0x338
    long m_audioDuration = 0;                       // 0x340: the audio track's "duration-us"
    long m_videoDuration = 0;                       // 0x348: the video track's "duration-us"
    long m_duration = 0;                            // 0x350: audio's when positive, else video's
    std::deque<Task> m_tasks;                       // 0x358: cleanups of what Initialize created
    nn::os::EventType m_taskEvent{};                // 0x388
    bool m_finished = false;                        // 0x3B0: the end-of-stream callbacks set it when playback ends
                                                    // (CMovie::isplaying returns its inverse)
    unsigned char pad_3b1[0x7];
    MovieEventSlots<2> m_ownEventSlots;             // 0x3B8
    void* m_frameBuffer = nullptr;                  // 0x3F0: Finalize frees it through m_allocator
    void* m_frameBufferB = nullptr;                 // 0x3F8: VideoHandler's two frames (CMovie::update converts them)
    void* m_frameBufferC = nullptr;                 // 0x400
    long m_frameSize = 0;                           // 0x408: one third of 0x3F0's size (fn_710071CCA0)
    bool m_paused = false;                          // 0x410: CMovie::ispause returns it
    bool m_prepared = false;                        // 0x411: fn_710071D2F0 sets it, the stop (fn_710071EF00) clears it
    bool m_started = false;                         // 0x412: the start (fn_710071EDC0) sets it; CMovie::play resumes
                                                    // while it is set
    unsigned char pad_413[0x5];
    nn::os::ThreadType m_thread{};                  // 0x418
    void* m_threadStack = nullptr;                  // 0x5D8
    bool m_threadCreated = false;                   // 0x5E0
    std::atomic<bool> m_threadRunning{false};       // 0x5E1
    unsigned char pad_5e2[0x2];
    mm::mtl::FixStr<256> m_realPath;                // 0x5E4: set_file's path (DevFileTh::getRealName); the thread opens it
};

#endif
