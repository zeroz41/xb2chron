#ifndef UNIT_7100979E10_H
#define UNIT_7100979E10_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "unit_710096A780.h"
#include "unit_71009F6DB0.h"
#include "unit_7100A48490.h"
#include "unit_71009743E0.h"
#include "unit_7100A5D500.h"
#include "unit_7100A54B80.h"
#include "unit_710096F2D0.h"  // the music renderer calls of RendererAction
#include "AkAudiolib/Common/AkKeyArray.h"  // AkStateMap

// Wwise (Audiokinetic) sound-engine node classes with no symbols, RTTI or donor (neither Switch 1 nor the 2.0.0
// dump holds them). The classes are known by their tables only (TUnk_<table>, or TUnk_<constructor> where no table
// of the class itself is seen). Lead (inferred, not applied): the interactive-music library; the three node classes
// report 11, 10 and 12 from their second type slot, the bank (HIRC) type ids of the music track, segment and switch.


// An entry of TUnk_E54108's list at +0x110: 0x18 bytes; fn_7100974600 looks the id at +4 up in the node index
// (lbl_71011CA610). Role names, not the original's.
struct AkNodeListEntry {
    AkUInt32 m_uKey;
    AkUInt32 m_uNodeId;
    AkUInt8 pad_8[0x8];
    // +0x10/+0x14: what TUnk_971F40::fn_7100972DB0 copies into its kept record: a time in milliseconds (made samples)
    // and a count tested against 0 (inferred: the SDK's AkMusicStinger DontRepeatTime / numSegmentLookAhead; role
    // names, not the original's).
    AkInt32 m_iDontRepeatTime;
    AkUInt32 m_uNumSegmentLookAhead;
};

// TUnk_E54108's list at +0x110 (0x10 bytes; it and its items are given back to pool 2); fn_7100975980 fills one
// with the nodes' lists (inferred: the SDK's CAkStingers::StingerArray). Role names, not the original's.
struct AkNodeEntryList {
    AkNodeEntryList() : m_items(0), m_length(0), m_reserved(0) {}

    AkNodeListEntry* m_items;
    AkUInt32 m_length;
    AkUInt32 m_reserved;

    void term() {
        if (m_items) {
            m_length = 0;
            fn_710096C3B0(2, m_items);
            m_items = 0;
            m_reserved = 0;
        }
    }
    // Grows the reserve by in_uGrowBy items (the SDK's AkArray::GrowArray role: reallocates a block it has, else
    // allocates one and moves the items over); pool 2.
    bool GrowArray(AkUInt32 in_uGrowBy) {
        AkUInt32 uNewReserve = m_reserved + in_uGrowBy;
        size_t cbNewSize = sizeof(AkNodeListEntry) * uNewReserve;
        AkNodeListEntry* pNewItems;
        if (m_items) {
            pNewItems = static_cast<AkNodeListEntry*>(fn_710096C390(2, m_items, cbNewSize));
            if (!pNewItems) {
                return false;
            }
        } else {
            AkUInt32 cItems = m_length;
            pNewItems = static_cast<AkNodeListEntry*>(fn_710096C370(2, cbNewSize));
            if (!pNewItems) {
                return false;
            }
            if (m_items && m_items != pNewItems) {
                for (size_t i = 0; i < cItems; ++i) {
                    AkPlacementNew(pNewItems + i) AkNodeListEntry;
                    pNewItems[i] = m_items[i];
                }
                fn_710096C3B0(2, m_items);
            }
        }
        m_items = pNewItems;
        m_reserved = uNewReserve;
        return true;
    }
    // By half the reserve, at least one item (out of line: fn_7100977F20).
    bool GrowArray() { return GrowArray(m_reserved == 0 ? 1 : m_reserved + (m_reserved >> 1)); }
    // Room for in_uReserve items (the SDK's AkArray::Reserve role).
    AKRESULT Reserve(AkUInt32 in_uReserve) {
        if (in_uReserve <= m_reserved) {
            return AK_Success;
        }
        if (!GrowArray(in_uReserve - m_reserved)) {
            return AK_InsufficientMemory;
        }
        return AK_Success;
    }
    // Appends a copy of in_rItem, null when the list cannot grow (the SDK's AkArray::AddLast role).
    AkNodeListEntry* AddLast(const AkNodeListEntry& in_rItem) {
        AkUInt32 cItems = m_length;
        if (cItems >= m_reserved && !GrowArray()) {
            return 0;
        }
        if (cItems < m_reserved) {
            AkNodeListEntry* pEnd = m_items + m_length++;
            if (pEnd) {
                *pEnd = in_rItem;
            }
            return pEnd;
        }
        return 0;
    }
};

// A music node's timing (0x14 bytes at +0xF8 of TUnk_E54108): a tempo (beats per minute), then the beat and bar
// lengths fn_7100974800 computes in samples (240 * sample rate / (tempo * beat value), times the beats per bar) and two
// millisecond values in samples (the chain item reports them as grid length and offset). Role names, not the original's.
struct TUnk_NodeTiming {
    TUnk_NodeTiming() : m_fTempo(0), m_uBeatSamples(0), m_uBarSamples(0), m_uGridSamples(0), m_uGridOffsetSamples(0) {}

    AkReal32 m_fTempo;
    AkUInt32 m_uBeatSamples;
    AkUInt32 m_uBarSamples;
    AkUInt32 m_uGridSamples;
    AkUInt32 m_uGridOffsetSamples;
};

// table 0x7100E54108: the node base the classes below derive from (constructor fn_7100974440, destructor
// fn_71009744B0, which restores lbl_7100E54528 and empties its m_children inline); 0x118 bytes. It implements the pure
// slots of TUnk_E5C258/TUnk_E54528 and adds slots 92..95; slots 93 and 95 are the +0x10 base's type slots. Slots it
// overrides are named after TUnk_E5C258's entries (its own entries: slot 41 fn_7100974600, 58 fn_7100975680,
// 59 fn_7100975860). TUnk_975C60 implements most of the pure slots; slot 24 is its own (fn_7100975160).
class TUnk_E54108 : public TUnk_975C60 {
public:
    TUnk_E54108();
    virtual ~TUnk_E54108();
    // The timing of the first node up the parents (slot 8) that has its own (m_bOwnTiming), else the top node's
    // (the chain item reads it for the segment info).
    const TUnk_NodeTiming* fn_7100974E80();
    // m_bOwnProp49, property 0x49 (0 when unset) and m_bProp49Extra (fn_71009CA980 asks).
    void fn_7100975AE0(bool& out_bOwn, AkInt32& out_value, bool& out_bExtra);
    // m_bOwnProp48 and property 0x48 (0 when unset) (fn_71009C9D60 asks).
    void fn_7100975B80(bool& out_bOwn, AkInt32& out_value);
    // m_bOwnTiming and the own tempo (0 without own timing) (fn_71009C9D60 asks).
    void fn_7100975BF0(bool& out_bOwnTiming, AkReal32& out_fTempo);
    // Adds the list at +0x110 to io_pList after the parents' (slot 8, from the top down), each item replacing the one
    // with its key (inferred: the SDK's CAkMusicNode::GetStingers; TUnk_971F40::fn_71009728E0 asks).
    void fn_7100975980(AkNodeEntryList* io_pList);
    // Sets the list at +0x110 to the in_uNumEntries items of in_pEntries (made on first use with room for them), or
    // gives it back for none (fn_7100974800 hands it the bank data's; inferred: the SDK's CAkMusicNode::SetStingers).
    AKRESULT fn_7100974BC0(const AkNodeListEntry* in_pEntries, AkUInt32 in_uNumEntries);
    // Slot 21 (fn_7100974EE0): RendererAction, then the slot on each child (from the last; with m_bIsFromBus only
    // those without an output bus) while the node is in use, holding a reference meanwhile; the track and the segment
    // hand kinds other than 4 to it.
    bool fn_7100977330(AkNodeActionParams& io_params) override;
    // Slot 22 (fn_7100975080): RendererAction, holding a reference meanwhile; the segment hands kinds other than 4 to
    // it.
    bool fn_71009772D0(AkNodeActionParams& io_params) override;
    // Inline (slots 21 and 22 carry a copy): the music renderer's stop / pause / resume (fn_710096FE80, fn_7100970040,
    // fn_71009701C0) of this node for io_params' kind 0 / 1 / 2, false for other kinds. Role name, not the original's.
    bool RendererAction(AkNodeActionParams& io_params) {
        switch (io_params.m_eType) {
        case 0:
            return fn_710096FE80(this, io_params.m_pGameObj, io_params.m_transParams, io_params.m_playingID);
        case 1:
            return fn_7100970040(this, io_params.m_pGameObj, io_params.m_transParams, io_params.m_playingID);
        case 2:
            return fn_71009701C0(this, io_params.m_pGameObj, io_params.m_transParams, io_params.m_bIsMasterResume,
                                 io_params.m_playingID);
        }
        return false;
    }
    void fn_7100A4CC40(TUnk_A4C490Change* io_pChange) override;  // slot 44: fn_71009745E0 (empty)
    void fn_7100A4CC50(TUnk_A4C490Change* io_pChange) override;  // slot 45: fn_71009745F0 (empty)
    void fn_71009772E0(AkUInt32 in_id) override;  // slot 29: fn_7100975870
    void fn_7100A4F200(AkUInt32 in_id, AkNodeParamTarget* io_pTarget, AkReal32 in_fValue,
                       AkReal32 in_fDelta) override;  // slot 83: fn_7100975650
    void fn_7100A4F2E0(bool in_bFlag, AkUInt32 in_uValue) override;  // slot 84: fn_7100977140 (forwards to slot 55)
    // slot 85: fn_7100977150 (forwards to slot 56)
    void fn_7100A4F380(bool in_bFlag, const AkUInt64& in_uMask) override;
    // Slot 24 (fn_7100975160): nothing for property id 1, else TUnk_975C60's.
    void fn_7100975180(TUnk_975C60Params& in_rParams) override;
    // Empty (4 bytes, unit_71009743E0): a context calls the first on its node when it takes it and the second before
    // it lets it go (owner class unproven: this class or a base).
    void fn_7100975C20();
    void fn_7100975C30();
    // 0 (8 bytes, unit_71009743E0, between this class's members); TUnk_E55600's bank reader fn_710097DC40 calls it on
    // itself last and drops the answer (owner placed by address; role unproven).
    AkUInt32 fn_7100975C40();
    // Slot 41 (fn_7100974600): the base's, then the walker's slot 3 on the node of each entry of m_pEntries (looked up
    // in the index; AK_IDNotFound for a missing one), stopping at the first answer that is not AK_Success.
    AKRESULT fn_7100A4CE60(TUnk_E5CD48Visitor* in_pWalker) override;
    void fn_7100A485C0() override;  // slot 58: fn_7100975680
    void fn_7100A48740(AkUInt32 in_id, AkUInt8 in_value) override;  // slot 59: fn_7100975860
    // Slots 87 and 91 stay pure here (the node classes below implement them; the deleting destructors fn_71009745B0..
    // fn_71009745D0 trap), and so does the +0x10 base's type-id slot (the classes below add it as slot 95).
    // Slot 92 (pure here; named after lbl_7100E54A90's entry): a new context of the node under in_pParent for
    // in_pGameObj with in_rUserParams, null when out of memory or its start fails (lead, inferred: the SDK's
    // CreateContext). The play-list track's (fn_710097A540), the segment's (fn_710097C9A0) and the switch's
    // (fn_710097E060) make their own context class.
    virtual TUnk_E54930* fn_710097A540(TUnk_E565A0* in_pParent, TUnk_A70410* in_pGameObj,
                                       TUnk_E57C70Source& in_rUserParams) = 0;
    AkUInt32 fn_7100A083C0() override;  // slot 93 (the +0x10 base's slot): 3 (fn_71009771B0, thunk fn_71009771C0)
    virtual void fn_71009758A0();             // slot 94

    // Gives the list at +0x110 back (inline in the destructor and two members).
    void releaseEntries() {
        if (m_pEntries) {
            m_pEntries->term();
            if (m_pEntries) {
                fn_710096C3B0(2, m_pEntries);
            }
            m_pEntries = 0;
        }
    }

private:
    // +0xF8..+0x10B: the timing fn_7100974800 reads from the bank data (TUnk_NodeTiming).
    TUnk_NodeTiming m_timing;
    // +0x10C: four flags read from the bank data's flag byte (bit 2 is set when the timing above is the node's own)
    // (role names, not the original's).
    AkUInt8 m_bOwnProp48 : 1;  // given with property 0x48 (fn_7100975B80)
    AkUInt8 m_bOwnProp49 : 1;  // given with property 0x49 (fn_7100975AE0)
    AkUInt8 m_bOwnTiming : 1;
    AkUInt8 m_bProp49Extra : 1;  // given after property 0x49 (fn_7100975AE0)
    AkUInt8 pad_10C_4 : 4;
    AkUInt8 pad_10D[0x3];
    AkNodeEntryList* m_pEntries;  // +0x110 (the name is not the original's)
};

// The pool-2 block of a transition rule (laid out only as far as read): TUnk_E56158's slot 41 walks the node of its
// first word (inferred: the SDK's AkMusicTransitionObject, its segment id). Role names, not the original's.
struct AkNodeTransObject {
    AkUInt32 m_segmentID;  // +0x0
};

// An item of TUnk_E56158's list at +0x118: 0x60 bytes; two id lists and a pool-2 block at +0x50 (inferred: an
// interactive-music transition rule, source and destination ids and its transition object). Role names, not the
// original's.
struct AkNodeTransitionRule {
    AkNodeArray<AkUInt32> m_srcIDs;
    AkNodeArray<AkUInt32> m_destIDs;
    AkUInt8 pad_20[0x30];
    AkNodeTransObject* m_pTransObj;
    AkUInt8 pad_58[0x8];

    AkNodeTransitionRule() : m_pTransObj(0) {}
    ~AkNodeTransitionRule() {
        if (m_pTransObj) {
            fn_710096C3B0(2, m_pTransObj);
        }
        m_srcIDs.term();
        m_destIDs.term();
    }
};

// table 0x7100E56158 (constructor fn_71009850D0, destructor fn_7100985120); 0x128 bytes. Its list's term() is
// fn_7100985180 (out of line, called twice by the destructor).
class TUnk_E56158 : public TUnk_E54108 {
public:
    TUnk_E56158();
    virtual ~TUnk_E56158();
    // Slot 41 (fn_7100986260): the music node's, then the walker's slot 3 on each rule's transition segment (looked up
    // in the index; AK_IDNotFound for a missing one) while the answers are AK_Success.
    AKRESULT fn_7100A4CE60(TUnk_E5CD48Visitor* in_pWalker) override;

    // Reads the base values from the bank data (unit_71009827E0, not written; the track's and the switch's readers call
    // it first with false and go on with the data after it).
    AKRESULT fn_71009852A0(AkUInt8*& io_pData, AkUInt32& io_uDataSize, bool in_bFlag);

    // Empties the lists of the unit's default rule (lbl_71011CA2D8); called by fn_710096F600.
    static void fn_71009861E0();
    // Fills the unit's default rule (lbl_71011CA2D8) once and returns it (unit_71009827E0, not written; fn_7100981A50
    // and fn_7100985F40 call it too and use the answer: x0 is the rule when it returns).
    static const AkNodeTransitionRule* fn_7100985D80();
    // The last rule whose source ids hold in_srcID and destination ids in_destID (a first id of -1 matches any),
    // else the first rule; the default rule when there is none (inferred: the SDK's
    // CAkMusicTransAware::GetTransitionRule).
    const AkNodeTransitionRule* fn_7100985C60(AkUInt32 in_srcID, AkUInt32 in_destID);
    // The rule for a transition from in_srcID (under in_pSrcParent) to in_destID (under in_pDestParent), the owner
    // node first (fn_7100985F40, unit_71009827E0, not written: the switch context's fn_7100981A50 passes its node twice;
    // lead, inferred: the SDK's CAkMusicTransAware::GetTransitionRule with the owner and parent nodes).
    const AkNodeTransitionRule* fn_7100985F40(TUnk_E54108* in_pOwner, AkUInt32 in_srcID, TUnk_E54108* in_pSrcParent,
                                              AkUInt32 in_destID, TUnk_E54108* in_pDestParent);

private:
    AkNodeOwnedArray<AkNodeTransitionRule> m_rules;  // +0x118 (the name is not the original's)
};

// An item of TUnk_E551D8's array: a 16-byte record owning a pool-2 name at +8: the segment's entry, its user cues and
// its exit (fn_710097D3E0 hands the names of the items between the first and the last to the user cue callback;
// inferred: the SDK's AkMusicMarkerWwise). Role names, not the original's.
struct AkNodeOwnedBlockItem {
    // Built zeroed (fn_710097C680's AddLast and the GrowArray copy, fn_710097D840, store 16 zero bytes first).
    AkUInt32 m_id = 0;         // the name is not the original's
    AkUInt32 m_uPosition = 0;  // fn_710097D390/D3A0/D3C0 measure between items with it (the name is not the original's)
    char* m_pszName = 0;       // the name is not the original's

    ~AkNodeOwnedBlockItem() {
        if (m_pszName) {
            fn_710096C3B0(2, m_pszName);
        }
    }
};

class TUnk_E56738;
class TUnk_E55D50;  // unit_71009827E0.h

// table 0x7100E551D8 (constructor fn_710097C1C0, created by fn_710097C3A0); 0x130 bytes; type id 10.
class TUnk_E551D8 : public TUnk_E54108 {
public:
    TUnk_E551D8();
    virtual ~TUnk_E551D8();
    static TUnk_E551D8* fn_710097C3A0();
    // Reads its bank data (not written; the music bank reader's copy of TUnk_9F3320::fn_71009F0760 calls it on a new
    // object; inferred SetInitialValues).
    AKRESULT fn_710097C3E0(AkUInt8* in_pData, AkUInt32 in_uDataSize);

    AkUInt32 fn_710097D390();  // the first item's position
    AkUInt32 fn_710097D3A0();  // m_count less the last item's position
    AkUInt32 fn_710097D3C0();  // the last item's position less the first's
    // The user cues (the items but the first and the last) at in_iRangeStart (from the first item's position) for
    // in_uRangeSize, handed to the user cue callback for in_playingID (fn_7100971D80 calls it; inferred: the SDK's
    // NotifyUserCuesInRange).
    void fn_710097D3E0(AkUInt32 in_playingID, TUnk_A56450::SegmentInfo& in_rInfo, AkInt32 in_iRangeStart,
                       AkUInt32 in_uRangeSize);
    // The position (from the first item's) of the item but the last closest to in_iPosition, in_iPosition when there
    // is none (fn_710098D8F0 and fn_710098DAE0 call it; role unproven).
    AkInt32 fn_710097D600(AkInt32 in_iPosition);
    // fn_7100984100 on each child until one answers true, else fn_7100A51F40 on this node (caller fn_71009731E0;
    // placed with this class by its address among the segment's code; role from the body).
    bool fn_710097D760(AkUInt32 in_id, AkNodeArray<AkUInt32>& io_ids);
    // The bars, beats and grid lines of the node's timing that start in the range (clipped to 0 and to the item
    // span; fn_7100971D80 calls it; inferred: the SDK's GetNumMusicGridInRange).
    void fn_710097D4C0(AkInt32 in_iStartTime, AkUInt32 in_uRangeSize, AkUInt32& out_uNumBars, AkUInt32& out_uNumBeats,
                       AkUInt32& out_uNumGrids);

    bool fn_7100977330(AkNodeActionParams& io_params) override;      // slot 21: a seek here, else the base's
    // Slot 22: a seek (kind 4) runs here, by time or by fraction (clamped to 0..1); other kinds go to the base.
    bool fn_71009772D0(AkNodeActionParams& io_params) override;
    // Slot 92: a TUnk_E568C8 context (null without items).
    TUnk_E54930* fn_710097A540(TUnk_E565A0* in_pParent, TUnk_A70410* in_pGameObj,
                               TUnk_E57C70Source& in_rUserParams) override;
    // A TUnk_E56738 context holding one reference for the caller (null without items, memory, or when its start
    // fails; lead, inferred: the SDK's CreateLowLevelSegmentCtxAndAddRef).
    TUnk_E56738* fn_710097CA50(TUnk_E565A0* in_pParent, TUnk_A70410* in_pGameObj, TUnk_E57C70Source& in_rUserParams);
    // Child in_uIndex as a track (null past the children; lead, inferred: the SDK's CAkMusicSegment::Track).
    TUnk_E55D50* fn_710097CD10(AkUInt16 in_uIndex);

    virtual AkUInt32 fn_7100A083C0();
    virtual AkUInt32 fn_7100A083D0();
    AKRESULT fn_71009F7400(TUnk_97A5F0Params& in_rParams) override;
    AKRESULT fn_71009F7340(TUnk_A4BE10* child) override;

private:
    AkNodeArray<AkNodeOwnedBlockItem> m_items;  // the name is not the original's
    AkUInt32 m_count;                           // the name is not the original's
};

// The children of a TUnk_A07570Node: in_uCount nodes from index m_uIndex of the tree (role names, not the original's).
struct TUnk_A07570Children {
    AkUInt16 m_uIndex;  // +0x0
    AkUInt16 m_uCount;  // +0x2
};

// One node of a TUnk_A07570 tree (0xC bytes): a switch value as key, then its children (inner nodes) or the audio node
// id it leads to (leaves), a weight and a probability. Lead, inferred: the SDK's AkDecisionTree::Node; role names, not
// the original's.
struct TUnk_A07570Node {
    AkUInt32 m_key;  // +0x0: 0 is the default child
    union {
        TUnk_A07570Children m_children;  // +0x4 (inner node)
        AkUInt32 m_audioNodeID;          // +0x4 (leaf)
    };
    AkUInt16 m_uWeight;        // +0x8 (role unproven)
    AkUInt16 m_uProbability;   // +0xA
};

// What a resolve asks about a leaf: the caller's id, the leaf's audio node id and the caller's cookie; false skips the
// leaf (the switch context passes none). Role name, not the original's.
typedef bool (*TUnk_A07570Filter)(AkUInt32 in_id, AkUInt32 in_audioNodeID, void* in_pCookie);

// What fn_7100A07840 reports besides the node (0xC bytes; it writes a flag and two words; role names, not the
// original's).
struct TUnk_A07840Match {
    bool m_bFound;      // +0x0 (role unproven)
    AkUInt32 m_uScore;  // +0x4 (role unproven)
    AkUInt32 m_uCount;  // +0x8 (role unproven)
};

// Member of TUnk_E55600 at +0x138 (constructor fn_7100A07570, destructor fn_7100A07590); 0x18 bytes.
// fn_7100A07570 sets +0 to 0, +8 to null, +0x10 to 100 and +0x12 to 0; fn_7100A07590 gives the +8 block back to
// pool 1. TUnk_E55600's slot 59 (fn_710097DED0) stores its id-0x3D value at +0x12.
class TUnk_A07570 {
public:
    TUnk_A07570();
    ~TUnk_A07570();

    // Resolves a path of in_uDepth switch values to a node id (lead, inferred: the SDK's AkDecisionTree::ResolvePath);
    // the switch context passes its node id, its monitors' values and 0, null, null. in_uMode is not read.
    AkUInt32 fn_7100A07BB0(AkUInt32 in_nodeID, AkUInt32* in_pPath, AkUInt32 in_uDepth, AkUInt32 in_uMode,
                           TUnk_A07570Filter in_pfnFilter, void* in_pCookie);
    // The best match of the path when m_value is set (0x1DC bytes, not written; the 4th argument and the filter are
    // not read; role unproven).
    TUnk_A07570Node* fn_7100A07840(AkUInt32* in_pPath, AkUInt32 in_uDepth, AkUInt32 in_id, AkUInt32 in_uUnused,
                                   TUnk_A07840Match* out_pMatch, TUnk_A07570Filter in_pfnFilter, void* in_pCookie);
    // The leaf of the path under in_pNode by exact keys, falling back to each level's default child (key 0); a leaf
    // the filter refuses does not count (lead, inferred: the SDK's AkDecisionTree::_ResolvePath).
    TUnk_A07570Node* fn_7100A07CE0(TUnk_A07570Node* in_pNode, AkUInt32* in_pPath, AkUInt32 in_uDepth, AkUInt32 in_id,
                                   TUnk_A07570Filter in_pfnFilter, void* in_pCookie);
    // A leaf as fn_7100A07CE0 answers it: itself, unless the filter refuses it (inline).
    static TUnk_A07570Node* AcceptLeaf(TUnk_A07570Node* in_pLeaf, AkUInt32 in_id, TUnk_A07570Filter in_pfnFilter,
                                              void* in_pCookie) {
        if (!in_pfnFilter || in_pfnFilter(in_id, in_pLeaf->m_audioNodeID, in_pCookie)) {
            return in_pLeaf;
        }
        return 0;
    }
    // Keeps a pool-1 copy of the tree's in_uSize bytes (the old one given back) and in_uDepth as m_uDepth;
    // AK_InsufficientMemory when the copy fails (unit_7100A06DD0, not written; lead: the SDK's AkDecisionTree::SetTree).
    AKRESULT fn_7100A075B0(void* in_pData, AkUInt32 in_uSize, AkUInt32 in_uDepth);
    // For a one-level tree, sets each child of the root in io_map: its key -> its audio node id
    // (AkStateMap<AkUInt32, AkUInt32>::Set, out of line: fn_7100A07EA0); whether the tree has one level (lead,
    // inferred: the SDK's AkDecisionTree::GetSwitchNodeAssoc; callers fn_710097E3A0 / fn_710097E580).
    bool fn_7100A07E20(AkStateMap<AkUInt32, AkUInt32>& io_map);

    // +0: the number of switch values a path holds (the switch context sizes its monitor array by it; the name is not
    // the original's).
    AkUInt32 m_uDepth;
    // +0x8: the pool-1 copy of the tree fn_7100A075B0 keeps (the name is not the original's).
    TUnk_A07570Node* m_pNodes;
    // +0x10: 100 from the constructor (lead, inferred: the SDK's AkDecisionTree probability; the name is not the
    // original's).
    AkUInt16 m_uProbability;
    AkUInt8 m_value;  // +0x12: set through id 0x3D (the name is not the original's)
};

// TUnk_SwitchArg (one switch argument of TUnk_E55600) is in unit_7100A13620.h (reached through unit_71009F6DB0.h).

class TUnk_E55BC0;

// table 0x7100E55600 (constructor fn_710097D940, created by fn_710097DB10); 0x160 bytes; type id 12.
class TUnk_E55600 : public TUnk_E56158 {
public:
    TUnk_E55600();
    virtual ~TUnk_E55600();
    static TUnk_E55600* fn_710097DB10();

    void fn_7100A485C0() override;                                   // slot 58
    void fn_7100A48740(AkUInt32 in_id, AkUInt8 in_value) override;  // slot 59

    virtual AkUInt32 fn_7100A083C0();
    virtual AkUInt32 fn_7100A083D0();
    // Slot 87: slot 92's context (no parent) started with a fade in from in_rParams' transition; 2 when it fails.
    AKRESULT fn_71009F7400(TUnk_97A5F0Params& in_rParams) override;
    AKRESULT fn_71009F7340(TUnk_A4BE10* child) override;
    // Takes in_pCtx off m_contexts and releases it when it was there (fn_7100981760 calls it; lead, inferred: the SDK's
    // CAkMusicSwitchCntr::RemoveSwitchCtx).
    void fn_710097E280(TUnk_E55BC0* in_pCtx);
    // Reads the switch's bank data: the base values (fn_71009852A0), the continue-playback byte, the tree depth, the
    // arguments (fn_710097DC40) and the decision tree (m_aux.fn_7100A075B0); 91 when the node is not type 12 (inferred
    // the SDK's CAkMusicSwitchCntr::SetInitialValues).
    AKRESULT fn_710097DB50(AkUInt8* in_pData, AkUInt32 in_uDataSize);
    // Takes the tree's in_uDepth switch groups and their types (1 -> 3, else 2) into m_pArguments unless they are the
    // same, then has each context rebuild its monitors (0x27C bytes, not written: 9 words in the lane's wip; inferred
    // the SDK's SetArguments).
    AKRESULT fn_710097DC40(AkUInt32* in_pGroups, AkUInt8* in_pGroupTypes, AkUInt32 in_uDepth);
    // Slot 42 (fn_710097E3A0, not written: 5 words of register choice apart): with the walker's slot 6 and a one-level
    // tree, the walker's slot 4 (key 0) or slot 5 (with firstArgument()'s group) on each node of the tree, else its slot 2
    // on each child (TUnk_E54528's, inlined).
    // The first switch argument, {0, 8} without one (slots 42/43 copy it as one 8-byte value: a by-value return).
    TUnk_SwitchArg firstArgument() const {
        if (m_pArguments && m_uArgumentCount) {
            return m_pArguments[0];
        }
        return TUnk_SwitchArg();
    }
    // Slot 43 (fn_710097E580): the walker's slot 5 on the tree's node of key in_uKey (AK_Success without one).
    AKRESULT fn_7100A4CE80(TUnk_E5CD48Visitor* in_pWalker, AkUInt32 in_uKey) override;
    // Slot 92 (fn_710097E060, not written): a TUnk_E55BC0 context, kept in m_contexts.
    TUnk_E54930* fn_710097A540(TUnk_E565A0* in_pParent, TUnk_A70410* in_pGameObj,
                               TUnk_E57C70Source& in_rUserParams) override;

private:
    // Its running contexts: slot 92 (fn_710097E060) appends the one it creates (the name is not the original's).
    AkNodeArray<TUnk_E55BC0*> m_contexts;

public:
    TUnk_A07570 m_aux;  // the name is not the original's
    TUnk_SwitchArg* m_pArguments;  // a pool-2 block (the name is not the original's)
    AkUInt32 m_uArgumentCount;     // the name is not the original's

private:
    // +0x15C: true from the constructor, then the bank's byte (fn_710097DB50; inferred the SDK's
    // CAkMusicSwitchCntr::m_bIsContinuePlayback; the name is not the original's).
    bool m_bContinuePlayback;
};

// The common head of TUnk_E54EB8 (a leaf, slot 2 answers 1) and TUnk_E56578 (a node with children, slot 2 answers 0):
// no table or constructor of its own is seen; the track TUnk_E54A90 builds both heads the same way (owner, 0, 1, 0,
// 50000). TUnk_E56578's destructor deletes its children through slot 0 (lead, inferred: the music playlist's nodes,
// the SDK's CAkRSNode / CAkRSSub / CAkRSSegment). Role names, not the original's.
class TUnk_E56578;

// A play-list item's loop counts (copied as one 6-byte value from the bank item into the node). Role names, not the
// original's.
struct AkPlaylistLoop {
    AkInt16 m_iLoop;
    AkInt16 m_iLoopMin;
    AkInt16 m_iLoopMax;
};

class TUnk_PlaylistNode {
public:
    explicit TUnk_PlaylistNode(TUnk_E56578* in_pParent)
        : m_pParent(in_pParent), m_uPlaylistItemID(0), m_loop{1, 0, 0}, m_uWeight(50000) {}
    virtual ~TUnk_PlaylistNode() {}
    virtual AkUInt32 fn_710097AFB0() = 0;  // slot 2: whether the node is a leaf (role unproven)

protected:
    TUnk_E56578* m_pParent;  // +0x8: the node holding this one in its children (the name is not the original's)

public:
    // +0x10..+0x1F: the play-list item's id, loop counts and weight, copied from the bank's 0x1E-byte play-list item
    // (fn_710097A2A0 for the root; 50000 is the default weight). Role names, not the original's.
    AkUInt32 m_uPlaylistItemID;  // +0x10
    AkPlaylistLoop m_loop;       // +0x14
    AkUInt32 m_uWeight;          // +0x1C
};

// table 0x7100E54EB8: three slots (destructors and one returning 1); 0x28 bytes (the deleting destructor's size).
class TUnk_E54EB8 : public TUnk_PlaylistNode {
public:
    virtual ~TUnk_E54EB8() {}
    AkUInt32 fn_710097AFB0() override;

private:
    unsigned char pad_20[0x8];
};

// table 0x7100E56578 (destructor fn_7100986600 in unit_7100986600; built inline by the track TUnk_E54A90, which also
// holds one as its play-list root); 0x40 bytes: a playlist node with children (they are deleted through their slot 0
// and given back to pool 2).
class TUnk_E56578 : public TUnk_PlaylistNode {
public:
    explicit TUnk_E56578(TUnk_E56578* in_pParent)
        : TUnk_PlaylistNode(in_pParent), m_eMode(0), m_bUsingWeight(false), m_bShuffle(true), m_bMarked(false),
          m_uAvoidRepeatCount(0) {}
    ~TUnk_E56578() override;
    AkUInt32 fn_710097AFB0() override;  // slot 2: fn_7100989A50 (0)

    // Sets m_bMarked here and, the first time, up the parents (called by fn_710097A6E0).
    void fn_71009866E0();

    // Deletes the children and empties the list, keeping its block (inline in the track's destructor and
    // fn_710097A2A0).
    void RemoveAllChildren() {
        for (TUnk_PlaylistNode** it = m_children.m_items; it != m_children.m_items + m_children.m_length; ++it) {
            TUnk_PlaylistNode* pChild = *it;
            if (pChild) {
                pChild->~TUnk_PlaylistNode();
                fn_710096C3B0(2, pChild);
            }
        }
        m_children.m_length = 0;
    }
    // The number of children (the walker's levels write it with their play-list info; role name).
    AkUInt32 childCount() const { return m_children.m_length; }

private:
    AkNodeArray<TUnk_PlaylistNode*> m_children;  // +0x20

public:
    // +0x30..+0x39: the bank play-list item's mode (random / sequence), weight and shuffle flags and avoid-repeat
    // count (fn_710097A2A0 copies them for the root, which keeps m_bUsingWeight false). Role names, not the original's.
    AkUInt32 m_eMode;              // +0x30
    bool m_bUsingWeight;           // +0x34
    bool m_bShuffle;               // +0x35

private:
    bool m_bMarked;  // +0x36 (role unproven; the name is not the original's)

public:
    AkUInt16 m_uAvoidRepeatCount;  // +0x38
};

// An item of the track's play list as fn_710097A0E0 unpacks it from the bank (0x1E packed bytes -> 0x20): the
// segment id (0 for a node with children), the item's id, its child count, then the values fn_710097A2A0 and
// fn_710097A6E0 copy into the play-list nodes (lead, inferred: the SDK's AkMusicRanSeqPlaylistItem). Role names, not
// the original's.
struct TUnk_97A2A0Item {
    AkUInt32 m_segmentID;          // +0x0
    AkUInt32 m_playlistItemID;     // +0x4
    AkUInt32 m_uNumChildren;       // +0x8
    AkUInt32 m_eMode;              // +0xC
    AkPlaylistLoop m_loop;         // +0x10
    AkUInt32 m_uWeight;            // +0x18
    AkUInt16 m_uAvoidRepeatCount;  // +0x1C
    bool m_bUsingWeight;           // +0x1E
    bool m_bShuffle;               // +0x1F
};

// table 0x7100E54A90 (constructor fn_7100979E10, created by fn_710097A0A0); 0x178 bytes; type id 11. The node with a
// play list (lead, inferred: the SDK's CAkMusicRanSeqCntr): its root node and, per key, a play-list state it keeps
// across plays (slot 2 of the state destroys it).
// A kept play-list state of TUnk_E54A90's m_infos: a pointer that starts null (new map items zero it, also in the
// grow loop of the map's out-of-line Set fn_710097ACE0, where the other AkStateMap<.., T*> instances leave the value
// unset). Inferred: the SDK's CAkContainerBaseInfoPtr role (a lead, not proven); the name is not the original's.
class TUnk_97ACE0Ptr {
public:
    TUnk_97ACE0Ptr() : m_pInfo(0) {}
    TUnk_97ACE0Ptr& operator=(TUnk_PlaylistInfo* in_pInfo) {
        m_pInfo = in_pInfo;
        return *this;
    }
    TUnk_PlaylistInfo* operator->() const { return m_pInfo; }
    operator TUnk_PlaylistInfo*() const { return m_pInfo; }

private:
    TUnk_PlaylistInfo* m_pInfo;
};

class TUnk_E54A90 : public TUnk_E56158 {
public:
    TUnk_E54A90();
    virtual ~TUnk_E54A90();
    static TUnk_E54A90* fn_710097A0A0();

    // Reads the base values, then the play list (count, then 0x1E-byte items) from the bank data; the play list's own
    // result is not passed on. 91 for a node that is not of type 11, 52 without memory for the items.
    AKRESULT fn_710097A0E0(AkUInt8* in_pData, AkUInt32 in_uDataSize);
    // Empties the play list and the states, copies the first item into the root and builds its children from the
    // items after it.
    AKRESULT fn_710097A2A0(TUnk_97A2A0Item* in_pItems);
    // Builds in_uNumItems children of in_pParent from io_pItems (moved past every item it reads; not written).
    AKRESULT fn_710097A6E0(TUnk_E56578* in_pParent, TUnk_97A2A0Item*& io_pItems, AkUInt32 in_uNumItems);
    // The state kept for in_key, null when none.
    TUnk_PlaylistInfo* fn_710097ABE0(AkUInt32 in_key);
    // Keeps a copy of in_pInfo (for in_uCount items) under in_key, destroying the one it replaces.
    bool fn_710097AC40(AkUInt32 in_key, TUnk_PlaylistInfo* in_pInfo, AkUInt16 in_uCount);

    bool fn_7100977330(AkNodeActionParams& io_params) override;  // slot 21: not for kind 4, else the base's
    // Slot 87: a TUnk_E56A60 context (no parent) started with a fade in from in_rParams' transition; 2 when it fails.
    AKRESULT fn_71009F7400(TUnk_97A5F0Params& in_rParams) override;
    // Slot 92: a TUnk_E56A60 context.
    TUnk_E54930* fn_710097A540(TUnk_E565A0* in_pParent, TUnk_A70410* in_pGameObj,
                               TUnk_E57C70Source& in_rUserParams) override;
    AKRESULT fn_71009F7340(TUnk_A4BE10* child) override;          // slot 91: category 10 children only
    AkUInt32 fn_7100A083C0() override;                            // slot 93: 3
    AkUInt32 fn_7100A083D0() override;                            // slot 95: 11

private:
    // Deletes the play-list nodes under the root and destroys the kept states (both lists keep their blocks).
    void flushPlaylist() {
        m_playlistRoot.RemoveAllChildren();
        for (AkStateMap<AkUInt32, TUnk_97ACE0Ptr>::Iterator it = m_infos.Begin(); it != m_infos.End(); ++it) {
            (*it).item->fn_7100A60260();
        }
        m_infos.m_length = 0;
    }

    TUnk_E56578 m_playlistRoot;                         // +0x128 (the name is not the original's)
    AkStateMap<AkUInt32, TUnk_97ACE0Ptr> m_infos;  // +0x168 (the name is not the original's)
};

// table 0x7100E565A0 (constructor fn_710098AD80 -> fn_71009784A0, destructor fn_710098ADE0 -> fn_71009784F0;
// unit_710098AC20); 0x90 bytes. It implements TUnk_E54930's pure slots 22..30 (named after lbl_7100E55A28's entries);
// lbl_7100E565A0 could not be read with `zkit data`.
class TUnk_E5BE80;
struct TUnk_E57AD0Gain;  // unit_71009C9530.h
class TUnk_A06E20;  // the continuation list (unit_7100A06DD0.h)
class TUnk_E5F870;  // unit_7100ABA820.h: what TUnk_E5BE80::m_pSourceNode points to

// An item of TUnk_E565A0's chain (0x48 bytes, pool 0; constructor fn_7100971350, destructor fn_71009713B0 in
// unit_7100971350): the next item, its time in the chain and the track context it plays (the constructor counts the
// context up and stores itself in the context's m_pItem). Lead (inferred): the SDK's scheduled item of a chain. Role
// names, not the original's.
class TUnk_E56738;

// What fn_7100970C80 (the unit at 0x7100970940, AkMeterManager by address) looks up: the word pair at +8 of an entry
// of its list lbl_71011CA2A8 (a state group and a state it passes to fn_71009D2830, inferred SetState: lead, a pending
// state change of the music renderer). Not mapped (the name is not the original's).
struct TUnk_970C80Key;
void fn_7100970C80(TUnk_970C80Key* in_pKey);

// A command queued on a chain item (m_pFirstCmd, linked through m_pNext; pool 0, destroyed through slot 0, the
// complete destructor): its time in the item and a kind; kind 1 holds a key for fn_7100970C80 at +0x20 (TUnk_E53FA0).
// No table of its own seen (its derived commands' destructors call nothing). Role names, not the original's.
class TUnk_ChainCmd {
public:
    explicit TUnk_ChainCmd(AkUInt32 in_eKind) : m_eKind(in_eKind) {}
    virtual ~TUnk_ChainCmd() {}

    AkInt64 m_iTime;         // +0x8
    TUnk_ChainCmd* m_pNext;  // +0x10
    AkUInt32 m_eKind;        // +0x18
};

// table 0x7100E53FA0: a kind-1 chain command (0x28 bytes; destructors fn_7100973530 / fn_7100973540): TUnk_971F40's
// fn_7100973320 queues one with the key of a pending state change (TUnk_970C80Key, handed to fn_7100970C80 before
// the command goes). The name is not the original's.
class TUnk_E53FA0 : public TUnk_ChainCmd {
public:
    TUnk_E53FA0() : TUnk_ChainCmd(1) {}

    TUnk_970C80Key* m_pKey;  // +0x20
};

template <typename T>
struct AkListBareLight;  // unit_7100A70AE0.h

class TUnk_ChainItem {
public:
    TUnk_ChainItem(AkInt64 in_iTime, TUnk_E56738* in_pCtx);  // fn_7100971350
    ~TUnk_ChainItem();                                        // fn_71009713B0
    // Stops the item's work before it leaves the chain (unit_7100971350).
    void fn_7100971820();
    void fn_7100971900();  // called by the track context's slot 3: drops the kind-1 commands (unit_7100971350)
    // Destroys the item and gives it back to pool 0 (fn_71009713B0, then fn_710096C3B0; unit_7100971C80).
    void fn_7100971D40();
    // Whether the item is done: no context, no stop waiting and no command left (the chain context's slot 22 asks
    // before it drops the item; unit_7100971C80).
    bool fn_7100971D10();
    // Runs the item over a frame (chain time, frame length, flag, speed): pending start and stop, the context's own
    // frame, then the commands due before the frame's end (unit_7100971350).
    void fn_7100971400(AkInt64 in_iTime, AkUInt32 in_uFrames, bool in_bFlag, AkReal32 in_fSpeed);
    // The segment timing at in_iPosition in milliseconds (zeroed without a context; inferred AkSegmentInfo); 1.
    AKRESULT fn_7100971620(AkInt32 in_iPosition, AkReal32 in_fSpeed, TUnk_A56450::SegmentInfo* out_pInfo);
    void fn_71009719A0(AkInt32 in_iOffset, AkInt32 in_iValue);  // sets the start offset through the context
    void fn_7100971A00(AkInt32 in_iTime, AkUInt32 in_eCurve, AkInt32 in_iOffset);  // sets the start fade
    void fn_7100971A20(AkInt32 in_iTime, AkUInt32 in_eCurve, AkInt32 in_iOffset);  // sets the stop
    void fn_7100971AA0(bool in_bFlag);  // without a stop fade: the stop offset from the node's item positions
    void fn_7100971B20(AkInt64 in_iTime);  // stops the context with a fade when it plays, else fn_7100971820
    // Moves the commands due after in_iTime (or at it, kind 0) to the front of io_list (unit_7100971C80, not written;
    // the playing window's fn_710098A720 tail-calls it).
    void fn_7100971C80(AkListBareLight<TUnk_ChainCmd>& io_list, AkInt64 in_iTime);
    // The music callbacks of the item's segment for a range at in_iPosition (segment info, user cues, entry cue, bars,
    // beats, grid lines, exit cue, as in_uFlags asks) to in_playingID (unit_7100971C80, not written; the playing
    // window's fn_710098A860 tail-calls it).
    void fn_7100971D80(AkInt32 in_iPosition, AkInt32 in_iRangeSize, AkUInt32 in_uFlags, AkUInt32 in_playingID,
                       AkReal32 in_fSpeed);

    TUnk_ChainItem* m_pNext;     // +0x0
    AkInt64 m_iTime;             // +0x8: the item's start in the chain
    TUnk_ChainCmd* m_pFirstCmd;  // +0x10: the queued commands (cleared by the destructor)
    TUnk_E56738* m_pCtx;         // +0x18
    AkUInt32 m_uNodeValue;       // +0x20: the context's node's m_key (role unproven)
    AkInt32 m_iStartOffset;      // +0x24: added to m_iTime for slot 26's first value (role unproven)
    // +0x28: the fade fn_7100971400 starts the context with once m_iStartOffset is reached (fn_7100971A00 sets it).
    TUnk_CtxFade m_startFade;
    // +0x34/+0x38: where and how fn_7100971400 stops the context (fn_7100971A20 sets both, fn_7100971AA0 the offset).
    AkInt32 m_iStopOffset;
    TUnk_CtxTransition m_stopTransition;

    // +0x40 bits 0..2 (cleared by the constructor): a start and a stop wait for fn_7100971400; bit 2 is set once the
    // context was told to stop (or skipped its start).
    AkUInt8 m_bStartPending : 1;
    AkUInt8 m_bStopPending : 1;
    AkUInt8 m_bBlocking : 1;  // bit 2: any item with it makes slot 28 answer false (role unproven)

private:
    AkUInt8 pad_40_3 : 5;
    unsigned char pad_41[0x7];
};

// The position in a chain a playing window keeps (two words, at +0x108 of the window built by fn_7100989F80): the
// current item and its chain context; the three conversions between chain and item times are out of line in
// unit_710098AC20. Role names, not the original's.
class TUnk_E565A0;
class TUnk_ChainIter {
public:
    AkInt64 fn_710098AD20();                     // the item's start in its chain, not below 0
    AkInt64 fn_710098AD40(AkInt64 in_iTime);    // a chain time made relative to the item
    AkInt64 fn_710098AD60(AkInt64 in_iTime);    // an item time made relative to the chain

    TUnk_ChainItem* m_pItem;  // +0x0
    TUnk_E565A0* m_pCtx;      // +0x8
};
// The two objects TUnk_E565A0's slot 38 receives (fn_710098E350 reads flag bits 0..2 at +0x14 of the first and a count
// at +0x10 of the second); not mapped yet (the names are not the original's).
class TUnk_ChainRule;
class TUnk_ChainDest;

class TUnk_E565A0 : public TUnk_E54930 {
public:
    explicit TUnk_E565A0(TUnk_E565A0* in_pParent);  // fn_710098AD80 (unit_710098AC20)
    virtual ~TUnk_E565A0();
    void fn_710098B140(AkInt64 in_iTime, AkUInt32 in_uFrames, TUnk_CtxCutoff& io_cutoff) override;
    void fn_710098B500() override;
    void fn_710098B2E0(TUnk_989F50* in_pWindow, bool in_bFlag) override;
    void fn_710098B430(TUnk_989F50* in_pWindow) override;
    void fn_710098B800(AkUInt64* out_uFirst, AkUInt64* out_uSecond) override;
    bool fn_710098B880() override;
    // Counted up; unless stopped (slot 15 then), a playing chain stops each item at in_iTime made a chain time.
    void fn_710098B8C0(AkInt64 in_iTime) override;
    void fn_710098B4D0() override;
    // Slots 34..40 (34 is pure here; named after lbl_7100E568C8's and lbl_7100E565A0's entries).
    virtual bool fn_710098DCB0() = 0;                                         // slot 34
    virtual bool fn_710098B4E0();                                             // slot 35: false
    virtual void fn_710098B4F0(AkInt64 in_iTime);                             // slot 36: empty
    virtual TUnk_ChainItem* fn_710098B960();                                  // slot 37: the last item
    virtual AKRESULT fn_7100982540(AkUInt32 in_uValue, TUnk_ChainRule* in_pRule,
                                   TUnk_ChainDest* in_pDest);                 // slot 38: AK_NotImplemented
    virtual void fn_7100982550();                                             // slot 39: empty
    virtual void fn_7100982560(TUnk_ChainItem* in_pItem);                    // slot 40: empty (an item leaves)

    void fn_7100973B40() override;  // slot 15 (fn_710098AFA0): counted up, empties the chain, then the base's
    // The time left before in_pItem in the chain, read through a playing window (fn_7100989F80; not written).
    AkInt32 fn_710098AEA0(TUnk_ChainItem* in_pItem);
    void fn_710098B040();  // takes every item out of the chain (slot 40, then fn_7100971820) and destroys it
    // A new item at the end of the chain for in_pCtx starting at in_iTime; null when pool 0 is out of memory.
    TUnk_ChainItem* fn_710098B0C0(AkInt64 in_iTime, TUnk_E56738* in_pCtx);
    // An item time (m_iTime of an item) as a time of this chain (inline; the name is not the original's).
    AkInt64 toChainTime(AkInt64 in_iTime) const { return in_iTime - m_uChainValue; }
    // The parent as the chain context the constructor took (the base keeps it as a TUnk_E53FC0; role name, not the
    // original's).
    TUnk_E565A0* parentCtx() const { return static_cast<TUnk_E565A0*>(m_pParent); }
    // Unlinks the first item of the chain, if any (the SDK's AkListBare::RemoveFirst, inferred).
    void removeFirstItem() {
        TUnk_ChainItem* pFirst = m_pFirstItem;
        if (pFirst) {
            TUnk_ChainItem* pNext = pFirst->m_pNext;
            if (!pNext) {
                m_pLastItem = 0;
            }
            m_pFirstItem = pNext;
            pFirst->m_pNext = 0;
        }
    }

private:
    unsigned char pad_70[0x8];

public:
    // +0x78/+0x80: the chain of items, last and first (the SDK's AkListBare with a last policy, inferred: the policy's
    // member comes first); the constructor clears both, the destructor gives each item back through fn_7100971D40.
    // +0x88: subtracted from item times to give chain times (role unproven). Role names, not the original's.
    TUnk_ChainItem* m_pLastItem;
    TUnk_ChainItem* m_pFirstItem;
    AkUInt32 m_uChainValue;
    bool m_bPending;  // +0x8C: TUnk_E55A28's slot 15 clears it before TUnk_E565A0's slot 15 (the name is not the original's)

private:
    unsigned char pad_8D[0x3];
};

// table 0x7100E55A28: 0x90 bytes (the deleting destructor's size); destructor with no work of its own.
class TUnk_E55A28 : public TUnk_E565A0 {
public:
    explicit TUnk_E55A28(TUnk_E565A0* in_pParent);  // fn_710097ED90
    ~TUnk_E55A28() override;
    AkUInt32 fn_710097EEE0(AkUInt32 in_uValue) override;
    void fn_7100973B40() override;  // slot 15: fn_710097EE70
    TUnk_E54108* fn_710097EED0() override;
    bool fn_710098DCB0() override;  // slot 34: fn_7100982530 (not written)
};

// A free function of the unit at 0x7100970940 (AkMeterManager by address): sets lbl_71011CA2D4 to 1 and
// lbl_71011CA2D5 to in_bFlag.
void fn_7100970940(bool in_bFlag);
// Free functions of the same unit (0x7100970380, 0x71009705E0): the seek of a music node to a time in milliseconds or
// to a fraction of its duration for a game object and playing id (lead, inferred: the SDK's music renderer
// SeekTimeAbsolute / SeekPercent); the segment's and switch's slots 21 and 22 return their answer.
bool fn_7100970380(TUnk_E54108* in_pNode, TUnk_A70410* in_pGameObj, AkUInt32 in_playingID, AkInt32 in_iSeekTime,
                   bool in_bSnapToMarker);
bool fn_71009705E0(TUnk_E54108* in_pNode, AkReal32 in_fSeekPercent, TUnk_A70410* in_pGameObj, AkUInt32 in_playingID,
                   bool in_bSnapToMarker);
// A free function of the same unit (0x7100970960): makes the TUnk_971F40 a root context shares (fn_7100971F40) for
// in_rParams and in_pGameObj (lead, inferred: the SDK's CAkMusicRenderer::AddChild; its owner class is unproven).
AKRESULT fn_7100970960(TUnk_E54930* in_pCtx, TUnk_E57C70Source& in_rParams, TUnk_A70410* in_pGameObj);
// A free function of the same unit (0x7100970B40): unlinks a root context from the engine's list (lbl_71011CA268, link
// +0x70) and drops its playing id's segment timing (reads m_pShared, +0x60); the last release of a context without a
// parent calls it (fn_7100973740). Lead, inferred: the SDK's CAkMusicRenderer::RemoveChild.
void fn_7100970B40(TUnk_E54930* in_pCtx);

// The voice's base at +0 (table lbl_7100E5C0B0, set by fn_7100A41ED0): one slot before the destructors. Abstract: slot
// 0 is __cxa_pure_virtual in its table, the destructor fn_7100A46040 is empty and the deleting one fn_7100A46050 traps;
// the destructor is the key function (unit_7100A40B70, which holds the table).
class TUnk_E5C0B0 {
public:
    virtual void fn_7100A433C0(AkUInt32 in_eReason, bool in_bFlag) = 0;
    virtual ~TUnk_E5C0B0();

    // +0x8: the callbacks registered for the voice (bit 20, 0x100000, makes the TUnk_E5FD28 sources file themselves
    // with g_pFrameTicked's fn_7100A5A620 / A5A560 / A5A720 when they start, pause/resume and stop; inferred the SDK's
    // AK_EnableGetSourcePlayPosition in the registered-notification mask; the name is not the original's).
    AkUInt32 m_uRegisteredNotif;

private:
    AkUInt8 pad_C[0x4];
};

// The voice's base at +0x10 is the transition user TUnk_E5C0D8 (unit_7100A90F00.h; its table lbl_7100E5C0D8 is
// emitted here, the constructor fn_7100A41ED0 stores it).

class TUnk_E59980;  // unit_71009F7060.h: the bus

// Argument of fn_7100A43A80 and of the mute notifications (inferred: the SDK's AkMutedMapItem, an identifier and its
// reason bits; the names are not the original's).
struct TUnk_A43A80Arg {
    union {
        AkUInt64 m_uKey;
        // the fade's owner for a music context's slot 5 (TUnk_E54EE0::fn_710097B7E0: the address of the context's
        // fade value; inferred: the SDK's m_Identifier, a void *)
        void* m_pOwner;
        TUnk_E59980* m_pBus;  // the bus itself for the background-music mute (fn_7100A02340 / fn_7100A02420)
    };
    AkUInt8 m_eKind;  // 0x76 at every call in this unit; 0x71 for the background-music mute
};

// TUnk_E5BE80Event (the voice's +0x34C record) is declared in unit_71009F6DB0.h.

// lbl_7100E900AC (1 at start; proposed name g_uNextVoiceSerial, not the original's): a counter that skips 0. The voice's
// constructor takes the next value inline when its parameters bring none (unit_7100A40B70).
extern AkUInt32 g_uNextVoiceSerial;
// Advances g_uNextVoiceSerial (0 wraps to 1) and returns it (unit_7100A40B70; placeholder).
AkUInt32 fn_7100A41EA0();
// lbl_71011CB0E8 (unit_7100A1F7E0's .bss; proposed name g_uLEngineSyncCount, not the original's): cleared by the lower
// engine's init (fn_7100A21C00), counted up by fn_7100A21EE0 and by the voice's fn_7100A430F0 when it is asked to
// (inferred the SDK's CAkLEngineCmds sync count).
extern AkUInt32 g_uLEngineSyncCount;

// The voice's source description (TUnk_E5BE80::m_pSource, the constructor's in_pSource) is a TUnk_A6F9E0
// (unit_7100A6FA10.h): the voice's slot 11 (fn_7100A422C0) fills its media handle with that class's fn_7100A6FE90 on
// it, and the fields the source nodes read sit where TUnk_A6F9E0 has them (m_media.m_uId at +0x0: TUnk_E5FD28's start
// hands it to the playing-id registry; m_media.m_eType, +0xC bits 2..6: 1 streamed, 3 in memory through the bank
// manager; m_media.m_bFlag1, +0xC bit 1: the music voice keeps its start position as it is, TUnk_E54EE0's
// fn_710097B8E0 does not snap it to a frame then; roles unproven).
class TUnk_A6F9E0;

// One 0x10-byte entry of a TUnk_A462A0Record (contents not mapped; the name is not the original's).
struct TUnk_A462A0Entry {
    AkUInt8 m_data[0x10];
};

// What TUnk_A46230::fn_7100A462A0 copies: an 8-byte header and its entries (m_uNumA, then m_uNumB of them), then
// m_uExtraSize bytes. The names are not the original's.
struct TUnk_A462A0Record {
    AkUInt16 m_uNumA;        // +0x0: the entries of the first group; one TUnk_A46230State and counter each
    AkUInt16 m_uExtraSize;   // +0x2: bytes after the entries
    AkUInt32 m_uNumB;        // +0x4: the entries after the first group
    TUnk_A462A0Entry m_entries[1];  // +0x8
};

// The 0x18-byte state fn_7100A462A0 makes per first-group entry: zero, kind 43, zero count (role names unproven;
// +0x8 and +0x14 are not written there).
struct TUnk_A46230State {
    void Init() {
        m_uValue = 0;
        m_eKind = 43;
        m_uCount = 0;
    }

    AkUInt64 m_uValue;   // +0x0 (role unproven)
    AkUInt32 m_uSpare;   // +0x8: not written by fn_7100A462A0 (role unproven)
    AkUInt32 m_eKind;    // +0xC: 43 to start (role unproven)
    AkUInt32 m_uCount;   // +0x10 (role unproven)
    AkUInt32 m_uSpare2;  // +0x14: not written by fn_7100A462A0 (role unproven)
};

// The voice's +0x360 object (0x28 bytes from pool 6; the voice's fn_7100A43760 makes it, its destructor gives it back).
// Members in unit_7100A46060: the constructor fn_7100A46230 zeroes the five words, the destructor fn_7100A46240 gives
// the blocks at +0x0, +0x18 and +0x20 back to pool 5, fn_7100A462A0 copies a TUnk_A462A0Record into pool-5 blocks
// (false when it could not). No table; named after its constructor; the field names are roles (unproven).
class TUnk_A46230 {
public:
    TUnk_A46230();
    ~TUnk_A46230();
    bool fn_7100A462A0(const TUnk_A462A0Record* in_pData);

private:
    TUnk_A462A0Record* m_pData;       // +0x0: the pool-5 copy
    TUnk_A462A0Entry* m_pEntriesA;    // +0x8: the copy's first group
    TUnk_A462A0Entry* m_pEntriesB;    // +0x10: the entries after it
    TUnk_A46230State* m_pStates;      // +0x18: one per first-group entry (pool 5)
    AkUInt32* m_pCounters;            // +0x20: one per first-group entry, zeroed (pool 5)
};

// What TUnk_E5BE80::m_modulators holds (only the voice's constructor and destructor touch the array; the item is
// unproven, the name is not the original's).
class TUnk_E5BE80Modulator;
// An AkNodeArray of them that terms itself when it goes (the voice's destructor inlines term(); role name, not the
// original's).
struct TUnk_E5BE80Modulators : public AkNodeArray<TUnk_E5BE80Modulator*> {
    ~TUnk_E5BE80Modulators() { term(); }
};

// table 0x7100E5BE80: a voice (constructor fn_7100A41ED0, destructor fn_7100A423F0; unit AkHashTable by address);
// 0x388 bytes. Bases: TUnk_E5C0B0 at +0, TUnk_E5C0D8 at +0x10, the voice context level TUnk_A44420 at +0x18. Its own
// primary slots 3..29 are declared in order (named after its table's entries); slots 3, 4, 12 and 22 implement the
// voice context's slots 11, 12, 10 and 14. Slots 5, 13 and 14 are inline.
class TUnk_E5BE80 : public TUnk_E5C0B0, public TUnk_E5C0D8, public TUnk_A44420 {
public:
    // fn_7100A41ED0 (in_pSound is not read; in_uFlag sets the +0x2FC word and a mode bit).
    TUnk_E5BE80(AkNodeVoiceParams& in_rParams, AkNodeVoiceSound* in_pSound, TUnk_A6F9E0* in_pSource,
                const AkNodeVoicePriority& in_rPriority, AkUInt32 in_uFlag);
    void fn_7100A433C0(AkUInt32 in_eReason, bool in_bFlag) override;  // slot 0
    virtual ~TUnk_E5BE80();
    // m_params.m_uSourceFlag read through the voice: TUnk_E5FC78's slot 4 reads it at the voice's +0x140 (after the
    // voice node's context is turned back into the voice) and skips its plug-in when it is set. Role name, not the
    // original's.
    AkUInt16 SourceFlag() { return m_params.m_uSourceFlag; }
    AKRESULT fn_7100A422C0() override;
    void fn_7100A425A0(bool in_bFlag) override;
    virtual bool fn_710097BC00() { return false; }  // slot 5
    // Slot 6: a transition's update (TUnk_E5C0D8's slot; fn_7100A43F60 is the +0x10 thunk with this body inlined):
    // the play/stop targets 0x1000000/0x2000000 set m_fPlayStopFade (stop ended: slot 0), the pause/resume targets
    // 0x4000000/0x8000000 set m_fLevel (pause ended: slot 24); an ended transition is dropped.
    void fn_7100A43E80(AkInt64 in_eTarget, AkReal32 in_fValue, bool in_bTerminated) override;
    // Slot 7: empty here; fn_7100A44330 passes command 3's float on (role unproven).
    virtual void fn_7100A44240(AkReal32 in_fArg);
    // Slot 8: the loop count drops to 1 and action 4 is queued (fn_7100A21EE0). The node is not read; the voice-level
    // node's slot 23 (fn_7100A6EFC0) passes its own in_pNode on.
    virtual void fn_7100A43650(TUnk_A4BE10* in_pNode);
    // Slots 9..11: a seek request (m_eOffsetState 1, or 3 for a ratio of the duration) to a frame, a time in ms
    // (converted at g_uSampleRate) or a ratio; in_bFlag goes to m_bOffsetsStale; action 5 is queued.
    virtual void fn_7100A43670(AkUInt32 in_uFrame);
    virtual void fn_7100A436B0(AkInt32 in_iTimeMs, bool in_bFlag);
    virtual void fn_7100A43720(AkReal32 in_fRatio, bool in_bFlag);
    void fn_7100A43800(AkNodeParamTarget* io_pTarget, AkUInt32 in_paramID, AkUInt32 in_uArg2, AkReal32 in_fValue,
                       AkReal32 in_fArg) override;
    virtual void fn_710097BC10(bool in_bFlag) { fn_71009FAA50(in_bFlag, false); }  // slot 13
    virtual void fn_710097BC20(bool in_bFlag) { fn_71009FAA50(in_bFlag, false); }  // slot 14
    virtual void fn_7100A43C40();  // slot 15
    virtual void fn_7100A44230(bool in_bFlag);  // slot 16: empty here
    virtual void fn_7100A44250();
    // Slot 18 (shared with TUnk_E54EE0 and TUnk_E5A360): drops m_pSourceNode and, unless in_eArg is 3, queues command 4
    // with it for the voice (TUnk_1CBA30::fn_7100A94700; role unproven).
    virtual void fn_7100A44270(AkUInt32 in_eArg);
    virtual void fn_7100A44260();
    virtual AKRESULT fn_7100A45810();  // slot 20
    // Slot 21: fills io_pRecord from the voice (the voice context level's slot 13, fn_7100A44420, has the same body).
    virtual void fn_7100A443C0(TUnk_9FA500Record* io_pRecord, bool in_bFlag);
    void fn_7100A445A0(TUnk_A445A0Params* in_pParams) override;  // slot 22
    // Slot 23: the context level's slot 15 (fn_7100A45020) for the voice: the offsets raise the values, then
    // m_fPitchOffset and m_fLPFOffset are added.
    virtual void fn_7100A44F60();
    // Slots 24/25: pause and resume (inferred the SDK's _Pause/_Resume): mark m_bPaused, pause or resume the context
    // (fn_71009FD4A0), count the shared parameter set's pauses, queue action 2 (not from a transition) / 3 and pause or
    // resume the play/stop transition. A pause is skipped once stopped or paused, or behind a zero-length stop.
    virtual void fn_7100A434F0(bool in_bFromTransition);  // slot 24
    virtual void fn_7100A435C0();                          // slot 25
    virtual void fn_7100A44200(AkUInt32 in_eReason, AkInt32 in_iTime);  // slot 26: empty here (fn_7100A43230 passes 13 and the fade time)
    // Slot 27: the priority for a distance (the voice context level's slot 18, fn_7100A45200, has the same body).
    virtual void fn_7100A450E0(AkReal32 in_fDistance, TUnk_9DA4A0* in_pAttenuation);
    virtual AkUInt32 fn_7100A099C0();  // slot 28
    // Slot 29: hands m_pNode's key and m_playingID to io_pTarget (the voice context level's slot 17 does the same).
    virtual void fn_7100A45FC0(TUnk_A55350* io_pTarget);

    // Stops the voice over in_trans (inferred the SDK's CAkPBI::_Stop with a transition): a paused voice (or one
    // pausing) runs slot 0 at once; otherwise m_bStopFading, a stop fade (target 0x2000000) when in_trans has a time or a
    // play/stop transition runs (which then ends it), slot 0 for a voice whose source has not started, and with
    // in_bFlag a silent stop in mode 0.
    void fn_7100A42E70(const TUnk_CtxTransition& in_trans, bool in_bFlag);
    // Starts the voice: a play fade from silence over in_trans when it has a duration (unless another play/stop
    // transition runs), then queues action 0, or action 1 paused (in_bPaused or m_eInitialState 1: m_bPaused, the
    // pause count at least 1, the transition, path and parameter points paused); once queued, a voice already stopped
    // (m_eInitialState 2) runs slot 0, and in_bSync counts g_uLEngineSyncCount up (callers fn_710096FA70, fn_7100A935A0;
    // inferred the SDK's CAkPBI::_Play).
    AKRESULT fn_7100A430F0(const TUnk_CtxTransition& in_trans, bool in_bPaused, bool in_bSync);
    void fn_7100A43A80(const TUnk_A43A80Arg* in_pArg, AkReal32 in_fValue);
    // Updates in_pKey's gain in m_gains (fn_71009CA220); when that reports a change, the context level's
    // fn_71009FAC30 runs; then slot 15 (role unproven).
    void fn_7100A43A30(const TUnk_A43A80Arg* in_pKey, AkReal32 in_fGain, bool in_bFlag);
    // Runs an action on the voice (stop / pause / resume ...: in_params.m_eType 3 calls slot 8, 5 the context level's
    // fn_71009FA520) when its game object and playing id fit; the answer is ORed over a node's voices by
    // TUnk_E5DA90::fn_7100A6EF40 (unit_7100A40B70, placeholder; inferred the SDK's CAkPBI::ExecuteAction role).
    bool fn_7100A42B20(AkNodeActionParams& in_params);
    // Runs a command TUnk_1CBA30::fn_7100A94700 queued (TUnk_1CBA30::fn_7100A947E0 hands each entry over): 3 sets
    // m_bCommand3Seen and calls slots 17 and 7 (with in_fArg); 4 with in_uArg 1 clears it and sets m_bCommand4Seen.
    void fn_7100A44330(AkUInt32 in_eCommand, AkUInt32 in_uArg, AkReal32 in_fArg);
    // m_uLoopCount from the node's loop count (TUnk_E5DA90::fn_7100A6F8C0); the first time, the context's
    // fn_71009FA480 runs too (fn_7100A935A0 calls it when it starts a voice; role unproven).
    void fn_7100A42AC0();
    // m_pNode's slots 64 and 65 for the voice's game object (fn_7100AC9500 of unit_7100ABA820 calls them).
    TUnk_A4BE10* fn_7100A44550(AkUInt32 in_uIndex, TUnk_A4AA70Result& out_result);
    TUnk_A0B8D0* fn_7100A44570();
    // The priority for a distance (the source plug-in node's +0x38 slot 2 forwards to it; unit AkHashTable).
    AkInt32 fn_7100A45320(AkReal32 in_fDistance);
    // Set m_eSourceState to 0, 1 and 3 (the TUnk_E5FD28 sources call the first three, fn_7100A9B120 the last; two
    // bodies are the same). Placeholders; the names are not the original's.
    void fn_7100A442B0();
    void fn_7100A442D0();
    void fn_7100A442F0();
    void fn_7100A44310();
    // Sets m_eSourceState to 3 and queues command 3 for the voice with in_fArg (fn_7100ACD1F0 passes a time it
    // computed; role unproven).
    void fn_7100A44290(AkReal32 in_fArg);
    // Starts (or redirects) the play/stop (in_bPlayStop) or the pause/resume transition to in_eTarget; inferred the
    // SDK's CreateTransition (the names are not the original's).
    void fn_7100A43230(bool in_bPlayStop, AkInt64 in_eTarget, TUnk_CtxTransition in_trans);
    // Pause (counted in m_uPauseCount) and resume (in_bAll drops every pause) with a fade (inferred _Pause/_Resume).
    void fn_7100A42F80(TUnk_CtxTransition* in_pTrans);
    void fn_7100A43020(TUnk_CtxTransition* in_pTrans, bool in_bAll);
    // Stops the voice in mode in_eMode (kept in m_eStopMode the first time), fading out when it is playing (inferred
    // _Stop).
    void fn_7100A45720(AkUInt32 in_eMode);
    TUnk_A90F80* fn_7100A44210();  // m_pPlayStopTransition (fn_7100A935A0 reads it)
    TUnk_A90F80* fn_7100A44220();  // m_pPauseResumeTransition
    // The below-threshold behavior (answer) and the virtual queue behavior (out_eQueue), asked of m_pNode once and kept
    // in the +0x303 bits (inferred the SDK's CAkPBI::GetVirtualBehavior; callers fn_7100A94040, TUnk_1CBA30's
    // fn_7100A94560, fn_7100AC8180).
    AkUInt32 fn_7100A44150(AkUInt32& out_eQueue);
    // By that behavior: 2 marks the context m_bForceVirtual, 1 stops the voice in mode in_eMode (fn_7100A45720); the
    // node's fn_7100A4BC60 calls it (inferred the SDK's ForceVirtualize).
    void fn_7100A45B40(AkUInt32 in_eMode);
    // Once (m_bCountedInLimiters): counts the voice in each limiter's m_uCountedVoices and in TUnk_1CBA30's
    // s_uVirtualCount, and in s_uCountB (fn_7100A94000) when its behaviors (fn_7100A44150) are 2 and not 1 (the
    // reverse of fn_7100A45F40's count; callers fn_7100AC6EA0, fn_7100AC8180; role unproven).
    void fn_7100A45C20();
    // Its reverse: once counted, counts the voice out again (fn_7100A94020, fn_7100A93FE0). in_bFlag is not read (the
    // callers in this unit pass false; fn_7100A425A0, fn_7100A428A0, fn_7100AC6EA0 call it).
    void fn_7100A44040(bool in_bFlag);
    // Counts the voice out once: fn_7100A44040, takes it out of its limiters (fn_7100A4B700) and hands m_pNode's slot
    // 38 the record (caller fn_7100A09E00; lead, inferred: the SDK's CAkPBI::DecrementPlayCount).
    void fn_7100A428A0();
    // With no limiters yet: m_pNode's slot 37 (with m_limiters and, for a new instance, the voice), then the global
    // limiter is added and the voice to each limiter, counted when m_bCountedInLimiters is set (caller fn_7100A94BA0;
    // lead, inferred: the SDK's CAkPBI::IncrementPlayCount).
    void fn_7100A42980(bool in_bNewInstance);
    // Replaces m_pCopiedData with a new one holding a copy of in_pData (dropped again when the copy fails; caller
    // fn_7100A84500; role unproven).
    void fn_7100A43760(const TUnk_A462A0Record* in_pData);

public:
    // +0x220: an array the voice gives back to pool 0 when it goes (its destructor's last step before the base's);
    // only the constructor and destructor touch it in this unit, the item type is unproven. Inferred the SDK's
    // CAkPBI::m_ModulatorData; the name is not the original's.
    TUnk_E5BE80Modulators m_modulators;

public:
    // +0x230: the next voice in the renderer's voice list (TUnk_1CBA30::s_voices, unit_7100A924E0; the SDK's
    // pNextLightItem role, inferred; the name is not the original's).
    TUnk_E5BE80* m_pNextVoice;

public:
    // +0x238: the gains the voice is scaled by (the MIDI clip context's m_gains type; fn_71009CA220 keeps it and the voice
    // context level's slot 16, fn_7100A43D40, multiplies the items' gains; the name is not the original's).
    AkNodeArray<TUnk_E57AD0Gain> m_gains;

private:
    AkUInt8 pad_248[0x4];

public:
    // +0x24C: added to the context's value of parameter id 5 (m_fValues[5]) before TUnk_E5F870::fn_7100ACA7C0 turns
    // the sum into a gain (role inferred: the SDK's make-up gain in dB; the name is not the original's).
    AkReal32 m_fMakeUpGainDB;

private:
    AkUInt8 pad_250[0x4];

public:
    // +0x254, +0x258: added to the context's values of parameter ids 2 and 3 (inferred the SDK's pitch and low-pass
    // filter; slot 23 and the context level's slot 15 apply them after the offsets; the constructor zeroes them). The
    // names are not the original's.
    AkReal32 m_fPitchOffset;
    AkReal32 m_fLPFOffset;

public:
    // +0x25C: the block the voice was started with (4-packed, 0x18 bytes; the destructor drops its m_pData reference
    // after m_media's release, fn_7100A423F0). Its m_uC (+0x270) is the id the playing-id registry
    // (TUnk_A56450::fn_7100A57E20) files the voice under. Inferred the SDK's CAkPBI::m_UserParams; the name is not the
    // original's.
    TUnk_E57C70Source m_userParams;

    // The voice's playing id (m_userParams.m_uC; inferred the SDK's CAkPBI::GetPlayingID; the name is not the original's).
    AkUInt32 GetPlayingID() const { return m_userParams.m_uC; }
    // The voice's rate (m_fRate; TUnk_E5F870::fn_7100AC55F0 scales its look-ahead frames by it; the name is not the
    // original's).
    AkReal32 GetRate() const { return m_fRate; }

private:
    AkUInt8 pad_274[0x4];

public:
    // +0x278, +0x280: the running play/stop and pause/resume transitions (fn_7100A43230 starts them, slot 6 drops
    // them when they end; inferred the SDK's m_PBTrans; the names are not the original's).
    TUnk_A90F80* m_pPlayStopTransition;
    TUnk_A90F80* m_pPauseResumeTransition;

private:

public:
    // +0x288: the indexed object the parameters name at +0x8 (the constructor stores it; TUnk_E5A360's constructor adds
    // a reference and its destructor releases it). A node's indexable base: fn_7100A44150 hands it to m_pNode's slot 86
    // (fn_7100A53120). Inferred the SDK's CAkPBI::m_pInstigator role (unproven); the name is not the original's.
    TUnk_E54428* m_pInstigator;

    // +0x290: the constructor's in_pSource (the source nodes read its id and media kind; inferred the SDK's
    // CAkPBI::m_pSource; the name is not the original's).
    TUnk_A6F9E0* m_pSource;

public:
    // +0x298: the node the voice forwards to while set (fn_7100A43E50, fn_7100A43E70, fn_7100A45820, fn_7100A45830
    // call its members fn_7100AC9320, fn_7100AC9420, fn_7100AC88A0, fn_7100AC9B20 in unit_7100ABA820 when it is not
    // null; the constructor and slot 18 clear it). Inferred the SDK's CAkPBI::m_pCbx; the names are not the original's.
    TUnk_E5F870* m_pSourceNode;

    // What the node slots of unit_7100A6F280 call on their voices: fn_7100A45830 (slot 3) and fn_7100A43E70 (slot 34)
    // forward to m_pSourceNode's fn_7100AC9B20 / fn_7100AC9420 when it is set; fn_7100A45F40 (slot 30) walks the
    // array at +0x370 (roles unproven).
    void fn_7100A45830();
    void fn_7100A43E70();
    void fn_7100A45F40();
    // Whether the voice is stopped for a bank whose media slot in_pSlot is unloaded: true when the voice plays media
    // of that slot that it cannot move (fn_7100A458A0 false), else m_pSourceNode's answer (fn_7100A949A0 stops the
    // voices it is true for; role inferred).
    bool fn_7100A45840(TUnk_9EB7D0* in_pSlot);
    // Moves m_media onto the bank manager's current media of the source when m_pSourceNode allows it
    // (fn_7100ACA600), the data is the same (fn_7100A0E9E0) and the node relocates (fn_7100ACA6A0); true when it did
    // (role inferred).
    bool fn_7100A458A0();
    // The media at in_pData is moving: unless it is not the voice's (or it is and fn_7100A458A0 moved the handle) and
    // m_pSourceNode refuses (fn_7100ACA500 with in_bRelocate), false; else the voice stops at once (fn_7100A42E70, no
    // fade; in_bResetOffset zeroes m_uPendingOffset and keeps the stop mode) and the audio manager drops the node's
    // play (fn_71009E1280); true (role inferred).
    bool fn_7100A459F0(const AkUInt8* in_pData, bool in_bRelocate, bool in_bResetOffset);
    // Slots 2, 32 and 33 of those nodes pass their arguments on: fn_7100A45820 and fn_7100A43E50 forward them to
    // m_pSourceNode's fn_7100AC88A0 / fn_7100AC9320 when it is set; fn_7100A43E40 keeps the flag in m_uSourceFlag.
    void fn_7100A45820(AkUInt32 in_uID);
    void fn_7100A43E40(bool in_bFlag);
    void fn_7100A43E50(AkUInt32 in_uValue, bool in_bFlag);

public:
    // +0x2A0: the media's format (the source plug-in node's Init fills it; its seek reads the sample rate) (the name
    // is not the original's).
    AkAudioFormat m_mediaFormat;

protected:
    AkReal32 m_fRate;  // +0x2AC: 1.0 by default; a time over it gives the pending offset (the name is not the original's)

public:
    // +0x2B0: 1.0 by default; the transition update for targets 0x1000000/0x2000000 sets it (fn_7100A43E80; inferred
    // the SDK's play/stop fade ratio; the name is not the original's).
    AkReal32 m_fPlayStopFade;
    // +0x2B4 (public: the context level's slot 16 reads it through GetVoice()).
    AkReal32 m_fLevel;  // +0x2B4: 1.0 by default, set back to 1.0 by TUnk_E54EE0's slot 35 (the name is not the original's)

private:
    AkUInt8 pad_2B8[0x44];

public:
    union {
        AkUInt32 m_uFrameOffset;  // +0x2FC: the constructor's last argument (the name is not the original's)
        // The same field read as a fraction of the source's duration when bit 1 of m_eOffsetState is set (the
        // source plug-in node's seek) (the name is not the original's).
        AkReal32 m_fOffsetRatio;
    };

public:
    AkUInt16 m_uLoopCount;  // +0x300: the source nodes read it as their loop count (the name is not the original's)

public:
    // +0x302..+0x306: one run of bit fields (read and written as 32 bits at +0x302 and 8 bits at +0x306);
    // fn_7100A433C0 and fn_7100A42E70 test bits 20 and 22 of +0x302.
    // +0x302 bits 0..2: 0 playing, 1 paused, 2 stopped (TUnk_E5A360's slot 3 sets 2 when its play/stop transition
    // cannot be added, 1 when a playing voice is paused without a pause/resume transition; inferred the SDK's
    // m_eInitialState; the name is not the original's).
    AkUInt8 m_eInitialState : 3;
    // +0x302 bits 3..6: set to 0, 1 or 3 by fn_7100A442B0/A442D0/A442F0 (the TUnk_E5FD28 sources) and fn_7100A44310
    // (role unproven; the name is not the original's).
    AkUInt8 m_eSourceState : 4;
    AkUInt8 pad_302_7 : 1;
    // +0x303 bits 0..2 and 3..6 (bits 8..14 of the run): the out value and the answer of m_pNode's fn_7100A4A820 (an
    // answer of 3 becomes 2 or 1 by m_pNode's slot 86), kept by fn_7100A44150 the first time; bit 7 (bit 15) marks them
    // kept. Inferred the SDK's virtual queue / below-threshold behaviors (the node's own field names have them the other
    // way round); the names are not the original's.
    AkUInt8 m_eVirtualQueueBehavior : 3;
    AkUInt8 m_eBelowThresholdBehavior : 4;
    AkUInt8 m_bVirtualBehaviorKept : 1;
    // +0x304 bit 0 (bit 16 of the run): set by command 3, cleared by command 4 with argument 1 (fn_7100A44330; role
    // unproven; the name is not the original's).
    AkUInt8 m_bCommand3Seen : 1;
    AkUInt8 pad_304_1 : 1;
    // +0x304 bit 2 (bit 18): set by slot 0's normal stop (fn_7100A433C0), which clears m_bCommand3Seen with it
    // (inferred the SDK's m_bNeedNotifyEndReached; the name is not the original's).
    AkUInt8 m_bNotifyEndPending : 1;
    // +0x304 bit 3 (bit 19): set by command 4 with argument 1 (fn_7100A44330; role unproven; the name is not the
    // original's).
    AkUInt8 m_bCommand4Seen : 1;
    // +0x304 bit 4 (bit 20 of the run): set by slot 0 (fn_7100A433C0) the first time it runs; TUnk_E5A360's slot 0
    // does nothing once it is set (inferred the SDK's CAkPBI::m_bWasStopped role; the name is not the original's).
    AkUInt8 m_bWasStopped : 1;
    // +0x304 bit 5 (bit 21): set when fn_7100A45720 fades the voice out; bit 6 (bit 22): set by the pause (slot 24,
    // fn_7100A434F0), cleared by the resume (slot 25, fn_7100A435C0); fn_7100A45720 stops a paused voice at once
    // (inferred the SDK's m_bWasPaused; the names are not the original's).
    AkUInt8 m_bStopFading : 1;
    AkUInt8 m_bPaused : 1;
    // +0x304 bit 7 (bit 23): set the first time fn_7100A42AC0 runs, which then calls the context's fn_71009FA480
    // (role unproven; the name is not the original's).
    AkUInt8 m_bLoopCountRead : 1;
    // +0x305 bit 0 (bit 24): set with m_eStopMode (bits 25..27) the first time fn_7100A45720 runs (roles unproven; the
    // names are not the original's).
    AkUInt8 m_bStopModeSet : 1;
    AkUInt8 m_eStopMode : 3;
    // +0x305 bit 4 (bit 28): set by fn_7100A428A0 the first time it counts the voice out of its node (slot 38); it does
    // nothing once set (inferred the SDK's m_bWasPlayCountDecremented role; the name is not the original's).
    AkUInt8 m_bPlayCountReleased : 1;
    // +0x305 bit 5: copied to the streamed source's m_bWaitBuffering (TUnk_E5F058::fn_7100AAF5D0; role unproven).
    AkUInt8 m_bWaitBuffering : 1;
    AkUInt8 m_eOffsetState : 2;   // 1 once the offsets are set (the name is not the original's)
    AkUInt8 m_bOffsetsStale : 1;  // +0x306 bit 0: cleared when the offsets are set (the name is not the original's)
    // +0x306 bit 1: TUnk_1CBA30::fn_7100A933F0 lets the nodes kick other voices for this one only while it is clear
    // (role unproven; the name is not the original's).
    AkUInt8 m_bNoKick : 1;
    // +0x306 bit 2: fn_7100A45F40 counts each limiter's m_uCountedVoices down when set (role unproven; the name is not
    // the original's).
    AkUInt8 m_bCountedInLimiters : 1;
    // +0x306 bit 3: set by fn_7100A43230 when it starts a play transition (target 0x1000000; role unproven; the name is
    // not the original's).
    AkUInt8 m_bPlayFading : 1;
    // +0x306 bits 4..6: the resampling node (TUnk_E5F9F8::fn_7100ACAF40) sets its pitch without interpolation while
    // any is set (role unproven; the name is not the original's).
    AkUInt8 m_uPitchNoRamp : 3;
    // +0x306 bit 7: from bit 1 of the parameters' +0x2F0 byte; fn_7100A44420's record kind is 0 without it (role
    // unproven; the name is not the original's).
    AkUInt8 m_bKeepsKind : 1;

private:
    AkUInt8 pad_307[0x1];

public:
    AkReal32 m_fPriority;  // +0x308: the source plug-in node hands it out as an integer (the name is not the original's)

private:
    AkUInt8 pad_30C[0x8];

public:
    // +0x314, +0x318: the priority before the distance offset and the offset reached at the attenuation's last
    // distance (fn_7100A45200; inferred the SDK's AkPriorityStruct; the names are not the original's).
    AkReal32 m_fBasePriority;
    AkReal32 m_fDistanceOffset;

public:
    AkUInt32 m_uPauseCount;  // +0x31C: fn_7100A42F80 counts it up, fn_7100A43020 down (the name is not the original's)
    AkUInt32 m_uSeekPosition;  // +0x320 (the name is not the original's)

private:
    AkUInt8 pad_324[0x4];

public:
    // +0x328: the bank manager's handle on the source's in-memory media (the destructor releases it, fn_71009EB340;
    // TUnk_E5FD28's fn_7100ACD560 has g_pBankManager fill it for media kind 3 and starts slot 13 on its data and size;
    // the name is not the original's).
    TUnk_9EB340 m_media;

private:
    AkUInt8 pad_348[0x4];

public:
    TUnk_E5BE80Event m_event;  // +0x34C: handed out by value by the source plug-in node (the name is not the original's)

private:
public:
    // +0x358: the MIDI note the voice plays for (from its parameters, a reference added; the name is not the
    // original's).
    TUnk_9CD6A0* m_pNote;

public:
    TUnk_A46230* m_pCopiedData;  // +0x360: made by fn_7100A43760 (the name is not the original's)

public:
    TUnk_1CBAC8List m_limiters;  // +0x368: the limiters the voice is in (unit_7100A48490.h)

public:
    AkUInt32 m_uPendingOffset;  // +0x380: -1 when none (the name is not the original's)

private:
    AkUInt8 pad_384[0x4];
};

inline TUnk_E5BE80* TUnk_A44420::GetVoice() {
    return static_cast<TUnk_E5BE80*>(this);
}

// table 0x7100E5A360: a voice for kind-1 parameters (constructor fn_7100A099E0, unit_7100A099B0: the voice's with
// in_uFlag 0, then the block at params +0x88); 0x3E8 bytes, made from pool 0 by the random/sequence container's slot
// fn_7100A466E0. Inferred the SDK's continuous voice; the name is not the original's.
class TUnk_E5A360 : public TUnk_E5BE80 {
public:
    TUnk_E5A360(AkNodeVoiceParams& in_rParams, AkNodeVoiceSound* in_pSound, TUnk_A6F9E0* in_pSource,
                const AkNodeVoicePriority& in_rPriority);
    // Slot 0 (fn_7100A0AC90): once (m_bWasStopped), gives the continuation list back, then the voice's slot 0.
    void fn_7100A433C0(AkUInt32 in_eReason, bool in_bFlag) override;
    // fn_7100A09CA0: releases m_pInstigator and the continuation list.
    ~TUnk_E5A360() override;
    // Slot 3 (fn_7100A09B70, thunk fn_7100A09C90): the voice's, then adds the voice to its running transitions (a
    // fade notice, slot 26, for each one added; inferred the SDK's CAkContinuousPBI::Init).
    AKRESULT fn_7100A422C0() override;
    bool fn_710097BC00() override;  // slot 5 (fn_7100A0B040): true here
    // slot 10 (fn_7100A0A300): the voice's fn_7100A436B0 once fn_7100A0A360 answers true.
    void fn_7100A436B0(AkInt32 in_iTimeMs, bool in_bFlag) override;
    // slot 11 (fn_7100A0A460): the voice's fn_7100A43720 once fn_7100A0A360 answers true.
    void fn_7100A43720(AkReal32 in_fRatio, bool in_bFlag) override;

    // False when a random/sequence container (type 5) up the node's parents is in mode 1, 2 or 5; else true unless
    // one is in mode 4 (m_bForceContinue still answers true). Gates slots 10 and 11 (role unproven).
    bool fn_7100A0A360();

    // Slot 16 (fn_7100A0B020): keeps in_bFlag in m_bSlot16Flag (role unproven).
    void fn_7100A44230(bool in_bFlag) override;
    // Slot 30, the class's own (0x314 bytes, not written): walks the continuation list's items unless bit 6 of
    // +0x3E0 is set (role unproven).
    virtual void fn_7100A0A4C0(bool in_bFlag);

    // +0x388: the continuation list the parameters' block (+0x88) holds at +0x18, a reference added (inferred the SDK's
    // CAkContinuousPBI::m_pContinuationList role; the name is not the original's).
    TUnk_A06E20* m_pContinuationList;

private:
    AkUInt8 pad_390[0x4C];

public:
    // +0x3DC: the +0x20 word of the list item last taken (slot 30), handed to a slot of the node; slot 0 clears it
    // (role unproven; the name is not the original's).
    AkUInt32 m_uItemValue;
    AkUInt8 pad_3E0_0 : 4;
    // +0x3E0 bit 4: fn_7100A0A360 answers true when it is set, whatever the parent containers' modes (role unproven;
    // the name is not the original's).
    AkUInt8 m_bForceContinue : 1;
    AkUInt8 m_bSlot16Flag : 1;  // +0x3E0 bit 5: slot 16's flag (role unproven; the name is not the original's)
    // +0x3E0 bit 6: set by slot 0 when it gives the continuation list back; slot 30 then leaves the list alone (role
    // unproven; the name is not the original's).
    AkUInt8 m_bListReleased : 1;
    AkUInt8 pad_3E0_7 : 1;

private:
    AkUInt8 pad_3E1[0x7];
};

// table 0x7100E54EE0: a voice that is also a child context (constructor fn_710097AFC0, destructor fn_710097B0A0);
// 0x3D0 bytes. Its new primary slots (30..40) implement TUnk_E54098's slots and the voice context's slot 7.
class TUnk_E54EE0 : public TUnk_E5BE80, public TUnk_E54098 {
public:
    ~TUnk_E54EE0() override;
    void fn_7100A433C0(AkUInt32 in_eReason, bool in_bFlag) override;
    AKRESULT fn_7100A422C0() override;
    void fn_7100A425A0(bool in_bFlag) override;
    void fn_7100A436B0(AkInt32 in_iTimeMs, bool in_bFlag) override;
    void fn_7100A43720(AkReal32 in_fRatio, bool in_bFlag) override;
    void fn_7100A43800(AkNodeParamTarget* io_pTarget, AkUInt32 in_paramID, AkUInt32 in_uArg2, AkReal32 in_fValue,
                       AkReal32 in_fArg) override;
    AKRESULT fn_7100A45810() override;
    void fn_7100A445A0(TUnk_A445A0Params* in_pParams) override;
    AkUInt32 fn_7100A099C0() override;

    void fn_710097B7C0(AkUInt32 in_uTime) override;
    AkUInt64 fn_71009FD660() const override;
    void fn_710097BC70() override;
    void fn_710097B590(AkUInt32 in_uTime) override;
    void fn_710097B6B0() override;
    void fn_710097B6E0() override;
    void fn_710097B7E0(void* in_pOwner, AkReal32 in_fValue) override;
    void fn_710097B8A0(AkUInt32 in_paramID, AkReal32 in_fValue) override;
    void fn_710097BC80() override;
    void fn_710097B780() override;
    void fn_710097B7A0() override;
    // Applies a track curve's value of kind in_eKind (0..4; unit_7100979E10, 0x214 bytes, not written; TUnk_E56BF8's
    // fn_710098F600/F700 call it).
    void fn_710097B370(AkUInt32 in_eKind, AkReal32 in_fValue);
    // Unless the offsets are already set or the source keeps its start: moves the seek position and the frame offset
    // to the nearest multiple of the voice's frame length (g_uNumSamplesPerFrame at m_fRate, rounded), up when the
    // frame offset is shorter than the remainder, and marks the offsets set; then sets m_bPlayFading (TUnk_E56BF8's
    // fn_710098F700 calls it; inferred, the SDK's CAkMusicPBI::FixStartPosition).
    void fn_710097B8E0();

private:
    AkUInt8 pad_3A0[0x20];
    AkReal32 m_fValueA;  // +0x3C0 (the name is not the original's)
    AkReal32 m_fValueB;  // +0x3C4 (the name is not the original's)
    AkUInt8 m_bNoPendingOffset : 1;  // +0x3C8 bit 0: slot 28 then answers -1 (the name is not the original's)
    AkUInt8 pad_3C8_1 : 7;
    AkUInt8 pad_3C9[0x7];
};

// The base of small polymorphic objects of the music contexts (tables lbl_7100E56830, lbl_7100E56858, lbl_7100E56880,
// lbl_7100E56D40 and TUnk_E56D18, 0x18 bytes, and TUnk_E56CF0): an empty inline destructor (its one copy fn_710098CCD0
// is slot 0 of the tables without a destructor of their own) and a kind slot (TUnk_E56D18 answers 3, TUnk_E56CF0 0).
// A track context keeps them in its TUnk_CtxRuleList, linked through m_pNext (fn_710098CF00 walks it). No table of
// its own was seen (abstract, inline constructor). The name is not the original's.
class TUnk_CtxRuleBase {
public:
    virtual ~TUnk_CtxRuleBase() {}
    virtual AkUInt32 fn_710098CCC0() = 0;  // slot 2: the kind (named after lbl_7100E56858's entry)

    TUnk_CtxRuleBase* m_pNext;  // +0x8: the next one in the list (role name)
    // +0x10: a chain position (TUnk_E565A0::fn_710098AEA0 of the item, or fn_710098C760's argument); fn_710098C760
    // replaces the kind-1 entries at or after its own (role unproven).
    AkInt32 m_iPosition;
};

// table 0x7100E568A8 (constructor fn_710098CD00, destructor fn_710098CD20, deleting destructor fn_710098CD40;
// unit_710098CD00; 0x18 bytes): a list of TUnk_CtxRuleBase entries (+0x8 the last, +0x10 the first, the same order
// as TUnk_E565A0's chain). The name is not the original's.
// Its list part is a base without a table: the constructor clears +0x10 before it stores the table (inferred: the
// SDK's AkListBare with a last policy, the policy's m_pLast first). The name is not the original's.
struct TUnk_CtxRuleChain {
    TUnk_CtxRuleChain() : m_pLast(0), m_pFirst(0) {}

    // Links in_pItem between in_pPrev (the head without one) and in_pNext.
    void Insert(TUnk_CtxRuleBase* in_pPrev, TUnk_CtxRuleBase* in_pNext, TUnk_CtxRuleBase* in_pItem) {
        in_pItem->m_pNext = in_pNext;
        if (in_pPrev) {
            in_pPrev->m_pNext = in_pItem;
        } else {
            m_pFirst = in_pItem;
        }
    }

    void AddLast(TUnk_CtxRuleBase* in_pItem) {
        in_pItem->m_pNext = 0;
        if (!m_pFirst) {
            m_pFirst = in_pItem;
        } else {
            m_pLast->m_pNext = in_pItem;
        }
        m_pLast = in_pItem;
    }

    // Unlinks the first entry (the list must not be empty).
    void RemoveFirst() {
        TUnk_CtxRuleBase* pFirst = m_pFirst;
        if (pFirst->m_pNext) {
            m_pFirst = pFirst->m_pNext;
        } else {
            m_pLast = 0;
            m_pFirst = 0;
        }
        pFirst->m_pNext = 0;
    }

    TUnk_CtxRuleBase* m_pLast;   // +0x8 of the list
    TUnk_CtxRuleBase* m_pFirst;  // +0x10 of the list
};

class TUnk_CtxRuleList : public TUnk_CtxRuleChain {
public:
    TUnk_CtxRuleList();
    virtual ~TUnk_CtxRuleList();
    // Adds an entry before the first one with a later position (at the end without one).
    void fn_710098CD80(TUnk_CtxRuleBase* in_pRule);
    // Takes the first entry out when its position is at most in_iTime + in_iFrames: 45 with it in out_pRule, else
    // 17 and null (TUnk_E56738::fn_710098BD00 and fn_710098F700 call it; roles inferred).
    AKRESULT fn_710098CE20(AkInt32 in_iTime, AkInt32 in_iFrames, TUnk_CtxRuleBase*& out_pRule);
    // Removes and destroys (pool 0) the kind-1 entries that hold in_pChild (unit_710098CF00, not written).
    void fn_710098CF00(TUnk_E54098* in_pChild);
    // Destroys (pool 0) every entry and empties the list (TUnk_E56738::fn_710098C400 and TUnk_E56BF8's slot 15 call
    // it).
    void fn_710098CE80();
};

// table 0x7100E56810: the rule list a track context holds at +0x60 (its constructor stores the table over
// TUnk_CtxRuleList's; nothing but the destructors: the complete one is TUnk_CtxRuleList's, the deleting one is
// fn_710098CBC0). The name is not the original's.
class TUnk_E56810 : public TUnk_CtxRuleList {};

// table 0x7100E56738 (constructor fn_710098B970 over TUnk_E53FC0's, destructor fn_710098BA20; unit_710098AC20): a
// context of a music track node (fn_710097CA50 creates it, pool 0, 0xA0 bytes; node at +0x78), played by one item of
// its parent's chain (m_pItem). Lead (inferred): the SDK's CAkSubTrackCtx-like track context.
class TUnk_E56D68;
class TUnk_E56738 : public TUnk_E53FC0 {
public:
    TUnk_E56738(TUnk_E551D8* in_pNode, TUnk_E565A0* in_pParent);  // fn_710098B970
    // Starts the context for in_pGameObj with in_rUserParams (unit_710098AC20, not written; the segment's
    // fn_710097CA50 calls it right after the constructor).
    AKRESULT fn_710098BB60(TUnk_A70410* in_pGameObj, TUnk_E57C70Source& in_rUserParams);
    ~TUnk_E56738() override;                                      // fn_710098BA20
    void fn_710097B6B0() override;                                // slot 3: the base's, then the item's
    void fn_710097B7E0(void* in_pOwner, AkReal32 in_fValue) override;  // slot 5: the base's
    AkUInt32 fn_710097EEE0(AkUInt32 in_uValue) override;  // slot 13: the node id, else the parent's answer
    void fn_71009739F0() override;                        // slot 14: the base's, then fn_710098C000
    // Slot 15 (fn_710098C1C0): counted up, empties the rules, detaches its chain item, then the base's.
    void fn_7100973B40() override;

    // A switch watcher of the context (TUnk_E56D68, unit_710098CF00) took a new value (fn_710098C400, not written).
    void fn_710098C400(TUnk_E56D68* in_pWatcher);
    void fn_710098C000();      // slot 14's work (not written)
    AkInt32 fn_710098CB30();   // the item's place in the parent's chain plus the node's first item position
    void fn_710098C270(TUnk_E54098* in_pChild);  // drops the kind-1 rules on in_pChild (m_rules.fn_710098CF00)
    // The context's own frame work (in_iTime relative to its item; unit_710098AC20, not written): the chain item
    // runs it while the context plays and is not paused.
    void fn_710098BC40(AkInt32 in_iTime, AkUInt32 in_uFrames, AkReal32 in_fSpeed);
    // The first part of fn_710098BC40's frame (0x210 bytes, not written; it creates the switch track contexts,
    // TUnk_E56BF8::fn_710098EBF0; role unproven).
    void fn_710098BD00(AkInt32 in_iTime, AkUInt32 in_uFrames);
    // A position for in_iValue (unit_710098AC20, not written); the chain item's fn_71009719A0 uses it.
    AkInt32 fn_710098BF20(AkInt32 in_iValue);
    // The game object, play parameters, playing id and shared value of the tree's shared object, read through the
    // parent chain context's (m_pShared +0x30 / m_params / m_params.m_uC / +0x40). Members of this class, not of
    // TUnk_E54098: their callers pass a track context (TUnk_E56D68's m_pCtx, TUnk_E56BF8's parent).
    TUnk_A70410* fn_710098BC20();
    const TUnk_E57C70Source* fn_710098BC30();
    AkUInt32 fn_710098CB20();
    AkUInt32 fn_710098CB70();

    // The parent as the chain context the constructor took (the base keeps it as a TUnk_E53FC0; role name, not the
    // original's).
    TUnk_E565A0* parentCtx() const { return static_cast<TUnk_E565A0*>(m_pParent); }

    TUnk_E56810 m_rules;               // +0x60: the context's rules (fn_710098C000 / fn_710098C760 add them; role name)
    TUnk_E551D8* m_pNode;              // +0x78: referenced while the context lives (the name is not the original's)
    TUnk_ChainItem* m_pItem;           // +0x80: the chain item that plays the context (set by the item's constructor)
    TUnk_E56D68* m_pFirstWatcher;      // +0x88: the switch watchers (destructor: fn_7100990350 each; role name)
    AkInt32 m_iEndOffset;              // +0x90: added to the item's time for slot 26's second value (role unproven)
    bool m_bRulesSet;                  // +0x94: fn_710098C000 sets it first (role unproven)

private:
    unsigned char pad_95[0xB];
};

// The music node kinds the music engine's bank reader fn_7100978870 reads through TUnk_9F3320::fn_71009F0760 (chunk
// types 10, 12 and 13; their copies of AkIndexItem::fn_71009F3FA0 test the type numbers 10, 12 and 11).
template <>
struct TUnk_9F3FA0Traits<TUnk_E551D8> {
    static TUnk_E551D8* Create() { return TUnk_E551D8::fn_710097C3A0(); }
    static const AkUInt32 kType = 10;
    static const AkUInt32 kIndex = 0;
    static AKRESULT SetInitialValues(TUnk_E551D8* in_pObj, AkUInt8*& io_pData, AkUInt32& io_uSize) {
        return in_pObj->fn_710097C3E0(io_pData, io_uSize);
    }
};
template <>
struct TUnk_9F3FA0Traits<TUnk_E55600> {
    static TUnk_E55600* Create() { return TUnk_E55600::fn_710097DB10(); }
    static const AkUInt32 kType = 12;
    static const AkUInt32 kIndex = 0;
    static AKRESULT SetInitialValues(TUnk_E55600* in_pObj, AkUInt8*& io_pData, AkUInt32& io_uSize) {
        return in_pObj->fn_710097DB50(io_pData, io_uSize);
    }
};
template <>
struct TUnk_9F3FA0Traits<TUnk_E54A90> {
    static TUnk_E54A90* Create() { return TUnk_E54A90::fn_710097A0A0(); }
    static const AkUInt32 kType = 11;
    static const AkUInt32 kIndex = 0;
    static AKRESULT SetInitialValues(TUnk_E54A90* in_pObj, AkUInt8*& io_pData, AkUInt32& io_uSize) {
        return in_pObj->fn_710097A0E0(io_pData, io_uSize);
    }
};

#endif
