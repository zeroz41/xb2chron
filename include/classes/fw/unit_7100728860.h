#ifndef CLASSES_FW_UNIT_7100728860_H
#define CLASSES_FW_UNIT_7100728860_H

#include <unordered_map>
#include "ml/StlCustomAllocator.h"
#include "mm/threading/SpinLock.h"

namespace fw { class UpdateInfo; }
#include "mtl/AllocHandle.h"
#include "ml/CriticalSection.h"
namespace mm { class Mat44; class Vec3; }
namespace csvb { class CCsvbData; }
#include "mm/mtl/FixStr.h"
#include "mm/mtl/FixedVector.h"
#include "AK/SoundEngine/unit_7100195770.h"
#include "AK/Tools/Common/AkLock.h"
#include "AK/SoundEngine/Common/IAkStreamMgr.h"
#include "AK/SoundEngine/unit_7100B66060.h"
#include "unit_7100A54B80.h"

class TUnk_E614D0;

// A file package the low-level IO loaded (vtable lbl_7100E4DD60; 0x68 bytes, its D0 frees 0x68; made by
// TUnk_E4DC40::fn_7100733880): the package keeps the stream it was read from open, and its file handle (inferred
// the SDK's CAkDiskPackage; the names are not the original's).
class TUnk_E4DD60 : public TUnk_E1FA08 {
public:
    TUnk_E4DD60(AkUInt32 id, AkUInt32 headerSize, void* block)
        : TUnk_E1FA08(id, headerSize, block), m_stream(nullptr) {}

    // closes the stream, then destroys the package (fn_7100733DA0; inferred Destroy)
    void fn_7100194AC0() override;

    TUnk_E614D0* m_stream;           // 0x58: the package's stream (inferred AK::IAkStdStream)
    nn::fs::FileHandle m_fileHandle;  // 0x60: the stream's file handle (its descriptor's, at load)
};

// The stream a package file is read through while it loads (8 bytes on TUnk_E4DC40::fn_7100731BD0's stack;
// inferred the SDK's AkFilePackageReader). No destructor: the package keeps the stream once it is made.
struct TUnk_PackageReader {
    TUnk_PackageReader() : m_stream(nullptr) {}

    // opens the file through the stream manager, waiting for it (inferred Open; the package loader passes true:
    // not language-specific)
    AKRESULT open(const char* name, bool soundFolderOnly) {
        TUnk_FileFlags flags;
        flags.m_companyId = AKCOMPANYID_AUDIOKINETIC;
        flags.m_codecId = 11;  // a file package (inferred AKCODECID_FILE_PACKAGE)
        flags.m_customParamSize = 0;
        flags.m_customParam = nullptr;
        flags.m_languageSpecific = !soundFolderOnly;
        return g_pStreamMgr->fn_7100B61A40(TUnk_FileOpenData(name, &flags), m_stream, true);
    }
    AkUInt32 blockSize() { return m_stream->fn_7100B66A80(); }
    // a blocking read (inferred Read)
    AKRESULT read(void* buffer, AkUInt32 size, AkUInt32& sizeRead, AkInt8 priority) {
        return m_stream->fn_7100B66EA0(buffer, size, true, priority, 0.0f, sizeRead);
    }
    void close() {
        if (m_stream != nullptr) {
            m_stream->fn_7100B63610();
        }
        m_stream = nullptr;
    }
    nn::fs::FileHandle handle() { return m_stream->fn_7100B649F0()->m_handle; }

    TUnk_E614D0* m_stream;
};

// A file of a package, open (0x30 bytes, TUnk_E4DC40::fn_7100196110 makes it): the package and the block size of
// its reads after the descriptor of the package's own file (inferred the SDK's file package descriptor; the names
// are not the original's).
struct TUnk_PackageFileDesc : TUnk_FileDesc {
    TUnk_PackageFileDesc() = default;
    // member by member: the base's 0x20 bytes, then the package's fields (no tail padding copied)
    TUnk_PackageFileDesc(const TUnk_PackageFileDesc& copy)
        : TUnk_FileDesc(copy), m_package(copy.m_package), m_blockSize(copy.m_blockSize) {}

    // a descriptor the low-level IO made (TUnk_E4DC40::fn_7100196110 makes them all this size)
    static TUnk_PackageFileDesc& from(TUnk_FileDesc& fileDesc) { return static_cast<TUnk_PackageFileDesc&>(fileDesc); }
    static const TUnk_PackageFileDesc& from(const TUnk_FileDesc& fileDesc) {
        return static_cast<const TUnk_PackageFileDesc&>(fileDesc);
    }

    TUnk_E1FA08* m_package = nullptr;  // null for a file outside the packages
    AkUInt32 m_blockSize = 1;
};

// The sound library's low-level IO (vtable lbl_7100E4DC40, SoundLibrary +0x13968; 0x68 bytes, its D0 frees 0x68):
// TUnk_E1FAA0 opening the files of its loaded packages first (inferred the SDK's
// CAkFilePackageLowLevelIO<CAkDefaultIOHookDeferred, CAkDiskPackage>). The names are not the original's.
class TUnk_E4DC40 : public TUnk_E1FAA0 {
public:
    TUnk_E4DC40()
        : m_packageCount(0), m_lastPackage(nullptr), m_firstPackage(nullptr), m_languageObserved(false),
          m_searchBasePaths(true) {}
    ~TUnk_E4DC40() override {}

    // a new descriptor with a package's fields: a copy of `copy` or a closed one outside the packages (inferred
    // CreateDescriptor)
    TUnk_FileDesc* fn_7100196110(const TUnk_FileDesc* copy) override;
    // "Package #<id>; " for each package, then the base paths when files are looked for outside them (inferred
    // OutputSearchedPaths)
    AKRESULT fn_71001967F0(AKRESULT result, const TUnk_FileOpenData& openData, char* searchedPaths,
                           AkInt32 size) override;
    // opens each file in the packages first; the ones not found go to TUnk_E1FAA0's batch (inferred BatchOpen)
    void fn_7100196420(int count, TUnk_AsyncFileOpenData** items) override;
    // closes a file: one of a package drops its reference to it (inferred Close)
    AKRESULT fn_7100196320(TUnk_FileDesc* fileDesc) override;
    // the block size of a package's file, else TUnk_E1FAA0's (inferred GetBlockSize)
    AkUInt32 fn_71001963C0(TUnk_FileDesc& fileDesc) override;
    // opens a file in the packages first (inferred Open)
    AKRESULT fn_7100196230(const TUnk_FileOpenData& openData, TUnk_FileDesc*& fileDesc) override;
    // loads a package file, its id in id (inferred LoadFilePackage)
    virtual AKRESULT fn_7100731BD0(const char* name, AkUInt32& id);
    // unloads the package of that id; 15 (AK_IDNotFound) without one (inferred UnloadFilePackage)
    virtual AKRESULT fn_710072DCE0(AkUInt32 id);
    // unloads every package (inferred UnloadAllFilePackages)
    virtual AKRESULT fn_710072FEC0();
    // a read open of a file in the first package that has it: 1 (AK_Success), 52 (AK_InsufficientMemory) or 66
    // (AK_FileNotFound) (inferred FindPackagedFile)
    virtual AKRESULT fn_71007324C0(const TUnk_FileOpenData& openData, TUnk_FileDesc*& fileDesc);

    // reads a package's "AKPK" header through reader and makes the package (inferred _LoadFilePackage with
    // CAkDiskPackage::Create inlined): 1 (AK_Success), 22 (AK_InvalidLanguage) when it lacks the current language,
    // else 2 (AK_Fail) or the lookup table's error. Registers fn_7100733CE0 for language changes once.
    AKRESULT fn_7100733880(const char* name, TUnk_PackageReader& reader, AkInt8 priority, TUnk_E4DD60*& package);
    // the language observer: every package's lookups follow the new language (inferred LanguageChangeHandler)
    static void fn_7100733CE0(const char* language, TUnk_E4DC40* io);

private:
    // the "AKPK" tag and the size of the header after these 8 bytes, at the start of a package file
    struct HeaderChunk {
        AkUInt32 m_tag;
        AkUInt32 m_headerSize;
    };

    // puts a package first in the list (inferred AkListBare::AddFirst)
    void addPackage(TUnk_E1FA08* package) {
        if (m_firstPackage == nullptr) {
            m_firstPackage = m_lastPackage = package;
            package->m_next = nullptr;
        } else {
            package->m_next = m_firstPackage;
            m_firstPackage = package;
        }
        ++m_packageCount;
    }
    // drops a package from the list, the one before it given (inferred AkListBare::RemoveItem)
    void removePackage(TUnk_E1FA08* package, TUnk_E1FA08* previous) {
        if (package == m_firstPackage) {
            m_firstPackage = package->m_next;
        } else {
            previous->m_next = package->m_next;
        }
        if (package == m_lastPackage) {
            m_lastPackage = previous;
        }
        --m_packageCount;
    }
    // a package's entry of a 32-bit or 64-bit id (inferred CAkFilePackageLUT::LookupFile<T>)
    static const TUnk_FileEntry<AkUInt32>* lookupFile(TUnk_E1FA30& lut, AkUInt32 id, const TUnk_FileFlags* flags) {
        return lut.fn_7100194C40(id, flags);
    }
    static const TUnk_FileEntry<AkUInt64>* lookupFile(TUnk_E1FA30& lut, AkUInt64 id, const TUnk_FileFlags* flags) {
        return lut.fn_7100194D80(id, flags);
    }
    // a file of one package by its id: a 32-bit one (banks, streamed files) or a 64-bit one (external sources)
    template <class T>
    AKRESULT findInPackage(TUnk_E4DD60* package, T id, const TUnk_FileFlags* flags, TUnk_FileDesc*& fileDesc);

    // the loaded packages (inferred AkListBare with count and last: the count, the last, the first)
    AkUInt32 m_packageCount;
    TUnk_E1FA08* m_lastPackage;
    TUnk_E1FA08* m_firstPackage;
    CAkLock m_lock;  // 0x40: taken around the package list and its lookups
    // 0x60: set once fn_7100733CE0 observes language changes (fn_7100733880; inferred m_bRegisteredToLangChg)
    bool m_languageObserved;
    // 0x61: set by the constructor: a read open the packages miss goes on to the base paths (write opens always
    // do; role unproven)
    bool m_searchBasePaths;
};

// Switch 2's sound system, part 1 (split unit ui/UICtrlRoll at 0x7100728860, which holds no UI code): free functions
// fw::SoundManager calls where Switch 1 called its ISoundDriver. Unnamed: the names are placeholders.
namespace fw {
enum SoundCategory : int;
// what fn_71007295D0 and fn_710072A530 play a sound with: 0x110 bytes that only Switch 2's SoundManager::playBgm,
// playVoice and playSe build, on the stack. The library (fn_71007299E0) reads 0x90, 0xC0, 0xE0 and 0xF0..0x108;
// the constructor leaves 0xC8 and 0xE8 unset. The type's and fields' names are not the original's.
struct SoundPlayParam {
    SoundPlayParam()
        : m_reserved0(), m_reservedC0(0), m_reservedD0(0), m_reservedD8(0), m_reservedE0(0), m_kind(0), m_volume(0.0f),
          m_reservedF8(0), m_reservedFC(0), m_reserved100(0), m_reserved104(0), m_category(), m_param(-1) {}
    unsigned long m_reserved0[0x18];
    unsigned long m_reservedC0;
    unsigned long pad_c8;
    unsigned long m_reservedD0;
    unsigned long m_reservedD8;
    unsigned long m_reservedE0;
    unsigned long pad_e8;
    int m_kind;  // 0xF0: 1 playBgm, 2 playVoice, 3 playSe
    float m_volume;  // 0xF4
    unsigned int m_reservedF8;
    unsigned int m_reservedFC;
    unsigned int m_reserved100;
    unsigned int m_reserved104;
    SoundCategory m_category;  // 0x108
    int m_param;  // 0x10C: playBgm's int parameter, -1 otherwise
};
// a position a sound plays at (0x20 bytes; fn_71007299E0 fills SoundInstance::m_positions with them, the listener
// update fn_7100728B80 reads them). The names are not the original's
struct SoundPosition {
    float m_x;
    float m_y;
    float m_z;
    unsigned char pad_c[0x14];
};
// a sound the library plays, by its handle (the value of SoundLibrary::m_instances: 0x1B0 bytes, 16-byte aligned;
// the emplace copies it whole). Only the fields the handle queries read are named; the type's and fields' names are
// not the original's
struct alignas(16) SoundInstance {
    // nonzero while the sound exists (fn_710072AC40, SoundManager::isValid's); the engine's id of the playing sound
    // the pause and resume actions (fn_71009D3ED0) and the seek (fn_71009D3180) name
    unsigned int m_state;
    // 0x4: what plays it (SoundPlayParam::m_kind: 1 a BGM, 2 a voice, 3 a sound effect); a voice language change
    // stops the kind 2 ones (fn_7100728A80)
    int m_kind;
    // 0x8: the event's name, which the seek (fn_710072CA40) hands the engine
    char m_eventName[0x44];
    float m_baseVolume;  // 0x4C: multiplies the volume the engine gets (fn_710072B7C0)
    float m_fadeStartVolume;  // 0x50: the volume a fade starts from (fn_710072B640)
    float m_fadeTargetVolume;  // 0x54: the volume it ends at: 0 for a pause, 1 for a resume (fn_7100731A40)
    float m_volume;  // 0x58: fn_710072BA40 (SoundManager::getVolume's), 0 without the sound
    float m_pitch;  // 0x5C: 0..2; 0 pauses the sound (fn_710072BBA0)
    float m_playTime;  // 0x60: fn_710072B380 (getPlayTime's), 0 without the sound
    int m_fadeMs;  // 0x64: the length of the volume fade in milliseconds (fn_710072B640, pause and resume)
    int m_fadeTime;  // 0x68: the time of the fade so far (zeroed when one starts)
    SoundCategory m_category;  // 0x6C: fn_710072C500 (SoundManager::setCategory's) stores it
    unsigned char pad_70[0x4];
    // 0x74: the pauses without a fade not yet resumed (fn_7100731A40 counts up, fn_710072AE60 down)
    int m_pauseCount;
    // 0x78: set with a new category (fn_710072C500), a volume fade (fn_710072B640) or a category volume
    // (fn_710072C3C0)
    bool m_paramChanged;
    unsigned char pad_79;
    // 0x7A: set when the engine's duration callback gave m_totalTime (fn_71007309A0; role unproven)
    bool m_totalTimeKnown;
    unsigned char pad_7b;
    // 0x7C: fn_710072B4C0 (getTotalTime's), -1 without the sound; the engine's duration callback sets it
    // (fn_71007309A0)
    float m_totalTime;
    unsigned char pad_80[0x10];
    // 0x90: the positions it plays at (its size at 0x190: the destructor's clear zeroes it when SoundLibrary drops the
    // sound, fn_7100730B60)
    mm::mtl::FixedVector<SoundPosition, 8> m_positions;
    unsigned char pad_198[0x8];
    // 0x1A0: state bits. 0x2: the sound loops (fn_710072C660); 0x10: a pause fades the sound out (fn_7100731A40);
    // 0x20 and 0x40 are pause states: fn_710072B100 (isPause) is true when either is set, 0x20 a pause
    // (fn_7100731A40 sets it, fn_710072AE60 clears it when it resumes), 0x40 a pitch of 0 (fn_710072BBA0)
    unsigned int m_flags;
    unsigned char pad_1a4[0xC];
};
// the volume of a sound category in SoundLibrary::m_categoryVolumes (fn_710072C3C0 sets it; the names are not the
// original's)
struct SoundCategoryVolume {
    unsigned int pad_0;
    float m_current;  // the volume the category plays at
    float m_target;  // the volume it fades to, clamped to 0..1
    int m_fadeFrames;  // the frames of the fade: 1 sets the volume at the next update
};
// a bank of SoundLibrary::m_banks (0x38 bytes; fn_710072CC40 fills it). The names are not the original's
struct SoundBank {
    int m_param;  // what fn_710072CC40's caller passes with the name
    unsigned int m_bankId;  // the engine's id for the loaded bank
    // bit 0: loaded (fn_710072E080 sets it; fn_710072CC40 sets it at once for its flag); bit 1 without bit 0: the
    // load failed and fn_7100730EA0 retries it
    unsigned int m_flags;
    int m_requests;  // the loads asked of this name; fn_710072D040 unloads the bank at 0
    mm::mtl::FixStr<32> m_name;  // the bank's file name
    // 0x34: seconds since a failed load (fn_710072CC40 starts it at 0; fn_7100730EA0 retries the load each 0.5 s
    // and keeps counting)
    float m_retryTime;
};
// a sound package of SoundLibrary::m_packs (0x30 bytes; fn_710072DDE0 adds one per package file it loads). The names
// are not the original's
struct SoundPackEntry {
    int m_param;  // what fn_710072DDE0's caller passes with the name
    unsigned int m_packageId;  // the low-level IO's id of the loaded package (TUnk_E4DC40::fn_7100731BD0)
    unsigned int m_state;  // 0 when added (role unproven)
    mm::mtl::FixStr<32> m_name;  // the package's file name
};
// a category of SoundLibrary::m_pausedCategories (8 bytes; fn_710072AE60 compares the category). The names are not
// the original's
struct SoundPausedCategory {
    SoundCategory m_category;
    unsigned int pad_4;
};
// a resume of SoundLibrary::m_pendingResumes: the sound's handle and its category (the names are not the original's)
struct SoundPendingResume {
    SoundPendingResume(unsigned long handle, SoundCategory category) : m_handle(handle), m_category(category) {}
    // the search by handle (fn_710072AE60's std::find)
    bool operator==(unsigned long handle) const { return m_handle == handle; }
    unsigned long m_handle;
    SoundCategory m_category;
};
// a category of SoundLibrary::m_categories: the volume and name SoundManager::initialize gives it ("<NAME>(<id>)",
// fn_710072C140). The names are not the original's
struct SoundCategoryInfo {
    // a new entry's volume is 1 (m_categories' emplace)
    SoundCategoryInfo() : m_volume(1.0f) {}
    float m_volume;
    mm::mtl::FixStr<128> m_name;
};
// a finished bank load SoundLibrary::fn_710072E100 queues: the engine's bank id and result (the names are not the
// original's)
struct SoundBankResult {
    SoundBankResult(unsigned int bankId, int result) : m_bankId(bankId), m_result(result) {}
    unsigned int m_bankId;
    int m_result;
};
// the sound system's object (0x139D0 bytes; fn_7100728870 makes it, its constructor is fn_710072E4F0). Only the
// sound table is named; the type's and fields' names are not the original's
class SoundLibrary {
public:
    // fn_710072E4F0 (fn_7100728870 calls it on the new object) and fn_710072F380 (fn_71007288F0 calls it before
    // the sized operator delete of 0x139D0 bytes)
    SoundLibrary();
    ~SoundLibrary();
    typedef std::unordered_map<unsigned long, SoundInstance, std::hash<unsigned long>, std::equal_to<unsigned long>,
                               ml::StlCustomAllocator<std::pair<const unsigned long, SoundInstance>>>
        InstanceMap;
    typedef std::unordered_map<unsigned int, SoundBank, std::hash<unsigned int>, std::equal_to<unsigned int>,
                               ml::StlCustomAllocator<std::pair<const unsigned int, SoundBank>>>
        BankMap;
    typedef std::unordered_map<int, SoundCategoryInfo, std::hash<int>, std::equal_to<int>,
                               ml::StlCustomAllocator<std::pair<const int, SoundCategoryInfo>>>
        CategoryMap;
    typedef std::unordered_map<unsigned int, SoundPackEntry, std::hash<unsigned int>, std::equal_to<unsigned int>,
                               ml::StlCustomAllocator<std::pair<const unsigned int, SoundPackEntry>>>
        PackMap;
    // 0x0: whether the sound device runs (fn_7100728980, Switch 1's ISoundDriver::isDeviceEnable; fn_7100728950
    // updates the library only then; the name is not the original's)
    bool m_deviceEnabled;
    unsigned char pad_1;
    // 0x2: SoundManager::setupGameType's flag (fn_710072E1C0 stores it): the Ira voices ("/78/", "/301/") play their
    // "_ira_Play" events (fn_710072A530; the name is not the original's)
    bool m_iraGame;
    unsigned char pad_3[0xCD];
    // 0xD0: the voice language the engine uses (1 Japanese "jp", 2 the others "en"); 0xD4: the one asked for while
    // the voices stop (fn_7100728A80; the names are not the original's)
    int m_voiceLanguage;
    int m_nextVoiceLanguage;
    unsigned char pad_d8[0x1C];
    // 0xF4: a time in seconds SoundManager::fn_710019A6A0 sets by its kind (0, 8/60 or 16/60) through
    // fn_710072E4D0; the constructor zeroes it (the name is not the original's)
    float m_kindTime;
    // 0xF8: the playing sounds by handle (the constructor gives its allocators the library's memory handle,
    // lbl_71011BEFC4, and a load factor of 1)
    InstanceMap m_instances;
    unsigned char pad_130[0x9010];
    // 0x9140: the categories paused as a whole: a sound of one is not resumed alone, its resume waits in
    // m_pendingResumes (fn_710072AE60)
    mm::mtl::FixedVector<SoundPausedCategory, 256> m_pausedCategories;
    // 0x9948: the sounds a resume reached while their category was paused (fn_710072AE60 adds each once)
    mm::mtl::FixedVector<SoundPendingResume, 64> m_pendingResumes;
    unsigned char pad_9d50[0x4E8];
    // 0xA238: the BGM volume table (Switch 1's SoundSsdDriver::m_bgmVolumes; fn_710072E450 reloads it)
    csvb::CCsvbData* m_bgmVolumes;
    // 0xA240: the volume of each sound category (0..17; the constructor sets them all to 1)
    SoundCategoryVolume m_categoryVolumes[18];
    // 0xA360: a second volume per category; a sound's volume is the product of both (fn_710072B7C0)
    SoundCategoryVolume m_categoryMixVolumes[18];
    // 0xA480: taken around the sound table's queries and changes (fn_710072B100, fn_710072AE60)
    mm::threading::SpinLock m_instanceLock;
    // 0xA484: taken around the bank table's changes (fn_710072CC40)
    mm::threading::SpinLock m_bankLock;
    unsigned char pad_a488[0x8];
    // 0xA490: the sound packages loaded, by their file name's id (fn_710072DDE0)
    PackMap m_packs;
    // 0xA4C8: the banks by their name's id (fn_710072CC40 adds one per new name and counts the requests)
    BankMap m_banks;
    // 0xA500: the sound categories SoundManager::initialize sets up, by id (fn_710072C140)
    CategoryMap m_categories;
    // 0xA538: the engine's duration callbacks not handled yet: fn_71007309A0 gives each sound its total time
    mm::mtl::FixedVector<TUnk_A56450::DurationInfo, 512> m_durationInfos;
    mm::threading::SpinLock m_durationLock;  // 0x10540: taken around m_durationInfos
    // 0x10548: the engine's end-of-event callbacks not handled yet: fn_7100730B60 drops each sound's game object and
    // its entry of m_instances
    mm::mtl::FixedVector<TUnk_A56450::EventInfo, 512> m_endedEvents;
    mm::threading::SpinLock m_endedEventLock;  // 0x13550: taken around m_endedEvents
    // 0x13558: the bank loads the engine finished, by its callback fn_710072E100 (bank id and result)
    mm::mtl::FixedVector<SoundBankResult, 128> m_bankResults;
    // 0x13960: taken around m_bankResults and the bank callbacks' changes (fn_710072E100, fn_710072E080)
    mm::threading::SpinLock m_bankResultLock;
    unsigned char pad_13964[0x4];
    // 0x13968: the low-level IO the stream manager opens the sound files with (the constructor builds it)
    TUnk_E4DC40 m_ioHook;

    // the engine's bank callbacks (bank id, the bank's memory, the result, the library as the cookie): fn_710072E080
    // marks the bank of that id loaded (fn_710072D640's loads), fn_710072E100 queues the result in m_bankResults
    // (fn_710072CC40's loads), fn_710072E180 does nothing (fn_710072D040's unloads)
    // (the cookie is typed as the library each passes; fn_710072E180 reads none)
    static void fn_710072E080(unsigned int bankId, const void* memory, int result, SoundLibrary* library);
    static void fn_710072E100(unsigned int bankId, const void* memory, int result, SoundLibrary* library);
    static void fn_710072E180(unsigned int bankId, const void* memory, int result, void* cookie);
    // whether the sound of that handle exists, under m_instanceLock (fn_710072C660 asks first; the name is not the
    // original's)
    bool hasInstance(unsigned long handle) {
        m_instanceLock.lock(0.0f);
        bool found = m_instances.find(handle) != m_instances.end();
        m_instanceLock.unlock();
        return found;
    }
    // whether the sound of that handle is paused (fn_710072B0E0's, SoundManager::isPause)
    bool fn_710072B100(unsigned long handle);
    // resumes the paused sound of that handle over fadeMs milliseconds (fn_710072AD90 and fn_710072B280 with
    // pause false; it takes m_instanceLock itself)
    void fn_710072AE60(unsigned long handle, int fadeMs);
    // pauses the sound of that handle over fadeMs milliseconds (fn_710072AD90 and fn_710072B280 with pause true,
    // m_instanceLock held around it)
    void fn_7100731A40(unsigned long handle, int fadeMs);
    // sets the volume of the sound of that handle (0..1) over fadeMs milliseconds (fn_710072B5F0, fade >= 1 ms)
    void fn_710072B640(unsigned long handle, float volume, int fadeMs);
    // sets the volume of the sound of that handle at once (fn_710072B5F0 without a fade)
    void fn_710072B7C0(unsigned long handle, float volume);
    // sets the pitch of the sound of that handle (fn_710072BB70, SoundManager::setPitch's; fn_710072C480 per sound
    // of a category)
    void fn_710072BBA0(unsigned long handle, float pitch);
    // sets the position of the sound of that handle (fn_710072BDC0, SoundManager::setPos's)
    void fn_710072BDE0(unsigned long handle, const mm::Vec3& pos);
    // sets up a sound category: its name and volume (fn_710072C120, SoundManager::initialize's)
    void fn_710072C140(int category, float volume, const char* name);
    // whether the sound of that handle loops (fn_710072C630, SoundManager::isLoop's)
    bool fn_710072C660(unsigned long handle);
    // moves the sound of that handle to time seconds; false without the sound or under 1 ms (fn_710072CA10)
    bool fn_710072CA40(unsigned long handle, float time);
    // loads a bank by name ("<name>.bnk"), counting the requests of a loaded one; param is stored with it. Flag set:
    // a synchronous load, marked loaded at once; otherwise fn_710072E100 gets the result. Returns the bank's id, 0
    // when it did not load (fn_710072CC10 passes false and 0; the last argument is not read). The name is likely a
    // plain const char* (fn_710072E1C0 passes "Voice_*.bnk" literals): kept as the tree's until the body lands
    unsigned int fn_710072CC40(int param, const mm::mtl::FixStr<128>& bank, bool flag, int unused);
    // releases a request of the bank of that name; at the last one it unloads the bank (callback fn_710072E180) and
    // drops it from m_banks (fw::fn_710072CEC0)
    void fn_710072D040(const char* bank);
    // retries the asynchronous loads that failed (no id, m_flags 2) every 0.5 s of their m_retryTime; a load the
    // engine refuses drops the bank (fn_71007289A0, the library's update, last before the voices)
    void fn_7100730EA0(const UpdateInfo& info);
    // loads a sound package file by name into the low-level IO and adds it to m_packs with param; true when it is
    // there already or loaded, false when m_packs is full or the load fails
    bool fn_710072DDE0(int param, const char* name);
    // whether the bank of that name is loaded (fn_710072D490)
    bool fn_710072D4C0(const mm::mtl::FixStr<128>& bank);
    // fn_710072E190's: hands the library SoundManager::setupGameType's flag
    void fn_710072E1C0(bool flag);
    // the library's update (fn_7100728950, while the device runs): when the engine is up, runs its parts and reads
    // each sound's play position into m_playTime
    void fn_71007289A0(const UpdateInfo& info);
    // the parts of the update, in its order (fn_71007289A0; unwritten, what each does is not read yet)
    void fn_710072FF80();
    void fn_7100730600(const UpdateInfo& info);
    // gives each sound of m_durationInfos its total time (the engine's duration callbacks)
    void fn_71007309A0();
    // drops the sounds whose events ended: their game objects and their entries (m_endedEvents)
    void fn_7100730B60();
    void fn_7100730D60();
    // fn_7100728B60's: the listening point
    void fn_7100728B80(const mm::Mat44& mtx);
    // the event name of a sound file: source's text when given, without its folders and extension, then suffix
    // ("_Play" without one). Reads nothing of the library (the callers pass no object)
    mm::mtl::FixStr<256>& fn_7100729780(mm::mtl::FixStr<256>& name, const char* source, const char* suffix);
    // plays the sound of an event name (fn_71007295D0 with stream true, fn_710072A530 with false); its handle, ~0 for
    // none
    unsigned long fn_71007299E0(mm::mtl::FixStr<256>& name, const SoundPlayParam& param, bool stream, bool paused);
    // stops the sound of that handle over fadeMs milliseconds, at once under 1 (fn_710072A810, fn_710072AA00 per
    // sound of a name, fn_7100728A80 per voice)
    void fn_710072A860(unsigned long handle, int fadeMs);
    // stops at once the sounds of a kind of category (fn_710072AAC0: 1 SoundManager::stopBgmAll's, categories 1, 10
    // and 17; 2 stopSeAll's, every category but those and 2, 11, 15, 16; 3 those four; any other kind every sound)
    void fn_710072AAE0(int kind);
};
// the memory handle of the sound system's object (lbl_71011BEFC4; fn_7100728870 keeps it, fn_71007288F0 forgets it;
// the name is not the original's)
extern mtl::ALLOC_HANDLE s_soundLibraryMem;
// the sound system's object, null until fn_7100728870 makes it (lbl_71011BEFC8; the name is not the original's)
extern SoundLibrary* s_soundLibrary;
// the pack name suffixes (lbl_71011BEFD0: ".pck" or "_ira.pck" by whether "music.pck" loaded; fn_710072D320 fills
// it, fn_710072D640 reads it; the name is not the original's)
extern mm::mtl::FixedVector<const char*, 2> s_packSuffixes;
// whether "music.pck" failed and "music_ira.pck" was loaded (lbl_71011BEFE8, fn_710072D320; the name is not the
// original's)
extern bool s_iraMusicPack;
// a lock no code takes (lbl_71011BEFF0; only the static initializer constructs it; the name is not the original's)
extern ml::CriticalSection s_soundLibraryLock;
// plays a stream ("stream/" names under "/bgm/", "/event/", "/blade/" or "/voice/"): SoundManager::playBgm's; the
// handle, ~0 for none. paused: SoundManager::playBgm's flag, or the manager paused; the last argument is 0 at every
// call and not read
unsigned long fn_71007295D0(const char* name, const SoundPlayParam& param, bool paused, int unused);
// plays a sound of a bank: SoundManager::playVoice's and playSe's (same arguments as fn_71007295D0)
unsigned long fn_710072A530(const char* name, const SoundPlayParam& param, bool paused, int unused);
// the engine's memory hooks over the library's memory handle (s_soundLibraryMem); fn_710072EA60 hands them over
// (inferred AkMemSettings' pfMalloc, pfMalign, pfRealloc, pfReallocAligned, pfFree, pfTotalReservedMemorySize and
// pfSizeOfMemory). The pool id
// is not read
void* fn_710072FB00(int pool, unsigned long size);
void* fn_710072FB50(int pool, unsigned long size, unsigned int alignment);
// the block resized: a new one with the old contents when it grows (inferred pfRealloc, pfReallocAligned)
void* fn_710072FBB0(int pool, void* address, unsigned long size);
void* fn_710072FCC0(int pool, void* address, unsigned long size, unsigned int alignment);
void fn_710072FDD0(int pool, void* address);
unsigned long fn_710072FE20();
unsigned long fn_710072FE60(int pool, void* address);
// whether the sound device runs (every SoundManager forwarder tests it, after the singleton; Switch 1's
// ISoundDriver::isDeviceEnable)
bool fn_7100728980();
// SoundManager::update's last call, with its update info (Switch 1's ISoundDriver::update)
void fn_7100728950(const UpdateInfo& info);
// the voice language the library plays: 1 Japanese, 2 the others (SoundManager::fn_7100198980, from
// LangUtil::getVoiceType). False without the library or when it plays that language already; otherwise the voices
// playing stop and the engine's language changes (AK::StreamMgr::SetCurrentLanguage, inferred), true
bool fn_7100728A80(int voiceLanguage);
// SoundManager::setListeningPoint's (Switch 1's ISoundDriver::setListeningPoint)
void fn_7100728B60(const mm::Mat44& mtx);
// whether the sound system's object (lbl_71011BEFC8) exists: SoundManager::initialize sets nothing up when it does
bool fn_71007288D0();
// creates the sound system's object (0x139D0 bytes, operator new on the handle; lbl_71011BEFC8) in the memory of the
// handle, which it keeps (lbl_71011BEFC4); returns 0 (SoundManager::initialize, with FrameworkMemory::getMem(7))
int fn_7100728870(mtl::ALLOC_HANDLE handle);
// destroys the sound system's object (fn_710072F380, then operator delete of its 0x139D0 bytes) and forgets its memory
// handle (SoundManager::finalize and the destructor, last)
void fn_71007288F0();
}  // namespace fw

#endif
