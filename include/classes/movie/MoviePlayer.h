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

// The Switch 2 movie player (unit 0x7100719F30, after AudioHandler). The class name comes from the name its
// Initialize (fn_710071BDA0) gives the thread it creates on itself ("MoviePlayerThread"); no symbol names it.
// CMovieNX::CMovie keeps it at 0x8 (its forwarders fn_71007196F0.. call these members). Function names are
// placeholders; fields are named by role (the names are not the original's).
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

    ~MoviePlayer();  // fn_710071BAA0
    int fn_710071BDA0(mm::mtl::IAllocator* allocator);  // Initialize: creates "MoviePlayerThread"
    void fn_710071BC00();  // Finalize
    static void fn_710071C1B0(void* arg);  // the thread entry: runs fn_710071C320
    int fn_710071C1C0();  // finalizes the audio side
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
    int fn_710071EF00();
    int fn_710071EF80();  // pauses both sides
    int fn_710071F000();  // resumes both sides
    int fn_710071F070(int count);
    int fn_710071F090(void** out);
    int fn_710071F100();  // restarts playback for the next loop (the end-of-stream callbacks call it)
    bool fn_710071F1E0();
    void* fn_710071F280();
    bool fn_710071F2A0();
    void fn_710071F2C0(bool value);

    // Fields are named by role (the names are not the original's); the values in comments are the constructor's.
    MovieEventCallbacks* m_callbacks;               // 0x0
    mm::mtl::IAllocator* m_allocator;               // 0x8: Initialize's argument
    bool m_hasAudio;                                // 0x10
    bool m_audioDone;                               // 0x11: the audio end-of-stream callback sets it
    bool m_hasVideo;                                // 0x12
    bool m_videoDone;                               // 0x13: the video end-of-stream callback sets it
    unsigned char pad_14[0x4];
    nn::os::EventType m_audioEvent;                 // 0x18
    nn::os::EventType m_videoEvent;                 // 0x40
    MovieEventSlots<4> m_eventSlots;                // 0x68
    int m_waitTimeoutMs;                            // 0xB0 (200)
    unsigned char pad_b4[0x4];
    unsigned long m_extractorCacheSize;             // 0xB8 (0x4000000): MediaExtractor::Initialize's last argument
    unsigned long m_defaultMaxInputSize;            // 0xC0 (0x10000): when the video track has no max-input-size
    int m_extractorBufferSize;                      // 0xC8 (0x6400000)
    unsigned char pad_cc[0x4];
    unsigned long m_videoInputSize;                 // 0xD0 (0x14000000)
    void* m_videoConfig;                            // 0xD8: the video track's configuration
    void* m_videoInput;                             // 0xE0: the video decoder's buffer
    nn::movie::MediaMimeType m_videoMimeType;       // 0xE8 (-1)
    unsigned char pad_ec[0x4];
    nn::movie::MediaProperty* m_videoProperty;      // 0xF0
    movie::VideoCodecMode m_videoCodecMode;         // 0xF8 (2)
    movie::VideoDecoderOutputFormat m_videoOutputFormat;  // 0xFC (2)
    movie::VideoDecoder* m_videoDecoder;            // 0x100
    movie::VideoFrame* m_videoFrames[4];            // 0x108
    movie::PixelStorageType m_pixelStorageType;     // 0x128 (3)
    int m_minSize;                                  // 0x12C (0x80): smaller videos are not played
    int m_maxWidth;                                 // 0x130 (3840)
    int m_maxHeight;                                // 0x134 (2160)
    VideoHandler* m_videoHandler;                   // 0x138
    unsigned long m_videoConfigSize;                // 0x140
    int m_width;                                    // 0x148
    int m_height;                                   // 0x14C
    int m_videoTrackIndex;                          // 0x150: -1 = none
    int m_videoFrameCount;                          // 0x154 (1)
    int m_videoRate;                                // 0x158 (60; role inferred)
    unsigned char pad_15c[0x4];
    unsigned long m_videoOutputBufferSize;          // 0x160: "output-buf-size"
    int m_audioInputSize;                           // 0x168 (0x1400000)
    unsigned char pad_16c[0x4];
    void* m_audioInput;                             // 0x170: the audio decoder's buffer
    void* m_audioConfig;                            // 0x178: the audio track's configuration
    nn::movie::MediaProperty* m_audioProperty;      // 0x180
    nn::movie::MediaMimeType m_audioMimeType;       // 0x188 (-1)
    movie::AudioCodecMode m_audioCodecMode;         // 0x18C (1)
    movie::AudioDecoderOutputFormat m_audioOutputFormat;  // 0x190 (2)
    unsigned char pad_194[0x4];
    movie::AudioDecoder* m_audioDecoder;            // 0x198
    movie::AudioFrame* m_audioFrames[16];           // 0x1A0
    AudioHandler* m_audioHandler;                   // 0x220
    unsigned long m_audioConfigSize;                // 0x228
    int m_audioTrackIndex;                          // 0x230: -1 = none (AudioHandler's index)
    int m_audioFrameCount;                          // 0x234 (8; AudioHandler's frame limit)
    int m_sampleRate;                               // 0x238 (48000)
    int m_channelCount;                             // 0x23C (2)
    unsigned long m_audioOutputBufferSize;          // 0x240: "output-buf-size"
    void* m_extractorBuffer;                        // 0x248
    int m_trackCount;                               // 0x250
    unsigned char pad_254[0x4];
    unsigned long m_maxInputSize;                   // 0x258: the video track's "max-input-size"
    nn::movie::MediaExtractor* m_extractor;         // 0x260
    TUnk_724E80* m_sync;                            // 0x268: AudioHandler's and VideoHandler's valueC
    TUnk_E4CB38* m_audioOut;                        // 0x270: AudioHandler's valueB
    std::string m_path;                             // 0x278
    unsigned char pad_290[0xB];
    bool m_finalized;                               // 0x29B: Finalize sets it and does nothing once it is set
    unsigned char pad_29c[0x4];
    std::deque<Task> m_pendingTasks;                // 0x2A0: cleanups of what an open created
    std::string m_audioMime;                        // 0x2D0: the audio track's "mime"
    int m_audioTrack;                               // 0x2E8 (-1): copy of 0x230
    int m_audioSampleRate;                          // 0x2EC: copy of 0x238
    int m_audioChannelCount;                        // 0x2F0: copy of 0x23C
    unsigned char pad_2f4[0x4];
    std::string m_videoMime;                        // 0x2F8: the video track's "mime"
    int m_videoTrack;                               // 0x310 (-1): copy of 0x150
    int m_videoWidth;                               // 0x314: copy of 0x148
    int m_videoHeight;                              // 0x318: copy of 0x14C
    unsigned char pad_31c[0x4];
    bool m_loop;                                    // 0x320: fn_710071F070 sets it with the count
    unsigned char pad_321[0x3];
    int m_loopCount;                                // 0x324
    int m_loopsDone;                                // 0x328: the end-of-stream callbacks count it up to 0x324
    unsigned char pad_32c[0x14];
    long m_audioDuration;                           // 0x340: the audio track's "duration-us"
    long m_videoDuration;                           // 0x348: the video track's "duration-us"
    long m_duration;                                // 0x350: audio's when positive, else video's
    std::deque<Task> m_tasks;                       // 0x358: cleanups of what Initialize created
    nn::os::EventType m_taskEvent;                  // 0x388
    bool m_taskEventSignaled;                       // 0x3B0: the end-of-stream callbacks set it when playback ends
    unsigned char pad_3b1[0x7];
    MovieEventSlots<2> m_ownEventSlots;             // 0x3B8
    void* m_frameBuffer;                            // 0x3F0: Finalize frees it through m_allocator
    void* m_frameBufferB;                           // 0x3F8
    void* m_frameBufferC;                           // 0x400
    long m_frameSize;                               // 0x408: one third of 0x3F0's size (fn_710071CCA0)
    bool m_paused;                                  // 0x410
    bool m_flagE;                                   // 0x411 (cleared with 0x410..0x412; role not known)
    bool m_endWaitDone;                             // 0x412
    unsigned char pad_413[0x5];
    nn::os::ThreadType m_thread;                    // 0x418
    void* m_threadStack;                            // 0x5D8
    bool m_threadCreated;                           // 0x5E0
    std::atomic<bool> m_threadRunning;              // 0x5E1
    unsigned char pad_5e2[0x6];
};

#endif
