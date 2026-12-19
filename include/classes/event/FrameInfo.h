#ifndef CLASSES_EVENT_FRAMEINFO_H
#define CLASSES_EVENT_FRAMEINFO_H

namespace event {
// what the event objects' update(FrameInfo const&) slots get each frame. No table. The float at 0xc:
// CamMotion::update, CamHands::update and CharaObj::update read it and pass it on as the step of their players'
// update(float) (the name is not the original's). CharaObj::update copies all 0x18 bytes into CharaObj (Switch 2:
// three 8-byte copies to 0x2f70).
class FrameInfo {
public:
    // FrameManager::frameInfo (inline; 1.0.0 had it out of line) fills all six fields each frame
    float m_frame;  // 0x0: FrameManager's current frame (the name is not the original's)
    // 0x4: the frame's step (0 while FrameManager's pause bits are set); FadeManager::update passes it on,
    // CharaPlayHead::update counts its time down by it (through CharaObj's copy); the name is not the original's
    float m_frameStep;
    // CharaPlayTalkAuto/CharaPlayActionAuto::update count their time down by it (through CharaObj's copy); the
    // name is not the original's
    float m_cmdStep;  // 0x8
    float m_step;  // 0xc
    // Switch 2: m_step / FrameManager's update argument (the seconds of the frame) / 30, i.e. the step against
    // real time (FrameManager::tail stores it); the name is not the original's
    float m_stepRate;  // 0x10
    float m_advance;  // 0x14: FrameManager's m_advance (the name is not the original's)
};
}  // namespace event

#endif
