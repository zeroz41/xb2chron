#ifndef LAYER_LAYERACCOBJBASE_H
#define LAYER_LAYERACCOBJBASE_H
#include "mm/Col4.h"

#include "mm/Col3.h"
#include "mm/Mat44.h"

namespace layer { class LayerBase; }

namespace layer {
// where a layer object is drawn (setSpace stores it in the layer)
enum LAYER_SPACE_TYPE {};
// which way an object is mirrored (UIImageObject::setHFlip passes 0, setVFlip 1)
enum LayerFlipType {};

// how an object is blended (UIObject::setBlendType maps its blend type through a table)
enum LayerBlendType {};
// where an object is anchored (UIObject::apply maps its display mode through a table)
enum LayerCenterType {};
// how an object's texture is filtered (the name is LayerAccObjBase::setTexFilterType's parameter type)
enum LayerTexFilterType {};
// access to one layer object's display settings
class LayerAccObjBase {
public:
    LayerAccObjBase(LayerBase* layer);
    void setSpace(LAYER_SPACE_TYPE space);
    void setBlendType(LayerBlendType type);
    void setCenterType(LayerCenterType type);
    LayerCenterType getCenterType() const;
    unsigned short getPixelWidth() const;
    unsigned short getPixelHeight() const;
    const mm::Col4& getMulCol() const;
    void setFlip(LayerFlipType type, bool flip);
    void setMaskObj(const LayerBase* mask);  // the mask object that masks it
    const void* getResData() const;
    // Switch 2: its layer object's LayerObj::fn_7100915130 (UIScreenObject::create passes true)
    void fn_710090E2B0(bool on);
    void setPos(float x, float y);
    void setRot(float rot);
    void setScale(float x, float y);
    void setMulCol(const mm::Col4& col);
    void setAddCol(const mm::Col3& col);
    void setMatrix(const mm::Mat44& mtx);
    void getPos(float& x, float& y) const;
    void getRot(float& rot) const;
    void getScale(float& x, float& y) const;
    const mm::Mat44& getMatrix() const;
    void setTexFilterType(LayerTexFilterType type);
    void setPriority(unsigned short priority);
    void setDisp(bool disp);  // the resource it was made from (a polygon object's texture)
    // Switch 2: clears a byte (+0x46) of the object its layer object holds at +0x110 (UIObject::fn_7100788BA0's)
    void fn_710090E190();
    // Switch 2: its layer object's LayerObj::fn_7100921B40 (slot 10). Callers: UIObjectAcc::fn_7100789620 and
    // fw::MovieManager's fn_7100187870 after it updates its memory buffer
    void fn_710090E2A0();
    // Switch 2: sets (on) or clears the given bits of a 16-bit flag word of its layer object (+0x2E8); with on and
    // both also sets them in the word after it (+0x2EA). Body not written. Caller: UIObject::fn_7100788B90
    void fn_710090E150(unsigned short bits, bool on, bool both);

    LayerBase* m_layer;  // the constructor's
};
}  // namespace layer

#endif
