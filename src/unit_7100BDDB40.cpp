// Switch 2: the system allocator's hooks and MemManager's kind 3 allocator (0x7100BDDB40..0x7100BDE228, .data
// 0x7100E654B8..0x7100E65588, .bss 0x71018DD960..0x71018DD978). Not yet a unit: the split gives this range to yvm2
// (whose vmInit starts at 0x7100BDE230). Its own file: the kind 3 deleting destructor calls operator delete
// (mtl_mem_manager inlines its own operator delete into every deleting destructor), and the complete destructor
// does not call ~IMemAllocator (inline here, as in the 2.0.0 header). The file name is not known.
#include "mtl/MemManagerRegion.h"
#include "mtl/MemoryInfo.h"
#include "mtl/MemImageHead.h"
#include "unit_7100B6F0E0.h"

// sets the system allocator up over a 0xF00000000-byte range, its blocks tagged (fn_7100BD7BF0's tail call)
void fn_7100BDDB40() {
    fn_7100B78ED0(0xF00000000, true, false);
}

// terminate's first step: the system allocator's figures (nothing reads them in this build), then its end
void fn_7100BDDB80() {
    TUnk_MallocStats stats;
    fn_7100B79700(&stats);
    fn_7100B79180();
}

// the system allocator's figures (allocate_section, when a region is out of memory; nothing reads them in this build)
void fn_7100BDDBC0() {
    TUnk_MallocStats stats;
    fn_7100B79700(&stats);
}

// fn_7100BDAAE0's tail call
float fn_7100BDDC00() {
    return fn_7100B79900();
}

// lbl_71018DD960 (name proposed, role unproven): no code in the binary writes it, yet fn_7100BDDCC0 loads it, so the
// file had a store the linker dropped with its function (nothing called it); the setter stands for it
static bool s_systemAllocatorFlag;

void setSystemAllocatorFlag(bool flag) {
    s_systemAllocatorFlag = flag;
}

// fn_7100BDAAD0's tail call: nothing in this build sets the flag
bool fn_7100BDDCC0() {
    return s_systemAllocatorFlag;
}

namespace mtl {

Kind3Allocator::Kind3Allocator() : m_region(nullptr) {}

Kind3Allocator::~Kind3Allocator() {
    destroy();
}

void Kind3Allocator::create(void* p, unsigned long size, const char* pszName) {
    m_name = pszName;
    m_totalSize = size;
    __atomic_store_n(&m_limit, size, __ATOMIC_RELEASE);
    __atomic_store_n(&m_count, 0, __ATOMIC_RELEASE);
    __atomic_store_n(&m_usedSize, 0, __ATOMIC_RELEASE);
    m_anySwitchOff = false;
    m_flag = false;
    m_region = nullptr;
}

void Kind3Allocator::destroy() {
    __atomic_store_n(&m_count, 0, __ATOMIC_RELEASE);
    __atomic_store_n(&m_usedSize, 0, __ATOMIC_RELEASE);
    m_anySwitchOff = false;
    m_flag = false;
}

void* Kind3Allocator::allocate(unsigned long size, unsigned long alignment) {
    return allocate(size, alignment, nullptr, 0);
}

void* Kind3Allocator::allocate(unsigned long size, unsigned long alignment, const char* file, int line) {
    if (m_anySwitchOff && m_totalSize != 0 &&
        __atomic_load_n(&m_usedSize, __ATOMIC_ACQUIRE) + size > __atomic_load_n(&m_limit, __ATOMIC_RELAXED) &&
        m_anySwitchOff) {
        return nullptr;
    }
    TUnk_MallocBlockInfo info = {};
    if (!fn_7100B792A0(size, alignment, 0, 0, this, &info)) {
        return nullptr;
    }
    __atomic_fetch_add(&m_count, 1, __ATOMIC_RELEASE);
    __atomic_fetch_add(&m_usedSize, info.m_slotSize, __ATOMIC_RELEASE);
    if (m_region != nullptr) {
        m_region->fn_7100BDAAF0(this, info.m_address, info.m_slotSize, 0);
    }
    return info.m_address;
}

void Kind3Allocator::deallocate(void* p, unsigned long size) {
    TUnk_MallocBlockInfo info = {};
    fn_7100B79430(p, &info);
    Kind3Allocator* owner = static_cast<Kind3Allocator*>(info.m_tag);
    if (owner == nullptr) {
        return;
    }
    __atomic_fetch_sub(&owner->m_count, 1, __ATOMIC_RELEASE);
    __atomic_fetch_sub(&owner->m_usedSize, info.m_slotSize, __ATOMIC_RELEASE);
    if (owner->m_region != nullptr) {
        owner->m_region->fn_7100BDAB00(owner, info.m_address, info.m_slotSize, 0);
    }
}

void Kind3Allocator::log(MemoryInfo* info, bool flag) const {}

void Kind3Allocator::log_callSTack(void* p) const {}

void Kind3Allocator::checkLeakMemory() {}

void Kind3Allocator::memoryInfo(MemoryInfo* info) const {
    unsigned long used = __atomic_load_n(&m_usedSize, __ATOMIC_ACQUIRE);
    unsigned long total = m_totalSize;
    info->m_totalSize = total;
    info->m_freeSize = total < used ? 0 : total - used;
    info->m_usedSize = used;
    info->m_maxFreeSize = 0;
    info->m_usedRate = total != 0 ? used * 100.0f / total : 0.0f;
    info->m_chunkUsedRate = 0.0f;
    info->m_footerCount = __atomic_load_n(&m_count, __ATOMIC_RELAXED);
    info->m_type = static_cast<AllocatorType>(3);
    info->m_top = nullptr;
    info->m_name = m_name.m_str;
}

void Kind3Allocator::getMemImage(MEMIMAGE_HEAD* head) const {
    head->m_num = 0;
}

int Kind3Allocator::getMemInfo1(MemoryInfo1* info, unsigned int flags) const {
    return 0;
}

}  // namespace mtl
