#include "unit_7100A02D00.h"

#include <string.h>

#include "AK/Tools/NX/AkPlatformFuncs.h"
#include "unit_710096A780.h"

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
