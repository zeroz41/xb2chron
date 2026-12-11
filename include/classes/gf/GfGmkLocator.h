#ifndef CLASSES_GF_GFGMKLOCATOR_H
#define CLASSES_GF_GFGMKLOCATOR_H

#include "classes/gmk/AGmkBase.h"
#include "classes/gmk/GmkAcc.h"
#include "mm/mtl/Vector.h"

namespace gf {
// a gimmick the map menus show (GfMenuMapInfo::postUpdate, GfMenuObjWorldMap::setupIconTable ask getBindedGmk):
// held directly (m_info.m_gmk) or through an accessor (m_acc, when m_info.m_isAcc). 0x50 bytes: the stride of
// Vector<GfGmkLocator>::push_back, which copies the first 0x10 bytes and then the GmkAcc (copy constructor at 0x10).
// The field names are not the original's.
class GfGmkLocator {
public:
    // what to locate: the constructor copies it and builds m_acc's access to the gimmick (the field names are not
    // the original's). Not a POD (it has a constructor): the constructor's assignment copies its 9 data bytes, the
    // copy constructor of Vector<GfGmkLocator> all 0x10.
    struct CreateInfo {
        CreateInfo() : m_gmk(nullptr), m_isAcc(false) {}
        const gmk::AGmkBase* m_gmk;
        bool m_isAcc;
    };
    // out of line on Switch 2 (0x71002C6130, GfGmkLocatorAtlas::seqWaitToCreateGmkSet calls it)
    GfGmkLocator(const CreateInfo* info);
    // inline: Vector<GfGmkLocator>::destroy (gf_field_locator) runs dispose's stores, then GmkAcc's destructor, per
    // element
    ~GfGmkLocator() { dispose(); }
    const gmk::AGmkBase* getBindedGmk() const;
    void dispose();
    // whether the gimmick is a shop the menus mark: an NPC (GmkType 3 or 4) whose row has a "ShopID" whose
    // "ShopIcon" (BDAT 0xED) is neither 0x1A3 nor 0x1A4
    static bool isShop(const gmk::AGmkBase& gmk);

    CreateInfo m_info;  // 0x0, the gimmick held directly (m_gmk) or through m_acc (m_isAcc)
    gmk::GmkAcc m_acc;
};
// a list of GfGmkLocator: GfGmkLocatorAtlas keeps a Vector of them at 0x440 (Vector<GfGmkLocators>::push_back copies
// the Vector, then the int at 0x28; 0x30 bytes). The field names are not the original's.
class GfGmkLocators {
public:
    mm::mtl::Vector<GfGmkLocator> m_locators;
    int pad_28;
};
}  // namespace gf

#endif
