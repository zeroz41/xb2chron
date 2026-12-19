#ifndef ML_DRPIXLSHADOWMAN_H
#define ML_DRPIXLSHADOWMAN_H

#include "grlib/CGLibRenderTarget.h"

namespace mm { class Vec3; }
namespace ml { class DrMan; }
namespace ml { class DrPixlMan; }
namespace ml { class DrPixlShadowObj; }
namespace ml { class DrPixlShadowObjDir; }
namespace ml { class DrLightObj; }

namespace ml {
// wkPixlManRes::m_shadowMan. Only what the light objects call is declared.
class DrPixlShadowMan {
public:
    // one of the 16 pooled shadow depth targets (DrPixlShadowObj::m_depthTarget); the type and field names are not
    // the original's (releaseTexWork releases each one in use)
    struct TexWork : public grlib::CGLibDepthTarget {
        float m_size;  // 0x800, createSptShadow reuses a spot work of the same size
        int m_useCount;  // 0x804, releaseShadow releases the target when it drops to 0
        short m_type;  // 0x808, createSptShadow sets 2
        short m_index;  // 0x80A, createSptShadow's int argument
        unsigned char pad_80C[0x4];
    };

    DrPixlShadowMan(DrMan* drMan, DrPixlMan* pixlMan);
    ~DrPixlShadowMan();
    void releaseTexWork();
    // a directional (createDirCacheShadow) or spot (createSptShadow) shadow object for the light, on a pooled depth
    // target of the size sizeType selects (1..6: 128..2048, else 64), shared with objects of the same kind and size;
    // nullptr when the pool is full
    DrPixlShadowObj* createDirCacheShadow(DrLightObj* light, int sizeType);
    // Switch 2 only (the two create functions' shared pool search, inlined in 2.0.0, so no donor name): the
    // m_texWork entry in use with this type and the size sizeType selects, its use count raised; else the first
    // free one, set up for them with a use count of 1; nullptr when every entry is in use
    TexWork* fn_7100861700(int sizeType, int type);
    DrPixlShadowObj* createSptShadow(DrLightObj* light, int sizeType);
    void releaseShadow(DrPixlShadowObj* obj);
    void shadowRender();
    bool setAddObjPos(mm::Vec3 const& pos, float radius);
    // forwards to every active object's setSptCalcPos; true when any of them returned true
    bool setSptCalcPos(mm::Vec3 const& pos, float radius);
    // false without a directional shadow; else (unless skipView) the sphere's line along the shadow direction must
    // cross the view, then the shadow's type clip and its plane must hold the sphere
    bool clipDirShadowChk(mm::Vec3 const& pos, float radius, bool skipView);

    DrPixlShadowObj* m_objs[0x100];  // 0x0 (the name is not the original's)
    TexWork m_texWork[16];  // 0x800
    int m_objNum;  // 0x8900 (the name is not the original's)
    unsigned char pad_8904[0x4];
    DrMan* m_drMan;  // 0x8908 (the name is not the original's)
    DrPixlMan* m_pixlMan;  // 0x8910, shadowRender draws its debug views with it (the name is not the original's)
    // 0x8918: setAddObjPos forwards to it when the post parameters allow (the name is not the original's)
    DrPixlShadowObjDir* m_dirShadow;
};
}  // namespace ml

#endif
