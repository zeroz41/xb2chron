#ifndef GF_GFMENUSEQUENCE_H
#define GF_GFMENUSEQUENCE_H

#include "mm/mtl/Delegate.h"
#include "mm/mtl/FixStr.h"
#include "mm/mtl/FixedVector.h"
#include "classes/ui/UIObjectAcc.h"
#include "fw/UpdateInfo.h"

// Switch 2's menu sequences run on time, Switch 1's on frames: their update hands each job the frame's time step
// (fw::UpdateInfo's m_deltaTime: GfMenuObjEvTheater::update loads [x1 + 4] into s0 before it calls the job), and a
// wait counts seconds down from it. Every job is a member function of that signature, so the source writes Switch 2's
// parameter list of a job through GF_MENU_SEQ_DELTA (empty on Switch 1; the #else goes with Switch 1).
#ifdef XC2_SW2
#define GF_MENU_SEQ_DELTA float deltaTime
#else
#define GF_MENU_SEQ_DELTA
#endif

namespace gf {

// 1.0.0's gf::GfMenuSequence<T, N> (its wait, wait_anim and addAnimJob are out of line there, and
// Delegate<bool ()>::memberFuncInvoker of it): a menu object's queue of up to N jobs, members of the object (or of
// the sequence) its update calls until each returns true. The layout is from those functions and from the
// constructors and destructors of the classes that hold one (GfMenuObjMercenaryRoot: N 4 at 0x28;
// GfMenuObjBladeSwitch: N 8 at 0x28).
template <typename T, int N>
class GfMenuSequence {
public:
    // an animation addAnimJob queues for wait_anim: the object and the animation's name
    struct AnimJob {
        // addAnimJob builds one from its arguments: the handle is stored before the name is copied
        AnimJob(unsigned int handle, const char* name) : m_handle(handle), m_name(name) {}
        unsigned int m_handle;
        mm::mtl::FixStr<32> m_name;
    };

#ifdef XC2_SW2
    // Switch 2's constructors also zero the wait count (GfMenuObjPouch2's: str wzr at m_waiting + 4)
    GfMenuSequence(T* owner) : m_owner(owner), m_waiting(false), m_animStarted(false), m_waitCount(0) {}
#else
    GfMenuSequence(T* owner) : m_owner(owner), m_waiting(false), m_animStarted(false) {}
#endif

    // a job: a member function the sequence's update calls (with the frame's time step on Switch 2)
    typedef mm::mtl::Delegate<bool(GF_MENU_SEQ_DELTA)> Job;

    // the names of addJob, update and clear are not the original's (they are inline in both versions)
    void addJob(bool (T::*job)(GF_MENU_SEQ_DELTA)) {
        Job delegate;
        delegate.set(m_owner, job);
        m_jobs.push_back(delegate);
    }
    // a job that is a member of another class, run on the sequence's object: GfMenuObjPopup's gift sequence is a
    // GfMenuSequence<GfMenuObjShop, 8> (1.0.0's and 3.0.1's symbols of its addAnimJob and wait_anim), yet its jobs
    // are GfMenuObjPopup's members, called on the sequence's object (seqGiftOut builds the delegate from the
    // owner at 0x278 with memberFuncInvoker<GfMenuObjPopup>)
    template <typename U>
    void addJob(bool (U::*job)(GF_MENU_SEQ_DELTA)) {
        Job delegate;
        delegate.set((U*)m_owner, job);
        m_jobs.push_back(delegate);
    }
#ifdef XC2_SW2
    // runs the first job with the frame's time step, and drops it once it returns true (the object's update hands on
    // GfMenuManager::postUpdate's fw::UpdateInfo)
    void update(const fw::UpdateInfo& info) {
        if (!m_jobs.empty()) {
            if (m_jobs.begin()[0](info.m_deltaTime)) {
                m_jobs.erase(m_jobs.begin());
            }
        }
    }
#else
    // runs the first job, and drops it once it returns true
    void update() {
        if (!m_jobs.empty()) {
            if (m_jobs.begin()[0]()) {
                m_jobs.erase(m_jobs.begin());
            }
        }
    }
#endif
    void clear() {
        m_jobs.clear();
        m_waits.clear();
        m_anims.clear();
        m_animStarted = false;
        m_waiting = false;
        m_waitCount = 0;
    }
    // queues a wait of that many frames: the count for wait() and a job of the sequence's own that runs it
    // (GfMenuObjBladeName::seqStart and seqApperWait inline it; the name is not the original's)
#ifdef XC2_SW2
    // Switch 2 keeps it in seconds, the frames at 30 a second (GfMenuObjEvTheater::PreviewListener's addWait(60)
    // stores 2.0f; GfMenuObjLvupMain::seqClose divides its float frame count by 30.0f)
    void addWait(float frames) {
        Job delegate;
        delegate.set(this, &GfMenuSequence::wait);
        m_waits.push_back(frames / 30.0f);
        m_jobs.push_back(delegate);
    }
#else
    void addWait(int frames) {
        Job delegate;
        delegate.set(this, &GfMenuSequence::wait);
        m_waits.push_back(frames);
        m_jobs.push_back(delegate);
    }
#endif
    // the job addWait queues: counts the first wait down, then drops it
    bool wait(GF_MENU_SEQ_DELTA);
    // queues an animation of a UI object: the object and the animation's name for wait_anim, and a job of the
    // sequence's own that runs it
    void addAnimJob(unsigned int handle, const char* name);
    // the job addAnimJob queues: starts the first animation, then drops it once it has stopped playing
    bool wait_anim(GF_MENU_SEQ_DELTA);

    mm::mtl::FixedVector<Job, N> m_jobs;
#ifdef XC2_SW2
    mm::mtl::FixedVector<float, N> m_waits;  // the seconds wait() counts down, first to last
#else
    mm::mtl::FixedVector<int, N> m_waits;  // the frame counts wait() counts down, first to last
#endif
    mm::mtl::FixedVector<AnimJob, N> m_anims;
    T* m_owner;           // the jobs' object
    bool m_waiting;       // wait(): counting the first wait down
#ifdef XC2_SW2
    // Switch 2 keeps the flags together (wait_anim reads m_animStarted at m_waiting + 1), so the sequence, and every
    // menu object's members after one, are 8 bytes smaller
    bool m_animStarted;   // wait_anim(): the first animation has started
    float m_waitCount;    // wait(): the seconds left of it (fsub/fcmp in GfMenuObjEvTheater's, fn_710047F630)
#else
    int m_waitCount;
    bool m_animStarted;
#endif
};

// wait(), addAnimJob and wait_anim are out of line in both versions (gf_menu_obj_quest_log emits them for
// GfMenuSequence<GfMenuObjQuestLog, 8> and wait for <GfMenuObjQuestLog, 12>). wait clears the count after its
// erase of the first one, then the flag
#ifdef XC2_SW2
template <typename T, int N>
bool GfMenuSequence<T, N>::wait(float deltaTime) {
    if (m_waits.empty()) {
        return true;
    }
    if (!m_waiting) {
        m_waitCount = *m_waits.begin();
        m_waiting = true;
        return false;
    }
    m_waitCount -= deltaTime;
    if (m_waitCount > 0.0f) {
        return false;
    }
    m_waits.erase(m_waits.begin());
    m_waitCount = 0.0f;
    m_waiting = false;
    return true;
}
#else
template <typename T, int N>
bool GfMenuSequence<T, N>::wait() {
    if (m_waits.empty()) {
        return true;
    }
    if (!m_waiting) {
        m_waitCount = *m_waits.begin();
        m_waiting = true;
        return false;
    }
    if (--m_waitCount != 0) {
        return false;
    }
    m_waits.erase(m_waits.begin());
    m_waitCount = 0;
    m_waiting = false;
    return true;
}
#endif

template <typename T, int N>
bool GfMenuSequence<T, N>::wait_anim(GF_MENU_SEQ_DELTA) {
    if (m_anims.empty()) {
        return true;
    }
    ui::UIObjectAcc acc(m_anims.begin()->m_handle);
    if (!m_animStarted) {
        acc.startAnimation(m_anims.begin()->m_name.m_str, false);
        m_animStarted = true;
        return false;
    }
    if (acc.isPlayingAnimation()) {
        return false;
    }
    m_anims.erase(m_anims.begin());
    m_animStarted = false;
    return true;
}

template <typename T, int N>
void GfMenuSequence<T, N>::addAnimJob(unsigned int handle, const char* name) {
    m_anims.push_back(AnimJob(handle, name));
    Job delegate;
    delegate.set(this, &GfMenuSequence::wait_anim);
    m_jobs.push_back(delegate);
}

}  // namespace gf

#endif
