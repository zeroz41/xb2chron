#ifndef UNIT_7100A5A300_H
#define UNIT_7100A5A300_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "AkAudiolib/Common/AkHashTable.h"
#include "unit_710096A780.h"
#include "unit_7100A48490.h"  // AkNodeArray
#include "AK/Tools/Common/AkLock.h"

// Wwise (Audiokinetic) 2024.1 code of unit_7100A5A300 with no symbols, no RTTI. The class and field names are not
// the original's.

class TUnk_9F3320;  // the bank manager (unit_71009CF7B0.h)

// An id pair a TUnk_A5B640Item lists (the owner's slot 1 releases each).
struct TUnk_A5B640Pair {
    AkUInt32 m_uFirst;   // +0x0
    AkUInt32 m_uSecond;  // +0x4
};

// The entries of TUnk_A5B150's first table (0x38 bytes, pool 0): two id arrays the owner releases and a third array
// fn_7100A5C020 empties. The names are not the original's.
struct TUnk_A5B640Item {
    ~TUnk_A5B640Item() {
        m_pairs.term();
        m_ids.term();
        m_others.term();
    }

    AkUInt32 m_uKey;                    // +0x0 (role unproven)
    AkUInt32 m_uCount;                  // +0x4: cleared when the table is emptied (role unproven)
    AkNodeArray<TUnk_A5B640Pair> m_pairs;  // +0x8
    AkNodeArray<AkUInt32> m_ids;        // +0x18
    AkNodeArray<AkUInt32> m_others;     // +0x28 (role unproven)
};

// The entries of TUnk_A5B150's second table (0x18 bytes, pool 0): an id array the owner releases.
struct TUnk_A5B540Item {
    ~TUnk_A5B540Item() { m_ids.term(); }

    AkUInt32 m_uKey;              // +0x0 (role unproven)
    AkUInt32 m_uCount;            // +0x4: cleared when the table is emptied (role unproven)
    AkNodeArray<AkUInt32> m_ids;  // +0x8
};

// The entries of TUnk_A5B150's third table (0x28 bytes, pool 0, 64-bit keys).
struct TUnk_A5B380Item {
    ~TUnk_A5B380Item() {
        m_first.term();
        m_second.term();
    }

    AkUInt64 m_key;                  // +0x0 (role unproven)
    AkNodeArray<AkUInt32> m_first;   // +0x8 (role unproven)
    AkNodeArray<AkUInt32> m_second;  // +0x18 (role unproven)
};

// TUnk_A5B150's first table (values: TUnk_A5B640Item*); fn_7100A5B7E0 deletes the entries and gives the block back.
struct TUnk_A5B640Table : AkHashTableBase<AkUInt32> {
    void fn_7100A5B7E0();
    TUnk_A5B640Item** items() { return reinterpret_cast<TUnk_A5B640Item**>(m_pValues); }
};

// TUnk_A5B150's second table (values: TUnk_A5B540Item*).
struct TUnk_A5B540Table : AkHashTableBase<AkUInt32> {
    TUnk_A5B540Item** items() { return reinterpret_cast<TUnk_A5B540Item**>(m_pValues); }
};

// TUnk_A5B150's third table (values: TUnk_A5B380Item*); fn_7100A5B460 deletes the entries and gives the block back.
struct TUnk_A5B380Table : AkHashTableBase<AkUInt64> {
    void fn_7100A5B460();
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
    // them on +0xE8 with a bank item's id list; the third argument is not read).
    void fn_7100A5BFC0(AkUInt32 in_uNumIDs, const AkUInt32* in_pIDs, const AkUInt8* in_pUnused);
    void fn_7100A5C9A0(AkUInt32 in_uNumIDs, const AkUInt32* in_pIDs, const AkUInt8* in_pUnused);
    void fn_7100A5BBC0(AkUInt32 in_uID);
    void fn_7100A5C4C0(AkUInt32 in_uID);
    // Empties an entry's third array (fn_7100A5B640 passes 1).
    void fn_7100A5C020(AkNodeArray<AkUInt32>* io_pArray, bool in_bFlag);

    TUnk_9F3320* m_pOwner;                     // +0x0
    bool m_bFlag;                              // +0x8 (the init settings' +0x10; role unproven)
    TUnk_A5B640Table m_table1;  // +0x10
    TUnk_A5B540Table m_table2;  // +0x38
    TUnk_A5B380Table m_table3;  // +0x60
};

// The 0x30-byte items of TUnk_1CA660 (fields not recovered).
struct TUnk_1CA660Item {
    AkUInt8 pad_0[0x30];
};

// The 0x18-byte entries of TUnk_1CA660's second array, looked up by a 32-bit id (fn_7100A5AC40 scans them for its
// argument; the other fields are not recovered). The names are not the original's.
struct TUnk_1CA660Entry {
    AkUInt32 m_uID;  // +0x0
    AkUInt8 pad_4[0x14];
};

// The object behind lbl_71011CA660 (0x48 bytes from pool 0x10; the sound engine's init fn_71009D1520 builds it inline
// and calls fn_7100A5A300, its term fn_71009D1AC0 calls fn_7100A5A500 and frees it): an array of 0x30-byte items,
// a lock, and the system tick of the last frame that had items (fn_7100A9DE40). The names are not the original's.
struct TUnk_BufferPosInfo;  // unit_7100ACC4D0.h

class TUnk_1CA660 {
public:
    // Set-up: reserves 8 items when it has fewer (52 when that fails; not written).
    AKRESULT fn_7100A5A300();
    // Term: gives both arrays' blocks back (the engine's term calls it before freeing the object).
    void fn_7100A5A500();
    // The TUnk_E5FD28 sources of a voice whose registered callbacks ask for the play position call these with the
    // voice's playing id and themselves (unit_7100ACC4D0): fn_7100A5A620 when they start, fn_7100A5A560 with the rate
    // when they pause (0) or resume, fn_7100A5A720 when they stop or end (inferred the SDK's position repository
    // AddSource / SetRate / RemoveSource; bodies not written).
    void fn_7100A5A620(AkUInt32 in_playingID, void* in_pCookie);
    void fn_7100A5A560(AkUInt32 in_playingID, void* in_pCookie, AkReal32 in_fRate);
    void fn_7100A5A720(AkUInt32 in_playingID, void* in_pCookie);
    // TUnk_E5E160's slot 7 hands it in_rPosInfo for its playing id under m_lock (callers fn_7100A85010,
    // fn_7100A85410; inferred the SDK's UpdatePosition; body not written).
    void fn_7100A5A800(AkUInt32 in_playingID, const TUnk_BufferPosInfo& in_rPosInfo, void* in_pCookie);

    AkNodeArray<TUnk_1CA660Item> m_items;     // +0x0
    AkNodeArray<TUnk_1CA660Entry> m_entries;  // +0x10 (the name is not the original's)
    CAkLock m_lock;                        // +0x20
    // +0x40: nn::os::GetSystemTick() when a frame starts with items (role inferred; the name is not the original's)
    AkInt64 m_iFrameTick;
};

#endif
