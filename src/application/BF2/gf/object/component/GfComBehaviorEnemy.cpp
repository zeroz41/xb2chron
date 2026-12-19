#include "gf/FileStaticVec3.h"
#include "classes/fw/IColiEventListener.h"
#include "classes/gf/GfComBehaviorEnemy.h"
#include "classes/gf/GfFieldEnemySensor.h"
#include "classes/gf/GfObjSetupEnemy.h"
#include "classes/gf/TFieldExecCmd.h"
#include "classes/gf/GfComBehaviorEnemy.h"
#include "classes/gf/enemy/StateBattle.h"
#include "classes/gf/enemy/StateFieldIdle.h"
#include "classes/gf/enemy/StateFieldSpawn.h"
#include "classes/gf/enemy/StateFieldAreaWalk.h"
#include "classes/gf/enemy/StateFieldWalk.h"
#include "classes/gf/enemy/StateFieldHome.h"
#include "classes/gf/enemy/StateFieldSquadMember.h"
#include "classes/gf/enemy/StateFieldBlade.h"
#include "classes/gf/GfComBehaviorEnemy/Listener.h"
#include "classes/gf/GfObj.h"
#include "classes/gf/GfComTransform.h"
#include "classes/fw/ReferenceFrame.h"
#include "classes/gf/DataParamAcc.h"
#include "gf/SDataEnemy.h"
#include "classes/gmk/AGmkBase.h"
#include "fw/UpdateInfo.h"
#include "classes/fw/ColiObject.h"
#include "classes/gf/GfObjManager.h"
#include "classes/gf/GfObjSetupEnemy.h"
#include "classes/gf/GfDataBdat.h"
#include "classes/gf/GfBdatRsc.h"
#include "classes/gf/GfMenuObjTargetInfo.h"
#include "classes/gf/GfMenuCallContext.h"
#include "gf/GfObjInfo.h"
#include "plugin/Bdat.h"
#include "classes/gf/FootStepPlugin.h"
#include "classes/gf/GfAllocator.h"
#include "classes/gmk/GmkBattleLock.h"
#include "classes/gmk/GmkRoutedEnemy.h"
#include "classes/gf/GfStateBase.h"
#include "gf/MsgObjectNotifyAsmCallback.h"
#include "gf/CallBackCache.h"
#include "gf/GfParamEnemyReflection.h"
#include "gf/GfObjAcc.h"
#include "classes/gf/GfComCollider.h"
#include "classes/fw/ColiMoveObject.h"
#include "classes/gf/GfFieldLocalSteer.h"
#include "classes/gf/GfFieldLocalSteer/TIsTargetNotSameSquad.h"
#include "classes/gmk/GmkEnemy.h"
#include "classes/navi/NvmshAcObj.h"
#include "gf/GfMenuBdat.h"
#include "gf/GfGameUtil.h"
#include "math.h"
#include "mm/Math.h"
#include "classes/fw/Camera.h"
#include "btl/siren_battle_manager.h"
#include "classes/gmk/GmkSet.h"
#include "classes/gmk/IGmkList.h"
#include "classes/btl/CharacterManager.h"
#include "classes/btl/BattleCharacter.h"
#include "classes/btl/CharacterParameter.h"
#include "gf/GfObjUtil.h"
#include "mm/mtl/Delegate.h"
#include "gf/MsgPcGetLookPoint.h"
#include "gf/MsgObjectDamage.h"
#include "gf/MsgObjectGetVelocity.h"
#include "gf/MsgUnk_100003A.h"
#include "gf/MsgObjectNotifyDead.h"
#include "gf/MsgUnk_1000044.h"
#include "classes/fw/NaviManager.h"
#include "classes/fw/ParamManager.h"
#include "classes/fw/ParamList.h"
#include "classes/gf/GfComPropertyEnemy.h"
#include "classes/gf/GfGameManager.h"
#include "classes/gf/GfComAsm.h"
#include "classes/gf/GfComProperty.h"
#include "classes/gf/GfGameObj.h"
#include "classes/gf/SCOM_DESTROY_GAME_OBJ.h"
#include "classes/gmk/GmkSalvageLocator.h"
#include "btl/Utility.h"
#include "gf/GfTargetProperty.h"
#include "gf/MsgDebugActivateComponentWindow.h"
#include <string.h>

namespace gf {

mm::mtl::RTTI GfComBehaviorEnemy::m_rtti("GfComBehaviorEnemy", &GfComBehavior::m_rtti, nullptr);

void GfFieldEnemySensor::createBy_CHR_EnArrange() {
    unsigned char* fp = GfDataBdat::getFP(BDAT_CHR_EnArrange);
    int id = m_info.m_enArrangeId;
    if (m_detects & 1) {
        int range = Bdat::getValCheckU16(fp, "SearchRange", id);
        if (range != 0) {
            m_rangeSq = range * range;
            float angle = Bdat::getValCheckU16(fp, "SearchAngle", id) * 0.0174532924f;
            m_cosHalfAngle = cosf(angle * 0.5f);
        }
    }
    if (m_detects & 2) {
        int radius = Bdat::getValCheckU8(fp, "SearchRadius", id);
        if (radius != 0) {
            m_radiusSq = radius * radius;
        }
    }
}

fw::ColiMoveObject* GfBehaviorEnemyField::getColiObject() const {
    GfObjAcc acc(m_info.m_handle);
    GfObj* obj = acc.getObj();
    if (obj != nullptr) {
        const GfComCollider* collider = obj->getComponent<GfComCollider>(gf::GFCOM_SLOT_COLLIDER);
        if (collider != nullptr) {
            fw::ColiObject* coli = collider->m_coliObjects[0];
            if (coli != nullptr) {
                return coli->getRTTI()->isKindOf(&fw::ColiMoveObject::m_rtti) ? static_cast<fw::ColiMoveObject*>(coli)
                                                                             : nullptr;
            }
        }
    }
    return nullptr;
}

gmk::GmkRouteNavi* GfBehaviorEnemyField::getGmkRouteNavi() const {
    gmk::AGmkBase* gmk = gmk::getBindedGmkInst(m_info.m_handle);
    if (gmk != nullptr && gmk->getGmkType() == gmk::GmkRoutedEnemy::TYPE) {
        return static_cast<gmk::GmkRoutedEnemy*>(gmk)->findRouteNavi(m_info.m_handle);
    }
    return nullptr;
}

void GfBehaviorEnemyField::dispose() {
    m_pitchRoll.dispose();
    m_localSteer.dispose();
    m_moveSpeed.dispose();
    m_sensor.dispose();
    m_squadNavi.dispose();
    fw::NaviManager::sys()->releaseObject(m_navObj);
    m_navObj = nullptr;
    m_info.m_owner = nullptr;
    m_info.m_handle = reinterpret_cast<GF_OBJ_HANDLE*>(-1);
    m_info.m_radius = 1.0f;
    m_info.m_height = 2.0f;
    m_info.m_actType = 0;
}

namespace {
// an enemy's setup when its object's info holds one of its own kind (5), as gf_game_obj's _gfgob::getEnemySetup
// (inline; the name is not the original's)
inline GfObjSetupEnemy* getEnemySetup(GF_OBJ_HANDLE* handle) {
    GFOBJ_INFO* info = GfObjManager::getObjInfo(handle);
    if (info != nullptr && info->m_setup != nullptr && info->m_setup->m_type == info->m_obj->m_type &&
        info->m_obj->m_type == 5) {
        return mm::mtl::rttiCast<GfObjSetupEnemy>(info->m_setup);
    }
    return nullptr;
}
}  // namespace

void GfBehaviorEnemyField::createSquadNavi() {
    m_squadNavi.dispose();
    gmk::AGmkBase* gmk = gmk::getBindedGmkInst(m_info.m_handle);
    if (gmk == nullptr) {
        return;
    }
    gmk::GmkSquadNavi::CreateInfo info;
    switch (gmk->getGmkType()) {
    case gmk::GmkEnemy::TYPE:
        info.m_squad = static_cast<gmk::GmkEnemy*>(gmk)->m_insts.m_squad;
        break;
    case gmk::GmkRoutedEnemy::TYPE:
        info.m_squad = static_cast<gmk::GmkRoutedEnemy*>(gmk)->m_insts.m_squad;
        break;
    default:
        break;
    }
    info.m_handle = m_info.m_handle;
    // the setup is looked up but not used
    GfObjSetupEnemy* setup = getEnemySetup(m_info.m_handle);
    (void)setup;
    if (info.m_squad != nullptr && info.m_handle != reinterpret_cast<GF_OBJ_HANDLE*>(-1)) {
        m_squadNavi.create(info);
    }
}

void GfBehaviorEnemyField::update(float dt) {
    if (m_info.m_owner == nullptr || m_info.m_handle == reinterpret_cast<GF_OBJ_HANDLE*>(-1)) {
        return;
    }
    m_velocity.z = 0.0f;
    m_velocity.x = 0.0f;
    fw::ColiMoveObject* coli = getColiObject();
    if (coli != nullptr && !coli->testAttribute(fw::ColiAtrr(0)) && coli->m_followType != 0 && m_useGravity) {
        m_velocity.y += dt * -9.8f;
    } else {
        m_velocity.y = 0.0f;
    }
    m_turnSpeed = 0.0f;
    updateNaviMeshObj(dt);
    m_sensor.update(m_info.m_handle, *m_info.m_owner);
    m_moveSpeed.update(dt);
    GfFieldLocalSteer::UpdateInfo info;
    info.m_goalPos = m_goalPos;
    info.m_deltaTime = dt;
    m_localSteer.update(info);
    if (m_elapsedTimer < m_elapsedTimerLimit) {
        m_elapsedTimer += dt;
    }
    GfObjAcc acc(m_info.m_handle);
    GfObj* obj = acc.getObj();
    if (obj == nullptr) {
        return;
    }
    const GfComPropertyEnemy* property = obj->getComponent<GfComPropertyEnemy>(gf::GFCOM_SLOT_PROPERTY);
    float water = 0.0f;
    bool inWater = property->getWaterHeight(water);
    float chest = property->getChestHeight();
    if (!GfGameManager::isControlFree() || acc.isEnemyBlade()) {
        m_outOfHabitat = false;
        return;
    }
    DataParamAcc param(m_info.m_handle);
    switch (param.getSDataEnemy()->m_actType) {
    case 0:
        m_outOfHabitat = inWater;
        break;
    case 1:
        m_outOfHabitat = !inWater;
        if (water < chest) {
            m_useGravity = true;
        } else {
            m_useGravity = false;
            m_velocity.y = (water - chest) * 0.1f;
        }
        break;
    case 2:
        m_outOfHabitat = inWater && chest < water;
        break;
    }
}

// inline: the original has no symbol for it and inlines it in updateNaviMeshObj, moveToGoal and
// GfComBehaviorEnemy::execTurnCmdToGoal (getMoveVec, else the goal minus the owner's position, then the isZero
// tests and the estimate)
inline void GfBehaviorEnemyField::getMoveDir(mm::Vec3& dir) const {
    if (!getMoveVec(dir, m_navObj)) {
        dir = m_goalPos - m_info.m_owner->getTransform().position;
        if (m_info.m_actType != 3) {
            dir.y = 0.0f;
        }
    }
    dir.normalize();
}

void GfBehaviorEnemyField::updateNaviMeshObj(float dt) {
    if (m_navObj != nullptr && (m_navObj->m_flags & 2) && m_moveSpeed.m_handle != reinterpret_cast<GF_OBJ_HANDLE*>(-1) &&
        !isArrivedToGoal()) {
        const mm::Vec3& pos = m_info.m_owner->getTransform().position;
        m_navObj->setBeginPos(pos);
        m_navObj->setEndPos(m_goalPos);
        float speed = m_moveSpeed.m_speed * 0.2777778f;
        m_navObj->setMoveSpd(speed * dt);
        mm::Vec3 dir;
        getMoveDir(dir);
    }
}

bool GfBehaviorEnemyField::isArrivedToGoal() const {
    if (m_localSteer.isTimeOutCollide()) {
        return true;
    }
    const mm::Vec3& pos = m_info.m_owner->getTransform().position;
    float dy = m_goalPos.y - pos.y;
    if (m_info.m_height < dy) {
        return false;
    }
    float dx = m_goalPos.x - pos.x;
    float dz = m_goalPos.z - pos.z;
    if (m_info.m_actType != 3) {
        dy = 0.0f;
    }
    float dist = dx * dx + dy * dy + dz * dz;
    return !(m_info.m_radius * m_info.m_radius < dist);
}

void GfBehaviorEnemyField::moveToGoal(float) {
    float speed = m_moveSpeed.m_speed * 0.2777778f;
    GfObjSetup* setup = GfObjManager::getObjInfo(m_info.m_handle)->m_setup;
    const GfObjSetupEnemy* enemy =
        setup->getRTTI()->isKindOf(&GfObjSetupEnemy::m_rtti) ? static_cast<GfObjSetupEnemy*>(setup) : nullptr;
    float scale = enemy->m_initialScale.x;
    {
        mm::Vec3 dir;
        getMoveDir(dir);
        m_velocity += dir * speed * scale;
        // dir lives until the steer's apply (the original keeps the normalized dir's store)
        if (m_localSteer.m_info.m_handle != reinterpret_cast<GF_OBJ_HANDLE*>(-1)) {
            m_localSteer.apply(m_velocity, m_velocity);
        }
    }
    if (getColiObject() != nullptr) {
        float goal = atan2f(m_velocity.x, m_velocity.z);
        GfObjAcc acc(m_info.m_handle);
        float cur = 0.0f;
        if (acc.isValidTransform()) {
            mm::Vec3 front = acc.getWorldTransform().rotation.rotate(mm::Vec3::unitZ);
            front.y = 0.0f;
            if (!front.isZero()) {
                front.normalizeEst();
                cur = atan2f(front.x, front.z);
            }
        }
        float diff = mm::normalizeRadian(goal - cur);
        float step = diff * 0.1f;
        m_turnSpeed = step;
        if (m_dirLine < fabsf(diff) && fabsf(diff) <= m_dirCurve) {
            float half = mm::normalizeRadian(cur + step - goal) * 0.5f;
            mm::Quat rot(0.0f, sinf(half), 0.0f, cosf(half));
            m_velocity = rot.rotate(m_velocity);
        }
    }
}

void GfBehaviorEnemyField::applyLinearVelocityAndRotY(float dt) {
    if (!(dt <= 1e-6f)) {
        if (fw::ColiMoveObject* coli = getColiObject()) {
            if (m_velocity.y < 0.0f) {
                mm::mtl::IntrusivePtr<fw::ParamList> list = fw::ParamManager::sys()->m_paramLists[8];
                if (const FallParam* param = list->getAdapter(0).get<FallParam>()) {
                    float limit = -(param->pad_4 - 0.1f);
                    if (m_velocity.y * dt < limit) {
                        m_velocity.y = limit / dt;
                    }
                }
            }
            coli->setDir(m_velocity * dt);
        }
        GfObjAcc acc(m_info.m_handle);
        if (GfObj* obj = acc.getObj()) {
            GfComTransform* transform = obj->getComponent<GfComTransform>(gf::GFCOM_SLOT_TRANSFORM);
            mm::Quat& q = transform->getFrame()->getWorldTransformForWrite().rotation;
            float half = m_turnSpeed * 0.5f;
            float s = ::sinf(half);
            float c = ::cosf(half);
            float x = s * q.z + c * q.x;
            float y = s * q.w + c * q.y;
            q.z = -(s * q.x) + c * q.z;
            q.w = c * q.w - s * q.y;
            q.x = x;
            q.y = y;
        }
    }
}

void GfBehaviorEnemyField::applyFieldMoveSpeed(enemy::STATE_ID state, GfComBehaviorEnemy& owner) {
    applyFieldMoveSpeed(getFieldMoveSpeedType(state), owner);
}

void GfBehaviorEnemyField::applyFieldMoveSpeed(MoveSpeed speed, GfComBehaviorEnemy& owner) {
    MoveSpeed current = MoveSpeed(0);
    if (owner.m_turnCmd.m_turnEnd) {
        current = getFieldMoveSpeedType(owner.getStateId());
    }
    applyFieldMoveSpeed(current, speed, owner);
}

void GfBehaviorEnemyField::applyFieldMoveSpeed(MoveSpeed from, MoveSpeed to, GfComBehaviorEnemy&) {
    float speed = getWalkSpeed();
    switch (to) {
    case 0:
        speed = m_moveSpeed.m_speedMin;
        break;
    case 1:
        speed = getWalkSpeed();
        break;
    case 2:
        speed = getRunSpeed();
        break;
    }
    const EnemeyMoveParam* param = getEnemeyMoveParam(m_fldEneParam);
    float rate;
    switch (from) {
    case 0:
        rate = to == 1 ? param->pad_0 : param->pad_8;
        break;
    case 1:
        rate = to == 0 ? param->pad_10 : param->pad_4;
        break;
    case 2:
        rate = to == 0 ? param->pad_14 : param->pad_c;
        break;
    default:
        rate = 0.0f;
        break;
    }
    m_moveSpeed.setSpeedKmph(speed, rate);
}

bool GfComBehaviorEnemy::recieveMessage(fw::MessageObject* sender, fw::Message& msg) {
    switch (msg.m_id) {
    case MsgDebugActivateComponentWindow::ID:
        break;
    case MsgPcGetLookPoint::ID:
        if (fw::ReferenceFrame* frame = pad_138.get()) {
            static_cast<MsgPcGetLookPoint&>(msg).m_point = frame->getWorldTransform().position;
            static_cast<MsgPcGetLookPoint&>(msg).m_found = true;
        }
        return true;
    case MsgObjectNotifyDamage::ID:
        procMsgObjectNotifyDamage(sender, static_cast<MsgObjectNotifyDamage&>(msg));
        break;
    case MsgObjectNotifyDead::ID:
        procMsgObjectNotifyDead(sender, static_cast<MsgObjectNotifyDead&>(msg));
        break;
    case MsgUnk_1000044::ID:
        if (sender != nullptr) {
            m_triggeredBattle = true;
            MsgObjectDamage damage(1, 0);
            damage.m_isBattleTrigger = true;
            sender->sendMessage(getObj(), damage);
        }
        return true;
    case MsgObjectGetVelocity::ID:
        static_cast<MsgObjectGetVelocity&>(msg).m_velocity = pad_54d0;
        break;
    default:
        return false;
    }
    return true;
}

GfComBehaviorEnemy::GfComBehaviorEnemy()
    : m_hfsm(fw::Allocator::getProcAllocator()), m_buildingFsm(true), m_menuContext(nullptr), m_field(nullptr),
      m_undulator(nullptr), m_fieldDmg(nullptr), m_inBattleLock(false), m_waitBattleInWalk(false),
      m_reqChangeBattleAfterIdle(false), m_reqChangeBattle(false), m_triggeredBattle(false), m_standbyWork(nullptr),
      m_waveBattleSet(false), m_popToField(false) {}

GfComBehaviorEnemy::~GfComBehaviorEnemy() {
    if (m_inBattleLock) {
        m_inBattleLock = false;
        if (m_field.m_sensor.m_gmkAcc.isValid()) {
            static_cast<gmk::GmkBattleLock*>(m_field.m_sensor.m_gmkAcc.m_gmk)->m_enemyCount--;
        }
    }
    cleanup();
}

void GfComBehaviorEnemy::cleanup() {
    m_field.dispose();
    disposeFsm();
    disposeMenuObj();
    m_pluginManager.cleanup();
    pad_138 = nullptr;
}

GfBehaviorEnemyField::~GfBehaviorEnemyField() {
    dispose();
}

// GfComBehavior's own empty virtuals (its table is emitted here: changeLayer is its key function)
const fw::Transform& GfComBehaviorEnemy::getTransformToSearchPlayer() const {
    if (pad_138.get() != nullptr) {
        return pad_138.get()->getWorldTransform();
    }
    return getTransform();
}

fw::ColiMoveObject* GfComBehaviorEnemy::getColiObject() const {
    const GfComCollider* collider = m_owner->getComponent<GfComCollider>(gf::GFCOM_SLOT_COLLIDER);
    if (collider != nullptr) {
        fw::ColiObject* coli = collider->m_coliObjects[0];
        if (coli != nullptr) {
            return coli->getRTTI()->isKindOf(&fw::ColiMoveObject::m_rtti) ? static_cast<fw::ColiMoveObject*>(coli)
                                                                         : nullptr;
        }
    }
    return nullptr;
}

void GfComBehavior::changeLayer(unsigned int, unsigned int) {}

void GfComBehavior::procAnimCallback(GfComAsm*, const CallBackCache&) {}

gmk::AGmkBase* GfComBehaviorEnemy::getBindedGmkInst() const {
    return gmk::getBindedGmkInst(getObj()->m_handle);
}

const fw::Transform& GfComBehaviorEnemy::getTransform() const {
    GfComTransform* transform = getObj()->getComponent<GfComTransform>(gf::GFCOM_SLOT_TRANSFORM);
    return transform->getFrame()->getWorldTransform();
}

bool GfComBehaviorEnemy::isFly() const {
    DataParamAcc acc(getObj()->m_handle);
    return acc.getSDataEnemy()->m_actType == 3;
}

bool GfComBehaviorEnemy::isWater() const {
    DataParamAcc acc(getObj()->m_handle);
    return acc.getSDataEnemy()->m_actType == 1;
}

void GfComBehaviorEnemy::createFsm() {
    if (!m_buildingFsm) {
        m_buildingFsm = true;
        m_hfsm.cleanup();
    }
    m_hfsm.beginSetup(this, 16, 3);
    m_hfsm.registerState<enemy::StateBattle>(0, -1);
    m_hfsm.registerState<enemy::StateFieldIdle>(1, -1);
    m_hfsm.registerState<enemy::StateFieldIdle>(2, -1);
    m_hfsm.registerState<enemy::StateFieldIdle>(3, -1);
    m_hfsm.registerState<enemy::StateFieldIdle>(4, -1);
    m_hfsm.registerState<enemy::StateFieldIdle>(5, -1);
    m_hfsm.registerState<enemy::StateFieldSpawn>(6, -1);
    m_hfsm.registerState<enemy::StateFieldSpawn>(7, -1);
    m_hfsm.registerState<enemy::StateFieldAreaWalk>(8, -1);
    m_hfsm.registerState<enemy::StateFieldWalk>(9, -1);
    m_hfsm.registerState<enemy::StateFieldAreaWalk>(10, -1);
    m_hfsm.registerState<enemy::StateFieldWalk>(11, -1);
    m_hfsm.registerState<enemy::StateFieldHome>(13, -1);
    m_hfsm.registerState<enemy::StateFieldSquadMember>(14, -1);
    m_hfsm.registerState<enemy::StateFieldBlade>(15, -1);
    m_hfsm.endSetup();
    m_buildingFsm = false;
}

void GfComBehaviorEnemy::createMenuObj() {
    disposeMenuObj();
    m_menuContext = GfMenuCallContext::create();
    GfMenuObjTargetInfo::OpenEnemyParam param;
    MenuOffset& offset = param.m_offset;
    param.m_obj = getObj()->m_handle;
    int offsetId = GfGameUtil::getUiOffsetId(param.m_obj);
    offset.m_bone = nullptr;
    offset.m_offset = mm::Vec3::zero;
    GfMenuBdat::getMenuOffset(offsetId, offset);
    GfMenuObjTargetInfo::openEnemy(m_menuContext, param);
}

float GfComBehaviorEnemy::getCollisionRadius() const {
    const GfComCollider* collider = m_owner->getComponent<GfComCollider>(gf::GFCOM_SLOT_COLLIDER);
    mm::Vec3 min;
    mm::Vec3 max;
    if (collider->m_coliObjects[0]->getAABB(min, max)) {
        return (max - min).length() * 0.5f;
    }
    return 0.0f;
}

void GfFieldEnemySensor::enter(const fw::IColiEventListener::EnterInfo& info) {
    if (m_coli == info.m_self) {
        m_coliHit = true;
    } else if (m_coli2 == info.m_self) {
        m_coli2Hit = true;
    }
}

void GfFieldEnemySensor::leave(const fw::IColiEventListener::LeaveInfo& info) {
    if (m_coli == info.m_self) {
        m_coliHit = false;
    } else if (m_coli2 == info.m_self) {
        m_coli2Hit = false;
    }
}

enemy::STATE_ID GfComBehaviorEnemy::getStateId() const {
    if (m_hfsm.m_pState != nullptr) {
        return static_cast<enemy::STATE_ID>(m_hfsm.m_pState->m_stateID);
    }
    return static_cast<enemy::STATE_ID>(-1);
}

bool GfComBehaviorEnemy::isFlyInsect() const {
    if (!isFly()) {
        return false;
    }
    unsigned char* fp = GfDataBdat::getFP(BDAT_FLD_ENActMove);
    GfObjSetupEnemy* setup = mm::mtl::rttiCast<GfObjSetupEnemy>(GfObjManager::getObjInfo(getObj()->m_handle)->m_setup);
    if (setup->m_actMoveId == 0) {
        return false;
    }
    return Bdat::getValCheck(fp, "actMove_Atr", setup->m_actMoveId, 1) & 1;
}

bool GfComBehaviorEnemy::isFlyCircle() const {
    if (!isFly()) {
        return false;
    }
    unsigned char* fp = GfDataBdat::getFP(BDAT_FLD_ENActMove);
    GfObjSetupEnemy* setup = mm::mtl::rttiCast<GfObjSetupEnemy>(GfObjManager::getObjInfo(getObj()->m_handle)->m_setup);
    if (setup->m_actMoveId == 0) {
        return false;
    }
    return (Bdat::getValCheck(fp, "actMove_Atr", setup->m_actMoveId, 1) >> 1) & 1;
}

unsigned int GfComBehaviorEnemy::getBdatId_CHR_EnArrange() const {
    GfObjSetupEnemy* setup = mm::mtl::rttiCast<GfObjSetupEnemy>(GfObjManager::getObjInfo(getObj()->m_handle)->m_setup);
    return setup->m_enArrangeId;
}

bool GfComBehaviorEnemy::getGmkBattleLockInfo(int& setId, int& lockId) const {
    gmk::AGmkBase* gmk = gmk::getBindedGmkInst(getObj()->m_handle);
    if (gmk == nullptr) {
        return false;
    }
    setId = static_cast<const gmk::GmkSet*>(gmk->m_list->getCreateInfo().m_param)->m_createInfo.m_bdatId;
    unsigned char* fp = gmk->getBindedBdatFp();
    if (fp == nullptr) {
        return false;
    }
    lockId = Bdat::getValCheckU16(fp, "battlelockname", gmk->m_createInfo.m_bdatId) - 1;
    return true;
}

void GfComBehaviorEnemy::disposeMenuObj() {
    if (m_menuContext != nullptr) {
        GfMenuObjTargetInfo::close(m_menuContext);
        if (m_menuContext != nullptr) {
            m_menuContext->release();
            m_menuContext = nullptr;
        }
    }
}

void GfComBehaviorEnemy::createBehField() {
    m_field.dispose();
    GF_OBJ_HANDLE* handle = getObj()->m_handle;
    const GfObjSetupEnemy* setup = getEnemySetup(handle);
    GfBehaviorEnemyField::CreateInfo info;
    info.m_owner = this;
    info.m_handle = getObj()->m_handle;
    {
        const GfComCollider* collider = m_owner->getComponent<GfComCollider>(gf::GFCOM_SLOT_COLLIDER);
        mm::Vec3 min;
        mm::Vec3 max;
        float radius;
        float height;
        if (collider->m_coliObjects[0]->getAABB(min, max)) {
            float dx = max.x - min.x;
            float dz = max.z - min.z;
            radius = ::sqrtf(dx * dx + dz * dz) * 0.5f;
            height = max.y - min.y;
        } else {
            radius = mm::mtl::PtrSingleton<GfBdatRsc>::sys()->getRscEnCharColli(setup->m_bdatId);
            height = radius + radius;
        }
        info.m_radius = radius;
        info.m_height = height;
    }
    if (info.m_radius < 1.0f) {
        info.m_radius = 1.0f;
    }
    if (info.m_height < 2.0f) {
        info.m_height = 2.0f;
    }
    {
        DataParamAcc acc(getObj()->m_handle);
        info.m_actType = acc.getSDataEnemy()->m_actType;
    }
    m_field.create(info);
    m_field.m_elapsedTimerLimit = setup->pad_ac;
    m_field.m_elapsedTimer = 0.0f;
}

bool GfComBehaviorEnemy::isStateCondMatch(enemy::STATE_ID state) const {
    switch (state) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        return true;
    case 8:
        return enemy::StateFieldAreaWalk::isCondMatch(*this);
    case 9:
        return enemy::StateFieldWalk::isCondMatch(*this);
    case 10:
        return enemy::StateFieldAreaWalk::isCondMatch(*this);
    case 11:
        return enemy::StateFieldWalk::isCondMatch(*this);
    case 13:
        return enemy::StateFieldHome::isCondMatch(*this);
    case 14:
        return enemy::StateFieldSquadMember::isCondMatch(*this);
    case 6:
    case 7:
    case 12:
    case 15:
        return false;
    default:
        return false;
    }
}

void GfComBehaviorEnemy::moveProc(mm::Vec3& dir) {
    const GfComCollider* collider = m_owner->getComponent<GfComCollider>(gf::GFCOM_SLOT_COLLIDER);
    if (collider != nullptr) {
        fw::ColiObject* coli = collider->m_coliObjects[0];
        if (coli != nullptr) {
            coli->setDir(dir);
        }
    }
}

void GfComBehaviorEnemy::rotProc(float rotY) {
    GfComTransform* transform = getObj()->getComponent<GfComTransform>(gf::GFCOM_SLOT_TRANSFORM);
    mm::Quat& q = transform->getFrame()->getWorldTransformForWrite().rotation;
    float half = rotY * 0.5f;
    float s = ::sinf(half);
    float c = ::cosf(half);
    float x = s * q.z + c * q.x;
    float y = s * q.w + c * q.y;
    q.z = -(s * q.x) + c * q.z;
    q.w = c * q.w - s * q.y;
    q.x = x;
    q.y = y;
}

void GfComBehaviorEnemy::execTurnCmd(float rotY) {
    getTransform();
    TFieldExecCmdTurn<GfComAsm>::CreateInfo info;
    info.handle = getObj()->m_handle;
    info.m_angle = m_field.m_localSteer.getCurAngle() + rotY;
    info.m_dirCurve = m_field.m_dirCurve;
    m_turnCmd.create(info);
    if (!m_turnCmd.m_turnEnd) {
        m_field.m_moveSpeed.setSpeedKmph(m_field.m_moveSpeed.m_speedMin, 0.0f);
    }
}

void GfComBehaviorEnemy::execTurnCmd(float rotY, float speed, float threshold, float delay) {
    TFieldExecCmdTurn<GfComAsm>::CreateInfo info;
    info.handle = getObj()->m_handle;
    info.m_angle = m_field.m_localSteer.getCurAngle() + rotY;
    info.m_dirCurve = threshold;
    info.pad_14 = speed;
    info.pad_18 = delay;
    m_turnCmd.create(info);
    if (!m_turnCmd.m_turnEnd) {
        m_field.m_moveSpeed.setSpeedKmph(m_field.m_moveSpeed.m_speedMin, 0.0f);
    }
}

void GfComBehaviorEnemy::execTurnCmdAccurately(float rotY) {
    getTransform();
    TFieldExecCmdTurn<GfComAsm>::CreateInfo info;
    info.handle = getObj()->m_handle;
    info.m_angle = m_field.m_localSteer.getCurAngle() + rotY;
    info.m_dirCurve = 0.0f;
    m_turnCmd.create(info);
    if (!m_turnCmd.m_turnEnd) {
        m_field.m_moveSpeed.setSpeedKmph(m_field.m_moveSpeed.m_speedMin, 0.0f);
    }
}

void GfComBehaviorEnemy::execTurnCmdToGoal() {
    mm::Vec3 dir;
    m_field.getMoveDir(dir);
    dir.y = 0.0f;
    dir.normalize();
    execTurnCmd(::atan2f(dir.x, dir.z));
}

GfComAsm* GfObj::fn_7100594A50() const {
    return getComponent<GfComAsm>(GFCOM_SLOT_ANIM);
}

bool GfComBehaviorEnemy::isOtherMemberHome() const {
    return isOtherMemberHome<gmk::GmkEnemy>() || isOtherMemberHome<gmk::GmkRoutedEnemy>();
}

template <typename T>
bool GfComBehaviorEnemy::isOtherMemberHome() const {
    if (!m_field.m_partyFlag) {
        return false;
    }
    gmk::AGmkBase* gmk = gmk::getBindedGmkInst(getObj()->m_handle);
    if (gmk == nullptr || gmk->getGmkType() != T::TYPE) {
        return false;
    }
    const T* members = static_cast<const T*>(gmk);
    GF_OBJ_HANDLE* ownHandle = getObj()->m_handle;
    unsigned int num = members->getGobInstNum();
    for (unsigned int i = 0; i < num; i++) {
        GF_OBJ_HANDLE* handle = members->getGobInst(i);
        if (ownHandle == handle) {
            continue;
        }
        GfObjAcc acc(handle);
        GfObj* obj = acc.getObj();
        if (obj == nullptr) {
            continue;
        }
        const GfComBehaviorEnemy* behavior = obj->getComponent<GfComBehaviorEnemy>(gf::GFCOM_SLOT_BEHAVIOR);
        if (behavior != nullptr && behavior->getStateId() == 13) {
            return true;
        }
    }
    return false;
}

void GfComBehaviorEnemy::updateField(const fw::UpdateInfo& info) {
    m_field.update(info.m_deltaTime);
    GfObjAcc acc(getObj()->m_handle);
    if (acc.isEnemyBlade()) {
        GF_OBJ_HANDLE* driverHandle = btl::CharacterManager::sys()
                                          ->GetCharacterConst(getObj()->m_handle)
                                          ->GetCharacterParameterConst(true)
                                          ->m_driverHandle;
        const btl::BattleCharacter* driver = btl::CharacterManager::sys()->GetCharacterConst(driverHandle);
        if (driver != nullptr && driver->IsBattle()) {
            setStateId(static_cast<enemy::STATE_ID>(0));
        }
    }
    if (getStateId() != 13 && m_field.m_outOfHabitat) {
        m_hfsm.setState(13);
    }
}

void GfComBehaviorEnemy::updateInvincible() {
    bool invincible;
    bool target;
    {
        DataParamAcc acc(getObj()->m_handle);
        if (!acc.isEnbaleTarget()) {
            target = false;
            invincible = true;
        } else {
            switch (getStateId()) {
            case 6:
            case 7:
            case 13:
                target = false;
                invincible = true;
                break;
            default: {
                gmk::AGmkBase* gmk = gmk::getBindedGmkInst(getObj()->m_handle);
                if (gmk == nullptr) {
                    target = true;
                    invincible = false;
                    break;
                }
                switch (gmk->getGmkType()) {
                case gmk::GmkEnemy::TYPE: {
                    int lockId = m_field.m_sensor.m_info.m_lockId;
                    int lockIndex = m_field.m_sensor.m_info.m_lockIndex;
                    if (lockId >= 0 && lockIndex >= 0 && !m_waveBattleSet) {
                        target = true;
                        invincible = true;
                    } else {
                        invincible = static_cast<gmk::GmkEnemy*>(gmk)->m_insts.m_bdatInfo.isInvincibleCondMatched();
                        target = !invincible;
                    }
                    break;
                }
                case gmk::GmkRoutedEnemy::TYPE:
                    invincible = static_cast<gmk::GmkRoutedEnemy*>(gmk)->m_insts.m_bdatInfo.isInvincibleCondMatched();
                    target = !invincible;
                    break;
                default:
                    target = true;
                    invincible = false;
                    break;
                }
                break;
            }
            }
        }
    }
    GfObj* obj = getObj();
    if (target) {
        obj->m_attribute |= 4;
    } else {
        obj->m_attribute &= ~4;
    }
    m_field.m_isTargetable = target;
    GfObjUtil::setInvincible(getObj()->m_handle, invincible, false);
}

void GfComBehaviorEnemy::setStateId(enemy::STATE_ID state) {
    if (state == 0) {
        m_reqChangeBattleAfterIdle = false;
        m_reqChangeBattle = false;
        m_battleDelayTimer = 0.0f;
        m_field.m_pitchRoll.pad_30 = true;
        m_field.m_pitchRoll.pad_31 = true;
        GfObjSetupEnemy* setup =
            mm::mtl::rttiCast<GfObjSetupEnemy>(GfObjManager::getObjInfo(getObj()->m_handle)->m_setup);
        btl::SirenBattleManager* siren = btl::SirenBattleManager::sys();
        if (siren->m_params[0].m_arrangeID != setup->m_enArrangeId &&
            siren->m_params[1].m_arrangeID != setup->m_enArrangeId) {
            getObj()->m_attribute |= 4;
            GfObjUtil::setInvincible(getObj()->m_handle, false, false);
        }
        if (m_field.m_partyFlag) {
            reqChangeBattleToOtherMember<gmk::GmkEnemy>();
            reqChangeBattleToOtherMember<gmk::GmkRoutedEnemy>();
        }
    }
    m_hfsm.setState(state);
}

template <typename T>
void GfComBehaviorEnemy::reqChangeBattleToOtherMember() const {
    gmk::AGmkBase* gmk = gmk::getBindedGmkInst(getObj()->m_handle);
    if (gmk == nullptr || gmk->getGmkType() != T::TYPE) {
        return;
    }
    const T* members = static_cast<const T*>(gmk);
    GF_OBJ_HANDLE* ownHandle = getObj()->m_handle;
    unsigned int num = members->getGobInstNum();
    for (unsigned int i = 0; i < num; i++) {
        GF_OBJ_HANDLE* handle = members->getGobInst(i);
        if (ownHandle == handle) {
            continue;
        }
        GfObjAcc acc(handle);
        GfObj* obj = acc.getObj();
        if (obj == nullptr || acc.isBattle()) {
            continue;
        }
        GfComBehaviorEnemy* behavior = obj->getComponent<GfComBehaviorEnemy>(gf::GFCOM_SLOT_BEHAVIOR);
        if (behavior != nullptr && behavior->getStateId() != 13) {
            behavior->reqChangeBattle();
        }
    }
}

template <typename T>
bool GfComBehaviorEnemy::isOtherMemberBattle() const {
    if (!m_field.m_partyFlag) {
        return false;
    }
    gmk::AGmkBase* gmk = gmk::getBindedGmkInst(getObj()->m_handle);
    if (gmk == nullptr || gmk->getGmkType() != T::TYPE) {
        return false;
    }
    const T* members = static_cast<const T*>(gmk);
    GF_OBJ_HANDLE* ownHandle = getObj()->m_handle;
    unsigned int num = members->getGobInstNum();
    for (unsigned int i = 0; i < num; i++) {
        GF_OBJ_HANDLE* handle = members->getGobInst(i);
        if (ownHandle == handle) {
            continue;
        }
        GfObjAcc acc(handle);
        if (acc.getObj() != nullptr && acc.isBattle()) {
            return true;
        }
    }
    return false;
}

void GfComBehaviorEnemy::onPopped() {
    createBehField();
    GfObjSetupEnemy* setup = nullptr;
    GFOBJ_INFO* info = GfObjManager::getObjInfo(getObj()->m_handle);
    if (info != nullptr && info->m_setup != nullptr && info->m_setup->m_type == info->m_obj->m_type &&
        info->m_obj->m_type == 5) {
        setup = mm::mtl::rttiCast<GfObjSetupEnemy>(info->m_setup);
    }
    btl::SirenBattleManager* siren = btl::SirenBattleManager::sys();
    unsigned int arrangeId = setup->m_enArrangeId;
    enemy::STATE_ID state;
    if (siren->m_params[0].m_arrangeID == arrangeId || siren->m_params[1].m_arrangeID == arrangeId) {
        state = static_cast<enemy::STATE_ID>(0);
    } else {
        GfObjAcc acc(getObj()->m_handle);
        if (acc.isEnemyBlade()) {
            state = static_cast<enemy::STATE_ID>(15);
        } else {
            gmk::AGmkBase* gmk = gmk::getBindedGmkInst(getObj()->m_handle);
            if (gmk == nullptr) {
                state = static_cast<enemy::STATE_ID>(1);
                if (setup->pad_b2) {
                    m_reqChangeBattleAfterIdle = true;
                }
            } else {
                unsigned char* fp = gmk->getBindedBdatFp();
                unsigned char popType = fp != nullptr ? Bdat::getValCheckU8(fp, "pop_act_type", gmk->m_createInfo.m_bdatId) : 0;
                switch (popType) {
                case 0:
                    state = setup->m_isBattleOnPop ? static_cast<enemy::STATE_ID>(0) : getNextFieldStateId();
                    break;
                case 1:
                    state = static_cast<enemy::STATE_ID>(4);
                    break;
                case 2:
                    state = static_cast<enemy::STATE_ID>(5);
                    break;
                case 3:
                case 5:
                    state = static_cast<enemy::STATE_ID>(6);
                    break;
                case 4:
                case 6:
                    state = static_cast<enemy::STATE_ID>(7);
                    break;
                default:
                    state = static_cast<enemy::STATE_ID>(1);
                    break;
                }
                m_popToField = popType == 5 || popType == 6;
                if (m_field.m_partyFlag &&
                    (isOtherMemberBattle<gmk::GmkEnemy>() || isOtherMemberBattle<gmk::GmkRoutedEnemy>())) {
                    state = static_cast<enemy::STATE_ID>(0);
                }
                switch (popType) {
                case 3:
                case 4:
                case 5:
                case 6:
                    if (setup->m_isBattleOnPop) {
                        m_reqChangeBattleAfterIdle = true;
                    }
                    break;
                }
            }
        }
    }
    setStateId(state);
}

void GfComBehaviorEnemy::reqChangeBattle() {
    if (getStateId() != 0) {
        m_reqChangeBattle = true;
    }
}

void GfComBehaviorEnemy::reqChangeBattleAfterIdle() {
    if (getStateId() != 0) {
        m_reqChangeBattleAfterIdle = true;
    }
}

bool GfComBehaviorEnemy::canChangeBattleWithoutDelay() const {
    if (!GfGameObj::isValidGameObj(getObj()->m_handle, false, nullptr) || !GfGameManager::isEnemyChangeBattleOK() ||
        !btl::Utility::IsEnableEnemyBattle()) {
        return false;
    }
    if (btl::SirenBattleManager::sys()->m_isSirenBattleRunning) {
        GfObjSetupEnemy* setup =
            mm::mtl::rttiCast<GfObjSetupEnemy>(GfObjManager::getObjInfo(getObj()->m_handle)->m_setup);
        if (setup->m_isBattleOnPop) {
            return false;
        }
    }
    if (m_reqChangeBattleAfterIdle) {
        const GfComAsm* asmCom = m_owner->getComponent<GfComAsm>(gf::GFCOM_SLOT_ANIM);
        if (asmCom != nullptr) {
            const char* stateName = asmCom->getStateName(static_cast<AnimLayer>(0));
            if (stateName != nullptr && (strcmp(stateName, "S_idle") == 0 || strcmp(stateName, "S_move") == 0)) {
                return true;
            }
        }
        return false;
    }
    if (m_reqChangeBattle) {
        return true;
    }
    if (m_field.m_isTargetable == 1 && !(m_field.m_elapsedTimer < m_field.m_elapsedTimerLimit)) {
        if ((m_field.m_sensor.m_coliHit && m_field.m_sensor.m_inAngle) || m_field.m_sensor.m_coli2Hit ||
            m_field.m_sensor.m_insideGmk || m_field.m_sensor.m_genusLink) {
            return true;
        }
    }
    return btl::Utility::AI_IsAngry(getObj()->m_handle);
}

void GfComBehaviorEnemy::procMsgObjectNotifyDead(fw::MessageObject*, gf::MsgObjectNotifyDead& msg) {
    GF_OBJ_HANDLE* handle = getObj()->m_handle;
    if (gmk::AGmkBase* gmk = gmk::getBindedGmkInst(handle)) {
        switch (gmk->getGmkType()) {
        case gmk::GmkEnemy::TYPE:
            static_cast<gmk::GmkEnemy*>(gmk)->onEnemyDead(handle);
            break;
        case gmk::GmkRoutedEnemy::TYPE:
            static_cast<gmk::GmkRoutedEnemy*>(gmk)->onEnemyDead(handle);
            break;
        case gmk::GmkSalvageLocator::TYPE:
            static_cast<gmk::GmkSalvageLocator*>(gmk)->onEnemyDead(handle);
            break;
        default:
            break;
        }
    }
    btl::BattleCharacter* ch = btl::CharacterManager::sys()->GetCharacterConst(getObj()->m_handle);
    if (ch == nullptr) {
        SCOM_DESTROY_GAME_OBJ::create(getObj()->m_handle, 1.0f, 0);
        return;
    }
    if (!ch->IsBattle()) {
        if (msg.m_deadType == 1) {
            const MsgObjectDamage* damage = static_cast<const MsgObjectDamage*>(msg.m_cause);
            GF_OBJ_HANDLE* attacker = damage->m_attacker;
            if (attacker != reinterpret_cast<GF_OBJ_HANDLE*>(-1)) {
                btl::BattleCharacter* atkCh = btl::CharacterManager::sys()->GetCharacterConst(attacker);
                if (atkCh != nullptr && atkCh->m_isPlayer) {
                    setStateId(static_cast<enemy::STATE_ID>(0));
                    GfComProperty* prop = m_owner->getComponent<GfComProperty>(gf::GFCOM_SLOT_PROPERTY);
                    if (prop->m_target.get() != nullptr) {
                        prop->m_target->m_target = attacker;
                    }
                    ch->NotifyDead(msg);
                    return;
                }
            } else if (damage->m_isBattleTrigger == 1) {
                setStateId(static_cast<enemy::STATE_ID>(0));
                ch->NotifyDead(msg);
                return;
            }
        }
        ch->NotifyDead(msg);
        SCOM_DESTROY_GAME_OBJ::create(getObj()->m_handle, 1.0f, 0);
        return;
    }
    ch->NotifyDead(msg);
}

void GfComBehaviorEnemy::procMsgObjectNotifyDamage(fw::MessageObject*, gf::MsgObjectNotifyDamage& msg) {
    GfComPropertyEnemy* prop = m_owner->getComponent<GfComPropertyEnemy>(gf::GFCOM_SLOT_PROPERTY);
    if (GfObjUtil::testInvincible(getObj()->m_handle)) {
        return;
    }
    prop->m_battleProperty.NotifyDamage(msg);
    if (msg.m_damage->m_isBattleTrigger == 1 && msg.m_damage->m_battleStartType == 0) {
        enemy::STATE_ID state = getStateId();
        if (state == 4 || state == 5 || m_waitBattleInWalk || m_reqChangeBattleAfterIdle) {
            m_reqChangeBattleAfterIdle = true;
            m_battleDelayTimer = m_battleDelayDuration;
            return;
        }
    }
    btl::BattleCharacter* ch = btl::CharacterManager::sys()->GetCharacterConst(getObj()->m_handle);
    if (ch == nullptr || ch->IsBattle()) {
        return;
    }
    GF_OBJ_HANDLE* attacker = msg.m_damage->m_attacker;
    if (attacker != reinterpret_cast<GF_OBJ_HANDLE*>(-1)) {
        btl::BattleCharacter* atkCh = btl::CharacterManager::sys()->GetCharacterConst(attacker);
        if (atkCh != nullptr && atkCh->m_isPlayer) {
            setStateId(static_cast<enemy::STATE_ID>(0));
            GfComProperty* baseProp = m_owner->getComponent<GfComProperty>(gf::GFCOM_SLOT_PROPERTY);
            if (baseProp->m_target.get() != nullptr) {
                baseProp->m_target->m_target = attacker;
            }
        }
    } else if (msg.m_damage->m_isBattleTrigger == 1) {
        setStateId(static_cast<enemy::STATE_ID>(0));
    }
}

void GfComBehaviorEnemy::procAnimCallback(GfComAsm* asmCom, const CallBackCache& cache) {
    MsgObjectNotifyAsmCallback msg(asmCom, cache.m_event);
    GfStateBase::MessageEvent event = {getObj(), &msg};
    m_hfsm.execEvent(&event);
}

void GfComBehaviorEnemy::Listener::onWkStandbyLogout() {
    m_owner->m_standbyWork = nullptr;
}
// turns the object by at most the turn's step this frame toward m_info.pad_8 (about the y axis)
template <typename T>
void TFieldExecCmdTurn<T>::applyDeltaRotY(GfComTransform& transform, float dt) {
    float step = m_info.pad_14 * (pad_58 / pad_64 * dt);
    mm::Vec3 front = transform.getRotation().rotate(mm::Vec3::unitZ);
    float cur = atan2f(front.x, front.z);
    float diff = mm::normalizeRadian(m_info.m_angle - cur);
    float delta = fabsf(diff) < fabsf(step) ? diff : step;
    mm::Quat rot = transform.getRotation();
    float half = delta * 0.5f;
    float s = sinf(half);
    float c = cosf(half);
    float x = s * rot.z + c * rot.x;
    float y = s * rot.w + c * rot.y;
    rot.z = c * rot.z - s * rot.x;
    rot.w = c * rot.w - s * rot.y;
    rot.x = x;
    rot.y = y;
    transform.setRotation(rot);
}

// TFieldExecCmdTurn<GfComAsm>::update's (not written yet)
template void TFieldExecCmdTurn<GfComAsm>::applyDeltaRotY(GfComTransform& transform, float dt);

Plugin* FootStepPlugin::create() {
    return new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) FootStepPlugin;
}

}  // namespace gf

// the steer filter's operator (its table is GfBehaviorEnemyField's, which GfComBehaviorEnemy's constructor installs)
template bool gf::GfFieldLocalSteer::TIsTargetNotSameSquad<gf::GfComBehaviorEnemy>::operator()(
    const gf::GfFieldLocalSteer&, gf::GF_OBJ_HANDLE*) const;

template void mm::mtl::Delegate<void(gf::GfComAsm*, const gf::CallBackCache&)>::memberFuncInvoker<gf::GfComBehavior>(const mm::mtl::Delegate<void(gf::GfComAsm*, const gf::CallBackCache&)>*, gf::GfComAsm*, const gf::CallBackCache&);

template void mm::mtl::Delegate<void(gf::GfComAsm*, const gf::CallBackCache&)>::memberFuncInvoker<gf::GfComBehaviorEnemy>(const mm::mtl::Delegate<void(gf::GfComAsm*, const gf::CallBackCache&)>*, gf::GfComAsm*, const gf::CallBackCache&);

namespace gf {

}  // namespace gf
