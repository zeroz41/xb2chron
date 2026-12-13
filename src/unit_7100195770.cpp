#include "AK/SoundEngine/unit_7100195770.h"

#include <string.h>

#include "AK/SoundEngine/unit_7100B60DF0.h"
#include "nn/fs.h"
#include "unit_710096A780.h"

// Copies at most destSize - 1 characters and terminates the copy (inferred AKPLATFORM::SafeStrCpy; file-local as in
// unit_7100194AC0.cpp: the original keeps its own strlen call).
static inline void copyString(char* dest, const char* src, size_t destSize) {
    size_t maxCopy = destSize - 1;
    size_t srcSize = strlen(src) + 1;
    size_t count = (maxCopy < srcSize) ? maxCopy : srcSize;
    strncpy(dest, src, count);
    dest[count] = '\0';
}

// Appends what fits of src, the terminator kept (inferred AKPLATFORM::SafeStrCat: the room and the source length
// are ints, compared unsigned).
static inline void appendString(char* dest, const char* src, size_t destSize) {
    // the room is an int widened at once: the original sign-extends it before the source's strlen
    size_t available = (int)(destSize - strlen(dest) - 1);
    size_t srcLength = (int)strlen(src);
    strncat(dest, src, AkMin(available, srcLength));
}

TUnk_E1FA78::TUnk_E1FA78() : m_paths(nullptr), m_useSubfolders(false) {}

void TUnk_E1FA78::fn_71001957A0() {
    FilePath* path = m_paths;
    while (path != nullptr) {
        FilePath* next = path->m_next;
        fn_710096C3B0(7, path);
        path = next;
    }
    m_paths = nullptr;
}

AKRESULT TUnk_E1FA78::fn_7100195800(const TUnk_FileOpenData& openData, bool overlapped, TUnk_FileDesc& fileDesc) {
    if (!openData.isValid()) {
        return AK_InvalidParameter;
    }
    char fullPath[AK_MAX_PATH];
    if (m_paths == nullptr) {
        if (fn_7100195930(openData, fullPath, nullptr) != AK_Success) {
            return AK_Fail;
        }
        return (AKRESULT)fn_7100195E40(fullPath, openData.m_openMode, overlapped, fileDesc);
    }
    AKRESULT result = AK_Fail;
    for (FilePath* path = m_paths; path != nullptr; path = path->m_next) {
        if (fn_7100195930(openData, fullPath, path->m_path) == AK_Success) {
            AKRESULT openResult = (AKRESULT)fn_7100195E40(fullPath, openData.m_openMode, overlapped, fileDesc);
            result = AkMax(result, openResult);
            if (openResult == AK_Success) {
                return AK_Success;
            }
        }
    }
    return result;
}

AKRESULT TUnk_E1FA78::fn_7100195930(const TUnk_FileOpenData& openData, char* fullPath, const char* basePath) {
    if (!openData.isValid()) {
        return AK_InvalidParameter;
    }
    size_t baseLength = 0;
    if (basePath != nullptr) {
        baseLength = strlen(basePath);
        if (baseLength != 0 && basePath[baseLength - 1] != '/') {
            return AK_InvalidParameter;
        }
    }

    const char* fileName = openData.m_fileName;
    char idName[16];
    if (fileName == nullptr) {
        const TUnk_FileFlags* flags = openData.m_flags;
        if (flags != nullptr && flags->m_companyId <= 1) {
            fn_71001952C0(idName, 15, flags->m_codecId, openData.m_fileId);
            fileName = idName;
        } else {
            return AK_InvalidParameter;
        }
    }
    size_t nameLength = strlen(fileName);

    if (openData.m_fileName != nullptr && strstr(fileName, ":/") != nullptr) {
        // an absolute path: the name as it is
        copyString(fullPath, fileName, AK_MAX_PATH);
        fn_7100195FA0(fullPath);
        return AK_Success;
    }

    TUnk_PathBuilder builder(fullPath, AK_MAX_PATH);
    bool ok = true;
    if (basePath != nullptr) {
        ok = builder.append(basePath, baseLength);
    } else if (m_paths != nullptr) {
        ok = builder.append(m_paths->m_path);
    }
    if (openData.m_flags != nullptr && openData.m_openMode == 0) {
        ok = builder.fn_7100195300(fileName, *openData.m_flags, m_useSubfolders) & ok;
    } else {
        ok = builder.append(fileName, nameLength) & ok;
    }
    if (ok) {
        fn_7100195FA0(fullPath);
        return AK_Success;
    }
    return AK_FilePathTooLong;
}

AKRESULT TUnk_E1FA78::fn_7100195B80(const TUnk_FileOpenData& openData, char* searchedPaths, AkInt32 size) {
    if (searchedPaths == nullptr) {
        return AK_Fail;
    }
    memset(searchedPaths, 0, size);
    char fullPath[AK_MAX_PATH];
    if (m_paths == nullptr) {
        if (fn_7100195930(openData, fullPath, nullptr) == AK_Success) {
            appendString(searchedPaths, fullPath, size);
        }
    } else {
        for (FilePath* path = m_paths; path != nullptr; path = path->m_next) {
            if (fn_7100195930(openData, fullPath, path->m_path) == AK_Success) {
                if (searchedPaths[0] != '\0') {
                    appendString(searchedPaths, "; ", size);
                }
                appendString(searchedPaths, fullPath, size);
            }
        }
    }
    return searchedPaths[0] != '\0' ? AK_Success : AK_Fail;
}

AKRESULT TUnk_E1FA78::fn_7100195D00(const char* basePath) {
    AkUInt32 baseLength = strlen(basePath);
    AkUInt32 newByteSize = baseLength + 1;
    if (baseLength != 0 && basePath[baseLength - 1] != '/') {
        newByteSize++;
    }
    // room for a language folder after the base path (the language name's first character is not counted)
    if (baseLength + 1 + strlen(fn_7100B614B0() + 1) >= AK_MAX_PATH) {
        return AK_InvalidParameter;
    }

    FilePath* path = static_cast<FilePath*>(fn_710096C370(7, sizeof(FilePath) + sizeof(char) * (newByteSize - 1)));
    if (path == nullptr) {
        return AK_InsufficientMemory;
    }
    copyString(path->m_path, basePath, baseLength + 1);
    if (baseLength != 0 && basePath[baseLength - 1] != '/') {
        path->m_path[baseLength] = '/';
        path->m_path[baseLength + 1] = '\0';
    }
    path->m_next = nullptr;
    if (m_paths == nullptr) {
        m_paths = path;
        path->m_next = nullptr;
    } else {
        path->m_next = m_paths;
        m_paths = path;
    }

    AKRESULT result = fn_7100195FD0(basePath);
    if (result == AK_NotImplemented || result == AK_Success) {
        return AK_Success;
    }
    return result;
}

int TUnk_E1FA78::fn_7100195E40(const char* path, AkUInt32 openMode, bool overlapped, TUnk_FileDesc& fileDesc) {
    return fn_7100195E60(path, openMode, overlapped, fileDesc);
}

void TUnk_E1FA78::fn_7100195FA0(char* path) {
    for (; *path != '\0'; path++) {
        if (*path == '\\') {
            *path = '/';
        }
    }
}

AKRESULT TUnk_E1FA78::fn_7100195FD0(const char* path) {
    nn::fs::DirectoryEntryType type;
    nn::Result result = nn::fs::GetEntryType(&type, path);
    return (result.IsSuccess() && type == nn::fs::DirectoryEntryType_Directory) ? AK_Success : AK_Fail;
}
