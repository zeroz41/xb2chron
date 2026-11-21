#include "mm/mtl/FixedVector.h"
#include "ml/PathUtil.h"
#include "classes/fw/SoundReferenceObject.h"
#include "classes/fw/SoundSsdSource.h"
#include "classes/fw/SoundSsdBank.h"
#include "classes/fw/SoundManager.h"
#include "classes/fw/SoundPack.h"
#include "classes/fw/FrameworkMemory.h"
#include "classes/mm/mtl/IAllocator.h"
#include "classes/mm/mtl/PtrSingleton.h"
#include "mm/mtl/Hash.h"
#include <string.h>

namespace fw {

SoundPack* SoundPack::createFromStream(mm::mtl::IAllocator* allocator, const SetupInfo& info) {
    SoundPack* pack = mm::mtl::PtrSingleton<SoundManager>::get()->findPack(info.name.m_str, allocator);
    if (pack != nullptr) {
        pack->addRef();
        return pack;
    }
#line 171
    pack = new (FrameworkMemory::getAllocator(5), 8, MM_NEW_FILE, MM_NEW_LINE)
        SoundPack(info.category, allocator, info.name.m_str, info.priority);
    pack->addRef();
    mm::mtl::FixStr<256> bankName;
    bankName.format("%s_%p", info.name.m_str, allocator);
    pack->m_bank = SoundSsdBank::create(bankName.m_str, info.category, info.maxSound);
    pack->m_bank->setMaxSound(info.maxSound);
    pack->registSource(info.data, info.size);
    mm::mtl::PtrSingleton<SoundManager>::get()->registPack(pack);
    return pack;
}

SoundPack* SoundPack::create(const SetupInfo& info) {
    SoundPack* pack = mm::mtl::PtrSingleton<SoundManager>::get()->findPack(info.name.m_str, nullptr);
    if (pack != nullptr) {
        pack->addRef();
        return pack;
    }
#line 210
    pack = new (FrameworkMemory::getAllocator(5), 8, MM_NEW_FILE, MM_NEW_LINE)
        SoundPack(info.category, nullptr, info.name.m_str, info.priority);
    pack->addRef();
    mm::mtl::FixStr<256> bankName;
    bankName.format("%s_%p", info.name.m_str, nullptr);
    pack->m_bank = SoundSsdBank::create(bankName.m_str, info.category, info.maxSound);
    pack->m_bank->setMaxSound(info.maxSound);
    pack->registSource(info.data, info.size);
    mm::mtl::PtrSingleton<SoundManager>::get()->registPack(pack);
    return pack;
}

SoundPack::SoundPack(SoundCategory category, mm::mtl::IAllocator* allocator, const char* name, SoundPriority priority)
    : m_category(category), m_allocator(allocator), m_priority(priority) {
    m_name = name;
    m_nameHash = mm::mtl::hashStrCrc(name);
    m_fileName = ml::PathUtil::getNoPathExtName(name);
}

SoundPack::~SoundPack() {
    if (m_bank != nullptr) {
        m_bank->stopAll();
    }
    m_sources.clear();
    m_sourceIds.clear();
    if (m_bank != nullptr) {
        m_bank->release();
        m_bank = nullptr;
    }
    mm::mtl::PtrSingleton<SoundManager>::get()->removePack(this);
}

mm::mtl::IntrusivePtr<SoundSsdSource> SoundPack::findSource(const char* name) const {
    unsigned int nameHash = mm::mtl::hashStrCrc(name);
    for (unsigned int i = 0; i < m_sourceIds.size(); i++) {
        if (m_sourceIds[i].nameHash == nameHash && strcmp(m_sources[i]->m_label.m_str, name) == 0) {
            return m_sources[i];
        }
    }
    return nullptr;
}

mm::mtl::IntrusivePtr<SoundSsdSource> SoundPack::findSourceFromID(unsigned int id) const {
    for (unsigned int i = 0; i < m_sourceIds.size(); i++) {
        if (m_sourceIds[i].id == id) {
            return m_sources[i];
        }
    }
    return nullptr;
}

}  // namespace fw
