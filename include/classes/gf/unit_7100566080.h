#ifndef CLASSES_GF_UNIT_7100566080_H
#define CLASSES_GF_UNIT_7100566080_H

#include <unordered_set>
#include "mm/mtl/StlAllocator.h"

namespace gf {

// Switch 2 only (Mercenaries Plus). No symbol, RTTI or donor names this unit's functions or a class that owns them.
// the field skills (GfDataMercenaries::fn_71002A0FD0, slots 0-2, zeros left out) of MP_MissionList row `row`'s
// mission (GfBdatMP::fn_7100238A00), in a set on the product memory's allocator (callers fn_7100564840,
// fn_7100565AC0)
std::unordered_set<unsigned int, std::hash<unsigned int>, std::equal_to<unsigned int>,
                   mm::mtl::StlAllocator<unsigned int> >
fn_7100566080(unsigned int row);

}  // namespace gf

#endif
