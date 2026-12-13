#include "classes/gf/GfMenuMapInfo.h"
#include "classes/gf/GfAllocator.h"
#include "classes/fw/CommonResource.h"
#include "ui/UIUtil.h"
#include "gf/GfMenuObjUtil.h"
#include "plugin/Bdat.h"
#include <string.h>
#include "gf/FileStaticVec3.h"

namespace gf {

GfMenuMapInfo::MiniIconList::MiniIconList() : mm::mtl::Vector<MiniIcon>(gf::getAllocator(ALLOCATOR(0))) {}

GfMenuMapInfo::GfMenuMapInfo(const GfSetupParam& param)
    : m_initialized(false), m_mapResources(getAllocator(ALLOCATOR(0))), m_segInfos(getAllocator(ALLOCATOR(0))),
      m_curMapIndex(-1), m_curAreaIndex(-1), m_reserved58(0), m_segOffsX(0), m_segOffsY(0), m_segImageOffsX(0),
      m_segImageOffsY(0), m_reserved6c(0), m_mapRatioX(0), m_mapRatioY(0), m_mapX(0), m_mapY(0), m_mapWidth(0),
      m_mapHeight(0), m_isIraSpecialArea(false), pad_2f0(nullptr), pad_2f8(0), pad_300(nullptr), pad_308(0), m_mapInfoBdat(nullptr) {
    initialize(param);
}

GfMenuMapInfo::~GfMenuMapInfo() {}

void GfMenuMapInfo::build(const GfSetupParam& param) {
#line 117
    new (getAllocator(ALLOCATOR(1)), GF_NEW_FILE, GF_NEW_LINE, 8) GfMenuMapInfo(param);
}

void GfMenuMapInfo::destroy() {
    GfMenuMapInfo* info = get();
    info->finalize();
    delete info;
}

void GfMenuMapInfo::initialize(const GfSetupParam& param) {
    for (int i = 0; i < 15; i++) {
        m_miniIcons[i].reserve(64);
    }
    m_initialized = true;
}

void GfMenuMapInfo::finalize() {
    if (m_mapResources.capacity() != 0) {
        for (unsigned int i = 0; i < m_mapResources.size(); i++) {
            if (m_mapResources[i] != nullptr) {
                m_mapResources[i]->release();
                m_mapResources[i] = nullptr;
            }
        }
        m_mapResources.clear();
    }
    if (m_segInfos.capacity() != 0) {
        for (unsigned int i = 0; i < m_segInfos.size(); i++) {
            if (m_segInfos[i].m_resource != nullptr) {
                m_segInfos[i].m_resource->release();
                m_segInfos[i].m_resource = nullptr;
            }
        }
        m_segInfos.clear();
    }
    for (int i = 0; i < 15; i++) {
        m_miniIcons[i].clear();
    }
    m_initialized = false;
}

bool GfMenuMapInfo::isInitialized() {
    GfMenuMapInfo* info = get();
    if (info != nullptr && info->m_initialized) {
        return !isLoading();
    }
    return false;
}

bool GfMenuMapInfo::isLoading() {
    GfMenuMapInfo* info = get();
    if (info != nullptr) {
        if (info->m_mapResources.capacity() != 0) {
            for (unsigned int i = 0; i < info->m_mapResources.size(); i++) {
                if (!info->m_mapResources[i]->valid()) {
                    return true;
                }
            }
        }
        if (info->m_segInfos.capacity() != 0) {
            for (unsigned int i = 0; i < info->m_segInfos.size(); i++) {
                if (!info->m_segInfos[i].m_resource->valid()) {
                    return true;
                }
            }
        }
    }
    return false;
}

int GfMenuMapInfo::getMapAreaCount(int index) {
    GfMenuMapInfo* info = get();
    if (info == nullptr) {
        return -1;
    }
    if (index < info->m_mapResources.size() && info->m_mapResources[index]->valid()) {
        if (info->m_mapResources[index]->getAssetName() == nullptr) {
            return 0;
        }
        return static_cast<MapData*>(info->m_mapResources[index]->getAssetData())->m_areaCount;
    }
    return 0;
}

bool GfMenuMapInfo::getMapArea(int index, unsigned int area, MapAreaInfo& out) {
    GfMenuMapInfo* info = get();
    if (info != nullptr && index < info->m_mapResources.size() && info->m_mapResources[index]->valid()) {
        if (info->m_mapResources[index]->getAssetName() == nullptr) {
            return false;
        }
        MapData* data = static_cast<MapData*>(info->m_mapResources[index]->getAssetData());
        if (area < data->m_areaCount) {
            out = data->m_areas[area];
            return true;
        }
    }
    return false;
}

const GfMenuMapInfo::MapAreaInfo* GfMenuMapInfo::getMapArea(int index, unsigned int area) {
    GfMenuMapInfo* info = get();
    if (info != nullptr && index < info->m_mapResources.size() && info->m_mapResources[index]->valid()) {
        if (info->m_mapResources[index]->getAssetName() == nullptr) {
            return nullptr;
        }
        MapData* data = static_cast<MapData*>(info->m_mapResources[index]->getAssetData());
        if (area < data->m_areaCount) {
            return &data->m_areas[area];
        }
        return nullptr;
    }
    return nullptr;
}

bool GfMenuMapInfo::getMapAreaFromName(int index, const char* name, MapAreaInfo& out) {
    GfMenuMapInfo* info = get();
    if (info != nullptr && index < info->m_mapResources.size() && info->m_mapResources[index]->valid()) {
        if (info->m_mapResources[index]->getAssetName() == nullptr) {
            return false;
        }
        MapData* data = static_cast<MapData*>(info->m_mapResources[index]->getAssetData());
        for (unsigned int i = 0; i < data->m_areaCount; i++) {
            if (strcmp(data->m_areas[i].m_name, name) == 0) {
                out = data->m_areas[i];
                return true;
            }
        }
    }
    return false;
}

const GfMenuMapInfo::MapAreaInfo* GfMenuMapInfo::getMapAreaFromName(int index, const char* name) {
    GfMenuMapInfo* info = get();
    if (info != nullptr && index < info->m_mapResources.size() && info->m_mapResources[index]->valid()) {
        if (info->m_mapResources[index]->getAssetName() == nullptr) {
            return nullptr;
        }
        MapData* data = static_cast<MapData*>(info->m_mapResources[index]->getAssetData());
        for (unsigned int i = 0; i < data->m_areaCount; i++) {
            if (strcmp(data->m_areas[i].m_name, name) == 0) {
                return &data->m_areas[i];
            }
        }
    }
    return nullptr;
}

unsigned int GfMenuMapInfo::getCurMapInfoID() {
    GfMenuMapInfo* info = get();
    if (info != nullptr) {
        int area = info->m_curAreaIndex;
        if (area < info->m_segInfos.size()) {
            return info->m_segInfos[area].m_floorId;
        }
    }
    return 0;
}

bool GfMenuMapInfo::isIraSpecialAreaCheck(const mm::Vec3& pos, const MapAreaInfo& area) {
    if (!GfMenuObjUtil::isValidExpansion(3)) {
        return false;
    }
    if (m_isIraSpecialArea == 1 && strcmp(area.m_name, "dlc3_ma40a_f01") == 0) {
        if (pos.y > -47.0f) {
            return true;
        }
        if (!(pos.x < -350.0f || pos.x > -250.0f)) {
            if (pos.z < 150.0f || pos.z > 360.0f) {
                if (pos.y > -54.0f) {
                    return true;
                }
            }
        } else {
            if (pos.y > -54.0f) {
                return true;
            }
        }
    }
    return false;
}

bool GfMenuMapInfo::isIraSpecialAreaCheckForGimmick(const mm::Vec3& pos, const char* mapName, const char* otherName) {
    if (!GfMenuObjUtil::isValidExpansion(3)) {
        return false;
    }
    if (strcmp(mapName, "dlc3_ma40a_f01") == 0 && strcmp(otherName, "dlc3_ma40a_f03") == 0) {
        if (pos.y > -47.0f) {
            return true;
        }
        if (pos.x < -350.0f || pos.x > -250.0f) {
            if (pos.y > -54.0f) {
                return true;
            }
        } else {
            unsigned char outside = pos.z < 150.0f || pos.z > 360.0f;
            if (pos.y > -54.0f && outside) {
                return true;
            }
        }
    }
    if (strcmp(mapName, "dlc3_ma40a_f03") == 0 && strcmp(otherName, "dlc3_ma40a_f01") == 0) {
        if (pos.y > -47.0f) {
            return true;
        }
        if (pos.x < -350.0f || pos.x > -250.0f) {
            if (pos.y > -54.0f) {
                return true;
            }
        } else {
            unsigned char outside = pos.z < 150.0f || pos.z > 360.0f;
            if (pos.y > -54.0f && outside) {
                return true;
            }
        }
    }
    return false;
}

bool GfMenuMapInfo::getMapSegImageOffs(mm::Pnt<short>& offs) {
    GfMenuMapInfo* info = get();
    if (info == nullptr || isLoading()) {
        return false;
    }
    if (info->m_curMapIndex == -1 || info->m_curAreaIndex == -1) {
        return false;
    }
    offs.x = info->m_segImageOffsX;
    offs.y = info->m_segImageOffsY;
    return true;
}

bool GfMenuMapInfo::getMiniIconList(unsigned int kind, const mm::mtl::Vector<MiniIcon>** list) {
    GfMenuMapInfo* info = get();
    if (kind < 15 && info != nullptr) {
        *list = &info->m_miniIcons[kind];
        return true;
    }
    return false;
}

bool GfMenuMapInfo::getMapRatio(float& x, float& y) {
    GfMenuMapInfo* info = get();
    if (info == nullptr) {
        return false;
    }
    x = info->m_mapRatioX;
    y = info->m_mapRatioY;
    return true;
}

bool GfMenuMapInfo::getMapSize(short& x, short& y, short& width, short& height) {
    GfMenuMapInfo* info = get();
    if (info == nullptr) {
        return false;
    }
    x = info->m_mapX;
    y = info->m_mapY;
    width = info->m_mapWidth;
    height = info->m_mapHeight;
    return true;
}

bool GfMenuMapInfo::getCurMapAreaInfo(MapAreaInfo& out) {
    GfMenuMapInfo* info = get();
    if (info == nullptr) {
        return false;
    }
    return getMapArea(info->m_curMapIndex, info->m_curAreaIndex, out);
}

bool GfMenuMapInfo::getCurMapRegionInfo(RegionInfo& region) {
    GfMenuMapInfo* info = get();
    if (info != nullptr) {
        SegData* data = static_cast<SegData*>(info->m_segInfos[info->m_curAreaIndex].m_resource->getAssetData());
        if (data != nullptr) {
            region.m_offsX = info->m_segOffsX;
            region.m_offsY = info->m_segOffsY;
            region.m_width = data->m_width;
            region.m_height = data->m_height;
        }
    }
    return false;
}

static inline void lowerFileName(mm::mtl::FixStr<128>& path) {
    int pos = path.findLast('/');
    if (pos == -1) {
        pos = path.findLast('\\');
    }
    int start = pos == -1 ? 0 : pos;
    for (int i = start; i < path.m_nLen; i++) {
        if (static_cast<unsigned char>(path.m_str[i]) > 0x80) {
            return;
        }
    }
    for (int i = start; i < path.m_nLen; i++) {
        if (path.m_str[i] >= 'A' && path.m_str[i] <= 'Z') {
            path.m_str[i] += 0x20;
        }
    }
}

void GfMenuMapInfo::setupMapInfo() {
    GfMenuMapInfo* info = get();
    if (info == nullptr) {
        return;
    }
    unsigned char* bdat = Bdat::getFP("MNU_MapInfoFile");
    mm::mtl::FixStr<128> path;
    if (GfMenuObjUtil::isValidExpansion(3)) {
        bdat = Bdat::getFP("MNU_MapInfoFile_ira");
    }
    if (info->m_mapInfoBdat != nullptr && info->m_mapInfoBdat == bdat) {
        return;
    }
    unsigned int count = Bdat::getIdCount(bdat);
    if (count == 0) {
        return;
    }
    if (info->m_mapResources.capacity() != 0) {
        for (unsigned int i = 0; i < info->m_mapResources.size(); i++) {
            if (info->m_mapResources[i] != nullptr) {
                info->m_mapResources[i]->release();
                info->m_mapResources[i] = nullptr;
            }
        }
        info->m_mapResources.clear();
    }
    info->m_mapResources.reserve(count);
    for (int i = 0; i < Bdat::getIdCount(bdat); i++) {
        const char* name = reinterpret_cast<const char*>(Bdat::getVal(bdat, "file_name", Bdat::getIdTop(bdat) + i));
        path.format("/%s/minimap/%s.mi", ui::UIUtil::getRootFolder(), name);
        lowerFileName(path);
        fw::CommonResource* rsc = fw::CommonResource::request(getAllocator(ALLOCATOR(0)), path.m_str, 10, false);
        if (rsc != nullptr) {
            info->m_mapResources.push_back(rsc);
        }
    }
    info->m_mapInfoBdat = bdat;
    info->m_curMapIndex = -1;
}

}  // namespace gf

// the segment vector's growth (its user is not written yet)
template void mm::mtl::Vector<gf::GfMenuMapInfo::SegInfo>::expand(size_t, size_t);
template void mm::mtl::Vector<gf::GfMenuMapInfo::MiniIcon>::push_back(const gf::GfMenuMapInfo::MiniIcon&);
