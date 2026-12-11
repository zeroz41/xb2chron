#ifndef CLASSES_LAYER_LAYEROBJTOPLAYOUT_H
#define CLASSES_LAYER_LAYEROBJTOPLAYOUT_H

#include "classes/layer/LayerActLayout.h"
#include "classes/layer/LayerObjSortLayout.h"
#include "layer/LayerResViewPortInfo.h"
#include "layer/LayerViewPort.h"
#include "mm/Col4.h"

namespace layer { class LayerObjTopTexObj; }

namespace layer { class LayerRenderView; }
namespace layer { class LayerResUpdateInfo; }
namespace layer { class LayerSortMan; }

namespace layer {
// table 0x7100B7FF60
class LayerObjTopLayout : public ::layer::LayerActLayout {
public:
    // a layout object, m_objType 3, displayed (Switch 2: out of line, 0x710091D0D0; LayerObjManager's
    // createLayoutObj and createStaticLayoutObj call it)
    LayerObjTopLayout();
    // the same for a layout binary: workLayoutCreate(resource) last (Switch 2: out of line, 0x710091CE10;
    // LayerObjManager's createObj and createStaticObj call it)
    explicit LayerObjTopLayout(const void* resource);
    virtual ~LayerObjTopLayout();  // slot 0
    virtual void apply(layer::LayerSortMan*, layer::LayerRenderView const*);  // slot 4
    virtual void applyBegin(layer::LayerResUpdateInfo&, layer::LayerRenderView const*);  // slot 5
    virtual void applyEnd(layer::LayerResUpdateInfo&, layer::LayerRenderView const*);  // slot 6
    virtual void setDrawList(layer::LayerSortMan*, bool);  // slot 7
    // creates the objects of a layout binary's positions that have one, and resets the render info
    void workLayoutCreate(const void* resource);
    void updateDispOffLayout(LayerResUpdateInfo& info, const LayerRenderView* view);
    void updateEndLayout(const LayerRenderView* view, LayerResUpdateInfo& info);

    // the bits of m_renderFlags LayerObjSortLayout::finalRender tests (the name is not the original's)
    enum { RENDER_TEX_OBJ = 0xC };
    // updateEndLayout: the children are rendered into m_renderTarget through m_texViewPort and m_texObj shows them
    // (the name is not the original's)
    enum { RENDER_TEXTURE = 0x4 };

    // (its other fields are LayerObjLayout's: 2.0.0's LayerObjLayout() clears them)
    LayerObjSortLayout m_sortObj;  // 0x400: what setDrawList puts in the sort lists (the name is not the original's)
};
}  // namespace layer

#endif
