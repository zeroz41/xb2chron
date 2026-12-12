#include "AK/SoundEngine/unit_7100195770.h"

#include "nn/fs.h"
#include "unit_710096A780.h"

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

int TUnk_E1FA78::fn_7100195E40(const char* path, int openMode, bool overlapped, TUnk_FileDesc& fileDesc) {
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
