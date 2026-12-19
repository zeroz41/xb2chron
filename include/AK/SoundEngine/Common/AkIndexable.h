#ifndef AK_SOUNDENGINE_COMMON_AKINDEXABLE_H
#define AK_SOUNDENGINE_COMMON_AKINDEXABLE_H

#include "AK/SoundEngine/Common/IAkPlugin.h"

// The file is named after the inferred SDK role (CAkIndexable); the classes and function live in unit_7100A02D00 and
// unit_7100A0C9D0 and are apart from their headers so that unit_71009CF7B0.h and unit_71009F6DB0.h can derive from
// them without an include cycle.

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

    // Raises the reference count (the SDK's CAkIndexable::AddRef role, inferred; the engine's index runs it on the
    // object it finds).
    void AddRef() { __atomic_fetch_add(&m_lRef, 1, __ATOMIC_SEQ_CST); }
    // Lowers it; at 0 slot 5 gives the object back to its index (the SDK's CAkIndexable::Release role, inferred; inline:
    // a context's destructor runs it on its node).
    void Release() {
        if (__atomic_fetch_sub(&m_lRef, 1, __ATOMIC_SEQ_CST) == 1) {
            fn_7100A08420();
        }
    }

    TUnk_A1F340* m_pNextItem;  // +0x8
    AkUInt32 m_key;            // +0x10
    // Volatile (the SDK's AkAtomic32 role): the constructors store it alone, never merged with the id.
    volatile AkInt32 m_lRef;   // +0x14
};

// The abstract base of the index-10 objects and of the audio nodes (vtable lbl_7100E5AB90, 0x18 bytes; TUnk_E54428's
// table repeats its slot 4 body fn_7100A1F2F0). Its constructor and destructor are inline: the derived constructors
// store its table first, the node base's destructor fn_7100A466C0 is a bare return, and lbl_7100E5E928
// (unit_7100A96280) holds fn_7100A12F60 for its own destructor (the inline destructors resolve to TUnk_A1F340's D2).
// Named after its table; the name is not the original's.
class TUnk_E5AB90 : public TUnk_A1F340 {
public:
    // Inline and empty: no derived destructor calls it (fn_7100A12F60 has no callers; TUnk_E5B138's and
    // TUnk_9DA4A0's end on their member's destructor). Its D2 and D0 (fn_7100A12F70 traps: the class is abstract)
    // come out with the table in unit_7100A0C9D0.
    virtual ~TUnk_E5AB90() {}
    // Declared before fn_7100A083E0 (both reuse TUnk_A1F340's slots, so the order changes no slot): it is the key
    // function, defined in unit_7100A0C9D0 with the table, while fn_7100A083E0 is another file's (unit_7100A1EDE0).
    virtual void fn_7100A08420();  // fn_7100A12DF0: index 10
    // Runs the destructor and gives the block back to pool 2.
    virtual void fn_7100A083E0();  // fn_7100A1F2F0
};

// Takes an object out of the engine's index number in_uIndex (0x78-byte entries at *lbl_71011CA610, locked) once its
// count is 0, then destroys it.
// True while the object still has references (the count is read under the entry's write lock).
bool fn_7100A1F340(TUnk_A1F340* in_pItem, AkUInt32 in_uIndex);

// A counted pointer to an indexable: Attach takes over a reference already raised and releases the one it held, an
// assignment raises the new one's count first; Release (and the destructor) releases it and clears the pointer (the
// SDK's CAkSmartPtr role, inferred; fn_7100A0B060 returns one, TUnk_A06E20Item holds two). Role name, not the
// original's.
template <class T>
class AkIndexablePtr {
public:
    AkIndexablePtr() : m_pT(0) {}
    ~AkIndexablePtr() { Release(); }
    AkIndexablePtr& operator=(const AkIndexablePtr& in_ptr) {
        Assign(in_ptr.m_pT);
        return *this;
    }
    void Assign(T* in_pT) {
        if (in_pT) {
            in_pT->AddRef();
        }
        Attach(in_pT);
    }
    void Attach(T* in_pT) {
        T* pOld = m_pT;
        m_pT = in_pT;
        if (pOld) {
            pOld->Release();
        }
    }
    // Hands the pointer over and clears it (no count change; the device's fn_7100A3B5A0 takes its argument's this way).
    T* Detach() {
        T* pT = m_pT;
        m_pT = 0;
        return pT;
    }
    void Release() {
        if (m_pT) {
            m_pT->Release();
            m_pT = 0;
        }
    }
    T* operator->() const { return m_pT; }
    operator T*() const { return m_pT; }

private:
    T* m_pT;
};

#endif
