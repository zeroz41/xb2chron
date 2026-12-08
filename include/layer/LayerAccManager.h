#ifndef LAYER_LAYERACCMANAGER_H
#define LAYER_LAYERACCMANAGER_H

#include "layer/LayerAccLayoutObj.h"

namespace layer { class LayerBase; }

namespace layer {
// the coordinates layer objects are placed in (UIUtil::initLayerLib sets 0; no value has a name yet)
enum LayerCoordinate : unsigned int;  // unsigned: LayerObjUtil::getLayoutInfo indexes its table with it zero-extended

// access to the layer manager: makes objects outside any layout (UIPolygonObject's without a parent)
class LayerAccManager {
public:
    LayerAccManager();
    void setCoordinate(LayerCoordinate coordinate);
    LayerCoordinate getCoordinate() const;
    float getScreenWidth() const;
    float getScreenHeight() const;
    void setGamma(float gamma);
    LayerBase* createObj(const void* resource);  // the objects made, or null
    LayerBase* createMaskObj(const void* resource);
    LayerBase* createLayoutObj();
    // the font objects made from a font resource's data (UIFontManager::update's)
    LayerBase* createFontResObj(const void* data);
    LayerBase* createFontStyleObj(const void* data);
    LayerBase* createFontColorMapObj(const void* data);
    LayerBase* createFontIconObj(const void* data);
    // Switch 2: a width and height (UIScreenObject::create passes its view's, UIImageObject 0, 0)
    LayerBase* createTexObj(const grlib::CGLibTextureBuffer& texture, unsigned int width = 0, unsigned int height = 0);
    LayerBase* createPolyObj(unsigned int width, unsigned int height, unsigned short vertexCount,
                             unsigned short indexCount, LayerPrimitiveType type);  // the object made, or null
    // a memory object of that size (fw::MovieManager::open draws its movie into one)
    // Switch 2: two flags the object's constructor picks a value from (MinigameUpdatableObject::myinit passes true, true; fw::MovieManager::open and UIScreenObject::createOnMemory false, false; the names are not the original's)
    LayerBase* createMemObj(unsigned int width, unsigned int height, LayerMemType type, bool flagA, bool flagB);
};
}  // namespace layer

#endif
