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
    pack->registSource(info.data, info.size);
    mm::mtl::PtrSingleton<SoundManager>::get()->registPack(pack);
    return pack;
}

SoundPack::SoundPack(SoundCategory category, mm::mtl::IAllocator* allocator, const char* name, SoundPriority priority)
    : m_category(category), m_allocator(allocator), m_data(nullptr), m_size(0), m_name(), m_nameHash(0), m_fileName(),
      m_priority(priority) {
    m_name = name;
    m_nameHash = mm::mtl::hashStrCrc(name);
    mm::mtl::PtrSingleton<SoundManager>::get()->fn_71001987C0(m_name.m_str, 0);
    m_fileName = ml::PathUtil::getNoPathExtName(name);
}

SoundPack::~SoundPack() {
    for (unsigned long i = 0; i < m_sources.size(); ++i) {
        mm::mtl::PtrSingleton<SoundManager>::get()->fn_7100199D30(m_sources[i].m_name);
    }
    m_sources.clear();
    mm::mtl::PtrSingleton<SoundManager>::get()->fn_7100198970(m_name128);
    mm::mtl::PtrSingleton<SoundManager>::get()->removePack(this);
}

SoundPack::SourceEntry* SoundPack::fn_710019ADA0(const char* name) {
    mm::mtl::FixStr<128> nameStr(name);
    unsigned int nameHash = mm::mtl::hashStrCrc(name);
    for (unsigned int i = 0; i < m_sourceIds.size(); ++i) {
        if (m_sourceIds[i].nameHash == nameHash && strcmp(nameStr.m_str, m_sources[i].m_name) == 0) {
            return &m_sources[i];
        }
    }
    return nullptr;
}

SoundPack::SourceEntry* SoundPack::fn_710019AE80(unsigned int id) {
    for (unsigned int i = 0; i < m_sourceIds.size(); ++i) {
        if (m_sourceIds[i].id == id) {
            return &m_sources[i];
        }
    }
    return nullptr;
}

}  // namespace fw
