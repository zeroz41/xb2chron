#include "classes/fw/ISoundDriver.h"
#include "classes/fw/SoundSsdDriver.h"
#include "classes/fw/SoundManager.h"
#include "classes/fw/Framework.h"
#include "classes/fw/FrameworkMemory.h"
#include "fw/UpdateInfo.h"
#include "mm/Math.h"
#include "classes/fw/SoundPack.h"
#include "ml/PathUtil.h"
#include "fw/LangUtil.h"
#include "classes/fw/unit_7100728860.h"
#include "classes/fw/unit_710072A7C0.h"
#include "classes/fw/unit_710072AC40.h"
#include <string.h>

namespace fw {
SoundManager::UniqueID SoundManager::m_uniqueID = {0, 1, 0xFFFFFFFF};

SoundManager::SoundManager(mm::mtl::IAllocator*) : m_reserved60(0), m_pauseCount(0), m_deviceEnable(false),
    m_packs(FrameworkMemory::getAllocator(5)), m_commonSe(nullptr), m_battleSystemSe(nullptr), m_battleElemSe(nullptr),
    m_battleWeaponSe(nullptr), m_handleDebugInfo(), m_categoryDebugInfo(), m_dlc(false) {}

SoundManager::~SoundManager() {
    // Switch 2: unloads the banks first (as finalize) and destroys the sound system last
    if (m_battleWeaponSe != nullptr) {
        mm::mtl::FixStr<128> bank(m_battleWeaponSe->m_path.m_str);
        fn_7100197380(bank);
        bank += ".bnk";
        fn_710072CEC0(bank.m_str);
    }
    if (m_battleElemSe != nullptr) {
        mm::mtl::FixStr<128> bank(m_battleElemSe->m_path.m_str);
        fn_7100197380(bank);
        bank += ".bnk";
        fn_710072CEC0(bank.m_str);
    }
    if (m_battleSystemSe != nullptr) {
        mm::mtl::FixStr<128> bank(m_battleSystemSe->m_path.m_str);
        fn_7100197380(bank);
        bank += ".bnk";
        fn_710072CEC0(bank.m_str);
    }
    if (m_commonSe != nullptr) {
        mm::mtl::FixStr<128> bank(m_commonSe->m_path.m_str);
        fn_7100197380(bank);
        bank += ".bnk";
        fn_710072CEC0(bank.m_str);
    }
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
    fn_71007288F0();
}

mm::mtl::FixStr<128>* SoundManager::fn_7100197380(mm::mtl::FixStr<128>& name) {
    if (name.length() == 0) {
        return nullptr;
    }
    int slash = name.findLast('/');
    if (slash != -1) {
        name.erase(0, slash + 1);
    }
    int ext = name.findLast('.');
    if (ext != -1) {
        name.erase(ext);
    }
    return &name;
}

// Switch 2: the sound system is the free functions of classes/fw/unit_7100728860.h, set up once (no driver object)
bool SoundManager::initialize() {
    static const char* const categoryNames[] = {
        "BGM",   "VOICE",   "SYSTEM",    "BATTLE", "FIELD", "GIMMICK",  "ENV",    "WEATHER", "EVT_CS",
        "EVT_BGM", "EVT_VOICE", "EVT_SE", "CH_SE", "CH_SE NS", "ENE_VO", "NAREVO", "MENU_BGM",
    };
    if (!fn_71007288D0()) {
        mtl::ALLOC_HANDLE mem = FrameworkMemory::getMem(7);
        if (mem.m_handle != 0) {
            fn_7100728870(mem);
            fn_710072E190(m_dlc);
            for (int i = 1; i <= 17; i++) {
                mm::mtl::FixStr<128> name;
                name.format("%s(%d)", categoryNames[i - 1], i);
                fn_710072C120(i, 1.0f, name.m_str);
            }
            fn_710072D200();
            loadBattleSe();
            loadCommonSe();
        }
    }
    return true;
}

// Switch 2 keeps no pool memory: an empty body
void SoundManager::attachPoolMemory(void*, unsigned int) {}

void SoundManager::loadBattleSe() {
    // Switch 2: each loaded battle sound unloads its bank first
    if (m_battleWeaponSe != nullptr) {
        mm::mtl::FixStr<128> bank(m_battleWeaponSe->m_path.m_str);
        fn_7100197380(bank);
        bank += ".bnk";
        fn_710072CEC0(bank.m_str);
    }
    if (m_battleElemSe != nullptr) {
        mm::mtl::FixStr<128> bank(m_battleElemSe->m_path.m_str);
        fn_7100197380(bank);
        bank += ".bnk";
        fn_710072CEC0(bank.m_str);
    }
    if (m_battleSystemSe != nullptr) {
        mm::mtl::FixStr<128> bank(m_battleSystemSe->m_path.m_str);
        fn_7100197380(bank);
        bank += ".bnk";
        fn_710072CEC0(bank.m_str);
    }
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
    // Switch 2: one common sound, its bank unloaded with it (no dlc_common.xsp)
    destroyCommonSe();
    SoundResource::SetupInfo info;
    info.category = 3;
    info.priority = 0;
    info.maxSound = 0x20;
    m_commonSe = SoundResource::request(FrameworkMemory::getAllocator(6), "/sound/se/common.xsp", info,
                                        static_cast<LOAD_PRIO>(10));
}

bool SoundManager::finalize() {
    // Switch 2: unloads the banks of the sounds it holds, releases them and destroys the sound system
    if (m_battleWeaponSe != nullptr) {
        mm::mtl::FixStr<128> bank(m_battleWeaponSe->m_path.m_str);
        fn_7100197380(bank);
        bank += ".bnk";
        fn_710072CEC0(bank.m_str);
    }
    if (m_battleElemSe != nullptr) {
        mm::mtl::FixStr<128> bank(m_battleElemSe->m_path.m_str);
        fn_7100197380(bank);
        bank += ".bnk";
        fn_710072CEC0(bank.m_str);
    }
    if (m_battleSystemSe != nullptr) {
        mm::mtl::FixStr<128> bank(m_battleSystemSe->m_path.m_str);
        fn_7100197380(bank);
        bank += ".bnk";
        fn_710072CEC0(bank.m_str);
    }
    if (m_commonSe != nullptr) {
        mm::mtl::FixStr<128> bank(m_commonSe->m_path.m_str);
        fn_7100197380(bank);
        bank += ".bnk";
        fn_710072CEC0(bank.m_str);
    }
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
    fn_71007288F0();
    return true;
}

void SoundManager::pauseAll(bool pause, float fade) {
    if (isDriverEnable()) {
        if (pause) {
            if (m_pauseCount == 0) {
                fn_710072B280(true, fade);
            }
            ++m_pauseCount;
        } else if (m_pauseCount > 0) {
            if (--m_pauseCount == 0) {
                fn_710072B280(false, fade);
            }
        }
    }
}

void SoundManager::update(const UpdateInfo& info) {
    if (isFinalized() || !fn_7100728980()) {
        return;
    }
    float volume = m_volume.current * m_volume2.current;
    m_volume.update(info.m_deltaTime);
    m_volume2.update(info.m_deltaTime);
    float newVolume = m_volume.current * m_volume2.current;
    if (mm::fabs(newVolume - volume) > 1e-06f) {
        fn_710072CBB0(0, newVolume, 0.0f);
    }
    fn_7100728950(info);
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
    fn_7100728B60(mtx);
}

void SoundManager::setCategoryVolume(SoundCategory category, float volume, float fade) {
    fn_710072C3C0(category, volume, fade);
}

void SoundManager::setCategoryPitch(SoundCategory category, float pitch, float fade) {
    fn_710072C480(category, pitch, fade);
}

void SoundManager::fn_71001987C0(const char* name, int param) {
    mm::mtl::FixStr<128> bank(name);
    fn_7100197380(bank);
    bank += ".bnk";
    fn_710072CC10(bank, param);
}

void SoundManager::fn_7100198970(const mm::mtl::FixStr<128>& bank) {
    fn_710072CEC0(bank.m_str);
}

void SoundManager::fn_7100198980() {
    fn_7100728A80(LangUtil::getVoiceType() == 0 ? 1 : 2);
}

SoundManager::Handle SoundManager::playBgm(const char* name, float volume, bool flag, int param, SoundCategory category) {
    SoundPlayParam info;
    info.m_kind = 1;
    info.m_volume = volume;
    info.m_category = category;
    info.m_param = param;
    return fn_71007295D0(name, info, (isDriverEnable() && m_pauseCount != 0) || flag, 0);
}

bool SoundManager::startBgm(Handle handle) {
    if (isDriverEnable() && handle != kNoHandle) {
        if (fn_710072AC40(handle)) {
            fn_710072AD90(handle, false, 0.0f);
            return true;
        }
    }
    return false;
}

void SoundManager::stopBgm(Handle handle, float fade) {
    fn_710072A810(handle, fade, false);
}

SoundManager::Handle SoundManager::playVoice(const char* name, float volume, bool flag, SoundCategory category) {
    if (!isDriverEnable()) {
        return kNoHandle;
    }
    SoundPlayParam info;
    info.m_kind = 2;
    info.m_volume = volume;
    info.m_category = category;
    return fn_710072A530(name, info, (isDriverEnable() && m_pauseCount != 0) || flag, 0);
}

bool SoundManager::startVoice(Handle handle) {
    if (isDriverEnable() && handle != kNoHandle) {
        if (fn_710072AC40(handle)) {
            fn_710072AD90(handle, false, 0.0f);
            return true;
        }
    }
    return false;
}

void SoundManager::stopVoice(Handle handle, float fade) {
    if (isDriverEnable() && handle != kNoHandle) {
        float time = fade;
        fn_710072A810(handle, time, false);
    }
}

SoundPack* SoundManager::getCommonPack() {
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

bool SoundManager::fn_7100199120(SoundPack* pack) {
    if (pack == nullptr) {
        return false;
    }
    mm::mtl::List<SoundPack*>::iterator it = m_packs.begin();
    for (; it != m_packs.end(); ++it) {
        if (*it == pack) {
            break;
        }
    }
    if (it == m_packs.end()) {
        return false;
    }
    mm::mtl::FixStr<128> bank(pack->m_name.m_str);
    fn_7100197380(bank);
    bank += ".bnk";
    return fn_710072D490(bank);
}

SoundManager::Handle SoundManager::playSe(unsigned int id, SoundPack* pack, float volume, SoundCategory category) {
    if (!isDriverEnable()) {
        return kNoHandle;
    }
    if (pack != nullptr && !fn_7100199120(pack)) {
        return kNoHandle;
    }
    if (pack == nullptr) {
        pack = findPack("common", nullptr);
    }
    if (!fn_7100199120(pack)) {
        return kNoHandle;
    }
    SoundPack::SourceEntry* source = pack->fn_710019AE80(id);
    if (source == nullptr) {
        return kNoHandle;
    }
    SoundPlayParam info;
    info.m_kind = 3;
    info.m_volume = volume;
    info.m_category = category != 0 ? category : pack->m_category;
    return fn_710072A530(source->m_name, info, isDriverEnable() && m_pauseCount != 0, 0);
}

void SoundManager::stopSe(Handle handle, float fade) {
    if (isDriverEnable() && handle != kNoHandle) {
        float time = fade;
        fn_710072A810(handle, time, false);
    }
}

bool SoundManager::isValid(Handle handle) const {
    if (isDriverEnable() && handle != kNoHandle) {
        return fn_710072AC40(handle);
    }
    return false;
}

bool SoundManager::isPlaying(Handle handle) const {
    if (isDriverEnable() && handle != kNoHandle) {
        return fn_710072AC40(handle);
    }
    return false;
}

bool SoundManager::isPause(Handle handle) const {
    if (isDriverEnable() && handle != kNoHandle) {
        return fn_710072B0E0(handle);
    }
    return false;
}

bool SoundManager::isPreparing(Handle handle) const {
    if (isDriverEnable() && handle != kNoHandle) {
        return !fn_710072AD70(handle);
    }
    return false;
}

bool SoundManager::isPrepared(Handle handle) const {
    if (isDriverEnable() && handle != kNoHandle) {
        return fn_710072AD70(handle);
    }
    return false;
}

void SoundManager::setCategory(Handle handle, SoundCategory category) {
    if (isDriverEnable() && handle != kNoHandle) {
        fn_710072C500(handle, category);
    }
}

void SoundManager::setVolume(Handle handle, float volume, float fade) {
    if (isDriverEnable() && handle != kNoHandle) {
        fn_710072B5F0(handle, volume, fade);
    }
}

float SoundManager::getVolume(Handle handle, SoundVolumeType) {
    if (isDriverEnable() && handle != kNoHandle) {
        return fn_710072BA40(handle);
    }
    return 0.0f;
}

void SoundManager::setPitch(Handle handle, float pitch, float fade) {
    if (isDriverEnable() && handle != kNoHandle) {
        fn_710072BB70(handle, pitch);
    }
}

void SoundManager::setPan(Handle handle, float, float) {
    // Switch 2 sets no pan: only the inlined test (and its device call) is left
    if (isDriverEnable() && handle != kNoHandle) {
    }
}

void SoundManager::setPos(Handle handle, const mm::Vec3& pos) {
    if (isDriverEnable() && handle != kNoHandle) {
        fn_710072BDC0(handle, pos);
    }
}

bool SoundManager::setPlayTime(Handle handle, float time) {
    if (isDriverEnable() && handle != kNoHandle) {
        return fn_710072CA10(handle, time);
    }
    return false;
}

bool SoundManager::getPlayTime(Handle handle, float& time) {
    if (isDriverEnable() && handle != kNoHandle) {
        if (fn_710072AC40(handle)) {
            time = fn_710072B380(handle);
            return true;
        }
    }
    return false;
}

bool SoundManager::getTotalTime(Handle handle, float& time) {
    if (isDriverEnable() && handle != kNoHandle) {
        if (fn_710072AC40(handle)) {
            time = fn_710072B4C0(handle);
            return true;
        }
    }
    return false;
}

bool SoundManager::isLoop(Handle handle) {
    if (isDriverEnable() && handle != kNoHandle) {
        return fn_710072C630(handle);
    }
    return false;
}

bool SoundManager::fn_7100199AD0(const char* name) {
    if (isDriverEnable()) {
        mm::mtl::FixStr<128> soundName(name);
        return fn_710072C900(soundName);
    }
    return false;
}

bool SoundManager::isLoop(unsigned int id, SoundPack* pack) {
    if (!isDriverEnable()) {
        return false;
    }
    if (pack == nullptr) {
        pack = findPack("common", nullptr);
        if (pack == nullptr) {
            return false;
        }
    }
    SoundPack::SourceEntry* source = pack->fn_710019AE80(id);
    if (source == nullptr) {
        return false;
    }
    mm::mtl::FixStr<128> name(source->m_name);
    return fn_710072C900(name);
}

void SoundManager::pause(Handle handle, bool pause, float fade) {
    if (isDriverEnable()) {
        fn_710072AD90(handle, pause, fade);
    }
}

void SoundManager::fn_7100199D30(const char* name) {
    if (name != nullptr) {
        fn_710072AA00(name, 0.0f, false);
    }
}

void SoundManager::stopBgmAll() {
    if (isDriverEnable()) {
        fn_710072AAC0(1);
    }
}

void SoundManager::stopSeAll() {
    if (isDriverEnable()) {
        fn_710072AAC0(2);
    }
}

void SoundManager::setupGameType(bool flag) {
    m_dlc = flag;
    fn_710072E190(flag);
}

void SoundManager::registPack(SoundPack* pack) {
    m_packs.push_back(pack);
    mm::mtl::FixStr<128> bank(pack->m_name.m_str);
    fn_7100197380(bank);
    bank += ".bnk";
    fn_710072CC10(bank, 0);
}

void SoundManager::removePack(SoundPack* pack) {
    m_packs.remove(pack);
    mm::mtl::FixStr<128> bank(pack->m_name.m_str);
    fn_7100197380(bank);
    bank += ".bnk";
    fn_710072CEC0(bank.m_str);
}

// Switch 2 unloads the common sound's bank ("<file>.bnk", fn_710072CEC0) before it releases it
void SoundManager::destroyCommonSe() {
    if (m_commonSe != nullptr) {
        mm::mtl::FixStr<128> bank(m_commonSe->m_path.m_str);
        fn_7100197380(bank);
        bank += ".bnk";
        fn_710072CEC0(bank.m_str);
        if (m_commonSe != nullptr) {
            m_commonSe->release();
            m_commonSe = nullptr;
        }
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

// Switch 2 keeps no pool memory: an empty body
void SoundManager::detachPoolMemory(void*, unsigned int) {}

void SoundManager::fn_710019A6A0(int kind) {
    if (isDriverEnable() && !m_dlc) {
        switch (kind) {
        case 1:
            fn_710072E4D0(0.0f);
            break;
        case 7:
        case 15:
            fn_710072E4D0(16.0f / 60.0f);
            break;
        default:
            fn_710072E4D0(8.0f / 60.0f);
            break;
        }
    }
}

const char* SoundManager::getName() const {
    return "SoundManager";
}
}  // namespace fw
