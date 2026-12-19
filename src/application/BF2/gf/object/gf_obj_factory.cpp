#include "gf/GfObjFactory.h"
#include "classes/gf/GfInitParamNpc.h"
#include "gf/GfDataNpc.h"
#include "mm/mtl/FixStr.h"
#include "classes/gf/GfInitParam.h"
#include "classes/gf/GfInitParamGimmick.h"
#include "classes/gf/GfInitParamMapLodAnim.h"
#include "classes/gf/GfInitParamMob.h"
#include "gf/GfObjFactory.h"
#include "gf/GfAppendUtil.h"
#include "plugin/Bdat.h"
#include "classes/gf/GfInitParamBelonging.h"
#include "classes/gf/GfInitParamExtra.h"
#include "classes/gf/GfInitParamEventObj.h"
#include "classes/gf/GfInitParamUiObj.h"
#include "classes/gf/GfObjSetupEventObj.h"
#include "gf/GfObjInfo.h"
#include "gf/GfObjUtil.h"
#include "gf/GfObjAcc.h"
#include "gf/GfAssetFactory.h"
#include "gf/AssetPackInfo.h"
#include "classes/gf/GfAllocator.h"
#include "classes/gf/GfAssetManager.h"
#include "classes/gf/GfFobjDropitem.h"
#include "classes/gf/GfFobjManager.h"
#include "classes/gf/GfInitParamEnWeapon.h"
#include "classes/gf/GfInitParamFobj.h"
#include "classes/gf/GfInitParamGimmick.h"
#include "classes/gf/GfInitParamMapLodAnim.h"
#include "classes/gf/GfDataBdat.h"
#include "classes/gf/GfInitParamMob.h"
#include "classes/gf/GfGameManager.h"
#include "classes/gf/DataParamAcc.h"
#include "classes/gf/DataObjBlade.h"
#include "classes/gf/TUnk_E43D70.h"
#include "classes/gf/GfObjSetupEnemy.h"
#include "gf/SDataEnemy.h"
#include "classes/gf/GfInitParamMapSeamless.h"
#include "classes/gf/GfMapManager.h"
#include "classes/gf/GfObj.h"
#include "classes/gf/GfObjManager.h"
#include "classes/gf/GfObjSetup.h"
#include "classes/fw/UpdatableObject.h"
#include "classes/gf/GfInitParamNpc.h"
#include "classes/gf/GfObjSetupNpc.h"
#include "classes/gf/GfObjSetupGimmick.h"
#include "gf/GfDataNpc.h"
#include "mm/mtl/FixStr.h"
#include "classes/gf/GfMountManager.h"
#include "classes/gf/GfAppendHandles.h"
#include "gf/GFATTACH.h"
#include "gf/GfDataMob.h"
#include "classes/gf/GfInitParamEnemy.h"
#include "classes/gf/GfBdatChrEnArrange.h"
#include "gf/GfDataDriver.h"
#include "classes/gf/GfObjSetupWeapon.h"
#include "classes/gf/GfObjSetupBlade.h"
#include "classes/gf/GfObjSetupDriver.h"
#include "gf/GfDataBlade.h"
#include "classes/gf/GfInitParamWeapon.h"
#include "classes/gf/GfInitParamDriver.h"
#include "classes/gf/GfComAsm.h"
#include "classes/gf/GfComSound.h"
#include "classes/gf/GfComVisible.h"
#include "classes/gf/GfComBehaviorNpc.h"
#include "classes/gf/GfComBehaviorMob.h"
#include "classes/gf/GfComBehaviorEnemy.h"
#include "classes/gf/GfComPropertyEnemy.h"
#include "classes/gf/GfComBehaviorWaveEnemy.h"
#include "classes/gf/unit_71005B6980.h"
#include "classes/gf/GfComBehaviorSalvage.h"
#include "classes/gf/GfComEnvSensor.h"
#include "classes/gf/GfComIK.h"
#include "classes/gf/GfComWind.h"
#include "classes/gf/GfComBehaviorPc.h"
#include "classes/gf/GfComPropertyPc.h"
#include "classes/gf/GfComCollider.h"
#include "classes/gf/unit_71005BA290.h"
#include "classes/gf/unit_71005A7230.h"
#include "classes/gf/GfComBehaviorUI.h"
#include "classes/gf/unit_71005A9AF0.h"
#include "classes/gf/unit_71005BD540.h"
#include "classes/gf/GfComPackAnim.h"
#include "classes/gf/GfComProperty.h"
#include "gf/GfEnvProperty.h"
#include "fw/SoundResTrigger.h"
#include "classes/fw/SoundResSourceManager.h"
#include "classes/gf/GfExtendPacking.h"
#include "classes/gf/GfAssetResource.h"
#include "arc/CArcData.h"
#include "classes/gf/GfBdatChrBl.h"
#include "classes/gf/GfBdatChrDr.h"
#include "classes/mm/mtl/PtrSingleton.h"
#include "anm/SkeletonImporter.h"
#include "gf/GfUtil.h"
#include "gf/GfGameUtil.h"
#include "classes/gf/GfAssetPack.h"
#include "classes/gf/GfComEffectCaster.h"
#include "classes/gf/GfComTransform.h"
#include "classes/gf/GfComBehaviorWeapon.h"
#include "classes/gf/GfComDynamics.h"
#include "skd/DynamicsImporter.h"
#include "anm/AsmImporter.h"
#include "classes/gf/GfBdatItem.h"
#include "anm/Factory.h"
#include "classes/fw/AnimResAsmResolver.h"
#include "classes/gf/GfComModel.h"
#include "classes/fw/EffectResData.h"
#include "mm/mtl/Hash.h"
#include <algorithm>
#include <math.h>
#include <string.h>

namespace gf {

namespace {
// what every create function does with a new object's info: its view, asset and the object it follows (the
// name is not the original's; the original's code is inline in each caller)
inline void setupObjInfo(GF_OBJ_HANDLE* handle, GF_ASSET_HANDLE* asset, const GfInitParam& param) {
    GFOBJ_INFO* info;
    if (handle != reinterpret_cast<GF_OBJ_HANDLE*>(-1) && (info = GfObjManager::getObjInfo(handle)) != nullptr) {
        info->m_view = param.m_viewCam;
        info->m_assetHandle = asset;
        info->m_subHandle = param.m_parentHandle;
        if (GfObjManager::sys() != nullptr && param.m_parentHandle != reinterpret_cast<GF_OBJ_HANDLE*>(-1)) {
            GfObjManager::sys()->addFollowObj(handle);
        }
        if (AssetPackInfo* pack = GfAssetManager::getAssetPackInfo(asset)) {
            pack->m_objHandle = handle;
        }
    }
}
// an object's setup as T when the setup and the object are of the given type, null otherwise (the name is not
// the original's; the original's code is inline in each caller)
template <class T>
inline T* getSetupOf(GFOBJ_INFO* info, int type) {
    if (info == nullptr || info->m_setup == nullptr) {
        return nullptr;
    }
    if (info->m_setup->m_type == static_cast<int>(info->m_obj->m_type) && type == static_cast<int>(info->m_obj->m_type)) {
        GfObjSetup* setup = info->m_setup;
        return setup->getRTTI()->isKindOf(&T::m_rtti) ? static_cast<T*>(setup) : nullptr;
    }
    return nullptr;
}

// the event create types, whose drivers get their extra model in fn_71006051C0 (the name is not the original's)
inline bool isExtraModelCreateType(int type) {
    switch (type) {
    case GF_CREATE_TYPE_EVENT:
    case GF_CREATE_TYPE_EVENT_CS:
    case GF_CREATE_TYPE_EVENT_MODEL:
        return true;
    default:
        return false;
    }
}
// the create types GF_CREATE_TYPE_10 to GF_CREATE_TYPE_13 (the name is not the original's)
inline bool isEventActCreateType(int type) {
    return type >= GF_CREATE_TYPE_10 && type <= GF_CREATE_TYPE_13;
}
// the setup's pad_68 for an object's race (GfDataMob::getRace's): 1..10 to 0, 4, 1, 3, 5..10, else -1; createDriver,
// createBlade, createNpc, createMob and createEnemy share the switch's table (the name is not the original's)
inline int getRaceType(unsigned int race) {
    switch (race) {
    case 1:
        return 0;
    case 2:
        return 4;
    case 3:
        return 1;
    case 4:
        return 3;
    case 5:
        return 5;
    case 6:
        return 6;
    case 7:
        return 7;
    case 8:
        return 8;
    case 9:
        return 9;
    case 10:
        return 10;
    default:
        return -1;
    }
}
}  // namespace

bool checkSoundTriggerPlayer(GfComSound* sound, const fw::ResSoundTriggerInfo& info) {
    const char* name = info.m_stateName;
    if (strcmp(name, "S_jump_02") == 0 || strcmp(name, "S_jumpdmg") == 0) {
        GfComProperty* property = sound->m_owner->findComponent<GfComProperty>(gf::GFCOM_SLOT_PROPERTY);
        const GfEnvProperty* env = property->m_env.get();
        const GfEnvProperty::Ground* ground = env->getGround(0);
        if ((env->m_flags & 1) != 0 && ground != nullptr) {
            return !(ground->m_position.y <= env->m_water.m_height);
        }
    }
    return true;
}

void fn_71006051C0(GfInitParamDriver& param, GF_OBJ_HANDLE* handle) {
    if (GfGameManager::isGameTypeIra()) {
        DataParamAcc acc(handle);
        unsigned int weapon = acc.getEquipWeapon(-1, false);
        unsigned int driver = acc.isValid() && acc.getObjType() == 3 ? acc.getBdatId() : 0;
        unsigned int blade = GfDataDriver::getBlade(acc.isValid() && acc.getObjType() == 3 ? acc.getBdatId() : 0, -1);
        GfAppendUtil::setupPartyBlade(GFATTACH(0), handle, weapon, driver, blade);
    } else {
        DataParamAcc acc(handle);
        if (param.isAllWeapon()) {
            unsigned int weapon = param.m_weaponId;
            if (weapon == 0) {
                unsigned int type = param.m_weaponType;
                if (type == 0) {
                    type = GfDataBlade::getBladeWpnType(acc.getBlade(-1, false));
                    if (type == 0) {
                        if (!param.m_weapons.empty()) {
                            GfObjSetup* setup = GfObjUtil::getObjSetup(handle);
                            setup->m_allWeaponBlade = param.m_weapons.begin()->m_bladeId;
                            type = param.m_weapons.begin()->m_weaponId;
                        } else {
                            type = 0;
                        }
                    }
                }
                GfBdatItem* item = mm::mtl::PtrSingleton<GfBdatItem>::sys();
                weapon = 0;
                for (unsigned int i = item->getPcWpnStart(); i < item->getPcWpnEnd(); i++) {
                    if (type == item->getPcWpnWpnType(i)) {
                        param.m_weaponId = i;
                        weapon = i;
                        break;
                    }
                }
            }
            unsigned int driver = acc.isValid() && acc.getObjType() == 3 ? acc.getBdatId() : 0;
            GfAppendUtil::setupActViewer(GFATTACH(0), handle, weapon, driver, param.m_weapons.begin()->m_bladeId);
        } else {
            int type = param.m_createType;
            if (type == GF_CREATE_TYPE_CHAIN_ATTACK || isPartyCreateType(type)) {
                unsigned int weapon = acc.getEquipWeapon(-1, false);
                unsigned int driver = acc.isValid() && acc.getObjType() == 3 ? acc.getBdatId() : 0;
                GfAppendUtil::setupPartyBlade(GFATTACH(0), handle, weapon, driver, acc.getBlade(-1, false));
            } else if (!isExtraModelCreateType(type)) {
                return;
            }
            if (!param.pad_1a2) {
                GfAppendUtil::setupExtraModel(handle, handle);
            }
        }
    }
}

void fn_7100605B00(GF_OBJ_HANDLE* handle, unsigned int weapon) {
    GFOBJ_INFO* info = GfObjManager::getObjInfo(handle);
    GfObjSetupDriver* setup = nullptr;
    if (info != nullptr && info->m_setup != nullptr && info->m_setup->m_type == info->m_obj->m_type &&
        info->m_obj->m_type == 3) {
        setup = mm::mtl::rttiCast<GfObjSetupDriver>(info->m_setup);
    }
    unsigned int type = mm::mtl::PtrSingleton<GfBdatItem>::sys()->getPcWpnWpnType(weapon);
    unsigned int blade = 0;
    if (weapon != 0) {
        GfBdatItem* item = mm::mtl::PtrSingleton<GfBdatItem>::sys();
        GfBdatChrBl* bl = mm::mtl::PtrSingleton<GfBdatChrBl>::sys();
        unsigned int wpnType = item->getPcWpnWpnType(weapon);
        for (unsigned int i = bl->getChrBlStart(); i < bl->getChrBlEnd(); i++) {
            if (bl->getChrBlWeaponType(i) == wpnType) {
                blade = i;
                break;
            }
        }
    }
    for (unsigned int i = 0; i < setup->m_param.m_weapons.size(); i++) {
        if (setup->m_param.m_weapons[i].m_weaponId == type) {
            blade = setup->m_param.m_weapons[i].m_bladeId;
        }
    }
    if (GfDataDriver::isIra(setup->m_bdatId)) {
        blade = GfDataDriver::getIraBlade(setup->m_bdatId, -1);
        type = GfDataBlade::getBladeWpnType(blade);
        weapon = GfDataBlade::getBladeWeapon(blade);
    }
    if (blade != 0 && setup->m_isAllWeapon) {
        setup->m_allWeaponBlade = blade;
    }
    if (GfObjUtil::getMountHandle(handle, GFATTACH(0)) == reinterpret_cast<GF_MOUNT_HANDLE*>(-1)) {
        GfMountManager::addMountHandle(GfMountManager::createMount(handle, handle, GFATTACH(0), OPTMNT(2)), handle);
    }
    GfInitParamWeapon param;
    param.m_createType = GF_CREATE_TYPE_10;
    param.m_objId = weapon;
    param.pad_90 = false;
    param.pad_30 = handle;
    param.m_parentHandle = handle;
    GfObjFactory::createDriverWeapon(param);
}

void fn_7100605D90(GF_OBJ_HANDLE* handle) {
    DataParamAcc acc(handle);
    unsigned int blade = acc.getBlade(-1, false);
    if (blade != 0) {
        GfObjSetup* setup = GfObjUtil::getObjSetup(handle);
        if (GfObjUtil::getMountHandle(handle, GFATTACH(0)) == reinterpret_cast<GF_MOUNT_HANDLE*>(-1)) {
            GfMountManager::addMountHandle(GfMountManager::createMount(handle, handle, GFATTACH(0), OPTMNT(1)), handle);
        }
        // Switch 2: the weapon of the blade TUnk_E43D70 maps the blade to, when it does
        unsigned int weapon;
        if (TUnk_E43D70::s_instance->fn_710062E580(blade, blade)) {
            weapon = DataObjBlade(blade).getEquipWeapon(false, -1);
        } else {
            weapon = acc.getEquipWeapon(-1, false);
        }
        GfInitParamWeapon param;
        unsigned int value = setup->m_viewCam;
        param.m_createType = GF_CREATE_TYPE_CHAIN_ATTACK;
        param.m_objId = weapon;
        param.m_driverHandle = handle;
        param.m_bladeId = blade;
        param.m_viewCam = value;
        param.pad_90 = false;
        param.m_layer = 12;
        param.m_fadeIn = false;
        param.pad_30 = handle;
        param.m_parentHandle = handle;
        GfObjFactory::createDriverWeapon(param);
    }
}

bool GfObjFactory::createUiWeapon(GF_OBJ_HANDLE* handle, unsigned int id) {
    DataParamAcc acc(handle);
    if (acc.getObjType() != 3) {
        return false;
    }
    if (GfObjUtil::getAppendInfo(handle, GFATTACH(0)) == nullptr) {
        return false;
    }
    GfObjSetup* setup = GfObjUtil::getObjSetup(handle);
    if (GfAppendHandles* handles = GfMountManager::getAppendHandles(handle, GFATTACH(0))) {
        handles->setAlpha(0.0f);
        handles->destroy();
    }
    setup->m_allWeaponBlade = 0;
    GfMountManager::getMountType(handle, GFATTACH(0));
    GfMountManager::resetMountType(handle, GFATTACH(0));
    GfMountManager::setMountType(handle, GFATTACH(0), OPTMNT(1));
    unsigned int weapon = acc.getEquipWeapon(-1, false);
    GfInitParamDriver param;
    unsigned int driver = acc.isValid() && acc.getObjType() == 3 ? acc.getBdatId() : 0;
    param.m_createType = GF_CREATE_TYPE_10;
    param.m_objId = driver;
    param.m_weaponId = weapon;
    param.m_isAllWeapon = true;
    fn_71006051C0(param, handle);
    if (id != 0) {
        GfObjSetup* driverSetup = GfObjUtil::getObjSetup(handle);
        driverSetup->m_allWeaponBlade = id;
        if (GfObjUtil::getMountHandle(handle, GFATTACH(0)) == reinterpret_cast<GF_MOUNT_HANDLE*>(-1)) {
            GfMountManager::addMountHandle(GfMountManager::createMount(handle, handle, GFATTACH(0), OPTMNT(1)), handle);
        }
        // the original's stack places these above the function's own locals: an inlined helper's (written as a
        // lambda; no name of it survives)
        [&] {
            DataParamAcc driverAcc(handle);
            unsigned int equip = driverAcc.getEquipWeapon(-1, false);
            GfInitParamWeapon weaponParam;
            unsigned int value = driverSetup->m_viewCam;
            weaponParam.m_createType = GF_CREATE_TYPE_UI;
            weaponParam.m_objId = equip;
            weaponParam.m_parentHandle = handle;
            weaponParam.pad_30 = handle;
            weaponParam.m_viewCam = value;
            weaponParam.pad_90 = false;
            weaponParam.m_layer = 12;
            weaponParam.m_fadeIn = false;
            createDriverWeapon(weaponParam);
        }();
        GfObj* obj = GfObjUtil::getObj(handle);
        if (fw::ComponentObject* com = obj->m_components[gf::GFCOM_SLOT_ANIM]) {
            if (com->getRTTI()->isKindOf(&GfComAsm::m_rtti)) {
                static_cast<GfComAsm*>(com)->setVariable("V_weaponselect", static_cast<int>(acc.getWeaponType(-1, false)));
            }
        }
    }
    return true;
}

void fn_7100606320(GfInitParamDriver& driver, GF_OBJ_HANDLE* handle) {
    unsigned int blade = driver.m_bladeId;
    if (blade == 0) {
        blade = GfDataDriver::getBlade(driver.m_objId, -1);
    }
    DataParamAcc acc(4, blade, GimmickType(0));
    if (GfObjUtil::getMountHandle(handle, GFATTACH(0)) == reinterpret_cast<GF_MOUNT_HANDLE*>(-1)) {
        GfMountManager::addMountHandle(GfMountManager::createMount(handle, handle, GFATTACH(0), OPTMNT(2)), handle);
    }
    if (acc.getEquipWeapon(-1, false) != 0) {
        GfInitParamWeapon param;
        int type = driver.m_createType == GF_CREATE_TYPE_EVENT_CS ? GF_CREATE_TYPE_EVENT_CS : GF_CREATE_TYPE_EVENT;
        if (isEventActCreateType(driver.m_createType)) {
            type = GF_CREATE_TYPE_EVENT_MODEL;
        }
        param.m_createType = type;
        param.m_objId = acc.getEquipWeapon(-1, false);
        param.pad_90 = false;
        param.m_layer = 9;
        param.m_driverHandle = handle;
        param.pad_30 = handle;
        param.m_parentHandle = handle;
        param.m_bladeId = blade;
        if (driver.m_dbModel) {
            param.m_dbModel = true;
        }
        GfObjFactory::createDriverWeapon(param);
    }
}

void fn_7100608300(GF_OBJ_HANDLE* handle, unsigned int a, unsigned int b, unsigned int c, unsigned int d) {
    if (b == 0) {
        return;
    }
    GfAppendUtil::setupBelonging(handle, a, b, c, d);
    GfAppendInfo* info = GfObjUtil::getAppendInfo(handle, GFATTACH(2));
    if (info->m_appends[info->m_list].size() == 0) {
        return;
    }
    GF_MOUNT_HANDLE* mount = GfMountManager::createMount(handle, GFATTACH(2), OPTMNT(2));
    GfMountManager::addMountHandle(mount, handle);
    GfAppendHandles* handles = GfMountManager::getAppendHandles(handle, GFATTACH(2));
    GfInitParamBelonging param;
    param.m_parentHandle = handle;
    param.m_belongingValues[0] = a;
    param.m_belongingValues[1] = b;
    param.m_belongingValues[2] = c;
    param.m_belongingValues[3] = d;
    for (unsigned int i = 0; i < static_cast<unsigned int>(info->m_appends[info->m_list].size()); i++) {
        param.m_objId = info->m_appends[info->m_list][i]->getRscID();
        param.m_append = *info->m_appends[info->m_list][i];
        GF_OBJ_HANDLE* obj = GfObjFactory::createBelonging(param);
        (handles->m_useSecond ? handles->m_secondHandles : handles->m_handles)[i] = obj;
        GfMountManager::addMountHandle(mount, obj);
    }
}

GF_OBJ_HANDLE* GfObjFactory::createNpc(const GfInitParamNpc& param) {
    GfObjManager* manager = GfObjManager::sys();
    if (manager == nullptr || GfGameManager::isAssetNumberInvalid()) {
        return reinterpret_cast<GF_OBJ_HANDLE*>(-1);
    }
    GF_OBJ_HANDLE* handle = manager->createGfObj(6, param);
    if (handle == reinterpret_cast<GF_OBJ_HANDLE*>(-1)) {
        return reinterpret_cast<GF_OBJ_HANDLE*>(-1);
    }
    const char* model = GfDataNpc::getModelName(param.m_objId);
    if (model != nullptr && *model != '\0') {
        GF_ASSET_HANDLE* asset = GfAssetFactory::createAssetPackNpc(param);
        setupObjInfo(handle, asset, param);
    }
    manager->addHandle(handle);
    GfObjSetup* setup = GfObjSetup::createSetupParam(handle, param);
    setup->setInitialScale(GfDataNpc::getScale(param.m_objId));
    if (setup->m_initialScale.x == 0.0f) {
        setup->setInitialScale(1.0f);
    }
    setup->pad_68 = getRaceType(GfDataNpc::getRace(param.m_objId));
    GfObjUtil::addDebugName(handle);
    fn_7100608300(handle, param.m_mount[0], param.m_mount[1], param.m_mount[2], param.m_mount[3]);
    manager->callGfObjListener(IGfObjListener::OBJEVT(1), handle);
    return handle;
}

GF_OBJ_HANDLE* GfObjFactory::createMob(const GfInitParamMob& param) {
    GfObjManager* manager = GfObjManager::sys();
    if (manager == nullptr || GfGameManager::isAssetNumberInvalid()) {
        return reinterpret_cast<GF_OBJ_HANDLE*>(-1);
    }
    GF_OBJ_HANDLE* handle = manager->createGfObj(7, param);
    if (handle == reinterpret_cast<GF_OBJ_HANDLE*>(-1)) {
        return reinterpret_cast<GF_OBJ_HANDLE*>(-1);
    }
    GF_ASSET_HANDLE* asset = GfAssetFactory::createAssetPackMob(param);
    setupObjInfo(handle, asset, param);
    manager->addHandle(handle);
    GfObjSetup* setup = GfObjSetup::createSetupParam(handle, param);
    setup->pad_68 = getRaceType(GfDataMob::getRace(param.m_objId));
    GfObjUtil::addDebugName(handle);
    fn_7100608300(handle, param.pad_90[0], param.pad_90[1], param.pad_90[2], param.pad_90[3]);
    manager->callGfObjListener(IGfObjListener::OBJEVT(1), handle);
    return handle;
}

GF_OBJ_HANDLE* GfObjFactory::createMap(const GfInitParamMapSeamless& param) {
    GfObjManager* manager = GfObjManager::sys();
    GF_ASSET_HANDLE* asset;
    if (manager == nullptr || GfMapManager::getGfObjHandle() != reinterpret_cast<GF_OBJ_HANDLE*>(-1) ||
        (asset = GfAssetFactory::createAssetPackMap(param)) == reinterpret_cast<GF_ASSET_HANDLE*>(-1)) {
        return reinterpret_cast<GF_OBJ_HANDLE*>(-1);
    }
    GF_OBJ_HANDLE* handle = manager->createGfObj(1, param);
    setupObjInfo(handle, asset, param);
    manager->addHandle(handle);
    GfObjSetup::createSetupParam(handle, param);
    GfObjUtil::addDebugName(handle);
    if (GfObj* obj = GfObjUtil::getObj(handle)) {
        obj->setUpdateComponent(true);
    }
    manager->callGfObjListener(IGfObjListener::OBJEVT(1), handle);
    return handle;
}

GF_OBJ_HANDLE* GfObjFactory::createMapLodAnim() {
    GfObjManager* manager = GfObjManager::sys();
    if (manager == nullptr) {
        return reinterpret_cast<GF_OBJ_HANDLE*>(-1);
    }
    GfInitParamMapLodAnim param;
    GF_OBJ_HANDLE* handle = manager->createGfObj(2, param);
    GfObjSetup::createSetupParam(handle, param);
    manager->addHandle(handle);
    GfObjAcc acc(handle);
    acc.setCameraFade(false);
    manager->callGfObjListener(IGfObjListener::OBJEVT(1), handle);
    return handle;
}

GF_OBJ_HANDLE* GfObjFactory::createGmkMapObj(const CBdatWrapper& bdat, int row) {
    CBdatWrapper fp(GfDataBdat::getFP(BDAT_RSC_MapObjList));
    unsigned short rscId = Bdat::getValCheck(bdat.m_fp, "RSC_ID", row, 2);
    GfInitParamGimmick param;
    param.m_objId = rscId;
    param.m_gimmickType = GimmickType(0);
    param.m_bdat = &fp;
    param.m_priority = static_cast<unsigned char>(Bdat::getValCheck(bdat.m_fp, "Priority", row, 1));
    param.m_name = reinterpret_cast<void*>(Bdat::getValCheck(bdat.m_fp, "name", row, 7));
    param.m_bigObj = Bdat::getFlagVal(fp.m_fp, "flag", rscId, "BigObj") != 0;
    GF_OBJ_HANDLE* handle = createMapObj(param);
    GfObjSetupGimmick* setup = getSetupOf<GfObjSetupGimmick>(GfObjManager::getObjInfo(handle), 8);
    const char* state = reinterpret_cast<const char*>(Bdat::getValCheck(bdat.m_fp, "StateName", row, 7));
    if (state != nullptr && state[0] != '\0') {
        setup->m_stateName = state;
    }
    if (Bdat::getMember(bdat.m_fp, "mapobjcol") != nullptr) {
        setup->m_noMapObjCol = Bdat::getFlagVal(bdat.m_fp, "flag", row, "mapobjcol") == 0;
    }
    return handle;
}

GF_OBJ_HANDLE* GfObjFactory::createMapObj(const GfInitParamGimmick& param) {
    GfObjManager* manager = GfObjManager::sys();
    if (manager == nullptr) {
        return reinterpret_cast<GF_OBJ_HANDLE*>(-1);
    }
    GF_ASSET_HANDLE* asset = GfAssetFactory::createAssetPackGimmick(param);
    GF_OBJ_HANDLE* handle = manager->createGfObj(8, param);
    setupObjInfo(handle, asset, param);
    manager->addHandle(handle);
    GfObjSetup::createSetupParam(handle, param);
    GfObjUtil::addDebugName(handle);
    GfObjAcc acc(handle);
    acc.setCameraFade(false);
    manager->callGfObjListener(IGfObjListener::OBJEVT(1), handle);
    return handle;
}

GF_OBJ_HANDLE* GfObjFactory::createGmkTbox(const CBdatWrapper& bdat, int row) {
    CBdatWrapper fp(GfDataBdat::getFP(BDAT_RSC_TboxList));
    unsigned short rscId = Bdat::getValCheck(bdat.m_fp, "RSC_ID", row, 2);
    GfInitParamGimmick param;
    param.m_objId = rscId;
    param.m_bdat = &fp;
    param.m_gimmickType = GimmickType(1);
    return createMapObj(param);
}

GF_OBJ_HANDLE* GfObjFactory::fn_7100607A80(const CBdatWrapper& bdat, int row) {
    CBdatWrapper fp(GfDataBdat::getFP(BDAT_RSC_MPlusGmkList));
    unsigned short rscId = Bdat::getValCheck(bdat.m_fp, "RSC_ID", row, 2);
    GfInitParamGimmick param;
    param.m_objId = rscId;
    param.m_bdat = &fp;
    param.m_gimmickType = GimmickType(2);
    return createMapObj(param);
}

GF_OBJ_HANDLE* GfObjFactory::fn_7100607BC0(const CBdatWrapper& bdat, int row) {
    CBdatWrapper fp(GfDataBdat::getFP(BDAT_RSC_MPlusEscortGmkList));
    unsigned short rscId = Bdat::getValCheck(bdat.m_fp, "RSC_ID", row, 2);
    GfInitParamGimmick param;
    param.m_objId = rscId;
    param.m_gimmickType = GimmickType(3);
    param.m_bdat = &fp;
    param.m_priority = static_cast<unsigned char>(Bdat::getValCheck(bdat.m_fp, "Priority", row, 1));
    param.m_name = reinterpret_cast<void*>(Bdat::getValCheck(bdat.m_fp, "name", row, 7));
    param.m_bigObj = Bdat::getFlagVal(fp.m_fp, "flag", rscId, "BigObj") != 0;
    GF_OBJ_HANDLE* handle = createMapObj(param);
    GfObjSetupGimmick* setup = getSetupOf<GfObjSetupGimmick>(GfObjManager::getObjInfo(handle), 8);
    const char* state = reinterpret_cast<const char*>(Bdat::getValCheck(bdat.m_fp, "StateName", row, 7));
    if (state != nullptr && state[0] != '\0') {
        setup->m_stateName = state;
    }
    if (Bdat::getMember(bdat.m_fp, "mapobjcol") != nullptr) {
        setup->m_noMapObjCol = Bdat::getFlagVal(bdat.m_fp, "flag", row, "mapobjcol") == 0;
    }
    return handle;
}

GF_OBJ_HANDLE* GfObjFactory::createGmkTboxBattleChallenge(const CBdatWrapper&, int, int id) {
    CBdatWrapper fp(GfDataBdat::getFP(BDAT_RSC_TboxList));
    GfInitParamGimmick param;
    param.m_objId = id;
    param.m_bdat = &fp;
    param.m_gimmickType = GimmickType(1);
    return createMapObj(param);
}

GF_OBJ_HANDLE* GfObjFactory::createGmkNpc(const CBdatWrapper& bdat, int row) {
    if (GfObjManager::sys() == nullptr) {
        return reinterpret_cast<GF_OBJ_HANDLE*>(-1);
    }
    unsigned short npcId = Bdat::getValCheck(bdat.m_fp, "NpcID", row, 2);
    CBdatWrapper fp(GfDataNpc::getRscBdatFp(npcId));
    GfInitParamNpc param;
    param.m_objId = npcId;
    param.m_bdat = &fp;
    param.m_mount[0] = Bdat::getValCheck(bdat.m_fp, "MountPoint", row, 2);
    param.m_mount[1] = Bdat::getValCheck(bdat.m_fp, "MountObject", row, 2);
    if (GfGameManager::isGameTypeIra()) {
        param.m_mount[2] = Bdat::getValCheck(bdat.m_fp, "MountPoint2", row, 2);
        param.m_mount[3] = Bdat::getValCheck(bdat.m_fp, "MountObject2", row, 2);
    }
    param.pad_90 = true;
    param.m_name = reinterpret_cast<void*>(Bdat::getValCheck(bdat.m_fp, "name", row, 7));
    GF_OBJ_HANDLE* handle = createNpc(param);
    if (handle == reinterpret_cast<GF_OBJ_HANDLE*>(-1)) {
        return reinterpret_cast<GF_OBJ_HANDLE*>(-1);
    }
    GfObjSetupNpc* setup = getSetupOf<GfObjSetupNpc>(GfObjManager::getObjInfo(handle), 6);
    unsigned short mot = Bdat::getValCheck(bdat.m_fp, "Mot", row, 2);
    if (mot) {
        int id = mot;
        const char* name = reinterpret_cast<const char*>(
            Bdat::getValCheck(Bdat::getFP("FLD_NpcMobMotionId"), "cmdName", id, 7));
        setup->m_stateName = name;
        if (setup->m_stateName.length() != 0) {
            setup->m_stateName[0] = 'S';
        }
    }
    if (unsigned short group = Bdat::getValCheck(bdat.m_fp, "Group", row, 2)) {
        if (unsigned char num = Bdat::getValCheck(Bdat::getFP("FLD_NpcGroupId"), "memberNum", group, 1)) {
            GfObjManager::sys()->setMultiBind(handle, group, num, false);
        }
    }
    return handle;
}

GF_OBJ_HANDLE* GfObjFactory::createGmkMob(int id, unsigned short a, unsigned short b, unsigned short c,
                                          unsigned short d) {
    CBdatWrapper fp(GfDataBdat::getFP(BDAT_RSC_MobList));
    GfInitParamMob param;
    param.m_objId = id;
    param.m_bdat = &fp;
    param.pad_90[0] = a;
    param.pad_90[1] = b;
    param.pad_90[2] = c;
    param.pad_90[3] = d;
    return createMob(param);
}

GF_OBJ_HANDLE* GfObjFactory::createMobNull() {
    GfInitParamMob param;
    GfObjManager* manager = GfObjManager::sys();
    if (manager == nullptr || GfGameManager::isAssetNumberInvalid()) {
        return reinterpret_cast<GF_OBJ_HANDLE*>(-1);
    }
    GF_OBJ_HANDLE* handle = manager->createGfObj(7, param);
    if (handle == reinterpret_cast<GF_OBJ_HANDLE*>(-1)) {
        return reinterpret_cast<GF_OBJ_HANDLE*>(-1);
    }
    manager->addHandle(handle);
    GfObjSetup::createSetupParam(handle, param);
    manager->callGfObjListener(IGfObjListener::OBJEVT(1), handle);
    return handle;
}

GF_OBJ_HANDLE* GfObjFactory::createGmkEnemy(int id, signed char a, unsigned short b, const mm::Vec3& pos,
                                            const mm::Vec3& rot, bool flag) {
    GfBdatChrEnArrange* arrange = GfBdatChrEnArrange::sys();
    unsigned char* paramFp = GfDataBdat::getFP(BDAT_CHR_EnParam);
    CBdatWrapper fp(GfDataBdat::getFP(BDAT_RSC_En));
    unsigned short paramId = arrange->getChrEnArrangeParamID(id);
    unsigned short rscId = Bdat::getValCheck(paramFp, "ResourceID", paramId, 2);
    unsigned int level = static_cast<unsigned short>(arrange->getChrEnArrangeLv(id)) + a;
    GfInitParamEnemy param;
    param.m_paramId = paramId;
    param.m_arrangeId = id;
    param.m_fadeIn = flag;
    param.m_objId = rscId;
    param.m_priority = b;
    param.pad_ae = a;
    param.m_bdat = &fp;
    param.pad_ac = static_cast<int>(level) < 1 ? 1 : (level > 999 ? 999 : level);
    param.m_initialPos = pos;
    param.m_initialRot = rot;
    param.m_hasTransform = true;
    if (GfGameManager::isGameTypeIra() && GfGameManager::isScenarioGame() && GfGameManager::isClearGame() &&
        param.m_arrangeId == 0x5A8) {
        unsigned int lv = GfDataDriver::getLevel(0x11);
        unsigned int lv2 = GfDataDriver::getLevel(0x12);
        lv = lv < lv2 ? lv : lv2;
        unsigned int lv3 = GfDataDriver::getLevel(0x13);
        param.pad_ac = lv < lv3 ? lv : lv3;
    }
    if (GfGameManager::fn_7100305E50()) {
        param.m_createType = GF_CREATE_TYPE_SW2_7;
    }
    GF_OBJ_HANDLE* handle = createEnemy(param);
    if (handle == reinterpret_cast<GF_OBJ_HANDLE*>(-1)) {
        return reinterpret_cast<GF_OBJ_HANDLE*>(-1);
    }
    GfObjSetupEnemy* setup = mm::mtl::rttiCast<GfObjSetupEnemy>(GfObjManager::getObjInfo(handle)->m_setup);
    setup->m_enArrangeId = id;
    return handle;
}

GF_OBJ_HANDLE* GfObjFactory::createSmnEnemy(int id, const mm::Vec3& pos, const mm::Vec3& rot, bool flag) {
    GF_OBJ_HANDLE* handle = createGmkEnemy(id, 0, 0, pos, rot, flag);
    if (handle == reinterpret_cast<GF_OBJ_HANDLE*>(-1)) {
        return reinterpret_cast<GF_OBJ_HANDLE*>(-1);
    }
    {
        DataParamAcc acc(handle);
        if (acc.getSDataEnemy()->m_named) {
            GfObjUtil::destroy(handle);
            return reinterpret_cast<GF_OBJ_HANDLE*>(-1);
        }
    }
    GfObjSetupEnemy* setup = mm::mtl::rttiCast<GfObjSetupEnemy>(GfObjManager::getObjInfo(handle)->m_setup);
    setup->pad_b2 = 1;
    return handle;
}

GF_OBJ_HANDLE* GfObjFactory::createGmkEvent(const CBdatWrapper& bdat, int row) {
    GfObjManager* manager = GfObjManager::sys();
    if (manager == nullptr) {
        return reinterpret_cast<GF_OBJ_HANDLE*>(-1);
    }
    GfInitParamGimmick param;
    param.m_objId = row;
    param.m_name = reinterpret_cast<void*>(Bdat::getValCheck(bdat.m_fp, "name", row, 7));
    GF_OBJ_HANDLE* handle = manager->createGfObj(8, param);
    manager->addHandle(handle);
    GfObjSetup::createSetupParam(handle, param);
    GfObjUtil::addDebugName(handle);
    manager->callGfObjListener(IGfObjListener::OBJEVT(1), handle);
    return handle;
}

GF_OBJ_HANDLE* GfObjFactory::createGmkCollection(const CBdatWrapper& bdat, int row) {
    GfObjManager* manager = GfObjManager::sys();
    if (manager == nullptr) {
        return reinterpret_cast<GF_OBJ_HANDLE*>(-1);
    }
    GfInitParamGimmick param;
    param.m_objId = row;
    param.m_name = reinterpret_cast<void*>(Bdat::getValCheck(bdat.m_fp, "name", row, 7));
    GF_OBJ_HANDLE* handle = manager->createGfObj(8, param);
    manager->addHandle(handle);
    GfObjSetup::createSetupParam(handle, param);
    GfObjUtil::addDebugName(handle);
    manager->callGfObjListener(IGfObjListener::OBJEVT(1), handle);
    return handle;
}

GF_OBJ_HANDLE* GfObjFactory::createGmkMapGimmick(const CBdatWrapper& bdat, int row) {
    GfObjManager* manager = GfObjManager::sys();
    if (manager == nullptr) {
        return reinterpret_cast<GF_OBJ_HANDLE*>(-1);
    }
    GfInitParamGimmick param;
    param.m_objId = row;
    param.m_name = reinterpret_cast<void*>(Bdat::getValCheck(bdat.m_fp, "name", row, 7));
    param.m_layer = 0;
    GF_OBJ_HANDLE* handle = manager->createGfObj(8, param);
    manager->addHandle(handle);
    GfObjSetup::createSetupParam(handle, param);
    GfObjUtil::addDebugName(handle);
    manager->callGfObjListener(IGfObjListener::OBJEVT(1), handle);
    return handle;
}

GF_OBJ_HANDLE* GfObjFactory::createGmkBlade(const CBdatWrapper& bdat, int row, int index) {
    if (GfDataBlade::isCommonBlade(index)) {
        GfInitParamNpc param;
        param.m_objId = index;
        param.pad_90 = true;
        param.m_name = const_cast<char*>(GfDataBlade::getDebugName(index));
        return createNpc(param);
    }
    CBdatWrapper fp(GfDataNpc::getRscBdatFp(index));
    GfInitParamNpc param;
    param.m_objId = index;
    param.m_bdat = &fp;
    param.pad_90 = true;
    param.m_name = reinterpret_cast<void*>(Bdat::getValCheck(bdat.m_fp, "name", row, 7));
    GF_OBJ_HANDLE* handle = createNpc(param);
    if (handle == reinterpret_cast<GF_OBJ_HANDLE*>(-1)) {
        return reinterpret_cast<GF_OBJ_HANDLE*>(-1);
    }
    GfObjSetupNpc* setup = getSetupOf<GfObjSetupNpc>(GfObjManager::getObjInfo(handle), 6);
    unsigned short mot = Bdat::getValCheck(bdat.m_fp, "Mot", row, 2);
    if (mot) {
        int id = mot;
        const char* name = reinterpret_cast<const char*>(
            Bdat::getValCheck(Bdat::getFP("FLD_NpcMobMotionId"), "cmdName", id, 7));
        setup->m_stateName = name;
        if (setup->m_stateName.length() != 0) {
            setup->m_stateName[0] = 'S';
        }
    }
    return handle;
}

GF_OBJ_HANDLE* GfObjFactory::createFieldObj(const GfInitParamFobj& param) {
    GfObjManager* manager = GfObjManager::sys();
    if (manager == nullptr) {
        return reinterpret_cast<GF_OBJ_HANDLE*>(-1);
    }
    GF_ASSET_HANDLE* asset = GfAssetFactory::createAssetPackFobj(param);
    GF_OBJ_HANDLE* handle = manager->createGfObj(9, param);
    setupObjInfo(handle, asset, param);
    manager->addHandle(handle);
    GfObjSetup::createSetupParam(handle, param);
    GfObjUtil::addDebugName(handle);
    if (param.m_isDropItem) {
        GfFobjDropitem* item = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfFobjDropitem(handle);
        GfFobjManager::registFiledObj(item);
    }
    manager->callGfObjListener(IGfObjListener::OBJEVT(1), handle);
    return handle;
}

void fn_710060ACC0(GfAppendHandles& handles, GfInitParamWeapon& param, GfAppendInfo& info) {
    if (param.m_rightOnly) {
        if (static_cast<unsigned int>(info.m_appends[info.m_list].size()) != 0) {
            param.m_append = *info.m_appends[info.m_list][0];
            GF_OBJ_HANDLE* handle = fn_710060B460(param, param.m_driverHandle, param.pad_30);
            (handles.m_useSecond ? handles.m_secondHandles : handles.m_handles)[0] = handle;
        }
    } else if (!param.m_leftOnly) {
        for (unsigned int i = 0; i < static_cast<unsigned int>(info.m_appends[info.m_list].size()); i++) {
            param.m_append = *info.m_appends[info.m_list][i];
            GF_OBJ_HANDLE* handle = fn_710060B460(param, param.m_driverHandle, param.pad_30);
            (handles.m_useSecond ? handles.m_secondHandles : handles.m_handles)[i] = handle;
        }
    } else if (static_cast<unsigned int>(info.m_appends[info.m_list].size()) > 1) {
        param.m_append = *info.m_appends[info.m_list][1];
        GF_OBJ_HANDLE* handle = fn_710060B460(param, param.m_driverHandle, param.pad_30);
        (handles.m_useSecond ? handles.m_secondHandles : handles.m_handles)[1] = handle;
    }
}

GfAppendHandles* GfObjFactory::createDriverWeapon(GfInitParamWeapon& param) {
    GfAppendInfo info;
    DataParamAcc acc(param.m_driverHandle);
    GfAppendInfo* appendInfo;
    if (GfDataDriver::isIra(acc.isValid() && acc.getObjType() == 3 ? acc.getBdatId() : 0)) {
        appendInfo = GfObjUtil::getAppendInfo(param.m_parentHandle, GFATTACH(param.m_attach));
    } else if (param.m_driverHandle != reinterpret_cast<GF_OBJ_HANDLE*>(-1)) {
        unsigned int driver = acc.isValid() && acc.getObjType() == 3 ? acc.getBdatId() : 0;
        unsigned int blade = param.m_bladeId;
        if (blade == 0) {
            blade = acc.getBlade(param.m_bladeSet, false);
        }
        param.m_driverId = acc.isValid() && acc.getObjType() == 3 ? acc.getBdatId() : 0;
        GfAppendUtil::setupPartyBlade(GFATTACH(param.m_attach), param.m_parentHandle, param.m_objId, driver, blade);
        appendInfo = GfObjUtil::getAppendInfo(param.m_parentHandle, GFATTACH(param.m_attach));
    } else if (param.pad_30 == reinterpret_cast<GF_OBJ_HANDLE*>(-1)) {
        DataParamAcc driverAcc(3, param.m_driverId, GimmickType(0));
        unsigned int blade = param.m_bladeId;
        if (blade == 0) {
            blade = driverAcc.getBlade(param.m_bladeSet, false);
        }
        GfAppendUtil::setupWeapon(GFATTACH(param.m_attach), info, param.m_objId, param.m_driverId, blade,
                                  isEventActCreateType(param.m_createType));
        appendInfo = &info;
    } else {
        DataParamAcc driverAcc(param.pad_30);
        unsigned int blade = param.m_bladeId;
        if (blade == 0) {
            blade = driverAcc.getBlade(param.m_bladeSet, false);
        }
        if (driverAcc.getObjType() == 3) {
            param.m_driverId = driverAcc.isValid() && driverAcc.getObjType() == 3 ? driverAcc.getBdatId() : 0;
        }
        GfAppendUtil::setupWeapon(GFATTACH(param.m_attach), info, param.m_objId, param.m_driverId, blade,
                                  isEventActCreateType(param.m_createType));
        appendInfo = &info;
    }
    GfAppendHandles* handles = GfMountManager::getAppendHandles(param.m_parentHandle, GFATTACH(param.m_attach));
    if (handles == nullptr) {
        handles = &param.m_handles;
    } else {
        GF_OBJ_HANDLE* const* objs = handles->getObjHandles();
        for (int i = 0; i < 10; i++) {
            if (objs[i] != reinterpret_cast<GF_OBJ_HANDLE*>(-1)) {
                return handles;
            }
        }
    }
    bool second = appendInfo->m_list != 0;
    appendInfo->m_list = 1;
    handles->m_useSecond = true;
    fn_710060ACC0(*handles, param, *appendInfo);
    appendInfo->m_list = 0;
    handles->m_useSecond = false;
    fn_710060ACC0(*handles, param, *appendInfo);
    appendInfo->m_list = second;
    handles->m_useSecond = second;
    return handles;
}

GfAppendHandles* GfObjFactory::createEnemyBladeWeapon(GfInitParamWeapon& param, unsigned int id, GF_OBJ_HANDLE* owner,
                                                      GF_OBJ_HANDLE* blade) {
    if (param.m_noDriver) {
        GfAppendUtil::setupEnemyBladeWithNoDriver(GFATTACH(param.m_attach), param.m_parentHandle, param.m_bladeId, blade);
    } else {
        GfAppendUtil::setupEnemyBlade(GFATTACH(param.m_attach), param.m_parentHandle, id, owner, blade);
    }
    GfAppendInfo* found = GfObjUtil::getAppendInfo(param.m_parentHandle, GFATTACH(param.m_attach));
    GfAppendInfo info;
    GfAppendInfo* appendInfo = found == nullptr ? &info : found;
    GfAppendHandles* handles = GfMountManager::getAppendHandles(param.m_parentHandle, GFATTACH(param.m_attach));
    if (handles == nullptr) {
        handles = &param.m_handles;
    } else {
        GF_OBJ_HANDLE* const* objs = handles->getObjHandles();
        for (int i = 0; i < 10; i++) {
            if (objs[i] != reinterpret_cast<GF_OBJ_HANDLE*>(-1)) {
                return handles;
            }
        }
    }
    for (unsigned int i = 0; i < static_cast<unsigned int>(appendInfo->m_appends[appendInfo->m_list].size()); i++) {
        param.m_append = *appendInfo->m_appends[appendInfo->m_list][i];
        GF_OBJ_HANDLE* handle = fn_710060B460(param, owner, blade);
        if (handles != nullptr) {
            (handles->m_useSecond ? handles->m_secondHandles : handles->m_handles)[i] = handle;
        }
    }
    return handles;
}

GF_OBJ_HANDLE* GfObjFactory::createEnWeapon(GfInitParamEnWeapon& param) {
    GfObjManager* manager = GfObjManager::sys();
    GF_ASSET_HANDLE* asset;
    if (manager == nullptr ||
        (asset = GfAssetFactory::createAssetPackEnWeapon(param)) == reinterpret_cast<GF_ASSET_HANDLE*>(-1)) {
        return reinterpret_cast<GF_OBJ_HANDLE*>(-1);
    }
    GF_OBJ_HANDLE* handle = manager->createGfObj(12, param);
    setupObjInfo(handle, asset, param);
    unsigned short mountIndex = param.m_append.getMountIndex();
    if (handle != reinterpret_cast<GF_OBJ_HANDLE*>(-1)) {
        if (GFOBJ_INFO* info = GfObjManager::getObjInfo(handle)) {
            info->m_mounts[0].m_appendIndex = mountIndex;
        }
    }
    manager->addHandle(handle);
    GfObjSetup::createSetupParam(handle, param);
    if (isEventCreateType(param.m_createType) || isEventActCreateType(param.m_createType)) {
        GfAppendUtil::setupEventActEnemy(param.m_attach, handle, param.getEnArrangeID());
    } else {
        GfAppendUtil::setupEnemy(param.m_attach, handle, param.getEnArrangeID(), param.m_ownerHandle);
    }
    GfObjUtil::addDebugName(handle);
    manager->callGfObjListener(IGfObjListener::OBJEVT(1), handle);
    return handle;
}

GF_OBJ_HANDLE* GfObjFactory::createBelonging(GfInitParamBelonging& param) {
    GfObjManager* manager = GfObjManager::sys();
    GF_ASSET_HANDLE* asset;
    if (manager == nullptr ||
        (asset = GfAssetFactory::createAssetPackBelonging(param)) == reinterpret_cast<GF_ASSET_HANDLE*>(-1)) {
        return reinterpret_cast<GF_OBJ_HANDLE*>(-1);
    }
    GF_OBJ_HANDLE* handle = manager->createGfObj(13, param);
    setupObjInfo(handle, asset, param);
    unsigned short mountIndex = param.m_append.getMountIndex();
    if (handle != reinterpret_cast<GF_OBJ_HANDLE*>(-1)) {
        if (GFOBJ_INFO* info = GfObjManager::getObjInfo(handle)) {
            info->m_mounts[2].m_appendIndex = mountIndex;
        }
    }
    manager->addHandle(handle);
    GfObjSetup::createSetupParam(handle, param);
    if (param.m_isForDriver) {
        GfAppendUtil::setupBelongingForDriver(handle, *param.m_driverParam);
    } else {
        GfAppendUtil::setupBelonging(handle, param.m_belongingValues[0], param.m_belongingValues[1],
                                     param.m_belongingValues[2], param.m_belongingValues[3]);
    }
    GfObjUtil::addDebugName(handle);
    manager->callGfObjListener(IGfObjListener::OBJEVT(1), handle);
    return handle;
}

GF_OBJ_HANDLE* GfObjFactory::createExtraModel(GfInitParamExtra& param) {
    GfObjManager* manager = GfObjManager::sys();
    GF_ASSET_HANDLE* asset;
    if (manager == nullptr ||
        (asset = GfAssetFactory::createAssetPackExtra(param)) == reinterpret_cast<GF_ASSET_HANDLE*>(-1)) {
        return reinterpret_cast<GF_OBJ_HANDLE*>(-1);
    }
    GF_OBJ_HANDLE* handle = manager->createGfObj(14, param);
    setupObjInfo(handle, asset, param);
    unsigned short mountIndex = param.m_append.getMountIndex();
    if (handle != reinterpret_cast<GF_OBJ_HANDLE*>(-1)) {
        if (GFOBJ_INFO* info = GfObjManager::getObjInfo(handle)) {
            info->m_mounts[1].m_appendIndex = mountIndex;
        }
    }
    manager->addHandle(handle);
    GfObjSetup::createSetupParam(handle, param);
    GfAppendUtil::setupExtraModel(handle, param.m_parentHandle);
    GfObjUtil::addDebugName(handle);
    manager->callGfObjListener(IGfObjListener::OBJEVT(1), handle);
    return handle;
}

GF_OBJ_HANDLE* GfObjFactory::createEventObj(const GfInitParamEventObj& param) {
    GfObjManager* manager = GfObjManager::sys();
    if (manager == nullptr) {
        return reinterpret_cast<GF_OBJ_HANDLE*>(-1);
    }
    GF_ASSET_HANDLE* asset = GfAssetFactory::createAssetPackEventObj(param);
    GF_OBJ_HANDLE* handle = manager->createGfObj(11, param);
    setupObjInfo(handle, asset, param);
    manager->addHandle(handle);
    GfObjSetupEventObj* setup = static_cast<GfObjSetupEventObj*>(GfObjSetup::createSetupParam(handle, param));
    GfAssetManager::setModelInfo(asset, setup->m_arcName.m_str);
    GfObjUtil::addDebugName(handle);
    manager->callGfObjListener(IGfObjListener::OBJEVT(1), handle);
    return handle;
}

GF_OBJ_HANDLE* GfObjFactory::createUiObj(const GfInitParamUiObj& param) {
    GfObjManager* manager = GfObjManager::sys();
    if (manager == nullptr) {
        return reinterpret_cast<GF_OBJ_HANDLE*>(-1);
    }
    GF_ASSET_HANDLE* asset = GfAssetFactory::createAssetPackUiObj(param);
    GF_OBJ_HANDLE* handle = manager->createGfObj(15, param);
    setupObjInfo(handle, asset, param);
    manager->addHandle(handle);
    GfObjSetup::createSetupParam(handle, param);
    GfObjUtil::addDebugName(handle);
    manager->callGfObjListener(IGfObjListener::OBJEVT(1), handle);
    return handle;
}

GF_OBJ_HANDLE* GfObjFactory::createDummyMover() {
    GfObjManager* manager = GfObjManager::sys();
    if (manager == nullptr) {
        return reinterpret_cast<GF_OBJ_HANDLE*>(-1);
    }
    GfInitParamEventObj param;
    param.m_createType = GF_CREATE_TYPE_EVENT_MODEL;
    param.m_fadeIn = false;
    GF_OBJ_HANDLE* handle = manager->createGfObj(11, param);
    setupObjInfo(handle, reinterpret_cast<GF_ASSET_HANDLE*>(-1), param);
    manager->addHandle(handle);
    GfObjSetup::createSetupParam(handle, param);
    GfObjUtil::addDebugName(handle);
    manager->callGfObjListener(IGfObjListener::OBJEVT(1), handle);
    return handle;
}

void addExtendPackingSoundTrigger(GF_ASSET_HANDLE* asset, GfFileIdx file, GfExtendPacking* packing) {
    if (packing == nullptr) {
        return;
    }
    GfAssetResource* resource = GfAssetManager::getResource(asset, file, static_cast<GfAssetType>(0));
    if (resource == nullptr) {
        return;
    }
    arc::CArcData arc(resource->getAssetData());
    unsigned int files = arc.getFiles();
    for (unsigned int i = 0; i != files; i++) {
        const fw::ResSoundTrigger* trigger = fw::SoundResTriggerImporter::importBinary(arc.getFileAdr(i));
        if (trigger != nullptr) {
            packing->m_soundTriggers.push_back(trigger);
        }
    }
}

bool getSlopeIKLimit(GfObj* obj, float* pitch, float* roll) {
    switch (GfObjUtil::getObjType(obj->m_handle)) {
    case 3: {
        GfObjSetup* setup = GfObjUtil::getObjSetup(obj->m_handle);
        GfBdatChrDr* bdat = mm::mtl::PtrSingleton<GfBdatChrDr>::sys();
        unsigned int id = setup->m_bdatId;
        unsigned char limitPitch = bdat->getChrDrRotateLimitPitch(id);
        unsigned char limitRoll = bdat->getChrDrRotateLimitRoll(id);
        *pitch = limitPitch * 0.0174532924f;
        *roll = limitRoll * 0.0174532924f;
        return true;
    }
    case 4: {
        GfObjSetup* setup = GfObjUtil::getObjSetup(obj->m_handle);
        GfBdatChrBl* bdat = mm::mtl::PtrSingleton<GfBdatChrBl>::sys();
        unsigned int id = setup->m_bdatId;
        unsigned char limitPitch = bdat->getChrBlRotateLimitPitch(id);
        unsigned char limitRoll = bdat->getChrBlRotateLimitRoll(id);
        *pitch = limitPitch * 0.0174532924f;
        *roll = limitRoll * 0.0174532924f;
        return true;
    }
    }
    return false;
}

bool GfObjFactory::destroyObjHandle(GF_OBJ_HANDLE* handle) {
    GFOBJ_INFO* info = GfObjManager::getObjInfo(handle);
    GfAssetManager::destroy(info->m_assetHandle);
    info->m_assetHandle = reinterpret_cast<GF_ASSET_HANDLE*>(-1);
    if (GfObjManager* manager = GfObjManager::sys()) {
        manager->callGfObjListener(IGfObjListener::OBJEVT(4), handle);
    }
    if (info->m_obj != nullptr) {
        info->m_obj->setTerminate();
        info->m_obj = nullptr;
    }
    return true;
}

void GfObjFactory::rebuildAssetHandle(GF_OBJ_HANDLE* handle) {
    GFOBJ_INFO* info = GfObjManager::getObjInfo(handle);
    if (info->m_assetHandle == reinterpret_cast<GF_ASSET_HANDLE*>(-1)) {
        return;
    }
    GfAssetManager::destroy(info->m_assetHandle);
    info->m_assetHandle = reinterpret_cast<GF_ASSET_HANDLE*>(-1);
    switch (GfObjUtil::getObjType(handle)) {
    case 3: {
        GfObjSetupDriver* setup = getSetupOf<GfObjSetupDriver>(GfObjManager::getObjInfo(handle), 3);
        fn_7100604C60(setup->m_param);
        GF_ASSET_HANDLE* asset = GfAssetFactory::createAssetPackDriver(setup->m_param);
        setupObjInfo(handle, asset, setup->m_param);
        break;
    }
    case 4: {
        GfObjSetupBlade* setup = getSetupOf<GfObjSetupBlade>(GfObjManager::getObjInfo(handle), 4);
        GF_ASSET_HANDLE* asset = GfAssetFactory::createAssetPackBlade(setup->m_param);
        if (handle != reinterpret_cast<GF_OBJ_HANDLE*>(-1)) {
            setupObjInfo(handle, asset, setup->m_param);
            int index = info->m_mounts[0].m_appendIndex;
            if (GFOBJ_INFO* newInfo = GfObjManager::getObjInfo(handle)) {
                newInfo->m_mounts[0].m_appendIndex = index;
            }
        }
        break;
    }
    case 10: {
        GfObjSetupWeapon* setup = getSetupOf<GfObjSetupWeapon>(GfObjManager::getObjInfo(handle), 10);
        GF_ASSET_HANDLE* asset = GfAssetFactory::createAssetPackWeapon(setup->m_param);
        if (handle != reinterpret_cast<GF_OBJ_HANDLE*>(-1)) {
            setupObjInfo(handle, asset, setup->m_param);
            int index = info->m_mounts[0].m_appendIndex;
            if (GFOBJ_INFO* newInfo = GfObjManager::getObjInfo(handle)) {
                newInfo->m_mounts[0].m_appendIndex = index;
            }
        }
        break;
    }
    default:
        break;
    }
}

void GfObjFactory::destroyObj(GF_OBJ_HANDLE* handle) {
    GfObjUtil::destroy(handle);
}

unsigned int GfInitParamEnWeapon::getEnArrangeID() const {
    return m_enArrangeId;
}

void fn_710061EE80(GF_OBJ_HANDLE* handle) {
    GfObj* obj = GfObjUtil::getObj(handle);
    if (obj == nullptr) {
        return;
    }
    if (obj->m_components[gf::GFCOM_SLOT_BEHAVIOR] != nullptr && obj->m_components[gf::GFCOM_SLOT_BEHAVIOR]->getRTTI()->isKindOf(&GfComBehaviorSalvage::m_rtti)) {
        obj->getComponent<GfComBehaviorSalvage>(gf::GFCOM_SLOT_BEHAVIOR)->cleanup();
    }
    if (obj->m_components[gf::GFCOM_SLOT_ENV_SENSOR] != nullptr && obj->m_components[gf::GFCOM_SLOT_ENV_SENSOR]->getRTTI()->isKindOf(&GfComEnvSensor::m_rtti)) {
        obj->getComponent<GfComEnvSensor>(gf::GFCOM_SLOT_ENV_SENSOR)->cleanup();
    }
    if (obj->m_components[gf::GFCOM_SLOT_SOUND] != nullptr && obj->m_components[gf::GFCOM_SLOT_SOUND]->getRTTI()->isKindOf(&GfComSound::m_rtti)) {
        obj->getComponent<GfComSound>(gf::GFCOM_SLOT_SOUND)->cleanup();
    }
    if (obj->m_components[gf::GFCOM_SLOT_EFFECT_CASTER] != nullptr && obj->m_components[gf::GFCOM_SLOT_EFFECT_CASTER]->getRTTI()->isKindOf(&GfComEffectCaster::m_rtti)) {
        obj->getComponent<GfComEffectCaster>(gf::GFCOM_SLOT_EFFECT_CASTER)->cleanup();
    }
    if (obj->m_components[gf::GFCOM_SLOT_IK] != nullptr && obj->m_components[gf::GFCOM_SLOT_IK]->getRTTI()->isKindOf(&GfComIK::m_rtti)) {
        obj->getComponent<GfComIK>(gf::GFCOM_SLOT_IK)->cleanup();
    }
    if (obj->m_components[gf::GFCOM_SLOT_ANIM] != nullptr && obj->m_components[gf::GFCOM_SLOT_ANIM]->getRTTI()->isKindOf(&GfComAsm::m_rtti)) {
        obj->getComponent<GfComAsm>(gf::GFCOM_SLOT_ANIM)->cleanup();
    }
    if (obj->m_components[gf::GFCOM_SLOT_MODEL] != nullptr && obj->m_components[gf::GFCOM_SLOT_MODEL]->getRTTI()->isKindOf(&GfComModel::m_rtti)) {
        obj->getComponent<GfComModel>(gf::GFCOM_SLOT_MODEL)->cleanup();
    }
    if (obj->m_components[gf::GFCOM_SLOT_TRANSFORM] != nullptr && obj->m_components[gf::GFCOM_SLOT_TRANSFORM]->getRTTI()->isKindOf(&GfComTransform::m_rtti)) {
        obj->getComponent<GfComTransform>(gf::GFCOM_SLOT_TRANSFORM)->cleanup();
    }
    if (obj->m_components[gf::GFCOM_SLOT_BEHAVIOR] != nullptr && obj->m_components[gf::GFCOM_SLOT_BEHAVIOR]->getRTTI()->isKindOf(&GfComBehaviorSalvage::m_rtti)) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_BEHAVIOR);
    }
    if (obj->m_components[gf::GFCOM_SLOT_ENV_SENSOR] != nullptr && obj->m_components[gf::GFCOM_SLOT_ENV_SENSOR]->getRTTI()->isKindOf(&GfComEnvSensor::m_rtti)) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_ENV_SENSOR);
    }
    if (obj->m_components[gf::GFCOM_SLOT_SOUND] != nullptr && obj->m_components[gf::GFCOM_SLOT_SOUND]->getRTTI()->isKindOf(&GfComSound::m_rtti)) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_SOUND);
    }
    if (obj->m_components[gf::GFCOM_SLOT_EFFECT_CASTER] != nullptr && obj->m_components[gf::GFCOM_SLOT_EFFECT_CASTER]->getRTTI()->isKindOf(&GfComEffectCaster::m_rtti)) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_EFFECT_CASTER);
    }
    if (obj->m_components[gf::GFCOM_SLOT_PROPERTY] != nullptr && obj->m_components[gf::GFCOM_SLOT_PROPERTY]->getRTTI()->isKindOf(&GfComProperty::m_rtti)) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_PROPERTY);
    }
    if (obj->m_components[gf::GFCOM_SLOT_IK] != nullptr && obj->m_components[gf::GFCOM_SLOT_IK]->getRTTI()->isKindOf(&GfComIK::m_rtti)) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_IK);
    }
    if (obj->m_components[gf::GFCOM_SLOT_ANIM] != nullptr && obj->m_components[gf::GFCOM_SLOT_ANIM]->getRTTI()->isKindOf(&GfComAsm::m_rtti)) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_ANIM);
    }
    if (obj->m_components[gf::GFCOM_SLOT_MODEL] != nullptr && obj->m_components[gf::GFCOM_SLOT_MODEL]->getRTTI()->isKindOf(&GfComModel::m_rtti)) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_MODEL);
    }
    if (obj->m_components[gf::GFCOM_SLOT_TRANSFORM] != nullptr && obj->m_components[gf::GFCOM_SLOT_TRANSFORM]->getRTTI()->isKindOf(&GfComTransform::m_rtti)) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_TRANSFORM);
    }
}

void fn_710061F2F0(GF_OBJ_HANDLE* handle) {
    GfObj* obj = GfObjUtil::getObj(handle);
    if (obj == nullptr) {
        return;
    }
    if (obj->m_components[gf::GFCOM_SLOT_BEHAVIOR] != nullptr && obj->m_components[gf::GFCOM_SLOT_BEHAVIOR]->getRTTI()->isKindOf(&GfComBehaviorUI::m_rtti)) {
        obj->getComponent<GfComBehaviorUI>(gf::GFCOM_SLOT_BEHAVIOR)->cleanup();
    }
    if (obj->m_components[gf::GFCOM_SLOT_SOUND] != nullptr && obj->m_components[gf::GFCOM_SLOT_SOUND]->getRTTI()->isKindOf(&GfComSound::m_rtti)) {
        obj->getComponent<GfComSound>(gf::GFCOM_SLOT_SOUND)->cleanup();
    }
    if (obj->m_components[gf::GFCOM_SLOT_DYNAMICS] != nullptr && obj->m_components[gf::GFCOM_SLOT_DYNAMICS]->getRTTI()->isKindOf(&GfComDynamics::m_rtti)) {
        obj->getComponent<GfComDynamics>(gf::GFCOM_SLOT_DYNAMICS)->cleanup();
    }
    if (obj->m_components[gf::GFCOM_SLOT_EFFECT_CASTER] != nullptr && obj->m_components[gf::GFCOM_SLOT_EFFECT_CASTER]->getRTTI()->isKindOf(&GfComEffectCaster::m_rtti)) {
        obj->getComponent<GfComEffectCaster>(gf::GFCOM_SLOT_EFFECT_CASTER)->cleanup();
    }
    if (obj->m_components[gf::GFCOM_SLOT_ANIM] != nullptr && obj->m_components[gf::GFCOM_SLOT_ANIM]->getRTTI()->isKindOf(&GfComAsm::m_rtti)) {
        obj->getComponent<GfComAsm>(gf::GFCOM_SLOT_ANIM)->cleanup();
    }
    if (obj->m_components[gf::GFCOM_SLOT_MODEL] != nullptr && obj->m_components[gf::GFCOM_SLOT_MODEL]->getRTTI()->isKindOf(&GfComModel::m_rtti)) {
        obj->getComponent<GfComModel>(gf::GFCOM_SLOT_MODEL)->cleanup();
    }
    if (obj->m_components[gf::GFCOM_SLOT_TRANSFORM] != nullptr && obj->m_components[gf::GFCOM_SLOT_TRANSFORM]->getRTTI()->isKindOf(&GfComTransform::m_rtti)) {
        obj->getComponent<GfComTransform>(gf::GFCOM_SLOT_TRANSFORM)->cleanup();
    }
    if (obj->m_components[gf::GFCOM_SLOT_BEHAVIOR] != nullptr && obj->m_components[gf::GFCOM_SLOT_BEHAVIOR]->getRTTI()->isKindOf(&GfComBehaviorUI::m_rtti)) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_BEHAVIOR);
    }
    if (obj->m_components[gf::GFCOM_SLOT_SOUND] != nullptr && obj->m_components[gf::GFCOM_SLOT_SOUND]->getRTTI()->isKindOf(&GfComSound::m_rtti)) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_SOUND);
    }
    if (obj->m_components[gf::GFCOM_SLOT_DYNAMICS] != nullptr && obj->m_components[gf::GFCOM_SLOT_DYNAMICS]->getRTTI()->isKindOf(&GfComDynamics::m_rtti)) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_DYNAMICS);
    }
    if (obj->m_components[gf::GFCOM_SLOT_EFFECT_CASTER] != nullptr && obj->m_components[gf::GFCOM_SLOT_EFFECT_CASTER]->getRTTI()->isKindOf(&GfComEffectCaster::m_rtti)) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_EFFECT_CASTER);
    }
    if (obj->m_components[gf::GFCOM_SLOT_PROPERTY] != nullptr && obj->m_components[gf::GFCOM_SLOT_PROPERTY]->getRTTI()->isKindOf(&GfComProperty::m_rtti)) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_PROPERTY);
    }
    if (obj->m_components[gf::GFCOM_SLOT_ANIM] != nullptr && obj->m_components[gf::GFCOM_SLOT_ANIM]->getRTTI()->isKindOf(&GfComAsm::m_rtti)) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_ANIM);
    }
    if (obj->m_components[gf::GFCOM_SLOT_MODEL] != nullptr && obj->m_components[gf::GFCOM_SLOT_MODEL]->getRTTI()->isKindOf(&GfComModel::m_rtti)) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_MODEL);
    }
    if (obj->m_components[gf::GFCOM_SLOT_TRANSFORM] != nullptr && obj->m_components[gf::GFCOM_SLOT_TRANSFORM]->getRTTI()->isKindOf(&GfComTransform::m_rtti)) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_TRANSFORM);
    }
}

void fn_710061F6E0(GF_OBJ_HANDLE* handle) {
    GfObj* obj = GfObjUtil::getObj(handle);
    if (obj == nullptr) {
        return;
    }
    GfGameUtil::resetFormationParam(handle);
    if (obj->m_components[gf::GFCOM_SLOT_ENV_SENSOR] != nullptr && obj->m_components[gf::GFCOM_SLOT_ENV_SENSOR]->getRTTI()->isKindOf(&GfComEnvSensor::m_rtti)) {
        obj->getComponent<GfComEnvSensor>(gf::GFCOM_SLOT_ENV_SENSOR)->cleanup();
    }
    if (obj->m_components[gf::GFCOM_SLOT_SOUND] != nullptr && obj->m_components[gf::GFCOM_SLOT_SOUND]->getRTTI()->isKindOf(&GfComSound::m_rtti)) {
        obj->getComponent<GfComSound>(gf::GFCOM_SLOT_SOUND)->cleanup();
    }
    if (obj->m_components[gf::GFCOM_SLOT_DYNAMICS] != nullptr && obj->m_components[gf::GFCOM_SLOT_DYNAMICS]->getRTTI()->isKindOf(&GfComDynamics::m_rtti)) {
        obj->getComponent<GfComDynamics>(gf::GFCOM_SLOT_DYNAMICS)->cleanup();
    }
    if (obj->m_components[gf::GFCOM_SLOT_EFFECT_CASTER] != nullptr && obj->m_components[gf::GFCOM_SLOT_EFFECT_CASTER]->getRTTI()->isKindOf(&GfComEffectCaster::m_rtti)) {
        obj->getComponent<GfComEffectCaster>(gf::GFCOM_SLOT_EFFECT_CASTER)->cleanup();
    }
    if (obj->m_components[gf::GFCOM_SLOT_WIND] != nullptr && obj->m_components[gf::GFCOM_SLOT_WIND]->getRTTI()->isKindOf(&GfComWind::m_rtti)) {
        obj->getComponent<GfComWind>(gf::GFCOM_SLOT_WIND)->cleanup();
    }
    if (obj->m_components[gf::GFCOM_SLOT_BEHAVIOR] != nullptr && obj->m_components[gf::GFCOM_SLOT_BEHAVIOR]->getRTTI()->isKindOf(&GfComBehaviorPc::m_rtti)) {
        obj->getComponent<GfComBehaviorPc>(gf::GFCOM_SLOT_BEHAVIOR)->cleanup();
    }
    if (obj->m_components[gf::GFCOM_SLOT_PROPERTY] != nullptr && obj->m_components[gf::GFCOM_SLOT_PROPERTY]->getRTTI()->isKindOf(&GfComPropertyPc::m_rtti)) {
        obj->getComponent<GfComPropertyPc>(gf::GFCOM_SLOT_PROPERTY)->cleanup();
    }
    if (obj->m_components[gf::GFCOM_SLOT_COLLIDER] != nullptr && obj->m_components[gf::GFCOM_SLOT_COLLIDER]->getRTTI()->isKindOf(&GfComCollider::m_rtti)) {
        obj->getComponent<GfComCollider>(gf::GFCOM_SLOT_COLLIDER)->cleanup();
    }
    if (obj->m_components[gf::GFCOM_SLOT_IK] != nullptr && obj->m_components[gf::GFCOM_SLOT_IK]->getRTTI()->isKindOf(&GfComIK::m_rtti)) {
        obj->getComponent<GfComIK>(gf::GFCOM_SLOT_IK)->cleanup();
    }
    if (obj->m_components[gf::GFCOM_SLOT_ANIM] != nullptr && obj->m_components[gf::GFCOM_SLOT_ANIM]->getRTTI()->isKindOf(&GfComAsm::m_rtti)) {
        obj->getComponent<GfComAsm>(gf::GFCOM_SLOT_ANIM)->cleanup();
    }
    if (obj->m_components[gf::GFCOM_SLOT_MODEL] != nullptr && obj->m_components[gf::GFCOM_SLOT_MODEL]->getRTTI()->isKindOf(&GfComModel::m_rtti)) {
        obj->getComponent<GfComModel>(gf::GFCOM_SLOT_MODEL)->cleanup();
    }
    if (obj->m_components[gf::GFCOM_SLOT_TRANSFORM] != nullptr && obj->m_components[gf::GFCOM_SLOT_TRANSFORM]->getRTTI()->isKindOf(&GfComTransform::m_rtti)) {
        obj->getComponent<GfComTransform>(gf::GFCOM_SLOT_TRANSFORM)->cleanup();
    }
    if (obj->m_components[gf::GFCOM_SLOT_ENV_SENSOR] != nullptr && obj->m_components[gf::GFCOM_SLOT_ENV_SENSOR]->getRTTI()->isKindOf(&GfComEnvSensor::m_rtti)) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_ENV_SENSOR);
    }
    if (obj->m_components[gf::GFCOM_SLOT_SOUND] != nullptr && obj->m_components[gf::GFCOM_SLOT_SOUND]->getRTTI()->isKindOf(&GfComSound::m_rtti)) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_SOUND);
    }
    if (obj->m_components[gf::GFCOM_SLOT_DYNAMICS] != nullptr && obj->m_components[gf::GFCOM_SLOT_DYNAMICS]->getRTTI()->isKindOf(&GfComDynamics::m_rtti)) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_DYNAMICS);
    }
    if (obj->m_components[gf::GFCOM_SLOT_EFFECT_CASTER] != nullptr && obj->m_components[gf::GFCOM_SLOT_EFFECT_CASTER]->getRTTI()->isKindOf(&GfComEffectCaster::m_rtti)) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_EFFECT_CASTER);
    }
    if (obj->m_components[gf::GFCOM_SLOT_WIND] != nullptr && obj->m_components[gf::GFCOM_SLOT_WIND]->getRTTI()->isKindOf(&GfComWind::m_rtti)) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_WIND);
    }
    if (obj->m_components[gf::GFCOM_SLOT_BEHAVIOR] != nullptr && obj->m_components[gf::GFCOM_SLOT_BEHAVIOR]->getRTTI()->isKindOf(&GfComBehaviorPc::m_rtti)) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_BEHAVIOR);
    }
    if (obj->m_components[gf::GFCOM_SLOT_PROPERTY] != nullptr && obj->m_components[gf::GFCOM_SLOT_PROPERTY]->getRTTI()->isKindOf(&GfComPropertyPc::m_rtti)) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_PROPERTY);
    }
    if (obj->m_components[gf::GFCOM_SLOT_COLLIDER] != nullptr && obj->m_components[gf::GFCOM_SLOT_COLLIDER]->getRTTI()->isKindOf(&GfComCollider::m_rtti)) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_COLLIDER);
    }
    if (obj->m_components[gf::GFCOM_SLOT_IK] != nullptr && obj->m_components[gf::GFCOM_SLOT_IK]->getRTTI()->isKindOf(&GfComIK::m_rtti)) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_IK);
    }
    if (obj->m_components[gf::GFCOM_SLOT_ANIM] != nullptr && obj->m_components[gf::GFCOM_SLOT_ANIM]->getRTTI()->isKindOf(&GfComAsm::m_rtti)) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_ANIM);
    }
    if (obj->m_components[gf::GFCOM_SLOT_MODEL] != nullptr && obj->m_components[gf::GFCOM_SLOT_MODEL]->getRTTI()->isKindOf(&GfComModel::m_rtti)) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_MODEL);
    }
    if (obj->m_components[gf::GFCOM_SLOT_TRANSFORM] != nullptr && obj->m_components[gf::GFCOM_SLOT_TRANSFORM]->getRTTI()->isKindOf(&GfComTransform::m_rtti)) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_TRANSFORM);
    }
}

void fn_710061FD20(GF_OBJ_HANDLE* handle) {
    GfObj* obj = GfObjUtil::getObj(handle);
    if (obj == nullptr) {
        return;
    }
    if (obj->m_components[gf::GFCOM_SLOT_BEHAVIOR] != nullptr && obj->m_components[gf::GFCOM_SLOT_BEHAVIOR]->getRTTI()->isKindOf(&GfComBehaviorUI::m_rtti)) {
        obj->getComponent<GfComBehaviorUI>(gf::GFCOM_SLOT_BEHAVIOR)->cleanup();
    }
    if (obj->m_components[gf::GFCOM_SLOT_SOUND] != nullptr && obj->m_components[gf::GFCOM_SLOT_SOUND]->getRTTI()->isKindOf(&GfComSound::m_rtti)) {
        obj->getComponent<GfComSound>(gf::GFCOM_SLOT_SOUND)->cleanup();
    }
    if (obj->m_components[gf::GFCOM_SLOT_EFFECT_CASTER] != nullptr && obj->m_components[gf::GFCOM_SLOT_EFFECT_CASTER]->getRTTI()->isKindOf(&GfComEffectCaster::m_rtti)) {
        obj->getComponent<GfComEffectCaster>(gf::GFCOM_SLOT_EFFECT_CASTER)->cleanup();
    }
    if (obj->m_components[gf::GFCOM_SLOT_DYNAMICS] != nullptr && obj->m_components[gf::GFCOM_SLOT_DYNAMICS]->getRTTI()->isKindOf(&GfComDynamics::m_rtti)) {
        obj->getComponent<GfComDynamics>(gf::GFCOM_SLOT_DYNAMICS)->cleanup();
    }
    if (obj->m_components[gf::GFCOM_SLOT_ANIM] != nullptr && obj->m_components[gf::GFCOM_SLOT_ANIM]->getRTTI()->isKindOf(&GfComAsm::m_rtti)) {
        obj->getComponent<GfComAsm>(gf::GFCOM_SLOT_ANIM)->cleanup();
    }
    if (obj->m_components[gf::GFCOM_SLOT_MODEL] != nullptr && obj->m_components[gf::GFCOM_SLOT_MODEL]->getRTTI()->isKindOf(&GfComModel::m_rtti)) {
        obj->getComponent<GfComModel>(gf::GFCOM_SLOT_MODEL)->cleanup();
    }
    if (obj->m_components[gf::GFCOM_SLOT_TRANSFORM] != nullptr && obj->m_components[gf::GFCOM_SLOT_TRANSFORM]->getRTTI()->isKindOf(&GfComTransform::m_rtti)) {
        obj->getComponent<GfComTransform>(gf::GFCOM_SLOT_TRANSFORM)->cleanup();
    }
    if (obj->m_components[gf::GFCOM_SLOT_BEHAVIOR] != nullptr && obj->m_components[gf::GFCOM_SLOT_BEHAVIOR]->getRTTI()->isKindOf(&GfComBehaviorUI::m_rtti)) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_BEHAVIOR);
    }
    if (obj->m_components[gf::GFCOM_SLOT_SOUND] != nullptr && obj->m_components[gf::GFCOM_SLOT_SOUND]->getRTTI()->isKindOf(&GfComSound::m_rtti)) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_SOUND);
    }
    if (obj->m_components[gf::GFCOM_SLOT_EFFECT_CASTER] != nullptr && obj->m_components[gf::GFCOM_SLOT_EFFECT_CASTER]->getRTTI()->isKindOf(&GfComEffectCaster::m_rtti)) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_EFFECT_CASTER);
    }
    if (obj->m_components[gf::GFCOM_SLOT_DYNAMICS] != nullptr && obj->m_components[gf::GFCOM_SLOT_DYNAMICS]->getRTTI()->isKindOf(&GfComDynamics::m_rtti)) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_DYNAMICS);
    }
    if (obj->m_components[gf::GFCOM_SLOT_PROPERTY] != nullptr && obj->m_components[gf::GFCOM_SLOT_PROPERTY]->getRTTI()->isKindOf(&GfComProperty::m_rtti)) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_PROPERTY);
    }
    if (obj->m_components[gf::GFCOM_SLOT_ANIM] != nullptr && obj->m_components[gf::GFCOM_SLOT_ANIM]->getRTTI()->isKindOf(&GfComAsm::m_rtti)) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_ANIM);
    }
    if (obj->m_components[gf::GFCOM_SLOT_MODEL] != nullptr && obj->m_components[gf::GFCOM_SLOT_MODEL]->getRTTI()->isKindOf(&GfComModel::m_rtti)) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_MODEL);
    }
    if (obj->m_components[gf::GFCOM_SLOT_TRANSFORM] != nullptr && obj->m_components[gf::GFCOM_SLOT_TRANSFORM]->getRTTI()->isKindOf(&GfComTransform::m_rtti)) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_TRANSFORM);
    }
}

void fn_7100620110(GF_OBJ_HANDLE* handle) {
    GfObj* obj = GfObjUtil::getObj(handle);
    if (obj == nullptr) {
        return;
    }
    GfGameUtil::resetFormationParam(handle);
    if (obj->m_components[gf::GFCOM_SLOT_PROPERTY] != nullptr && obj->m_components[gf::GFCOM_SLOT_PROPERTY]->getRTTI()->isKindOf(&TUnk_E3FD40::m_rtti)) {
        obj->getComponent<TUnk_E3FD40>(gf::GFCOM_SLOT_PROPERTY)->fn_71005BB1D0();
    }
    if (obj->m_components[gf::GFCOM_SLOT_BEHAVIOR] != nullptr && obj->m_components[gf::GFCOM_SLOT_BEHAVIOR]->getRTTI()->isKindOf(&GfComBehaviorWavePlayer::m_rtti)) {
        obj->getComponent<GfComBehaviorWavePlayer>(gf::GFCOM_SLOT_BEHAVIOR)->fn_71005A7D00();
    }
    if (obj->m_components[gf::GFCOM_SLOT_ENV_SENSOR] != nullptr && obj->m_components[gf::GFCOM_SLOT_ENV_SENSOR]->getRTTI()->isKindOf(&GfComEnvSensor::m_rtti)) {
        obj->getComponent<GfComEnvSensor>(gf::GFCOM_SLOT_ENV_SENSOR)->cleanup();
    }
    if (obj->m_components[gf::GFCOM_SLOT_SOUND] != nullptr && obj->m_components[gf::GFCOM_SLOT_SOUND]->getRTTI()->isKindOf(&GfComSound::m_rtti)) {
        obj->getComponent<GfComSound>(gf::GFCOM_SLOT_SOUND)->cleanup();
    }
    if (obj->m_components[gf::GFCOM_SLOT_EFFECT_CASTER] != nullptr && obj->m_components[gf::GFCOM_SLOT_EFFECT_CASTER]->getRTTI()->isKindOf(&GfComEffectCaster::m_rtti)) {
        obj->getComponent<GfComEffectCaster>(gf::GFCOM_SLOT_EFFECT_CASTER)->cleanup();
    }
    if (obj->m_components[gf::GFCOM_SLOT_DYNAMICS] != nullptr && obj->m_components[gf::GFCOM_SLOT_DYNAMICS]->getRTTI()->isKindOf(&GfComDynamics::m_rtti)) {
        obj->getComponent<GfComDynamics>(gf::GFCOM_SLOT_DYNAMICS)->cleanup();
    }
    if (obj->m_components[gf::GFCOM_SLOT_WIND] != nullptr && obj->m_components[gf::GFCOM_SLOT_WIND]->getRTTI()->isKindOf(&GfComWind::m_rtti)) {
        obj->getComponent<GfComWind>(gf::GFCOM_SLOT_WIND)->cleanup();
    }
    if (obj->m_components[gf::GFCOM_SLOT_BEHAVIOR] != nullptr && obj->m_components[gf::GFCOM_SLOT_BEHAVIOR]->getRTTI()->isKindOf(&GfComBehaviorPc::m_rtti)) {
        obj->getComponent<GfComBehaviorPc>(gf::GFCOM_SLOT_BEHAVIOR)->cleanup();
    }
    if (obj->m_components[gf::GFCOM_SLOT_PROPERTY] != nullptr && obj->m_components[gf::GFCOM_SLOT_PROPERTY]->getRTTI()->isKindOf(&GfComPropertyPc::m_rtti)) {
        obj->getComponent<GfComPropertyPc>(gf::GFCOM_SLOT_PROPERTY)->cleanup();
    }
    if (obj->m_components[gf::GFCOM_SLOT_COLLIDER] != nullptr && obj->m_components[gf::GFCOM_SLOT_COLLIDER]->getRTTI()->isKindOf(&GfComCollider::m_rtti)) {
        obj->getComponent<GfComCollider>(gf::GFCOM_SLOT_COLLIDER)->cleanup();
    }
    if (obj->m_components[gf::GFCOM_SLOT_IK] != nullptr && obj->m_components[gf::GFCOM_SLOT_IK]->getRTTI()->isKindOf(&GfComIK::m_rtti)) {
        obj->getComponent<GfComIK>(gf::GFCOM_SLOT_IK)->cleanup();
    }
    if (obj->m_components[gf::GFCOM_SLOT_ANIM] != nullptr && obj->m_components[gf::GFCOM_SLOT_ANIM]->getRTTI()->isKindOf(&GfComAsm::m_rtti)) {
        obj->getComponent<GfComAsm>(gf::GFCOM_SLOT_ANIM)->cleanup();
    }
    if (obj->m_components[gf::GFCOM_SLOT_MODEL] != nullptr && obj->m_components[gf::GFCOM_SLOT_MODEL]->getRTTI()->isKindOf(&GfComModel::m_rtti)) {
        obj->getComponent<GfComModel>(gf::GFCOM_SLOT_MODEL)->cleanup();
    }
    if (obj->m_components[gf::GFCOM_SLOT_TRANSFORM] != nullptr && obj->m_components[gf::GFCOM_SLOT_TRANSFORM]->getRTTI()->isKindOf(&GfComTransform::m_rtti)) {
        obj->getComponent<GfComTransform>(gf::GFCOM_SLOT_TRANSFORM)->cleanup();
    }
    if (obj->m_components[gf::GFCOM_SLOT_PROPERTY] != nullptr && obj->m_components[gf::GFCOM_SLOT_PROPERTY]->getRTTI()->isKindOf(&TUnk_E3FD40::m_rtti)) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_PROPERTY);
    }
    if (obj->m_components[gf::GFCOM_SLOT_BEHAVIOR] != nullptr && obj->m_components[gf::GFCOM_SLOT_BEHAVIOR]->getRTTI()->isKindOf(&GfComBehaviorWavePlayer::m_rtti)) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_BEHAVIOR);
    }
    if (obj->m_components[gf::GFCOM_SLOT_ENV_SENSOR] != nullptr && obj->m_components[gf::GFCOM_SLOT_ENV_SENSOR]->getRTTI()->isKindOf(&GfComEnvSensor::m_rtti)) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_ENV_SENSOR);
    }
    if (obj->m_components[gf::GFCOM_SLOT_SOUND] != nullptr && obj->m_components[gf::GFCOM_SLOT_SOUND]->getRTTI()->isKindOf(&GfComSound::m_rtti)) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_SOUND);
    }
    if (obj->m_components[gf::GFCOM_SLOT_EFFECT_CASTER] != nullptr && obj->m_components[gf::GFCOM_SLOT_EFFECT_CASTER]->getRTTI()->isKindOf(&GfComEffectCaster::m_rtti)) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_EFFECT_CASTER);
    }
    if (obj->m_components[gf::GFCOM_SLOT_DYNAMICS] != nullptr && obj->m_components[gf::GFCOM_SLOT_DYNAMICS]->getRTTI()->isKindOf(&GfComDynamics::m_rtti)) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_DYNAMICS);
    }
    if (obj->m_components[gf::GFCOM_SLOT_WIND] != nullptr && obj->m_components[gf::GFCOM_SLOT_WIND]->getRTTI()->isKindOf(&GfComWind::m_rtti)) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_WIND);
    }
    if (obj->m_components[gf::GFCOM_SLOT_BEHAVIOR] != nullptr && obj->m_components[gf::GFCOM_SLOT_BEHAVIOR]->getRTTI()->isKindOf(&GfComBehaviorPc::m_rtti)) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_BEHAVIOR);
    }
    if (obj->m_components[gf::GFCOM_SLOT_PROPERTY] != nullptr && obj->m_components[gf::GFCOM_SLOT_PROPERTY]->getRTTI()->isKindOf(&GfComPropertyPc::m_rtti)) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_PROPERTY);
    }
    if (obj->m_components[gf::GFCOM_SLOT_COLLIDER] != nullptr && obj->m_components[gf::GFCOM_SLOT_COLLIDER]->getRTTI()->isKindOf(&GfComCollider::m_rtti)) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_COLLIDER);
    }
    if (obj->m_components[gf::GFCOM_SLOT_IK] != nullptr && obj->m_components[gf::GFCOM_SLOT_IK]->getRTTI()->isKindOf(&GfComIK::m_rtti)) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_IK);
    }
    if (obj->m_components[gf::GFCOM_SLOT_ANIM] != nullptr && obj->m_components[gf::GFCOM_SLOT_ANIM]->getRTTI()->isKindOf(&GfComAsm::m_rtti)) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_ANIM);
    }
    if (obj->m_components[gf::GFCOM_SLOT_MODEL] != nullptr && obj->m_components[gf::GFCOM_SLOT_MODEL]->getRTTI()->isKindOf(&GfComModel::m_rtti)) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_MODEL);
    }
    if (obj->m_components[gf::GFCOM_SLOT_TRANSFORM] != nullptr && obj->m_components[gf::GFCOM_SLOT_TRANSFORM]->getRTTI()->isKindOf(&GfComTransform::m_rtti)) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_TRANSFORM);
    }
}

void fn_7100620850(GF_OBJ_HANDLE* handle) {
    GfObj* obj = GfObjUtil::getObj(handle);
    if (obj == nullptr) {
        return;
    }
    GfComSound* sound = obj->getComponent<GfComSound>(gf::GFCOM_SLOT_SOUND);
    GfComEffectCaster* caster = obj->getComponent<GfComEffectCaster>(gf::GFCOM_SLOT_EFFECT_CASTER);
    GfComProperty* property = obj->getComponent<GfComProperty>(gf::GFCOM_SLOT_PROPERTY);
    GfComAsm* anim = obj->getComponent<GfComAsm>(gf::GFCOM_SLOT_ANIM);
    GfComModel* model = obj->getComponent<GfComModel>(gf::GFCOM_SLOT_MODEL);
    GfComTransform* transform = obj->getComponent<GfComTransform>(gf::GFCOM_SLOT_TRANSFORM);
    GfComDynamics* dynamics = obj->getComponent<GfComDynamics>(gf::GFCOM_SLOT_DYNAMICS);
    if (dynamics != nullptr) {
        dynamics->cleanup();
    }
    if (sound != nullptr) {
        sound->cleanup();
    }
    if (caster != nullptr) {
        caster->cleanup();
    }
    if (anim != nullptr) {
        anim->cleanup();
    }
    if (model != nullptr) {
        model->cleanup();
    }
    if (transform != nullptr) {
        transform->cleanup();
    }
    if (dynamics != nullptr) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_DYNAMICS);
    }
    if (sound != nullptr) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_SOUND);
    }
    if (caster != nullptr) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_EFFECT_CASTER);
    }
    if (property != nullptr) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_PROPERTY);
    }
    if (anim != nullptr) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_ANIM);
    }
    if (model != nullptr) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_MODEL);
    }
    if (transform != nullptr) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_TRANSFORM);
    }
}

void fn_7100620AB0(GF_OBJ_HANDLE* handle) {
    GfObj* obj = GfObjUtil::getObj(handle);
    if (obj == nullptr) {
        return;
    }
    GfComSound* sound = obj->getComponent<GfComSound>(gf::GFCOM_SLOT_SOUND);
    GfComEffectCaster* caster = obj->getComponent<GfComEffectCaster>(gf::GFCOM_SLOT_EFFECT_CASTER);
    GfComBehaviorEnemy* behavior = obj->getComponent<GfComBehaviorEnemy>(gf::GFCOM_SLOT_BEHAVIOR);
    GfComPropertyEnemy* enemyProperty = obj->getComponent<GfComPropertyEnemy>(gf::GFCOM_SLOT_PROPERTY);
    GfComCollider* collider = obj->getComponent<GfComCollider>(gf::GFCOM_SLOT_COLLIDER);
    GfComAsm* anim = obj->getComponent<GfComAsm>(gf::GFCOM_SLOT_ANIM);
    GfComModel* model = obj->getComponent<GfComModel>(gf::GFCOM_SLOT_MODEL);
    GfComTransform* transform = obj->getComponent<GfComTransform>(gf::GFCOM_SLOT_TRANSFORM);
    GfComIK* ik = obj->getComponent<GfComIK>(gf::GFCOM_SLOT_IK);
    GfComEnvSensor* sensor = obj->getComponent<GfComEnvSensor>(gf::GFCOM_SLOT_ENV_SENSOR);
    GfComDynamics* dynamics = obj->getComponent<GfComDynamics>(gf::GFCOM_SLOT_DYNAMICS);
    GfComWind* wind = obj->getComponent<GfComWind>(gf::GFCOM_SLOT_WIND);
    GfComBehaviorWaveEnemy* waveBehavior = obj->getComponent<GfComBehaviorWaveEnemy>(gf::GFCOM_SLOT_BEHAVIOR);
    GfComPropertyWaveEnemy* waveProperty = obj->getComponent<GfComPropertyWaveEnemy>(gf::GFCOM_SLOT_PROPERTY);
    if (waveProperty != nullptr) {
        waveProperty->fn_71005B7CC0();
    }
    if (waveBehavior != nullptr) {
        waveBehavior->fn_71005A44D0();
    }
    if (dynamics != nullptr) {
        dynamics->cleanup();
    }
    if (wind != nullptr) {
        wind->cleanup();
    }
    if (sensor != nullptr) {
        sensor->cleanup();
    }
    if (sound != nullptr) {
        sound->cleanup();
    }
    if (caster != nullptr) {
        caster->cleanup();
    }
    if (behavior != nullptr) {
        behavior->cleanup();
    }
    if (enemyProperty != nullptr) {
        enemyProperty->cleanup();
    }
    if (ik != nullptr) {
        ik->cleanup();
    }
    if (collider != nullptr) {
        collider->cleanup();
    }
    if (anim != nullptr) {
        anim->cleanup();
    }
    if (model != nullptr) {
        model->cleanup();
    }
    if (transform != nullptr) {
        transform->cleanup();
    }
    if (waveProperty != nullptr) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_PROPERTY);
    }
    if (waveBehavior != nullptr) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_BEHAVIOR);
    }
    if (dynamics != nullptr) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_DYNAMICS);
    }
    if (wind != nullptr) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_WIND);
    }
    if (sensor != nullptr) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_ENV_SENSOR);
    }
    if (sound != nullptr) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_SOUND);
    }
    if (caster != nullptr) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_EFFECT_CASTER);
    }
    if (behavior != nullptr) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_BEHAVIOR);
    }
    if (enemyProperty != nullptr) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_PROPERTY);
    }
    if (ik != nullptr) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_IK);
    }
    if (collider != nullptr) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_COLLIDER);
    }
    if (anim != nullptr) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_ANIM);
    }
    if (model != nullptr) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_MODEL);
    }
    if (transform != nullptr) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_TRANSFORM);
    }
}

void fn_7100620FC0(GF_OBJ_HANDLE* handle) {
    GfObj* obj = GfObjUtil::getObj(handle);
    if (obj == nullptr) {
        return;
    }
    GfComSound* sound = obj->getComponent<GfComSound>(gf::GFCOM_SLOT_SOUND);
    GfComEffectCaster* caster = obj->getComponent<GfComEffectCaster>(gf::GFCOM_SLOT_EFFECT_CASTER);
    GfComBehaviorNpc* behavior = obj->getComponent<GfComBehaviorNpc>(gf::GFCOM_SLOT_BEHAVIOR);
    GfComCollider* collider = obj->getComponent<GfComCollider>(gf::GFCOM_SLOT_COLLIDER);
    GfComProperty* property = obj->getComponent<GfComProperty>(gf::GFCOM_SLOT_PROPERTY);
    GfComIK* ik = obj->getComponent<GfComIK>(gf::GFCOM_SLOT_IK);
    GfComAsm* anim = obj->getComponent<GfComAsm>(gf::GFCOM_SLOT_ANIM);
    GfComVisible* visible = obj->getComponent<GfComVisible>(gf::GFCOM_SLOT_MODEL);
    GfComModel* model = obj->getComponent<GfComModel>(gf::GFCOM_SLOT_MODEL);
    GfComTransform* transform = obj->getComponent<GfComTransform>(gf::GFCOM_SLOT_TRANSFORM);
    GfComDynamics* dynamics = obj->getComponent<GfComDynamics>(gf::GFCOM_SLOT_DYNAMICS);
    GfComWind* wind = obj->getComponent<GfComWind>(gf::GFCOM_SLOT_WIND);
    if (dynamics != nullptr) {
        dynamics->cleanup();
    }
    if (wind != nullptr) {
        wind->cleanup();
    }
    if (sound != nullptr) {
        sound->cleanup();
    }
    if (caster != nullptr) {
        caster->cleanup();
    }
    if (behavior != nullptr) {
        behavior->cleanup();
    }
    if (collider != nullptr) {
        collider->cleanup();
    }
    if (ik != nullptr) {
        ik->cleanup();
    }
    if (anim != nullptr) {
        anim->cleanup();
    }
    if (model != nullptr) {
        model->cleanup();
    } else if (visible != nullptr) {
        visible->cleanup();
    }
    if (transform != nullptr) {
        transform->cleanup();
    }
    if (dynamics != nullptr) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_DYNAMICS);
    }
    if (wind != nullptr) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_WIND);
    }
    if (sound != nullptr) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_SOUND);
    }
    if (caster != nullptr) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_EFFECT_CASTER);
    }
    if (behavior != nullptr) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_BEHAVIOR);
    }
    if (property != nullptr) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_PROPERTY);
    }
    if (collider != nullptr) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_COLLIDER);
    }
    if (ik != nullptr) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_IK);
    }
    if (anim != nullptr) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_ANIM);
    }
    if (model != nullptr) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_MODEL);
    } else if (visible != nullptr) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_MODEL);
    }
    if (transform != nullptr) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_TRANSFORM);
    }
}

void fn_7100621420(GF_OBJ_HANDLE* handle) {
    GfObj* obj = GfObjUtil::getObj(handle);
    if (obj == nullptr) {
        return;
    }
    GfComSound* sound = obj->getComponent<GfComSound>(gf::GFCOM_SLOT_SOUND);
    GfComProperty* property = obj->getComponent<GfComProperty>(gf::GFCOM_SLOT_PROPERTY);
    GfComAsm* anim = obj->getComponent<GfComAsm>(gf::GFCOM_SLOT_ANIM);
    GfComModel* model = obj->getComponent<GfComModel>(gf::GFCOM_SLOT_MODEL);
    GfComTransform* transform = obj->getComponent<GfComTransform>(gf::GFCOM_SLOT_TRANSFORM);
    GfComDynamics* dynamics = obj->getComponent<GfComDynamics>(gf::GFCOM_SLOT_DYNAMICS);
    if (dynamics != nullptr) {
        dynamics->cleanup();
    }
    if (sound != nullptr) {
        sound->cleanup();
    }
    if (anim != nullptr) {
        anim->cleanup();
    }
    if (model != nullptr) {
        model->cleanup();
    }
    if (transform != nullptr) {
        transform->cleanup();
    }
    if (dynamics != nullptr) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_DYNAMICS);
    }
    if (sound != nullptr) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_SOUND);
    }
    if (property != nullptr) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_PROPERTY);
    }
    if (anim != nullptr) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_ANIM);
    }
    if (model != nullptr) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_MODEL);
    }
    if (transform != nullptr) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_TRANSFORM);
    }
}

void fn_7100621630(GF_OBJ_HANDLE* handle) {
    GfObj* obj = GfObjUtil::getObj(handle);
    if (obj == nullptr) {
        return;
    }
    GfComEnvSensor* sensor = obj->getComponent<GfComEnvSensor>(gf::GFCOM_SLOT_ENV_SENSOR);
    GfComSound* sound = obj->getComponent<GfComSound>(gf::GFCOM_SLOT_SOUND);
    GfComEffectCaster* caster = obj->getComponent<GfComEffectCaster>(gf::GFCOM_SLOT_EFFECT_CASTER);
    GfComBehaviorMob* behavior = obj->getComponent<GfComBehaviorMob>(gf::GFCOM_SLOT_BEHAVIOR);
    GfComProperty* property = obj->getComponent<GfComProperty>(gf::GFCOM_SLOT_PROPERTY);
    GfComCollider* collider = obj->getComponent<GfComCollider>(gf::GFCOM_SLOT_COLLIDER);
    GfComIK* ik = obj->getComponent<GfComIK>(gf::GFCOM_SLOT_IK);
    GfComAsm* anim = obj->getComponent<GfComAsm>(gf::GFCOM_SLOT_ANIM);
    GfComVisible* visible = obj->getComponent<GfComVisible>(gf::GFCOM_SLOT_MODEL);
    GfComModel* model = obj->getComponent<GfComModel>(gf::GFCOM_SLOT_MODEL);
    GfComTransform* transform = obj->getComponent<GfComTransform>(gf::GFCOM_SLOT_TRANSFORM);
    GfComDynamics* dynamics = obj->getComponent<GfComDynamics>(gf::GFCOM_SLOT_DYNAMICS);
    GfComWind* wind = obj->getComponent<GfComWind>(gf::GFCOM_SLOT_WIND);
    if (dynamics != nullptr) {
        dynamics->cleanup();
    }
    if (wind != nullptr) {
        wind->cleanup();
    }
    if (sensor != nullptr) {
        sensor->cleanup();
    }
    if (sound != nullptr) {
        sound->cleanup();
    }
    if (caster != nullptr) {
        caster->cleanup();
    }
    if (behavior != nullptr) {
        behavior->cleanup();
    }
    if (collider != nullptr) {
        collider->cleanup();
    }
    if (ik != nullptr) {
        ik->cleanup();
    }
    if (anim != nullptr) {
        anim->cleanup();
    }
    if (model != nullptr) {
        model->cleanup();
    } else if (visible != nullptr) {
        visible->cleanup();
    }
    if (transform != nullptr) {
        transform->cleanup();
    }
    if (dynamics != nullptr) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_DYNAMICS);
    }
    if (wind != nullptr) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_WIND);
    }
    if (sensor != nullptr) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_ENV_SENSOR);
    }
    if (sound != nullptr) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_SOUND);
    }
    if (caster != nullptr) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_EFFECT_CASTER);
    }
    if (behavior != nullptr) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_BEHAVIOR);
    }
    if (property != nullptr) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_PROPERTY);
    }
    if (collider != nullptr) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_COLLIDER);
    }
    if (ik != nullptr) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_IK);
    }
    if (anim != nullptr) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_ANIM);
    }
    if (model != nullptr) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_MODEL);
    } else if (visible != nullptr) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_MODEL);
    }
    if (transform != nullptr) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_TRANSFORM);
    }
}

void fn_7100621AE0(GF_OBJ_HANDLE* handle) {
    GfObj* obj = GfObjUtil::getObj(handle);
    if (obj == nullptr) {
        return;
    }
    GfObjUtil::unmountFromBone(handle);
    if (obj->m_components[gf::GFCOM_SLOT_SOUND] != nullptr && obj->m_components[gf::GFCOM_SLOT_SOUND]->getRTTI()->isKindOf(&GfComSound::m_rtti)) {
        obj->getComponent<GfComSound>(gf::GFCOM_SLOT_SOUND)->cleanup();
    }
    if (obj->m_components[gf::GFCOM_SLOT_BEHAVIOR] != nullptr && obj->m_components[gf::GFCOM_SLOT_BEHAVIOR]->getRTTI()->isKindOf(&GfComBehaviorWaveWeapon::m_rtti)) {
        obj->getComponent<GfComBehaviorWaveWeapon>(gf::GFCOM_SLOT_BEHAVIOR)->fn_71005AA0C0();
    }
    if (obj->m_components[gf::GFCOM_SLOT_EFFECT_CASTER] != nullptr && obj->m_components[gf::GFCOM_SLOT_EFFECT_CASTER]->getRTTI()->isKindOf(&GfComEffectCaster::m_rtti)) {
        obj->getComponent<GfComEffectCaster>(gf::GFCOM_SLOT_EFFECT_CASTER)->cleanup();
    }
    if (obj->m_components[gf::GFCOM_SLOT_ANIM] != nullptr && obj->m_components[gf::GFCOM_SLOT_ANIM]->getRTTI()->isKindOf(&GfComAsm::m_rtti)) {
        obj->getComponent<GfComAsm>(gf::GFCOM_SLOT_ANIM)->cleanup();
    }
    if (obj->m_components[gf::GFCOM_SLOT_MODEL] != nullptr && obj->m_components[gf::GFCOM_SLOT_MODEL]->getRTTI()->isKindOf(&GfComModel::m_rtti)) {
        obj->getComponent<GfComModel>(gf::GFCOM_SLOT_MODEL)->cleanup();
    }
    if (obj->m_components[gf::GFCOM_SLOT_TRANSFORM] != nullptr && obj->m_components[gf::GFCOM_SLOT_TRANSFORM]->getRTTI()->isKindOf(&GfComTransform::m_rtti)) {
        obj->getComponent<GfComTransform>(gf::GFCOM_SLOT_TRANSFORM)->cleanup();
    }
    if (obj->m_components[gf::GFCOM_SLOT_SOUND] != nullptr && obj->m_components[gf::GFCOM_SLOT_SOUND]->getRTTI()->isKindOf(&GfComSound::m_rtti)) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_SOUND);
    }
    if (obj->m_components[gf::GFCOM_SLOT_PROPERTY] != nullptr && obj->m_components[gf::GFCOM_SLOT_PROPERTY]->getRTTI()->isKindOf(&GfComPropertyWaveWeapon::m_rtti)) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_PROPERTY);
    }
    if (obj->m_components[gf::GFCOM_SLOT_PROPERTY] != nullptr && obj->m_components[gf::GFCOM_SLOT_PROPERTY]->getRTTI()->isKindOf(&GfComProperty::m_rtti)) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_PROPERTY);
    }
    if (obj->m_components[gf::GFCOM_SLOT_MODEL] != nullptr && obj->m_components[gf::GFCOM_SLOT_MODEL]->getRTTI()->isKindOf(&GfComModel::m_rtti)) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_MODEL);
    }
    if (obj->m_components[gf::GFCOM_SLOT_TRANSFORM] != nullptr && obj->m_components[gf::GFCOM_SLOT_TRANSFORM]->getRTTI()->isKindOf(&GfComTransform::m_rtti)) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_TRANSFORM);
    }
    if (obj->m_components[gf::GFCOM_SLOT_ANIM] != nullptr && obj->m_components[gf::GFCOM_SLOT_ANIM]->getRTTI()->isKindOf(&GfComAsm::m_rtti)) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_ANIM);
    }
    if (obj->m_components[gf::GFCOM_SLOT_EFFECT_CASTER] != nullptr && obj->m_components[gf::GFCOM_SLOT_EFFECT_CASTER]->getRTTI()->isKindOf(&GfComEffectCaster::m_rtti)) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_EFFECT_CASTER);
    }
    if (obj->m_components[gf::GFCOM_SLOT_BEHAVIOR] != nullptr && obj->m_components[gf::GFCOM_SLOT_BEHAVIOR]->getRTTI()->isKindOf(&GfComBehaviorWaveWeapon::m_rtti)) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_BEHAVIOR);
    }
    if (obj->m_components[gf::GFCOM_SLOT_BEHAVIOR] != nullptr && obj->m_components[gf::GFCOM_SLOT_BEHAVIOR]->getRTTI()->isKindOf(&GfComBehaviorWeapon::m_rtti)) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_BEHAVIOR);
    }
}

void fn_7100621EB0(GF_OBJ_HANDLE* handle) {
    GfObj* obj = GfObjUtil::getObj(handle);
    if (obj == nullptr) {
        return;
    }
    GfObjUtil::unmountFromBone(handle);
    if (obj->m_components[gf::GFCOM_SLOT_SOUND] != nullptr && obj->m_components[gf::GFCOM_SLOT_SOUND]->getRTTI()->isKindOf(&GfComSound::m_rtti)) {
        obj->getComponent<GfComSound>(gf::GFCOM_SLOT_SOUND)->cleanup();
    }
    if (obj->m_components[gf::GFCOM_SLOT_EFFECT_CASTER] != nullptr && obj->m_components[gf::GFCOM_SLOT_EFFECT_CASTER]->getRTTI()->isKindOf(&GfComEffectCaster::m_rtti)) {
        obj->getComponent<GfComEffectCaster>(gf::GFCOM_SLOT_EFFECT_CASTER)->cleanup();
    }
    if (obj->m_components[gf::GFCOM_SLOT_ANIM] != nullptr && obj->m_components[gf::GFCOM_SLOT_ANIM]->getRTTI()->isKindOf(&GfComAsm::m_rtti)) {
        obj->getComponent<GfComAsm>(gf::GFCOM_SLOT_ANIM)->cleanup();
    }
    if (obj->m_components[gf::GFCOM_SLOT_MODEL] != nullptr && obj->m_components[gf::GFCOM_SLOT_MODEL]->getRTTI()->isKindOf(&GfComModel::m_rtti)) {
        obj->getComponent<GfComModel>(gf::GFCOM_SLOT_MODEL)->cleanup();
    }
    if (obj->m_components[gf::GFCOM_SLOT_TRANSFORM] != nullptr && obj->m_components[gf::GFCOM_SLOT_TRANSFORM]->getRTTI()->isKindOf(&GfComTransform::m_rtti)) {
        obj->getComponent<GfComTransform>(gf::GFCOM_SLOT_TRANSFORM)->cleanup();
    }
    if (obj->m_components[gf::GFCOM_SLOT_SOUND] != nullptr && obj->m_components[gf::GFCOM_SLOT_SOUND]->getRTTI()->isKindOf(&GfComSound::m_rtti)) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_SOUND);
    }
    if (obj->m_components[gf::GFCOM_SLOT_PROPERTY] != nullptr && obj->m_components[gf::GFCOM_SLOT_PROPERTY]->getRTTI()->isKindOf(&GfComProperty::m_rtti)) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_PROPERTY);
    }
    if (obj->m_components[gf::GFCOM_SLOT_MODEL] != nullptr && obj->m_components[gf::GFCOM_SLOT_MODEL]->getRTTI()->isKindOf(&GfComModel::m_rtti)) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_MODEL);
    }
    if (obj->m_components[gf::GFCOM_SLOT_TRANSFORM] != nullptr && obj->m_components[gf::GFCOM_SLOT_TRANSFORM]->getRTTI()->isKindOf(&GfComTransform::m_rtti)) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_TRANSFORM);
    }
    if (obj->m_components[gf::GFCOM_SLOT_ANIM] != nullptr && obj->m_components[gf::GFCOM_SLOT_ANIM]->getRTTI()->isKindOf(&GfComAsm::m_rtti)) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_ANIM);
    }
    if (obj->m_components[gf::GFCOM_SLOT_EFFECT_CASTER] != nullptr && obj->m_components[gf::GFCOM_SLOT_EFFECT_CASTER]->getRTTI()->isKindOf(&GfComEffectCaster::m_rtti)) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_EFFECT_CASTER);
    }
    if (obj->m_components[gf::GFCOM_SLOT_BEHAVIOR] != nullptr &&
        obj->m_components[gf::GFCOM_SLOT_BEHAVIOR]->getRTTI()->isKindOf(&GfComBehaviorWeapon::m_rtti)) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_BEHAVIOR);
    }
}

void fn_71006221D0(GF_OBJ_HANDLE* handle) {
    GfObj* obj = GfObjUtil::getObj(handle);
    if (obj == nullptr) {
        return;
    }
    GfObjUtil::unmountFromBone(handle);
    if (obj->m_components[gf::GFCOM_SLOT_EFFECT_CASTER] != nullptr && obj->m_components[gf::GFCOM_SLOT_EFFECT_CASTER]->getRTTI()->isKindOf(&GfComEffectCaster::m_rtti)) {
        obj->getComponent<GfComEffectCaster>(gf::GFCOM_SLOT_EFFECT_CASTER)->cleanup();
    }
    if (obj->m_components[gf::GFCOM_SLOT_ANIM] != nullptr && obj->m_components[gf::GFCOM_SLOT_ANIM]->getRTTI()->isKindOf(&GfComPackAnim::m_rtti)) {
        obj->getComponent<GfComPackAnim>(gf::GFCOM_SLOT_ANIM)->cleanup();
    }
    if (obj->m_components[gf::GFCOM_SLOT_MODEL] != nullptr && obj->m_components[gf::GFCOM_SLOT_MODEL]->getRTTI()->isKindOf(&GfComModel::m_rtti)) {
        obj->getComponent<GfComModel>(gf::GFCOM_SLOT_MODEL)->cleanup();
    }
    if (obj->m_components[gf::GFCOM_SLOT_TRANSFORM] != nullptr && obj->m_components[gf::GFCOM_SLOT_TRANSFORM]->getRTTI()->isKindOf(&GfComTransform::m_rtti)) {
        obj->getComponent<GfComTransform>(gf::GFCOM_SLOT_TRANSFORM)->cleanup();
    }
    if (obj->m_components[gf::GFCOM_SLOT_PROPERTY] != nullptr && obj->m_components[gf::GFCOM_SLOT_PROPERTY]->getRTTI()->isKindOf(&GfComProperty::m_rtti)) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_PROPERTY);
    }
    if (obj->m_components[gf::GFCOM_SLOT_MODEL] != nullptr && obj->m_components[gf::GFCOM_SLOT_MODEL]->getRTTI()->isKindOf(&GfComModel::m_rtti)) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_MODEL);
    }
    if (obj->m_components[gf::GFCOM_SLOT_TRANSFORM] != nullptr && obj->m_components[gf::GFCOM_SLOT_TRANSFORM]->getRTTI()->isKindOf(&GfComTransform::m_rtti)) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_TRANSFORM);
    }
    if (obj->m_components[gf::GFCOM_SLOT_ANIM] != nullptr && obj->m_components[gf::GFCOM_SLOT_ANIM]->getRTTI()->isKindOf(&GfComPackAnim::m_rtti)) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_ANIM);
    }
    if (obj->m_components[gf::GFCOM_SLOT_EFFECT_CASTER] != nullptr && obj->m_components[gf::GFCOM_SLOT_EFFECT_CASTER]->getRTTI()->isKindOf(&GfComEffectCaster::m_rtti)) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_EFFECT_CASTER);
    }
}

void fn_7100622440(GF_OBJ_HANDLE* handle) {
    GfObj* obj = GfObjUtil::getObj(handle);
    if (obj == nullptr) {
        return;
    }
    GfObjUtil::unmountFromBone(handle);
    if (obj->m_components[gf::GFCOM_SLOT_SOUND] != nullptr && obj->m_components[gf::GFCOM_SLOT_SOUND]->getRTTI()->isKindOf(&GfComSound::m_rtti)) {
        obj->getComponent<GfComSound>(gf::GFCOM_SLOT_SOUND)->cleanup();
    }
    if (obj->m_components[gf::GFCOM_SLOT_EFFECT_CASTER] != nullptr && obj->m_components[gf::GFCOM_SLOT_EFFECT_CASTER]->getRTTI()->isKindOf(&GfComEffectCaster::m_rtti)) {
        obj->getComponent<GfComEffectCaster>(gf::GFCOM_SLOT_EFFECT_CASTER)->cleanup();
    }
    if (obj->m_components[gf::GFCOM_SLOT_ANIM] != nullptr && obj->m_components[gf::GFCOM_SLOT_ANIM]->getRTTI()->isKindOf(&GfComAsm::m_rtti)) {
        obj->getComponent<GfComAsm>(gf::GFCOM_SLOT_ANIM)->cleanup();
    }
    if (obj->m_components[gf::GFCOM_SLOT_MODEL] != nullptr && obj->m_components[gf::GFCOM_SLOT_MODEL]->getRTTI()->isKindOf(&GfComModel::m_rtti)) {
        obj->getComponent<GfComModel>(gf::GFCOM_SLOT_MODEL)->cleanup();
    }
    if (obj->m_components[gf::GFCOM_SLOT_TRANSFORM] != nullptr && obj->m_components[gf::GFCOM_SLOT_TRANSFORM]->getRTTI()->isKindOf(&GfComTransform::m_rtti)) {
        obj->getComponent<GfComTransform>(gf::GFCOM_SLOT_TRANSFORM)->cleanup();
    }
    if (obj->m_components[gf::GFCOM_SLOT_SOUND] != nullptr && obj->m_components[gf::GFCOM_SLOT_SOUND]->getRTTI()->isKindOf(&GfComSound::m_rtti)) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_SOUND);
    }
    if (obj->m_components[gf::GFCOM_SLOT_PROPERTY] != nullptr && obj->m_components[gf::GFCOM_SLOT_PROPERTY]->getRTTI()->isKindOf(&GfComProperty::m_rtti)) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_PROPERTY);
    }
    if (obj->m_components[gf::GFCOM_SLOT_MODEL] != nullptr && obj->m_components[gf::GFCOM_SLOT_MODEL]->getRTTI()->isKindOf(&GfComModel::m_rtti)) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_MODEL);
    }
    if (obj->m_components[gf::GFCOM_SLOT_TRANSFORM] != nullptr && obj->m_components[gf::GFCOM_SLOT_TRANSFORM]->getRTTI()->isKindOf(&GfComTransform::m_rtti)) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_TRANSFORM);
    }
    if (obj->m_components[gf::GFCOM_SLOT_ANIM] != nullptr && obj->m_components[gf::GFCOM_SLOT_ANIM]->getRTTI()->isKindOf(&GfComAsm::m_rtti)) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_ANIM);
    }
    if (obj->m_components[gf::GFCOM_SLOT_EFFECT_CASTER] != nullptr && obj->m_components[gf::GFCOM_SLOT_EFFECT_CASTER]->getRTTI()->isKindOf(&GfComEffectCaster::m_rtti)) {
        obj->removeComponentLocal(gf::GFCOM_SLOT_EFFECT_CASTER);
    }
}

anm::Skeleton* fn_7100622A80(GF_ASSET_HANDLE* asset) {
    GfAssetResource* resource = GfAssetManager::getResource(asset, static_cast<GfFileIdx>(0x44), static_cast<GfAssetType>(0));
    if (resource == nullptr) {
        return nullptr;
    }
    if (GfAssetManager::getAssetPack(asset, static_cast<GfFileIdx>(0x44)) == nullptr) {
        return nullptr;
    }
    mm::mtl::FixStr<64> name = util::getNoPathExtName(resource->getAssetName());
    arc::CArcData arc(resource->getAssetData());
    return anm::SkeletonImporter::import(arc.getFileAdr((name + ".skl").m_str));
}

GfExtendPacking* fn_7100622B60(GF_ASSET_HANDLE* asset, const char* name, GfFileIdx skeletonFile,
                               const char* skeletonName, unsigned int count, const GfFileIdx* files,
                               const anm::Skeleton* srcSkeleton) {
    GfExtendPacking* packing = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfExtendPacking();
    GfAssetManager::setExtendResource(asset, 0, packing);
    arc::CArcData arcs[4];
    for (unsigned int i = 0; i < count; i++) {
        if (GfAssetResource* resource = GfAssetManager::getResource(asset, files[i], static_cast<GfAssetType>(0))) {
            arcs[i] = arc::CArcData(resource->getAssetData());
        }
    }
    anm::Skeleton* skeleton = fn_7100623040(asset, skeletonFile, skeletonName);
    if (skeleton != nullptr && arcs[0].m_data != nullptr) {
        if (anm::ResStateArray* states = anm::AsmImporter::import(arcs[0].getFileAdr(name))) {
            fw::AnimResAsmResolver resolver(*getAllocator(ALLOCATOR(0)));
            resolver.resolvePackFiles(*states, count, arcs);
            resolver.bindSkeleton(skeleton, srcSkeleton);
            anm::Factory::createASMResource(*states, resolver, *getAllocator(ALLOCATOR(11)), &packing->m_pResASM);
            return packing;
        }
    }
    return nullptr;
}

void fn_7100622D20(GF_OBJ_HANDLE* handle, GfExtendPacking* packing) {
    if (packing == nullptr) {
        return;
    }
    GfAssetResource* eab = GfObjUtil::getResourceEab(handle);
    fw::EffectResData::SetupInfo info;
    info.m_allocator = getAllocator(ALLOCATOR(0));
    if (eab != nullptr && eab->getAssetData() != nullptr && eab->getAssetSize() != 0) {
        fw::EffectResData::SetupInfo::Table table = {static_cast<fw::EffectAnnotationTbl*>(eab->getAssetData()),
                                                     eab->getAssetSize()};
        info.m_tables.push_back(table);
    }
    mm::mtl::FixedVector<unsigned int, 256> hashes;
    mm::mtl::FixedVector<const char*, 128> files;
    GF_ASSET_HANDLE* asset = GfObjUtil::getAssetHandle(handle);
    GfAssetManager::getFileNameByExt(files, asset, ".wieab");
    for (const char* name : files) {
        GfAssetResource* res = GfAssetManager::getResource(asset, name);
        if (res == nullptr) {
            continue;
        }
        unsigned int hash = mm::mtl::hashStrCrc(res->getAssetName());
        if (std::find(hashes.begin(), hashes.end(), hash) != hashes.end()) {
            continue;
        }
        hashes.push_back(hash);
        if (eab != nullptr && res != nullptr && strcmp(eab->getAssetName(), res->getAssetName()) == 0) {
            res = nullptr;
        }
        if (eab != nullptr && res != nullptr) {
            if (eab->getAssetName()[0xb] != res->getAssetName()[0xb] ||
                eab->getAssetName()[0xc] != res->getAssetName()[0xc]) {
                res = nullptr;
            }
        }
        if (res != nullptr && res->getAssetData() != nullptr && res->getAssetSize() != 0) {
            fw::EffectResData::SetupInfo::Table table = {static_cast<fw::EffectAnnotationTbl*>(res->getAssetData()),
                                                         res->getAssetSize()};
            info.m_tables.push_back(table);
        }
    }
    if (info.m_tables.size() != 0) {
        packing->m_pEffectResData = fw::EffectResData::createEffectResData(info);
    }
}

anm::Skeleton* fn_7100623040(GF_ASSET_HANDLE* asset, GfFileIdx file, const char* name) {
    GfAssetResource* resource = GfAssetManager::getResource(asset, file, static_cast<GfAssetType>(0));
    if (resource == nullptr) {
        return nullptr;
    }
    arc::CArcData arc(resource->getAssetData());
    if (name != nullptr && arc.m_data != nullptr) {
        void* data = arc.getFileAdr(name);
        if (data == nullptr) {
            return nullptr;
        }
        return anm::SkeletonImporter::import(data);
    }
    return anm::SkeletonImporter::import(resource->getAssetData());
}

anm::Skeleton* fn_71006234B0(GF_ASSET_HANDLE* asset, GfFileIdx file) {
    GfAssetResource* resource = GfAssetManager::getResource(asset, file, static_cast<GfAssetType>(0));
    if (resource == nullptr) {
        return nullptr;
    }
    GfAssetPack* pack = GfAssetManager::getAssetPack(asset, file);
    arc::CArcData arc(resource->getAssetData());
    return anm::SkeletonImporter::import(arc.getFileAdr((mm::mtl::FixStr<32>(pack->pad_258) + ".skl").m_str));
}

void fn_7100623590(GF_OBJ_HANDLE* handle, GfFileIdx file, GfFileIdx skeletonFile, const char* name, float scale,
                   bool flag) {
    GfObjAcc acc(handle);
    GfComModel* model = acc.getObj()->getComponent<GfComModel>(gf::GFCOM_SLOT_MODEL);
    GfComModel::SetupInfo info;
    info.m_file = file;
    info.m_skeleton = skeletonFile >= 0 ? fn_7100623040(acc.getAssetHandle(), skeletonFile, name) : nullptr;
    info.m_handle = acc.getAssetHandle();
    info.m_arg = acc.getView();
    info.m_scale = scale;
    info.pad_20 = flag;
    model->setup(info);
    if (acc.testFlag(0x16)) {
        acc.setRenderCameraFade(true);
    }
    if (acc.testFlag(0x17)) {
        acc.setEnableCollideModelClip(true);
    }
}

void fn_7100541A00(GfObj* obj, const mm::Vec3& pos, const mm::Vec3& rot) {
    GfComTransform* transform = obj->getComponent<GfComTransform>(gf::GFCOM_SLOT_TRANSFORM);
    GfComTransform::SetupInfo info;
    info.frame_max = 1;
    info.childFrame = false;
    info.position = pos;
    mm::Vec3 half = mm::Vec3(rot) * 0.5f;
    float sx = ::sinf(half.x);
    float cx = ::cosf(half.x);
    float sy = ::sinf(half.y);
    float cy = ::cosf(half.y);
    float sz = ::sinf(half.z);
    float cz = ::cosf(half.z);
    info.rotation.x = sx * cy * cz - cx * sy * sz;
    info.rotation.y = cx * sy * cz + sx * cy * sz;
    info.rotation.z = cx * cy * sz - sx * sy * cz;
    info.rotation.w = cx * cy * cz + sx * sy * sz;
    transform->setup(info);
}

void fn_7100626980(GfObj* obj, unsigned int kind, float value) {
    GfObjAcc acc(obj->m_handle);
    if (GfComEffectCaster* caster = obj->getComponent<GfComEffectCaster>(gf::GFCOM_SLOT_EFFECT_CASTER)) {
        GfComEffectCaster::SetupInfo info;
        info.m_asset = acc.getAssetHandle();
        info.m_layer = caster->getLayer();
        info.m_viewnum = acc.getView();
        info.m_kind = kind;
        info.m_effectScale = value;
        caster->setup(info);
    }
}

void fn_7100626A30(GfObj* obj, GfFileIdx file, const char* name, bool high) {
    GF_ASSET_HANDLE* asset = GfObjUtil::getAssetHandle(obj->m_handle);
    GfComDynamics* dynamics = obj->getComponent<GfComDynamics>(gf::GFCOM_SLOT_DYNAMICS);
    GfComDynamics::SetupInfo info;
    info.colObj = nullptr;
    info.res = nullptr;
    info.level = 6;
    if (GfAssetResource* resource = GfAssetManager::getResource(asset, file, static_cast<GfAssetType>(0))) {
        void* data = resource->getAssetData();
        if (name != nullptr) {
            arc::CArcData arc(data);
            data = arc.getFileAdr(name);
        }
        info.res = skd::DynamicsImporter::import(data);
        if (high) {
            info.level = 30;
        }
    }
    dynamics->setup(info);
}

void fn_7100626B40(GF_OBJ_HANDLE* handle) {
    DataParamAcc acc(handle);
    if (acc.isValid() && acc.getObjType() == 3) {
        switch (acc.getBdatId()) {
        case 1:
            GfGameUtil::dispRexCrystal(handle, GfGameUtil::isDispRexCrystal());
            break;
        case 8:
            GfGameUtil::dispMetsuCrystal(handle, GfGameUtil::isDispMetsuCrystal());
            break;
        case 0x11:
            GfGameUtil::dispLauraMedal(handle, GfGameUtil::isDispLauraMedal());
            break;
        case 0x14:
            fn_7100626DE0(handle);
            break;
        }
    }
}

void fn_7100626DE0(GF_OBJ_HANDLE* handle) {
    GfObjAcc acc(handle);
    acc.setupExtraParts();
    if (strstr(GfObjUtil::getModelBaseName(handle), "np100201") != nullptr) {
        GfGameUtil::dispMetsuCrystal(handle, GfGameUtil::isDispMetsuCrystal());
    }
    if (strstr(GfObjUtil::getModelBaseName(handle), "np100101") != nullptr) {
        GfGameUtil::dispSinMask(handle, GfGameUtil::isDispSinMask());
    }
    if (strstr(GfObjUtil::getModelBaseName(handle), "pc700401") != nullptr) {
        GfGameUtil::dispSinMask(handle, GfGameUtil::isDispSinMask());
    }
}

}  // namespace gf
