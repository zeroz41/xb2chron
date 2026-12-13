// GfQuestReward::Param::getDevelopZone on its own: the split proposal puts it at the start of GfQuestManager's unit
// (0x36AA60..0x370FE0), so it is cut from GfQuestInfo's file; joining it into the quest manager's unit is left open.
#include "gf/GfQuestReward.h"
#include "gf/GfDataMap.h"

namespace gf {

unsigned int GfQuestReward::Param::getDevelopZone() const {
    return GfDataMap::getDevelopMapId(m_value >> 16);
}

}  // namespace gf
