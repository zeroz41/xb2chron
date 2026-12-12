#include "gf/FileStaticVec3.h"
#include "classes/gf/unit_7100566080.h"
#include "classes/gf/GfBdatMP.h"
#include "gf/GfDataMercenaries.h"

namespace gf {

std::unordered_set<unsigned int, std::hash<unsigned int>, std::equal_to<unsigned int>,
                   mm::mtl::StlAllocator<unsigned int> >
fn_7100566080(unsigned int row) {
    unsigned int mission = GfBdatMP::sys()->fn_7100238A00(row);
    std::unordered_set<unsigned int, std::hash<unsigned int>, std::equal_to<unsigned int>,
                       mm::mtl::StlAllocator<unsigned int> >
        skills;
    for (unsigned int slot = 0; slot < 3; slot++) {
        unsigned int skill = GfDataMercenaries::fn_71002A0FD0(mission, row, slot);
        if (skill != 0) {
            skills.insert(skill);
        }
    }
    return skills;
}

}  // namespace gf
