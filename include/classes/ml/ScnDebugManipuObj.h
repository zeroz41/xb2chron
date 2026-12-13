#ifndef CLASSES_ML_SCNDEBUGMANIPUOBJ_H
#define CLASSES_ML_SCNDEBUGMANIPUOBJ_H

#include "classes/ml/threadval.h"
#include "ml/AttrTransform.h"

namespace ml { class DebDraw; }
namespace ml { class EventView; }
namespace ml { class Scn; }
namespace mm { class Mat44; }
namespace mm { class Vec3; }
namespace mm { template <typename> class Pnt; }

namespace ml {
// the manipulator kinds: ScnDebugManipu::createTrans makes a 0, createRot a 1 (the enumerator names are not the
// original's)
enum SCNMANIPU {
    SCNMANIPU_TRANS = 0,
    SCNMANIPU_ROT = 1,
};
}  // namespace ml

namespace ml {
// table 0x7100B78270
class ScnDebugManipuObj {
public:
    // what a manipulator keeps per thread (0x140 bytes: threadval's tvSwap copies that much): its transform (the
    // constructor clears it; ScnDebugManipu::getTrans returns a bank's)
    struct RENDER_INFO {
        AttrTransform m_trans;  // (the name is not the original's)
    };
    ScnDebugManipuObj(SCNMANIPU type, Scn* scn, const mm::Mat44* mtx, const mm::Vec3* pos);
    virtual ~ScnDebugManipuObj();  // slot 0
    // the slots ScnDebugManipuRot and ScnDebugManipuTrans fill (their names)
    virtual void checkMouseButtonDown(ml::EventView*) = 0;  // slot 2
    virtual bool checkMouseButtonUp(ml::EventView*) = 0;  // slot 3
    virtual void checkMouseMove(ml::EventView*) = 0;  // slot 4
    virtual void setRadius(float) = 0;  // slot 5
    virtual void update() = 0;  // slot 6
    virtual void render(ml::DebDraw*) = 0;  // slot 7
    // slot 8 (Switch 2): whether the manipulator is under the screen position (Rot's 0x7100BB6FF0 and Trans's
    // 0x7100BBA480 pick against the current camera); the base's returns false (0x7100BBEB30, shared with
    // ScnRender::attachModel's bytes). The parameter type is inferred from the callees' int pair (not the original's)
    virtual bool fn_7100BB6FF0(const mm::Pnt<int>& pos) { return false; }

    Scn* m_scn;  // 0x8 the constructor's scene; slot 8 asks it for the current camera (the name is not the original's)
    int m_type;  // 0x10 the SCNMANIPU it was made as: 1.0.0's ScnDebugManipu::getType returns it (the name is not the original's)
    unsigned char pad_14[0x4];
    int m_pick;  // 0x18 non-zero while picked: 1.0.0's ScnDebugManipu::isPick tests it (the name is not the original's)
    unsigned char pad_1C[0x4];
    bool m_disp;  // 0x20 1.0.0's ScnDebugManipu::setDisp writes it (the name is not the original's)
    unsigned char pad_21[0x8F];
    threadval<RENDER_INFO> m_info;  // its destructor's (the name is not the original's)
};

// mask 1: the out-of-line constructor (fn_7100BBECB0, after ScnRender::tail in Scn's unit; ScnDebugManipuObj's
// constructor calls it) takes no argument and stores the 1 itself, as Scn's ScnObjLight copy stores its 4
template <>
threadval<ScnDebugManipuObj::RENDER_INFO>::threadval();
}  // namespace ml

#endif
