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
#include "classes/gf/GfBehaviorEnemyField.h"
#include "classes/gf/GfComAsm.h"
#include "classes/gf/SCOM_DESTROY_GAME_OBJ.h"
#include "classes/gf/GfFieldLocalSteer.h"
#include "gf/GfObjAcc.h"
#include "classes/gf/GfMountManager.h"
#include "classes/gf/DataParamAcc.h"
#include "classes/gf/GfBdatRsc.h"
#include "gf/SDataEnemy.h"
#include "classes/mm/mtl/PtrSingleton.h"
#include "classes/gmk/GmkRouteNavi.h"
#include "classes/gmk/GmkSalvageLocator.h"
#include "classes/gf/GfGameManager.h"
#include "classes/gf/GfObjManager.h"
#include "classes/gf/GfObjSetupEnemy.h"
#include "fw/Transform.h"
#include "fw/ColiCheck.h"
#include "ml/MTRand.h"

namespace gf {

extern template bool TFieldExecCmd<GfComAsm>::execCmd(GfComAsm& com, const char* name) const;

}

namespace gf {
namespace enemy {

void StateFieldBlade::seqWaitIdle(GfComBehaviorEnemy&, const fw::UpdateInfo& info) {
    m_execCmd.update(info.m_deltaTime);
    if (m_execCmd.m_done && m_execCmd.m_executed) {
        m_seq = &StateFieldBlade::seqIdle;
    }
}

void StateFieldBlade::leave(GfComBehaviorEnemy*, ai::State*) {}

void StateFieldBlade::update(GfComBehaviorEnemy* owner, const fw::UpdateInfo& info) {
    if (owner->isStateCondMatch(static_cast<STATE_ID>(1)) && owner->m_field.isArrivedToGoal()) {
    }
    if (m_seq) {
        (this->*m_seq)(*owner, info);
    }
}

// the position of the driver the blade is mounted to; false while it has no valid transform (inline, no symbol;
// the name is not the original's)
static inline bool getDriverPos(const GfComBehaviorEnemy& owner, mm::Vec3& pos) {
    GfObjAcc driver(GfMountManager::getHandle(static_cast<GfObj*>(owner.m_owner)->m_handle, static_cast<GFATTACH>(0), static_cast<OPTMNT>(2)));
    if (!driver.isValidTransform()) {
        return false;
    }
    pos = driver.getWorldTransform().position;
    return true;
}

void StateFieldBlade::seqIdle(GfComBehaviorEnemy& owner, const fw::UpdateInfo&) {
    mm::Vec3 driverPos;
    {
        GfObjAcc driver(GfMountManager::getHandle(static_cast<GfObj*>(owner.m_owner)->m_handle, static_cast<GFATTACH>(0), static_cast<OPTMNT>(2)));
        if (!driver.isValidTransform()) {
            return;
        }
        driverPos = driver.getWorldTransform().position;
    }
    mm::Vec3 diff = driverPos - owner.getTransform().position;
    float distSq = diff.x * diff.x + diff.y * diff.y + diff.z * diff.z;
    float radius;
    {
        DataParamAcc acc(static_cast<GfObj*>(owner.m_owner)->m_handle);
        const SDataEnemy* data = acc.getSDataEnemy();
        radius = mm::mtl::PtrSingleton<GfBdatRsc>::sys()->getRscEnEnRadius(data->m_rscId);
    }
    float range = radius + 4.0f;
    if (distSq < range * range) {
        return;
    }
    owner.m_field.m_goalPos = driverPos;
    owner.m_field.applyFieldMoveSpeed(static_cast<GfBehaviorEnemyField::MoveSpeed>(1), owner);
    m_execCmd.create(TFieldExecCmd<GfComAsm>::CreateInfo(static_cast<GfObj*>(owner.m_owner)->m_handle, "C_move"));
    m_seq = &StateFieldBlade::seqMoveToDriver;
}

void StateFieldBlade::seqMoveToDriver(GfComBehaviorEnemy& owner, const fw::UpdateInfo& info) {
    m_execCmd.update(info.m_deltaTime);
    if (!m_execCmd.m_done) {
        return;
    }
    const float dt = info.m_deltaTime;
    owner.m_field.moveToGoal(dt);
    mm::Vec3 driverPos;
    if (getDriverPos(owner, driverPos)) {
        owner.m_field.m_goalPos = driverPos;
        mm::Vec3 diff = driverPos - owner.getTransform().position;
        float distSq = diff.x * diff.x + diff.y * diff.y + diff.z * diff.z;
        float radius;
        {
            DataParamAcc acc(static_cast<GfObj*>(owner.m_owner)->m_handle);
            const SDataEnemy* data = acc.getSDataEnemy();
            radius = mm::mtl::PtrSingleton<GfBdatRsc>::sys()->getRscEnEnRadius(data->m_rscId);
        }
        float range = radius + 1.0f;
        if (range * range < distSq) {
            return;
        }
    }
    owner.m_field.applyFieldMoveSpeed(static_cast<GfBehaviorEnemyField::MoveSpeed>(0), owner);
    m_execCmd.create(TFieldExecCmd<GfComAsm>::CreateInfo(static_cast<GfObj*>(owner.m_owner)->m_handle, "C_walkend"));
    m_seq = &StateFieldBlade::seqWaitIdle;
}

}}
