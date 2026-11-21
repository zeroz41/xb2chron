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
#ifdef XC2_SW2
#include "gf/FileStaticVec3.h"   // Switch 2: these units construct its two constants
#endif

namespace gf {
namespace npc {

inline bool StateIdle::isExecEndScheduleCondMatched(GfComBehaviorNpc& owner, ai::State* state) const {
    if (state == nullptr) {
        return false;
    }
    if (state->m_stateID == 6) {
        gmk::AGmkBase* gmk = owner.getBindedGmkInst();
        if (gmk != nullptr &&
            Bdat::getValCheckU8(gmk->getBindedBdatFp(), "NpcTurn", gmk->m_createInfo.m_bdatId) == 3) {
            return false;
        }
    }
    return true;
}

StateTalk::StateTalk() : m_seq(nullptr), m_fromIdle(false) {}

void StateTalk::enter(GfComBehaviorNpc* owner, ai::State* prev) {
    if (prev != nullptr) {
        m_fromIdle = prev->m_stateID == 0;
    }
    if (GfComAsm* com = owner->getComAsm()) {
        com->execCmd("C_walkend", static_cast<AnimLayer>(0));
    }
    if (gmk::AGmkBase* gmk = owner->getBindedGmkInst()) {
        int eventId = owner->m_bdatInfo.m_talkEventId;
        GF_OBJ_HANDLE* handle = static_cast<GfObj*>(owner->m_owner)->m_handle;
        GfSetupPfTalk talk;
        talk.m_eventId = eventId;
        talk.m_handle = handle;
        talk.pad_10 = 0;
        talk.m_npcTurn = static_cast<unsigned char>(
            Bdat::getValCheck(gmk->getBindedBdatFp(), "NpcTurn", gmk->m_createInfo.m_bdatId, 1));
        if (talk.m_npcTurn == 0) {
            execEndSchedule(*owner);
        }
        GfPlayFactory::createTalk(talk);
    }
    setCollideNpcMob(false);
    owner->init(false);
    m_seq = &StateTalk::seqWaitTalkEnd;
}

void StateTalk::setCollideNpcMob(bool collide) {
    setCollideNpcMob(GfGameParty::getHandleDriver(0, PTPOS(0)), collide);
    setCollideNpcMob(GfGameParty::getHandleBlade(0, -1), collide);
    setCollideNpcMob(GfGameParty::getHandleDriver(1, PTPOS(0)), collide);
    setCollideNpcMob(GfGameParty::getHandleBlade(1, -1), collide);
    setCollideNpcMob(GfGameParty::getHandleDriver(2, PTPOS(0)), collide);
    setCollideNpcMob(GfGameParty::getHandleBlade(2, -1), collide);
}

void StateTalk::seqWaitTalkEnd(GfComBehaviorNpc& owner, const fw::UpdateInfo& info) {
    m_execCmd.update(info.m_deltaTime);
    if (owner.pad_100) {
        return;
    }
    if (owner.m_turnCmd.m_info.handle != reinterpret_cast<GF_OBJ_HANDLE*>(-1) && owner.m_turnCmd.m_info.pad_c >= 0.0f &&
        owner.m_turnCmd.m_info.pad_c <= 3.14159274f && owner.m_turnCmd.m_info.pad_10 >= 0.0f &&
        owner.m_turnCmd.m_info.pad_10 <= 3.14159274f && owner.m_turnCmd.m_info.pad_14 > 0.0f &&
        !owner.m_turnCmd.pad_6c) {
        return;
    }
    if (owner.m_bdatInfo.isIconTalkBonus()) {
        owner.m_bdatInfo.setTalkBonusFlag();
        unsigned int zone = GfGameManager::getMapZoneID();
        // the talk bonus's BDAT row (sheet 0x7b) by the zone's development level (the name is not the original's)
        const unsigned int bonusRows[] = {0x46, 0x2E, 0x2F, 0x30, 0x31, 0x32};
        unsigned int level = GfDataDevelop::getLevel(zone);
        unsigned int row = bonusRows[level];
        unsigned short point = Bdat::getValCheck(GfDataBdat::getFP(BDAT_FLD_wildcardData), 1, row, 2);
        if (point != 0) {
            if (Bdat::getValCheckU8(GfDataBdat::getFP(BDAT_FLD_maplist), "zone", GfGameManager::getMapID()) != 0) {
                SCOM_ADD_DEVELOP::create(zone, point);
            } else {
                for (unsigned int i = 1; i <= 8; ++i) {
                    if (GfDataMap::isArcadiaDestroy() && i == 6) {
                        continue;
                    }
                    SCOM_ADD_DEVELOP::create(i, point);
                }
            }
        }
        SCOM_ACHIEV_INC::addTotalCount(0x17, 1);
        SCOM_ACHIEV_INC::create(0x17, 1, 0);
    }
    if (m_fromIdle) {
        if (gmk::AGmkBase* gmk = owner.getBindedGmkInst()) {
            mm::Mat44 mtx;
            gmk->getMatrix(mtx, true);
            owner.execTurnCmd(atan2f(mtx.m[2][0], mtx.m[2][2]), 1.0f, 0.000001f, 0.0f);
        }
        m_seq = &StateTalk::seqWaitTurnEnd;
    } else {
        requestState(0);
    }
}

inline void StateTalk::leave(GfComBehaviorNpc* owner, ai::State*) {
    setCollideNpcMob(true);
    if (m_fromIdle && &StateTalk::seqWaitTalkEnd == m_seq) {
        if (gmk::AGmkBase* gmk = owner->getBindedGmkInst()) {
            mm::Mat44 mtx;
            gmk->getMatrix(mtx, true);
            owner->execTurnCmd(atan2f(mtx.m[2][0], mtx.m[2][2]), 1.0f, 0.000001f, 0.0f);
        }
    }
}

inline void StateTalk::update(GfComBehaviorNpc* owner, const fw::UpdateInfo& info) {
    if (m_seq) {
        (this->*m_seq)(*owner, info);
    }
}

void StateTalk::seqWaitTurnEnd(GfComBehaviorNpc& owner, const fw::UpdateInfo&) {
    if (owner.m_turnCmd.pad_6c) {
        requestState(0);
    }
}

void StateTalk::setCollideNpcMob(GF_OBJ_HANDLE* handle, bool collide) {
    GfObj* obj = GfObjAcc(handle).getObj();
    if (obj == nullptr) {
        return;
    }
    const GfComCollider* collider = obj->getComponent<GfComCollider>(gf::GFCOM_SLOT_COLLIDER);
    if (collider == nullptr) {
        return;
    }
    for (fw::ColiObject* const& coli : collider->m_coliObjects) {
        if (coli != nullptr) {
            if (collide) {
                unsigned int flag = coli->getHitMaterialFlag() | 0x40000;
                coli->setHitMaterialFlag(flag);
            } else {
                unsigned int flag = coli->getHitMaterialFlag() & ~0x40000;
                coli->setHitMaterialFlag(flag);
            }
        }
    }
}

StateTalk::~StateTalk() {}

const char* StateTalk::getName() const { return "StateTalk"; }

void StateTalk::onEnter(void* owner, ai::State* prev) { enter(static_cast<GfComBehaviorNpc*>(owner), prev); }

void StateTalk::onLeave(void* owner, ai::State* next) { leave(static_cast<GfComBehaviorNpc*>(owner), next); }

void StateTalk::onStep(void* owner, const void* arg) {
    update(static_cast<GfComBehaviorNpc*>(owner), *static_cast<const fw::UpdateInfo*>(arg));
}

}  // namespace npc
}  // namespace gf
