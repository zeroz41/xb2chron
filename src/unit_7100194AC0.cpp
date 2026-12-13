#include "AK/SoundEngine/unit_7100194AC0.h"

#include <stdio.h>
#include <string.h>

#include "AK/SoundEngine/unit_71009CF7B0.h"
#include "AK/SoundEngine/unit_7100B60DF0.h"
#include "unit_710096A780.h"

void TUnk_E1FA08::fn_7100194AC0() {
    void* block = m_block;
    this->~TUnk_E1FA08();
    if (block != nullptr) {
        fn_710096C3B0(15, block);
    }
}


TUnk_E1FA30::TUnk_E1FA30()
    : m_curLanguage(0), m_languages(nullptr), m_banks(nullptr), m_streamed(nullptr), m_externals(nullptr) {}

TUnk_E1FA30::~TUnk_E1FA30() {}

AKRESULT TUnk_E1FA30::fn_7100194BD0(AkUInt8* data, AkUInt32 headerSize) {
    Header* header = reinterpret_cast<Header*>(data);

    AkUInt64 size = sizeof(Header) + (AkUInt64)header->m_languagesSize + header->m_banksSize +
                    header->m_streamedSize + header->m_externalsSize;
    if (size > headerSize) {
        return AK_Fail;
    }
    if (header->m_version < 1) {
        return AK_Fail;
    }

    data += sizeof(Header);
    m_languages = reinterpret_cast<const NameMap*>(data);
    data += header->m_languagesSize;
    m_banks = reinterpret_cast<const FileTable<AkUInt32>*>(data);
    data += header->m_banksSize;
    m_streamed = reinterpret_cast<const FileTable<AkUInt32>*>(data);
    data += header->m_streamedSize;
    m_externals = reinterpret_cast<const FileTable<AkUInt64>*>(data);
    return AK_Success;
}

const TUnk_FileEntry<AkUInt32>* TUnk_E1FA30::fn_7100194C40(AkUInt32 id, const TUnk_FileFlags* flags) {
    AkUInt32 codec = flags->m_codecId;
    if ((codec == 0 || codec == 30 || codec == 31) && m_banks != nullptr && m_banks->m_count != 0) {
        return lookup(id, m_banks, flags->m_languageSpecific);
    }
    if (m_streamed != nullptr && m_streamed->m_count != 0) {
        return lookup(id, m_streamed, flags->m_languageSpecific);
    }
    return nullptr;
}

const TUnk_FileEntry<AkUInt64>* TUnk_E1FA30::fn_7100194D80(AkUInt64 id, const TUnk_FileFlags* flags) {
    if (flags->m_companyId == 1 && m_externals != nullptr && m_externals->m_count != 0) {
        return lookup(id, m_externals, flags->m_languageSpecific);
    }
    return nullptr;
}

AKRESULT TUnk_E1FA30::fn_7100194E10(const char* language) {
    m_curLanguage = 0;
    if (m_languages != nullptr && language != nullptr) {
        AkUInt16 languageId = (AkUInt16)m_languages->fn_7100194E80(language);
        if (languageId == 0 && m_languages->m_count > 1) {
            return AK_InvalidLanguage;
        }
        m_curLanguage = languageId;
    }
    return AK_Success;
}

// Copies at most destSize - 1 characters and terminates the copy (inferred AKPLATFORM::SafeStrCpy; file-local here:
// the header's inline form is inlined early enough for its strlen to merge with the caller's, which the original's
// two strlen calls rule out).
static inline void copyString(char* dest, const char* src, size_t destSize) {
    size_t maxCopy = destSize - 1;
    size_t srcSize = strlen(src) + 1;
    size_t count = (maxCopy < srcSize) ? maxCopy : srcSize;
    strncpy(dest, src, count);
    dest[count] = '\0';
}

static inline void makeLower(char* str) {
    size_t length = strlen(str);
    for (size_t i = 0; i < length; i++) {
        if (str[i] >= 'A' && str[i] <= 'Z') {
            str[i] += 'a' - 'A';
        }
    }
}

AkUInt32 TUnk_E1FA30::NameMap::fn_7100194E80(const char* name) const {
    size_t size = strlen(name) + 1;
    char* lower = static_cast<char*>(__builtin_alloca(size));
    copyString(lower, name, size);
    makeLower(lower);

    const Entry* table = reinterpret_cast<const Entry*>(&m_count + 1);
    AkInt32 top = 0;
    AkInt32 bottom = (AkInt32)m_count - 1;
    do {
        AkInt32 mid = top + (bottom - top) / 2;
        int cmp = strcmp(reinterpret_cast<const char*>(this) + table[mid].m_offset, lower);
        if (cmp == 0) {
            return table[mid].m_id;
        } else if (cmp > 0) {
            bottom = mid - 1;
        } else {
            top = mid + 1;
        }
    } while (top <= bottom);
    return 0;
}

AkUInt32 TUnk_E1FA30::fn_7100195080(const char* bankName) {
    AkUInt32 size = strlen(bankName) + 1;
    char* name = static_cast<char*>(__builtin_alloca(size));
    copyString(name, bankName, size);
    for (AkInt32 i = (AkInt32)strlen(name) - 1; i >= 0; i--) {
        if (name[i] == '.') {
            name[i] = '\0';
            break;
        }
    }
    return fn_71009CFD80(name);
}

AkUInt64 TUnk_E1FA30::fn_7100195140(char* externalName) {
    size_t length = strlen(externalName);
    for (size_t i = 0; i < length; i++) {
        if (externalName[i] >= 'A' && externalName[i] <= 'Z') {
            externalName[i] += 'a' - 'A';
        }
    }
    AkUInt64 hash = 0xCBF29CE484222325;
    const unsigned char* data = reinterpret_cast<const unsigned char*>(externalName);
    const unsigned char* end = data + (AkUInt32)length;
    while (data < end) {
        hash *= 0x100000001B3;
        hash ^= *data++;
    }
    return hash;
}


int fn_71001952C0(char* out, AkUInt32 size, AkUInt32 codecId, AkUInt32 fileId) {
    if (codecId == 0 || codecId == 30 || codecId == 31) {
        return snprintf(out, size, "%u.bnk", fileId);
    }
    return snprintf(out, size, "%u.wem", fileId);
}


const char* TUnk_PathBuilder::s_kindFolders[] = {"", "Event", "Bus", "Media", ""};
