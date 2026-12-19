#ifndef UNIT_7100A867D0_H
#define UNIT_7100A867D0_H

#include "AK/SoundEngine/Common/IAkPlugin.h"

// Wwise (Audiokinetic) code of unit_7100A867D0 with no symbols or RTTI; the names are not the original's.

template <typename T>
struct AkNodeArray;
struct TUnk_A13410;

// One entry of TUnk_A13410 (4 bytes): an id and a flag, applied through TUnk_E5A620::fn_7100A0FA00. Moved here from
// unit_7100A02D00.h: the node base's block (TUnk_NodeStateBlock, unit_7100A48490.h) holds an array of them too.
struct TUnk_A13410Entry {
    AkUInt16 m_id;  // +0x0
    bool m_bOn;     // +0x2 (the name is not the original's)
};

// The start TUnk_E5E320's two blocks share (TUnk_A13410 of TUnk_E5ABD0, TUnk_NodeStateBlock of TUnk_E54470): slots
// 19/20 give the block as this. Role name, not the original's.
class TUnk_E5E3D8;  // unit_7100A89490.h

// A position in a TUnk_E5E320's list of state group members (the SDK's AkListBareLight iterator role; the name is not
// the original's).
struct TUnk_E5E3D8Iterator {
    TUnk_E5E3D8* pItem;
    TUnk_E5E3D8* pPrevItem;
};

struct TUnk_TargetBlock {
    TUnk_TargetBlock() : m_pTarget(0) {}

    // +0x0: the first state group member (TUnk_E5E3D8) of the owner's list; tested before the entries are applied,
    // cleared before the block is given back (the name is not the original's).
    TUnk_E5E3D8* m_pTarget;
};

// The key slots 4, 5 and 7 of TUnk_E5E320 take by value (4 bytes; the entries' id is its low half, the overriders
// also read its low byte). Callers pass it through a copy in memory, so it is not trivially copyable. Role name, not
// the original's.
struct TUnk_StateKey {
    TUnk_StateKey(AkUInt32 in_value) : m_value(in_value) {}
    TUnk_StateKey(const TUnk_StateKey& in_other) : m_value(in_other.m_value) {}

    AkUInt16 Id() const { return m_value; }

    AkUInt32 m_value;
};

// An abstract interface (table lbl_7100E5E320: two destructors and 19 slots, 12 of them pure). TUnk_E54470 of
// unit_7100A48490.h (the node classes' base at +0x28) derives from it: its constructor runs this one's, its destructor
// ends in this one's, and fn_7100A87630 / fn_7100A87670 / fn_7100A87160 / fn_7100A87BA0 sit in its table. Its constructor
// fn_7100A86F40 sets the flag at +8; its destructor fn_7100A86F60 is out of line (the derived destructors call it).
// Pure slots are named after their first overrider (TUnk_E5ABD0 of unit_7100A02D00).
class TUnk_E5E320 {
public:
    TUnk_E5E320();           // fn_7100A86F40
    virtual ~TUnk_E5E320();  // fn_7100A86F60, D0 fn_7100A86F70
    virtual bool fn_7100A12E00() = 0;  // slot 2
    virtual void fn_7100A12E10() = 0;
    // Slots 4..7: whether a key (TUnk_StateKey) has an entry; slot 4 makes the key from a byte id, slot 5 asks only
    // while the block's target is set, slot 6 searches slot 9's entries, slot 7 forwards to slot 6 (lead: the SDK's
    // CAkStateAware::HasState family; inferred).
    virtual bool fn_7100A87630(AkUInt8 in_id);
    virtual bool fn_7100A87670(TUnk_StateKey in_key);
    virtual bool fn_7100A87700(AkUInt32 in_id);
    virtual bool fn_7100A876F0(TUnk_StateKey in_key);
    virtual void fn_7100A87160();
    virtual AkNodeArray<TUnk_A13410Entry>* fn_7100A12E20() = 0;
    virtual AkNodeArray<TUnk_A13410Entry>* fn_7100A12E40() = 0;
    virtual void fn_7100A135A0() = 0;
    // Slot 12: a state value changed (the key, the key's bits from 16 up, the state group, whether its transition
    // ended, the old and the new value); the state group members call it while the owner is enabled. Role unproven.
    virtual void fn_7100A13520(AkUInt32 in_key, AkUInt32 in_keyHigh, AkUInt32 in_groupID, bool in_bEnded,
                               AkReal32 in_fOld, AkReal32 in_fNew) = 0;
    virtual void fn_7100A135E0() = 0;
    virtual void fn_7100A87BA0();
    virtual void fn_7100A13480() = 0;
    // Slot 16: reads the state chunk at io_pData (a 7-bit-continued count, then the entries), advancing it; the
    // result is AK_Success or a failure (fn_7100A87D00; TUnk_E54470's override hands io_pData on and tests for 1).
    virtual AKRESULT fn_7100A87D00(AkUInt8*& io_pData);
    // Whether io_ids takes in_id's entry value (from the list slot 20 answers): false when in_id has no entry or its
    // value is already there; an entry value of 0 makes io_ids just {0} (unit_7100A867D0, not written; role from the
    // decompiled body).
    bool fn_7100A88260(AkUInt32 in_id, AkNodeArray<AkUInt32>& io_ids);
    virtual bool fn_7100A13410() = 0;
    virtual bool fn_7100A12E60() = 0;
    virtual TUnk_TargetBlock* fn_7100A12E70() = 0;
    virtual TUnk_TargetBlock* fn_7100A12E80() = 0;

    // Called by TUnk_E5ABD0's destructor while its block at +0x10 is still set (0x10C bytes; role unknown).
    void fn_7100A86F80();
    // Stops the transitions of every state group member (lead: FlushStateTransitions; the node's fn_7100A4BFC0 calls
    // it).
    void fn_7100A870A0();
    // Makes the member for a state group, registers it with the state manager (adding the group when the manager does
    // not know it) and inserts it at io_rIt; null when the block cannot be made or the registration fails.
    TUnk_E5E3D8* fn_7100A87780(AkUInt32 in_groupID, TUnk_E5E3D8Iterator& io_rIt);

    // Stores in_bFlag at +0x8 and runs slot 13. The state action (TUnk_E58948) passes whether its type is 0x1002
    // (lead, inferred: the SDK's UseState).
    void fn_7100A87CF0(bool in_bFlag);

    bool m_bEnabled;  // +0x8: 1 from the constructor (role unproven; the name is not the original's)
};

class TUnk_E61678;  // AK/SoundEngine/unit_7100B66060.h

// The media stream of a TUnk_E5E160 source (its +0x40, 0x58 bytes; role name after its first function, the
// release fn_7100A867D0; not the original's).
class TUnk_A867D0 {
public:
    void fn_7100A867D0();       // releases the stream (inferred Term)
    AKRESULT fn_7100A86BE0();   // AK_Success once the stream is ready (role unproven)
    bool fn_7100A86E50();  // the media must be relocated with the source (memory stream or state 1)
    AKRESULT fn_7100A86E70(AkUInt8* in_pNewMedia, AkUInt8* in_pOldMedia);  // relocates the media

    // The fields fn_7100A86BE0 reads and writes; they read like TUnk_E5F058's (unit_7100AA8E90.h) streaming fields.
    // The names are not the original's.
    TUnk_E61678* m_pStream;     // +0x0: an automatic stream
    // +0x8: copied into the stream's heuristics (+0x19) before a buffer is taken (role unproven; the name is not the
    // original's).
    AkUInt8 m_uPriority;
    AkUInt8 pad_9[0x7];
    // +0x10: media already in memory the stream starts with (prefetched; used while the state below is 1); moved with
    // the media by fn_7100A86E70 (role unproven; the name is not the original's).
    AkUInt8* m_pPrefetchMedia;
    // +0x18..+0x28: the read cursor in the stream's buffer, the bytes left there and the stream offset it reads at;
    // the PCM codec's slot 7 (fn_7100A85E30) moves all three past what it consumed (roles as TUnk_E5F058's
    // m_pReadCursor / m_uBytesLeft / m_uReadOffset; the names are not the original's).
    AkUInt8* m_pReadCursor;
    AkUInt32 m_uBytesLeft;
    AkUInt32 m_uPrefetchSize;  // +0x24: bytes at m_pPrefetchMedia (role unproven; the name is not the original's)
    AkUInt64 m_uReadOffset;
    AkUInt64 m_uBlockOffset;    // +0x30: stream offset of the block
    AkUInt64 m_uDataEndOffset;  // +0x38: the end of the data in the stream (role inferred)
    AkUInt8 pad_40[0x8];
    AkUInt64 m_uLoopEndOffset;  // +0x48
    AkUInt16 m_uStreamLoopCount;  // +0x50: the loop count when streaming started
    AkUInt8 m_bEndReached : 1;    // +0x52 bit 0: the data's end was read
    AkUInt8 m_bMemoryStream : 1;  // +0x52 bit 1 (TUnk_E5F058's m_bMemoryStream role)
    // +0x52 bit 2 (role unproven; tested and cleared where TUnk_E5F058 tests and clears m_bLooped)
    AkUInt8 m_bTwoBlocks : 1;
    // +0x52 bits 3..5: a state; the PCM codec's slot 7 turns 2 into 3 when the buffer is used up instead of releasing
    // it (role unproven; the name is not the original's).
    AkUInt8 m_uBufferState : 3;
    // +0x52 bits 6..7: 1 once the stream reads the memory it was given, 2 after (role unproven; the name is not the
    // original's).
    AkUInt8 m_uStreamState : 2;
    AkUInt8 pad_53[0x5];
};

#endif
