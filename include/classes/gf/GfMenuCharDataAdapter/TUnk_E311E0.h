#ifndef CLASSES_GF_GFMENUCHARDATAADAPTER_TUNK_E311E0_H
#define CLASSES_GF_GFMENUCHARDATAADAPTER_TUNK_E311E0_H

#include "classes/gf/GfMenuCharDataAdapter.h"
#include "classes/gf/GfMenuCharDataAdapter/IConverter.h"
#include "classes/gf/GfMenuBladeList.h"

namespace gf {
// table 0x7100E311E0 (Switch 2 only, no symbol names it; the class name is a placeholder): a GfMenuCharDataAdapter
// converter built only by GfMenuCharDataAdapter::fn_71003AAA20: the blade (type 4) a blade list's entry is linked to,
// its row's Blade2ID in MP_Bl_LinkSkill_List where Blade1ID is the entry's blade (0 when none or the partner is unused).
class GfMenuCharDataAdapter::TUnk_E311E0 : public ::gf::GfMenuCharDataAdapter::IConverter {
public:
    // index -1: the list's selected one
    TUnk_E311E0(const GfMenuBladeList* list, int index) : m_list(list), m_index(index) {}
    virtual void getCharData(unsigned char& objType, unsigned int& objId);  // slot 0
    // (the names are not the original's)
    const GfMenuBladeList* m_list;
    int m_index;
};
}  // namespace gf

#endif
