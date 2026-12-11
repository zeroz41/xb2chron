#ifndef CLASSES_LAYER_LAYEROBJTOPDEF_H
#define CLASSES_LAYER_LAYEROBJTOPDEF_H

#include "classes/layer/LayerObjMesh.h"
#include "classes/layer/LayerObjSortDef.h"
#include "layer/LayerObjResTex.h"

namespace layer { class LayerRenderView; }
namespace layer { class LayerResUpdateInfo; }
namespace layer { class LayerSortMan; }

namespace layer {
// table 0x7100B7FE98
class LayerObjTopDef : public ::layer::LayerObjMesh {
public:
    // an object of a "LAHD" resource: m_objType 1, displayed, then workIconCreate last (Switch 2: out of line,
    // 0x710091ACE0; LayerObjManager::createStaticObj calls it; not written: the LayerObjWork table it installs
    // before its m_resTex-like member at 0x4B0 is built is not placed yet)
    explicit LayerObjTopDef(const void* resource);
    virtual ~LayerObjTopDef();  // slot 0
    void finalRender();
    virtual void resourceInit();  // slot 3
    virtual void apply(layer::LayerSortMan*, layer::LayerRenderView const*);  // slot 4
    virtual void applyBegin(layer::LayerResUpdateInfo&, layer::LayerRenderView const*);  // slot 5
    virtual void applyEnd(layer::LayerResUpdateInfo&, layer::LayerRenderView const*);  // slot 6
    virtual void setDrawList(layer::LayerSortMan*, bool);  // slot 7
    // slot 11 (0x7100918BB0): takes the icon count waiting at LayerManager::s_nDebIdx; true once none of the
    // others differs
    virtual bool fn_7100921B50();
    // the per-frame update apply and applyBegin run first: textures, action, position, animation
    void updateFast();
    void updateParams(LayerArgMdlRenInf& arg, const LayerRenderView* view);

    // its resource head is LayerActDef::ResData

    LayerObjResTex m_resTex;  // 0x2C0: ~LayerObjTopDef clears it (the name is not the original's)
    LayerObjSortDef m_sortObj;  // 0x308: what setDrawList puts in the sort lists (the name is not the original's)
};
}  // namespace layer

#endif
