#ifndef CLASSES_TUNK_1CA628_H
#define CLASSES_TUNK_1CA628_H

// Wwise (Audiokinetic) 2024.1 code with no symbols (unit_7100A66EA0); the names are not the original's. Kept out of
// unit_7100A66EA0.h: its members need unit_7100A48490.h, which includes that header.

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "AK/Tools/Common/AkLock.h"  // TUnk_96A5E0
#include "unit_7100A48490.h"         // AkNodeArray
#include "unit_7100A64F90.h"         // TUnk_A659C0, AkNodePool4HybridArray
#include "unit_7100A66EA0.h"

struct TUnk_E5D488Value;  // classes/TUnk_E5D488.h
class TUnk_A70410;

// An entry of the registry's hash (0x18 bytes; chained from the bucket, fn_7100A67720 reads the key and the object).
// Role names, not the original's.
struct TUnk_1CA628Item {
    TUnk_1CA628Item* m_pNextItem;  // +0x0
    AkUInt64 m_key;                // +0x8: the game object id
    TUnk_A70410* m_pObj;           // +0x10
};

// The registry's game objects by id (+0x30; 0x14 bytes used): pool-0 buckets, a key's bucket the low 32 bits of the
// key modulo the bucket count, then the count (inferred the SDK's AkHashList). Role names, not the original's.
struct TUnk_1CA628Hash {
    TUnk_1CA628Hash() : m_uCount(0) {}
    // Gives the buckets back (the registry's destructor runs it after the lock's).
    ~TUnk_1CA628Hash() { m_buckets.term(); }

    // The object registered with the id, or null (inlined into fn_7100A67720).
    TUnk_A70410* Exists(AkUInt64 in_key) {
        if (!m_buckets.m_length) {
            return 0;
        }
        AkUInt32 uBucket = (AkUInt32)in_key % m_buckets.m_length;
        TUnk_1CA628Item* pItem = m_buckets.m_items[uBucket];
        while (pItem) {
            if (pItem->m_key == in_key) {
                return pItem->m_pObj;
            }
            pItem = pItem->m_pNextItem;
        }
        return 0;
    }

    AkNodeArray<TUnk_1CA628Item*> m_buckets;  // +0x0
    AkUInt32 m_uCount;                       // +0x10
};

// The game objects the registry is handed by fn_7100A67C20 / fn_7100A67D20 (g_objectSet, lbl_71011CB540; 0x18 bytes in
// unit_7100A66EA0's .bss): pool-0 buckets of objects chained through the object's +0x70, keyed by a hash of a pointer
// the object holds, then the count; rehashed past 0.9 full (fn_7100A6A2C0). Role names, not the original's.
struct TUnk_1CB540 {
    // Empties it and sizes the buckets to in_uNumBuckets, all null; false when they cannot be allocated (the
    // registry's fn_7100A66F80 passes 0x80; inferred the SDK's AkHashListBare::Init).
    bool fn_7100A67060(AkUInt32 in_uNumBuckets);

    AkNodeArray<TUnk_A70410*> m_buckets;  // +0x0
    AkUInt32 m_uCount;                    // +0x10
};
// lbl_71011CB540 (the name is not the original's).
extern TUnk_1CB540 g_objectSet;

// The object registry behind lbl_71011CA628 (g_pObjectRegistry; named after its global, no vtable seen): 0xA8 bytes
// from pool 16, made (fn_7100A66EB0), set up (fn_7100A66F80), termed (fn_7100A67220) and destroyed (fn_7100A66F20) by
// the sound engine's init / term (fn_71009D1520, fn_71009D1AC0). Lead (inferred): the SDK's CAkRegistryMgr. The name
// is not the original's.
class TUnk_1CA628 {
public:
    TUnk_1CA628();   // fn_7100A66EB0
    ~TUnk_1CA628();  // fn_7100A66F20
    // Takes the list's block and sizes g_objectSet under the write lock: AK_Success, or AK_InsufficientMemory
    // (inferred the SDK's CAkRegistryMgr::Init).
    AKRESULT fn_7100A66F80();

    // Once a perform rendered buffers, the ProcessPlayCmds job calls it after fn_71009D4E80 (role unproven).
    void fn_7100A69DC0();
    // Takes the ids of the game objects whose listener changed (fn_71009D4E80 hands it lbl_71011CAA90, then empties
    // it; body in unit_7100A66EA0, not written).
    void fn_7100A69B20(AkNodePool4HybridArray<AkUInt64, 0x10>& in_ids);
    // The registered game object of in_id, or null (fn_7100A67720: looked up under the read lock at +0x48; the
    // spatial-audio handlers of unit_7100ADA550 call it; inferred: the SDK's GetObjectPtr).
    TUnk_A70410* fn_7100A67720(AkUInt64 in_id);
    // fn_7100A67720 on g_pObjectRegistry (the callers pass the registry as this; the body reads the global again).
    TUnk_A70410* fn_7100A69EB0(AkUInt64 in_id);
    // What a game object's first reference past the registry's / its last one hands the registry (TUnk_A70410's
    // fn_7100A138A0 / fn_7100A138C0 tail-call them with the object; bodies in unit_7100A66EA0, not written).
    void fn_7100A67C20(TUnk_A70410* in_pObj);
    void fn_7100A67D20(TUnk_A70410* in_pObj);
    // Sets in_value for in_key on in_pObj's keyed-values component, made (pool 4) and attached on first use; AK_Fail
    // without an object or when the component or its array cannot be made (role unproven).
    AKRESULT fn_7100A69700(TUnk_A70410* in_pObj, AkUInt32 in_key, const TUnk_E5D488Value& in_value);
    // Removes in_key from in_pObj's keyed-values component, or from every listed one when in_pObj is null (AK_Success).
    AKRESULT fn_7100A698C0(AkUInt32 in_key, TUnk_A70410* in_pObj);

    // +0x0: a list over a kept block of 8 entries (fn_7100A66F80 takes the block; fn_7100A67220 calls its term)
    // (role unproven; the name is not the original's)
    TUnk_A659C0 m_list;
    AkUInt8 pad_28[0x8];        // +0x28: the constructor leaves it
    TUnk_1CA628Hash m_objects;  // +0x30: the registered game objects by id
    TUnk_96A5E0 m_lock;         // +0x48: fn_7100A67720 reads under it, fn_7100A66F80 writes
};

#endif
