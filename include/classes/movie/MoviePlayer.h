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
    int fn_710071EDC0();
    int fn_710071EF00();
    int fn_710071EF80();  // pauses both sides
    int fn_710071F000();  // resumes both sides
    int fn_710071F070(int count);
    int fn_710071F090(void** out);
    int fn_710071F100();
    bool fn_710071F1E0();
    void* fn_710071F280();
    bool fn_710071F2A0();
    void fn_710071F2C0(bool value);

    MovieEventCallbacks* m_callbacks;               // 0x0
    mm::mtl::IAllocator* m_allocator;               // 0x8: Initialize's argument
    bool m_hasAudio;                                // 0x10
    bool pad_11;                                      // 0x11
    bool m_hasVideo;                                // 0x12
    bool pad_13;                                      // 0x13
    unsigned char pad_14[0x4];
    nn::os::EventType m_audioEvent;                 // 0x18
    nn::os::EventType m_videoEvent;                 // 0x40
    MovieEventSlots<4> m_eventSlots;                // 0x68
    int m_waitTimeoutMs;                            // 0xB0
    unsigned char pad_b4[0x4C];
    movie::VideoDecoder* m_videoDecoder;            // 0x100
    unsigned char pad_108[0x30];
    VideoHandler* m_videoHandler;                   // 0x138
    // 0x140..0x190, 0x228..0x270: per-movie state Initialize resets (roles not known; grouped by the side whose
    // track index sits among them: fn_710071CCA0 reads 0x150 with 0x140, fn_710071C870 passes 0x230..0x270 to
    // AudioHandler::fn_710071A320)
    void* m_videoStateA;                            // 0x140
    void* m_videoStateB;                            // 0x148
    int m_videoTrackIndex;                          // 0x150: -1 = none
    unsigned char pad_154[0xC];
    void* m_videoStateC;                            // 0x160
    unsigned char pad_168[0x8];
    void* m_videoStateD;                            // 0x170
    void* m_videoBuffer;                            // 0x178: fn_710071C870 allocates it (0x1000-aligned)
    long m_videoStateE;                             // 0x180
    int m_videoStateF;                              // 0x188: Initialize sets -1
    int m_videoStateG;                              // 0x18C: Initialize sets 1
    int m_videoStateH;                              // 0x190: Initialize sets 2
    unsigned char pad_194[0x4];
    movie::AudioDecoder* m_audioDecoder;            // 0x198
    unsigned char pad_1a0[0x80];
    AudioHandler* m_audioHandler;                   // 0x220
    void* m_audioStateA;                            // 0x228
    int m_audioTrackIndex;                          // 0x230: -1 = none (AudioHandler's index)
    int m_audioFrameLimit;                          // 0x234 (AudioHandler's frame limit)
    unsigned char pad_238[0x8];
    void* m_audioStateB;                            // 0x240
    void* m_audioStateC;                            // 0x248
    int m_audioStateD;                              // 0x250
    unsigned char pad_254[0x4];
    void* m_audioStateE;                            // 0x258
    nn::movie::MediaExtractor* m_extractor;         // 0x260
    void* m_audioValueC;                            // 0x268: AudioHandler's valueC
    void* m_audioValueB;                            // 0x270: AudioHandler's valueB (an object with virtual calls)
    std::string m_stringA;                        // 0x278
    unsigned char pad_290[0xB];
    bool m_finalized;                               // 0x29B: Finalize sets it and does nothing once it is set
    unsigned char pad_29c[0x4];
    std::deque<Task> m_pendingTasks;                    // 0x2A0
    std::string m_stringB;                        // 0x2D0
    unsigned char pad_2e8[0x10];
    std::string m_stringC;                        // 0x2F8
    unsigned char pad_310[0x10];
    bool m_loop;                                    // 0x320: fn_710071F070 sets it with the count
    unsigned char pad_321[0x3];
    int m_loopCount;                                // 0x324
    int m_loopsDone;                                // 0x328: reset with the count (role inferred)
    unsigned char pad_32c[0x14];
    void* m_listA;                                  // 0x340
    void* m_listB;                                  // 0x348
    void* m_listC;                                  // 0x350
    std::deque<Task> m_tasks;                       // 0x358
    nn::os::EventType m_taskEvent;                   // 0x388
    bool m_taskEventSignaled;                                     // 0x3B0
    unsigned char pad_3b1[0x7];
    MovieEventSlots<2> m_ownEventSlots;             // 0x3B8
    void* m_frameBuffer;                            // 0x3F0: Finalize frees it through m_allocator
    void* m_frameBufferB;                           // 0x3F8
    void* m_frameBufferC;                           // 0x400
    int m_frameBufferD;                             // 0x408 (Initialize's one 8-byte store covers it and 0x40C..0x40F)
    bool m_flagA;                                   // 0x40C: 0x40C..0x412 are cleared together (roles not known)
    bool m_flagB;                                   // 0x40D
    bool m_flagC;                                   // 0x40E
    bool m_flagD;                                   // 0x40F
    bool m_paused;                                  // 0x410
    bool m_flagE;                                   // 0x411 (cleared with 0x40C..0x412; role not known)
    bool m_endWaitDone;                                     // 0x412
    unsigned char pad_413[0x5];
    nn::os::ThreadType m_thread;                    // 0x418
    void* m_threadStack;                            // 0x5D8
    bool m_threadCreated;                           // 0x5E0
    std::atomic<bool> m_threadRunning;              // 0x5E1
    unsigned char pad_5e2[0x6];
};

#endif
