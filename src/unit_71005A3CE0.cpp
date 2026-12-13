// Switch 2 only (Mercenaries Plus): the wave battle enemy's behavior component (GfComBehaviorWaveEnemy, see its
// header; the name is not the original's), the twin of GfComBehaviorWavePlayer (unit_71005A7230). Its placement
// (fn_71005A48A0), frame step (fn_71005A5470) and damage code (fn_71005A8D00) are not written yet.
#include "gf/FileStaticVec3.h"  // Switch 2: this unit constructs its two constants (its static initializer)
#include "classes/gf/GfComBehaviorWaveEnemy.h"
#include "classes/gf/unit_71005ACA80.h"
#include "classes/gf/unit_71005AD0D0.h"
#include "classes/gf/unit_71005AD330.h"
#include "classes/gf/unit_71005AD940.h"
#include "classes/gf/unit_71005ADF00.h"
#include "classes/gf/unit_71005AE100.h"
#include "classes/gf/unit_71005AE310.h"
#include "classes/gf/unit_71005AE9F0.h"
#include "classes/gf/unit_71005AEB50.h"
#include "classes/gf/unit_71005AEEE0.h"
#include "classes/gf/unit_71005AF290.h"
#include "classes/gf/unit_71005AFC90.h"
#include "classes/gf/unit_71005B5620.h"
#include "classes/gf/unit_71005B5DC0.h"
#include "classes/gf/unit_71005B6980.h"
#include "classes/gf/unit_710054C580.h"
#include "classes/gf/GfAllocator.h"
#include "classes/gf/GfBdatChrEnMP.h"
#include "classes/gf/GfBdatMP.h"
#include "classes/gf/GfBdatRsc.h"
#include "classes/gf/GfComAsm.h"
#include "classes/gf/GfComCollider.h"
#include "classes/gf/GfComModel.h"
#include "classes/gf/GfMountManager.h"
#include "classes/gf/GfWeapon.h"
#include "classes/gf/GfComSlot.h"
#include "classes/gf/GfComSound.h"
#include "classes/gf/GfDataBdat.h"
#include "classes/gf/GfObj.h"
#include "classes/gf/SCOM_EXEC_MOUNT.h"
#include "classes/gf/WaveChrData.h"
#include "classes/gmk/AGmkBase.h"
#include "classes/gmk/GmkEnemy.h"
#include "classes/gmk/GmkRoutedEnemy.h"
#include "classes/gmk/GmkSalvageLocator.h"
#include "classes/fw/ColiObject.h"
#include "classes/fw/FrameworkMemory.h"
#include "fw/Transform.h"
#include "gf/GfBdatId.h"
#include "gf/GfGameUtil.h"
#include "gf/GfObjUtil.h"
#include "fw/UpdateInfo.h"
#include "gf/GfObjAcc.h"
#include "mm/Mat44.h"
#include "mm/mtl/FixStr.h"
#include "plugin/Bdat.h"

namespace gf {

GfComBehaviorWaveEnemy::GfComBehaviorWaveEnemy()
    : m_asm(nullptr), m_property(nullptr), m_sound(nullptr), m_menuContext(nullptr), m_hit(nullptr),
      m_coliObject(nullptr), m_coliPriority(0), m_damageRate(0.0f), m_weakRate(0.0f), m_guardRate(0.0f),
      m_gaugeRate(0.0f), m_gaugeWeakRate(0.0f), m_seVolume(0.0f), m_seVolumeStrong(0.0f), m_hitOffset(mm::Vec3::zero),
      m_hfsm(getAllocator(ALLOCATOR(0))) {}

GfComBehaviorWaveEnemy::~GfComBehaviorWaveEnemy() {}

void GfComBehaviorWaveEnemy::fn_71005A3EF0() {
    m_asm = m_owner->getComponent<GfComAsm>(GFCOM_SLOT_ANIM);
    m_property = m_owner->getComponent<GfComPropertyWaveEnemy>(GFCOM_SLOT_PROPERTY);
    m_sound = m_owner->getComponent<GfComSound>(GFCOM_SLOT_SOUND);
    m_coliObject = m_owner->getComponent<GfComCollider>(GFCOM_SLOT_COLLIDER)->getColiObject(0);
    m_coliPriority = m_coliObject->getPriority();
    GfComAsm* asmCom = m_asm;
    asmCom->m_callbacks[0].name = "system";
    asmCom->m_callbacks[0].delegate.set(static_cast<GfComBehavior*>(this), &GfComBehavior::callbackAnim);
    WaveChrData* chrData = m_property->m_chrData;
    unsigned char drType = GfBdatRsc::sys()->getRscEnDrType(chrData->m_rscId);
    if (drType == 1 || drType == 3) {
        SCOM_EXEC_MOUNT::create(getObj()->m_handle, OPTMNT(1));
    }
    unsigned char* fp = GfDataBdat::getFP(BDAT_MP_Common);
    m_damageRate = static_cast<unsigned short>(Bdat::getValCheck(fp, "Value", 36, 2)) * 0.01f;
    m_weakRate = static_cast<unsigned short>(Bdat::getValCheck(fp, "Value", 40, 2)) * 0.01f;
    m_guardRate = static_cast<unsigned short>(Bdat::getValCheck(fp, "Value", 37, 2)) * 0.01f;
    m_gaugeRate = static_cast<unsigned short>(Bdat::getValCheck(fp, "Value", 38, 2)) * 0.01f;
    m_gaugeWeakRate = static_cast<unsigned short>(Bdat::getValCheck(fp, "Value", 39, 2)) * 0.01f;
    m_seVolume = static_cast<unsigned short>(Bdat::getValCheck(fp, "Value", 26, 2)) * 0.01f;
    m_seVolumeStrong = static_cast<unsigned short>(Bdat::getValCheck(fp, "Value", 25, 2)) * 0.01f;
    GfGameWaveBattle::sys()->fn_710054D6E0()->fn_710055F8C0(getObj()->m_handle, m_menuContext);
    fn_71005A4230();
    unsigned int id = chrData->m_handle;
    float radius = 0.0f;
    mm::Vec3 min;
    mm::Vec3 max;
    if (m_coliObject->getAABB(min, max)) {
        float half = (max - min).length() * 0.5f;
        radius = half + half;  // twice the half diagonal (one fmul, then fadd: not size * 1.0f)
    }
    m_undulator.create(id, radius);
}

void GfComBehaviorWaveEnemy::fn_71005A4230() {
    m_hfsm.beginSetup(this, 12, 2);
    m_hfsm.registerState<EnemyStateBattle>(0, -1);
    m_hfsm.registerState<EnemyStateIdle>(1, 0);
    m_hfsm.registerState<EnemyStateMove>(2, 0);
    m_hfsm.registerState<EnemyStateAttackBegin>(3, 0);
    m_hfsm.registerState<EnemyStateAttackUpdate>(4, 0);
    m_hfsm.registerState<EnemyStateAttackEnd>(5, 0);
    m_hfsm.registerState<EnemyStateBladeSend>(6, 0);
    m_hfsm.registerState<EnemyStateDamage>(7, 0);
    m_hfsm.registerState<EnemyStateDown>(8, 0);
    m_hfsm.registerState<EnemyStateRisingSmash>(9, 0);
    m_hfsm.registerState<EnemyStateDead>(10, 0);
    m_hfsm.registerState<EnemyStateDeadEnd>(11, 0);
    m_hfsm.endSetup();
}

void GfComBehaviorWaveEnemy::fn_71005A44D0() {
    m_undulator.dispose();
    m_hfsm.cleanup();
    GfGameWaveBattle::sys()->fn_710054D6E0()->fn_710055F930(m_menuContext);
    fn_71005A4590();
    m_property = nullptr;
    m_sound = nullptr;
    m_asm = nullptr;
}

void GfComBehaviorWaveEnemy::fn_71005A4590() {
    if (m_hit != nullptr) {
        GfObj* obj = getObj();
        GfBdatChrEnMP* bdat = GfBdatChrEnMP::sys();
        if (bdat->fn_71002054B0(bdat->fn_7100205400(GfObjAcc(obj).getEnParamId())) <= 2) {
            obj->removeComponentLocal(5);  // the hit component's slot (GfComSlot names none)
        }
        m_hit = nullptr;
    }
}

void GfComBehaviorWaveEnemy::fn_71005A4620() {
    GfObj* obj = getObj();
    GfBdatChrEnMP* bdat = GfBdatChrEnMP::sys();
    GfBdatMP* mp = GfBdatMP::sys();
    GfObjAcc acc(obj);
    unsigned int id = bdat->fn_7100205400(acc.getEnParamId());
    unsigned int shape = bdat->fn_71002054B0(id);
    unsigned int colliderId = bdat->fn_71002054C0(id);
    if (shape == 0) {
        GfComWaveHitBox* box = new (fw::FrameworkMemory::getAllocator(5), 16, MM_NEW_FILE, MM_NEW_LINE) GfComWaveHitBox();
        obj->registComponentLocal(5, box);  // the hit component's slot (GfComSlot names none)
        box->fn_71005B5EB0(
            mm::Vec3(mp->fn_7100237A60(colliderId), mp->fn_7100237A70(colliderId), mp->fn_7100237A80(colliderId)));
        m_hit = box;
    } else if (shape == 1) {
        GfComWaveHitCapsule* capsule =
            new (fw::FrameworkMemory::getAllocator(5), 16, MM_NEW_FILE, MM_NEW_LINE) GfComWaveHitCapsule();
        obj->registComponentLocal(5, capsule);
        capsule->fn_71005B61D0(mp->fn_7100237A90(colliderId));
        capsule->fn_71005B6200(mp->fn_7100237AA0(colliderId));
        m_hit = capsule;
    } else if (shape == 2) {
        GfComWaveHitSphere* sphere =
            new (fw::FrameworkMemory::getAllocator(5), 16, MM_NEW_FILE, MM_NEW_LINE) GfComWaveHitSphere();
        obj->registComponentLocal(5, sphere);
        sphere->fn_71005B6500(mp->fn_7100237AB0(colliderId));
        m_hit = sphere;
    }
    m_hit->fn_71005B5DB0(static_cast<IWaveHitListener*>(this));
    m_hit->fn_71005B5DA0(2);
    m_hit->fn_71005B5CC0(true);
    m_hit->fn_71005B5C50(true);
    m_hitOffset = mm::Vec3(bdat->fn_71002054D0(id), bdat->fn_71002054F0(id), bdat->fn_71002054E0(id));
}

void GfComBehaviorWaveEnemy::fn_71005A4CC0() {
    m_property->m_flags |= 0x4000;
    m_hfsm.setState(1);
}

unsigned int GfComBehaviorWaveEnemy::fn_71005A4CE0() const {
    return m_hfsm.m_pState->m_stateID;
}

void GfComBehaviorWaveEnemy::fn_71005A4CF0() {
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
}

void GfComBehaviorWaveEnemy::fn_71005A4D90(unsigned int number, unsigned char attribute, unsigned int sePack,
                                           float volume) {
    if (number == 0 || sePack == 0) {
        return;
    }
    const char* tag =
        reinterpret_cast<const char*>(Bdat::getValCheck(GfDataBdat::getFP(BDAT_BTL_SE), "tag", sePack, 7));
    mm::mtl::FixStr<32> name;
    name.format("btl_%s_%03d", tag, number);
    int saved = m_sound->getAttributeVariable();
    m_sound->setAttributeVariable(attribute);
    m_sound->playSe(name.m_str, volume, mm::Vec3::zero, true);
    m_sound->setAttributeVariable(saved);
}

void GfComBehaviorWaveEnemy::update(const fw::UpdateInfo& info) {
    GfGameWaveBattle* battle = GfGameWaveBattle::sys();
    if (battle->fn_710054D590()->m_menuCaller->m_stopped) {
        return;
    }
    if (m_property->m_chrData->m_kind == true && !(m_property->m_flags & 0x4000)) {
        GfComModel* model = m_owner->getComponent<GfComModel>(GFCOM_SLOT_MODEL);
        if (model != nullptr) {
            if (!model->isRender()) {
                return;
            }
            if (GfGameUtil::isGameObjWait(getObj()->m_handle)) {
                return;
            }
        }
        fn_71005A4CC0();
    }
    m_hfsm.update(&info);
    m_property->fn_71005B89A0(info.m_deltaTime);
    m_property->m_rateA += info.m_deltaTime;
    m_property->m_stepTimer.fn_71005C0030(info.m_deltaTime);
    m_property->m_vecTimer.fn_71005C0140(info.m_deltaTime);
    fn_71005A5470(info);
    m_property->fn_71005B7FE0();
    fn_71005A5A80();
    if (battle->fn_710054D420()) {
        m_property->fn_71005B8A20(info);
        m_property->fn_71005B88E0(info);
        m_property->m_trunk.fn_71005B68B0(info);
        GfComPropertyWaveEnemy* property = m_property;
        unsigned char gaugeKind;
        if (property->m_gaugeB > 0.0f) {
            gaugeKind = 3;
        } else if (property->m_gaugeA > 0.0f) {
            gaugeKind = 2;
        } else {
            gaugeKind = property->m_trunk.m_broken;
        }
        property->m_gaugeKind = gaugeKind;
        m_property->fn_71005B8860(info);
        m_property->fn_71005B9440();
    }
    float speed;
    bool moving;
    if (((m_property->m_flags & 0x2000) || m_property->m_stepTimer.fn_71005C0010()) && m_property->fn_71005B8800()) {
        speed = 0.0f;
        moving = false;
    } else {
        speed = m_property->fn_71005B8800() ? 1.0f : m_property->m_rateB;
        moving = true;
    }
    m_asm->setSpeed(speed, AnimLayer(0));
    if (GfWeapon* weapon = GfMountManager::getGfWeapon(m_property->getObj()->m_handle, GFATTACH(0))) {
        for (int i = 0; i < 10; i++) {
            GfObj* obj = GfObjUtil::getObj(weapon->getObjHandles()[i]);
            if (obj == nullptr) {
                continue;
            }
            if (GfComAsm* asmCom = obj->getComponent<GfComAsm>(GFCOM_SLOT_ANIM)) {
                asmCom->setSpeed(speed, AnimLayer(0));
            }
        }
    }
    if (moving) {
        m_property->m_flags &= ~0x80;
        m_property->m_flags &= ~0x8000;
        m_property->m_flags &= ~0x10000;
        m_property->m_flags &= ~0x40000;
    }
}

void GfComBehaviorWaveEnemy::fn_71005A5A80() {
    if (m_hit != nullptr) {
        fw::Transform transform;
        transform.rotation = m_property->fn_71005B7E10().rotation;
        const mm::Mat44& world = m_property->fn_71005B7F30();
        float x =
            m_hitOffset.x * world.m[0][0] + m_hitOffset.y * world.m[1][0] + m_hitOffset.z * world.m[2][0] + world.m[3][0];
        float y =
            m_hitOffset.x * world.m[0][1] + m_hitOffset.y * world.m[1][1] + m_hitOffset.z * world.m[2][1] + world.m[3][1];
        float z =
            m_hitOffset.x * world.m[0][2] + m_hitOffset.y * world.m[1][2] + m_hitOffset.z * world.m[2][2] + world.m[3][2];
        transform.position.x = x;
        transform.position.y = y;
        transform.position.z = z;
        m_hit->fn_71005B5EF0(transform);
    }
}

unsigned int GfComBehaviorWaveEnemy::fn_71005A8CE0() const {
    return 0;
}

mm::mtl::RTTI GfComBehaviorWaveEnemy::m_rtti("", &GfComBehavior::m_rtti, nullptr);

}  // namespace gf
