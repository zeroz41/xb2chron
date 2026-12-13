#ifndef AK_SOUNDENGINE_UNIT_7100194AC0_H
#define AK_SOUNDENGINE_UNIT_7100194AC0_H

#include <string.h>

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "AK/Tools/NX/AkPlatformFuncs.h"

// Wwise 2024.1 low-level IO sample code (split unit unit_7100194AC0), no symbols, no RTTI. The layouts and the bodies
// read like the SDK samples' file package classes named in each comment ("AKPK" headers, the FNV-1a 64-bit hash of
// external file names, "%u.bnk"/"%u.wem" file names): an inference from the code, not a name from a symbol.

// The flags the stream manager passes with a file to open (inferred AkFileSystemFlags; the names are not the
// original's).
struct TUnk_FileFlags {
    // no file kind, no id to cache by, no folder (inferred AkFileSystemFlags' default constructor)
    TUnk_FileFlags()
        : m_companyId(0), m_codecId(0), m_customParamSize(0), m_customParam(nullptr), m_languageSpecific(false),
          m_automaticStream(false), m_cacheId(0xFFFFFFFFu), m_prefetchSize(0), m_subfolderId(0xFFFFFFFFu) {}

    AkUInt32 m_companyId;  // 1 for the external-source entries (inferred AKCOMPANYID_AUDIOKINETIC_EXTERNAL)
    AkUInt32 m_codecId;    // 0, 30 and 31 name a bank (the "%u.bnk" codecs)
    AkUInt32 m_customParamSize;  // 0 from the package loader (TUnk_E4DC40::fn_7100731BD0; inferred uCustomParamSize)
    void* m_customParam;         // null from the package loader (inferred pCustomParam)
    bool m_languageSpecific;
    bool m_automaticStream;  // false from the package loader (inferred bIsAutomaticStream)
    AkUInt64 m_cacheId;  // +0x20: the automatic streams keep it (TUnk_E61558::fn_7100B66D00; inferred uCacheID)
    AkUInt32 m_prefetchSize;  // 0 from the package loader (inferred uNumBytesPrefetch)
    AkUInt32 m_subfolderId;  // its first two digits name the file's subfolder; the name is not the original's
};

// A path being built in a caller's buffer: the buffer, its capacity, the length so far (the names are not the
// original's). Each append fails, leaving the path as it was, when the result would not fit.
struct TUnk_PathBuilder {
    char* m_buffer;
    size_t m_capacity;
    size_t m_length;

    TUnk_PathBuilder(char* buffer, size_t capacity) : m_buffer(buffer), m_capacity(capacity), m_length(0) {
        m_buffer[0] = '\0';
    }

    bool append(const char* str, size_t length) {
        size_t end = m_length + length;
        if (end >= m_capacity) {
            return false;
        }
        AKPLATFORM::AkMemCpy(m_buffer + m_length, str, length);
        m_buffer[end] = '\0';
        m_length += strlen(m_buffer + m_length);
        return true;
    }

    bool append(const char* str) { return append(str, strlen(str)); }

    bool appendSeparator() {
        size_t end = m_length + 1;
        if (end >= m_capacity) {
            return false;
        }
        m_buffer[m_length] = '/';
        m_buffer[end] = '\0';
        m_length += strlen(m_buffer + m_length);
        return true;
    }

    // a folder name, then a separator (the separator is tried even when the name did not fit)
    bool appendFolder(const char* name, size_t length) {
        bool appended = append(name, length);
        bool separated = appendSeparator();
        return appended && separated;
    }

    // appends a file's subfolders, then its name: the folder of its kind ("Event", "Bus", "Media"; none for banks),
    // the current language's folder for a language-specific file, a folder named by the first two digits of its
    // subfolder id when useSubfolders is set; false when the path did not fit
    bool fn_7100195300(const char* fileName, const TUnk_FileFlags& flags, bool useSubfolders);

    // the subfolder of each kind of file, by fn_7100195300's kind (lbl_7100E1FA50; the name is not the original's)
    static const char* s_kindFolders[5];
};

// One file of a package's lookup table: its id, then 32-bit block size, size, start block and language (inferred
// CAkFilePackageLUT::AkFileEntry<T>; the names are not the original's). 0x14 bytes for 32-bit ids, 0x18 for 64-bit.
template <class T>
struct TUnk_FileEntry {
    T m_id;
    AkUInt32 m_blockSize;
    AkUInt32 m_fileSize;
    AkUInt32 m_startBlock;
    AkUInt32 m_languageId;
};

// The lookup table of a file package (vtable lbl_7100E1FA30; size 0x30, its D0 frees 0x30; inferred
// CAkFilePackageLUT).
class TUnk_E1FA30 {
public:
    // A count, then the entries sorted by id and language (inferred CAkFilePackageLUT::FileLUT<T>).
    template <class T>
    struct FileTable {
        AkUInt32 m_count;

        const TUnk_FileEntry<T>* entries() const {
            return reinterpret_cast<const TUnk_FileEntry<T>*>(&m_count + 1);
        }
    };

    // A count, then {offset of a lowercase name from the map's start, id} pairs sorted by name (inferred
    // CAkFilePackageLUT::StringMap).
    struct NameMap {
        struct Entry {
            AkUInt32 m_offset;
            AkUInt32 m_id;
        };

        AkUInt32 m_count;

        // the id of a name (lowercased first), 0 when it is not in the map (inferred StringMap::GetID)
        AkUInt32 fn_7100194E80(const char* name) const;
    };

    // "AKPK", the header size, the version, then the byte sizes of the language map and the three tables
    struct Header {
        char m_tag[8];
        AkUInt32 m_version;
        AkUInt32 m_languagesSize;
        AkUInt32 m_banksSize;
        AkUInt32 m_streamedSize;
        AkUInt32 m_externalsSize;
    };

    TUnk_E1FA30();
    virtual ~TUnk_E1FA30();

    // takes the tables from a package header (its size checked against headerSize): 1 (AK_Success), or 2 (AK_Fail)
    // for a short header or version 0 (inferred CAkFilePackageLUT::Setup)
    AKRESULT fn_7100194BD0(AkUInt8* data, AkUInt32 headerSize);
    // the entry of a bank or streamed file (inferred CAkFilePackageLUT::LookupFile<AkFileID>)
    const TUnk_FileEntry<AkUInt32>* fn_7100194C40(AkUInt32 id, const TUnk_FileFlags* flags);
    // the entry of an external source (inferred CAkFilePackageLUT::LookupFile<AkUInt64>)
    const TUnk_FileEntry<AkUInt64>* fn_7100194D80(AkUInt64 id, const TUnk_FileFlags* flags);
    // picks the language the lookups use; 22 (AK_InvalidLanguage) for a name the package lacks (inferred
    // CAkFilePackageLUT::SetCurLanguage)
    AKRESULT fn_7100194E10(const char* language);
    // a bank name's id: the name without its extension, hashed (inferred CAkFilePackageLUT::GetSoundBankID)
    AkUInt32 fn_7100195080(const char* bankName);
    // an external source's id: the FNV-1a 64-bit hash of the lowercased name (inferred
    // CAkFilePackageLUT::GetExternalID)
    AkUInt64 fn_7100195140(char* externalName);

private:
    // binary search of a table by id, then language (the current one for a language-specific file)
    template <class T>
    const TUnk_FileEntry<T>* lookup(T id, const FileTable<T>* table, bool languageSpecific) const {
        const TUnk_FileEntry<T>* entries = table->entries();
        AkUInt16 language = languageSpecific ? m_curLanguage : 0;
        AkInt32 top = 0;
        AkInt32 bottom = (AkInt32)table->m_count - 1;
        do {
            AkInt32 mid = top + (bottom - top) / 2;
            if (entries[mid].m_id > id) {
                bottom = mid - 1;
            } else if (entries[mid].m_id < id) {
                top = mid + 1;
            } else if (entries[mid].m_languageId > language) {
                bottom = mid - 1;
            } else if (entries[mid].m_languageId < language) {
                top = mid + 1;
            } else {
                return entries + mid;
            }
        } while (top <= bottom);
        return nullptr;
    }

    AkUInt16 m_curLanguage;
    const NameMap* m_languages;
    const FileTable<AkUInt32>* m_banks;
    const FileTable<AkUInt32>* m_streamed;
    const FileTable<AkUInt64>* m_externals;
};

// A file package (vtable lbl_7100E1FA08; size 0x58, its D0 frees 0x58; inferred CAkFilePackage). The fields the
// low-level IO's package list reads (TUnk_E4DC40, classes/fw/unit_7100728860.h) are named; the names are not the
// original's.
class TUnk_E1FA08 {
public:
    // the package's id, header size and the block it lives in; one reference (inferred CAkFilePackage's
    // constructor, inlined in TUnk_E4DC40::fn_7100733880)
    TUnk_E1FA08(AkUInt32 id, AkUInt32 headerSize, void* block)
        : m_next(nullptr), m_id(id), m_headerSize(headerSize), m_block(block), m_refCount(1) {}
    virtual ~TUnk_E1FA08() {}
    // destroys the package, then frees the block it lives in (inferred CAkFilePackage::Destroy)
    virtual void fn_7100194AC0();

    // drops a reference; the last one destroys the package (TUnk_E4DC40's unloads and closes; the name is not the
    // original's)
    void release() {
        if (--m_refCount == 0) {
            fn_7100194AC0();
        }
    }

    TUnk_E1FA08* m_next;  // the next package of the low-level IO's list (inferred pNextItem)
    TUnk_E1FA30 m_lut;
    AkUInt32 m_id;          // 0x40: the hash of the package's file name (fn_71009CFD80)
    AkUInt32 m_headerSize;  // 0x44: the size the "AKPK" header gives, plus its 8 bytes (role unproven)
    void* m_block;          // the block the package was made in
    AkUInt32 m_refCount;    // 0x50: 1 when loaded; each file open from it adds one
    AkUInt8 pad_54[4];
};

// writes a file's default name: "<id>.bnk" for a bank codec (0, 30, 31), "<id>.wem" otherwise
int fn_71001952C0(char* out, AkUInt32 size, AkUInt32 codecId, AkUInt32 fileId);

#endif
