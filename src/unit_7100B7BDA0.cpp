#include "unit_7100B7BDA0.h"

unsigned long g_mallocProbedBytes;
unsigned long g_mallocBackableBytes;

// FreeMemoryPages' result for a range that is not backed (nn::os, module 3 description 4; role unproven)
static bool isNotBacked(nn::Result in_result) {
    return (in_result.m_value & 0x3FFFFF) == 0x803;
}

// Backs 1 MB pages from in_address until one fails or in_limit bytes are backed; when one failed, keeps the size
// reached and returns the pages
static void probePages(unsigned long in_address, unsigned long in_limit) {
    unsigned long address = in_address;
    for (unsigned long size = 0; size < in_limit; size += 0x100000, address += 0x100000) {
        if (nn::os::AllocateMemoryPages(address, 0x100000).IsFailure()) {
            g_mallocProbedBytes = size;
            for (unsigned long page = address; page != address - size;) {
                page -= 0x100000;
                nn::os::FreeMemoryPages(page, 0x100000);
            }
            break;
        }
    }
    if (g_mallocProbedBytes != 0) {
        g_mallocBackableBytes = g_mallocProbedBytes;
    }
}

bool fn_7100B7BDA0(unsigned long* out_pAddress, unsigned long in_size) {
    nn::Result result = nn::os::AllocateAddressRegion(out_pAddress, in_size);
    if (result.IsSuccess()) {
        if (in_size != 0 && g_mallocProbedBytes == 0) {
            probePages(*out_pAddress, in_size);
        }
    }
    return result.IsSuccess();
}

void fn_7100B7BE80(unsigned long in_base) {
    nn::os::FreeAddressRegion(in_base);
}

unsigned long fn_7100B7BE90() {
    return g_mallocBackableBytes;
}

void fn_7100B7BEA0(unsigned long in_a, bool in_b) {}

unsigned long g_mallocCommittedBytes;
nn::os::Mutex g_mallocReserveMutex{true};
unsigned long g_mallocReserveBase;
void (*g_pMallocReserveCallback)();
unsigned long g_mallocReserveCommitted = ~0UL;

void fn_7100B7C620(void (*in_pCallback)()) {
    g_mallocReserveMutex.Lock();
    g_pMallocReserveCallback = in_pCallback;
    if (in_pCallback != nullptr && g_mallocReserveBase == 0 &&
        nn::os::AllocateAddressRegion(&g_mallocReserveBase, 0x4000000).IsSuccess()) {
        if (g_mallocProbedBytes == 0) {
            probePages(g_mallocReserveBase, 0x4000000);
        }
        unsigned long committed = 0;
        if (nn::os::AllocateMemoryPages(g_mallocReserveBase, 0x4000000).IsSuccess()) {
            __atomic_fetch_add(&g_mallocCommittedBytes, 0x4000000, __ATOMIC_RELEASE);
            committed = 0x4000000;
        }
        __atomic_store_n(&g_mallocReserveCommitted, committed, __ATOMIC_RELEASE);
    }
    g_mallocReserveMutex.Unlock();
}

void fn_7100B7C760() {
    g_mallocReserveMutex.Lock();
    g_pMallocReserveCallback = nullptr;
    if (g_mallocReserveBase != 0) {
        unsigned long committed = __atomic_load_n(&g_mallocReserveCommitted, __ATOMIC_SEQ_CST);
        __atomic_store_n(&g_mallocReserveCommitted, ~0UL, __ATOMIC_RELEASE);
        if (committed != 0 && !isNotBacked(nn::os::FreeMemoryPages(g_mallocReserveBase, committed))) {
            __atomic_fetch_sub(&g_mallocCommittedBytes, committed, __ATOMIC_RELEASE);
        }
        nn::os::FreeAddressRegion(g_mallocReserveBase);
        g_mallocReserveBase = 0;
    }
    g_pMallocReserveCallback = nullptr;
    g_mallocReserveMutex.Unlock();
}
