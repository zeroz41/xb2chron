#ifndef AKAUDIOLIB_COMMON_TUNK_E5B198_H
#define AKAUDIOLIB_COMMON_TUNK_E5B198_H

#include "unit_7100A48490.h"

// Wwise (Audiokinetic) 2024.1 node classes with no symbols or RTTI, named after their tables; their code is in unit
// AkAudiolib/Common/AkHashTable. The names are not the original's.

// table 0x7100E5B198 (constructor fn_7100A288B0, destructor fn_7100A28900, deleting destructor fn_7100A289A0); 0xF8
// bytes: a node with children adding no fields. The base of the random/sequence container (table lbl_7100E5CEB0,
// constructor fn_7100A61220) and of TUnk_E5B8A0 (it reads like the SDK's CAkContainerBase; inferred). Its base
// TUnk_975C60 fills the pure slots (the same functions TUnk_E58FB0's table holds); its own slot 91 is fn_7100A289E0.
class TUnk_E5B198 : public TUnk_975C60 {
public:
    TUnk_E5B198();           // fn_7100A288B0
    virtual ~TUnk_E5B198();  // fn_7100A28900

    AKRESULT fn_71009F7340(TUnk_A4BE10* child) override;  // slot 91: fn_7100A289E0
};

class TUnk_A06E20;  // unit_7100A06DD0.h
class TUnk_A39F00;  // unit_7100A06DD0.h
class TUnk_A06E20Ptr;  // unit_7100A06DD0.h
struct TUnk_A3A390Params;  // unit_7100A06DD0.h
struct TUnk_97A5F0Params;  // unit_71009743E0.h

// One entry of TUnk_E5B8A0's list (0x10 bytes): a list and the count of its references (a new entry starts at 0: the
// grow copy in fn_7100A3A720 zeroes it before the copy). Lead, inferred: the SDK's CAkMultiPlayNode ContParams; role
// names, not the original's.
struct TUnk_E5B8A0Item {
    TUnk_E5B8A0Item() : m_uRefCount(0) {}

    TUnk_A06E20* m_pList;    // +0x0: the key
    AkUInt32 m_uRefCount;    // +0x8
};

// TUnk_E5B8A0Item entries sorted by their list (inferred: the SDK's AkSortedKeyArray; the search halves an index
// range). Role name, not the original's.
struct TUnk_E5B8A0Items : public AkNodeArray<TUnk_E5B8A0Item> {
    // The entry of in_key (out_bFound true), else where it would go (out_bFound false).
    TUnk_E5B8A0Item* BinarySearch(TUnk_A06E20* in_key, bool& out_bFound) const {
        AkInt32 iBase = 0;
        AkUInt32 uNumToSearch = m_length;
        while (uNumToSearch > 0) {
            AkInt32 iPivot = iBase + (uNumToSearch >> 1);
            TUnk_A06E20* pivotKey = m_items[iPivot].m_pList;
            if (pivotKey == in_key) {
                out_bFound = true;
                return m_items + iPivot;
            }
            if (pivotKey < in_key) {
                iBase = iPivot + 1;
                uNumToSearch--;
            }
            uNumToSearch >>= 1;
        }
        out_bFound = false;
        return m_items + iBase;
    }
    TUnk_E5B8A0Item* Exists(TUnk_A06E20* in_key) const {
        bool bFound;
        TUnk_E5B8A0Item* pItem = BinarySearch(in_key, bFound);
        return bFound ? pItem : 0;
    }
    // The entry of in_key, a new one in its sorted place when there is none (out_bFound false); null when the array
    // cannot grow. Out of line (fn_7100A3A720); the insertion (AkNodeArray::Insert) too (fn_7100A3AA00), except into an
    // array with no block yet, which takes the inline AddLast (inferred: the SDK's AkSortedKeyArray::Set).
    TUnk_E5B8A0Item* Set(TUnk_A06E20* in_key, bool& out_bFound) {
        TUnk_E5B8A0Item* pItem = BinarySearch(in_key, out_bFound);
        if (!out_bFound) {
            if (pItem) {
                AkUInt32 uIdx = (AkUInt32)(pItem - m_items);
                pItem = Insert(uIdx);
            } else {
                pItem = AddLast();
            }
            if (pItem) {
                pItem->m_pList = in_key;
            }
        }
        return pItem;
    }
};

// table 0x7100E5B8A0 (constructor fn_7100A3A080, destructor fn_7100A3A0D0, deleting destructor fn_7100A3A160);
// 0x108 bytes. Adds an array at +0xF8 (its destructor empties it) and slot 92. The base of the switch container
// (TUnk_E5E418) and of table lbl_7100E5ACF8's class (constructor fn_7100A24200); it reads like the SDK's
// CAkMultiPlayNode (inferred).
class TUnk_E5B8A0 : public TUnk_E5B198 {
public:
    TUnk_E5B8A0();           // fn_7100A3A080
    virtual ~TUnk_E5B8A0();  // fn_7100A3A0D0
    virtual bool fn_7100A3A190();  // slot 92: false here
    // Drops one count of in_pList's entry in m_playbacks (a sorted search by the list); at the last count the list is
    // released (TUnk_A06E20::fn_7100A06E20) and the entry removed; AK_Success (lead, inferred: the SDK's
    // CAkMultiPlayNode::ContUnrefList).
    AKRESULT fn_7100A3A2C0(TUnk_A06E20* in_pList);
    // Counts in_pList in m_playbacks, with a reference on it at the first count (inline in fn_7100A39F00 and
    // fn_7100A3A390, defined in unit_7100A39CA0; lead, inferred: the SDK's CAkMultiPlayNode::ContRefList).
    void RefList(TUnk_A06E20* in_pList);
    // Drops one count of in_pList's entry like fn_7100A3A2C0; at the last count out_rList takes the list (with a
    // reference) unless slot 92 answers true, then the entry's reference is released and the entry removed (lead,
    // inferred: the SDK's CAkMultiPlayNode::ContGetList).
    void fn_7100A3A1A0(TUnk_A06E20* in_pList, TUnk_A06E20Ptr& out_rList);
    // Adds an item for this node to io_rContParams' list: the play's continuation list (made when it has none), the
    // node, in_rSafeList's list and the loop state of the play's first item (else no loop, count 1); counts the latter
    // list here. AK_InsufficientMemory (and io_rContParams' list let go) when out of memory (lead, inferred: the SDK's
    // CAkMultiPlayNode::AddMultiplayItem).
    AKRESULT fn_7100A3A390(TUnk_A3A390Params& io_rContParams, TUnk_97A5F0Params& in_rParams, TUnk_A39F00& in_rSafeList);

    TUnk_E5B8A0Items m_playbacks;  // +0xF8 (role unproven)
};

#endif
