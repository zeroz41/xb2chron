#ifndef CLASSES_GF_GFEVTBGM_H
#define CLASSES_GF_GFEVTBGM_H

#include "classes/mm/mtl/PtrSingleton.h"
#include "mm/mtl/FixStr.h"
#include "mm/mtl/FixedQueue.h"

namespace fw { class UpdateInfo; }
namespace gf { class EvtBgmTask; }
namespace gf { class GfEvtBgm; }
namespace gf { class GfSetupParam; }

namespace gf {
// an event's BGM request (0x68 bytes): GfEvtBgm::playBgm, stopBgm and changeBgmVolume take one, the tasks they
// queue keep a copy, and GfEvtBgm holds the one that plays
class EventBgmSetup {
public:
    EventBgmSetup()
        : m_volume(1.0f), m_volumeTime(0.0f), m_fadeTime(0.0f), m_playTime(0.0f), m_delay(0.0f), m_stopTime(0.0f),
          m_overTime(0.0f), m_noBgm(false), m_handOver(false), m_useFadeTime(false), m_useVolumeTime(false),
          m_useVolume(false), m_silentIfEmpty(false) {}

    mm::mtl::FixStr<64> m_name;  // the BGM's name (setPlayBgmTakeOver sets it)
    float m_volume;  // EvtBgmTaskVolume moves the playing volume to it; the name is not the original's
    float m_volumeTime;  // how long EvtBgmTaskVolume takes to; the name is not the original's
    // a time in seconds: event::SeqManager::start_fadeout stores its frame count / 30 here, with m_noBgm set;
    // BgmEvent stops the playing track over it while m_useFadeTime is set, else over 0.5 (the name is not the
    // original's)
    float m_fadeTime;
    // the event BGM's play time: BgmEvent copies it to its m_playTime (1.0.0's event::BgmManager::stop clears it
    // with the times around it; the name is not the original's)
    float m_playTime;
    float m_delay;  // EvtBgmTaskDelay waits it out before the BGM plays; the name is not the original's
    float m_stopTime;  // EvtBgmTaskDelayStop waits it out before the BGM stops; the name is not the original's
    float m_overTime;  // cancelOverTime clears it; stopBgm queues no stop while it is set
    bool m_noBgm;  // EvtBgmTaskDelay::start plays no BGM for it; the name is not the original's
    // flags: start_fadeout sets m_useFadeTime with m_noBgm for its fade, and m_useFadeTime, m_useVolumeTime,
    // m_useVolume for the stop that follows (1.0.0's event::BgmManager::stop sets the same three); the names of these
    // three are not the original's
    // BgmEvent::checkStopByHandOver hands the event track over only while it is set (BgmManager::clear passes its
    // flag bit 0)
    bool m_handOver;
    bool m_useFadeTime;
    // BgmEvent::beginPlay's disable-event-BGM fade takes m_volumeTime as its second time while it is set, else 0.5
    bool m_useVolumeTime;
    bool m_useVolume;  // BgmEvent takes m_volume as its fade scale while it is set (the name is not the original's)
    bool m_silentIfEmpty;  // setPlayParam names "SilentBgm" for a setup without a name; the name is not the original's
};

// table 0x7100B53AD0: the event BGM, run through a queue of tasks
class GfEvtBgm : public ::mm::mtl::PtrSingleton< ::gf::GfEvtBgm> {
public:
    // the state the tasks set (the enumerators' names are not the original's)
    enum PLAY_STATE : int {
        PLAY_STATE_STOP = 0,  // EvtBgmTaskDelayStop::update: stopped
        PLAY_STATE_DELAY = 1,  // EvtBgmTaskDelay::start: waiting out its delay
        PLAY_STATE_NO_BGM = 2,  // EvtBgmTaskDelay::start for a setup's m_noBgm: no name to play
        PLAY_STATE_PLAY = 3,  // EvtBgmTaskDelay::update: playing
        PLAY_STATE_STOP_DELAY = 4,  // EvtBgmTaskDelayStop::start: waiting out its stop time
    };

    // out of line in 1.0.0 and on Switch 2 (GfEvtBgm::build tail-calls it); inline in Switch 1's 3.0.1
    GfEvtBgm(const GfSetupParam& param);
    virtual ~GfEvtBgm();  // slot 0
    void initialize(const GfSetupParam& param) {
        m_initialized = true;
    }
    void finalize() {
        m_initialized = false;
    }
    bool isInitialized() {
        return m_initialized;
    }
    void clear();
    static void build(const GfSetupParam& param);
    static void destroy();
    void playBgm(const EventBgmSetup& setup);
    bool isPlayBgm() const;
    void stopBgm(const EventBgmSetup& setup);
    void cancelOverTime();
    void changeBgmVolume(const EventBgmSetup& setup);
    void setFadeoutVolume();
    // out of line in 1.0.0; inline in 3.0.1
    void setPlayState(PLAY_STATE state) {
        m_state = state;
    }
    void setPlayParam(const EventBgmSetup& setup) {
        m_setup = setup;
        if (m_setup.m_name.m_nLen == 0 && !setup.m_noBgm && setup.m_silentIfEmpty) {
            m_setup.m_name = "SilentBgm";
        }
    }
    bool isEnableEventBgm() const;
    void setPlayBgmVolume(float volume) {
        m_setup.m_volume = volume;
    }
    void setPlayBgmTakeOver(const char* name);
    float getPlayBgmTime() const;
    float getTotalBgmTime() const;
    void updateBgmTask(const fw::UpdateInfo& info);
    // inline on Switch 2 (GfGameEvent::update calls updateBgmTask); out of line on Switch 1
    void update(const fw::UpdateInfo& info) {
        updateBgmTask(info);
    }

    bool m_initialized;  // initialize sets it, finalize clears it
    EventBgmSetup m_setup;  // the BGM that plays (the tasks set it)
    PLAY_STATE m_state;  // setPlayState's
    mm::mtl::FixedQueue<EvtBgmTask*, 128> m_tasks;  // the tasks to run, the first running
    EvtBgmTask* m_currentTask;  // the first task, once updateBgmTask has started it
};
}  // namespace gf

#endif
