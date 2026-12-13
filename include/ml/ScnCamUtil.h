#ifndef ML_SCNCAMUTIL_H
#define ML_SCNCAMUTIL_H

#include "mm/Vec3.h"
#include "mm/Pnt.h"

namespace ml { class ScnObjCam; }

namespace ml {
// a camera's screen helpers
class ScnCamUtil {
public:
    // where pos shows on the camera's screen, from the render thread's information unless cpu; false when it does
    // not show
    static bool getScreenPos(mm::Vec3& out, const ScnObjCam* cam, const mm::Vec3& pos);
    static bool getScreenPos(mm::Vec3& out, const ScnObjCam* cam, bool cpu, const mm::Vec3& pos);
    // Switch 2 only: the same on a screen of the given size instead of the camera's (fn_710065FF20 passes 1280x720);
    // no symbol names it
    static bool fn_7100BB2ED0(mm::Vec3& out, const ScnObjCam* cam, bool cpu, const mm::Vec3& pos,
                              const mm::Pnt<int>& size);
};
}  // namespace ml

#endif
