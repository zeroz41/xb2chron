#ifndef UNIT_7100A5D500_H
#define UNIT_7100A5D500_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "AK/SoundEngine/Common/IBytes.h"  // the play-list states' history slots
#include "unit_710096A780.h"
#include "unit_7100A48490.h"

// Wwise (Audiokinetic) 2024.1 code of unit_7100A5D500 with no symbols, no RTTI. The class names are placeholders
// (TUnk_<table>) and the field names roles: none is the original's.

// AkNodeArray that terms itself when destroyed (role name, not the original's).
template <typename T>
struct AkNodeOwnedArray : AkNodeArray<T> {
    ~AkNodeOwnedArray() { this->term(); }
};

// table 0x7100E5CDA0 (0x10 bytes): a one-key lookup key made on the stack (fn_7100A5DE00) and handed to the sorted
// table of TUnk_E5CE00 entries (fn_7100A5F000 searches its m_uKey). All its virtuals are inline (the table is loaded
// through the GOT): D2 fn_7100A5D500, D0 fn_7100A5F1F0.
class TUnk_E5CDA0 {
public:
    virtual ~TUnk_E5CDA0() {}

    AkUInt32 m_uKey;  // +0x8
};

// table 0x7100E5CDC0 (0x18 bytes): a two-key lookup key made on the stack (fn_7100A5E780) for the table of
// TUnk_E5CDE0 entries; inline virtuals: D2 fn_7100A5EFE0, D0 fn_7100A5F200.
class TUnk_E5CDC0 {
public:
    virtual ~TUnk_E5CDC0() {}

    AkUInt32 m_uKeyA;   // +0x8
    AkUInt32 m_uKeyB;   // +0xC
    AkUInt32 m_uValue;  // +0x10
};

class TUnk_E5CE00;

// table 0x7100E5CDE0 (0x28 bytes): an entry of a sorted table keyed like TUnk_E5CDC0 (made by fn_7100A5EDC0) holding
// a table of TUnk_E5CE00 entries. D2 fn_7100A5FD20 (out of line: the table is local), D0 fn_7100A5FD70.
class TUnk_E5CDE0 : public TUnk_E5CDC0 {
public:
    virtual ~TUnk_E5CDE0();

    AkNodeOwnedArray<TUnk_E5CE00*> m_children;  // +0x18
};

// table 0x7100E5CE00 (0x40 bytes, pool 0): an entry of a sorted table keyed like TUnk_E5CDA0 (made by
// fn_7100A5F000) holding a table of TUnk_E5CDE0 entries and two more tables. Inline virtuals: D2 fn_7100A5FFC0
// (empties m_children first, then the members), D0 fn_7100A60060.
class TUnk_E5CE00 : public TUnk_E5CDA0 {
public:
    virtual ~TUnk_E5CE00() { m_children.term(); }

    AkNodeOwnedArray<TUnk_E5CDE0*> m_children;  // +0x10
    AkNodeOwnedArray<void*> m_listB;            // +0x20 (item type unknown)
    AkNodeOwnedArray<void*> m_listC;            // +0x30 (item type unknown)
};

// The context the TUnk_E5CD48 walkers are made from (fn_7100A5B9A0, fn_7100A5C360 and fn_7100A5D0A0 pass it): a flag
// byte at +0x8, a table at +0x60 (fn_7100A5CB20). Named after the first function that makes a walker; the name is not
// the original's. Only the fields this unit reads are declared.
class TUnk_A5B9A0 {
public:
    AkUInt8 pad_0[0x8];
    bool m_bFlag;  // +0x8 (role unknown; the walker's slot 6 answers it)
};
// The tree level a walker made by fn_7100A5B9A0 starts from (a table of TUnk_E5CDE0 entries at +0x28) and the one
// fn_7100A5C360 passes; not declared further yet (names are placeholders).
class TUnk_A5B9A0Root;
class TUnk_A5C360Root;

// An item of TUnk_E5CD48::m_path (0x18 bytes): slot 1 (fn_7100A5ECE0) pushes the walker's position with its argument.
// Named after that slot; role names, not the original's.
struct TUnk_A5ECE0Item {
    TUnk_A5ECE0Item() : m_uArg(0), m_uKey(0), m_pEntry(0), m_pChild(0) {}

    AkUInt32 m_uArg;        // +0x0: slot 1's argument (role unproven)
    AkUInt32 m_uKey;        // +0x4: the walker's m_uKey
    TUnk_E5CDE0* m_pEntry;  // +0x8: the walker's m_pEntry
    TUnk_E5CE00* m_pChild;  // +0x10: the walker's m_pChild
};

// table 0x7100E5CD48 (0x70 bytes): a walker over the TUnk_E5CDE0 / TUnk_E5CE00 tree (made on the stack by its
// three users: one constructor per starting level). Slots 0..6, then the destructor (slot 7 fn_7100A5D950, D0
// fn_7100A5D9D0). Field names are roles.
class TUnk_E5CD48 final {  // final: its destructor stores no table pointer
public:
    TUnk_E5CD48(TUnk_A5B9A0* in_pOwner, TUnk_A5B9A0Root* in_pRoot, void* in_pCookie);  // fn_7100A5D8C0
    TUnk_E5CD48(TUnk_A5B9A0* in_pOwner, TUnk_A5C360Root* in_pRoot, void* in_pCookie);  // fn_7100A5D8F0
    TUnk_E5CD48(TUnk_A5B9A0* in_pOwner, TUnk_E5CDE0* in_pEntry, void* in_pCookie);     // fn_7100A5D920
    virtual void fn_7100A5E8C0();
    // Slot 1: pushes {in_uArg, m_uKey, m_pEntry, m_pChild} on m_path (AK_Fail without an entry and a child,
    // AK_InsufficientMemory when it cannot grow: its GrowArray is out of line, fn_7100A5F960).
    virtual AKRESULT fn_7100A5ECE0(AkUInt32 in_uArg);
    // Slot 2: fn_7100A5DD10 on in_pNode without bit 0 of m_uFlags (the parents are not walked).
    virtual AKRESULT fn_7100A5E250(TUnk_A4BE10* in_pNode);
    // Slot 3: AK_Success unless bit 2 of m_uFlags is set; then fn_7100A5DD10 on in_pNode with m_uFlags 3 (parents
    // and slot 42).
    virtual AKRESULT fn_7100A5E290(TUnk_A4BE10* in_pNode);
    // Slot 4: slot 2 on the node of id in_id (the engine index's node entry; AK_IDNotFound without one).
    virtual AKRESULT fn_7100A5E2E0(AkUInt32 in_id);
    virtual void fn_7100A5E460();
    virtual bool fn_7100A5F1E0();  // the owner's flag at +0x8
    virtual ~TUnk_E5CD48();

    // Visits in_pNode: its slot 41 with the walker and m_uKey set to the node's key; on AK_Success, with bit 0 of
    // m_uFlags, the parent (slot 8) the same way without bit 1, then, with bit 1, the node's slot 42 without bit 0.
    // m_uKey and m_uFlags are put back before it returns the last answer (role from the body).
    AKRESULT fn_7100A5DD10(TUnk_A4BE10* in_pNode);

    TUnk_A5B9A0* m_pOwner;           // +0x8
    TUnk_A5B9A0Root* m_pRoot;        // +0x10
    TUnk_A5C360Root* m_pOtherRoot;   // +0x18
    TUnk_E5CDE0* m_pEntry;           // +0x20
    TUnk_E5CE00* m_pChild;           // +0x28
    void* m_pCookie;                 // +0x30 (passed through; type unknown)
    AkNodeArray<void*> m_list38;     // +0x38 (item type unknown)
    AkNodeArray<void*> m_list48;     // +0x48 (item type unknown)
    AkUInt32 m_uKey;                 // +0x58
    AkUInt32 m_uFlags;               // +0x5C
    AkNodeArray<TUnk_A5ECE0Item> m_path;  // +0x60: slot 1 pushes on it (role name)
};

// The container play-list state the two classes below share (role name, not the original's; inferred SDK
// CAkContainerBaseInfo: slot 2 destroys and frees the object, slot 3 answers the mode). No table of its own.
class TUnk_PlaylistInfo {
public:
    virtual ~TUnk_PlaylistInfo() {}
    // Destroys the object and gives it back to pool 0.
    virtual void fn_7100A60260() = 0;
    // The play mode: 0 random (TUnk_E5CE20), 1 sequence (TUnk_E5CE68).
    virtual AkUInt32 fn_7100A60A50() = 0;
    // A copy from pool 0 for in_uCount items (inferred the SDK's Clone).
    virtual TUnk_PlaylistInfo* fn_7100A610B0(AkUInt16 in_uCount) = 0;
    // Writes / reads the play history (inferred the SDK's SerializeHistory / DeserializeHistory, in that order: the two
    // byte interfaces have the same one slot).
    virtual AKRESULT fn_7100A61100(AK::IWriteBytes* in_pBytes, AkUInt16 in_uCount) = 0;
    virtual AKRESULT fn_7100A61190(AK::IReadBytes* in_pBytes, AkUInt16 in_uCount) = 0;
};

// table 0x7100E5CE20 (0x38 bytes): random play-list state (inferred SDK CAkRandomInfo: weights 50000 per item, the
// played / blocked bit sets). The destructor is out of line (the deleting one calls it).
class TUnk_E5CE20 : public TUnk_PlaylistInfo {
public:
    TUnk_E5CE20(AkUInt16 in_uCount);  // fn_7100A602A0
    // D2 fn_7100A604D0, D0 fn_7100A60530.
    virtual ~TUnk_E5CE20();
    virtual void fn_7100A60260() { AkDelete(0, this); }
    virtual AkUInt32 fn_7100A60A50() { return 0; }
    // fn_7100A60560: a copy for in_uCount items (null for none): weights, counts, both bit sets and the avoid list.
    virtual TUnk_PlaylistInfo* fn_7100A610B0(AkUInt16 in_uCount);
    // fn_7100A60AA0: the item count, weights, counts, avoid-list length, both bit sets, the avoid list.
    virtual AKRESULT fn_7100A61100(AK::IWriteBytes* in_pBytes, AkUInt16 in_uCount);
    // fn_7100A60C40: reads what fn_7100A61100 writes (AK_Fail for another item count); when the avoid list cannot be
    // read, the weights and count to play start over and the blocked bits are cleared.
    virtual AKRESULT fn_7100A61190(AK::IReadBytes* in_pBytes, AkUInt16 in_uCount);

    void fn_7100A60940(AkUInt16 in_uIndex);  // sets played bit in_uIndex
    bool fn_7100A60970(AkUInt16 in_uIndex);  // tests played bit in_uIndex
    void fn_7100A60990(AkUInt64 in_uCount);  // clears the played bits, keeps the count to play
    void fn_7100A609D0(AkUInt16 in_uIndex);  // sets blocked bit in_uIndex
    void fn_7100A60A00(AkUInt16 in_uIndex);  // clears blocked bit in_uIndex
    bool fn_7100A60A30(AkUInt16 in_uIndex);  // tests blocked bit in_uIndex
    AkUInt32 fn_7100A60A60();                // a random value below m_uRemainingWeight
    // Makes the two bit sets (one pool-0 block, cleared; AK_Fail without it) and reserves the avoid list for
    // in_uAvoidCount items, at most 4 (called after the constructor by fn_7100986E80 and the bank readers; inferred the
    // SDK's CAkRandomInfo::Init).
    AKRESULT fn_7100A602E0(AkUInt16 in_uAvoidCount);

    AkUInt32 m_uTotalWeight;                    // +0x8
    AkUInt32 m_uRemainingWeight;                // +0xC
    AkUInt16 m_uRemainingCount;                 // +0x10
    AkUInt16 m_uCount;                          // +0x12
    AkNodeOwnedArray<AkUInt16> m_avoidList;     // +0x18
    AkUInt8* m_pPlayedFlags;                    // +0x28
    AkUInt8* m_pBlockedFlags;                   // +0x30
};

// table 0x7100E5CE68 (0x10 bytes): sequence play-list state (inferred SDK CAkSequenceInfo: forward flag, last index
// -1). Slots 4..6 (fn_7100A610B0, fn_7100A61100, fn_7100A61190) are in unit_7100A610B0.
class TUnk_E5CE68 : public TUnk_PlaylistInfo {
public:
    TUnk_E5CE68();  // fn_7100A60FF0
    virtual ~TUnk_E5CE68();  // fn_7100A61020 (D0 fn_7100A61030)
    virtual void fn_7100A60260();
    virtual AkUInt32 fn_7100A60A50();
    virtual TUnk_PlaylistInfo* fn_7100A610B0(AkUInt16 in_uCount);
    virtual AKRESULT fn_7100A61100(AK::IWriteBytes* in_pBytes, AkUInt16 in_uCount);
    virtual AKRESULT fn_7100A61190(AK::IReadBytes* in_pBytes, AkUInt16 in_uCount);

    bool m_bForward;        // +0x8
    AkInt16 m_iLastIndex;   // +0xA
};

#endif
