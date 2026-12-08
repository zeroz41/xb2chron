#ifndef CLASSES_EVENT_CPUMANAGER_H
#define CLASSES_EVENT_CPUMANAGER_H

namespace event { enum MSG_TYPE : int; }

#include "ml/TimeCount.h"
#include <math.h>
#include "classes/event/IManager.h"
#include "classes/mm/mtl/Singleton.h"
#include "classes/ml/DevGraph.h"

namespace event {
// table 0x7100B3C6A8; base at 0x0 event::IManager, base at 0x8 mm::mtl::Singleton<event::CpuManager>
class CpuManager : public IManager, public mm::mtl::Singleton<CpuManager> {
public:
    virtual ~CpuManager() {}  // slot 0
    // out of line on Switch 2 (Singleton<CpuManager>::getPtr's static calls it from FrameManager::initPage, pause,
    // Manager::bkgHomeMenu)
    CpuManager();
    virtual void OnEventProc(event::MSG_TYPE);  // slot 2
    // 1.0.0's CpuManager::init/end (0x71000AB610/0x71000AB61C), update (0x71000AB628), calcCpuFrame
    // (0x71000AB680) and tailAlways (0x71000AB6A8); 3.0.1 inlines them into OnEventProc
    void init() { m_flags = 0; m_frame = 0.0f; m_cpuFrame = 0.0f; }
    void end() { m_flags = 0; m_frame = 0.0f; m_cpuFrame = 0.0f; }
    // Switch 2 keeps the fraction while ml::DevGraph::fn_7100B86990 holds (FrameManager::initPage's inlined copy;
    // the call comes first)
    float calcCpuFrame() const {
        bool exact = ml::DevGraph::fn_7100B86990();
        float frame = m_timer.getSecLap() * 30.0f;
        return exact ? frame : (int)frame;
    }
    void update() {
        if ((m_flags & 7) == 1) {
            m_cpuFrame = fmaxf(calcCpuFrame() - m_startFrame, 0.0f);
        }
    }
    void tailAlways() {
        if ((m_flags & 7) == 1) {
            m_frame = m_cpuFrame;
        }
    }
    // sets or clears the pause bit flag (Manager::bkgHomeMenu: bit 2) while started: entering a pause keeps
    // calcCpuFrame, leaving the last one moves the start on by the paused time (the name is not the original's)
    void setPause(unsigned int flag, bool on) {
        if (m_flags & 1) {
            bool paused = (m_flags & 6) != 0;
            if (on) {
                m_flags |= flag;
            } else {
                m_flags &= ~flag;
            }
            bool now = (m_flags & 6) != 0;
            if (paused != now) {
                float frame = calcCpuFrame();
                if (now) {
                    m_pauseFrame = frame;
                } else {
                    m_startFrame = fmaxf(m_startFrame + (frame - m_frame), 0.0f);
                }
            }
        }
    }
    // bit 0: started, bit 1: paused, bit 2: paused by the home menu (the name is not the original's)
    unsigned int m_flags;  // 0x10
    float m_frame;  // 0x14 getFrame's
    float m_startFrame;  // 0x18 start keeps calcCpuFrame (the name is not the original's)
    float m_pauseFrame;  // 0x1c pause keeps calcCpuFrame (the name is not the original's)
    float m_cpuFrame;  // 0x20 update's (the name is not the original's)
    unsigned int pad_24;
    ml::TimeCount m_timer;  // 0x28 (the name is not the original's)
};
}  // namespace event

#endif
