#ifndef CLASSES_EVENT_CAMBASE_H
#define CLASSES_EVENT_CAMBASE_H

#include "mm/Vec3.h"

namespace event { class FrameInfo; }
namespace mm { class Col4; }

namespace event {
// table none (its derived classes')
class CamBase {
public:
    // inline: the constructors of CamFree (CamManager's), CamField, CamHands and CamMotion (CamObj's) store these
    // values for every camera before its own table, so they are the base's
    // CamFree's constructor passes its bool (Switch 2: CamFree(bool), the store comes first); the others none
    CamBase(bool focal = false) : m_focal(focal) {
        m_pos.x = 0.0f;
        m_pos.y = 1.0f;
        m_pos.z = 2.0f;
        m_tar.x = 0.0f;
        m_tar.y = 1.0f;
        m_tar.z = 1.0f;
        m_focalLength = 40.0f;
        m_roll = 0.0f;
        m_near = 0.5f;
        m_far = 40000.0f;
    }
    virtual ~CamBase() {}  // slot 0
    // 2.0.0 has a real, empty CamBase::update in CamBase's table (slot 2); Switch 2 folds it with the
    // empty destructor CamField's table starts with
    virtual void update(event::FrameInfo const&);  // slot 2
    virtual void render(mm::Col4 const&) {}  // slot 3
    virtual void tail() {}  // slot 4
    // 0x8: CamFree's constructor stores its bool (CamManager's passes false): while it is set CamManager::update
    // reads m_focalLength as a focal length and converts it to a fov (2 atan(25.39 / 2f)); the name is not the original's
    unsigned char m_focal;
    unsigned char pad_9[0x7];
    // 0x10 and 0x20: two vectors, (0, 1, 2) and (0, 1, 1) from CamFree's constructor. mm::Vec3, so the class is
    // 16-aligned: the original's CamManager singleton is 0x100 bytes (its last member CamFree rounds up to 0x70), and
    // CamHands::setTar passes this+0x10 to DataManager::axis2tar as a const mm::Vec3&
    mm::Vec3 m_pos;  // 0x10: the eye; CamHands' m_anmPos animates it. The name is not the original's
    mm::Vec3 m_tar;  // 0x20: the target; CamHands' m_anmTar animates it. The name is not the original's
    // 0x30: 40 from CamFree's constructor; CamHands' m_anmFov animates it, CamManager reads it as a focal length
    // while m_focal is set (the name is not the original's)
    float m_focalLength;
    // 0x34: 0 from CamFree's constructor; CamHands' m_anmRotZ animates it, the camera's roll (the name is not the
    // original's)
    float m_roll;
    // the near and far clip distances ScriptCamNearfar sets from EVT_nearfar; the name is not the original's
    float m_near;  // 0x38
    float m_far;   // 0x3c
};
}  // namespace event

#endif
