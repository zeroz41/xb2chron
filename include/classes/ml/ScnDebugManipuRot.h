#ifndef CLASSES_ML_SCNDEBUGMANIPUROT_H
#define CLASSES_ML_SCNDEBUGMANIPUROT_H

#include "classes/ml/ScnDebugManipuObj.h"

namespace ml { class DebDraw; }
namespace ml { class EventView; }
namespace ml { class ScnObjCam; }

namespace ml {
// table 0x7100B77C98
class ScnDebugManipuRot : public ::ml::ScnDebugManipuObj {
public:
    // out of line (0x7100BB3CF0); ScnDebugManipu::createRot news one
    ScnDebugManipuRot(Scn* scn, const mm::Mat44* mtx, const mm::Vec3* pos);
    virtual ~ScnDebugManipuRot();  // slot 0
    virtual void checkMouseButtonDown(ml::EventView*);  // slot 2
    virtual bool checkMouseButtonUp(ml::EventView*);  // slot 3
    virtual void checkMouseMove(ml::EventView*);  // slot 4
    virtual void setRadius(float);  // slot 5
    virtual void update();  // slot 6
    virtual void render(ml::DebDraw*);  // slot 7
    virtual bool fn_7100BB6FF0(const mm::Pnt<int>& pos);  // slot 8: picks with the scene's current camera
    // slot 8's test against a camera: non-zero when a ring is under the position (0x7100BB7040, not written)
    int fn_7100BB7040(ScnObjCam* cam, const mm::Pnt<int>& pos);

    unsigned char pad_360[0x610];
    int pad_970;  // the constructor zeroes it
    unsigned char pad_974[0x1C];
    float m_radius;       // 0x990 setRadius's (70 for a radius not above 0) (the name is not the original's)
    float m_radiusOuter;  // setRadius's radius plus 10 (the name is not the original's)
    unsigned char pad_998[0x18];  // createRot news 0x9B0 bytes
};
}  // namespace ml

#endif
