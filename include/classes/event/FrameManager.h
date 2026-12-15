#ifndef CLASSES_EVENT_FRAMEMANAGER_H
#define CLASSES_EVENT_FRAMEMANAGER_H

#include <math.h>
#include "mm/mtl/FixStr.h"
#include "mm/mtl/FixedVector.h"
#include "mm/mtl/Bitflag.h"
#include "classes/event/FrameInfo.h"
#include "classes/event/IManager.h"
#include "classes/mm/mtl/Singleton.h"
#include "classes/ml/DevGraph.h"

namespace gf { struct GF_PAUSE_HANDLE; }
namespace event { enum MSG_TYPE : int; }

namespace event {
// table 0x7100B3E1A8; base at 0x0 event::IManager, base at 0x8 mm::mtl::Singleton<event::FrameManager>
class FrameManager : public IManager, public mm::mtl::Singleton<FrameManager> {
public:
    // in-class: D0 and the thunks inline the destructor (the D1 symbol is clang's D2)
    virtual ~FrameManager() {}  // slot 0
    // called by the evt_setup script plugin (application/BF2/ScriptPlayText); a result its callers ignore is declared void
    void addKeyFrame(float frame, bool);
    // what pauses the frame (evt_movie.play passes 11); the enumerators' names are unknown. Unsigned: pause indexes
    // its handle array with a zero-extended type (uxtw)
    enum PAUSE_TYPE : unsigned int {};
    void pause(PAUSE_TYPE type, bool enable);
    virtual void OnEventProc(event::MSG_TYPE);  // slot 2
    // out of line (mm::mtl::Singleton<event::FrameManager>::getPtr's static calls it)
    FrameManager();
    // the evt plugin's wait passes its frame count (1.0.0's evt wait calls it by this name)
    void setSkipAbleFrame(float frame);
    float getFrame() const;
    float getMaxFrame() const;
    // m_skipEndFrame (setSkipAbleFrame sets it; CsSndManager::play keeps it; the name is not the original's)
    float getSkipEndFrame() const { return m_skipEndFrame; }
    // inline (1.0.0 had it out of line at 0x71000AA78C with no callers; FadeManager::update and OnEventProc inline
    // it): computes this frame's FrameInfo from the frame counters and the pause bits at 0x18
    // Switch 2: the step is not reset to m_advance + 1 while bit 2 of m_state is set and ml::DevGraph::fn_7100B86990
    // holds (the call comes first), and m_stepRate is added
    const FrameInfo& frameInfo() {
        bool graph = ml::DevGraph::fn_7100B86990();
        m_frameInfo.m_frame = m_frame;
        float step = m_nextFrame - m_frame;
        if (m_pauseBits != 0) step = 0.0f;
        m_frameInfo.m_frameStep = step;
        m_frameInfo.m_cmdStep = step;
        if ((m_pauseBits & 0x67f4) && step <= 0.0f) m_frameInfo.m_cmdStep = fmaxf(m_advance, 0.0f) + 1.0f;
        m_frameInfo.m_step = step;
        if (!m_state.test(0) && !(m_state.test(2) && graph)) m_frameInfo.m_step = fmaxf(m_advance, 0.0f) + 1.0f;
        if (m_pauseBits & 0x38300a) m_frameInfo.m_step = 0.0f;
        m_frameInfo.m_stepRate = m_frameInfo.m_step / m_sec / 30.0f;
        m_frameInfo.m_advance = m_advance;
        return m_frameInfo;
    }

    // Manager::startPage's page setup (inlined; defined in CharaObj.cpp): the page name, number and start frame;
    // the name is not the original's
    inline void startPage(const char* name, int no, float frame);

    // OnEventProc's messages 7 (tail-called) and 8, 14, 16, 18
    void initPage();
    // Switch 2 passes the frame's seconds (Manager's float at 0x2bc; the frame moves on by 30 times it): 1.0.0's and
    // Switch 1's update() (the same body, OnEventProc's message 14) is fn_710012F340 here
    void update(float sec);
    void render();
    void tail();
    // every pause type cleared
    void pauseClearAll();
    // OnEventProc's message 12 (Switch 1 inlined it there): every pause handle destroyed, then resetState
    void fn_710012F010();
    // OnEventProc's message 4 and fn_710012F010 inline it: the page reset, every pause bit but type 19's dropped, the
    // state bits cleared and bit 2 of m_flags (the name is not the original's)
    void resetState() {
        m_pauseBits &= 0x80000;
        m_state.reset();
        resetPage();
        m_flags &= ~4;
    }

    // the page state's reset: initPage and OnEventProc's messages 4 and 12 inline it (the name is not the
    // original's)
    void resetPage() {
        m_maxFrame = 1000.0f;
        pad_d0 = "";
        m_pageNo = 0;
        m_frame = 0.0f;
        m_nextFrame = 0.0f;
        m_highFrame = 0.0f;
        m_skipAbleFrame = 0.0f;
        m_reserved11b4 = -1;
        m_keyFrames.clear();
        m_advance = 0.0f;
        // Switch 2
        m_sec = 0.0f;
        m_secStep = 0.0f;
    }

private:
    // Switch 2 offsets below; the names are not the original's. Switch 2 puts the pause handles first (the
    // constructor's -1 stores at 0x10..0xbf) and packs the three words after them
    // what pause requests per pause type (-1: none)
    gf::GF_PAUSE_HANDLE* m_pauseHandles[22];  // 0x10

public:
    // pause's bits, one per PAUSE_TYPE; event::BgmManager's stop reads it: non-zero stops the BGM without a fade
    int m_pauseBits;  // 0xc0

private:
    // Bit 8: initPage ran this frame, 9: between messages 4 and 8, 10/11: pause type 1 set/cleared (message 19
    // keeps or restores the frame)
    mm::mtl::Bitflag<32> m_state;  // 0xc4
    // a 4-aligned flag word: tail's test of bit 1 reuses its first read (the constructor's 2)
    int m_flags;  // 0xc8

public:
    // the page name startPage stores (SeqManager::render draws it)
    mm::mtl::FixStr<128> pad_d0;  // 0xcc

private:
    int m_pageNo;  // 0x150: startPage's number
    float m_frame;  // 0x154: what getFrame returns
    // setSkipAbleFrame's m_skipBaseFrame + frame; CsSndManager::play keeps it
    float m_skipEndFrame;  // 0x158
    // initPage's copy of m_skipEndFrame
    float m_skipBaseFrame;  // 0x15c
    // the frame update moves on to; message 19 and frameInfo read it
    float m_nextFrame;  // 0x160
    float m_keptFrame;  // 0x164: OnEventProc's message 19 keeps m_nextFrame here while bit 10 of m_state is set
    float m_highFrame;  // 0x168: the highest frame reached (render marks it)
    float m_maxFrame;  // 0x16c: what getMaxFrame returns
    // zeroed by the constructor; no reader seen
    int m_reserved170;  // 0x170
    float m_lastFrame;  // 0x174: startPage's frame - 1 when bit 4 of m_state is set (then it sets bit 5)
    // zeroed by the constructor; no reader seen
    int m_reserved178;  // 0x178
    float m_skipAbleFrame;  // 0x17c: setSkipAbleFrame stores its argument
    int pad_184;  // 0x180
    // update's frame advance (0 when the frame did not move); frameInfo hands it on
    float m_advance;  // 0x184
    // what addKeyFrame keeps sorted by frame (asserts `size() < capacity()`); the names are not the original's
    struct KeyFrame {
        float frame;
        bool flag;
    };
    mm::mtl::FixedVector<KeyFrame, 512> m_keyFrames;  // 0x188 (count at 0x1188)
    FrameInfo m_frameInfo;  // 0x1190: what frameInfo fills and returns (the name is not the original's)
    // Switch 2: update's argument (the frame's seconds); frameInfo divides the step by it (the name is not the
    // original's)
    float m_sec;  // 0x11a8
    // Switch 2: update's frame advance / 30 (the name is not the original's)
    float m_secStep;  // 0x11ac
    int m_tailCount;  // 0x11b0: tail counts frames here while bit 2 of m_flags is set
    int m_reserved11b4;  // 0x11b4: the constructor and resetPage set it to -1 (no reader seen; the name is not the original's)
    // Switch 2: the constructor zeroes it with the -1 above (one 8-byte store); no reader seen (the name is not the
    // original's)
    int m_reserved11b8;  // 0x11b8
};
}  // namespace event

#endif
