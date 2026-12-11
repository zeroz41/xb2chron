#include "mm/mtl/FixedQueue.h"
#include "mm/mtl/Map.h"
#include "classes/fw/CameraLayer.h"
#include "classes/gf/GfGameVisible.h"
#include "classes/fw/CameraManager.h"
#include "classes/fw/FrameworkMemory.h"
#include "classes/gf/GfAllocator.h"
#include "mm/Vec3.h"

namespace gf {

void GfGameVisible::build(const GfSetupParam& param) {
#line 40
    GfGameVisible* gameVisible = new (getAllocator(ALLOCATOR(1)), GF_NEW_FILE, GF_NEW_LINE, 8) GfGameVisible();
    if (gameVisible != nullptr) {
        gameVisible->setup();
    }
}

void GfGameVisible::setup() {
    for (int i = 0; i < 1024; ++i) {
        m_pool.push_back(&m_infos[i]);
    }
}

void GfGameVisible::destroy() {
    delete get();
}

void GfGameVisible::update(const fw::UpdateInfo& info) {
    if (get() != nullptr) {
        get()->updateImpl(info);
    }
}

void GfGameVisible::updateImpl(const fw::UpdateInfo& info) {
    for (InfoMap::iterator it = m_map.begin(); it != m_map.end(); ++it) {
        it->second->m_checked = false;
    }
    mm::Vec3 pos = mm::Vec3::zero;
    if (fw::CameraManager::get() != nullptr) {
        pos = fw::CameraManager::get()->m_layers[0].getCameraPosition();
    }
    searchObj(5, pos);
    searchObj(6, pos);
    searchObj(7, pos);
    searchObj(8, pos);
    ::mm::mtl::FixedQueue<GF_OBJ_HANDLE*, 1024> lost;
    for (InfoMap::iterator it = m_map.begin(); it != m_map.end(); ++it) {
        if (!it->second->m_checked) {
            lost.push_back(it->first);
        }
    }
    for (::mm::mtl::FixedQueue<GF_OBJ_HANDLE*, 1024>::iterator it = lost.begin(); it != lost.end(); ++it) {
        Info* info = m_map.find(*it)->second;
        m_map.erase(*it);
        m_pool.push_back(info);
    }
}

bool GfGameVisible::isVisible(GF_OBJ_HANDLE* handle) {
    // (visible is read only when found: Switch 2's not-found paths return `and w0, wzr, #1`, the frozen undefined
    // visible of the && it turns into an and)
    bool visible;
    bool found = false;
    if (GfGameVisible* gameVisible = get()) {
        InfoMap::iterator it = gameVisible->m_map.find(handle);
        if (it != gameVisible->m_map.end()) {
            if (Info* info = it->second) {
                visible = info->m_visible;
                found = true;
            }
        }
    }
    return found && visible;
}

GfGameVisible::GfGameVisible() : m_map(fw::FrameworkMemory::getAllocator(5)), m_infos() {}

}  // namespace gf
