#ifndef AK_SOUNDENGINE_COMMON_AKINDEXABLE_H
#define AK_SOUNDENGINE_COMMON_AKINDEXABLE_H

#include "AK/SoundEngine/Common/IAkPlugin.h"

// The file is named after the inferred SDK role (CAkIndexable); the class and function live in unit_7100A02D00 and are
// apart from its header so that unit_71009CF7B0.h can derive from the class without an include cycle.

// A reference-counted engine object kept in one of the engine's indexes (inferred the SDK's CAkIndexable role: next
// item +8, id +0x10, reference count +0x14 starting at 1; when the count drops to 0, slot 5 gives it back to its index
// through fn_7100A1F340). The slot names come from TUnk_E5A308, the first table of the family; the class has no table
// of its own. Named after fn_7100A1F340; the name is not the original's.
class TUnk_A1F340 {
public:
    TUnk_A1F340() : m_pNextItem(0), m_key(0), m_lRef(1) {}
    virtual ~TUnk_A1F340() {}
    virtual AkUInt32 fn_7100A083C0() = 0;  // 0 in both known overriders
    virtual AkUInt32 fn_7100A083D0() = 0;  // a type number: 14 (TUnk_E5A308), 15 (TUnk_E5A598)
    // Runs the destructor and gives the block back to its pool.
    virtual void fn_7100A083E0() = 0;
    // Gives the object back to its index (fn_7100A1F340 with the index number).
    virtual void fn_7100A08420() = 0;

    TUnk_A1F340* m_pNextItem;  // +0x8
    AkUInt32 m_key;            // +0x10
    // Volatile (the SDK's AkAtomic32 role): the constructors store it alone, never merged with the id.
    volatile AkInt32 m_lRef;   // +0x14
};

// Takes an object out of the engine's index number in_uIndex (0x78-byte entries at *lbl_71011CA610, locked) once its
// count is 0, then destroys it.
void fn_7100A1F340(TUnk_A1F340* in_pItem, AkUInt32 in_uIndex);

#endif
