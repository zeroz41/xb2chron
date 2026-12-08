#ifndef CLASSES_LAYER_LAYEROBJTOPTEXOBJ_H
#define CLASSES_LAYER_LAYEROBJTOPTEXOBJ_H

#include "classes/layer/LayerObj.h"
#include "grlib/CGLibDblUniformBlock.h"
#include "classes/layer/LayerObjSortTexObj.h"

namespace layer { class LayerRenderView; }
namespace layer { class LayerResViewPortInfo; }
namespace layer { class LayerResColor; }
namespace layer { class LayerResMatrix; }
namespace layer { class LayerSortMan; }

namespace layer {
// table 0x7100B80028
class LayerObjTopTexObj : public ::layer::LayerObj {
public:
    // LayerObjManager::createStaticTexObj (Switch 2: out of line, 0x710091F7F0; it keeps width and height at 0x490)
    LayerObjTopTexObj(const grlib::CGLibTextureBuffer* texture, unsigned int width, unsigned int height);
    virtual ~LayerObjTopTexObj();  // slot 0
    void finalRender();
    // SW2: sets up m_uniform and the render size from the constructor's size, else the texture's (64 x 64 while it
    // is not initialized)
    void createWorkBuffer();
    virtual void setDrawList(layer::LayerSortMan*, bool);  // slot 7
    virtual void applyParams(layer::LayerRenderView const*, layer::LayerResMatrix const&, layer::LayerResColor const&);  // slot 9

    // applyParams copies LayerRenderView::m_viewData; finalRender sets it as the viewport (the name is not the
    // original's)
    LayerResViewPortInfo* m_viewData;
    LayerObjSortTexObj m_sortObj;  // 0x258: what setDrawList puts in the sort lists (the name is not the original's)
    const grlib::CGLibTextureBuffer* m_texture;  // 0x270: finalRender draws it (the name is not the original's)
    grlib::CGLibDblUniformBlock m_uniform;  // 0x278: the destructor releases it (the name is not the original's)
    // Switch 2: the constructor's width and height (0x490; the names are not the original's); 0x4A0 bytes
    // (LayerObjManager::createStaticTexObj news that much)
    unsigned int m_width;
    unsigned int m_height;
    unsigned char pad_498[0x8];
};
}  // namespace layer

#endif
