#include "classes/gf/GfFieldSound.h"
#include "classes/gf/GfFieldBgm.h"
#include "classes/gf/GfFieldMapSe.h"
#include "classes/gf/GfSound.h"
#include "classes/gf/GfWeapon.h"
#include "classes/gf/GfFieldSound.h"
#include "classes/gf/GfFieldBgm.h"
#include "classes/gf/GfFieldMapSe.h"
#include "classes/gf/GfSound.h"
#include "classes/gf/GfWeapon.h"
#include "classes/gf/GfAllocator.h"
#include "classes/gf/GfGameManager.h"
#include "classes/gf/GfInfo.h"
#include "classes/fw/FrameworkMemory.h"
#include "classes/fw/SoundManager.h"
#include "classes/fw/SoundPack.h"
#include "classes/fw/SoundResource.h"
#include "gf/GfDataMap.h"
#include "gf/GfDataSound.h"
#include "gf/GfSetupParam.h"
#include "gf/GfUtil.h"
#include <string.h>
#include "gf/GfGameUtil.h"
#include "gf/FileStaticVec3.h"   // Switch 2: these units construct its two constants

namespace gf {

namespace _gffsn {
// the common SE pack's name (1.0.0's symbol)
const char* s_szCommonName = "se_fld_allmap";
// 2.0.0's symbols name it. The common SE pack's name in the DLC game (createCommonSound picks it when
// GfFieldSound::s_bReadSeIra is set).
const char* s_szCommonNameDlc = "dlc_fld_allmap";
}  // namespace _gffsn

// 2.0.0's symbols name it. GfSetupParam's DLC flag, which initialize and createCommonSound store; getSePackName and
// createMapSound pick the DLC pack names by it.
bool GfFieldSound::s_bReadSeIra;

inline void GfFieldSound::SoundDlc::setupWithMicroThread(const char* name) {
    destroy();
    m_path = "sound/se/";
    m_path += name;
    m_path += ".xsp";
    m_name = name;
    fw::SoundResource::SetupInfo info;
    info.maxSound = 0x80;
    info.category = 3;
    info.priority = 0;
    m_resource = fw::SoundResource::request(fw::FrameworkMemory::getAllocator(8), m_path.m_str, info,
                                            static_cast<fw::LOAD_PRIO>(10));
    if (m_resource != nullptr) {
        // Switch 2: loads the resource's sound bank ("<file>.bnk") first
        mm::mtl::FixStr<128> bank(m_resource->m_path.m_str);
        fw::SoundManager::get()->fn_7100197380(bank);
        bank += ".bnk";
        fw::SoundManager::get()->fn_71001987C0(bank.m_str, 0);
        while (!m_resource->valid()) {
            GfSleep(1);
        }
        if (fw::SoundManager* manager = fw::SoundManager::get()) {
            m_pack = manager->findPack(m_name.m_str, nullptr);
        }
    }
}

inline void GfFieldSound::getMapSeFile(mm::mtl::FixStr<128>& path, const char* name) {
    mm::mtl::FixStr<64> file;
    if (s_bReadSeIra) {
        file.format("dlc_%s", name);
    } else {
        file.format("se_fld_%s", name);
    }
    GfDataSound::getFullPath(path, file.m_str);
}

void GfFieldSound::initialize(const GfSetupParam& param) {
    s_bReadSeIra = param.m_dlcCameraParam;
    if (GfSound* sound = GfSound::get()) {
        m_categoryHandle = sound->createCategoryHandle();
        m_mapjumpCategoryHandle = sound->createCategoryHandle();
        m_eventCategoryHandle = sound->createCategoryHandle();
    }
#line 154
    m_bgm = new (getAllocator(ALLOCATOR(1)), GF_NEW_FILE, GF_NEW_LINE, 8) GfFieldBgm;
#line 157
    m_mapSe = new (getAllocator(ALLOCATOR(1)), GF_NEW_FILE, GF_NEW_LINE, 8) GfFieldMapSe;
    createCommonSound(param.m_dlcCameraParam);
    m_isInitialized = true;
}

GfFieldSound::GfFieldSound(const GfSetupParam& param)
    : m_isInitialized(false), m_bgm(nullptr), m_mapSe(nullptr), m_commonResource(nullptr),
      m_commonPack(nullptr), m_commonBaseResource(nullptr), m_commonBasePack(nullptr),
      m_categoryHandle(reinterpret_cast<GF_SE_CATEGORY_HANDLE*>(-1)),
      m_mapjumpCategoryHandle(reinterpret_cast<GF_SE_CATEGORY_HANDLE*>(-1)),
      m_eventCategoryHandle(reinterpret_cast<GF_SE_CATEGORY_HANDLE*>(-1)) {
    initialize(param);
}

GfFieldSound::~GfFieldSound() {}

void GfFieldSound::build(const GfSetupParam& param) {
#line 124
    new (getAllocator(ALLOCATOR(1)), GF_NEW_FILE, GF_NEW_LINE, 8) GfFieldSound(param);
}

void GfFieldSound::destroy() {
    GfFieldSound* sound = get();
    sound->finalize();
    delete sound;
}

void GfFieldSound::finalize() {
    if (m_mapSe != nullptr) {
        delete m_mapSe;
        m_mapSe = nullptr;
    }
    if (m_bgm != nullptr) {
        delete m_bgm;
        m_bgm = nullptr;
    }
    m_dlcSound.destroy();
    m_commonPack = nullptr;
    m_commonBasePack = nullptr;  // Switch 2's second common pack
    m_mapSound.m_pack = nullptr;
    if (m_commonResource != nullptr) {
        m_commonResource->release();
        m_commonResource = nullptr;
    }
    if (m_mapSound.m_resource != nullptr) {
        m_mapSound.m_resource->release();
        m_mapSound.m_resource = nullptr;
    }
    if (m_commonBaseResource != nullptr) {
        m_commonBaseResource->release();
        m_commonBaseResource = nullptr;
    }
    if (GfSound* sound = GfSound::get()) {
        sound->releaseCategoryHandle(m_categoryHandle);
        sound->releaseCategoryHandle(m_mapjumpCategoryHandle);
        sound->releaseCategoryHandle(m_eventCategoryHandle);
    }
    m_isInitialized = false;
}

// Switch 2: first unloads the banks of the packs it held, also requests the base game's common pack
// (_gffsn::s_szCommonName) beside the DLC one, and loads each pack's sound bank ("<file>.bnk")
void GfFieldSound::createCommonSound(bool isDlc) {
    if (m_commonResource != nullptr) {
        mm::mtl::FixStr<128> bank(m_commonResource->m_path.m_str);
        fw::SoundManager::get()->fn_7100197380(bank);
        bank += ".bnk";
        fw::SoundManager::get()->fn_7100198970(bank);
    }
    if (m_commonBaseResource != nullptr) {
        mm::mtl::FixStr<128> bank(m_commonBaseResource->m_path.m_str);
        fw::SoundManager::get()->fn_7100197380(bank);
        bank += ".bnk";
        fw::SoundManager::get()->fn_7100198970(bank);
    }
    s_bReadSeIra = isDlc;
    const char* name = getSePackName();
    fw::SoundResource::SetupInfo info;
    info.maxSound = 0x80;
    info.category = 5;
    info.priority = 0;
    mm::mtl::FixStr<128> path;
    GfDataSound::getFullPath(path, name);
    m_commonResource = fw::SoundResource::request(fw::FrameworkMemory::getAllocator(8), path.m_str, info,
                                                  static_cast<fw::LOAD_PRIO>(10));
    if (s_bReadSeIra) {
        GfDataSound::getFullPath(path, _gffsn::s_szCommonName);
        m_commonBaseResource = fw::SoundResource::request(fw::FrameworkMemory::getAllocator(8), path.m_str, info,
                                                          static_cast<fw::LOAD_PRIO>(10));
    }
    if (m_commonResource != nullptr) {
        mm::mtl::FixStr<128> bank(m_commonResource->m_path.m_str);
        fw::SoundManager::get()->fn_7100197380(bank);
        bank += ".bnk";
        fw::SoundManager::get()->fn_71001987C0(bank.m_str, 0);
    }
    if (m_commonBaseResource != nullptr) {
        mm::mtl::FixStr<128> bank(m_commonBaseResource->m_path.m_str);
        fw::SoundManager::get()->fn_7100197380(bank);
        bank += ".bnk";
        fw::SoundManager::get()->fn_71001987C0(bank.m_str, 0);
    }
    while (!m_commonResource->valid()) {
        GfSleep(1);
    }
    m_commonPack = fw::SoundManager::get()->findPack(name, nullptr);
    if (m_commonBaseResource != nullptr) {
        while (!m_commonBaseResource->valid()) {
            GfSleep(1);
        }
        m_commonBasePack = fw::SoundManager::get()->findPack(_gffsn::s_szCommonName, nullptr);
    }
}

const char* GfFieldSound::getSePackName() {
    return s_bReadSeIra ? _gffsn::s_szCommonNameDlc : _gffsn::s_szCommonName;
}

// out of line on Switch 2 (2.0.0 has it out of line too), which first unloads the resource's sound bank
// ("<file>.bnk") like fw::SoundManager::destroyCommonSe
void GfFieldSound::SoundDlc::destroy() {
    m_pack = nullptr;
    if (m_resource != nullptr) {
        mm::mtl::FixStr<128> bank(m_resource->m_path.m_str);
        fw::SoundManager::get()->fn_7100197380(bank);
        bank += ".bnk";
        fw::SoundManager::get()->fn_7100198970(bank);
        if (m_resource != nullptr) {
            m_resource->release();
            m_resource = nullptr;
        }
    }
    m_path.clear();
    m_name.clear();
}

void GfFieldSound::destroyCommonSound() {
    m_commonPack = nullptr;
    if (m_commonResource != nullptr) {
        m_commonResource->release();
        m_commonResource = nullptr;
    }
    // Switch 2's second common pack
    m_commonBasePack = nullptr;
    if (m_commonBaseResource != nullptr) {
        m_commonBaseResource->release();
        m_commonBaseResource = nullptr;
    }
}

void GfFieldSound::update(const fw::UpdateInfo& info) {
    if (m_bgm != nullptr) {
        m_bgm->update(info);
    }
    if (m_mapSe != nullptr) {
        m_mapSe->update(info);
    }
}

void GfFieldSound::postUpdate(const fw::UpdateInfo& info) {
    if (m_mapSe != nullptr) {
        m_mapSe->postUpdate(info);
    }
}

void GfFieldSound::clear() {
    if (m_bgm != nullptr) {
        m_bgm->destroy();
    }
    if (m_mapSe != nullptr) {
        m_mapSe->destroy();
    }
}

void GfFieldSound::gevGameMapModel(GF_OBJ_HANDLE* handle, bool flag) {
    if (m_mapSe != nullptr) {
        m_mapSe->gevGameMapModel(handle, flag);
    }
}

void GfFieldSound::gevPlayEvent(GEV gev, unsigned int eventId) {
    if (m_bgm != nullptr) {
        m_bgm->gevPlayEvent(gev, eventId);
    }
}

void GfFieldSound::gevBattleEnd() {
    if (m_bgm != nullptr) {
        m_bgm->gevBattleEnd();
    }
}

void GfFieldSound::gevMapjump(GEV gev, const MapjumpCallbackInfo& info) {
    if (GfFieldBgm* bgm = GfFieldBgm::get()) {
        bgm->gevMapjump(gev, info);
    }
}

void GfFieldSound::gevPause(unsigned int flags0, unsigned int flags1) {
    if (m_bgm != nullptr) {
        m_bgm->gevPause(flags0, flags1);
    }
    if (m_mapSe != nullptr) {
        m_mapSe->gevPause(flags0, flags1);
    }
}

void GfFieldSound::createMapSound() {
    destroyMapSound();
    if (const char* resourceName = GfDataMap::getMapResourceName(GfGameManager::getMapJumpID())) {
        fw::SoundResource::SetupInfo info;
        info.maxSound = 0x80;
        info.category = 5;
        info.priority = 0;
        getMapSeFile(m_mapSound.m_path, resourceName);
        m_mapSound.m_name = util::getNoPathExtName(m_mapSound.m_path.m_str);
        m_mapSound.m_resource = fw::SoundResource::request(fw::FrameworkMemory::getAllocator(8),
                                                           m_mapSound.m_path.m_str, info,
                                                           static_cast<fw::LOAD_PRIO>(10));
        // Switch 2: loads the map pack's sound bank ("<file>.bnk")
        if (m_mapSound.m_resource != nullptr) {
            mm::mtl::FixStr<128> bank(m_mapSound.m_resource->m_path.m_str);
            fw::SoundManager::get()->fn_7100197380(bank);
            bank += ".bnk";
            fw::SoundManager::get()->fn_71001987C0(bank.m_str, 0);
        }
    }
    if (GfGameUtil::isEnableBladeElma()) {
        m_dlcSound.setupWithMicroThread("dlc_se_btl_spskill");
    }
}

void GfFieldSound::destroyMapSound() {
    m_dlcSound.destroy();
    // Switch 2 inlines the map pack's destroy here while the DLC pack's above stays a call
    m_mapSound.m_pack = nullptr;
    if (m_mapSound.m_resource != nullptr) {
        mm::mtl::FixStr<128> bank(m_mapSound.m_resource->m_path.m_str);
        fw::SoundManager::get()->fn_7100197380(bank);
        bank += ".bnk";
        fw::SoundManager::get()->fn_7100198970(bank);
        if (m_mapSound.m_resource != nullptr) {
            m_mapSound.m_resource->release();
            m_mapSound.m_resource = nullptr;
        }
    }
    m_mapSound.m_path.clear();
    m_mapSound.m_name.clear();
}

void GfFieldSound::waitLoadMapSound() {
    if (m_mapSound.m_resource != nullptr) {
        while (!m_mapSound.m_resource->valid()) {
            GfSleep(1);
        }
        if (fw::SoundManager* manager = fw::SoundManager::get()) {
            m_mapSound.m_pack = manager->findPack(m_mapSound.m_name.m_str, nullptr);
        }
    }
    while (m_dlcSound.m_resource != nullptr && m_dlcSound.m_pack == nullptr) {
        GfSleep(1);
    }
}

fw::SoundPack* GfFieldSound::getCommonPack() {
    return m_commonPack;
}

fw::SoundPack* GfFieldSound::getMapPack() {
    return m_mapSound.m_pack;
}

// Switch 2 no longer looks the name up in the DLC pack (no fw::SoundPack::findSource on Switch 2): always null
fw::SoundPack* GfFieldSound::getDlcSePack(const char* name) {
    return nullptr;
}

const char* GfFieldSound::getDlcSeName(const char* name) const {
    if (strcmp(name, "btl_spskill_001") == 0) {
        return "dlc_se_btl_bl40040116";
    }
    if (strcmp(name, "btl_spskill_002") == 0) {
        return "dlc_se_btl_bl40040117";
    }
    if (strcmp(name, "btl_spskill_003") == 0) {
        return "dlc_se_btl_bl40040118";
    }
    if (strcmp(name, "btl_spskill_004") == 0) {
        return "dlc_se_btl_bl40040119";
    }
    return nullptr;
}

void GfFieldSound::setCategorySeFadeoutForMapjump(float time) {
    if (GfSound* sound = GfSound::get()) {
        sound->setCategoryVolume(m_mapjumpCategoryHandle, static_cast<fw::SoundCategory>(2), 0.0f, time);
        sound->setCategoryVolume(m_mapjumpCategoryHandle, static_cast<fw::SoundCategory>(4), 0.0f, time);
        sound->setCategoryVolume(m_mapjumpCategoryHandle, static_cast<fw::SoundCategory>(5), 0.0f, time);
        sound->setCategoryVolume(m_mapjumpCategoryHandle, static_cast<fw::SoundCategory>(6), 0.0f, time);
        sound->setCategoryVolume(m_mapjumpCategoryHandle, static_cast<fw::SoundCategory>(7), 0.0f, time);
        sound->setCategoryVolume(m_mapjumpCategoryHandle, static_cast<fw::SoundCategory>(13), 0.0f, time);
        sound->setCategoryVolume(m_mapjumpCategoryHandle, static_cast<fw::SoundCategory>(14), 0.0f, time);
        sound->setCategoryVolume(m_mapjumpCategoryHandle, static_cast<fw::SoundCategory>(15), 0.0f, time);
        sound->setCategoryVolume(m_mapjumpCategoryHandle, static_cast<fw::SoundCategory>(16), 0.0f, time);
    }
}

void GfFieldSound::setCategorySeFadeinForMapjump(float time) {
    if (GfSound* sound = GfSound::get()) {
        sound->setCategoryVolume(m_mapjumpCategoryHandle, static_cast<fw::SoundCategory>(2), 1.0f, time);
        sound->setCategoryVolume(m_mapjumpCategoryHandle, static_cast<fw::SoundCategory>(4), 1.0f, time);
        sound->setCategoryVolume(m_mapjumpCategoryHandle, static_cast<fw::SoundCategory>(5), 1.0f, time);
        sound->setCategoryVolume(m_mapjumpCategoryHandle, static_cast<fw::SoundCategory>(6), 1.0f, time);
        sound->setCategoryVolume(m_mapjumpCategoryHandle, static_cast<fw::SoundCategory>(7), 1.0f, time);
        sound->setCategoryVolume(m_mapjumpCategoryHandle, static_cast<fw::SoundCategory>(13), 1.0f, time);
        sound->setCategoryVolume(m_mapjumpCategoryHandle, static_cast<fw::SoundCategory>(14), 1.0f, time);
        sound->setCategoryVolume(m_mapjumpCategoryHandle, static_cast<fw::SoundCategory>(15), 1.0f, time);
        sound->setCategoryVolume(m_mapjumpCategoryHandle, static_cast<fw::SoundCategory>(16), 1.0f, time);
    }
}

void GfFieldSound::destroyCategorySeForMapjump() {
    if (GfSound* sound = GfSound::get()) {
        sound->destroyCategorySe(static_cast<fw::SoundCategory>(5));
        sound->destroyCategorySe(static_cast<fw::SoundCategory>(6));
        sound->destroyCategorySe(static_cast<fw::SoundCategory>(7));
        sound->destroyCategorySe(static_cast<fw::SoundCategory>(13));
        sound->destroyCategorySe(static_cast<fw::SoundCategory>(14));
        sound->destroyCategorySe(static_cast<fw::SoundCategory>(15));
        sound->destroyCategorySe(static_cast<fw::SoundCategory>(16));
    }
}

}  // namespace gf
