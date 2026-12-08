#ifndef CLASSES_EVENT_CAMINTERFACE_H
#define CLASSES_EVENT_CAMINTERFACE_H

#include "classes/fw/Camera.h"
#include "mm/Vec3.h"
#include "mm/mtl/IntrusivePtr.h"

namespace fw { enum CAMERA_TYPE : int; }

namespace event {
// table 0x7100B3C778
class CamInterface : public ::fw::Camera {
public:
    // out of line (1.0.0 0x71000AD290; Switch 2 0x71000CC570, which CamManager::init calls per interface)
    CamInterface(fw::CAMERA_TYPE type);
    virtual ~CamInterface() {}  // slot 0 (inline: in the unit's tail at 0x710014C3AC; releases m_self)
    fw::CAMERA_TYPE m_type;  // 0xa8: the constructor's (the name is not the original's)
    bool pad_ac;
    float pad_b0;  // 0xb0: the roll SetTargetPos and CamManager::update pass to setLookAt
    // the interface holds a reference to itself (the destructor releases it; SetEnable pushes it onto and pops it
    // from its fw::CameraLayer, whose push/pop take an IntrusivePtr<fw::Camera>&); the name is not the original's
    mm::mtl::IntrusivePtr<fw::Camera> m_self;  // 0xb8
};
}  // namespace event

#endif
