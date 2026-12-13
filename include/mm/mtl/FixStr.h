#ifndef MM_MTL_FIXSTR_H
#define MM_MTL_FIXSTR_H

#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include "mm/MMStdBase.h"
#include "mm/mtl/Algorithm.h"

// mm_mtl/fixstr.h as its includer's project named it: mm_lib's own (MM_LIB_PROJECT), eflib's (MM_LIB_FROM_EFLIB:
// ptlib::HeapAllocator::create cites it so), a library under libs/ that
// reaches it from its own build folder (MM_LIB_FROM_LIBS), monolib_mm's own files from monolib_mm's build folder
// (MM_LIB_FROM_MONOLIB_MM: mtl::DlAllocator::create and NullAllocator::create cite it so), or the game's
#if defined(MM_LIB_PROJECT)
#define MM_MTL_FIXSTR_H_FILE "C:/MonolithSoft/BF2/prog/libs/mcl/mm_lib/project/win/../../source\\mm_mtl/fixstr.h"
#elif defined(MM_LIB_FROM_EFLIB)
#define MM_MTL_FIXSTR_H_FILE \
    "D:/Monolithsoft/BF2/prog/libs/eflib/proj/windows/../../../mcl/mm_lib/source\\mm_mtl/fixstr.h"
#elif defined(MM_LIB_FROM_MONOLIB_MM)
#define MM_MTL_FIXSTR_H_FILE \
    "D:/Monolithsoft/BF2/prog/libs/monolib_mm/proj/windows/../../../MCL/mm_lib/source\\mm_mtl/fixstr.h"
#elif defined(MM_LIB_FROM_LAYER)
// layer's (LayerStrInfo::setCol4 and setS32 cite it so)
#define MM_MTL_FIXSTR_H_FILE \
    "D:/Monolithsoft/BF2/prog/libs/layer/proj/windows/../../../mcl/mm_lib/source\\mm_mtl/fixstr.h"
#elif defined(MM_LIB_FROM_NAVI)
// navi's (NvmshResMan::setupResource cites it so)
#define MM_MTL_FIXSTR_H_FILE \
    "D:/Monolithsoft/BF2/prog/libs/navi/proj/windows/../../../mcl/mm_lib/source\\mm_mtl/fixstr.h"
#elif defined(MM_LIB_FROM_XBRD)
// xbrd's (DrIniSys's constructor cites it so)
#define MM_MTL_FIXSTR_H_FILE \
    "D:/Monolithsoft/BF2/prog/libs/xbrd/proj/windows/../../../mcl/mm_lib/source\\mm_mtl/fixstr.h"
#elif defined(MM_LIB_FROM_LIBS)
#define MM_MTL_FIXSTR_H_FILE "../../../mcl/mm_lib/source\\mm_mtl/fixstr.h"
#else
#define MM_MTL_FIXSTR_H_FILE "D:/Monolithsoft/BF2/prog/application/BF2//../../libs/mcl/mm_lib/source\\mm_mtl/fixstr.h"
#endif

namespace mm { namespace mtl {

// a string in a fixed buffer of LEN characters (the original's mm_mtl/fixstr.h)
template <int LEN>
class FixStr {
public:
    FixStr() {
        m_str[0] = '\0';
        m_nLen = 0;
    }
    explicit FixStr(const char* pszName) { *this = pszName; }
    // a copy copies the text and its length only (GfEvtBgm's EventBgmSetup copies run strlen and strcpy on the
    // name, then copy the fields after it)
    FixStr(const FixStr& s) { *this = s.m_str; }
    FixStr& operator=(const FixStr& s) { return *this = s.m_str; }
    FixStr& operator=(const char* pszName) {
#line 219 MM_MTL_FIXSTR_H_FILE
        MM_ASSERT(pszName != 0);
        m_nLen = strlen(pszName);
#line 221 MM_MTL_FIXSTR_H_FILE
        MM_ASSERT(m_nLen < LEN);
        strcpy(m_str, pszName);
        return *this;
    }
    // the first len characters of psz, terminated; the length is left as it was (event::Extend::dirname inlines
    // it; fixstr.h asserts `len<LEN` at line 227; the name is not the original's)
    void set(const char* psz, int len) {
#line 227 MM_MTL_FIXSTR_H_FILE
        MM_ASSERT(len<LEN);
        memcpy(m_str, psz, len);
        m_str[len] = '\0';
    }
    // ordered by strcmp (a Map keyed by it compares so: PadRelay's maps; the name is the operator's)
    bool operator<(const FixStr& s) const {
        return strcmp(m_str, s.m_str) < 0;
    }
    FixStr& format(const char* format, ...);
    // empties it: the text's end at the start, then the length (GfEvtSe::destroySe; the name is not the original's)
    void clear() {
        m_str[0] = '\0';
        m_nLen = 0;
    }
    // pszName appended (WaterInPlugin::onEvent inlines it; the name is not the original's)
    FixStr& operator+=(const char* pszBack) {
        // fixstr.h asserts `pszBack != 0` first (GfGameLoad::getGameFileNameBin appends a returned name)
#line 485 MM_MTL_FIXSTR_H_FILE
        MM_ASSERT(pszBack != 0);
        int nBackLen = strlen(pszBack);
#line 487 MM_MTL_FIXSTR_H_FILE
        MM_ASSERT(m_nLen + nBackLen < LEN);
        strcat(m_str, pszBack);
        m_nLen += nBackLen;
        return *this;
    }
    // a copy with pszBack appended (out of line: event::CaptureManager::start calls FixStr<128>'s copy)
    FixStr operator+(const char* pszBack) const {
        FixStr s(m_str);
        s += pszBack;
        return s;
    }
    // the index of the last `c`, -1 when there is none (inline: ml::PathUtil::getFsaPath inlines it; the name is
    // not the original's). The text's start minus one is formed as an integer: its users (ScriptManager::
    // makeFullPath, PathUtil::getNoExtName, LocalizeResource::makeLocalizeFilePath, getFsaPath) keep that address
    // in a register (a pointer form, m_str - 1, lets loop strength reduction fold the -1 into the load, ldurb
    // [x, #-1]); the scan steps a pointer down from top + count to top (an indexed count leaves SoundManager's bank
    // name helper fn_7100197380 and UIUtil's makeMenu*FileName with the loop registers in another order)
    int findLast(char c) const {
        long i = m_nLen;
        const char* top = reinterpret_cast<const char*>(reinterpret_cast<unsigned long>(m_str) - 1);
        if (i == 0) {
            return -1;
        }
        const char* p = top + i;
        do {
            if (*p == c) {
                return p - m_str;
            }
        } while (--p != top);
        return -1;
    }

    // the index of the last `s`, -1 when there is none (inline: gf::GfAssetFiles::AssetFile's constructor inlines
    // it for ".wimdo"; the name is not the original's)
    int findLast(const char* s) const {
        if (m_nLen == 0) {
            return -1;
        }
        int len = strlen(s);
        const char* top = reinterpret_cast<const char*>(reinterpret_cast<unsigned long>(m_str) - 1);
        long i = m_nLen;
        do {
            if (strncmp(&top[i], s, len) == 0) {
                return &top[i] - m_str;
            }
        } while (--i != 0);
        return -1;
    }

    // the len characters from s (all the rest for -1), none from an empty one (fw::LocalizeResource::
    // makeLocalizeFilePath; fixstr.h asserts `s < m_nLen && s+len <= m_nLen`; the name is not the original's)
    FixStr substr(int s, int len = -1) const {
        FixStr result;
        if (m_nLen != 0) {
            if (len == -1) {
                len = m_nLen - s;
            }
#line 462 MM_MTL_FIXSTR_H_FILE
            MM_ASSERT(s < m_nLen && s+len <= m_nLen);
            strncpy(result.m_str, m_str + s, len);
            result.m_str[len] = '\0';
            result.m_nLen = strlen(result.m_str);
        }
        return result;
    }
    // the last n characters dropped, at most all of them (fw::LocalizeResource::makeLocalizeFilePath; the name is
    // not the original's)
    void cutBack(int n) {
        if (m_nLen < n) {
            n = m_nLen;
        }
        if (n > 0) {
            m_nLen -= n;
            m_str[m_nLen] = '\0';
        }
    }

    // the most characters it holds (fixstr.h asserts `newSize < capacity()`; the name is the assertion's)
    int capacity() const { return LEN - 1; }
    // the text's length (the name is not the original's: SCOM_SCRIPT::exec reads it through the string, as a
    // 4-byte-aligned load the next field's load is not merged with)
    int length() const { return m_nLen; }
    // the character at nIdx (GfObjFactory::createGmkNpc inlines it; fixstr.h asserts `nIdx < m_nLen` at line 302)
    char& operator[](int nIdx) {
#line 302 MM_MTL_FIXSTR_H_FILE
        MM_ASSERT(nIdx < m_nLen);
        return m_str[nIdx];
    }
    // the index of the first `s`, -1 when there is none (gf::fn_71001B1C40 inlines it; the name is not the
    // original's; fw::ResourceManager::isDelayReleaseExtention keeps s's length as an int). The index is an int:
    // Switch 2 reads m_nLen as a word (`ldr w`, no sign extension) and folds the `!= -1` its callers test
    int find(const char* s) const {
        int len = strlen(s);
        for (int i = 0; i < m_nLen; ++i) {
            if (strncmp(m_str + i, s, len) == 0) {
                return i;
            }
        }
        return -1;
    }
    // the first n characters dropped, at most all of them (gf::fn_71001B1C40 inlines it; the name is not the
    // original's). n is unsigned: Switch 2 picks the smaller of n and m_nLen with an unsigned compare (`csel lo`)
    void cutFront(unsigned int n) {
        n = n < m_nLen ? n : m_nLen;
        strcpy(m_str, m_str + n);
        m_nLen = strlen(m_str);
    }
    // the index of the first c, -1 when there is none (anm::Util::computeBonePairFromName inlines it; the name is not
    // the original's)
    int find(char c) const {
        for (long i = 0; i < m_nLen; ++i) {
            if (m_str[i] == c) {
                return i;
            }
        }
        return -1;
    }
    // n characters from index removed, every one from index for -1 (inline: SoundManager's bank name helper
    // fn_7100197380 and fn_7100199120 inline it as replace's first half; the name is not the original's)
    void erase(int index, int n = -1) {
        if (n == -1) {
            if (index < m_nLen) {
                m_str[index] = '\0';
                m_nLen = index;
            }
        } else if (index < m_nLen) {
            int end = index + n < m_nLen ? index + n : m_nLen;
            strcpy(m_str + index, m_str + end);
            m_nLen = strlen(m_str);
        }
    }
    // the first `s` removed, the text after it moved up (inferred erase of a text: fw::fn_710072A530 removes "_Play";
    // out of line there, FixStr<256>'s at 0x710072A730; the name is a placeholder)
    FixStr& fn_710072A730(const char* s) {
        char* p = strstr(m_str, s);
        if (p != nullptr) {
            erase(static_cast<int>(p - m_str), strlen(s));
        }
        return *this;
    }
    // pszStr inserted at index, all of it (inferred insert of a whole text: fw::fn_710072A530 inserts "voice_"; out of
    // line there, FixStr<256>'s at 0x7100729930; the name is a placeholder)
    FixStr& fn_7100729930(int index, const char* pszStr) { return insert(index, pszStr, strlen(pszStr)); }
    // n characters from index replaced with strNew, every one from index for -1 (fixstr.h asserts `strNew`; the
    // name is the symbol's)
    FixStr& replace(int index, int n, const char* strNew);
    // n characters of pszStr inserted at index (fixstr.h asserts `pszStr`, `newSize < capacity()` and
    // `index <= nowSize`; the name is the symbol's)
    FixStr& insert(int index, const char* pszStr, int n);
    // n copies of c inserted at index (named by the symbol; out of line in the original, return type not known)
    FixStr& insert(int index, int n, char c);

    char m_str[LEN];  // the text: format() copies what it formats here
    int m_nLen;  // fixstr.h asserts `m_nLen < LEN` as it stores a new text's length
};

// the text vsnprintf makes in a 256-byte buffer on the stack whatever LEN is, then stored as a text (the
// assignment's length assertion, fixstr.h line 221: the FixStr<16>, <32>, <128> and <256> copies in 3.0.1 all
// format into 0x100 bytes)
template <int LEN>
FixStr<LEN>& FixStr<LEN>::format(const char* format, ...) {
    char buffer[256];
    va_list args;
    va_start(args, format);
    vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);
    *this = buffer;
    return *this;
}

template <int LEN>
FixStr<LEN>& FixStr<LEN>::insert(int index, const char* pszStr, int n) {
#line 715 MM_MTL_FIXSTR_H_FILE
    MM_ASSERT(pszStr);
    int nowSize = m_nLen;
    int newSize = nowSize + n;
#line 725 MM_MTL_FIXSTR_H_FILE
    MM_ASSERT(newSize < capacity());
#line 726 MM_MTL_FIXSTR_H_FILE
    MM_ASSERT(index <= nowSize);
    char* p = m_str + index;
    move_n(p, nowSize - index, p + n);
    copy_n(pszStr, n, p);
    m_nLen = newSize;
    m_str[newSize] = '\0';
    return *this;
}

// n copies of c inserted at index, an index before the start taken as the start (fixstr.h asserts `newSize <
// capacity()` at line 686 and `index <= nowSize` at 687; the body's form is inferred from the code)
template <int LEN>
FixStr<LEN>& FixStr<LEN>::insert(int index, int n, char c) {
    int nowSize = m_nLen;
    if (index < 0) {
        index = 0;
    }
    int newSize = nowSize + n;
#line 686 MM_MTL_FIXSTR_H_FILE
    MM_ASSERT(newSize < capacity());
#line 687 MM_MTL_FIXSTR_H_FILE
    MM_ASSERT(index <= nowSize);
    char* p = m_str + index;
    move_n(p, m_nLen - index, p + n);
    fill_n(p, n, c);
    m_nLen = newSize;
    m_str[newSize] = '\0';
    return *this;
}

template <int LEN>
FixStr<LEN>& FixStr<LEN>::replace(int index, int n, const char* strNew) {
#line 761 MM_MTL_FIXSTR_H_FILE
    MM_ASSERT(strNew);
    int newLen = strlen(strNew);
    if (n == -1) {
        if (index < m_nLen) {
            m_str[index] = '\0';
            m_nLen = index;
        }
    } else if (index < m_nLen) {
        int end = index + n < m_nLen ? index + n : m_nLen;
        strcpy(m_str + index, m_str + end);
        m_nLen = strlen(m_str);
    }
    insert(index, strNew, newLen);
    return *this;
}

}}  // namespace mm::mtl

#endif
