#ifndef AK_SOUNDENGINE_UNIT_7100B60DF0_H
#define AK_SOUNDENGINE_UNIT_7100B60DF0_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "AK/SoundEngine/Common/IAkStreamMgr.h"
#include "AK/SoundEngine/unit_7100195770.h"
#include "AK/SoundEngine/unit_7100B66060.h"  // TUnk_ThreadProperties
#include "AK/SoundEngine/Common/IAkStreamMgr.h"  // g_pStreamMgr
#include "AK/Tools/NX/AkPlatformFuncs.h"
#include "unit_710096A780.h"
#include "unit_7100A48490.h"  // AkNodeHybridArray

// Wwise 2024.1 default stream manager (split unit unit_7100B60DF0), no symbols, no RTTI: the manager object (vtable
// lbl_7100E60C08), its static device and language-observer arrays and the free calls the game makes. The bodies read
// like the SDK's AkStreamMgr.cpp (AK::StreamMgr::Create, CreateDevice, SetCurrentLanguage, CAkStreamMgr); each
// SDK name is an inference from the code and its callers, not a name from a symbol.

class TUnk_E1FBA0;
class TUnk_E1FBC8;
class TUnk_E61378;
class TUnk_E61678;

// The stream manager's settings (inferred AkStreamMgrSettings: empty, its defaults set nothing).
struct TUnk_StreamMgrSettings {};

// A streaming device's settings (0x48 bytes; inferred AkDeviceSettings, the defaults from fn_7100B60EE0). The names
// are not the original's.
struct TUnk_DeviceSettings {
    void* m_ioMemory;
    AkUInt32 m_ioMemorySize;
    AkUInt32 m_ioMemoryAlignment;
    AkUInt32 m_poolAttributes;
    AkUInt32 m_granularity;
    TUnk_ThreadProperties m_threadProperties;  // +0x18
    AkReal32 m_targetAutoStmBufferLength;     // +0x38, in ms
    AkUInt32 m_maxConcurrentIO;
    bool m_useStreamCache;                     // +0x40
    AkUInt32 m_maxCachePinnedBytes;
};

// What a language change calls: the new language and the observer's cookie (inferred AkLanguageChangeHandler).
typedef void (*TUnk_LanguageChangeHandler)(const char* language, void* cookie);

// One language observer: 0x10 bytes (inferred the SDK's LangChgObserver). The names are not the original's.
struct TUnk_LanguageObserver {
    TUnk_LanguageChangeHandler m_handler;
    void* m_cookie;
};

// The SDK's forced inlining (inferred AkForceInline; as in unit_7100A89490.h).
#ifndef AkForceInline
#define AkForceInline inline __attribute__((always_inline))
#endif

// The stream manager's growable arrays (pool 7, the streaming pool; inferred AkArray over the streaming allocator).
// No constructor: the static ones are zero data (the unit has no static initializer). The names are not the
// original's.
template <typename T>
struct TUnk_StmArray {
    T* m_pItems;
    AkUInt32 m_uLength;
    AkUInt32 m_uReserved;

    // Empties the array and gives its block back (the SDK's AkArray::Term role).
    void Term() {
        if (m_pItems) {
            m_uLength = 0;
            fn_710096C3B0(7, m_pItems);
            m_pItems = 0;
            m_uReserved = 0;
        }
    }
    // Grows the reserve by half (at least one item): reallocates a block it has, else allocates one and moves the
    // items over (the SDK's AkArray::GrowArray with the proportional policy, as AkPoolArray's in unit_7100A70AE0.h).
    bool GrowArray() {
        AkUInt32 uNewReserve = m_uReserved + (m_uReserved == 0 ? 1 : m_uReserved + (m_uReserved >> 1));
        T* pNewItems;
        size_t cItems = m_uLength;
        if (m_pItems) {
            pNewItems = static_cast<T*>(fn_710096C390(7, m_pItems, sizeof(T) * uNewReserve));
            if (!pNewItems) {
                return false;
            }
        } else {
            pNewItems = static_cast<T*>(fn_710096C370(7, sizeof(T) * uNewReserve));
            if (!pNewItems) {
                return false;
            }
            if (m_pItems && m_pItems != pNewItems) {
                for (size_t i = 0; i < cItems; ++i) {
                    AkPlacementNew(pNewItems + i) T;
                    pNewItems[i] = m_pItems[i];
                }
                fn_710096C3B0(7, m_pItems);
            }
        }
        m_pItems = pNewItems;
        m_uReserved = uNewReserve;
        return true;
    }
    // A new item at the end, null when the array cannot grow (the SDK's AkArray::AddLast role). Forced inline: the
    // language-observer add (fn_7100B61500) holds the whole growth, and is too big to go into its wrapper.
    AkForceInline T* AddLast() {
        size_t cItems = m_uLength;
        if (cItems >= m_uReserved && !GrowArray()) {
            return 0;
        }
        if (cItems < m_uReserved) {
            T* pEnd = m_pItems + m_uLength++;
            AkPlacementNew(pEnd) T;
            return pEnd;
        }
        return 0;
    }
    // The item at an index (the SDK's AkArray::operator[] role).
    T& operator[](AkUInt32 index) { return m_pItems[index]; }
    // The last item (the SDK's AkArray::Last role).
    T& Last() { return *(m_pItems + m_uLength - 1); }

    // A position in the array (the SDK's AkArray::Iterator role).
    struct Iterator {
        T* pItem;
        Iterator& operator++() {
            ++pItem;
            return *this;
        }
        bool operator!=(const Iterator& other) const { return pItem != other.pItem; }
        bool operator==(const Iterator& other) const { return pItem == other.pItem; }
    };
    Iterator Begin() const {
        Iterator it;
        it.pItem = m_pItems;
        return it;
    }
    Iterator End() const {
        Iterator it;
        it.pItem = m_pItems + m_uLength;
        return it;
    }
    // Removes an item, the later ones move down; the same position (the SDK's AkArray::Erase(Iterator&); over a
    // plain pointer the compare comes out with its operands swapped: fn_7100B616E0, fn_7100B61220).
    Iterator Erase(Iterator& in_rIter) {
        T* pItem = in_rIter.pItem;
        T* pLastItem = m_pItems + (m_uLength - 1);
        if (pItem < pLastItem) {
            AKPLATFORM::AkMemMove(pItem, pItem + 1, (AkUInt32)(pLastItem - pItem) * sizeof(T));
        }
        m_uLength--;
        return in_rIter;
    }
};

// The streaming device base (unit_7100B66060.h; inferred CAkDeviceBase).
class TUnk_E61320;

class TUnk_E61558;

// A pinned file's stream and its pinners (0x28 bytes from pool 0, made by fn_7100B61CA0; inferred the SDK's cached
// file stream data). The names are not the original's.
struct TUnk_CachedFileData {
    TUnk_CachedFileData() : m_stream(nullptr), m_pinCount(0) {}

    // The highest pinner's priority, 0 for none (the device's caching priority; fn_7100B62320).
    AkInt8 maxPriority() const {
        AkInt8 priority = 0;
        for (AkInt8* it = m_priorities.m_items; it != m_priorities.m_items + m_priorities.m_length; ++it) {
            priority = AkMax(*it, priority);
        }
        return priority;
    }

    // frees a data, if any: its priorities' block, then the data (pool 0); the pointer is nulled
    static void free(TUnk_CachedFileData*& io_pData) {
        if (io_pData) {
            io_pData->m_priorities.term();
            fn_710096C3B0(0, io_pData);
            io_pData = nullptr;
        }
    }

    TUnk_E61558* m_stream;  // the automatic stream that caches the file
    AkUInt32 m_pinCount;    // +0x8: one more per pin (fn_7100B61CA0)
    // +0x10: each pinner's priority, a byte each (room for one inside: the growth fn_7100B626A0 keeps a size of 1 in
    // the buffer; the SDK's AkPriority is a signed byte, fn_7100B62320 compares them signed)
    AkNodeHybridArray<AkInt8, 1> m_priorities;
};

// A cached-file entry of the manager (0x18 bytes; inferred the SDK's cached file stream map item). The names are not
// the original's.
struct TUnk_CachedFileEntry {
    AkUInt32 m_fileId;  // the key fn_7100B61CA0 looks up
    AkUInt8 pad_4[0xC];
    // +0x10: null in a new entry (the array growth fn_7100B62880 and the pin's add clear it)
    TUnk_CachedFileData* m_data = nullptr;

    // destroys the stream and frees the data (the manager's destructor and DestroyDevice); defined after
    // TUnk_E61558 (unit_7100B66060.h)
    inline void release();
};

// The pinned files by id, searched in order (inferred the SDK's CAkKeyArray over the stream manager's array; the
// searches below are its FindEx / Exists / Set / Unset roles). The name is not the original's.
struct TUnk_CachedFileArray : TUnk_StmArray<TUnk_CachedFileEntry> {
    Iterator FindEx(AkUInt32 fileId) const {
        Iterator it = Begin();
        Iterator itEnd = End();
        for (; it != itEnd; ++it) {
            if (it.pItem->m_fileId == fileId)
                break;
        }
        return it;
    }
    // the data of fileId's entry, null for none
    TUnk_CachedFileData** Exists(AkUInt32 fileId) const {
        Iterator it = FindEx(fileId);
        return it != End() ? &it.pItem->m_data : nullptr;
    }
    // the data of fileId's entry, of a new entry (no data) when there is none; null when the array cannot grow
    TUnk_CachedFileData** Set(AkUInt32 fileId) {
        Iterator it = FindEx(fileId);
        if (it != End())
            return &it.pItem->m_data;
        TUnk_CachedFileEntry* entry = AddLast();
        if (entry) {
            entry->m_fileId = fileId;
            return &entry->m_data;
        }
        return nullptr;
    }
    // removes the entry of fileId, if any
    void Unset(AkUInt32 fileId) {
        Iterator it = FindEx(fileId);
        if (it != End())
            Erase(it);
    }
};

// The stream manager (vtable lbl_7100E60C08; 0x18 bytes, pool 7; constructor fn_7100B61890, its D0 frees 0x18;
// inferred CAkStreamMgr). The names are not the original's.
class TUnk_E60C08 : public AK::IAkStreamMgr {
public:
    // stores itself in g_pStreamMgr
    TUnk_E60C08();
    virtual ~TUnk_E60C08();

    void fn_7100B617A0() override;
    TUnk_StreamMgrProfile* fn_7100B62680() override;
    AKRESULT fn_7100B61A40(const TUnk_FileOpenData& openData, TUnk_E614D0*& stream, bool sync) override;
    AKRESULT fn_7100B61B10(const TUnk_FileOpenData& openData, const TUnk_AutoStmHeuristics& heuristics,
                           const TUnk_AutoStmBufSettings* bufSettings, TUnk_E61678*& stream, bool sync,
                           bool caching) override;
    AKRESULT fn_7100B61BF0(void* buffer, AkUInt64 size, const TUnk_AutoStmHeuristics& heuristics,
                           TUnk_E61678*& stream) override;
    AKRESULT fn_7100B61CA0(AkUInt32 in_fileID, const TUnk_FileFlags* in_pFlags, AkInt8 in_priority) override;
    AKRESULT fn_7100B62100(AkUInt32 in_fileID, AkInt8 in_priority) override;
    AKRESULT fn_7100B62320(AkUInt32 in_fileID, AkInt8 in_priority, AkInt8 in_oldPriority) override;
    AKRESULT fn_7100B624C0(AkUInt32 in_fileID, AkReal32& out_percentBuffered, bool& out_cacheFull) override;
    AKRESULT fn_7100B62670(TUnk_E61678* stream, AkUInt8* newStart) override;

    // destroys a device and the cached files it holds; AK_InvalidParameter for no such device (inferred
    // CAkStreamMgr::DestroyDevice)
    AKRESULT fn_7100B61220(AkDeviceID deviceId);
    // creates a device in the first free id (or a new one), the id out; AK_Fail when it cannot (inferred
    // CAkStreamMgr::CreateDevice). Uses no member: the callers pass no object (the argument is dead).
    AKRESULT fn_7100B60F60(const TUnk_DeviceSettings& settings, TUnk_E1FBC8* hook, AkDeviceID& deviceId);
    // appends an observer to the static array (inferred CAkStreamMgr::AddLanguageChangeObserver). Uses no member.
    AKRESULT fn_7100B61500(TUnk_LanguageChangeHandler handler, void* cookie);
    // hands a task to the device of that id; false for no such id (the deferred open fn_7100B66360 calls it;
    // inferred CAkStreamMgr::AddTask)
    static bool fn_7100B619F0(TUnk_E61378* task, AkDeviceID deviceId);

    // the file location resolver (lbl_71011CE968)
    static TUnk_E1FBA0* s_fileLocationResolver;
    // the devices by id; null where one was destroyed (lbl_71011CE970)
    static TUnk_StmArray<TUnk_E61320*> s_devices;
    // the language observers (lbl_71011CE980)
    static TUnk_StmArray<TUnk_LanguageObserver> s_languageObservers;

private:
    TUnk_CachedFileArray m_cachedFiles;  // +0x8 (role unproven)
};

// Two empty functions at the start of the unit (no callers, no table references; roles unknown).
void fn_7100B60DF0();
void fn_7100B60E00();
// the file location resolver the stream manager asks (a global, 0x71011CE968) (inferred
// AK::StreamMgr::GetFileLocationResolver)
TUnk_E1FBA0* fn_7100B60E10();
// creates the stream manager once, if the memory manager is up; the manager, null without memory (inferred
// AK::StreamMgr::Create; fw's sound start-up fn_710072EA60 calls it)
AK::IAkStreamMgr* fn_7100B60E60(const TUnk_StreamMgrSettings& settings);
// the stream manager's default settings: none (inferred AK::StreamMgr::GetDefaultSettings)
void fn_7100B60ED0(TUnk_StreamMgrSettings& settings);
// a device's default settings (inferred AK::StreamMgr::GetDefaultDeviceSettings)
void fn_7100B60EE0(TUnk_DeviceSettings& settings);
// sets that resolver (inferred AK::StreamMgr::SetFileLocationResolver)
void fn_7100B60F30(TUnk_E1FBA0* resolver);
// Whether a new device starts its I/O thread: CreateDevice passes it to the device's Init, whose I/O thread setup
// (fn_7100B6B8E0) creates "AK::IOThread" only when it is set (lbl_7100E902E8, true; the name is not the original's).
extern bool g_startDeviceIoThread;

// creates a streaming device over a low-level IO hook, its id out (inferred AK::StreamMgr::CreateDevice)
AKRESULT fn_7100B60F40(const TUnk_DeviceSettings& settings, TUnk_E1FBC8* hook, AkDeviceID& deviceId);
// destroys a streaming device (inferred AK::StreamMgr::DestroyDevice)
AKRESULT fn_7100B61200(AkDeviceID deviceId);
// sets the current language's name (at most 31 characters, no trailing '/'; 2 (AK_Fail) for none) (inferred
// AK::StreamMgr::SetCurrentLanguage; fw::fn_7100728A80 passes "jp" or "en")
AKRESULT fn_7100B613C0(const char* language);
// the current language's name (a buffer at 0x71011CE990) (inferred AK::StreamMgr::GetCurrentLanguage)
const char* fn_7100B614B0();
// adds a language observer when the manager exists (AK_Success otherwise) (inferred
// AK::StreamMgr::AddLanguageChangeObserver)
AKRESULT fn_7100B614C0(TUnk_LanguageChangeHandler handler, void* cookie);
// removes every observer with this cookie (inferred AK::StreamMgr::RemoveLanguageChangeObserver)
void fn_7100B616E0(void* cookie);

#endif
