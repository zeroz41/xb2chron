#include "unit_7100A02D00.h"

#include <string.h>

#include "AK/Tools/NX/AkPlatformFuncs.h"
#include "unit_710096A780.h"
#include "unit_71009CF7B0.h"
#include "unit_7100A987D0.h"
#include "unit_7100A17480.h"
#include "unit_7100A54B80.h"

AKRESULT TUnk_A1EDB0::fn_7100A1EE40(TUnk_A54640* in_pPath, TUnk_A54FE0State* io_pState) {
    return g_pTickedArray->fn_7100A56170(in_pPath, m_pLists, m_uNumLists, m_uCount, m_bListsFlag, io_pState);
}

void TUnk_E5AB90::fn_7100A083E0() {
    AkDelete(2, this);
}

TUnk_A1F480 g_engineLock;

void fn_7100A1F4B0() {
    g_engineLock.m_ownerLock.Lock();
    ++g_engineLock.m_cOwnerLocks;
    g_engineLock.m_pOwner = nn::os::GetCurrentThread();
}

void fn_7100A1F4F0() {
    if (--g_engineLock.m_cOwnerLocks == 0) {
        g_engineLock.m_pOwner = 0;
    }
    g_engineLock.m_ownerLock.Unlock();
}

void fn_7100A1F520() {
    g_engineLock.m_lock.Lock();
}

void fn_7100A1F530() {
    g_engineLock.m_lock.Unlock();
}

TUnk_A1EFB0::~TUnk_A1EFB0() {
    if (m_pItems) {
        fn_710096C3B0(2, m_pItems);
        m_pItems = NULL;
    }
    if (m_pLists) {
        fn_710096C3B0(2, m_pLists);
        m_pLists = NULL;
    }
    m_uNumItems = 0;
    m_uNumLists = 0;
    fn_7100A1F070();
}

void TUnk_A1EFB0::fn_7100A1F070() {
    if (m_ref.m_pShared) {
        m_ref.m_pShared->Release();
    }
    m_ref.m_pShared = NULL;
}

TUnk_A1F540::TUnk_A1F540() {
    if (g_engineLock.m_pOwner != nn::os::GetCurrentThread()) {
        g_engineLock.m_lock.Lock();
    }
}

TUnk_A1F540::~TUnk_A1F540() {
    if (g_engineLock.m_pOwner != nn::os::GetCurrentThread()) {
        g_engineLock.m_lock.Unlock();
    }
}

bool fn_7100A1F5E0() {
    return g_engineLock.m_pOwner == nn::os::GetCurrentThread();
}
