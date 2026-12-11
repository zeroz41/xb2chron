#include "mm/mtl/Map.h"
#include "anm/StringPtr.h"
#include "classes/fw/SoundManager.h"
#include "classes/fw/SoundResSourceManager.h"

#include <string.h>

#include "bin/BinaryResolver.h"
#include "fw/Allocator.h"

namespace fw {

const ResSoundSource* SoundResSourceImporter::importBinary(void* binary) {
    const ResSoundRoot* root = static_cast<const ResSoundRoot*>(bin::BinaryResolver::resolve(binary));
    if (root == nullptr) {
        return nullptr;
    }
    if (memcmp(root->m_magic, "SDSB", 4) != 0) {
        return nullptr;
    }
    if (root->m_version != 2) {
        return nullptr;
    }
    return static_cast<const ResSoundSource*>(root->m_resource);
}

SoundResSourceManager::SoundResSourceManager() : m_sources(nullptr), m_resources(nullptr), pad_18(false) {}

SoundResSourceManager::~SoundResSourceManager() {
    clearAll();
}

void SoundResSourceManager::clearAll() {
    SoundResSourceManager* resMgr = get();
    if (resMgr == nullptr) {
        return;
    }
    if (resMgr->m_sources != nullptr) {
        resMgr->m_sources->clear();
        delete resMgr->m_sources;
        resMgr->m_sources = nullptr;
    }
    if (resMgr->m_resources != nullptr) {
        resMgr->m_resources->clear();
        delete resMgr->m_resources;
        resMgr->m_resources = nullptr;
    }
}

void SoundResSourceManager::beginPush(unsigned int count, mm::mtl::IAllocator* allocator) {
    SoundResSourceManager* resMgr = get();
    if (resMgr == nullptr) {
        return;
    }
    resMgr->m_sources = new (allocator, 16, MM_NEW_FILE, MM_NEW_LINE)
        mm::mtl::Map<anm::StringPtr, const ResSoundSourceBase*>(allocator);
    resMgr->m_resources = new (allocator, 16, MM_NEW_FILE, MM_NEW_LINE) mm::mtl::Vector<const ResSoundSource*>(allocator);
    resMgr->m_resources->reserve(count);
}

void SoundResSourceManager::endPush() {
    SoundResSourceManager* resMgr = get();
    if (resMgr == nullptr) {
        return;
    }
    for (const ResSoundSource* resource : *resMgr->m_resources) {
        for (const ResSimpleSoundSource& source : resource->m_simples) {
            mm::mtl::MapPair<anm::StringPtr, const ResSoundSourceBase*> pair(source.m_name, &source);
            resMgr->m_sources->insert(pair);
        }
        for (const ResComplexSoundSource& source : resource->m_complexes) {
            mm::mtl::MapPair<anm::StringPtr, const ResSoundSourceBase*> pair(source.m_name, &source);
            resMgr->m_sources->insert(pair);
        }
    }
}

void SoundResSourceManager::pushResource(const ResSoundSource* resource) {
    if (resource == nullptr) {
        return;
    }
    SoundResSourceManager* resMgr = get();
    if (resMgr == nullptr) {
        return;
    }
    resMgr->m_resources->push_back(resource);
}

unsigned int findComplexIndex(const SoundVariableTable& table, const ResComplexSoundSource* source) {
    int values[8];
    unsigned int count = 0;
    for (const char* name : source->m_variables) {
        if (!table.getVariable(name, &values[count])) {
            return -1;
        }
        ++count;
    }
    for (unsigned int i = 0; i < source->m_entries.size(); ++i) {
        bool match = true;
        for (unsigned int j = 0; j < source->m_entries[i].m_values.size(); ++j) {
            if (source->m_entries[i].m_values[j] >= 0 && source->m_entries[i].m_values[j] != values[j]) {
                match = false;
                break;
            }
        }
        if (match) {
            return i;
        }
    }
    return -1;
}

SoundManager::Handle SoundResSourceManager::playSe(const char* name, float volume, const SoundVariableTable& variables,
                                                   SoundCategory category,
                                           const mm::mtl::Delegate<void(const ResSoundData&, CustomInfo*)>& callback) {
    SoundResSourceManager* resMgr = get();
    SoundManager* sound = mm::mtl::PtrSingleton<SoundManager>::get();
    if (resMgr == nullptr || sound == nullptr) {
        return SoundManager::kNoHandle;
    }
    mm::mtl::Map<anm::StringPtr, const ResSoundSourceBase*>::iterator it = resMgr->m_sources->find(anm::StringPtr(name));
    if (it == resMgr->m_sources->end()) {
        return SoundManager::kNoHandle;
    }
    const ResSoundSourceBase* source = it->second;
    if (source->m_type == 0) {
        const ResSimpleSoundSource* simple = static_cast<const ResSimpleSoundSource*>(source);
        SoundPack* pack = sound->findPack(simple->m_data.m_packName, nullptr);
        if (pack == nullptr) {
            return SoundManager::kNoHandle;
        }
        if (callback.isValid()) {
            CustomInfo info;
            callback(simple->m_data, &info);
            volume = info.m_volume * volume;
        }
        return sound->playSe(simple->m_data.m_id, pack, volume, category);
    } else if (source->m_type == 1) {
        const ResComplexSoundSource* complex = static_cast<const ResComplexSoundSource*>(source);
        unsigned int index = findComplexIndex(variables, complex);
        if (index == static_cast<unsigned int>(-1)) {
            return SoundManager::kNoHandle;
        }
        const ResSoundData& data = complex->m_entries[index].m_data;
        SoundPack* pack = sound->findPack(data.m_packName, nullptr);
        if (pack == nullptr) {
            return SoundManager::kNoHandle;
        }
        if (callback.isValid()) {
            CustomInfo info;
            callback(data, &info);
            volume = info.m_volume * volume;
        }
        return sound->playSe(data.m_id, pack, volume, category);
    }
    return SoundManager::kNoHandle;
}

void SoundResSourceManager::stopSe(SoundManager::Handle handle, float fade) {
    if (SoundManager* sound = mm::mtl::PtrSingleton<SoundManager>::get()) {
        sound->stopSe(handle, fade);
    }
}

}  // namespace fw
