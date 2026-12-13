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

    void* m_threadStack;                    // 0x0: 0x10000 bytes from m_allocator
    bool m_threadCreated;                   // 0x8
    std::atomic<bool> m_threadRunning;      // 0x9: the thread sets it when it starts
    int m_waitStepMs;                       // 0xC: the waits' sleep step
    int m_waitTimeoutMs;                    // 0x10
    bool m_endOfStream;                     // 0x14: fn_7100722A50 passes it to the decoder with each frame
    unsigned char pad_15[0x3];
    nn::os::ThreadType m_thread;            // 0x18
    unsigned long* m_queueBuffer;           // 0x1D8
    nn::os::MessageQueueType m_queue;       // 0x1E0
    MovieEventSlots<3> m_eventSlots;        // 0x228: constructed and destroyed, not used by this unit
    movie::VideoDecoder* m_videoDecoder;    // 0x268
    void* m_initValueA;                     // 0x270
    MovieEventCallbacks* m_callbacks;       // 0x278
    int m_initIndex;                        // 0x280
    unsigned char pad_284[0x4];
    long m_positionUs;                      // 0x288: the player's position (CMovie::pos reads it in microseconds)
    unsigned char pad_290[0x8];
    void* m_initValueB;                     // 0x298
    unsigned char pad_2a0[0x18];
    int m_frameLimitMax;                    // 0x2B8
    unsigned char pad_2bc[0xC];
    mm::mtl::IAllocator* m_allocator;       // 0x2C8
    void* m_userData;                       // 0x2D0
    nn::os::Mutex m_waitMutex;              // 0x2D8
    int m_frameLimit;                       // 0x2F8
    unsigned char pad_2fc[0x4];
    std::vector<movie::VideoFrame*> m_vector300;  // 0x300: element type not seen (8 bytes; freed like 0x318)
    std::vector<movie::VideoFrame*> m_frameQueue;  // 0x318: fn_7100722A50 appends the frames it acquires
    unsigned char pad_330[0x5];
    bool m_finalized;                       // 0x335: Finalize sets it and does nothing once it is set
    unsigned char pad_336;
    std::atomic<bool> m_ackCommand11;       // 0x337
    unsigned char pad_338;
    std::atomic<bool> m_ackCommand5;        // 0x339
    std::atomic<bool> m_ackCommand6;        // 0x33A
    unsigned char pad_33b;
    int m_frameCount;                       // 0x33C
    signed char m_writeIndex;               // 0x340: which of the two frames the next one is written to
    signed char m_frameIndex;               // 0x341: which of the two frames is current
    bool m_stateFlag;                       // 0x342
    std::atomic<bool> m_atomicFlag;         // 0x343
    unsigned char pad_344[0x4];
    void* m_frames[2];                      // 0x348: Initialize copies them from the player
    bool m_frameFlags[2];                   // 0x358: set when a frame is written to the buffer
    unsigned char pad_35a[0x6];
    long m_frameSize;                       // 0x360: the movie player's frame size (MoviePlayer::m_frameSize)
    int m_width;                            // 0x368
    int m_height;                           // 0x36C
    nn::movie::Buffer* m_buffer;            // 0x370: Finalize frees its storage, then it, through m_allocator
    nn::os::TimerEventType m_timerEvent;    // 0x378: the callbacks object signals it; the lambda clears it, posts 9
    int m_state;                            // 0x3B8
    int m_mode;                             // 0x3BC: Initialize's mode; the frame step branches on 1 and 2
    // set with the mode (2, 3 by the constructor; 1, 3 for mode 1) and read by no function of this unit
    int m_modeFormatA;                      // 0x3C0
    int m_modeFormatB;                      // 0x3C4
};

#endif
