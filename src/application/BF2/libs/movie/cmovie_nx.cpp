#include "arc/CArcData.h"
#include "classes/CMovieNX/CMovie.h"
#include "classes/movie/MoviePlayer.h"
#include "classes/ml/WorkCpu.h"
#include "ml/MlMem.h"
#include "classes/ml/DevFileTh.h"
#include "classes/mm/mtl/IAllocator.h"
#include "mtl/MemManager.h"
#include "nn/diag.h"
#include "nn/os.h"
#include "mm/mtl/Hash.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

namespace arc {

CArcData::CArcData(void* data) : m_data(nullptr), m_contents(nullptr) {
    setData(data);
}

void CArcData::setData(void* data) {
    if (data != nullptr) {
        m_data = static_cast<Header*>(data);
        m_contents = reinterpret_cast<File*>(reinterpret_cast<char*>(data) + m_data->m_contentsOffset);
    }
}

unsigned int CArcData::getFiles() const {
    if (m_data == nullptr) {
        return 0;
    }
    return m_data->m_files;
}

const char* CArcData::getStr() const {
    if (m_data == nullptr) {
        return "";
    }
    return m_data->m_str;
}

void* CArcData::getFileAdr(unsigned int index) const {
    if (m_data == nullptr) {
        return nullptr;
    }
    if (index >= m_data->m_files) {
        return nullptr;
    }
    if (m_contents[index].m_size == 0) {
        return nullptr;
    }
    return reinterpret_cast<char*>(m_data) + m_contents[index].m_offset;
}

void* CArcData::getFileAdr(const char* name) const {
    int index = find(name);
    if (index == -1) {
        return nullptr;
    }
    return getFileAdr(static_cast<unsigned int>(index));
}

int CArcData::find(const char* name) const {
    if (name == nullptr || m_data == nullptr) {
        return -1;
    }
    if (m_data->m_version >= 0x102) {
        unsigned int hash = mm::mtl::hashStrCrc(name);
        int lo = 0;
        int hi = getFiles();
        while (lo <= hi) {
            int mid = (lo + hi) >> 1;
            const File& file = m_contents[mid];
            if (hash == file.m_hash) {
                int cmp = strcmp(name, file.m_name);
                if (cmp == 0) {
                    return mid;
                }
                if (cmp > 0) {
                    lo = mid + 1;
                } else {
                    hi = mid - 1;
                }
            } else if (hash > file.m_hash) {
                lo = mid + 1;
            } else {
                hi = mid - 1;
            }
        }
    } else {
        unsigned int files = m_data->m_files;
        for (unsigned int i = 0; i < files; i++) {
            if (strcmp(getFileName(i), name) == 0) {
                return i;
            }
        }
    }
    return -1;
}

unsigned int CArcData::getFileSize(unsigned int index) const {
    if (m_data == nullptr) {
        return 0;
    }
    if (index >= m_data->m_files) {
        return 0;
    }
    return m_contents[index].m_size;
}

const char* CArcData::getFileName(unsigned int index) const {
    if (index >= getFiles()) {
        return "";
    }
    return m_contents[index].m_name;
}

}  // namespace arc
namespace CMovieNX {

CMovie::CMovie() : m_flag10(false) {
    m_player = nullptr;
    m_unused = nullptr;
    m_src = nullptr;
    m_player = new (ml::MlMem::getProductMem(), nullptr, 0) MoviePlayer();
    m_jobGroup = ml::WorkCpu::createGroupHandle(1);
    ml::WorkCpu::entryJobThread(m_jobGroup, fn_7100719610, 3, this, nullptr, static_cast<ml::CPUID>(5), true, false);
}

unsigned int CMovie::fn_7100719610(void* movie, void*) {
    static_cast<CMovie*>(movie)->fn_71007197C0();
    return 0;
}

CMovie::~CMovie() {
    ml::WorkCpu::sync(m_jobGroup, static_cast<ml::WKCPU_SYNC>(0));
    ml::WorkCpu::releaseGroupHandle(m_jobGroup);
    if (m_player != nullptr) {
        delete m_player;
        m_player = nullptr;
    }
}

void CMovie::initialize(mm::mtl::IAllocator* allocator) {
    m_player->fn_710071BDA0(allocator);
}

void CMovie::finalize() {
    m_player->fn_710071BC00();
}

bool CMovie::update(unsigned char* buffer, int width, int height, int pixelSize, bool show) {
    bool ready = false;
    if (show) {
        ready = m_player->fn_710071F2A0();
        m_dst = buffer;
        m_src = ready ? m_player->fn_710071F280() : nullptr;
        m_pixelSize = pixelSize;
        m_srcWidth = m_player->m_width;
        m_srcHeight = m_player->m_height;
        m_dstWidth = width;
        m_dstHeight = height;
        if (m_player->fn_710071F2A0()) {
            m_player->fn_710071F2C0(true);
        }
        ml::WorkCpu::wakeup(m_jobGroup);
    }
    return ready;
}

void CMovie::fn_7100719C80() {
    ml::WorkCpu::sync(m_jobGroup, static_cast<ml::WKCPU_SYNC>(0));
}

int CMovie::set_file(char const* path) {
    ml::WorkCpu::sync(m_jobGroup, static_cast<ml::WKCPU_SYNC>(0));
    m_player->fn_710071C2C0(path);
    return 0;
}

int CMovie::fn_7100719CD0() {
    return m_player->m_width;
}

int CMovie::fn_7100719CE0() {
    return m_player->m_height;
}

int CMovie::fn_7100719CF0(char const* path) {
    mm::mtl::FixStr<256> realName;
    ml::DevFileTh::getRealName(path, realName);
    return 0;
}

void* CMovie::fn_7100719D30() {
    return nullptr;
}

bool CMovie::fn_7100719D40() {
    return fn_7100719D30() != nullptr;
}

void CMovie::fn_7100719D70(bool flag) {
    m_player->fn_710071F070(flag);
}

float CMovie::get_length() {
    return 0.0f;
}

// the player's position in microseconds, in seconds
float CMovie::pos() {
    long posUs;
    if (m_player->fn_710071F090(&posUs) != 0 || posUs < 0) {
        return -1e-6f;
    }
    return (double)(posUs / 1000) / 1000.0;
}

void CMovie::play() {
    MoviePlayer* player = m_player;
    if (player->m_started == true) {
        player->fn_710071F000();
    } else {
        player->fn_710071EDC0();
    }
}

void CMovie::pause() {
    m_player->fn_710071EF80();
}

void CMovie::stop() {
    m_player->fn_710071EF00();
    nn::os::SleepThread(nn::TimeSpan::FromMilliSeconds(2));
}

bool CMovie::isstandby() {
    return m_player->fn_710071F1E0();
}

bool CMovie::ispause() {
    return m_player->m_paused;
}

bool CMovie::isplaying() {
    return !m_player->m_finished;
}

void CMovie::doHomeMenu(bool homeMenu) {
    MoviePlayer* player = m_player;
    if (player == nullptr) {
        return;
    }
    if (homeMenu) {
        if (player->m_started == true) {
            player->fn_710071EF80();
        }
    } else if (player->m_paused == true && player->m_started == true) {
        player->fn_710071F000();
    }
}

}  // namespace CMovieNX
