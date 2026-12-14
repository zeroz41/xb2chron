#define MM_LIB_FROM_NAVI
#include "classes/navi/NvmshResMan.h"
#include "classes/navi/NvmshManager.h"
#include "classes/ml/DevFileTh.h"
#include "ml/DevFileParamTh.h"
#include "ml/EventFileTh.h"
#include "mtl/MemManager.h"
#include "navi/NvmshAccUtil.h"
#include "navi/NvmshResData.h"
#include "navi/NvmshUtil.h"
#include "mm/Math.h"

namespace navi {

NvmshResData::NvmshResData() : m_flags(0), m_counter(0), m_info(nullptr), m_readArg(0), m_memObj(nullptr) {}

NvmshResData::~NvmshResData() {}

void NvmshResData::update(NvmshResMemMan* memMan) {
    if (!(m_flags & 1)) {
        return;
    }
    if (m_flags & 4) {
        if (++m_counter > 3) {
            m_flags = 0;
            m_counter = 0;
            m_navi[0].clear();
            m_navi[1].clear();
            if (m_memObj != nullptr) {
                for (NvmshResMemObj* obj = memMan->m_usedList.m_head; obj != nullptr; obj = obj->m_next) {
                    if (obj == m_memObj) {
                        memMan->clearMemObj(obj);
                        break;
                    }
                }
                m_memObj = nullptr;
            }
        }
    } else {
        if (!(m_flags & 0x10) && ++m_counter > 15) {
            // unused for 16 frames: released
            m_counter = 0;
            m_flags |= 4;
        } else {
            if (m_flags & 0x10) {
                m_counter = 0;
            }
            if (m_memObj->m_flags & 4) {
                resetNavi();
                m_memObj->m_flags &= ~4;
            }
        }
    }
    m_flags &= ~0x10;
}

void NvmshResData::resetNavi() {
    const _NvMhAllReadObj* info = m_info;
    m_navi[0].clear();
    m_navi[1].clear();
    if (info->m_flags & 1) {
        m_navi[0].set(m_memObj->m_data);
        if (info->m_flags & 2) {
            m_navi[1].set(m_memObj->m_data + info->m_secondOfs);
        }
    } else if (info->m_flags & 2) {
        m_navi[1].set(m_memObj->m_data);
    }
}

void NvmshResData::createNavi() {
    const _NvMhAllReadObj* info = m_info;
    if (info->m_flags & 1) {
        m_navi[0].create(m_memObj->m_data);
        if (info->m_flags & 2) {
            m_navi[1].create(m_memObj->m_data + info->m_secondOfs);
        }
    } else if (info->m_flags & 2) {
        m_navi[1].create(m_memObj->m_data);
    }
    m_counter = 0;
    m_flags = 0x11;
}

NvmshResMan::NvmshResMan(mtl::ALLOC_HANDLE handle, int size, int acSize)
    : m_memMan(nullptr), m_allHead(nullptr), m_worldHead(nullptr), m_conectHead(nullptr), m_flags(0),
      m_workBuf(nullptr), m_worldId(0), m_readBank(0), m_writeBank(1) {
    for (int i = 0; i < 4; i++) {
        m_fileHandles[i] = nullptr;
        m_fileData[i] = nullptr;
    }
    m_bufferSize = size;
    m_buffer = static_cast<unsigned char*>(mtl::MemManager::allocate(
        handle,
        m_bufferSize + acSize + 0x460, 0x40,
        "no name", 0));
    m_memMan = new (handle, nullptr, 0) NvmshResMemMan(m_buffer, m_bufferSize, handle);
    m_workBuf = m_buffer + m_bufferSize;
    unsigned char* calc = m_buffer + (m_bufferSize + acSize);
    m_calcTbl = reinterpret_cast<_NaviCalcResTbl*>(calc);
    m_resInfo = reinterpret_cast<_NaviCalcResInfo*>(calc + sizeof(_NaviCalcResTbl) * 2);
    m_calcInfo = reinterpret_cast<NaviCalcGrid*>(calc + sizeof(_NaviCalcResTbl) * 2 + sizeof(_NaviCalcResInfo) * 2);
    memset(m_calcInfo, 0, sizeof(NaviCalcGrid));
    m_calcInfo->m_pos = mm::Vec3(100000.0f, 100000.0f, 100000.0f);
    m_calcInfo->m_max = mm::Vec3(-100000.0f, -100000.0f, -100000.0f);
    m_calcInfo->m_min = mm::Vec3(100000.0f, 100000.0f, 100000.0f);
    m_calcInfo->m_gridSize = 1.0f;
    m_calcInfo->m_invGridSize = 1.0f;
    m_calcTbl[0].m_info = m_calcInfo;
    m_calcTbl[1].m_info = m_calcInfo;
    for (int i = 0; i < 2; i++) {
        m_resInfo[i].m_bufs[0] = m_workBuf + i * 0x3f020;
        m_resInfo[i].m_sizes[0] = 0x3000;
        m_resInfo[i].m_bufs[2] = m_workBuf + i * 0x3f020 + 0x3000;
        m_resInfo[i].m_sizes[2] = 0x20;
        m_resInfo[i].m_bufs[1] = m_workBuf + i * 0x3f020 + 0x3020;
        m_resInfo[i].m_sizes[1] = 0x30000;
        m_resInfo[i].m_bufs[3] = m_workBuf + i * 0x3f020 + 0x33020;
        m_resInfo[i].m_bufs[4] = m_workBuf + i * 0x3f020 + 0x39020;
        m_resInfo[i].m_sizes[3] = 0x6000;
        m_resInfo[i].m_resMan = this;
    }
    m_acWork = reinterpret_cast<int*>(m_workBuf + 0x3f020 * 2);
    m_acWorkSize = acSize - 0x3f020 * 2;
    m_acWorkNum = (m_acWorkSize / 257) >> 2;
}

NvmshResMan::~NvmshResMan() {
    for (int i = 0; i < 4; i++) {
        if (m_fileHandles[i] != nullptr) {
            ml::DevFileTh::cancel(m_fileHandles[i], false);
        }
        m_fileHandles[i] = nullptr;
    }
    if (m_memMan != nullptr) {
        delete m_memMan;
        m_memMan = nullptr;
    }
    if (m_buffer != nullptr) {
        mtl::MemManager::deallocate(m_buffer, 0, false);
        m_buffer = nullptr;
    }
}

void NvmshResMan::setupResource(const unsigned char* resource, const char* name) {
    const _NvMhAllHead* all = reinterpret_cast<const _NvMhAllHead*>(resource);
    if (all->m_version == 0x1013) {
        m_fileName = name;
        int dot = m_fileName.findLast('.');
        if (dot != -1 && m_fileName.m_nLen > dot) {
            m_fileName.m_str[dot] = '\0';
            m_fileName.m_nLen = dot;
        }
        m_fileName += ".winvda";
        m_flags = (m_flags & 0xff00fff6) | 8;
        m_worldHead = nullptr;
        m_conectHead = nullptr;
        m_allHead = all;
        for (int i = 0; i < 26; i++) {
            m_resData[i].m_flags |= 4;
            m_resData[i].m_counter = 0;
        }
        for (int i = 0; i < 4; i++) {
            if (m_fileHandles[i] != nullptr) {
                ml::DevFileTh::cancel(m_fileHandles[i], false);
            }
            m_fileHandles[i] = nullptr;
            m_fileData[i] = nullptr;
        }
    }
}

void NvmshResMan::releaseResource() {
    m_flags = (m_flags & 0xff00fff4) | 9;
    for (int i = 0; i < 26; i++) {
        m_resData[i].m_flags |= 4;
        m_resData[i].m_counter = 0;
    }
    for (int i = 0; i < 4; i++) {
        if (m_fileHandles[i] != nullptr) {
            ml::DevFileTh::cancel(m_fileHandles[i], false);
        }
        m_fileHandles[i] = nullptr;
        m_fileData[i] = nullptr;
    }
}

void NvmshResMan::update() {
    if (m_flags & 0x20) {
        m_flags &= ~0x20;
    } else if ((m_flags & 0x12) == 2) {
        resourceNaviUpdate();
    }
    if (!(m_flags & 0xf0000)) {
        for (NvmshResMemObj* obj = m_memMan->m_usedList.m_head; obj != nullptr; obj = obj->m_next) {
            if (!(obj->m_flags & 1)) {
                if (obj->m_next != nullptr) {
                    obj->m_flags |= 2;
                    m_flags |= 0x10;
                }
                break;
            }
        }
    }
}

void NvmshResMan::tail() {
    bool written = m_writeBank != 0;
    m_writeBank = !written;
    m_readBank = written;
}

void NvmshResMan::updateMemMove(const mm::Vec3& pos, bool flag, const mm::Vec3& target, int worldId) {
    if (m_flags & 0x10) {
        if (!(m_flags & 0xf0000)) {
            NvmshResMemMan* memMan = m_memMan;
            NvmshResMemObj* obj = memMan->m_usedList.m_head;
            while (obj != nullptr && !(obj->m_flags & 2)) {
                obj = obj->m_next;
            }
            NvmshResMemObj* next;
            if (obj != nullptr && (next = obj->m_next) != nullptr) {
                // the next block's data moves down into this one's place, the two swap places
                unsigned char* dst = obj->m_data;
                unsigned int size = next->m_size;
                memcpy(dst, next->m_data, size);
                next->m_flags |= 4;
                unsigned char* data = obj->m_data;
                next->m_data = data;
                obj->m_data = data + next->m_size;
                NvmshResMemObj* prev = obj->m_prev;
                NvmshResMemObj* after = next->m_next;
                if (prev != nullptr) {
                    prev->m_next = next;
                } else {
                    memMan->m_usedList.m_head = next;
                }
                next->m_prev = prev;
                if (after != nullptr) {
                    after->m_prev = obj;
                } else {
                    memMan->m_usedList.m_tail = obj;
                }
                obj->m_prev = next;
                obj->m_next = after;
                next->m_next = obj;
                memMan->clearMemObj(obj);
            }
        }
        m_flags = (m_flags & ~0x30) | 0x20;
    }
    if (m_allHead != nullptr && !(m_flags & 1)) {
        resInfoUpdate(pos, flag, target, worldId);
        return;
    }
    notResCall(worldId);
}

void NvmshResMan::notResCall(int worldId) {
    unsigned int flags = m_flags;
    m_flags = flags & ~0x4000007;
    m_allHead = nullptr;
    m_worldHead = nullptr;
    m_conectHead = nullptr;
    if (flags & 8) {
        m_flags = (flags & ~0x400000f) | 4;
    }
    if (m_worldId != worldId) {
        m_worldId = worldId;
        m_flags |= 4;
    }
    if (m_flags & 4) {
        for (int i = 0; i < 26; i++) {
            m_resData[i].m_flags |= 4;
            m_resData[i].m_counter = 0;
        }
    }
    memset(m_calcTbl, 0, sizeof(_NaviCalcResTbl) * 2);
    m_calcTbl[0].m_info = m_calcInfo;
    m_calcTbl[1].m_info = m_calcInfo;
    m_freeNum = 0;
    for (long i = 0; i < 26; i++) {
        m_resData[i].update(m_memMan);
    }
}

void NvmshResMan::resInfoUpdate(const mm::Vec3& pos, bool flag, const mm::Vec3& target, int worldId) {
    for (int i = 0; i < 4; i++) {
        if ((m_flags & (0x110000 << i)) == (0x100000 << i)) {
            if (m_fileData[i] != nullptr) {
                m_fileData[i]->createNavi();
                m_fileData[i] = nullptr;
            }
            m_flags &= ~(0x100000 << i);
        }
    }
    unsigned int flags = m_flags;
    m_flags &= ~4;
    m_worldHead = nullptr;
    m_conectHead = nullptr;
    if (flags & 8) {
        m_flags = (flags & ~0xc) | 4;
    }
    if (m_worldId != worldId) {
        m_worldId = worldId;
        m_flags |= 4;
    }
    const _NvMhAllHead* all = m_allHead;
    const _NvMhAllWorldHead* worlds =
        reinterpret_cast<const _NvMhAllWorldHead*>(reinterpret_cast<const unsigned char*>(all) + all->m_worldOfs);
    int world = -1;
    for (int i = 0; i < all->m_worldNum; i++) {
        if (worlds[i].m_id == m_worldId) {
            world = i;
            break;
        }
    }
    if (m_flags & 4) {
        for (int i = 0; i < 26; i++) {
            m_resData[i].m_flags |= 4;
            m_resData[i].m_counter = 0;
        }
    }
    memset(m_calcTbl, 0, sizeof(_NaviCalcResTbl) * 2);
    m_calcTbl[0].m_info = m_calcInfo;
    m_calcTbl[1].m_info = m_calcInfo;
    if (world == -1) {
        m_flags &= ~0x4000002;
        m_freeNum = 0;
        for (int i = 0; i < 26; i++) {
            m_resData[i].update(m_memMan);
        }
        return;
    }
    m_worldHead = &worlds[world];
    calcNaviInfoUpdate(pos, m_worldHead, flag, target);
    if (all->m_conectOfs != 0) {
        m_conectHead = reinterpret_cast<const _NvMhAllWrdConectHead*>(
                           reinterpret_cast<const unsigned char*>(m_allHead) + all->m_conectOfs) +
                       world;
        calcConectInfoUpdate(m_worldHead, m_conectHead);
    }
    m_calcInfo->m_worldHead = m_worldHead;
    calcNaviObjUpdate();
}

void NvmshResMan::calcNaviObjUpdate() {
    for (int i = 0; i < 26; i++) {
        NvmshResData* data = &m_resData[i];
        data->update(m_memMan);
        if (!(data->m_flags & 1)) {
            if (!(data->m_flags & 2)) {
                m_freeData[m_freeNum] = data;
                m_freeNum++;
            }
        } else if (!(data->m_flags & 6)) {
            NvmshResObj* obj = &data->m_navi[0];
            if (obj->m_res != nullptr) {
                const NvmshResObj::Head* head = obj->m_head;
                int dx = head->m_cellX - m_calcInfo->m_base.x;
                int dy = head->m_cellY - m_calcInfo->m_base.y;
                bool inRange = static_cast<unsigned int>(dx) < 5 && static_cast<unsigned int>(dy) < 5;
                if (inRange) {
                    int idx = dy * 5 + dx;
                    m_calcTbl[0].m_mask |= 1 << idx;
                    m_calcTbl[0].m_objs[idx] = &data->m_navi[0];
                    m_calcTbl[0].m_ofs[idx] = m_calcTbl[0].m_total;
                    m_calcTbl[0].m_total += head->m_workSize;
                    m_calcTbl[1].m_mask |= 1 << idx;
                    m_calcTbl[1].m_objs[idx] = &data->m_navi[1];
                    m_calcTbl[1].m_ofs[idx] = m_calcTbl[1].m_total;
                    m_calcTbl[1].m_total += head->m_workSize;
                }
                if ((m_flags & 0x04000000) && head->m_cellX == m_calcInfo->m_target.x &&
                    head->m_cellY == m_calcInfo->m_target.y) {
                    m_calcTbl[0].m_targetObj = &data->m_navi[0];
                    m_calcTbl[1].m_targetObj = &data->m_navi[1];
                    inRange = true;
                }
                if (inRange) {
                    data->m_flags |= 0x10;
                }
            }
        }
    }
    m_calcTbl[0].m_alignTotal = m_calcTbl[0].m_total;
    if (m_calcTbl[0].m_alignTotal & 0x1f) {
        m_calcTbl[0].m_alignTotal = (m_calcTbl[0].m_alignTotal & ~0x1f) + 0x20;
    }
    m_calcTbl[1].m_alignTotal = m_calcTbl[1].m_total;
    if (m_calcTbl[1].m_alignTotal & 0x1f) {
        m_calcTbl[1].m_alignTotal = (m_calcTbl[1].m_alignTotal & ~0x1f) + 0x20;
    }
}

void NvmshResMan::calcConectInfoUpdate(const _NvMhAllWorldHead* head, const _NvMhAllWrdConectHead* conect) {
    for (int i = 0; i < 2; i++) {
        if (conect->m_layerOfs[i] != 0) {
            const _NvMhConectData* data = reinterpret_cast<const _NvMhConectData*>(
                reinterpret_cast<const unsigned char*>(m_allHead) + conect->m_layerOfs[i]);
            const unsigned char* base = reinterpret_cast<const unsigned char*>(data);
            unsigned int size = (data->m_num / 32) * 4 + 4;
            if (size % 32 != 0) {
                size += 32 - size % 32;
            }
            m_calcTbl[i].m_conectSize = size;
            _NaviCalcResTbl* tbl = &m_calcTbl[i];
            tbl->m_conect = data;
            tbl->m_conectBlocks[0] = base + data->m_blockOfs0;
            tbl->m_conectBlocks[1] = base + data->m_blockOfs1;
            tbl->m_conectBlocks[2] = base + data->m_blockOfs2;
            tbl->m_conectBlocks[3] = base + data->m_blockOfs3;
            tbl->m_conectBlocks[4] = base + data->m_blockOfs4;
            tbl->m_conectBlocks[5] = base + data->m_blockOfs7;
            if (data->m_blockNum5 != 0) {
                tbl->m_conectBlocks[6] = base + data->m_blockOfs5;
            }
            if (data->m_blockNum6 != 0) {
                tbl->m_conectBlocks[7] = base + data->m_blockOfs6;
            }
        }
    }
}

NvmshResData* NvmshResMan::createNaviDataRead(const _NvMhAllReadObj* read, int bank, int arg) {
    if (m_freeNum == 0) {
        return nullptr;
    }
    NvmshResMemObj* obj = m_memMan->allocMemObj(read->m_size);
    if (obj == nullptr) {
        return nullptr;
    }
    NvmshResData* data = m_freeData[m_freeNum - 1];
    data->m_memObj = obj;
    ml::DevFileParamTh param;
    param.m_buffer = obj->m_data;
    param.m_size = read->m_size;
    param.m_path = m_fileName.m_str;
    param.m_offset = read->m_fileOfs;
    param.m_readSize = read->m_size;
    param.m_listener = this;
    param.m_prio = ml::FILE_PRIO(1);
    m_fileHandles[bank] = ml::DevFileTh::readFile(param);
    data->m_flags |= 2;
    data->m_info = read;
    data->m_readArg = arg;
    m_flags |= 0x10000 << bank;
    m_flags |= 0x100000 << bank;
    m_freeNum--;
    return data;
}

bool NvmshResMan::OnFileEvent(ml::EventFileTh* event) {
    if (event->m_kind == 2) {
        for (int i = 0; i < 4; i++) {
            if (m_fileHandles[i] == event->m_handle) {
                m_fileHandles[i] = nullptr;
                m_flags &= ~(0x10000 << i);
                break;
            }
        }
    }
    return true;
}

NvmshResMemObj::NvmshResMemObj() : m_prev(nullptr), m_next(nullptr), m_flags(0), m_data(nullptr), m_size(0) {}

NvmshResMemMan::NvmshResMemMan(unsigned char* data, unsigned int size, mtl::ALLOC_HANDLE handle)
    : m_freeList(), m_usedList() {
    NvmshResMemObj* objs = static_cast<NvmshResMemObj*>(
        mtl::MemManager::allocate(handle, sizeof(NvmshResMemObj) * 38, 0x40, "no name", 0));
    m_objs = objs;
    for (int i = 0; i < 38; i++) {
        new (&objs[i]) NvmshResMemObj();
    }
    objs[0].m_data = data;
    objs[0].m_size = size;
    m_usedList.pushBack(&objs[0]);
    for (int i = 1; i < 38; i++) {
        m_freeList.pushBack(&objs[i]);
    }
}

NvmshResMemMan::~NvmshResMemMan() {
    if (m_objs != nullptr) {
        mtl::MemManager::deallocate(m_objs, 0, false);
        m_objs = nullptr;
    }
}

// the twin of ml::DrCalcTexStreamMan::clearMemObj: a block taken off the used list leaves it unlinked
void NvmshResMemMan::clearMemObj(NvmshResMemObj* obj) {
    NvmshResMemObj* prev = obj->m_prev;
    obj->m_flags = 0;
    if (prev != nullptr && !(prev->m_flags & 1)) {
        prev->m_size = prev->m_size + obj->m_size;
        m_usedList.remove(obj);
        m_freeList.pushBack(obj);
        obj = prev;
    }
    NvmshResMemObj* next = obj->m_next;
    if (next != nullptr && !(next->m_flags & 1)) {
        obj->m_size += next->m_size;
        m_usedList.remove(next);
        next->m_flags = 0;
        m_freeList.pushBack(next);
    }
}

NvmshResObj::NvmshResObj() : m_valid(0), m_res(nullptr), m_head(nullptr) {
    for (int i = 0; i < 8; i++) {
        m_blocks[i] = nullptr;
    }
}

NvmshResObj::~NvmshResObj() {}

NvmshAccUtil::NvmshAccUtil() : m_manager(mm::mtl::PtrSingleton<NvmshManager>::sys()), m_flag(false) {}

bool NvmshAccUtil::testNaviColi(mm::Vec3& out, const mm::Vec3& pos, float up, float down, int layer) {
    return testNaviColiRange(out, pos, 0.01f, up, down, layer);
}

NvmshUtilColi::NvmshUtilColi() {
    m_useParam = false;
    m_useVec = false;
    m_useOldMesh = false;
    m_useWayPoint = false;
    m_radius = 3.0f;
    m_meshIdx = -1;
    m_meshSub = -1;
    m_attr = 0x80;
    m_hitNum = 0;
}

void NvmshUtilColi::setupGrpInfo() {
    if (m_hitNum != 0) {
        setConect(m_result->m_tbl, m_obj);
    }
}

int NvmshUtil::getConectPriIdx(int a, int b, int num, const unsigned char* table) {
    int idx;
    if (a > b) {
        idx = b * num - ((b * b + b) >> 1) + (a - b - 1);
    } else {
        idx = a * num - ((a * a + a) >> 1) + (b - a - 1);
    }
    return table[idx] + 1;
}

void NvmshUtilColi::setAttr(bool clear, unsigned int attr) {
    if (clear) {
        m_attr &= ~attr;
    } else {
        m_attr |= attr;
    }
}

bool NvmshUtilConect::seachSeamConectAStar(NvmshConectResult* result, bool flag) {
    m_result = result;
    m_flag = flag;
    return calcSeamAStar();
}

void NvmshUtil::getConectDirXY(int& x, int& y, const _NvMhMeshAdjacency* adj) {
    int dir = (adj->m_info >> 4) & 3;
    x = NAVI_UTIL_OFFX[dir];
    y = NAVI_UTIL_OFFY[dir];
}

void NvmshUtil::getPosCenterToLine(mm::Vec3& out, const mm::Vec3& pos, const mm::Vec3& a, const mm::Vec3& b,
                                   float min, float max) {
    mm::Vec3 d = b - a;
    float lenSq = d.dot(d);
    float t;
    if (mm::fabs(lenSq) >= 0.001f) {
        t = d.dot(pos - a) / lenSq;
    } else {
        t = 0.0f;
    }
    if (t < min) {
        t = min;
    }
    if (t > max) {
        t = max;
    }
    mm::Vec3 move = d * t;
    out.x = a.x + move.x;
    out.y = a.y + move.y;
    out.z = a.z + move.z;
}

void NvmshUtil::getPosCenterToXZLineLength(mm::Vec3& out, const mm::Vec3& pos, const mm::Vec3& a,
                                           const mm::Vec3& b, float len) {
    mm::Vec3 d = b - a;
    float lenSq = d.x * d.x + d.z * d.z;
    float t;
    float min = 0.5f;
    float max = 0.5f;
    if (mm::fabs(lenSq) >= 0.001f) {
        t = (d.x * (pos.x - a.x) + d.z * (pos.z - a.z)) / lenSq;
        if (len * len <= lenSq) {
            min = len / ::sqrtf(lenSq);
            max = 1.0f - min;
        }
    } else {
        t = 0.0f;
    }
    if (min > t) {
        t = min;
    }
    if (max < t) {
        t = max;
    }
    mm::Vec3 move = d * t;
    out.x = a.x + move.x;
    out.y = a.y + move.y;
    out.z = a.z + move.z;
}

bool NvmshUtil::getSubLineToLine(const mm::Vec3& pos, const mm::Vec3& dir, const mm::Vec3& a, const mm::Vec3& b) {
    float ex = b.x - a.x;
    float ez = b.z - a.z;
    float cross = dir.x * ez - ex * dir.z;
    if (cross <= 0.0001f && cross >= -0.0001f) {
        return false;
    }
    float px = pos.x - a.x;
    float pz = pos.z - a.z;
    float s = (ex * pz - ez * px) / cross;
    if (s < 0.0f || s > 1.0f) {
        return false;
    }
    float t = (dir.x * pz - dir.z * px) / cross;
    return !(t < 0.0f) && !(t > 1.0f);
}

bool NvmshUtil::getSubLineToLine(const mm::Vec3& pos, const mm::Vec3& dir, const mm::Vec3& a, const mm::Vec3& b,
                                 float min, float max) {
    float ex = b.x - a.x;
    float ez = b.z - a.z;
    float cross = dir.x * ez - ex * dir.z;
    if (cross <= 0.0001f && cross >= -0.0001f) {
        return false;
    }
    float px = pos.x - a.x;
    float pz = pos.z - a.z;
    float s = (ex * pz - ez * px) / cross;
    if (s < min || s > max) {
        return false;
    }
    float t = (dir.x * pz - dir.z * px) / cross;
    return !(t < min) && !(t > max);
}

bool NvmshUtilColi::treeWayPoint(const _NvMhWayPointTree* tree) {
    if (tree->m_maxX < m_min.x) return false;
    if (tree->m_minX > m_max.x) return false;
    if (tree->m_maxZ < m_min.z) return false;
    if (tree->m_minZ > m_max.z) return false;
    if (tree->m_maxY < m_min.y) return false;
    if (tree->m_minY > m_max.y) return false;
    const unsigned short* indices = reinterpret_cast<const unsigned short*>(m_treeWork[4]) + tree->m_wpOfs;
    int wpNum = tree->m_wpNum;
    if (wpNum != 0) {
        do {
            if (checkWayPoint(*indices)) {
                return true;
            }
            indices++;
        } while (--wpNum != 0);
    }
    int childNum = tree->m_childNum;
    if (childNum != 0) {
        do {
            const _NvMhWayPointTree* nodes = reinterpret_cast<const _NvMhWayPointTree*>(m_treeWork[3]);
            if (treeWayPoint(&nodes[*indices++])) {
                return true;
            }
        } while (--childNum != 0);
    }
    return false;
}

NvmshUtilConect::NvmshUtilConect() : m_running(false) {}

bool NvmshUtilConect::seachConectAStar(NvmshConectResult* result, bool flag) {
    m_result = result;
    m_flag = flag;
    return calcConectAStar();
}

void NvmshUtilConect::stockResult(int node, const unsigned char* pri, int fastNum, int endNum) {
    // the fast part of the route is stocked at the end of the route buffer, with room for the end part after it
    int fastMax = fastNum + 10;
    int fastCount = stockFastResult(
        reinterpret_cast<unsigned short*>(m_result->m_route + (m_result->m_routeSize - (fastNum + (endNum + 10) + 12) *
                                                                                         sizeof(unsigned short))),
        node, fastMax);
    unsigned short* work = reinterpret_cast<unsigned short*>(
        m_result->m_route + (m_result->m_routeSize - (endNum + fastCount + 12) * sizeof(unsigned short)));
    int endCount;
    if (endNum + 10 >= 2) {
        endCount = stockEndResult(work + fastCount, node, endNum + 10);
    } else {
        work[fastCount] = node;
        endCount = 1;
    }
    int total = endCount + fastCount;
    m_result->m_routeNum = total;
    unsigned short* dst = reinterpret_cast<unsigned short*>(m_result->m_route + m_result->m_routeSize);
    for (int i = total - 1; i >= 0; i--) {
        dst[i - total] = work[i];
    }
    m_result->m_linkIdx = 0;
    if (m_result->m_routeNum > 1) {
        const unsigned short* route = reinterpret_cast<const unsigned short*>(
            m_result->m_route + (m_result->m_routeSize - m_result->m_routeNum * sizeof(unsigned short)));
        const _NaviCalcResTbl* tbl = m_result->m_tbl;
        const _NvMhConectNode* nodes = reinterpret_cast<const _NvMhConectNode*>(tbl->m_conectBlocks[2]);
        unsigned short next = route[1];
        int linkNum = nodes[route[0]].m_linkNum;
        if (linkNum != 0) {
            const unsigned int* link =
                reinterpret_cast<const unsigned int*>(tbl->m_conectBlocks[3]) + nodes[route[0]].m_linkOfs;
            int best = 10000;
            for (int j = 0; j < linkNum; j++) {
                unsigned int end = link[j];
                const _NvMhConectPair* pairs = reinterpret_cast<const _NvMhConectPair*>(tbl->m_conectBlocks[4]);
                if ((pairs[end & 0xfffffff].m_ends + (end >> 31))->m_node == next) {
                    int cost = pri[j];
                    if (best > cost) {
                        m_result->m_linkIdx = j;
                        best = cost;
                    }
                }
            }
        }
    }
}

int NvmshUtilConect::stockFastResult(unsigned short* route, int node, int num) {
    const _NaviCalcResTbl* tbl = m_result->m_tbl;
    const unsigned int* bits = reinterpret_cast<const unsigned int*>(m_result->m_info->m_bufs[0]);
    const unsigned short* costs = reinterpret_cast<const unsigned short*>(m_result->m_info->m_bufs[1]);
    int count = 0;
    for (int i = num - 1; i >= 0; i--) {
        int best = 1000000;
        if (count != 0) {
            best = costs[node] & 0x7fff;
        }
        const _NvMhConectNode* nodes = reinterpret_cast<const _NvMhConectNode*>(tbl->m_conectBlocks[2]);
        int linkNum = nodes[node].m_linkNum;
        if (linkNum == 0) {
            return count;
        }
        const unsigned int* link =
            reinterpret_cast<const unsigned int*>(tbl->m_conectBlocks[3]) + nodes[node].m_linkOfs;
        const _NvMhConectPair* pairs = reinterpret_cast<const _NvMhConectPair*>(tbl->m_conectBlocks[4]);
        int next = -1;
        for (int j = 0; j < linkNum; j++) {
            unsigned int end = link[j];
            unsigned int other = (pairs[end & 0xfffffff].m_ends + (end >> 31))->m_node;
            if ((bits[other >> 5] & (1 << (other & 0x1f))) != 0 && !(costs[other] & 0x8000)) {
                int cost = costs[other] & 0x7fff;
                if (cost < best) {
                    best = cost;
                    next = other;
                }
            }
        }
        if (next == -1) {
            break;
        }
        count++;
        route[i] = next;
        node = next;
    }
    return count;
}


NvmshUtilSeach::NvmshUtilSeach() : m_option0(false), m_option1(false) {}

bool NvmshUtilSeach::seachAStar(NvmshAStarResult* result) {
    m_result = result;
    result->m_count = 0;
    return calcAStar();
}

void NvmshUtilSeach::stockGridTbl(const unsigned int* bits) {
    for (int y = 0; y < 5; y++) {
        for (int x = 0; x < 5; x++) {
            int idx = y * 5 + x;
            if (bits[idx >> 5] & (1 << (idx & 0x1f))) {
                NvmshAStarResult* result = m_result;
                NvmshAcObjBase::ReadCell* cell = &result->m_cells[result->m_count];
                result->m_count++;
                cell->x = m_grid->m_base.x + x;
                cell->y = m_grid->m_base.y + y;
            }
        }
    }
}

const int NvmshUtil::NAVI_UTIL_OFFX[4] = {1, 0, -1, 0};
const int NvmshUtil::NAVI_UTIL_OFFY[4] = {0, 1, 0, -1};

// 2.0.0's symbols name them; NAVI_UTIL_ADJTBL's four entries point at them.
const unsigned char NvmshUtil::NAVI_UTIL_ADJTBL3[3 * 3] = {0, 0, 1, 0, 0, 2, 1, 2, 0};
const unsigned char NvmshUtil::NAVI_UTIL_ADJTBL4[4 * 4] = {0, 0, 1, 2, 0, 0, 3, 4, 1, 3, 0, 5, 2, 4, 5, 0};
const unsigned char NvmshUtil::NAVI_UTIL_ADJTBL5[5 * 5] = {0, 0, 1, 2, 3, 0, 0, 4, 5, 6, 1, 4, 0,
                                                            7, 8, 2, 5, 7, 0, 9, 3, 6, 8, 9, 0};
const unsigned char NvmshUtil::NAVI_UTIL_ADJTBL6[6 * 6] = {0, 0,  1,  2,  3,  4, 0,  0,  5,  6, 7, 8,
                                                            1, 5,  0,  9,  10, 11, 2, 6,  9,  0,  12, 13,
                                                            3, 7,  10, 12, 0,  14, 4, 8,  11, 13, 14, 0};

const unsigned char* NvmshUtil::NAVI_UTIL_ADJTBL[4] = {NAVI_UTIL_ADJTBL3, NAVI_UTIL_ADJTBL4, NAVI_UTIL_ADJTBL5,
                                                       NAVI_UTIL_ADJTBL6};

}  // namespace navi
