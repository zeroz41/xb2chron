#include "gf/GfEvtSe.h"
#include "classes/fw/SoundResource.h"
#include "classes/fw/FrameworkMemory.h"
#include "classes/fw/SoundManager.h"

namespace gf {

GfEvtSe::GfEvtSe() : m_isCleanup(false) {}

GfEvtSe::~GfEvtSe() {}

void GfEvtSe::cleanup() {
    destroySe();
    m_isCleanup = true;
}

void GfEvtSe::destroySe() {
    for (SeInfo& se : m_ses) {
        fw::SoundResource* resource = se.m_resource;
        se.m_name.clear();
        se.m_pack = nullptr;
        if (resource != nullptr) {
            // Switch 2: releases the resource's sound bank ("<file>.bnk") first
            mm::mtl::FixStr<128> bank(resource->m_path.m_str);
            fw::SoundManager::get()->fn_7100197380(bank);
            bank += ".bnk";
            fw::SoundManager::get()->fn_7100198970(bank);
            if (se.m_resource != nullptr) {
                se.m_resource->release();
                se.m_resource = nullptr;
            }
        }
    }
    m_ses.clear();
}

void GfEvtSe::createSe(const char* name) {
    if (name == nullptr || name[0] == '\0') {
        return;
    }
    mm::mtl::FixStr<128> path;
    path.format("sound/se/%s%s", name, ".xsp");
    fw::SoundResource::SetupInfo info;
    info.maxSound = 0x80;
    info.category = 12;
    info.priority = 0;
    fw::SoundResource* resource = fw::SoundResource::request(fw::FrameworkMemory::getAllocator(8), path.m_str, info,
                                                             static_cast<fw::LOAD_PRIO>(10));
    if (resource != nullptr) {
        // Switch 2: loads the resource's sound bank ("<file>.bnk") first
        mm::mtl::FixStr<128> bank(resource->m_path.m_str);
        fw::SoundManager::get()->fn_7100197380(bank);
        bank += ".bnk";
        fw::SoundManager::get()->fn_71001987C0(bank.m_str, 0);
    }
    SeInfo se;
    se.m_name = name;
    se.m_resource = resource;
    se.m_pack = nullptr;
    m_ses.push_back(se);
}

bool GfEvtSe::isLoadedSe() const {
    for (const SeInfo& se : m_ses) {
        if (se.m_resource == nullptr) {
            continue;
        }
        if (!se.m_resource->valid()) {
            return false;
        }
    }
    return true;
}

}  // namespace gf
