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
    // LayerObjManager::createStaticMemObj (Switch 2: out of line, 0x710091ED90; with either flag it sets its word at
    // 0x450 to 12, 40 or 44; the flag names are not the original's)
    LayerObjTopMemObj(unsigned int width, unsigned int height, LayerMemType type, bool flagA, bool flagB);
    virtual ~LayerObjTopMemObj();  // slot 0
    // slot 10 (0x710091F400): the object's pixel size becomes LayerShdManager's base size (the base slot is empty)
    virtual void fn_7100921B40();
    void* getBuffer();
    void updateBufer();
    void setRender(bool render);
    void setupRender();
    void lastRender();
    // sets up m_uniform and the buffers for the size and type (the constructor)
    void createWorkBuffer();
    enum { RENDER_ON = 0x8 };  // the name is not the original's (SW2: setRender, LayerObjSortMemObj::finalRender)
    // set by the constructor; resourceInit clears it once it has set the render target up (the name is not the
    // original's)
    enum { RENDER_INIT = 0x8 };
    // SW2: the constructor adds them for its flagA and flagB (what reads them is not known; the names are not the
    // original's)
    enum { RENDER_FLAG_A = 0x4, RENDER_FLAG_B = 0x20 };
    // SW2: resourceInit sets it instead of clearing the texture when RENDER_FLAG_B is clear; setupRender clears the
    // texture and the flag (the name is not the original's)
    enum { RENDER_CLEAR = 0x10 };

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
    grlib::CGLibOneUniformBlock m_buffers[3];  // 0x8A0 (SW2): createWorkBuffer sets up three
    grlib::CGLibOneUniformBlock m_clearBuffers[3];  // 0x918 (SW2)
    // 0x990 (SW2): bit 0 is set by updateBufer for the buffer it flushes; setupRender renders while it is set (or
    // without RENDER_FLAG_A) and clears it; createWorkBuffer and the destructor clear byte i with m_clearBuffers[i]
    // (the name is not the original's)
    unsigned char m_bufferUpdated[3];
    // 0x993 (SW2): the constructor sets it; resourceInit tests and clears it where SW1 tests RENDER_INIT
    // (resourceInit's SW2 source is not written, so RENDER_INIT stays the SW1 flag; the name is not the original's)
    unsigned char m_renderInit;  // a byte, not a bool: resourceInit tests it with cbz (a bool test is cmp #1)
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
    unsigned char pad_9A8[0x8];  // SW2: the deleting destructor frees 0x9B0
    virtual void resourceInit();  // slot 3
    virtual void setDrawList(layer::LayerSortMan*, bool);  // slot 7
    virtual void applyParams(layer::LayerRenderView const*, layer::LayerResMatrix const&, layer::LayerResColor const&);  // slot 9
};
}  // namespace layer

#endif
