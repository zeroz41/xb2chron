#ifndef CLASSES_LAYER_LAYEROBJTOPMASKOBJ_H
#define CLASSES_LAYER_LAYEROBJTOPMASKOBJ_H

#include "classes/layer/LayerObj.h"
#include "grlib/CGLibDblUniformBlock.h"
#include "layer/LayerTextureObj.h"
#include "layer/LayerResViewPortInfo.h"

namespace grlib { class CGLibTextureBuffer; }
namespace layer { class LayerRenderView; }
namespace layer { class LayerResColor; }
namespace layer { class LayerResMatrix; }
namespace layer { class LayerSortMan; }

namespace layer {
// a mask object's resource header (the constructor reads it; laid out like LayerFontIconResHead; the names are not
// the original's)
struct LayerResMaskObjHead {
    unsigned char pad_0[0x8];
    unsigned char m_flags;  // 0x8: bit 1: it has an icon count (m_iconMaxOffset)
    unsigned char pad_9[0x3];
    unsigned int m_infoOffset;  // 0xC: its LayerResMaskObjInfo, from the resource's start
    unsigned char pad_10[0x14];
    unsigned int m_textureOffset;  // 0x24: its image (0: none)
    unsigned char pad_28[0x4];
    unsigned int m_iconMaxOffset;  // 0x2C: the icon count (m_iconMax)
};
// the mask's sizes the constructor sets the render info from (the names are not the original's)
struct LayerResMaskObjInfo {
    unsigned char pad_0[0x4];
    unsigned int m_width;  // 0x4: the pixel width
    unsigned char pad_8[0x4];
    unsigned int m_height;  // 0xC: the pixel height
    float m_scale[2];  // 0x10
};

// table 0x7100B800E8
class LayerObjTopMaskObj : public ::layer::LayerObj {
public:
    LayerObjTopMaskObj(const void* resource);  // LayerObjManager::createStaticMaskObj
    virtual ~LayerObjTopMaskObj();  // slot 0
    virtual void resourceInit();  // slot 3
    virtual void setDrawList(layer::LayerSortMan*, bool) {}  // slot 7
    virtual void applyParams(layer::LayerRenderView const*, layer::LayerResMatrix const&, layer::LayerResColor const&);  // slot 9
    // its first texture (LayerShdManager::setupShader binds it; the original returns a reference: the call is not a
    // tail call)
    const grlib::CGLibTextureBuffer& getTexture() const;

    // The field names follow LayerAccDefObj's accessors (its objects of type 7; not the original's).
    // the constructor clears it; what reads it is not known (the name is not the original's)
    void* m_reserved;
    LayerShdViewPort m_viewPort;  // 0x258: LayerShdManager::setShaderMaskMode sets it (the name is not the original's)
    unsigned char pad_268[0x28];
    grlib::CGLibDblUniformBlock m_uniform;  // 0x290: the destructor releases it (the name is not the original's)
    LayerTextureObj* m_texture;  // resourceInit sets it up; getTexture returns its first (the name is not the original's)
    unsigned short m_iconNum;  // setIconNum / getIconNum
    unsigned short m_iconMax;  // getIconMax
    // 0x4B4 (SW2): an icon number per LayerManager stack index, -1 when none waits (the constructor sets all three):
    // setIconNum stores it in the s_nStkIdx entry off 30 fps (as LayerObjTopDef's m_iconNumReq; the name is not the
    // original's)
    short m_iconNumReq[3];
};
}  // namespace layer

#endif
