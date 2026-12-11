#ifndef CLASSES_MOVIE_AUDIOHANDLER_H
#define CLASSES_MOVIE_AUDIOHANDLER_H

#include <atomic>
#include <functional>
#include <vector>
#include "nn/os.h"
#include "classes/mm/mtl/IAllocator.h"
#include "nn/movie.h"

namespace movie { class AudioFrame; }

// The object behind fn_7100723FC0 (unit cmovie_nx_7100723030): it keeps (event, callback) pairs in a vector at
// 0x240 and allocates them from the allocator at 0x298. Role name; the name is not the original's.
class MovieEventCallbacks {
public:
    // registers callback to run when event is signaled; 0x11 when the entry cannot be allocated
    int fn_7100723FC0(nn::os::EventType* event, const std::function<void()>& callback);
    // the same for a timer event (VideoHandler's Initialize registers its timer event with it)
    int fn_71007242A0(nn::os::TimerEventType* event, const std::function<void()>& callback);
};

// Up to N events behind one mutex (AudioHandler 4 at 0x2A8, the movie player 2 at 0x3B8); inlined at every use.
// Role name; the name is not the original's.
template <int N>
struct MovieEventSlots {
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

// The Switch 2 movie player's audio side (unit 0x7100719F30). The class name comes from the thread name its
// Initialize (fn_710071A320) gives the thread it creates on itself ("AudioHandler"); no symbol names it.
// Function names are placeholders; fields are named by role (the names are not the original's).
class AudioHandler {
public:
    // the thread entry: runs fn_710071AAC0 on the handler passed as its argument
    static void fn_710071A5B0(void* arg);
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
    int fn_710071AAB0(void** out);

    void* m_threadStack;                    // 0x0: 0x10000 bytes from m_allocator
    bool m_threadCreated;                   // 0x8
    std::atomic<bool> m_threadRunning;      // 0x9: the thread sets it when it starts
    int m_waitStepMs;                       // 0xC: the waits' sleep step
    int m_waitTimeoutMs;                    // 0x10
    int m_mode;                        // 0x14
    bool m_endOfStream;                     // 0x18: fn_710071B180 passes it to AudioFrame::GetEndOfStreamState
    unsigned char m_reserved19[0x7];        // 0x19
    nn::os::ThreadType m_thread;            // 0x20
    unsigned char m_reserved1E0[0x8];       // 0x1E0
    nn::os::EventType m_ownEvent;           // 0x1E8
    nn::os::EventType m_callbackEvent;           // 0x210
    unsigned long* m_queueBuffer;           // 0x238
    nn::os::MessageQueueType m_queue;       // 0x240
    nn::os::Mutex m_waitMutex;              // 0x288
    MovieEventSlots<4> m_eventSlots;        // 0x2A8
    void* m_audioDecoder;                       // 0x2F0: fn_710071B180 calls movie::AudioDecoder::AcquireAudioFrame on it
    void* m_initValueB;                       // 0x2F8
    void* m_initValueC;                       // 0x300
    void* m_initValueA;                       // 0x308
    MovieEventCallbacks* m_callbacks;       // 0x310
    int m_initIndex;                         // 0x318
    unsigned char m_reserved31C[0xC];       // 0x31C
    mm::mtl::IAllocator* m_allocator;       // 0x328
    void* m_userData;                       // 0x330
    std::vector<movie::AudioFrame*> m_frames;  // 0x338: fn_710071B180 appends the frames it acquires
    std::vector<movie::AudioFrame*> m_vector350;  // 0x350: element type not seen (8 bytes; freed like 0x338)
    std::vector<movie::AudioFrame*> m_vector368;  // 0x368: element type not seen (8 bytes; freed like 0x338)
    int m_frameLimit;                         // 0x380
    unsigned char m_reserved384[0x4];       // 0x384
    void* m_outputValue;                       // 0x388
    unsigned char m_reserved390[0x12];      // 0x390
    std::atomic<bool> m_ackCommand11;       // 0x3A2
    unsigned char m_reserved3A3;            // 0x3A3
    std::atomic<bool> m_ackCommand6;        // 0x3A4
    std::atomic<bool> m_ackCommand7;        // 0x3A5
    unsigned char m_reserved3A6[0x3];       // 0x3A6
    bool m_finalized;                       // 0x3A9: Finalize sets it and does nothing once it is set
    unsigned char m_reserved3AA[0xE];       // 0x3AA
    int m_frameCount;                         // 0x3B8
    unsigned char m_reserved3BC[0xC];       // 0x3BC
    int m_frameLimitMax;                         // 0x3C8
    unsigned char m_reserved3CC[0x4];       // 0x3CC
    nn::movie::Buffer* m_buffer;            // 0x3D0: Finalize frees its storage, then it, through m_allocator
    unsigned char m_reserved3D8[0x8];       // 0x3D8
    int m_state;                         // 0x3E0
    unsigned char m_reserved3E4[0x4];       // 0x3E4
};

#endif
