#ifndef LAYER_LAYERRCEMANAGER_H
#define LAYER_LAYERRCEMANAGER_H

#include "layer/LayerLinkList.h"

namespace layer {
class LayerManager;

// what LayerRceManager's lists link: Switch 2's update deletes one by calling its destructor (0x7100923E20, the
// symbol's name) and operator delete(0x38); update reads a mask at 0x30 against LayerManager::s_nDebIdx. The field
// names are not the original's.
class LayerRceObj {
public:
    ~LayerRceObj();
    // tests the bit of a LayerManager::s_nDebIdx (inline in update; the name is not the original's)
    bool isFlag(int bit) const { return (m_flags & (1 << bit)) != 0; }

    LayerRceObj* m_prev;  // 0x00
    LayerRceObj* m_next;  // 0x08
    unsigned char pad_10[0x20];
    unsigned int m_flags;  // 0x30, a bit per LayerManager::s_nDebIdx: update moves the object to m_deleteList
};

// built from layer::LayerManager (its code shares LayerShdManager's file); the field names are not the original's
class LayerRceManager {
public:
    typedef LayerRceObj Work;

    LayerRceManager(LayerManager* manager);
    ~LayerRceManager();
    void update();

    LayerManager* m_pManager;  // 0x00, the constructor's argument
    LayerLinkList<Work> m_freeList;  // 0x08, update moves the works it takes out of the lists here
    // 0x20, by LayerManager::s_nDebIdx (three on Switch 2: the constructor empties 0x20, 0x38 and 0x50, Switch 1's
    // two); the constructor empties them in its body (the stores come after m_deleteList's)
    LayerLinkList<Work> m_lists[3];
    LayerLinkList<Work> m_deleteList;  // 0x68, update deletes its works first (the name is not the original's)
};
}  // namespace layer

#endif
