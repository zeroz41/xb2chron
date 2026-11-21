#ifndef PTLIB_DRDRAWWORKINFOEF_H
#define PTLIB_DRDRAWWORKINFOEF_H

#include "mm/Mat44.h"
#include "mm/Vec3.h"

namespace grlib { class CGLibRenderTarget; class CGLibTextureBuffer; }

namespace ptlib {

// what the effect library draws with: the frame's render targets and the screen's size (only what
// ScreenRenderManager reads is here; the names are not the original's, the ones of the targets follow the shader
// textures RenderSeparate binds them to)
class DrDrawWorkInfoEF {
public:
    grlib::CGLibRenderTarget* m_pTarget;  // RenderSeparate draws to it
    unsigned char pad_8[0x10];
    grlib::CGLibRenderTarget* m_pDownDepth;  // "dwnDep"
    grlib::CGLibRenderTarget* m_pOrgDepth;   // "orgDep"
    unsigned char pad_28[0x18];
    grlib::CGLibRenderTarget* m_pTarget1;  // RenderSeparate's second target, with m_pDepthBloom
#ifdef XC2_SW2
    // SW2 grows the info by 0x20 before the camera, in three places: ScreenRenderManager::RenderSeparate reads
    // m_pTarget2 at 0x60, m_pDepthColor at 0x70 and m_pDepthBloom at 0x78 (the targets before stay put),
    // ComputeManager::calculateParticle the shadow textures at 0xA0, effect::SystemManager::updateCam the eye at
    // 0xD0; everything after is 0x20 further (fxcore_setup_target_update's 0x1F0, draw_common_uparam's 0x564,
    // RenderScreen's 0x570, alphaRender's 0x580, draw_capture's 0x590)
    unsigned char pad_48[0x18];
#else
    unsigned char pad_48[0x10];
#endif
    grlib::CGLibRenderTarget* m_pTarget2;  // RenderSeparate's last target when there is one
    grlib::CGLibRenderTarget* m_pCapture;  // 0x60: RenderGrObj::draw_capture draws the captured screen to it
    grlib::CGLibRenderTarget* m_pDepthColor;  // "depCol"; its size is the separation's
    grlib::CGLibRenderTarget* m_pDepthBloom;  // "depBlm", none without bloom
#ifdef XC2_SW2
    unsigned char pad_78[0x20];
#else
    unsigned char pad_78[0x18];
#endif
    // 0x90: the textures ComputeManager::calculateParticle binds to the shader's "shw1", "shw2" and "shw3" (the name
    // is not the original's)
    grlib::CGLibTextureBuffer* m_pShadowTex[3];
#ifdef XC2_SW2
    unsigned char pad_a8[0x18];
#else
    unsigned char pad_a8[0x8];
#endif
    // the camera (effect::SystemManager::updateCam reads them; the names are not the original's)
    mm::Vec3 m_eye;
    mm::Vec3 m_target;
    mm::Mat44 m_cameraMtx;  // updateCam takes its m[3][1] as the height
    mm::Mat44 m_viewMtx;
    unsigned char pad_150[0x40];
    mm::Mat44 m_projMtx;
    unsigned int m_effectBufOfs;  // 0x1D0: where BackBuffer::createAll puts its textures in the pool
    unsigned char pad_1D4[0x370];
    float m_fadeFrames;  // 0x544: RenderGrObj::draw_common_uparam's divisor (the name is not the original's)
    unsigned char pad_548[0x8];
    unsigned int m_screenWidth;
    unsigned int m_screenHeight;
    unsigned char pad_558[0x8];
    // the view being drawn: 0 is the main one, the only one effect::SystemManager runs its commands for (the name is
    // not the original's)
    int m_view;
    unsigned char pad_564[0xC];
    bool* m_pCaptured;  // 0x570: RenderGrObj::draw_capture sets it
};

}  // namespace ptlib

#endif
