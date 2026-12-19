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
    TUnk_E5CDA0() : m_uKey(0) {}
    TUnk_E5CDA0(AkUInt32 in_uKey) : m_uKey(in_uKey) {}
    virtual ~TUnk_E5CDA0() {}

    bool operator==(const TUnk_E5CDA0& in_rOther) const { return m_uKey == in_rOther.m_uKey; }
    bool operator<(const TUnk_E5CDA0& in_rOther) const { return m_uKey < in_rOther.m_uKey; }

    AkUInt32 m_uKey;  // +0x8
};

// table 0x7100E5CDC0 (0x18 bytes): a two-key lookup key made on the stack (fn_7100A5E780) for the table of
// TUnk_E5CDE0 entries; inline virtuals: D2 fn_7100A5EFE0, D0 fn_7100A5F200. The first two keys are a game-sync group
// type and id (fn_7100A5E780 makes the bank manager's 64-bit key (type << 32) | id from them, as
// TUnk_A5B150::fn_7100A5CA00 does); the type compares signed. Role names, not the original's.
class TUnk_E5CDC0 {
public:
    // A new entry's key before its own is copied in (fn_7100A5EDC0 stores 1, 0, 0).
    TUnk_E5CDC0() : m_iGroupType(1), m_uGroupID(0), m_uValue(0) {}
    TUnk_E5CDC0(AkInt32 in_iGroupType, AkUInt32 in_uGroupID, AkUInt32 in_uValue)
        : m_iGroupType(in_iGroupType), m_uGroupID(in_uGroupID), m_uValue(in_uValue) {}
    virtual ~TUnk_E5CDC0() {}

    bool operator==(const TUnk_E5CDC0& in_rOther) const {
        return m_iGroupType == in_rOther.m_iGroupType && m_uGroupID == in_rOther.m_uGroupID &&
               m_uValue == in_rOther.m_uValue;
    }
    bool operator<(const TUnk_E5CDC0& in_rOther) const {
        if (m_iGroupType != in_rOther.m_iGroupType) {
            return m_iGroupType < in_rOther.m_iGroupType;
        }
        if (m_uGroupID != in_rOther.m_uGroupID) {
            return m_uGroupID < in_rOther.m_uGroupID;
        }
        return m_uValue < in_rOther.m_uValue;
    }

    AkInt32 m_iGroupType;  // +0x8
    AkUInt32 m_uGroupID;   // +0xC
    AkUInt32 m_uValue;     // +0x10: the walker's m_uKey
};

// A table of pool-0 entries kept sorted by their key (T derives from T_KEY), terms itself when destroyed. Named after
// its find-or-insert fn_7100A5EDC0; the name is not the original's.
template <typename T, typename T_KEY>
struct TUnk_A5EDC0Table : AkNodeOwnedArray<T*> {
    // The entry with in_key (*out_pbFound true), else a new one inserted in its place: null when it cannot be made
    // or inserted. Out of line in unit_7100A5D500: fn_7100A5EDC0 for the TUnk_E5CDE0 entries, fn_7100A5F000 for the
    // TUnk_E5CE00 ones (one template; named after the first).
    T* fn_7100A5EDC0(const T_KEY& in_key, bool* out_pbFound);
};

class TUnk_E5CE00;

// table 0x7100E5CDE0 (0x28 bytes): an entry of a sorted table keyed like TUnk_E5CDC0 (made by fn_7100A5EDC0) holding
// a table of TUnk_E5CE00 entries. D2 fn_7100A5FD20 (out of line: the table is local), D0 fn_7100A5FD70.
class TUnk_E5CDE0 : public TUnk_E5CDC0 {
public:
    // Inline: the D0 fn_7100A5FD70 has the D2's body inlined (an out-of-line D2 would be called through the D1 alias).
    virtual ~TUnk_E5CDE0() {}

    TUnk_A5EDC0Table<TUnk_E5CE00, TUnk_E5CDA0> m_children;  // +0x18
};

// table 0x7100E5CE00 (0x40 bytes, pool 0): an entry of a sorted table keyed like TUnk_E5CDA0 (made by
// fn_7100A5F000) holding a table of TUnk_E5CDE0 entries and two more tables. Inline virtuals: D2 fn_7100A5FFC0
// (empties m_children first, then the members), D0 fn_7100A60060.
class TUnk_E5CE00 : public TUnk_E5CDA0 {
public:
    virtual ~TUnk_E5CE00() { m_children.term(); }

    TUnk_A5EDC0Table<TUnk_E5CDE0, TUnk_E5CDC0> m_children;  // +0x10
    AkNodeOwnedArray<void*> m_listB;            // +0x20 (item type unknown)
    AkNodeOwnedArray<void*> m_listC;            // +0x30 (item type unknown)
};

// The walkers' owner: the bank manager's game-sync member (TUnk_A5B150, unit_7100A5A300.h): its fn_7100A5B9A0 /
// fn_7100A5C360 make a walker with `this` (slot 6 reads its m_bFlag at +0x8, fn_7100A5E780 its m_table3 at +0x60).
class TUnk_A5B150;
// The tree level a walker made by fn_7100A5B9A0 starts from: the entry of the owner's first table it found
// (TUnk_A5B640Item, unit_7100A5A300.h; its m_others at +0x28 is a table of TUnk_E5CDE0 entries). The one fn_7100A5C360
// passes is not declared further yet (name a placeholder).
struct TUnk_A5B640Item;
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

// What the node root's slots 41 and 42 and TUnk_A0B2C0::fn_7100A0C220 take: the walker's slots 0..6 (TUnk_E5CD48 is
// the one known implementation; no table of its own). The overrides of slot 42 call its slots through the table
// (blr, no direct call to TUnk_E5CD48's), so the parameter is not the final class. Named after that class; the name
// is not the original's.
class TUnk_E5CD48Visitor {
public:
    virtual void fn_7100A5E8C0() = 0;
    virtual AKRESULT fn_7100A5ECE0(AkUInt32 in_uArg) = 0;
    virtual AKRESULT fn_7100A5E250(TUnk_A4BE10* in_pNode) = 0;
    virtual AKRESULT fn_7100A5E290(TUnk_A4BE10* in_pNode) = 0;
    virtual AKRESULT fn_7100A5E2E0(AkUInt32 in_id) = 0;
    virtual AKRESULT fn_7100A5E460(AkInt32 in_iGroupType, AkUInt32 in_uGroupID, AkUInt32 in_uKey, AkUInt32 in_uNodeID) = 0;
    virtual bool fn_7100A5F1E0() = 0;
};

// table 0x7100E5CD48 (0x70 bytes): a walker over the TUnk_E5CDE0 / TUnk_E5CE00 tree (made on the stack by its
// three users: one constructor per starting level). Slots 0..6, then the destructor (slot 7 fn_7100A5D950, D0
// fn_7100A5D9D0). Field names are roles.
class TUnk_E5CD48 final : public TUnk_E5CD48Visitor {  // final: its destructor stores no table pointer
public:
    TUnk_E5CD48(TUnk_A5B150* in_pOwner, TUnk_A5B640Item* in_pRoot, void* in_pCookie);  // fn_7100A5D8C0
    TUnk_E5CD48(TUnk_A5B150* in_pOwner, TUnk_A5C360Root* in_pRoot, void* in_pCookie);  // fn_7100A5D8F0
    TUnk_E5CD48(TUnk_A5B150* in_pOwner, TUnk_E5CDE0* in_pEntry, void* in_pCookie);     // fn_7100A5D920
    void fn_7100A5E8C0() override;
    // Slot 1: pushes {in_uArg, m_uKey, m_pEntry, m_pChild} on m_path (AK_Fail without an entry and a child,
    // AK_InsufficientMemory when it cannot grow: its GrowArray is out of line, fn_7100A5F960).
    AKRESULT fn_7100A5ECE0(AkUInt32 in_uArg) override;
    // Slot 2: fn_7100A5DD10 on in_pNode without bit 0 of m_uFlags (the parents are not walked).
    AKRESULT fn_7100A5E250(TUnk_A4BE10* in_pNode) override;
    // Slot 3: AK_Success unless bit 2 of m_uFlags is set; then fn_7100A5DD10 on in_pNode with m_uFlags 3 (parents
    // and slot 42).
    AKRESULT fn_7100A5E290(TUnk_A4BE10* in_pNode) override;
    // Slot 4: slot 2 on the node of id in_id (the engine index's node entry; AK_IDNotFound without one).
    AKRESULT fn_7100A5E2E0(AkUInt32 in_id) override;
    // Slot 5: fn_7100A5E780(in_iGroupType, in_uGroupID) first, then works on the node in_uNodeID under in_uKey (0x320
    // bytes, not written). TUnk_E55600's slots 42/43 pass their first argument's type != 2, its group, then a key and
    // node of its tree's one level (w1..w4 at their calls; AK_Success = go on).
    AKRESULT fn_7100A5E460(AkInt32 in_iGroupType, AkUInt32 in_uGroupID, AkUInt32 in_uKey, AkUInt32 in_uNodeID) override;
    bool fn_7100A5F1E0() override;  // the owner's flag at +0x8
    virtual ~TUnk_E5CD48();

    // Visits in_pNode: its slot 41 with the walker and m_uKey set to the node's key; on AK_Success, with bit 0 of
    // m_uFlags, the parent (slot 8) the same way without bit 1, then, with bit 1, the node's slot 42 without bit 0.
    // m_uKey and m_uFlags are put back before it returns the last answer (role from the body).
    AKRESULT fn_7100A5DD10(TUnk_A4BE10* in_pNode);
    // Called by fn_7100A5D0A0 (walker made on an entry): m_uFlags 14, m_uKey the entry's value (AK_Fail when 0),
    // m_pChild the entry's child of in_uKey (made when missing; AK_InsufficientMemory when it cannot be), then, under
    // the engine's lock, slot 43 of the node of id in_id with this walker and in_uKey (AK_IDNotFound without one).
    AKRESULT fn_7100A5DE00(AkUInt32 in_uKey, AkUInt32 in_id);
    // Slot 5's step (fn_7100A5E780): makes m_pEntry the entry of {in_iGroupType, in_uGroupID, m_uKey} in the current
    // level's table (m_pChild's, else m_pRoot's): AK_Success when it was there; a new one is also listed with m_pRoot
    // in the owner's third table under (type << 32) | id (AK_Fail when that list had it already).
    // AK_Fail without a level or key, AK_InsufficientMemory when something cannot be made.
    AKRESULT fn_7100A5E780(AkInt32 in_iGroupType, AkUInt32 in_uGroupID);

    TUnk_A5B150* m_pOwner;           // +0x8
    TUnk_A5B640Item* m_pRoot;        // +0x10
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
