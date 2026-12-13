#ifndef CLASSES_MOVIE_VIDEOHANDLER_H
#define CLASSES_MOVIE_VIDEOHANDLER_H

#include <atomic>
#include <vector>
#include "classes/movie/AudioHandler.h"
#include "nn/os.h"
#include "nn/movie.h"
#include "movie/Decoder.h"
#include "classes/mm/mtl/IAllocator.h"

// The Switch 2 movie player's video side (unit 0x7100721A80; its thread is named "RenderThread"). Role name, chosen
// to pair with AudioHandler; no symbol or string names the class. It is built like AudioHandler (thread, message
// queue, wait mutex, the callbacks object's event entry, a lambda posting a command), with a timer event in place of
// AudioHandler's callback event. The movie player (MoviePlayer, unit 0x7100719F30) allocates 0x3C8 bytes for it.
// Function names are placeholders; fields are named by role (the names are not the original's).
class VideoHandler {
public:
    VideoHandler();   // fn_7100721A80
    ~VideoHandler();  // fn_7100721BF0
    void fn_7100721C60();  // Finalize: the player's Finalize calls it before movie::VideoDecoder::Finalize
    // Initialize (the movie player passes its extractor, video decoder, track index, the movie's width and height,
    // its frame count and its two frame buffers); 0x11 when an allocation fails, 0x1F when the thread is not created
    int fn_7100721D60(mm::mtl::IAllocator* allocator, void* valueA, movie::VideoDecoder* videoDecoder, int index, int mode,
                      void* valueB, MovieEventCallbacks* callbacks, int width, int height, int frameLimit,
                      void* const* frames, long frameSize);
    // the thread entry: runs fn_7100722460 on the handler passed as its argument
    static void fn_7100721F10(void* arg);
    void fn_7100722460();  // the thread's body
    int fn_7100721F20();  // posts 0
    int fn_7100721F50(unsigned int command);  // posts command (9 clears the timer event first)
    int fn_7100721FA0(void* value);
    int fn_7100721FB0();  // the player calls it when it stops (posts 8, resets the frame indices and flags)
    bool fn_7100721FF0();  // whether all frames up to the limit are out (as AudioHandler::fn_710071A650)
    int fn_7100722020();  // starts the thread and waits until it runs (0x12 on time-out)
    int fn_7100722100();  // posts 4
    int fn_7100722130();  // posts 3
    int fn_7100722160();  // pauses: posts 5 and waits for its acknowledgement
    int fn_7100722260();  // resumes: posts 6 and waits for its acknowledgement
    int fn_7100722350();
    int fn_7100722360();  // posts 11 and waits for its acknowledgement
    int fn_7100722450(long* posUs);  // *posUs = m_positionUs (as AudioHandler::fn_710071AAB0)
    // acquires the next decoded frame and queues it (0 at the end of the stream or when none is ready, 0x7B)
    int fn_7100722A50();

    // Every field has a default member initializer: the constructor value-initializes them one by one (as
    // AudioHandler's; the original's stores skip the padding).
    void* m_threadStack = nullptr;          // 0x0: 0x10000 bytes from m_allocator
    bool m_threadCreated = false;           // 0x8
    std::atomic<bool> m_threadRunning{false};  // 0x9: the thread sets it when it starts
    int m_waitStepMs = 2;                   // 0xC: the waits' sleep step
    int m_waitTimeoutMs = 500;              // 0x10
    bool m_endOfStream = false;             // 0x14: fn_7100722A50 passes it to the decoder with each frame
    nn::os::ThreadType m_thread{};          // 0x18
    unsigned long* m_queueBuffer = nullptr;  // 0x1D8
    nn::os::MessageQueueType m_queue;       // 0x1E0: left to InitializeMessageQueue
    MovieEventSlots<3> m_eventSlots;        // 0x228: constructed and destroyed, not used by this unit
    movie::VideoDecoder* m_videoDecoder = nullptr;  // 0x268
    void* m_initValueA = nullptr;           // 0x270
    MovieEventCallbacks* m_callbacks = nullptr;  // 0x278
    int m_initIndex = -1;                   // 0x280
    // 0x284: set by the constructor and the commands 6 and 11; the frame step clears it as it reports the first
    // frame's time (fn_7100724EE0), as AudioHandler's m_reportStart
    bool m_reportStart = true;
    long m_positionUs = 0;                  // 0x288: the player's position (CMovie::pos reads it in microseconds)
    int m_skippedFrameCount = 0;            // 0x290: fn_7100722EC0 counts the frames fn_7100724F80 says to skip
    void* m_initValueB = nullptr;           // 0x298
    long m_timerFirstUs = 8000;             // 0x2A0: command 8 starts the periodic timer event with it (x1000 ns)
    long m_timerIntervalUs = 4000;          // 0x2A8: and this interval
    long m_lateLimitUs = 4000;              // 0x2B0: the frame step presents a frame less late than this
    int m_frameLimitMax = 2;                // 0x2B8
    // 0x2C0: raised to the track's "input-buf-size"; the size of the input buffer the thread's command 0 allocates
    unsigned long m_inputBufferSize = 0;
    mm::mtl::IAllocator* m_allocator = nullptr;  // 0x2C8
    void* m_userData = nullptr;             // 0x2D0
    nn::os::Mutex m_waitMutex{true};        // 0x2D8
    int m_frameLimit = 2;                   // 0x2F8
    std::vector<movie::VideoFrame*> m_vector300;  // 0x300: element type not seen (8 bytes; freed like 0x318)
    std::vector<movie::VideoFrame*> m_frameQueue;  // 0x318: fn_7100722A50 appends the frames it acquires
    bool m_outputDone = false;              // 0x330: the commands 11 and 12 clear it; the frame step reads it
    bool m_reservedFlag = false;            // 0x331: cleared by the constructor, read by no function of this unit
    bool m_decoding = false;                // 0x332: the decoder is started (command 3; command 4 stops it)
    bool m_stepping = false;                // 0x333: the timer's command 9 runs the frame step while it is set
    bool m_prepared = false;                // 0x334: command 0 created the input buffer
    bool m_finalized = false;               // 0x335: Finalize sets it and does nothing once it is set
    std::atomic<bool> m_paused{false};      // 0x336: command 5 sets it, command 6 clears it
    std::atomic<bool> m_ackCommand11{false};  // 0x337
    std::atomic<bool> m_ackCommand12{false};  // 0x338
    std::atomic<bool> m_ackCommand5{false};  // 0x339
    std::atomic<bool> m_ackCommand6{false};  // 0x33A
    bool m_inputPending = false;            // 0x33B: fn_7100722880 read input the decoder has not taken yet
    int m_frameCount = 0;                   // 0x33C
    signed char m_writeIndex = 0;           // 0x340: which of the two frames the next one is written to
    signed char m_frameIndex = 0;           // 0x341: which of the two frames is current
    bool m_stateFlag = false;               // 0x342
    std::atomic<bool> m_atomicFlag{false};  // 0x343
    unsigned char* m_frames[2] = {};        // 0x348: the two NV12 frame buffers; Initialize copies them from the player
    bool m_frameFlags[2] = {};              // 0x358: set when a frame is written to the buffer
    long m_frameSize = 0;                   // 0x360: the movie player's frame size (MoviePlayer::m_frameSize)
    int m_width = 0;                        // 0x368
    int m_height = 0;                       // 0x36C
    nn::movie::Buffer* m_buffer = nullptr;  // 0x370: Finalize frees its storage, then it, through m_allocator
    nn::os::TimerEventType m_timerEvent{};  // 0x378: the callbacks object signals it; the lambda clears it, posts 9
    int m_state = 0;                        // 0x3B8
    int m_mode = 2;                         // 0x3BC: Initialize's mode; the frame step branches on 1 and 2
    // set with the mode (3, 2 by the constructor; 1, 3 for mode 1) and read by no function of this unit
    int m_modeFormatA = 3;                  // 0x3C0
    int m_modeFormatB = 2;                  // 0x3C4
};

#endif
