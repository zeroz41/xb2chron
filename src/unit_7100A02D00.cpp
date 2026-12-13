#include "unit_7100A02D00.h"

#include <string.h>

#include "AK/Tools/NX/AkPlatformFuncs.h"
#include "unit_710096A780.h"
#include "unit_71009CF7B0.h"
#include "unit_7100A987D0.h"

TUnk_E5A180::TUnk_E5A180(AkUInt16 in_uArg) : TUnk_E58508(in_uArg) {}

TUnk_E5A180::~TUnk_E5A180() {}

TUnk_E5A1F0::TUnk_E5A1F0(const void* in_pBytes, AkInt32 in_cBytes)
    : m_cBytes(in_cBytes), m_pBytes(static_cast<const AkUInt8*>(in_pBytes)), m_cPos(0) {}

TUnk_E5A1F0::~TUnk_E5A1F0() {}

bool TUnk_E5A1F0::ReadBytes(void* in_pData, AkInt32 in_cBytes, AkInt32& out_cRead) {
    if (!m_pBytes) {
        return false;
    }
    AkInt32 cRemaining = m_cBytes - m_cPos;
    AkInt32 cToRead = in_cBytes < cRemaining ? in_cBytes : cRemaining;
    m_cPos += in_cBytes;
    out_cRead = cToRead;
    return in_cBytes <= cRemaining;
}

AkInt32 TUnk_E5A1F0::fn_7100A03230() const {
    return m_cPos;
}

TUnk_E5A218::TUnk_E5A218() : m_cBytes(0) {}

TUnk_E5A218::~TUnk_E5A218() {}

bool TUnk_E5A218::WriteBytes(const void* in_pData, AkInt32 in_cBytes, AkInt32& out_cWritten) {
    m_cBytes += in_cBytes;
    return true;
}

bool TUnk_E5A218::Reserve(AkInt32 in_cBytes) {
    return false;
}

AkInt32 TUnk_E5A218::Count() const {
    return m_cBytes;
}

AkUInt8* TUnk_E5A218::Bytes() const {
    return 0;
}

void TUnk_E5A218::SetCount(AkInt32 in_cBytes) {
    m_cBytes = in_cBytes;
}

AkUInt8* TUnk_E5A218::Detach() {
    return 0;
}

void TUnk_E5A218::Clear() {
    m_cBytes = 0;
}

TUnk_E5A270::TUnk_E5A270(const void* in_pBytes, AkInt32 in_cBytes)
    : m_cBytes(in_cBytes), m_pBytes(static_cast<const AkUInt8*>(in_pBytes)), m_cPos(0) {}

TUnk_E5A270::~TUnk_E5A270() {}

bool TUnk_E5A270::ReadBytes(void* in_pData, AkInt32 in_cBytes, AkInt32& out_cRead) {
    if (!m_pBytes) {
        return false;
    }
    AkInt32 cRemaining = m_cBytes - m_cPos;
    AkInt32 cToRead = in_cBytes < cRemaining ? in_cBytes : cRemaining;
    memcpy(in_pData, m_pBytes + m_cPos, cToRead);
    m_cPos += in_cBytes;
    out_cRead = cToRead;
    return in_cBytes <= cRemaining;
}

TUnk_E5A298::TUnk_E5A298() : m_cBytes(0), m_pBytes(0), m_cPos(0), m_pool(-1) {}

TUnk_E5A298::~TUnk_E5A298() {
    if (m_pBytes) {
        fn_710096C3B0(m_pool, m_pBytes);
    }
}

bool TUnk_E5A298::WriteBytes(const void* in_pData, AkInt32 in_cBytes, AkInt32& out_cWritten) {
    AkInt32 cPos = m_cPos;
    AkInt32 cNewPos = cPos + in_cBytes;
    AkInt32 cBytesOld = m_cBytes;
    if (cBytesOld < cNewPos) {
        m_cBytes = (cNewPos + 0x3FF) / 0x400 * 0x400;
        AkUInt8* pNew = static_cast<AkUInt8*>(fn_710096C390(m_pool, m_pBytes, m_cBytes));
        if (!pNew) {
            m_cBytes = cBytesOld;
            return false;
        }
        m_pBytes = pNew;
    }
    AKPLATFORM::AkMemCpy(m_pBytes + cPos, in_pData, in_cBytes);
    m_cPos = cNewPos;
    out_cWritten = in_cBytes;
    return true;
}

bool TUnk_E5A298::Reserve(AkInt32 in_cBytes) {
    if (in_cBytes > m_cBytes) {
        AkInt32 cBytesOld = m_cBytes;
        m_cBytes = (in_cBytes + 0x3FF) / 0x400 * 0x400;
        AkUInt8* pNew = static_cast<AkUInt8*>(fn_710096C390(m_pool, m_pBytes, m_cBytes));
        if (!pNew) {
            m_cBytes = cBytesOld;
            return false;
        }
        m_pBytes = pNew;
    }
    return true;
}

AkInt32 TUnk_E5A298::Count() const {
    return m_cPos;
}

void TUnk_E5A298::SetCount(AkInt32 in_cBytes) {
    m_cPos = in_cBytes;
}

AkUInt8* TUnk_E5A298::Bytes() const {
    return m_pBytes;
}

AkUInt8* TUnk_E5A298::Detach() {
    AkUInt8* pBytes = m_pBytes;
    m_pBytes = 0;
    m_cBytes = 0;
    m_cPos = 0;
    return pBytes;
}

void TUnk_E5A298::Clear() {
    m_cPos = 0;
}

TUnk_E5A2F0* TUnk_E5A2F0::fn_7100A03660() {
    static TUnk_E5A2F0 s_instance;
    return &s_instance;
}

TUnk_E5A2F0::TUnk_E5A2F0() : m_pFileLocation(0) {}

TUnk_E5A2F0::~TUnk_E5A2F0() {}

TUnk_E5A308* TUnk_E5A308::fn_7100A080F0() {
    return AkNew(1, TUnk_E5A308());
}

TUnk_E5A308::TUnk_E5A308() : m_pBlock30(0), m_pBlock38(0) {}

AkUInt32 TUnk_E5A308::fn_7100A083C0() {
    return 0;
}

AkUInt32 TUnk_E5A308::fn_7100A083D0() {
    return 14;
}

void TUnk_E5A308::fn_7100A083E0() {
    AkDelete(1, this);
}

void TUnk_E5A308::fn_7100A08420() {
    fn_7100A1F340(this, 8);
}

void* TUnk_E5A5D8::Malloc(size_t in_uSize, const char* in_pszFile, AkUInt32 in_uLine) {
    return fn_710096C380(m_poolId, in_uSize, 16);
}

void* TUnk_E5A5D8::Malign(size_t in_uSize, size_t in_uAlignment, const char* in_pszFile, AkUInt32 in_uLine) {
    return fn_710096C380(m_poolId, in_uSize, in_uAlignment);
}

void* TUnk_E5A5D8::Realloc(void* in_pMemAddress, size_t in_uSize, const char* in_pszFile, AkUInt32 in_uLine) {
    return fn_710096C3A0(m_poolId, in_pMemAddress, in_uSize, 16);
}

void* TUnk_E5A5D8::ReallocAligned(void* in_pMemAddress, size_t in_uSize, size_t in_uAlignment, const char* in_pszFile,
                                  AkUInt32 in_uLine) {
    return fn_710096C3A0(m_poolId, in_pMemAddress, in_uSize, in_uAlignment);
}

void TUnk_E5A5D8::Free(void* in_pMemAddress) {
    fn_710096C3B0(m_poolId, in_pMemAddress);
}

TUnk_E5A620::~TUnk_E5A620() {
    m_list50.fn_7100A6ABC0();
    m_entries.term();
    m_mediaIDs.term();
    if (m_pParam) {
        m_pParam->Term(&g_pool2PluginAlloc);
    }
}

TUnk_E5A728::TUnk_E5A728() {}

TUnk_E5A980::TUnk_E5A980() {}

TUnk_A0B2C0::~TUnk_A0B2C0() {
    if (m_pBlock) {
        AkDelete(2, m_pBlock);
        m_pBlock = 0;
    }
}

// The original calls this getter from TUnk_E5A830::fn_7100A103C0 (another SDK source file there): kept out of line.
__attribute__((noinline)) TUnk_A0B8D0Entry* TUnk_A0B8D0::fn_7100A0B8D0(AkUInt32 in_uIndex) {
    return in_uIndex < m_entries.m_length ? m_entries.m_items + in_uIndex : 0;
}

TUnk_E5A728* TUnk_E5A728::fn_7100A10090() {
    return AkNew(2, TUnk_E5A728());
}

TUnk_E5A830::TUnk_E5A830() : m_entryLists(this), m_targets(&m_entryLists) {}

TUnk_E5A830::~TUnk_E5A830() {}

TUnk_E5A830* TUnk_E5A830::fn_7100A102D0() {
    return AkNew(2, TUnk_E5A830());
}

AKRESULT TUnk_E5A830::fn_7100A0ECC0(AkUInt8*& io_pData, AkUInt32& io_ulDataSize) {
    AKRESULT eResult = TUnk_E5A620::fn_7100A0ECC0(io_pData, io_ulDataSize);
    if (eResult == AK_Success) {
        eResult = m_entryLists.fn_7100A0B320(io_pData, io_ulDataSize);
    }
    fn_7100A103C0();
    return eResult;
}

void TUnk_E5A830::fn_7100A10380(AkUInt8 in_index, const void* in_pUnused) {
    fn_7100A9A720(m_paramPluginID, m_key, in_index);
}

TUnk_A0B8D0* TUnk_E5A830::fn_7100A10460() {
    return currentList();
}

AkUInt32 TUnk_E5A830::fn_7100A104E0(AkUInt8 in_index) {
    TUnk_A0B8D0Entry* pEntry = m_targets.fn_7100A6D080(in_index, 0);
    return pEntry ? pEntry->m_id : 0;
}

void TUnk_E5A830::fn_7100A10510(AkUInt8 in_index) {
    if (!m_targets.m_pTarget) {
        return;
    }
    TUnk_A0B8D0Entry* pEntry = m_entryLists.m_pBlock ? m_entryLists.m_pBlock->m_list.fn_7100A0B760(in_index) : 0;
    AkUInt32 id = pEntry ? pEntry->m_id : 0;
    bool bFlag = pEntry ? pEntry->m_bFlag : false;
    fn_7100A10620(in_index, id, bFlag);
}

void TUnk_E5A830::fn_7100A10620(AkUInt8 in_index, AkUInt32 in_id, bool in_bFlag) {
    TUnk_A6C680* pTarget = m_targets.fn_7100A6C680(0, 0, true);
    if (!pTarget) {
        return;
    }
    bool bAdded;
    TUnk_A0B8D0Entry* pEntry = pTarget->m_list.fn_7100A0C600(in_index, &bAdded);
    if (!pEntry || (pEntry->m_id == in_id && pEntry->m_bFlag == in_bFlag)) {
        return;
    }
    if (m_targets.fn_7100A6D120(in_index, in_id, in_bFlag)) {
        fn_7100A12F10();
        fn_7100A10380(in_index, 0);
    }
}

TUnk_E5A980* TUnk_E5A980::fn_7100A106F0() {
    return AkNew(2, TUnk_E5A980());
}

AkUInt32 TUnk_E5A830::fn_7100A083C0() {
    return 5;
}

AkUInt32 TUnk_E5A830::fn_7100A083D0() {
    return 19;
}

void TUnk_E5A830::fn_7100A08420() {
    fn_7100A1F340(this, 11);
}

AkUInt32 TUnk_E5A830::fn_7100A12EC0() {
    return 1;
}

void TUnk_E5AB90::fn_7100A08420() {
    fn_7100A1F340(this, 10);
}

bool TUnk_E5ABD0::fn_7100A12E00() {
    return true;
}

void TUnk_E5ABD0::fn_7100A12E10() {}

AkNodeArray<TUnk_A13410Entry>* TUnk_E5ABD0::fn_7100A12E20() {
    return m_pBlock ? &m_pBlock->m_entries : 0;
}

AkNodeArray<TUnk_A13410Entry>* TUnk_E5ABD0::fn_7100A12E40() {
    return m_pBlock ? &m_pBlock->m_entries : 0;
}

bool TUnk_E5ABD0::fn_7100A12E60() {
    return m_pBlock != 0;
}

TUnk_A13410* TUnk_E5ABD0::fn_7100A12E70() {
    return m_pBlock;
}

TUnk_A13410* TUnk_E5ABD0::fn_7100A12E80() {
    return m_pBlock;
}

AkUInt32 TUnk_E5A728::fn_7100A083C0() {
    return 5;
}

AkUInt32 TUnk_E5A728::fn_7100A083D0() {
    return 18;
}

void TUnk_E5A728::fn_7100A08420() {
    fn_7100A1F340(this, 10);
}

AkUInt32 TUnk_E5A728::fn_7100A12EC0() {
    return 1;
}

AkUInt32 TUnk_E5A980::fn_7100A083C0() {
    return 5;
}

AkUInt32 TUnk_E5A980::fn_7100A083D0() {
    return 17;
}

void TUnk_E5A980::fn_7100A08420() {
    fn_7100A1F340(this, 9);
}

AkUInt32 TUnk_E5A980::fn_7100A12EC0() {
    return 0;
}

// The original calls this constructor and destructor from TUnk_E5A620's (another SDK source file there): kept out of
// line here, where one translation unit holds both.
__attribute__((noinline)) TUnk_E5ABD0::TUnk_E5ABD0() : m_pBlock(0) {}

__attribute__((noinline)) TUnk_E5ABD0::~TUnk_E5ABD0() {
    if (m_pBlock) {
        fn_7100A86F80();
        TUnk_A13410* pBlock = m_pBlock;
        if (pBlock) {
            pBlock->m_pTarget = 0;
            pBlock->m_entries.term();
            fn_710096C3B0(2, pBlock);
        }
        m_pBlock = 0;
    }
}

bool TUnk_E5ABD0::fn_7100A13410() {
    if (m_pBlock) {
        return true;
    }
    m_pBlock = AkNew(2, TUnk_A13410());
    return m_pBlock != 0;
}

void TUnk_E5ABD0::fn_7100A13480() {
    AkNodeArray<TUnk_A13410Entry>* pEntries = fn_7100A12E40();
    TUnk_A13410* pBlock = fn_7100A12E80();
    if (pEntries && pEntries->m_length != 0 && pBlock && pBlock->m_pTarget) {
        for (TUnk_A13410Entry* it = pEntries->m_items; it != pEntries->m_items + pEntries->m_length; ++it) {
            static_cast<TUnk_E5A620*>(this)->fn_7100A0FA00(it->m_id, it->m_bOn);
        }
    }
}

void TUnk_E5ABD0::fn_7100A135A0() {
    fn_7100A13480();
    static_cast<TUnk_E5A620*>(this)->fn_7100A0FB40();
}

void TUnk_E5ABD0::fn_7100A135E0() {
    fn_7100A13480();
    static_cast<TUnk_E5A620*>(this)->fn_7100A0FB40();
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

TUnk_E5A598::TUnk_E5A598() : m_pFirstItem(0) {}

TUnk_E5A598* TUnk_E5A598::fn_7100A0DEE0() {
    return AkNew(1, TUnk_E5A598());
}

AkUInt32 TUnk_E5A598::fn_7100A083C0() {
    return 0;
}

AkUInt32 TUnk_E5A598::fn_7100A083D0() {
    return 15;
}

void TUnk_E5A598::fn_7100A083E0() {
    AkDelete(1, this);
}

void TUnk_E5A598::fn_7100A08420() {
    fn_7100A1F340(this, 2);
}
