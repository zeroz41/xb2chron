#ifndef CLASSES_ML_DRPIXLSHADOWOBJDIR_H
#define CLASSES_ML_DRPIXLSHADOWOBJDIR_H

#include "classes/ml/DrPixlShadowObj.h"
#include "classes/ml/DrCalcClipWorkPlane.h"
#include "mm/Plane.h"
#include "mm/Vec3.h"

namespace mm { class Vec3; }

namespace ml {
// table 0x7100B7CE78
class DrPixlShadowObjDir : public ::ml::DrPixlShadowObj {
public:
    // Switch 2: out of line (0x7100863180; DrPixlShadowMan::createDirCacheShadow calls it)
    DrPixlShadowObjDir(DrMan* drMan);
    virtual ~DrPixlShadowObjDir();  // slot 0
    virtual void update();  // slot 2
    virtual bool dispChk();  // slot 4
    virtual bool clipChk(mm::Vec3 const&, float, bool);  // slot 5
    virtual int clipTypeChk(mm::Vec3 const&, float);  // slot 6
    virtual void debugInfo();  // slot 10

    bool setAddObjPos(mm::Vec3 const& pos, float radius);
    void calcLgtMat();

    DrCalcClipWorkPlane m_clip;  // 0x1A0 (the name is not the original's)
    // 0x270: DrPixlShadowMan::clipDirShadowChk keeps only spheres wholly behind it (the name is not the original's)
    mm::Plane m_shadowPlane;
    // 0x290: setAddObjPos measures each added sphere's depth along it (the name is not the original's)
    mm::Plane m_depthPlane;
    float m_ctorOnly;  // 0x2B0: the constructor sets 1.0f and no original code reads it (the name is not the original's)
    unsigned char pad_2B4[0x4C];
    // 0x300: the shadow direction clipDirShadowChk tests along (the name is not the original's)
    mm::Vec3 m_shadowDir;
    // 0x310/0x320: the box setAddObjPos grows around each added sphere (the names are not the original's)
    mm::Vec3 m_addMax;
    mm::Vec3 m_addMin;
    // 0x330/0x334: the depth range setAddObjPos grows (the names are not the original's)
    float m_depthNear;
    float m_depthFar;
    float m_typeClipRange;  // 0x338: clipTypeChk tests only spheres smaller than it (the name is not the original's)
    // 0x33C, the constructor sets 30.0f: update passes it to getNormalMatrix as the far distance (near 0.1) and resets
    // m_depthNear to it (the name is not the original's)
    float m_defaultFar;
    // 0x340, the constructor sets 1.0f: update and calcLgtMat store getNormalMatrix's result over the depth target's
    // size, the view width one shadow-map texel covers (the name is not the original's)
    float m_texelSize;
    // 0x344: setAddObjPos sets one bit per unit of depth from (int)m_depthNear (the name is not the original's)
    unsigned int m_depthBits;
};
}  // namespace ml

#endif
