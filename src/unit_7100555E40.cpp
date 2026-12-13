#include "classes/gf/unit_710054C580.h"
#include "classes/gf/GfBdatMP.h"
#include "classes/gf/GfBdatMsg.h"
#include "classes/gf/GfDataBdat.h"
#include "gf/GfBdatId.h"
#include "plugin/Bdat.h"

// Switch 2 only (Mercenaries Plus): the objective's conditions and defense object, and the objective's constructor.
// The objective's destructor follows its constructor directly in the original (0x556340), so this code is
// GfWaveBattleParty's file (unit_7100556340); it stays a unit of its own until the constructor matches, so that
// unit_7100556340 keeps linking.

namespace gf {

GfWaveBattleObjective::Condition::Condition(unsigned short id, unsigned short count) : m_count(count), m_enemyId(id) {
    unsigned char* items = GfDataBdat::getFP(BDAT_MP_DropItem_Mission);
    unsigned char* collection = GfDataBdat::getFP(BDAT_ITM_CollectionList);
    int item = Bdat::getValCheck(items, "CollectionItemID", id, 2);
    int name = Bdat::getValCheck(collection, "Name", static_cast<unsigned short>(item), 2);
    m_text = Bdat::getMSText(GfBdatMsg::getFpCollection(), static_cast<unsigned short>(name));
}

GfWaveBattleObjective::Condition::~Condition() {}

GfWaveBattleDefense::GfWaveBattleDefense(unsigned int id)
    : m_objId(GfBdatMP::sys()->fn_7100238910(id)),
      m_objType(GfBdatMP::sys()->fn_7100238920(id)),
      m_resourceId(GfBdatMP::sys()->fn_7100238930(id)),
      m_hate(GfBdatMP::sys()->fn_7100238950(id)),
      m_objHp(GfBdatMP::sys()->fn_7100238940(id)),
      m_colliderShape(GfBdatMP::sys()->fn_7100238960(id)),
      m_colliderId(GfBdatMP::sys()->fn_7100238970(id)),
      m_colliderOffset(GfBdatMP::sys()->fn_7100238980(id), GfBdatMP::sys()->fn_7100238990(id),
                       GfBdatMP::sys()->fn_71002389A0(id)) {}

GfWaveBattleDefense::~GfWaveBattleDefense() {}

// The objective's constructor (fn_7100555FE0) is in lane tw2's wip: 112 words, 4 bytes long; the original loads the
// collection id once in the item loop's header, before the case compares, where ours loads it in each case.

}  // namespace gf
