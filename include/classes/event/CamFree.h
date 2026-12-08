#ifndef CLASSES_EVENT_CAMFREE_H
#define CLASSES_EVENT_CAMFREE_H

#include "classes/event/CamBase.h"
#include "classes/ml/IWorkEvent.h"
#include "mm/Pnt.h"

namespace event { class FrameInfo; }
namespace ml { class EventView; }
namespace mm { class Mat44; }

namespace event {
// table 0x7100B3C818
class CamFree : public ::event::CamBase, public ::ml::IWorkEvent {
public:
    // out of line on Switch 2 (_ZN5event7CamFreeC1Eb, 0x71000CE0D0; 1.0.0's 0x71000B5DE8 took no argument and was
    // inlined): CamManager's constructor calls it with false; the bool lands in CamBase's m_focal
    CamFree(bool focal);
    virtual ~CamFree();  // slot 0
    virtual void update(event::FrameInfo const&);  // slot 2
    // the mouse and key slots return whether they took the event (w0 is set on every path)
    virtual bool OnMouseButtonDown(ml::EventView*);  // slot 5
    virtual bool OnMouseMove(ml::EventView*);  // slot 6
    virtual bool OnMouseButtonUp(ml::EventView*);  // slot 7
    virtual bool OnKeyUp(ml::EventView*);  // slot 8 (returns whether it took the key)
    virtual bool OnKeyDown(ml::EventView*);  // slot 9
    void ctrlTumble(mm::Pnt<int> const&);
    void ctrlDolly(mm::Pnt<int> const&);
    void getScreenMove2TargetMove(mm::Vec3&, mm::Pnt<int> const&) const;
    void getViewMatrix(mm::Mat44&) const;
    // inline: moves the eye (pad_10) and the target (pad_20) by the screen move pnt, faster with m_speed (OnMouseMove's
    // mode 2 and OnKeyDown's 0x82/0x84/0x86/0x88 keys inline the same code); the name is not the original's
    void moveScreen(const mm::Pnt<int>& pnt) {
        float speed = m_speed * 0.2f;
        if (speed > 1.0f) {
            speed *= 20.0f;
        }
        mm::Vec3 move;
        getScreenMove2TargetMove(move, pnt);
        mm::Vec3 d = move * speed;
        pad_10 = pad_10 + d;
        pad_20 = pad_20 + d;
    }
    // bit 0 is set while the camera is attached to the scene's view: the destructor then detaches it (ml::WinView's
    // detachWorkEvent); the name is not the original's
    unsigned char m_flags;  // 0x48
    // written by the constructor only so far; the names are not the original's
    unsigned char m_reserved0;  // 0x49
    unsigned short m_reserved1;  // 0x4a
    // 0x4c: input state, bits 0-2 the mouse buttons held (OnMouseButtonDown sets them, OnMouseButtonUp clears
    // them), bit 3 the key OnKeyDown/OnMouseButtonDown see held (EventView bit 0); the name is not the original's
    unsigned int m_input;
    // 0x50: the drag mode the mouse buttons pick while bit 3 of m_input (a key) is held: 1 ctrlDolly, 2 a target
    // move, 3 ctrlTumble (OnMouseMove); 0 from the constructor
    int m_dragMode;  // the name is not the original's
    float m_speed;  // 0x54: 5 from the constructor; scales moveScreen (the name is not the original's)
};
}  // namespace event

#endif
