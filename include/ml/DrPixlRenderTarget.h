#ifndef ML_DRPIXLRENDERTARGET_H
#define ML_DRPIXLRENDERTARGET_H

#include "grlib/CGLibRenderTarget.h"

namespace ml { class DrMan; }

namespace ml {
// a render target that keeps its DrMan (DrPixlMan.cpp defines it; the field name is not the original's)
class DrPixlRenderTarget : public grlib::CGLibRenderTarget {
public:
    DrPixlRenderTarget(DrMan* drMan);
    ~DrPixlRenderTarget();

    DrMan* m_drMan;  // 0x3C8
};

// a mip-mapped cube map render target that keeps its DrMan (DrPixlMan.cpp defines it; the field name is not the
// original's)
class DrPixlRenderCubeMapMipMap : public grlib::CGLibRenderCubeMapMipMap {
public:
    DrPixlRenderCubeMapMipMap(DrMan* drMan);
    ~DrPixlRenderCubeMapMipMap();

    DrMan* m_drMan;  // 0x1888
};

// a cube map array render target with mip maps that keeps its DrMan (2.0.0 names its constructor, destructor and
// setTextureInfo; SW2 0x710085F8D0/0x710085F900, DrPixlMan::createColorBuffer makes one (0xA8 bytes) and sets it up
// with mip maps, as 2.0.0's inline setTextureInfo does; the field name is not the original's)
class DrPixlRenderCubeMapArrayMipMap : public grlib::CGLibRenderArrayCubeMap {
public:
    DrPixlRenderCubeMapArrayMipMap(DrMan* drMan);
    ~DrPixlRenderCubeMapArrayMipMap();

    DrMan* m_drMan;  // 0xA0
};
}  // namespace ml

#endif
