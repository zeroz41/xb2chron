#ifndef UNIT_7100A5A300_H
#define UNIT_7100A5A300_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "AkAudiolib/Common/AkHashTable.h"
#include "unit_710096A780.h"
#include "unit_7100A48490.h"  // AkNodeArray
#include "AK/Tools/Common/AkLock.h"
#include "AkAudiolib/Common/AkKeyArray.h"  // AkStateMap
#include "unit_7100A5D500.h"  // TUnk_A5EDC0Table, TUnk_E5CDE0

// Wwise (Audiokinetic) 2024.1 code of unit_7100A5A300 with no symbols, no RTTI. The class and field names are not
// the original's.

class TUnk_9F3320;  // the bank manager (unit_71009CF7B0.h)
class TUnk_E5FD28;  // the source node (unit_7100ACC4D0.h)

// An id pair a TUnk_A5B640Item lists (the owner's slot 1 releases each).
struct TUnk_A5B640Pair {
    AkUInt32 m_uFirst;   // +0x0
    AkUInt32 m_uSecond;  // +0x4
};

// The entries of TUnk_A5B150's first table (0x38 bytes, pool 0): two id arrays the owner releases and a table of
// TUnk_E5CDE0 entries fn_7100A5C020 empties (the root level of the walkers fn_7100A5B9A0 makes). The names are not
// the original's.
struct TUnk_A5B640Item {
    // m_others terms itself after these.
    ~TUnk_A5B640Item() {
        m_pairs.term();
        m_ids.term();
    }

    AkUInt32 m_uKey;                    // +0x0 (role unproven)
    AkUInt32 m_uCount;                  // +0x4: cleared when the table is emptied (role unproven)
    AkNodeArray<TUnk_A5B640Pair> m_pairs;  // +0x8
    AkNodeArray<AkUInt32> m_ids;        // +0x18
    TUnk_A5EDC0Table<TUnk_E5CDE0, TUnk_E5CDC0> m_others;  // +0x28: the walkers' root table (role name)
};

// The entries of TUnk_A5B150's second table (0x18 bytes, pool 0): an id array the owner releases.
struct TUnk_A5B540Item {
    ~TUnk_A5B540Item() { m_ids.term(); }

    AkUInt32 m_uKey;              // +0x0 (role unproven)
    AkUInt32 m_uCount;            // +0x4: cleared when the table is emptied (role unproven)
    AkNodeArray<AkUInt32> m_ids;  // +0x8
};

// An item of TUnk_A5B380Item::m_second (0x10 bytes): a TUnk_E5CDE0 entry and the root it was made under
// (fn_7100A5E780 sets m_pRoot when fn_7100A5D640 adds the item). Role names, not the original's.
struct TUnk_A5D640Item {
    TUnk_A5D640Item() : m_pEntry(0), m_pRoot(0) {}

    TUnk_E5CDE0* m_pEntry;      // +0x0: the key
    TUnk_A5B640Item* m_pRoot;   // +0x8
};

// TUnk_A5B380Item::m_second: the items sorted by entry pointer (role name, not the original's).
struct TUnk_A5D640List : AkNodeArray<TUnk_A5D640Item> {
    // The item of in_pEntry (out_bFound set), else where it would go; the pivot kept as an index (as
    // AkNodeSortedKeyArray::BinarySearchSet, unit_7100A61E00.h; role name, not the original's).
    TUnk_A5D640Item* BinarySearch(TUnk_E5CDE0* in_pEntry, bool& out_bFound) {
        AkUInt32 uNumToSearch = m_length;
        AkInt32 iBase = 0;
        AkInt32 iPivot = 0;
        while (uNumToSearch > 0) {
            iPivot = iBase + (uNumToSearch >> 1);
            TUnk_E5CDE0* pPivotEntry = m_items[iPivot].m_pEntry;
            if (pPivotEntry == in_pEntry) {
                out_bFound = true;
                return m_items + iPivot;
            }
            if (pPivotEntry < in_pEntry) {
                iBase = iPivot + 1;
                uNumToSearch--;
            }
            uNumToSearch >>= 1;
        }
        out_bFound = false;
        return m_items + iBase;
    }
    // The item of in_pEntry (*out_pbFound true), else a new one inserted in its place (null when the array cannot
    // grow; unit_7100A5D500, inferred the SDK's AkSortedKeyArray::Set).
    TUnk_A5D640Item* fn_7100A5D640(TUnk_E5CDE0* in_pEntry, bool* out_pbFound);
};

// The entries of TUnk_A5B150's third table (0x28 bytes, pool 0, 64-bit keys).
struct TUnk_A5B380Item {
    ~TUnk_A5B380Item() {
        m_first.term();
        m_second.term();
    }

    AkUInt64 m_key;                  // +0x0 (role unproven)
    AkNodeArray<AkUInt32> m_first;   // +0x8 (role unproven)
    TUnk_A5D640List m_second;       // +0x18: the TUnk_E5CDE0 entries listed under the key
};

// TUnk_A5B150's first table (values: TUnk_A5B640Item*); fn_7100A5B7E0 deletes the entries and gives the block back.
struct TUnk_A5B640Table : AkHashTableBase<AkUInt32> {
    void fn_7100A5B7E0();
    TUnk_A5B640Item** items() { return reinterpret_cast<TUnk_A5B640Item**>(m_pValues); }
};

// TUnk_A5B150's second table (values: TUnk_A5B540Item*).
struct TUnk_A5B540Table : AkHashTableBase<AkUInt32> {
    TUnk_A5B540Item** items() { return reinterpret_cast<TUnk_A5B540Item**>(m_pValues); }
    // Removes in_key's entry and deletes it (caller TUnk_A5B150::fn_7100A5C4C0 once an entry's count drops to 0).
    void fn_7100A5C720(const AkUInt32& in_key);
};

// TUnk_A5B150's third table (values: TUnk_A5B380Item*); fn_7100A5B460 deletes the entries and gives the block back.
struct TUnk_A5B380Table : AkHashTableBase<AkUInt64> {
    void fn_7100A5B460();
    // The entry of in_key, made (pool 0) when there is none; null when it cannot be (callers fn_7100A5CA00,
    // fn_7100A5D240, TUnk_E5CD48::fn_7100A5E780 pass the key (group type << 32) | group id).
    TUnk_A5B380Item* fn_7100A5CB20(const AkUInt64& in_key);
    TUnk_A5B380Item** items() { return reinterpret_cast<TUnk_A5B380Item**>(m_pValues); }
};

// The bank manager's member at +0xE8 (0x88 bytes; constructor fn_7100A5B150, destructor fn_7100A5B190): three hash
// tables of pool-0 entries keyed by ids whose ids it hands back to the bank manager (slots 1 and 3) when emptied; set
// up with the bank manager and the init settings' flag at +0x10. Inferred: the SDK bank manager's game-sync
// preparation bookkeeping; the names are not the original's.
class TUnk_A5B150 {
public:
    TUnk_A5B150();
    ~TUnk_A5B150();

    // Set-up (AK_Success, else the first failing table's result).
    AKRESULT fn_7100A5B1F0(TUnk_9F3320* in_pOwner, bool in_bFlag);
    // Tear-down: empties the tables and gives their blocks back.
    void fn_7100A5B1C0();
    void fn_7100A5B2A0();
    void fn_7100A5B380();
    void fn_7100A5B540();
    void fn_7100A5B640();
    // Runs fn_7100A5BBC0 / fn_7100A5C4C0 on each id of a list (the bank manager's fn_71009ECA40 / fn_71009ECC40 call
    // them on +0xE8 with a bank item's id list and its callback as cookie, like the prepare side; the cookie is not
    // read).
    void fn_7100A5BFC0(AkUInt32 in_uNumIDs, const AkUInt32* in_pIDs, void* in_pCookie);
    void fn_7100A5C9A0(AkUInt32 in_uNumIDs, const AkUInt32* in_pIDs, void* in_pCookie);
    // Runs fn_7100A5B9A0 / fn_7100A5C360 on each id of a list (callers fn_71009EC940 / fn_71009ECB40); on the first
    // failure the ids before it are undone (fn_7100A5BFC0 / fn_7100A5C9A0) and the failure returned; AK_InvalidParameter
    // for an empty list. in_pCookie goes on to TUnk_E5CD48's constructor.
    AKRESULT fn_7100A5B8E0(AkUInt32 in_uNumIDs, const AkUInt32* in_pIDs, void* in_pCookie);
    AKRESULT fn_7100A5C2A0(AkUInt32 in_uNumIDs, const AkUInt32* in_pIDs, void* in_pCookie);
    // The game-sync commands of the bank manager (fn_71009ECD40 / fn_71009ECE40): a group type and id, then an id
    // list, and the command's callback as cookie (unit_7100A5A300, not written; roles inferred from the callers).
    AKRESULT fn_7100A5CA00(AkUInt32 in_eGroupType, AkUInt32 in_uGroupID, AkUInt32 in_uNumIDs, const AkUInt32* in_pIDs,
                           void* in_pCookie);
    void fn_7100A5D240(AkUInt32 in_eGroupType, AkUInt32 in_uGroupID, AkUInt32 in_uNumIDs, const AkUInt32* in_pIDs,
                       void* in_pCookie);
    AKRESULT fn_7100A5B9A0(AkUInt32 in_uID, void* in_pCookie);
    AKRESULT fn_7100A5C360(AkUInt32 in_uID, void* in_pCookie);
    void fn_7100A5BBC0(AkUInt32 in_uID);
    void fn_7100A5C4C0(AkUInt32 in_uID);
    // Empties an entry's third array (fn_7100A5B640 passes 1).
    void fn_7100A5C020(TUnk_A5EDC0Table<TUnk_E5CDE0, TUnk_E5CDC0>* io_pArray, bool in_bFlag);

    // Lists in_pEntry, made under in_pRoot, in the third table under the group key (AK_Fail when it is listed
    // already). Role name, not the original's (inlined into TUnk_E5CD48::fn_7100A5E780).
    AKRESULT AddGroupEntry(AkInt32 in_iGroupType, AkUInt32 in_uGroupID, TUnk_E5CDE0* in_pEntry,
                           TUnk_A5B640Item* in_pRoot) {
        AkUInt64 groupKey = ((AkUInt64)in_iGroupType << 32) | in_uGroupID;
        TUnk_A5B380Item* pGroup = m_table3.fn_7100A5CB20(groupKey);
        if (!pGroup) {
            return AK_InsufficientMemory;
        }
        bool bListed;
        TUnk_A5D640Item* pItem = pGroup->m_second.fn_7100A5D640(in_pEntry, &bListed);
        if (!pItem) {
            return AK_InsufficientMemory;
        }
        if (bListed) {
            return AK_Fail;
        }
        pItem->m_pRoot = in_pRoot;
        return AK_Success;
    }

    TUnk_9F3320* m_pOwner;                     // +0x0
    bool m_bFlag;                              // +0x8 (the init settings' +0x10; role unproven)
    TUnk_A5B640Table m_table1;  // +0x10
    TUnk_A5B540Table m_table2;  // +0x38
    TUnk_A5B380Table m_table3;  // +0x60
};

// Position information of a pipeline buffer (inferred Wwise AkBufferPosInformation; the names are not the
// original's).
struct TUnk_BufferPosInfo {
    AkUInt32 m_uStartPos;
    AkReal32 m_fLastRate;
    AkUInt32 m_uFileEnd;
    AkUInt32 m_uSampleRate;

    // The unknown position (inferred SDK AkBufferPosInformation::Clear: TUnk_1CA660's entries are built with it).
    void Clear() {
        m_uStartPos = 0xFFFFFFFF;
        m_fLastRate = 1.0f;
        m_uFileEnd = 0xFFFFFFFF;
        m_uSampleRate = 1;
    }
};

// The key of TUnk_1CA660's sources: a playing id and the source that reports for it (inferred the SDK position
// repository's key; the names are not the original's).
struct TUnk_1CA660Key {
    AkUInt32 m_playingID;     // +0x0
    TUnk_E5FD28* m_pSource;   // +0x8: the node that reports (fn_7100A5A980 reads its voice)

    bool operator==(const TUnk_1CA660Key& in_rOther) const {
        return m_playingID == in_rOther.m_playingID && m_pSource == in_rOther.m_pSource;
    }
};

// What TUnk_1CA660 keeps per source (0x20 bytes after the key; built with the position cleared): the frame tick of
// the last update, the source's position information and the audio manager's buffer tick then. Inferred the SDK's
// AkPositionInfo; the names are not the original's.
struct TUnk_1CA660Item {
    TUnk_1CA660Item() { m_bufferPosInfo.Clear(); }

    AkInt64 m_iTimeUpdated;               // +0x0 (the owner's m_iFrameTick)
    TUnk_BufferPosInfo m_bufferPosInfo;   // +0x8
    AkUInt32 m_uBufferTick;               // +0x18 (g_pAudioMgr's buffer tick)
};

// One source's position as fn_7100A5A980 reports it (0x14 bytes; inferred the SDK's AkSourcePosition; the names
// are not the original's).
struct TUnk_A5A980Position {
    AkUInt32 m_audioNodeID;       // +0x0: the voice's fn_71009FAC30
    AkUInt32 m_mediaID;           // +0x4: the voice's source id
    AkUInt32 m_msTime;            // +0x8: the position in ms, at most the end's
    AkUInt32 m_samplePosition;    // +0xC: the start position the source reported
    AkUInt32 m_updateBufferTick;  // +0x10: g_pAudioMgr's buffer tick
};

// The 8 bytes fn_7100A5AC40 records per playing id: a position it keeps the smallest of, and a kind (2: ignored
// when one is there; 1: kept once set). Roles unproven; the names are not the original's.
struct TUnk_1CA660Params {
    AkInt32 m_iPosition;  // +0x0
    AkUInt32 m_uKind;     // +0x4
};

// The values of TUnk_1CA660's second array (keyed by a 32-bit id): the caller's cookie and its record. The names
// are not the original's.
struct TUnk_1CA660Record {
    void* m_pCookie;               // +0x0
    TUnk_1CA660Params m_params;    // +0x8
};

// The object behind lbl_71011CA660 (0x48 bytes from pool 0x10; the sound engine's init fn_71009D1520 builds it inline
// and calls fn_7100A5A300, its term fn_71009D1AC0 calls fn_7100A5A500 and frees it): the sources' positions keyed by
// playing id and source, a lock, and the system tick of the last frame that had items (fn_7100A9DE40). Inferred the
// SDK's CAkPositionRepository; the names are not the original's.
class TUnk_1CA660 {
public:
    // Set-up: reserves 8 items when it has fewer (52 when that fails).
    AKRESULT fn_7100A5A300();
    // Term: gives both arrays' blocks back (the engine's term calls it before freeing the object).
    void fn_7100A5A500();
    // The TUnk_E5FD28 sources of a voice whose registered callbacks ask for the play position call these with the
    // voice's playing id and themselves (unit_7100ACC4D0): fn_7100A5A620 when they start, fn_7100A5A560 with the rate
    // when they pause (0) or resume, fn_7100A5A720 when they stop or end (inferred the SDK's position repository
    // AddSource / SetRate / RemoveSource).
    void fn_7100A5A620(AkUInt32 in_playingID, TUnk_E5FD28* in_pSource);
    void fn_7100A5A560(AkUInt32 in_playingID, TUnk_E5FD28* in_pSource, AkReal32 in_fRate);
    void fn_7100A5A720(AkUInt32 in_playingID, TUnk_E5FD28* in_pSource);
    // TUnk_E5E160's slot 7 hands it in_rPosInfo for its playing id under m_lock (callers fn_7100A85010,
    // fn_7100A85410; inferred the SDK's UpdatePosition).
    void fn_7100A5A800(AkUInt32 in_playingID, const TUnk_BufferPosInfo& in_rPosInfo, TUnk_E5FD28* in_pSource);
    // The positions of in_playingID's sources (at most *io_pcPositions, all when it is 0; only counted then), their
    // count back in *io_pcPositions; AK_PlayingIDNotFound when there is none (caller fn_71009D3210 asks for one;
    // inferred the SDK's GetCurrPositions).
    AKRESULT fn_7100A5A980(AkUInt32 in_playingID, TUnk_A5A980Position* out_pPositions, AkUInt32* io_pcPositions,
                           bool in_bExtrapolate);
    // Records in_rParams for in_uID and in_pCookie under m_lock (callers TUnk_E5F058::fn_7100992BB0 / fn_7100AAE5B0,
    // TUnk_E5E160::fn_7100A84890, fn_71009928A0): a record of another cookie only takes the smaller position and the
    // kind unless the new kind is 2.
    void fn_7100A5AC40(AkUInt32 in_uID, void* in_pCookie, const TUnk_1CA660Params& in_rParams);
    // Drops in_uID's record under m_lock (caller TUnk_A56450::fn_7100A56B20).
    void fn_7100A5AB80(AkUInt32 in_uID);

    AkStateMap<TUnk_1CA660Key, TUnk_1CA660Item> m_items;  // +0x0 (growth out of line: fn_7100A5ADC0)
    AkStateMap<AkUInt32, TUnk_1CA660Record> m_entries;    // +0x10 (growth out of line: fn_7100A5AFC0; the name is not the original's)
    CAkLock m_lock;                        // +0x20
    // +0x40: nn::os::GetSystemTick() when a frame starts with items (role inferred; the name is not the original's)
    AkInt64 m_iFrameTick;
};

#endif
