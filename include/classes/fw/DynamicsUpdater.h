#ifndef CLASSES_FW_DYNAMICSUPDATER_H
#define CLASSES_FW_DYNAMICSUPDATER_H

#include "fw/Transform.h"
#include "mm/mtl/Delegate.h"
#include "mm/mtl/IntrusiveList.h"
#include "mm/mtl/IntrusivePtr.h"

namespace fw { class DynamicsDrawer; }
namespace fw { class ReferenceFrame; }
namespace fw { class UpdateInfo; }
namespace skd { class Dynamics; }

namespace fw {
// what DyanmicsManager's per-layer lists hold (addUpdater/removeUpdater take one): it carries the list's links as
// its IntrusiveListNodeBase base (DyanmicsManager::updateDynamics finds it 8 bytes before its node)
class DynamicsUpdaterInterface : public mm::mtl::IntrusiveListNodeBase {
public:
    virtual ~DynamicsUpdaterInterface() {}
    virtual void update(fw::UpdateInfo const&) = 0;
    virtual void drawDebug() = 0;
};

// table 0x7100B412C8; steps a dynamics (skd::Dynamics) with a reference frame's movement
class DynamicsUpdater : public DynamicsUpdaterInterface {
public:
    DynamicsUpdater();
    virtual ~DynamicsUpdater();  // slot 0
    virtual void update(fw::UpdateInfo const&);  // slot 2
    virtual void drawDebug();  // slot 3
    void bind(skd::Dynamics* dynamics, mm::mtl::IntrusivePtr<ReferenceFrame> frame);
    void unbind();
    // takes the frame's world transform into m_transform when there is a frame (inline in the .cpp: bind's code
    // is the inlined copy of a separately optimized function; the name is not the original's)
    void copyFrameTransform();
    void setEnableMovement(bool enable);

    // SW2 packs the flags and the time scale after m_pDynamics and drops the gaps (the constructor, 0x7100167290,
    // stores the flags at 0x20..0x22 and the scale at 0x24; unbind clears m_frame at 0x28; the sized delete is 0xa0)
    skd::Dynamics* m_pDynamics;  // 0x18
    bool m_enable;  // 0x20
    bool m_enableMovement;  // 0x21 setEnableMovement's
    bool m_resetRequest;  // 0x22
    float m_timeScale;  // 0x24
    mm::mtl::IntrusivePtr<ReferenceFrame> m_frame;  // 0x28
    Transform m_transform;  // 0x30
    Transform m_prevTransform;  // 0x50
    mm::mtl::Delegate<void()> m_callback;  // 0x70
    DynamicsDrawer* m_pDrawer;  // 0x90
    unsigned char pad_a8[0x8];
};
}  // namespace fw

#endif
