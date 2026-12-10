#ifndef LAYER_LAYERACCMEMOBJ_H
#define LAYER_LAYERACCMEMOBJ_H

#include "layer/LayerAccObjBase.h"

namespace layer { class LayerBase; }
namespace layer { class LayerObjTopMemObj; }
namespace grlib { class CGLibTextureBuffer; }

namespace layer {
// access to a memory layer object (a LayerObjTopMemObj: getMemBufer asks it for its buffer). Switch 2's
// fw::MovieManager (fn_7100187870) calls LayerAccObjBase::setDisp and fn_710090E2A0 on the object this constructor
// makes, so it is a LayerAccObjBase (m_layer is the base's)
class LayerAccMemObj : public LayerAccObjBase {
public:
    LayerAccMemObj(LayerBase* layer);
    void* getMemBufer();     // its buffer (LayerObjTopMemObj::getBuffer)
    void updateMemBufer();
    unsigned int getMemWidth() const;
    unsigned int getMemHeight() const;
    void setRender(bool render);
    // the texture it draws into: the pointer at the object's 0x2E8 (the type is not in the symbol)
    grlib::CGLibTextureBuffer* getTexture();

    LayerObjTopMemObj* m_memObj;     // the constructor's layer again, as the memory object it is
};
}  // namespace layer

#endif
