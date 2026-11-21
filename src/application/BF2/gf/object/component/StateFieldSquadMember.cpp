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
#include "classes/gf/GfComPropertyEnemy.h"
#include "gf/MsgObjectNotifyAsmCallback.h"
#include "fw/Message.h"
#include "fw/UpdateInfo.h"
#include "classes/gf/enemy/StateFieldIdle.h"
#include "classes/gf/GfComAsm.h"
#include "classes/gf/GfObjManager.h"
#include "classes/gf/GfObjSetupEnemy.h"
#include "gf/GfObjAcc.h"
#include "classes/fw/Camera.h"
#include "btl/siren_battle_manager.h"
#include "ml/MTRand.h"
#include "math.h"
#include "classes/gf/GfDataBdat.h"
#include "plugin/Bdat.h"
#include "gf/GfObjInfo.h"
#include <string.h>
#ifdef XC2_SW2
#include "gf/FileStaticVec3.h"   // Switch 2: these units construct its two constants
#endif

namespace gf {
namespace enemy {

StateFieldSquadMember::StateFieldSquadMember() : m_seq(nullptr), pad_60(false), pad_64(0) {}

void StateFieldSquadMember::seqUpdateIdle(GfComBehaviorEnemy& owner, const fw::UpdateInfo& info) {
    m_execCmd.update(info.m_deltaTime);
    if (m_execCmd.m_done) {
        mm::Vec3 pos;
        float rotY;
        if (owner.m_field.m_squadNavi.getPosRotY(pos, rotY)) {
            owner.execTurnCmd(rotY);
            m_seq = &StateFieldSquadMember::seqWaitTurnEnd;
        }
    }
}

void StateFieldSquadMember::update(GfComBehaviorEnemy* owner, const fw::UpdateInfo& info) {
    pad_60 = pad_64 < 0.1f;
    if (m_seq) {
        (this->*m_seq)(*owner, info);
    }
    gmk::GmkSquadNavi& navi = owner->m_field.m_squadNavi;
    if (!navi.isInSquad()) {
        return;
    }
    if (navi.m_index == 0) {
        requestState(1);
        return;
    }
    gmk::GmkSquadNavi::UpdateInfo naviInfo;
    naviInfo.m_pos = owner->getTransform().position;
    navi.update(naviInfo);
    mm::Vec3 pos;
    float rotY;
    if (!navi.getPosRotY(pos, rotY)) {
        return;
    }
    owner->m_field.m_goalPos = pos;
    const mm::Vec3& cur = owner->getTransform().position;
    float dx = pos.x - cur.x;
    float dz = pos.z - cur.z;
    pad_64 = sqrtf(dx * dx + dz * dz);
    if (!pad_60) {
        owner->m_field.applyFieldMoveSpeed(
            static_cast<GfBehaviorEnemyField::MoveSpeed>(pad_64 < 0.5f ? 0 : (pad_64 < 1.0f ? 1 : 2)), *owner);
    }
}

void StateFieldSquadMember::seqWaitTurnEnd(GfComBehaviorEnemy& owner, const fw::UpdateInfo&) {
    if (owner.m_turnCmd.pad_6c) {
        if (pad_60) {
            owner.m_field.applyFieldMoveSpeed(static_cast<GfBehaviorEnemyField::MoveSpeed>(0), owner);
        }
        m_execCmd.create(TFieldExecCmd<GfComAsm>::CreateInfo(static_cast<GfObj*>(owner.m_owner)->m_handle,
                                                             pad_60 ? "C_idle" : "C_move"));
        m_seq = pad_60 ? &StateFieldSquadMember::seqUpdateIdle : &StateFieldSquadMember::seqUpdateMove;
    }
}

void StateFieldSquadMember::seqUpdateMove(GfComBehaviorEnemy& owner, const fw::UpdateInfo& info) {
    m_execCmd.update(info.m_deltaTime);
    if (!m_execCmd.m_done) {
        return;
    }
    if (pad_60) {
        mm::Vec3 pos;
        float rotY;
        if (owner.m_field.m_squadNavi.getPosRotY(pos, rotY)) {
            owner.execTurnCmd(rotY);
            m_seq = &StateFieldSquadMember::seqWaitTurnEnd;
            return;
        }
    }
    owner.execTurnCmdToGoal();
    if (owner.m_turnCmd.pad_6c) {
        owner.m_field.moveToGoal(info.m_deltaTime);
    } else {
        m_seq = &StateFieldSquadMember::seqWaitTurnEnd;
    }
}

bool StateFieldSquadMember::isCondMatch(const GfComBehaviorEnemy& owner) {
    bool result = false;
    if (owner.m_field.m_squadNavi.isInSquad()) {
        if (owner.m_field.m_squadNavi.m_index != 0) {
            result = true;
        }
    }
    return result;
}

StateFieldSquadMember::~StateFieldSquadMember() {}

const char* StateFieldSquadMember::getName() const { return "StateFieldSquadMember"; }

void StateFieldSquadMember::onEnter(void* owner, ai::State*) {
    m_execCmd.create(TFieldExecCmd<GfComAsm>::CreateInfo(
        static_cast<GfObj*>(static_cast<GfComBehaviorEnemy*>(owner)->m_owner)->m_handle, "C_idle"));
    m_seq = &StateFieldSquadMember::seqUpdateIdle;
}

void StateFieldSquadMember::onLeave(void*, ai::State*) {}

void StateFieldSquadMember::onStep(void* owner, const void* arg) {
    update(static_cast<GfComBehaviorEnemy*>(owner), *static_cast<const fw::UpdateInfo*>(arg));
}

}  // namespace enemy
}  // namespace gf
