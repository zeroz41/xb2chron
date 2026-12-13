#ifndef CLASSES_MOVIE_AUDIOHANDLER_H
#define CLASSES_MOVIE_AUDIOHANDLER_H

#include <atomic>
#include <functional>
#include <vector>
#include "nn/os.h"
#include "nn/audio.h"
#include "classes/mm/mtl/IAllocator.h"
#include "nn/movie.h"

namespace movie { class AudioFrame; }

// Up to N events behind one mutex (AudioHandler 4 at 0x2A8, the movie player 2 at 0x3B8); inlined at every use.
// Role name; the name is not the original's.
template <int N>
struct MovieEventSlots {
    // a recursive mutex, then the slots and the count cleared (stored after InitializeMutex returns)
    MovieEventSlots() : m_mutex(true), m_events(), m_count(0) {}

    // 0x16 when all N slots are taken
    int add(nn::os::EventType* event) {
        m_mutex.Lock();
        if (m_count == N) {
            m_mutex.Unlock();
            return 0x16;
        }
        nn::os::InitializeEvent(event, false, nn::os::EventClearMode_AutoClear);
        for (int i = 0; i < N; i++) {
            if (m_events[i] == nullptr) {
                m_events[i] = event;
                m_count++;
                break;
            }
        }
        m_mutex.Unlock();
        return 0;
    }
    // 0x17 when the event is not in a slot
    int remove(nn::os::EventType* event) {
        m_mutex.Lock();
        int result = 0x17;
        for (int i = 0; i < N; i++) {
            if (m_events[i] == event) {
                nn::os::FinalizeEvent(event);
                m_events[i] = nullptr;
                m_count--;
                result = 0;
                break;
            }
        }
        m_mutex.Unlock();
        return result;
    }

    nn::os::Mutex m_mutex;
    nn::os::EventType* m_events[N];
    int m_count;
};

// The object behind fn_7100723FC0 (unit cmovie_nx_7100723030): a thread ("MovieEventHandler", the name its
// Initialize gives the thread) waits on a multi-wait for the events registered with it and runs each event's
// callback. Role name; the name is not the original's (the thread name suggests MovieEventHandler).
class MovieEventCallbacks {
public:
    // one registered event: its callback, and the system event to clear before the callback runs (0x40 bytes from
    // the allocator; the holder's user data points at it)
    struct Entry {
        std::function<void()> m_callback;    // 0x0
        bool m_clearSystemEvent;             // 0x30
        nn::os::SystemEventType* m_systemEvent;  // 0x38
    };

    MovieEventCallbacks();   // fn_7100723B60: the movie player constructs it in 0x2A0 bytes from its allocator
    ~MovieEventCallbacks();  // fn_7100723C10: the movie player's matching cleanup calls it
    void fn_7100723C80();  // Finalize: stops the thread, frees the entries and holders
    int fn_7100723E20(mm::mtl::IAllocator* allocator);  // Initialize (the movie player passes its allocator)
    // The register functions take the callback by value: their callers build each std::function argument in its own
    // stack slot and destroy it after the call (MoviePlayer::fn_710071D2F0 is identical only so).
    // registers callback to run when event is signaled; 0x11 when the entry cannot be allocated
    int fn_7100723FC0(nn::os::EventType* event, std::function<void()> callback);
    static void fn_7100724290(void* arg);  // the thread entry: runs fn_7100724C20 on the object passed
    // the same for a timer event (VideoHandler's Initialize registers its timer event with it)
    int fn_71007242A0(nn::os::TimerEventType* event, std::function<void()> callback);
    // registers callback to run when a decoder's or the extractor's system event is signaled
    int fn_7100724570(nn::os::SystemEventType* event, std::function<void()> callback);
    // registers callback for TUnk_E4CB38's event (fn_7100723B50); the same code as fn_7100724570 on the wrapper
    int fn_7100724850(nn::os::SystemEvent* event, std::function<void()> callback);
    int fn_7100724B40();  // starts the thread and waits until it runs (0x12 on time-out)
    int fn_7100724C00();  // returns 0 (the movie player's fn_710071EF00 calls it first)
    void fn_7100724C20();  // the thread's body

    nn::os::MultiWaitType m_multiWait;           // 0x0
    void* m_threadStack = nullptr;               // 0x30: 0x10000 bytes from m_allocator
    bool m_threadCreated = false;                // 0x38
    std::atomic<bool> m_threadRunning{false};    // 0x39: the thread sets it when it starts
    int m_waitStepMs = 2;                        // 0x3C: fn_7100724B40's sleep step
    int m_waitTimeoutMs = 200;                   // 0x40
    bool m_finalized = false;                    // 0x44: Finalize sets it and does nothing once it is set
    nn::os::ThreadType m_thread{};               // 0x48
    std::atomic<bool> m_exit{false};             // 0x208: the thread's loop ends once it is set
    nn::os::EventType m_exitEvent{};             // 0x210: its callback sets m_exit
    std::vector<Entry*> m_entries;               // 0x238
    std::vector<nn::os::MultiWaitHolderType*> m_holders;  // 0x250
    MovieEventSlots<1> m_eventSlots;             // 0x268
    mm::mtl::IAllocator* m_allocator = nullptr;  // 0x298
};

// The 0x40-byte object the movie player keeps at 0x268 and passes to AudioHandler and VideoHandler (unit
// MsWrapper constructs it: fn_7100724E80; its mutex is its first member, so the player's cleanup destroys it with one
// FinalizeMutex). Placeholder name; fields are not known beyond the mutex.
class TUnk_724E80 {
public:
    TUnk_724E80();  // fn_7100724E80
    nn::os::Mutex m_mutex;
    unsigned char pad_20[0x20];
};

// The 0x2F8-byte object the movie player keeps at 0x270 (table lbl_7100E4CB38; unit cmovie_nx_7100723030):
// fn_710071E790 creates and configures it with the audio track's sample rate, channel count and output size.
// It opens an audio out, resamples and widens the decoded audio to it and keeps four 0x1000-aligned buffers queued.
// Placeholder name; fields are named by role (the names are not the original's).
class TUnk_E4CB38 {
public:
    TUnk_E4CB38();  // fn_7100723050
    virtual ~TUnk_E4CB38();
    virtual void fn_71007231C0();  // Finalize: closes once
    int fn_71007231B0(mm::mtl::IAllocator* allocator);
    int fn_7100723200();  // Close: closes the audio out, frees the buffers
    // Open: the audio track's sample rate and channel count (outputBufferSize is not read)
    int fn_71007232F0(int sampleRate, int channelCount, int outputBufferSize);
    // converts size bytes of input to the audio out's rate and channels into output; *outSize = the bytes written
    int fn_7100723640(short* output, short* input, unsigned long size, unsigned long* outSize);
    int fn_71007239A0();  // Start: starts the audio out (0x12 when it fails)
    // the next buffer the audio out has played, with its data and size (7 when not started, 0x17 when none)
    int fn_71007239E0(nn::audio::AudioOutBuffer** buffer, void** data, unsigned long* size);
    // queues buffer again with size bytes of data (7 when not started, 1 when the audio out refuses it)
    int fn_7100723A80(nn::audio::AudioOutBuffer* buffer, void* data, void* check, unsigned long size);
    int fn_7100723B00();  // Stop
    int fn_7100723B50(nn::os::SystemEvent** event);  // *event = the audio out's event at 0x2B0

    mm::mtl::IAllocator* m_allocator;            // 0x8
    int m_sampleRate = 48000;                    // 0x10: the audio out's
    int m_channelCount = 2;                      // 0x14: the audio out's at least
    unsigned long m_sizeHint = 0x1000;           // 0x18: the constructor sets it; not read here (role inferred)
    int m_outChannelCount = 2;                   // 0x20: the opened audio out's
    int m_inChannelCount = 2;                    // 0x24: Open's argument
    bool m_started = false;                      // 0x28
    bool m_opened = false;                       // 0x29
    void* m_userData = nullptr;                  // 0x30: fn_71007231B0 clears it; not read here (role inferred)
    unsigned long m_sampleSize = 0x10;           // 0x38: bytes per sample of the audio out's format
    unsigned long m_bufferSize = 0x1000;         // 0x40: each queued buffer's size
    void* m_bufferData[4];                       // 0x48
    nn::audio::AudioOutBuffer m_buffers[4];      // 0x68
    nn::audio::AudioOut m_audioOut{};            // 0x108
    nn::audio::SampleFormat m_sampleFormat{};    // 0x270
    nn::audio::ResamplerType m_resampler{};      // 0x278
    void* m_resamplerBuffer = nullptr;           // 0x298
    bool m_resample = false;                     // 0x2A0: Open sets it when the rates differ
    unsigned long m_resampleSize = 0x1000;       // 0x2A8: the resampler's output buffer size
    nn::os::SystemEvent m_event;                 // 0x2B0: OpenAudioOut's
    void* m_eventData = nullptr;                 // 0x2E0: after the event; not read here (role inferred)
    bool m_finalized = false;                    // 0x2E8
    bool m_widen = false;                        // 0x2E9: Open sets it when the input has fewer channels
    void* m_widenBuffer = nullptr;               // 0x2F0
};

// The Switch 2 movie player's audio side (unit 0x7100719F30). The class name comes from the thread name its
// Initialize (fn_710071A320) gives the thread it creates on itself ("AudioHandler"); no symbol names it.
// Function names are placeholders; fields are named by role (the names are not the original's).
class AudioHandler {
public:
    // the thread entry: runs fn_710071AAC0 on the handler passed as its argument
    static void fn_710071A5B0(void* arg);
    AudioHandler();   // fn_7100719F30: the movie player constructs it in 1000 (0x3E8) bytes from its allocator
    ~AudioHandler();  // fn_710071A0A0
    void fn_710071A120();  // Finalize: stops the thread, frees what Initialize allocated
    // posts a command to the handler thread's queue (the command values are the thread's own switch cases)
    int fn_710071A320(mm::mtl::IAllocator* allocator, void* valueA, void* audioDecoder, int index, void* valueB,
                      void* valueC, MovieEventCallbacks* callbacks, int frameLimit);  // Initialize
    void fn_710071AAC0();  // the thread's body
    int fn_710071A5C0();  // posts 0
    int fn_710071A5F0(unsigned int command);
    int fn_710071A620();  // posts 9
    bool fn_710071A650();
    int fn_710071A670(void* value);
    int fn_710071A680();  // starts the thread and waits until it runs (0x12 on time-out)
    int fn_710071A760();  // posts 4
    int fn_710071A790();  // posts 3
    int fn_710071A7C0();  // posts 6 and waits for its acknowledgement
    int fn_710071A8C0();  // posts 7 and waits for its acknowledgement
    int fn_710071A9B0();
    int fn_710071A9C0();  // posts 11 and waits for its acknowledgement
    int fn_710071AAB0(long* posUs);  // *posUs = m_positionUs

    // Every field has a default member initializer: the constructor value-initializes them one by one (the original's
    // stores skip the padding, which an initializer list's m() memset would not).
    void* m_threadStack = nullptr;          // 0x0: 0x10000 bytes from m_allocator
    bool m_threadCreated = false;           // 0x8
    std::atomic<bool> m_threadRunning{false};  // 0x9: the thread sets it when it starts
    int m_waitStepMs = 2;                   // 0xC: the waits' sleep step
    int m_waitTimeoutMs = 500;              // 0x10
    int m_mode = 2;                         // 0x14
    bool m_endOfStream = false;             // 0x18: fn_710071B180 passes it to AudioFrame::GetEndOfStreamState
    // 0x19/0x1A: fn_710071AFA0 sets both when the extractor reports the end of the stream and the decoder is sent
    // its end; the commands 11 and 12 clear them; nothing reads them (role names; not the original's)
    bool m_readEnded = false;               // 0x19
    bool m_endOfStreamSent = false;         // 0x1A
    nn::os::ThreadType m_thread{};          // 0x20
    bool m_threadExited = false;            // 0x1E0: the thread's command 10 sets it as the thread returns
    nn::os::EventType m_ownEvent{};         // 0x1E8
    nn::os::EventType m_callbackEvent{};    // 0x210
    unsigned long* m_queueBuffer = nullptr;  // 0x238
    nn::os::MessageQueueType m_queue;       // 0x240: left to InitializeMessageQueue
    nn::os::Mutex m_waitMutex{true};        // 0x288
    MovieEventSlots<4> m_eventSlots;        // 0x2A8
    void* m_audioDecoder = nullptr;         // 0x2F0: fn_710071B180 calls movie::AudioDecoder::AcquireAudioFrame on it
    void* m_initValueB = nullptr;           // 0x2F8
    void* m_initValueC = nullptr;           // 0x300
    void* m_initValueA = nullptr;           // 0x308
    MovieEventCallbacks* m_callbacks = nullptr;  // 0x310
    int m_initIndex = -1;                   // 0x318
    // 0x320: raised to the track's "input-buf-size"; the size of the input buffer the thread's command 0 allocates
    unsigned long m_inputBufferSize = 0;
    mm::mtl::IAllocator* m_allocator = nullptr;  // 0x328
    void* m_userData = nullptr;             // 0x330
    std::vector<movie::AudioFrame*> m_frames;  // 0x338: fn_710071B180 appends the frames it acquires
    std::vector<movie::AudioFrame*> m_vector350;  // 0x350: element type not seen (8 bytes; freed like 0x338)
    std::vector<movie::AudioFrame*> m_vector368;  // 0x368: element type not seen (8 bytes; freed like 0x338)
    int m_frameLimit = 8;                   // 0x380
    long m_positionUs = 0;                  // 0x388: the player's position (CMovie::pos reads it in microseconds)
    // 0x390: set by the constructor and the commands 11/12; fn_710071B360 clears it as it reports the first queued
    // frame's time (fn_7100724EE0 on m_initValueC)
    bool m_reportStart = true;
    void* m_lastQueuedData = nullptr;       // 0x398: the data fn_710071B360 last queued to the audio out
    bool m_outputDone = false;              // 0x3A0: the last queued data came back at the end of the stream
    std::atomic<bool> m_paused{false};      // 0x3A1: command 6 sets it, command 7 clears it
    std::atomic<bool> m_ackCommand11{false};  // 0x3A2
    std::atomic<bool> m_ackCommand12{false};  // 0x3A3
    std::atomic<bool> m_ackCommand6{false};  // 0x3A4
    std::atomic<bool> m_ackCommand7{false};  // 0x3A5
    bool m_decoding = false;                // 0x3A6: the decoder is started (command 3; command 4 stops it)
    bool m_outputStarted = false;           // 0x3A7: the audio out is started (command 9; commands 4 and 6 stop it)
    bool m_prepared = false;                // 0x3A8: command 0 created the input buffer
    bool m_finalized = false;               // 0x3A9: Finalize sets it and does nothing once it is set
    int m_command0Count = 0;                // 0x3AC: the commands 0 received (the commands 11/12 reset 0x3AC..0x3BB)
    int m_command1Count = 0;                // 0x3B0: the commands 1 received
    int m_decodeRequestCount = 0;           // 0x3B4: the commands 2 received
    int m_frameCount = 0;                   // 0x3B8: the frames acquired
    int m_queuedFrameCount = 0;             // 0x3BC: the frames fn_710071B360 queued to the audio out
    bool m_command1Ready = false;           // 0x3C0: set once m_command1Count reaches m_command1Threshold
    int m_command1Threshold = 1;            // 0x3C4
    int m_frameLimitMax = 3;                // 0x3C8
    nn::movie::Buffer* m_buffer = nullptr;  // 0x3D0: Finalize frees its storage, then it, through m_allocator
    movie::AudioFrame* m_heldFrame = nullptr;  // 0x3D8: a frame fn_710071B180 holds until the next one is acquired
    int m_state = 0;                        // 0x3E0
    std::atomic<int> m_pendingOutputCount{0};  // 0x3E4: the commands 5 received while the audio out was stopped
};

#endif
