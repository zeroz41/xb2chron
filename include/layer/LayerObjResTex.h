#ifndef LAYER_LAYEROBJRESTEX_H
#define LAYER_LAYEROBJRESTEX_H

#include "layer/LayerLinkList.h"
#include "layer/LayerResAddTexObj.h"

namespace grlib { class CGLibTextureBuffer; }

namespace layer {
class LayerTextureObj;

// the added textures of a LayerObjTopDef (0x2C0) or LayerObjTopPolyObj (0x2B8): 0x48 bytes, the next field of
// both follows it. clear() deletes the objects of its three lists (0x0, 0x18, 0x30). setAddTexture marks the
// m_list objects of the same index with the bit of LayerManager::s_nStkIdx and adds the new object to
// m_addLists[s_nStkIdx] (the names are not the original's).
class LayerObjResTex {
public:
    // Switch 2: out of line (0x71009218C0, LayerObjWork's and LayerObjTopPolyObj's constructors call it); it also
    // clears m_stackFlags
    LayerObjResTex();
    void setAddTexture(const void* res, unsigned int index);
    void setAddTexture(grlib::CGLibTextureBuffer& texture, unsigned int index);
    void clear();
    // marks the m_list objects of an index to be dropped (2.0.0 names it; Switch 2 locks the layer objects'
    // critical section for it and setAddTexture calls it first)
    void resetAddTexutre(unsigned int index);
    // true when the textures changed (LayerObjTopDef::updateFast then re-tests the first one's format)
    bool updateTexutre(grlib::CGLibTextureBuffer** textures, LayerTextureObj* textureObj);

    LayerLinkList<LayerResAddTexObj> m_list;          // 0x0
    LayerLinkList<LayerResAddTexObj> m_addLists[3];  // 0x18: by LayerManager::s_nStkIdx
    // 0x60 (Switch 2): a byte for each LayerManager stack index: resetAddTexutre sets bit 0 when it marks an object,
    // setAddTexture bit 1; clear() zeroes them after deleting the lists (the name is not the original's)
    unsigned char m_stackFlags[3];
};
}  // namespace layer

#endif
