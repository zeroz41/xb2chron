#include "source/SpatialAudio/Common/AkGeometrySet.h"

#include "unit_710096A780.h"

#include <new>

SpatialItemB8* SpatialItemOwner::fn_7100B15DF0() {
    void* block = fn_710096C370(9, sizeof(SpatialItemB8));
    SpatialItemB8* item = 0;
    if (block) {
        item = new (block) SpatialItemB8;
        if (item->fn_7100B2B720() == 1) {
            if (m_items) {
                item->m_next = m_items;
                m_items = item;
            } else {
                m_items = item;
                item->m_next = 0;
            }
        } else {
            item->~SpatialItemB8();
            fn_710096C3B0(9, item);
            item = 0;
        }
    }
    return item;
}

void SpatialItemOwner::fn_7100B16480(SpatialItemB8* item) {
    item->fn_7100B2BAB0();
    SpatialItemB8* prev = 0;
    SpatialItemB8* it = m_items;
    while (it) {
        if (it == item)
            break;
        prev = it;
        it = it->m_next;
    }
    if (it) {
        SpatialItemB8* next = it->m_next;
        if (m_items == it)
            m_items = next;
        else
            prev->m_next = next;
    }
    item->~SpatialItemB8();
    fn_710096C3B0(9, item);
}
