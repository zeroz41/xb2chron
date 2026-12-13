#include "mm/Vec3.h"
#include "classes/fw/UpdatableObject.h"
#include "classes/gf/pc/GfPropertyField.h"
#include "classes/gf/GfComPropertyPc.h"
#include "classes/gf/GfGameManager.h"
#include "classes/gf/pc/TaskFieldIdle.h"
#include "classes/gf/pc/TaskFieldIdleTurn.h"
#include "gf/GfObjUtil.h"
#include "classes/fw/ComponentObject.h"
#include "classes/gf/GfObj.h"
#include "classes/gf/pc/BlackBoardField.h"
#include "gf/pc/AgentUtilField.h"
#include "classes/ai/TaskNode.h"

namespace gf { namespace pc {

bool TaskFieldIdle::testCondition(const BlackBoardField&) {
    return true;
}

void TaskFieldIdle::update(BlackBoardField& bb) {
    GfComPropertyPc* property = bb.m_property;
    AgentUtilField::setIdleInput(*property);
    if (property->m_field.m_statusFlags & 4) {
        bb.m_flags &= ~8;
    }
}

}}  // namespace gf::pc
