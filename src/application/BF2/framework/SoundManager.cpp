#include "classes/fw/ISoundDriver.h"
#include "classes/fw/SoundSsdDriver.h"
#include "classes/fw/SoundManager.h"
#include "classes/fw/Framework.h"
#include "classes/fw/FrameworkMemory.h"
#include "fw/UpdateInfo.h"
#include "mm/Math.h"
#include "classes/fw/SoundPack.h"
#include "ml/PathUtil.h"
#include <string.h>

namespace fw {
SoundManager::UniqueID SoundManager::m_uniqueID = {0, 1, 0xFFFFFFFF};

SoundManager::SoundManager(mm::mtl::IAllocator*) : m_driver(nullptr), pad_68(0), m_pauseCount(0), m_deviceEnable(false),
    m_commonSe(nullptr), m_battleSystemSe(nullptr), m_battleElemSe(nullptr), m_battleWeaponSe(nullptr), m_dlc(false) {}

SoundManager::~SoundManager() {
    if (m_commonSe != nullptr) {
        m_commonSe->release();
        m_commonSe = nullptr;
    }
    if (m_battleElemSe != nullptr) {
        m_battleElemSe->release();
        m_battleElemSe = nullptr;
    }
    if (m_battleWeaponSe != nullptr) {
        m_battleWeaponSe->release();
        m_battleWeaponSe = nullptr;
    }
    if (m_battleSystemSe != nullptr) {
        m_battleSystemSe->release();
        m_battleSystemSe = nullptr;
    }
    if (m_driver != nullptr) {
        delete m_driver;
        m_driver = nullptr;
    }
}

void SoundManager::attachPoolMemory(void* memory, unsigned int size) {
    if (isDriverEnable()) {
        m_driver->attachPoolMemory(memory, size);
    }
}

void SoundManager::loadBattleSe() {
    if (m_battleWeaponSe != nullptr) {
        m_battleWeaponSe->release();
        m_battleWeaponSe = nullptr;
    }
    if (m_battleElemSe != nullptr) {
        m_battleElemSe->release();
        m_battleElemSe = nullptr;
    }
    if (m_battleSystemSe != nullptr) {
        m_battleSystemSe->release();
        m_battleSystemSe = nullptr;
    }
    SoundResource::SetupInfo info;
    info.category = 3;
    info.priority = 0;
    info.maxSound = 0x20;
    m_battleSystemSe = SoundResource::request(FrameworkMemory::getAllocator(6), "/sound/se/se_btl_system.xsp", info,
                                              static_cast<LOAD_PRIO>(10));
    info.maxSound = 8;
    m_battleElemSe = SoundResource::request(FrameworkMemory::getAllocator(6), "/sound/se/se_btl_elem.xsp", info,
                                            static_cast<LOAD_PRIO>(10));
    info.maxSound = 8;
    m_battleWeaponSe = SoundResource::request(FrameworkMemory::getAllocator(6), "/sound/se/se_btl_weapon.xsp", info,
                                              static_cast<LOAD_PRIO>(10));
}

void SoundManager::loadCommonSe() {
    if (m_commonSe != nullptr) {
        m_commonSe->release();
        m_commonSe = nullptr;
    }
    SoundResource::SetupInfo info;
    info.category = 3;
    info.priority = 0;
    info.maxSound = 0x20;
    const char* path = "/sound/se/common.xsp";
    if (mm::mtl::PtrSingleton<Framework>::get() != nullptr && m_dlc) {
        path = "/sound/se/dlc_common.xsp";
    }
    m_commonSe = SoundResource::request(FrameworkMemory::getAllocator(6), path, info, static_cast<LOAD_PRIO>(10));
}

bool SoundManager::finalize() {
    if (m_battleWeaponSe != nullptr) {
        m_battleWeaponSe->release();
        m_battleWeaponSe = nullptr;
    }
    if (m_battleElemSe != nullptr) {
        m_battleElemSe->release();
        m_battleElemSe = nullptr;
    }
    if (m_battleSystemSe != nullptr) {
        m_battleSystemSe->release();
        m_battleSystemSe = nullptr;
    }
    if (m_commonSe != nullptr) {
        m_commonSe->release();
        m_commonSe = nullptr;
    }
    if (m_driver != nullptr) {
        if (m_pauseCount > 0) {
            do {
                pauseAll(false, 0.0f);
            } while (m_pauseCount > 0);
        }
        for (int i = 0; i < m_references.size(); ++i) {
            if (m_references[i] != nullptr) {
                m_references[i]->release();
                m_references[i] = nullptr;
            }
        }
        m_references.clear();
        if (!m_driver->finalize()) {
            return false;
        }
        if (m_driver != nullptr) {
            delete m_driver;
            m_driver = nullptr;
        }
    }
    return true;
}

void SoundManager::pauseAll(bool pause, float fade) {
    if (isDriverEnable()) {
        if (pause) {
            if (m_pauseCount == 0) {
                m_driver->pauseAll(true, fade);
            }
            ++m_pauseCount;
        } else if (m_pauseCount > 0) {
            if (--m_pauseCount == 0) {
                m_driver->pauseAll(false, fade);
            }
        }
    }
}

void SoundManager::update(const UpdateInfo& info) {
    if (isFinalized() || m_driver == nullptr) {
        return;
    }
    float volume = m_volume.current * m_volume2.current;
    m_volume.update(info.m_deltaTime);
    m_volume2.update(info.m_deltaTime);
    if (mm::fabs(m_volume.current * m_volume2.current - volume) > 1e-06f) {
        m_driver->setMasterVolume(m_volume.current * m_volume2.current);
    }
    m_driver->update(info);
}

void SoundManager::tail(const UpdateInfo&) {
    if (isFinalized()) {
        return;
    }
}

mm::mtl::IAllocator* SoundManager::getProcAllocator() {
    return FrameworkMemory::getAllocator(7);
}

unsigned int SoundManager::getUniqueID(SoundCategory category) {
    m_uniqueID.current++;
    if (m_uniqueID.current > m_uniqueID.max) {
        m_uniqueID.current = m_uniqueID.min;
    } else if (m_uniqueID.current < m_uniqueID.min) {
        m_uniqueID.current = m_uniqueID.min;
    }
    return m_uniqueID.current | (category << 24);
}

void SoundManager::setListeningPoint(const mm::Mat44& mtx) {
    if (m_driver != nullptr) {
        m_driver->setListeningPoint(mtx);
    }
}

void SoundManager::setCategoryVolume(SoundCategory category, float volume, float fade) {
    if (m_driver != nullptr) {
        m_driver->setCategoryVolume(category, volume, fade);
    }
}

void SoundManager::setCategoryPitch(SoundCategory category, float pitch, float fade) {
    if (m_driver != nullptr) {
        m_driver->setCategoryPitch(category, pitch, fade);
    }
}

SoundManager::Handle SoundManager::playBgm(const char* name, float volume, bool flag, int param, SoundCategory category) {
    if (!isDriverEnable()) {
        return kNoHandle;
    }
    Handle handle = m_driver->playBgm(name, volume, flag, param, category);
    if (handle != kNoHandle && !flag && isDriverEnable() && m_pauseCount != 0) {
        m_driver->pause(handle, true, 0.0f);
    }
    return handle;
}

bool SoundManager::startBgm(Handle handle) {
    if (isDriverEnable() && handle != kNoHandle) {
        return m_driver->startBgm(handle);
    }
    return false;
}

void SoundManager::stopBgm(Handle handle, float fade) {
    if (isDriverEnable() && handle != kNoHandle) {
        m_driver->stopBgm(handle, fade);
    }
}

SoundManager::Handle SoundManager::playVoice(const char* name, float volume, bool flag, SoundCategory category) {
    if (!isDriverEnable()) {
        return kNoHandle;
    }
    Handle handle = m_driver->playVoice(name, volume, flag, category);
    if (handle != kNoHandle && !flag && isDriverEnable() && m_pauseCount != 0) {
        m_driver->pause(handle, true, 0.0f);
    }
    return handle;
}

bool SoundManager::startVoice(Handle handle) {
    if (isDriverEnable() && handle != kNoHandle) {
        return m_driver->startVoice(handle);
    }
    return false;
}

void SoundManager::stopVoice(Handle handle, float fade) {
    if (isDriverEnable() && handle != kNoHandle) {
        m_driver->stopVoice(handle, fade);
    }
}

SoundPack* SoundManager::getCommonPack() {
    if (mm::mtl::PtrSingleton<Framework>::get() != nullptr && m_dlc) {
        return findPack("dlc_common", nullptr);
    }
    return findPack("common", nullptr);
}

SoundPack* SoundManager::findPack(const char* name, mm::mtl::IAllocator* allocator) {
    mm::mtl::FixStr<256> path(name);
    mm::mtl::FixStr<64> fileName = ml::PathUtil::getNoPathExtName(path.m_str);
    if (fileName.m_nLen == path.m_nLen) {
        for (mm::mtl::List<SoundPack*>::iterator it = m_packs.begin(); it != m_packs.end(); ++it) {
            SoundPack* pack = *it;
            if (strcasecmp(pack->m_fileName.m_str, fileName.m_str) == 0 &&
                (allocator == nullptr || pack->m_allocator == allocator)) {
                return pack;
            }
        }
    } else {
        for (mm::mtl::List<SoundPack*>::iterator it = m_packs.begin(); it != m_packs.end(); ++it) {
            SoundPack* pack = *it;
            if (strcasecmp(pack->m_name.m_str, name) == 0 && (allocator == nullptr || pack->m_allocator == allocator)) {
                return pack;
            }
        }
    }
    return nullptr;
}

SoundManager::Handle SoundManager::playSe(unsigned int id, SoundPack* pack, float volume, SoundCategory category) {
    if (!isDriverEnable()) {
        return kNoHandle;
    }
    if (pack == nullptr) {
        pack = getCommonPack();
    } else {
        mm::mtl::List<SoundPack*>::iterator it = m_packs.begin();
        for (; it != m_packs.end(); ++it) {
            if (*it == pack) {
                break;
            }
        }
        if (it == m_packs.end()) {
            return kNoHandle;
        }
    }
    Handle handle = m_driver->playSe(id, pack, volume, category);
    if (handle != kNoHandle && isDriverEnable() && m_pauseCount != 0) {
        m_driver->pause(handle, true, 0.0f);
    }
    return handle;
}

void SoundManager::stopSe(Handle handle, float fade) {
    if (isDriverEnable() && handle != kNoHandle) {
        m_driver->stopSe(handle, fade);
    }
}

bool SoundManager::isValid(Handle handle) const {
    if (isDriverEnable() && handle != kNoHandle) {
        return m_driver->isValid(handle);
    }
    return false;
}

bool SoundManager::isPlaying(Handle handle) const {
    if (isDriverEnable() && handle != kNoHandle) {
        if (m_driver->isPreparing(handle) || m_driver->isReady(handle) || m_driver->isPlaying(handle)) {
            return true;
        }
        return m_driver->isPause(handle);
    }
    return false;
}

bool SoundManager::isPause(Handle handle) const {
    if (isDriverEnable() && handle != kNoHandle) {
        return m_driver->isPause(handle);
    }
    return false;
}

bool SoundManager::isPreparing(Handle handle) const {
    if (isDriverEnable() && handle != kNoHandle) {
        return m_driver->isPreparing(handle);
    }
    return false;
}

bool SoundManager::isPrepared(Handle handle) const {
    if (isDriverEnable() && handle != kNoHandle) {
        return m_driver->isReady(handle);
    }
    return false;
}

void SoundManager::setCategory(Handle handle, SoundCategory category) {
    if (isDriverEnable() && handle != kNoHandle) {
        m_driver->setCategory(handle, category);
    }
}

void SoundManager::setVolume(Handle handle, float volume, float fade) {
    if (isDriverEnable() && handle != kNoHandle) {
        m_driver->setVolume(handle, volume, fade);
    }
}

float SoundManager::getVolume(Handle handle, SoundVolumeType type) {
    if (isDriverEnable() && handle != kNoHandle) {
        return m_driver->getVolume(handle, type);
    }
    return 0.0f;
}

void SoundManager::setPitch(Handle handle, float pitch, float fade) {
    if (isDriverEnable() && handle != kNoHandle) {
        m_driver->setPitch(handle, pitch, fade);
    }
}

void SoundManager::setPan(Handle handle, float pan, float fade) {
    if (isDriverEnable() && handle != kNoHandle) {
        m_driver->setPan(handle, pan, fade);
    }
}

void SoundManager::setPos(Handle handle, const mm::Vec3& pos) {
    if (isDriverEnable() && handle != kNoHandle) {
        m_driver->setPos(handle, pos);
    }
}

bool SoundManager::setPlayTime(Handle handle, float time) {
    if (isDriverEnable() && handle != kNoHandle) {
        return m_driver->setPlayTime(handle, time);
    }
    return false;
}

bool SoundManager::getPlayTime(Handle handle, float& time) {
    if (isDriverEnable() && handle != kNoHandle) {
        return m_driver->getPlayTime(handle, time);
    }
    return false;
}

bool SoundManager::getTotalTime(Handle handle, float& time) {
    if (isDriverEnable() && handle != kNoHandle) {
        return m_driver->getTotalTime(handle, time);
    }
    return false;
}

bool SoundManager::isLoop(Handle handle) {
    if (isDriverEnable() && handle != kNoHandle) {
        return m_driver->isLoop(handle);
    }
    return false;
}

bool SoundManager::isLoop(unsigned int id, SoundPack* pack) {
    if (isDriverEnable()) {
        if (pack == nullptr) {
            pack = getCommonPack();
        }
        return m_driver->isLoop(id, pack);
    }
    return false;
}

void SoundManager::pause(Handle handle, bool pause, float fade) {
    if (isDriverEnable()) {
        m_driver->pause(handle, pause, fade);
    }
}

void SoundManager::stopBgmAll() {
    if (isDriverEnable()) {
        m_driver->stopBgmAll();
    }
}

void SoundManager::stopSeAll() {
    if (isDriverEnable()) {
        m_driver->stopSeAll();
    }
}

void SoundManager::setupGameType(bool flag) {
    m_dlc = flag;
}

void SoundManager::registPack(SoundPack* pack) {
    m_packs.push_back(pack);
}

void SoundManager::destroyCommonSe() {
    if (m_commonSe != nullptr) {
        m_commonSe->release();
        m_commonSe = nullptr;
    }
}

bool SoundManager::isCommonLoaded() const {
    if (m_commonSe != nullptr) {
        return m_commonSe->valid();
    }
    return true;
}

bool SoundManager::isBattleLoaded() const {
    if (m_battleSystemSe != nullptr && !m_battleSystemSe->valid()) {
        return false;
    }
    if (m_battleElemSe != nullptr && !m_battleElemSe->valid()) {
        return false;
    }
    if (m_battleWeaponSe != nullptr && !m_battleWeaponSe->valid()) {
        return false;
    }
    return true;
}

void SoundManager::detachPoolMemory(void* memory, unsigned int size) {
    if (isDriverEnable()) {
        m_driver->detachPoolMemory(memory, size);
    }
}

const char* SoundManager::getName() const {
    return "SoundManager";
}
}  // namespace fw
