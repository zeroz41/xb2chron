#ifndef CLASSES_FW_FRAMEWORK_H
#define CLASSES_FW_FRAMEWORK_H

#include "classes/mm/mtl/PtrSingleton.h"
#include "mtl/AllocHandle.h"
#include "fw/UpdateInfo.h"
#include "mm/mtl/FixedArray.h"
#include "mm/mtl/FixedVector.h"
#include "classes/fw/MemHandlebaseAllocator.h"
#include "classes/mm/threading/EventWait.h"
#include "fw/FrameworkConfig.h"

namespace fw { class IPauseTrigger; }
namespace fw { class UpdateInfo; }
namespace fw { class Framework; }
namespace fw { class Applet; }
namespace ml { class Scn; }
namespace ml { class Thread; }
namespace fw { class UpdateState; }
namespace mm { namespace mtl { class IAllocator; } }

namespace fw { class FrameworkConfig; }
namespace ml { class WinView; }

namespace fw {
// what the framework runs in (Framework::initialize's second; it copies the fields one by one into its own at 0x50).
// Only the fields Framework's code reads have names; none is the original's.
class FrameworkEnv {
public:
    // fw::Applet's constructor zeroes its copy field by field
    FrameworkEnv() : pad_0(0), m_scn(nullptr), m_view(nullptr), m_memHandle(), pad_20(0) {}

    unsigned long pad_0;
    ml::Scn* m_scn;  // 0x08 Framework's m_scn
    // 0x10 the launcher's view (apps::FrameworkLauncher::mlthFnBuild passes its m_view; the name is not the original's)
    ml::WinView* m_view;
#ifdef XC2_SW2
    // SW2 swaps the last two: mlthFnBuild stores the launcher's 0x1b8 address at 0x18 and FrameworkMemory's kind 5
    // at 0x20; Framework::initialize copies them to its 0x68 and 0x70
    unsigned long pad_20;  // 0x18
    mtl::ALLOC_HANDLE m_memHandle;  // 0x20 Framework's m_memHandle: its allocator's memory
#else
    mtl::ALLOC_HANDLE m_memHandle;  // 0x18 Framework's m_memHandle: its allocator's memory
    unsigned long pad_20;
#endif
};
}  // namespace fw
namespace fw {
// table 0x7100B41668
class Framework : public ::mm::mtl::PtrSingleton< ::fw::Framework> {
public:
    // 2.0.0's symbols name it. What it does: stores its bool at 0x459
    void setupThreadPostUpdate(bool flag);
    static void addPauseCallback(IPauseTrigger* trigger);
    static void removePauseCallback(IPauseTrigger* trigger);
    // 2.0.0's symbols name it. What it does: signals the event wait at 0x3F8 of the framework
    // (EventWait::setSignal(true)); GfManager::postUpdate passes the update info, unused
    void startThreadPostUpdate(const fw::UpdateInfo& info);
    // 2.0.0's symbols name it. What it does: waits while the event wait at 0x3F8 is signalled (loops on
    // EventWait::isSignal); GfManager::postUpdate calls it after the menus' postUpdate
    void waitThreadPostUpdate();
    // one of the 32 update layers (the name is not the original's): beginFrame takes the requested speed and pause
    // into the current ones and scales the frame's delta by the speed
    class Layer {
    public:
        Layer() : m_speedRequest(1.0f), m_deltaTime(1.0f), m_speed(1.0f), m_pauseRequest(false), m_pause(false) {}
        float m_speedRequest;  // setLayerUpdateSpeed stores it
        float m_deltaTime;     // beginFrame: m_speedRequest times the update speed
        float m_speed;         // getLayerUpdateSpeed reads it
        bool m_pauseRequest;   // setLayerPause stores it
        bool m_pause;          // isLayerPause reads it
    };
    Framework();
    virtual ~Framework();  // slot 0
    void prepareEnter();
    void prepareExit();
    void activate();
    void deactivate();
    static void destroyManager();
    static mm::mtl::IAllocator* getAllocator();
    void enterFinalizeApplet();
    // the applet the framework runs (its object at 0x8), none before one is created
    Applet* getApplet() const;
    void tail(const UpdateState& state);
    void render();
    // the launcher's frame: beginFrame, preUpdate, update and postUpdate (unless paused), endFrame
    void beginFrame(const UpdateState& state);
    void preUpdate();
    void update();
    void postUpdate();
    void endFrame(const UpdateState& state);
    // the applet asked to close (the launcher then ends its process)
    bool isAppletClosed();
    void initialize(const FrameworkConfig& config, const FrameworkEnv& env);
    // true once every manager is up (the build thread waits for it) / down (the terminating thread)
    bool initializeManager();
    static void createMemorySection();  // the sound and movie memory sections (kinds 6..9)
    void createManager();
    bool finalizeManager();
    void destroyApplet();
    static mtl::ALLOC_HANDLE getMemHandle();  // the memory resources are made in (ResourceManager::getMemSYS)
    static void setUpdateSpeed(float speed);
    static void setLayerUpdateSpeed(unsigned int layer, float speed);
    static float getLayerUpdateSpeed(unsigned int layer);
    static void setLayerPause(unsigned int layer, bool pause);
    static unsigned int getFrameCount();
    static bool isLayerPause(unsigned int layer);
    Applet* m_applet;  // getApplet returns it; destroyApplet finalizes and deletes it (the name is not the original's)
    // initialize's copy (the frame rate: beginFrame's frame time is 1 / it; the name is not the original's)
    FrameworkConfig m_config;
    unsigned long pad_50;  // the FrameworkEnv's fields, copied one by one by initialize
    ml::Scn* m_scn;  // what LayerSetManager gives layer::LayerManager; the name is not the original's
    ml::WinView* m_view;  // 0x60 the FrameworkEnv's view (FrameworkLauncher::create<T> hands it to the applet; the name is not the original's)
#ifdef XC2_SW2
    // SW2 swaps these two as in FrameworkEnv (initialize stores the env's 0x18 at 0x68; getMemHandle reads 0x70)
    unsigned long pad_70;  // 0x68
    mtl::ALLOC_HANDLE m_memHandle;  // 0x70 getMemHandle hands it out (FrameworkMemory's kind 5 while it is empty)
    unsigned int pad_74;  // initialize's frame times stay at 0x78; neither the constructor nor initialize writes 0x74
#else
    mtl::ALLOC_HANDLE m_memHandle;  // getMemHandle hands it out (FrameworkMemory's kind 5 while it is empty)
    unsigned long pad_70;
#endif
    fw::UpdateInfo m_updateInfo;    // beginFrame fills it; the name is not the original's
    int m_state;                    // prepareEnter sets 3, initialize 1; updates run in 2..4 (name inferred)
    bool pad_88;
    bool pad_89;
    bool m_updated;  // update sets it at its end (the name is not the original's)
    float m_updateSpeed;            // setUpdateSpeed stores it (the name is not the original's)
    unsigned char pad_90[0x8];
    // the layer functions index it (the name is not the original's); a FixedArray: initialize resets it with assign,
    // whose pointer loop the original unrolls fully
    mm::mtl::FixedArray<Layer, 32> m_layers;
    // addPauseCallback adds to it, activate/deactivate call each one's (the name is not the original's)
    mm::mtl::FixedVector<IPauseTrigger*, 32> m_pauseTriggers;
    fw::MemHandlebaseAllocator m_allocator;  // getAllocator returns it (the name is not the original's)
    // initialize creates it ("PosuUpdateThread") on this field; the destructor waits until it terminates and
    // releases it (the name is not the original's)
    // the "PosuUpdateThread" thread's state: the thread's entry gets its address (the name is not the original's)
    struct PostUpdateThread {
        PostUpdateThread() : m_thread(nullptr), m_threadEvent(false, true), m_threadExit(false), m_threadFlag(true) {}
        // 2.0.0's symbols name it (fw::Framework::PostUpdateThread::fnThread; 1.0.0 has no update thread).
        // initialize starts it as the "PosuUpdateThread" thread's entry with &m_postUpdateThread. What it does:
        // until m_threadExit, runs ColiManager::postUpdate while m_threadFlag is set, then waits on m_threadEvent; 0.
        static unsigned int fnThread(void* arg);
        ml::Thread* m_thread;
        mm::threading::EventWait m_threadEvent;  // startThreadPostUpdate signals it, waitThreadPostUpdate waits on it (name inferred)
        bool m_threadExit;   // the destructor sets it before waking the thread (the name is not the original's)
        // setupThreadPostUpdate stores it, initialize the config's flag; set, the thread runs ColiManager::postUpdate instead
        // of Framework::postUpdate (name inferred)
        bool m_threadFlag;
    };
#ifdef XC2_SW2
    // SW2 has a second thread before the post-update one, laid out like it plus an update info at 0x6C: the
    // constructor (0x710017A360) clears 0x3F0 and constructs an EventWait at 0x3F8; initialize creates the
    // "UpdateThread" thread (entry fn_710017C8C0) on 0x3F0 and sets 0x459; the entry waits on 0x8 until 0x68 is
    // set, and while 0x69 is set hands 0x6C to the wind manager's slot 8 and runs NaviManager::update.
    // The post-update thread moves to 0x468 and the object is 0x4E0 bytes (mlthFnBuild's new). The names are not
    // the original's ("UpdateThread" is the thread's name string)
    struct UpdateThread {
        // the constructor sets only these two (0x710017A360 leaves 0x458..0x468 alone)
        UpdateThread() : m_thread(nullptr), m_threadEvent(false, true) {}
        ml::Thread* m_thread;
        mm::threading::EventWait m_threadEvent;  // 0x08
        bool m_threadExit;  // 0x68
        bool m_threadFlag;  // 0x69
        fw::UpdateInfo m_updateInfo;  // 0x6C
    };
    UpdateThread m_updateThread;  // 0x3F0
    PostUpdateThread m_postUpdateThread;  // 0x468
    unsigned char pad_460[0x8];  // 0x4D8
#else
    PostUpdateThread m_postUpdateThread;
    unsigned char pad_460[0x8];  // the object is 0x468 bytes (FrameworkLauncher::mlthFnBuild's new)
#endif
};
}  // namespace fw

#endif
