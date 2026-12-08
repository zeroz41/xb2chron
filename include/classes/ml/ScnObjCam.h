#ifndef CLASSES_ML_SCNOBJCAM_H
#define CLASSES_ML_SCNOBJCAM_H

#include "classes/ml/ScnObj.h"
#include "classes/ml/threadval.h"
#include "mm/mtl/FixStr.h"
#include "mm/Plane.h"
#include "mm/Mat44.h"
#include "mm/Vec3.h"
#include "mm/Pnt.h"
#include "ml/AttrTransform.h"  // tree: ml/AttrTransform.h (new)

namespace ml { class DebDraw; }

namespace ml {
// table 0x7100B77D38
class ScnObjCam : public ::ml::ScnObj {
public:
    // what a camera keeps per thread (0x380 bytes: threadval's tvSwap copies that much)
    struct RENDER_INFO {
        // the defaults the constructor gives both banks: a 40 degree field of view from 0.1 to 80000 at a distance
        // of 4, the root's size and aspect ratio, a cleared transform with flag 3 set (the name is not the original's)
        void initialize();  // inline in Scn.cpp, its only user

        AttrTransform m_transform;  // setLookAt updates it (the name is not the original's)
        mm::Vec3 m_target;  // 0x140 setLookAt's target (the name is not the original's)
        // 0x150 the near plane's extents updateFovNearFar works out: -near * tan(fov / 2), its negation, and both
        // times the aspect ratio (the name is not the original's)
        float m_nearExtent[4];
        // 0x160 the projection updateViewMatrix builds from the near extents, near and far; ScnCamUtil projects
        // view positions with it (getScreenPos) and passes it to CamUtil's device conversions (the name is not
        // the original's)
        mm::Mat44 m_frustum;
        mm::Mat44 m_proj;  // 0x1A0 the constructor's DevGraph::getPers (the name is not the original's)
        // 0x1E0 the root's width and height from the constructor; ScnCamMan::update compares it with the view's
        // client size through Pnt's != (one 32-bit load per half) (the name is not the original's)
        mm::Pnt<int> m_size;
        float m_fov;     // 0x1E8 degrees: 40 by default (setDefault) (the name is not the original's)
        float m_invTan;  // 0x1EC 1 / tan(fov / 2) (updateFovNearFar) (the name is not the original's)
        float m_aspect;  // 0x1F0 the viewport's width / height, else 1 (apply) (the name is not the original's)
        float m_near;    // 0x1F4 0.1 from the constructor (the name is not the original's)
        float m_far;     // 0x1F8 80000 from the constructor (the name is not the original's)
        float m_dist;    // 0x1FC setLookAt's distance from the eye to the target, 4 by default (the name is not the original's)
        unsigned char pad_200[0xC0];
        mm::Plane m_planeGbl[6];  // 0x2C0 getPlaneGbl's (the name is not the original's)
        // 0x380 (SW2) the information grew to 0x390 bytes: threadval's copies are 0x3A0 apart and the destructors
        // clear threadval's flag at 0x15F0 (ScnObjCam's constructor, 0x7100BBA800)
        unsigned char pad_380[0xD];
        // 0x38D (SW2) the constructor clears it in both banks; nothing found reads it yet (not the original's name)
        bool m_reserved38D;
    };
    // one of the six planes of the calculation thread's (true) or the render thread's (false) information
    const mm::Plane& getPlaneGbl(unsigned int index, bool cpu) const;
    void setCopydataCam(bool);
    // a new camera numbered index ("Camera%d") in the scene's pool; none when the pool is full
    static ScnObjCam* create(Scn* scn, int index);
    ScnObjCam(Scn* scn, const char* name);
    // the default view: looking from (0, 5, 20) at the origin with a 40 degree field of view
    void setDefault();
    void updateViewMatrix(bool);
    void setLookAt(const mm::Vec3& eye, const mm::Vec3& target, float roll);
    // the projection's derived values from the field of view, near distance and aspect ratio
    void updateFovNearFar();
    // the eye moved to dist from the target along the view's z axis (the rotation's third row)
    void setDist(const float& dist);
    virtual ~ScnObjCam();  // slot 0
    virtual void update();  // slot 2
    virtual void renderDebug(ml::DebDraw*);  // slot 3
    virtual void apply();  // slot 4
    virtual const char* getName() const;  // slot 6

    int m_index;  // 0x14 create's index: Scn::getCam finds a camera by it (the name is not the original's)
    mm::mtl::FixStr<64> m_name;  // 0x18 getName's (the name is not the original's)
    bool m_changed;  // 0x5C setLookAt sets it, the constructor clears it (the name is not the original's)
    unsigned char pad_5D[0x3];
    // 0x60 a polymorphic object update forwards to (its slot 8) and the destructor deletes; nothing found names its
    // class yet (the names are not the original's)
    class Controller {
    public:
        virtual ~Controller();  // slot 0 (the destructor deletes it through slot 1)
    };
    Controller* m_controller;
    unsigned char pad_68[0x8];
    threadval<RENDER_INFO> m_info;  // apply and setLookAt read its banks (the name is not the original's)
    // 0x1680 (SW2) a transform of the camera's own: the constructor builds and clears it (fn_7100BC3920 and
    // fn_7100BC3890 on this + 0x1680); create's 0x17D0-byte new ends after it (the name is not the original's)
    AttrTransform m_reservedTransform;
    unsigned char pad_17C0[0xC];
    unsigned short m_reserved17CC;  // 0x17CC (SW2) the constructor clears it last (the name is not the original's)
};
}  // namespace ml

#endif
