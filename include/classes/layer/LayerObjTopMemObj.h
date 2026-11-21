#ifndef CLASSES_LAYER_LAYEROBJTOPMEMOBJ_H
#define CLASSES_LAYER_LAYEROBJTOPMEMOBJ_H

#include "classes/layer/LayerObj.h"
#include "layer/LayerAccLayoutObj.h"
#include "grlib/CGLibDblUniformBlock.h"
#include "classes/layer/LayerObjSortMemObj.h"
#include "grlib/CGLibOneUniformBlock.h"
#include "grlib/CGLibRenderTarget.h"

namespace grlib { class CGLibTextureBuffer; }
namespace layer { class LayerRenderView; }
namespace layer { class LayerResViewPortInfo; }
namespace layer { class LayerResColor; }
namespace layer { class LayerResMatrix; }
namespace layer { class LayerSortMan; }

namespace layer {
// table 0x7100B7FFC8
class LayerObjTopMemObj : public ::layer::LayerObj {
public:
    LayerObjTopMemObj(unsigned int width, unsigned int height, LayerMemType type);  // LayerObjManager::createStaticMemObj
    virtual ~LayerObjTopMemObj();  // slot 0
    void* getBuffer();
    void updateBufer();
    void setRender(bool render);
    void setupRender();
    void lastRender();
    // sets up m_uniform and the buffers for the size and type (the constructor)
    void createWorkBuffer();
#ifdef XC2_SW2
    enum { RENDER_ON = 0x8 };  // the name is not the original's (SW2: setRender, LayerObjSortMemObj::finalRender)
#else
    enum { RENDER_ON = 0x4 };  // the name is not the original's
#endif
    // set by the constructor; resourceInit clears it once it has set the render target up (the name is not the
    // original's)
    enum { RENDER_INIT = 0x8 };

    // The field names follow LayerAccMemObj's accessors that read them (not the original's).
    // The field names follow the functions that use them (not the original's).
    // applyParams copies LayerRenderView::m_viewData; finalRender sets it as the viewport (the name is not the
    // original's)
    LayerResViewPortInfo* m_viewData;
    LayerObjSortMemObj m_sortObj;  // 0x258: what setDrawList puts in the sort lists
    unsigned int m_renderFlags;  // setRender sets or clears RENDER_ON
    unsigned char pad_274[0x4];
    // 0x278: LayerAccMemObj::getTexture returns its m_pTexture (0x2E8); the destructor releases it
    grlib::CGLibRenderTarget m_renderTarget;
    grlib::CGLibDblUniformBlock m_uniform;  // 0x640: applyParams updates it (the name is not the original's)
    grlib::CGLibOneUniformBlock m_oneUniform;  // 0x678: the destructor releases it first of the five
#ifdef XC2_SW2
    grlib::CGLibOneUniformBlock m_buffers[3];  // 0x8A0 (SW2): createWorkBuffer sets up three
    grlib::CGLibOneUniformBlock m_clearBuffers[3];  // 0x918 (SW2)
    // 0x990 (SW2): the destructor clears byte i after releasing m_clearBuffers[i]; readers unknown
    bool pad_990[3];
    // 0x993 (SW2): resourceInit tests and clears it where SW1 tests RENDER_INIT; resourceInit's SW2 source is not
    // written, so RENDER_INIT stays the SW1 flag
    bool pad_993;
#else
    grlib::CGLibOneUniformBlock m_buffers[2];  // getBuffer, indexed by LayerManager::s_nDebIdx
    grlib::CGLibOneUniformBlock m_clearBuffers[2];  // updateBufer zeroes its first 16 bytes before flushing
#endif
    // the buffer's size (the type and names are not the original's; createWorkBuffer reads both as one 8-byte copy)
    struct MemSize {
        unsigned int m_width;  // LayerAccMemObj::getMemWidth
        unsigned int m_height;  // LayerAccMemObj::getMemHeight
    };
    MemSize m_memSize;  // 0x740
    // LayerMemType 3: the second plane's offset and size in m_buffers (createWorkBuffer, setupRender; the names are
    // not the original's)
    unsigned int m_planeOfs;
    unsigned int m_planeSize;
    LayerMemType m_memType;  // 0x750: the constructor's; resourceInit halves the second size pair for 3
#ifdef XC2_SW2
    unsigned char pad_9A8[0x8];  // SW2: the deleting destructor frees 0x9B0
#else
    unsigned char pad_754[0xC];  // createStaticMemObj allocates 0x760
#endif
    virtual void resourceInit();  // slot 3
    virtual void setDrawList(layer::LayerSortMan*, bool);  // slot 7
    virtual void applyParams(layer::LayerRenderView const*, layer::LayerResMatrix const&, layer::LayerResColor const&);  // slot 9
};
}  // namespace layer

#endif
