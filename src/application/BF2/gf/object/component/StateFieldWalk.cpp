#include "classes/gf/GfStateBase.h"
#include "classes/gf/enemy/StateBattleBase.h"
#include "classes/gf/enemy/StateBattleActionBase.h"
#include "classes/gf/enemy/StateBattle.h"
#include "classes/gf/enemy/StateFieldHome.h"
#include "classes/gf/enemy/StateFieldSquadMember.h"
#include "classes/btl/BattleCharacter.h"
#include "classes/gmk/AGmkBase.h"
#include "classes/gf/GfComBehaviorEnemy.h"
#include "classes/gf/enemy/StateFieldWalk.h"
#include "classes/gf/enemy/StateFieldAreaWalk.h"
#include "classes/gf/enemy/StateFieldBlade.h"
#include "classes/gf/enemy/StateFieldSpawn.h"
#include "classes/gf/GfObj.h"
#include "classes/btl/CharacterManager.h"
#include "classes/fw/UpdatableObject.h"
#include "classes/gf/GfComBehaviorEnemy.h"
#include "classes/gf/GfComPropertyEnemy.h"
#include "gf/MsgObjectNotifyAsmCallback.h"
#include "fw/Message.h"
#include "fw/UpdateInfo.h"
#include "classes/gf/GfComAsm.h"
#include "classes/gmk/GmkRouteNavi.h"
#include "classes/gmk/GmkRoute.h"
#include "classes/gf/GfFieldLocalSteer.h"
#include "fw/Transform.h"
#include "gf/GfObjAcc.h"
#include "gf/GfFieldPitchRollController.h"
#include "classes/gmk/GmkRoutedEnemy.h"
#include "classes/gf/GfObjSetupEnemy.h"
#include "classes/gf/GfObjManager.h"
#include "classes/gf/GfDataBdat.h"
#include "plugin/Bdat.h"
#include "anm/QsTransform.h"
#include "classes/gf/GfComTransform.h"
#include <math.h>
#include <string.h>
#include "gf/FileStaticVec3.h"   // Switch 2: these units construct its two constants

namespace gf {
namespace enemy {

// the command each route point action (StateFieldWalk::m_pointAction) plays there, none for 0, 1 and 6 (lbl_7100B65D78;
// the name is not the original's)
__attribute__((used)) static const char* s_routePointCmdNames[7] = {nullptr, nullptr, "C_uniqueA", "C_uniqueB", "C_specialA_00", "C_specialB_00", nullptr};

void StateFieldWalk::enter(GfComBehaviorEnemy* owner, ai::State*) {
    unsigned char* fp = GfDataBdat::getFP(BDAT_FLD_ENActMove);
    GfObjSetupEnemy* setup =
        mm::mtl::rttiCast<GfObjSetupEnemy>(GfObjManager::getObjInfo(owner->getObj()->m_handle)->m_setup);
    m_actMoveAtr = Bdat::getValCheck(fp, "actMove_Atr", setup->m_actMoveId, 1);
    bool idle = false;
    gmk::AGmkBase* gmk = owner->getBindedGmkInst();
    gmk::GmkRoute* route = static_cast<gmk::GmkRoute*>(gmk);
    if (gmk != nullptr && gmk->getGmkType() == 1 && !route->isClosed() && (route->getData()->m_flags & 8)) {
        pad_19 = true;
        if (gmk::GmkRouteNavi* navi = owner->m_field.getGmkRouteNavi()) {
            idle = static_cast<gmk::GmkRoutedEnemy*>(gmk)->isPopPointRouteEnd(*navi);
        }
    }
    Bdat::uVal interval;
    interval.ulong = Bdat::getValCheck(GfDataBdat::getFP(BDAT_FLD_wildcardData), 0, 0x34, 8);
    m_speedInterval = interval.real;
    int slope = 1;
    if (m_actMoveAtr & 0x20) {
        float pitch = owner->m_field.m_pitchRoll.pad_28;
        if (pitch > 0.08726646f) {
            slope = 3;
        }
        if (pitch < -0.17453292f) {
            slope = 2;
        }
    }
    if (m_slope != slope) {
        m_slope = slope;
        switch (slope) {
        case 1: {
            GfBehaviorEnemyField::MoveSpeed speed =
                static_cast<GfBehaviorEnemyField::MoveSpeed>((m_stateID & ~1u) == 10 ? 2 : 1);
            owner->m_field.applyFieldMoveSpeed(speed, *owner);
            break;
        }
        case 2:
            owner->m_field.applyFieldMoveSpeed(static_cast<STATE_ID>(9), *owner);
            break;
        case 3:
            owner->m_field.applyFieldMoveSpeed(static_cast<STATE_ID>(11), *owner);
            break;
        }
    }
    m_seq = idle ? &StateFieldWalk::seqIdleInfinit : &StateFieldWalk::seqInitGoalPos;
}

void StateFieldWalk::seqIdleInfinit(GfComBehaviorEnemy&, const fw::UpdateInfo& info) { m_execCmd.update(info.m_deltaTime); }

void StateFieldWalk::seqInitGoalPos(GfComBehaviorEnemy& owner, const fw::UpdateInfo&) {
    if (gmk::GmkRouteNavi* navi = owner.m_field.getGmkRouteNavi()) {
        const mm::Vec3& pos = owner.getTransform().position;
        validateGmkRouteNaviConsideringGfLocalSteer(*navi, owner.m_field.m_localSteer, pos);
        gmk::GmkRouteNavi::UpdateInfo naviInfo;
        naviInfo.m_pos.x = pos.x;
        naviInfo.m_pos.y = pos.y;
        naviInfo.m_pos.z = pos.z;
        navi->update(naviInfo);
        owner.m_field.m_goalPos = navi->m_targetPos;
    }
    if (owner.m_field.isArrivedToGoal()) {
        m_execCmd.create(TFieldExecCmd<GfComAsm>::CreateInfo(owner.getObj()->m_handle, "C_move"));
        m_seq = &StateFieldWalk::seqUpdateMove;
    } else {
        owner.execTurnCmdToGoal();
        m_seq = &StateFieldWalk::seqWaitTurnEnd;
    }
}

void StateFieldWalk::leave(GfComBehaviorEnemy* owner, ai::State*) { owner->m_waitBattleInWalk = false; }

void StateFieldWalk::update(GfComBehaviorEnemy* owner, const fw::UpdateInfo& info) {
    if (owner->isStateCondMatch(static_cast<STATE_ID>(14))) {
        requestState(14);
        return;
    }
    if (gmk::GmkRouteNavi* navi = owner->m_field.getGmkRouteNavi()) {
        m_pointIndx = navi->m_nextPointIndx;
    }
    if (m_seq) {
        (this->*m_seq)(*owner, info);
    }
    int slope = 1;
    if (m_actMoveAtr & 0x20) {
        float pitch = owner->m_field.m_pitchRoll.pad_28;
        if (pitch > 0.08726646f) {
            slope = 3;
        }
        if (pitch < -0.17453292f) {
            slope = 2;
        }
    }
    if (m_slope != slope) {
        m_slope = slope;
        switch (slope) {
        case 1:
            owner->m_field.applyFieldMoveSpeed(
                static_cast<GfBehaviorEnemyField::MoveSpeed>((m_stateID & ~1u) == 10 ? 2 : 1), *owner);
            break;
        case 2:
            owner->m_field.applyFieldMoveSpeed(static_cast<STATE_ID>(9), *owner);
            break;
        case 3:
            owner->m_field.applyFieldMoveSpeed(static_cast<STATE_ID>(11), *owner);
            break;
        }
    }
    gmk::GmkRouteNavi* navi = owner->m_field.getGmkRouteNavi();
    if (navi != nullptr && navi->m_acc.m_gmk != nullptr && m_actMoveAtr == 0) {
        m_speedTimer += info.m_deltaTime;
        if (m_speedInterval <= m_speedTimer) {
            m_speedTimer = 0.0f;
            owner->m_field.applyFieldMoveSpeed(
                static_cast<GfBehaviorEnemyField::MoveSpeed>((owner->getNextFieldStateId() & ~1u) == 10 ? 2 : 1), *owner);
        }
    }
}

void StateFieldWalk::pollToShiftLandingSeq(GfComBehaviorEnemy& owner, const fw::UpdateInfo&) {
    if (owner.m_owner->getComponent<GfComAsm>(gf::GFCOM_SLOT_ANIM) == nullptr || !owner.isFly()) {
        return;
    }
    gmk::GmkRouteNavi* navi = owner.m_field.getGmkRouteNavi();
    if (navi == nullptr || m_pointAction != 6 || navi->m_acc.m_gmk == nullptr) {
        return;
    }
    mm::Vec3 pointPos;
    if (!static_cast<gmk::GmkRoute*>(navi->m_acc.m_gmk)->getRoutePointPos(pointPos, m_pointIndx)) {
        return;
    }
    owner.m_field.m_goalPos = pointPos;
    if (navi->isArrived(pointPos, owner.getTransform().position)) {
        m_execCmd.create(TFieldExecCmd<GfComAsm>::CreateInfo(owner.getObj()->m_handle, "C_idle"));
        m_seq = &StateFieldWalk::seqWaitToIdle;
        owner.m_waitBattleInWalk = true;
    }
}

void StateFieldWalk::seqWaitToIdle(GfComBehaviorEnemy& owner, const fw::UpdateInfo& info) {
    m_execCmd.update(info.m_deltaTime);
    if (m_execCmd.m_done) {
        m_execCmd.create(TFieldExecCmd<GfComAsm>::CreateInfo(owner.getObj()->m_handle, "C_specialA_00"));
        m_seq = &StateFieldWalk::seqMoveToBeginLanding;
        owner.m_field.m_pitchRoll.pad_30 = true;
        owner.m_field.m_moveSpeed.setSpeedKmph(owner.m_field.m_moveSpeed.m_speedMin, 0.0f);
    }
}

void StateFieldWalk::seqWaitTurnEnd(GfComBehaviorEnemy& owner, const fw::UpdateInfo&) {
    if (owner.m_turnCmd.m_turnEnd) {
        m_execCmd.create(TFieldExecCmd<GfComAsm>::CreateInfo(owner.getObj()->m_handle, "C_move"));
        m_seq = &StateFieldWalk::seqUpdateMove;
        owner.m_field.applyFieldMoveSpeed(static_cast<GfBehaviorEnemyField::MoveSpeed>(0),
                                          static_cast<GfBehaviorEnemyField::MoveSpeed>((m_stateID & ~1u) == 10 ? 2 : 1),
                                          owner);
    }
}

void StateFieldWalk::seqWaitToIdleAtRoutePoint(GfComBehaviorEnemy& owner, const fw::UpdateInfo& info) {
    m_execCmd.update(info.m_deltaTime);
    if (m_execCmd.m_done) {
        if (m_hasPointRotY) {
            owner.execTurnCmdAccurately(m_pointRotY);
        }
        m_seq = &StateFieldWalk::seqWaitTurnEndAtRoutePoint;
    }
}

void StateFieldWalk::seqWaitTurnEndAtRoutePoint(GfComBehaviorEnemy& owner, const fw::UpdateInfo&) {
    if (owner.m_turnCmd.m_turnEnd) {
        if (m_pointAction != 1 && s_routePointCmdNames[m_pointAction] != nullptr) {
            m_execCmd.create(
                TFieldExecCmd<GfComAsm>::CreateInfo(owner.getObj()->m_handle, s_routePointCmdNames[m_pointAction]));
        }
        m_idleTime = 0.0f;
        m_seq = &StateFieldWalk::seqPlayMotAtRoutePoint;
    }
}

void StateFieldWalk::seqWaitSpecialEndAtRoutePoint(GfComBehaviorEnemy& owner, const fw::UpdateInfo& info) {
    // actions 4 and 5 (C_specialA_00, C_specialB_00) move the enemy by the motion
    auto isSpecial = [this]() { return m_pointAction == 4 || m_pointAction == 5; };
    if (isSpecial()) {
        owner.extractLoco();
    }
    m_execCmd.update(info.m_deltaTime);
    if (m_execCmd.m_done) {
        if (isSpecial()) {
            m_seq = &StateFieldWalk::seqWaitSyncLoco;
        } else {
            owner.execTurnCmdToGoal();
            m_seq = &StateFieldWalk::seqWaitTurnEnd;
        }
    }
}

void StateFieldWalk::seqWaitSyncLoco(GfComBehaviorEnemy& owner, const fw::UpdateInfo&) {
    owner.extractLoco();
    GfObjAcc acc(owner.getObj()->m_handle);
    if (GfObj* obj = acc.getObj()) {
        if (GfComAsm* com = obj->getComponent<GfComAsm>(gf::GFCOM_SLOT_ANIM)) {
            const char* name = com->getStateName(static_cast<AnimLayer>(0));
            if (name == nullptr || strcmp(name, "S_idle") != 0) {
                return;
            }
            if (gmk::GmkRouteNavi* navi = owner.m_field.getGmkRouteNavi()) {
                navi->updateNextPos();
            }
        }
    }
    owner.execTurnCmdToGoal();
    m_seq = &StateFieldWalk::seqWaitTurnEnd;
}

void StateFieldWalk::seqLandingIdle(GfComBehaviorEnemy& owner, const fw::UpdateInfo& info) {
    m_idleTime += info.m_deltaTime;
    if (!owner.m_reqChangeBattleAfterIdle && m_idleTime < pad_94) {
        return;
    }
    m_execCmd.create(TFieldExecCmd<GfComAsm>::CreateInfo(owner.getObj()->m_handle, "C_specialA_02"));
    m_seq = &StateFieldWalk::seqWaitTakeOffEnd;
}

void StateFieldWalk::seqWaitTakeOffEnd(GfComBehaviorEnemy& owner, const fw::UpdateInfo& info) {
    m_execCmd.update(info.m_deltaTime);
    if (!m_execCmd.m_done) {
        return;
    }
    fw::UpdatableObject* obj = owner.m_owner;
    GfComAsm* com = obj->getComponent<GfComAsm>(gf::GFCOM_SLOT_ANIM);
    const char* name = com->getStateName(static_cast<AnimLayer>(0));
    if (name != nullptr && strcmp("S_specialA_02", name) != 0) {
        gmk::GmkRouteNavi* navi = owner.m_field.getGmkRouteNavi();
        if (navi != nullptr && navi->m_acc.m_gmk != nullptr) {
            gmk::GmkRouteNavi::InitResult result;
            navi->init(result, navi->m_nextPointIndx, 0.0f);
            owner.m_field.m_goalPos = result.m_pos;
            m_execCmd.create(TFieldExecCmd<GfComAsm>::CreateInfo(owner.getObj()->m_handle, "C_move"));
            m_seq = &StateFieldWalk::seqUpdateMove;
            owner.m_field.m_pitchRoll.pad_30 = false;
            owner.m_waitBattleInWalk = false;
            owner.m_field.applyFieldMoveSpeed(static_cast<GfBehaviorEnemyField::MoveSpeed>(0),
                                              static_cast<GfBehaviorEnemyField::MoveSpeed>((m_stateID & ~1u) == 10 ? 2 : 1),
                                              owner);
            m_pointAction = 0;
            return;
        }
    }
    // the take-off motion still plays: the enemy moves by its locomotion
    GfComTransform* transform = obj->getComponent<GfComTransform>(gf::GFCOM_SLOT_TRANSFORM);
    const anm::QsTransform* loco = com->getLocomotion();
    float speed = com->getSpeed(static_cast<AnimLayer>(0));
    mm::Vec3 move = speed * transform->getRotation().rotate(mm::Vec3(loco->m_translation.x, loco->m_translation.y, loco->m_translation.z));
    transform->setPosition(transform->getPosition() + move);
}

bool StateFieldWalk::isCondMatch(const GfComBehaviorEnemy& owner) {
    gmk::AGmkBase* gmk = owner.getBindedGmkInst();
    if (gmk == nullptr) {
        return false;
    }
    return static_cast<unsigned int>(gmk->getGmkType()) < 2;
}

}  // namespace enemy
}  // namespace gf
