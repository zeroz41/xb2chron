#include "classes/gf/unit_710054C580.h"
#include "classes/gf/GfAllocator.h"
#include "classes/mm/mtl/IAllocator.h"

// Switch 2 only: GfWaveBattleFsmCtrl's fn_710055C040 (one TU with unit_710055B430 and unit_710055C1C0: the gaps are
// alignment and the vector throw helpers of both units sit in unit_710055C1C0's range).

namespace gf {

void GfWaveBattleFsmCtrl::fn_710055C040() {
    for (unsigned int i = m_players.size(); i != 0; i--) {
        m_targets.push_back(new (getAllocator(ALLOCATOR(0)), 16, MM_NEW_FILE, MM_NEW_LINE) Target());
    }
}

}  // namespace gf
