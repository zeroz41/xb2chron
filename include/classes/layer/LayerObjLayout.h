#ifndef CLASSES_LAYER_LAYEROBJLAYOUT_H
#define CLASSES_LAYER_LAYEROBJLAYOUT_H

#include "classes/layer/LayerActBase.h"
#include "layer/LayerAccLayoutObj.h"
#include "layer/LayerLinkList.h"
#include "layer/LayerViewPort.h"
#include "layer/LayerResViewPortInfo.h"
#include "mm/Col4.h"
#include "string.h"

namespace layer { class LyrLayoutPosData; }
namespace layer { class LayerObjTopTexObj; }
namespace layer { class LayerSortMan; }
namespace grlib { class CGLibRenderTarget; }
namespace grlib { class CGLibDblUniformBlock; }

namespace layer {
// table 0x7100B7FCC8
class LayerObjLayout : public ::layer::LayerActBase {
public:
    // inline (Switch 2: the out-of-line LayerObjTopLayout constructors inline it; 2.0.0 and Switch 1 call it): the
    // lists, then everything from m_layoutData up to m_uniform cleared at once (one memset in every build), a 1 x 1
    // view port, and the uniform blocks
    LayerObjLayout() {
        memset(&m_layoutData, 0,
               reinterpret_cast<unsigned char*>(&m_uniform) - reinterpret_cast<unsigned char*>(&m_layoutData));
        m_viewPort.m_width = 1.0f;
        m_viewPort.m_height = 1.0f;
        m_anchorMode = static_cast<LAYER_ANCHOR>(0);
        m_uniform = nullptr;
        m_oldUniform = nullptr;
    }
    virtual ~LayerObjLayout() {}  // slot 0: inline (its deleting destructor sits in the unit's tail)

    void workLayoutRelease();

    // The field names follow LayerAccLayoutObj's accessors (not the original's).
    // 0x258 (SW2 0x440, after LayerActBase::m_stepState): deleted with m_childList by ~LayerObjTopLayout (the name is not the original's)
    LayerLinkList<LayerBase> m_objList;
    // 0x270: the objects LayerAccLayoutObj's create functions made while LayerManager::s_nStkIdx names each (the
    // name is not the original's)
    LayerLinkList<LayerBase> m_childList[3];  // 0x458 (SW2)
    // 0x2A0: what LayerObjTopLayout::workLayoutCreate keeps of its layout binary (the names are not the original's)
    const void* m_layoutData;  // the header's m_dataOfs
    const LyrLayoutPosData* m_posData;
    LayerViewPort m_viewPort;  // 0x2B0: setViewPort
    LAYER_ANCHOR m_anchorMode;  // setAutoAnchorMode
    unsigned short m_priorityTblCount[2];  // createPriorityTbl, indexed by LayerManager::s_nStkIdx
    // The fields from here on are LayerObjLayout's, not LayerObjTopLayout's: 2.0.0's and Switch 1's LayerObjLayout()
    // clears them (0x710082BFC4: memset 0x2A0..0x3F0, then 0x3F0 and 0x3F8); LayerObjTopLayout's functions use them.
    unsigned char pad_2C8[0x8];
    // LayerObjSortLayout::finalRender renders it first, then m_texObj when m_renderFlags holds RENDER_TEX_OBJ (the
    // field names are not the original's)
    LayerSortMan* m_sortMan;
    // 0x2D8: updateEndLayout sets it up with LayerObjUtil::calcLayerRenderView (the name is not the original's)
    LayerResViewPortInfo m_viewPortInfo;
    // SW2: 0x38 bytes more (updateEndLayout has m_viewPortInfo at 0x4D8 and m_renderFlags at 0x5F0); four extra
    // target slots sit before m_renderFlags
    struct TargetSlot {
        unsigned char pad_0[0x18];
        grlib::CGLibRenderTarget* m_renderTarget;
        LayerObjTopTexObj* m_texObj;
        mm::Col4 m_clearColor;
    };
    TargetSlot m_targetSlots[4];
    unsigned int m_renderFlags;
    // 0x3BC..0x3F0: the texture target updateEndLayout renders the children into while m_renderFlags holds 0x4
    // (the field names are not the original's)
    LayerViewPort m_texViewPort;
    grlib::CGLibRenderTarget* m_renderTarget;
    LayerObjTopTexObj* m_texObj;
    mm::Col4 m_clearColor;
    // 0x3F0 (SW2 0x628): the uniform block calcLayerRenderView sets; updateEndLayout keeps last frame's in
    // m_oldUniform and deletes it a frame later (the names are not the original's)
    grlib::CGLibDblUniformBlock* m_uniform;
    grlib::CGLibDblUniformBlock* m_oldUniform;
};
}  // namespace layer

#endif
