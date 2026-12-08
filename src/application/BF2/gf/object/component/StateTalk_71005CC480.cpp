#include "classes/gf/GfComBehaviorNpc.h"
#include "classes/gf/npc/StateApproachPc.h"
#include "classes/gf/npc/StateIdle.h"
#include "classes/gf/npc/StateTalk.h"
#include "classes/gmk/AGmkBase.h"
#include "gf/GfSetupPfTalk.h"
#include "classes/gf/TFieldExecCmd.h"
#include "classes/gf/GfComBehaviorNpc.h"
#include "classes/gf/npc/StateApproachPc.h"
#include "classes/gf/npc/StateIdle.h"
#include "classes/gf/npc/StateTalk.h"
#include "classes/gf/GfComAsm.h"
#include "classes/gf/GfComCollider.h"
#include "classes/gf/GfDataBdat.h"
#include "classes/gf/GfGameManager.h"
#include "classes/gf/GfGameParty.h"
#include "classes/gf/GfObj.h"
#include "classes/gf/GfObjManager.h"
#include "classes/gf/GfObjSetupNpc.h"
#include "classes/gf/SCOM_ACHIEV_INC.h"
#include "classes/gf/SCOM_ADD_DEVELOP.h"
#include "classes/fw/ColiObject.h"
#include "classes/gmk/AGmkBase.h"
#include "gf/GfDataDevelop.h"
#include "gf/GfDataMap.h"
#include "gf/GfExecSchedule.h"
#include "gf/GfObjAcc.h"
#include "gf/GfObjInfo.h"
#include "gf/GfPlayFactory.h"
#include "gf/GfSetupPfTalk.h"
#include "fw/Transform.h"
#include "fw/UpdateInfo.h"
#include "mm/Mat44.h"
#include "mm/mtl/FixStr.h"
#include "mm/mtl/RTTI.h"
#include "plugin/Bdat.h"
#include <math.h>
#include <string.h>

namespace gf {
namespace npc {

void StateIdle::applyInitStateName(GfComBehaviorNpc& owner) {
    GfComAsm* com = owner.getComAsm();
    const char* stateName = com != nullptr ? com->getStateName(static_cast<AnimLayer>(0)) : nullptr;
    GfObjSetupNpc* setup = nullptr;
    if (GFOBJ_INFO* info = GfObjManager::getObjInfo(static_cast<GfObj*>(owner.m_owner)->m_handle)) {
        setup = static_cast<GfObjSetupNpc*>(info->m_setup);
        if (setup != nullptr) {
            if (setup->m_type == info->m_obj->m_type && info->m_obj->m_type == 6) {
                setup = mm::mtl::rttiCast<GfObjSetupNpc>(info->m_setup);
            } else {
                setup = nullptr;
            }
        }
    }
    if (stateName != nullptr) {
        if (strstr(stateName, "S_schedule_") != nullptr) {
            mm::mtl::FixStr<32> schedule(stateName);
            if (schedule.m_str[schedule.m_nLen - 1] != '2') {
                schedule.m_str[schedule.m_nLen - 1] = setup->m_stateName.m_str[setup->m_stateName.m_nLen - 1];
                if (strcmp(schedule.m_str, setup->m_stateName.m_str) == 0) {
                    return;
                }
            }
        } else if (strcmp(stateName, setup->m_stateName.m_str) == 0) {
            return;
        }
    }
    if (m_endSchedule) {
        execEndSchedule(owner);
    }
    if (stateName == nullptr || strcmp(setup->m_stateName.m_str, stateName) != 0) {
        mm::mtl::FixStr<32> cmd(setup->m_stateName);
        cmd[0] = 'C';
        m_execCmd.create(TFieldExecCmd<GfComAsm>::CreateInfo(static_cast<GfObj*>(owner.m_owner)->m_handle, cmd.m_str));
    }
}

void StateIdle::enter(GfComBehaviorNpc* owner, ai::State* prev) {
    m_endSchedule = isExecEndScheduleCondMatched(*owner, prev);
    if (owner->m_turnCmd.m_turnEnd) {
        applyInitStateName(*owner);
        m_seq = &StateIdle::seqCheckNextState;
    } else {
        m_seq = &StateIdle::seqWaitTurnEnd;
    }
}

void StateIdle::seqCheckNextState(GfComBehaviorNpc& owner, const fw::UpdateInfo& info) {
    if (m_execCmd.m_info.handle != reinterpret_cast<GF_OBJ_HANDLE*>(-1) && m_execCmd.m_info.cmdName.m_nLen != 0) {
        m_execCmd.update(info.m_deltaTime);
        if (!m_execCmd.m_done) {
            return;
        }
        if (m_execCmd.m_executed) {
            owner.init(false);
        }
    }
    int next = owner.getNexStateId();
    if (next != -1) {
        requestState(next);
    }
}

void StateIdle::seqWaitTurnEnd(GfComBehaviorNpc& owner, const fw::UpdateInfo&) {
    if (owner.m_turnCmd.m_turnEnd) {
        applyInitStateName(owner);
        m_seq = &StateIdle::seqCheckNextState;
    }
}

void StateIdle::leave(GfComBehaviorNpc* owner, ai::State* next) {
    if (next == nullptr || m_stateID == next->m_stateID) {
        return;
    }
    if (isExecEndScheduleCondMatched(*owner, next)) {
        execEndSchedule(*owner);
    }
}

void StateIdle::update(GfComBehaviorNpc* owner, const fw::UpdateInfo& info) {
    if (m_seq) {
        (this->*m_seq)(*owner, info);
    }
}

}}
