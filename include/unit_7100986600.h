#ifndef UNIT_7100986600_H
#define UNIT_7100986600_H

#include "unit_7100979E10.h"
#include "unit_710097EF80.h"  // TUnk_97EF00 (the window adds up its stacked items' offsets inline)

// Wwise (Audiokinetic) 2024.1 code of unit_7100986600 with no symbols or RTTI: known by its table only; the field
// names are roles, none is the original's.

// TUnk_E56578 (the play-list node with children) is declared in unit_7100979E10.h (the track holds one).

// What TUnk_986F70::fn_7100988FC0 returns: a counted block, released when it goes (the original returns it through
// x8, so it has a destructor; TUnk_E56A60's slot 39 inlines it). Role name, not the original's.
struct TUnk_988FC0Ref {
    ~TUnk_988FC0Ref() {
        if (m_block.m_pBlock && --*m_block.m_pBlock == 0) {
            fn_710096C3B0(m_block.m_pool, m_block.m_pBlock);
        }
    }

    TUnk_CtxBlock m_block;
};

// A new play-list info for a play-list node's mode (0/1: sequence TUnk_E5CE68, 2/3: random TUnk_E5CE20 for in_uCount
// items, set up for in_uValue); null without items, for another mode or when it cannot be made. A free function of the
// unit (the first argument is the mode, no object); called by fn_7100986C40 and fn_7100989420.
TUnk_PlaylistInfo* fn_7100986E80(AkUInt32 in_eMode, AkUInt16 in_uCount, AkUInt16 in_uValue);
// A new play-list info for in_pNode's mode and children (sequence for modes 0/1, random for 2/3 set up with the node's
// avoid-repeat count and, when it uses weights, its children's weights); null without children or memory. Takes no
// walker (x0 is the node): a free function of the unit (not written, 0x1C8 bytes; fn_7100986740 and fn_7100987420
// call it).
TUnk_PlaylistInfo* fn_7100986900(TUnk_E56578* in_pNode);

// The walker's three arrays (role names, not the original's): a level of the walk down the play-list (0x20 bytes; the
// play-list info it holds is destroyed through slot 2 unless the kind is 1 or 3), a kept play-list info (0x18 bytes)
// and a counted block (0x10 bytes, released and cleared when the item goes).
class TUnk_986F70;
struct TUnk_WalkerLevel {
    // Built empty (fn_7100989780 and the levels' grow loop fn_7100989D60 clear these three).
    TUnk_WalkerLevel() : m_uLoop(0), m_uFlags(0), m_pInfo(0) {}

    // Writes the level: its node's id, its node's mode (a byte), for modes 0 and 2 the child count and the info's
    // history, then m_uLoop and the two low bits of m_uFlags.
    AKRESULT fn_7100986AD0(AK::IWriteBytes* in_pWriter);
    // Reads the level fn_7100986AD0 wrote: the node is io_pNode when the id is its own, else its child with that id
    // (io_pNode moves down to it); kinds 1 and 3 take the walker's kept play-list info for the id, the others read a
    // new one (fn_7100986E80, then its history); then m_uLoop and the two flag bits. AK_Fail when a read fails or the
    // node or info is missing (called by TUnk_986F70::fn_7100989780 with the walker; not written, see the lane notes).
    AKRESULT fn_7100986C40(AK::IReadBytes* in_pReader, TUnk_E56578*& io_pNode, TUnk_986F70* in_pWalker);

    AkUInt32 m_eKind;  // +0x0 (role unproven)

private:
    AkUInt8 pad_4[0x4];

public:
    TUnk_E56578* m_pNode;   // +0x8: the play-list node the level walks (role name)
    AkUInt16 m_uLoop;       // +0x10: written as a u16 (role unproven)
    AkUInt8 m_uFlags : 2;   // +0x12: two flag bits kept (a 2-bit field: the constructor clears it with and 0xfc; role unproven)

private:
    AkUInt8 pad_13[0x5];

public:
    TUnk_PlaylistInfo* m_pInfo;  // +0x18
};
// The value m_infos keeps per play-list node id (the key, +0x0 of the map's item, is the node's id: written first by
// fn_7100989620). Built empty (the map's grow loop fn_7100989A60 and fn_7100989420's add clear both fields).
struct TUnk_WalkerInfo {
    TUnk_WalkerInfo() : m_pInfo(0), m_uCount(0) {}

    TUnk_PlaylistInfo* m_pInfo;  // +0x8 of the item
    AkUInt16 m_uCount;           // +0x10 of the item: the item count the info is written / read for (role name)
};
struct TUnk_WalkerBlock {
    // Empty: no block, pool -1 (the array's grow loop fn_7100989C20 builds each new item so before assigning it).
    TUnk_WalkerBlock() {
        m_block.m_pBlock = 0;
        m_block.m_uSize = 0;
        m_block.m_pool = -1;
    }
    // Holds one more count of in_block (fn_7100988DA0 keeps a walk block so).
    explicit TUnk_WalkerBlock(const TUnk_CtxBlock& in_block) {
        m_block.m_pBlock = in_block.m_pBlock;
        m_block.m_uSize = in_block.m_uSize;
        m_block.m_pool = in_block.m_pool;
        if (m_block.m_pBlock) {
            ++*m_block.m_pBlock;
        }
    }
    ~TUnk_WalkerBlock() { Release(); }
    // Drops the held block, then holds in_rOther's with one more count (fn_7100989C20's copy loop).
    TUnk_WalkerBlock& operator=(const TUnk_WalkerBlock& in_rOther) {
        Release();
        m_block.m_pBlock = in_rOther.m_block.m_pBlock;
        m_block.m_uSize = in_rOther.m_block.m_uSize;
        m_block.m_pool = in_rOther.m_block.m_pool;
        if (m_block.m_pBlock) {
            ++*m_block.m_pBlock;
        }
        return *this;
    }
    // Counts the block down (freed at zero) and clears it.
    void Release() {
        if (m_block.m_pBlock && --*m_block.m_pBlock == 0) {
            fn_710096C3B0(m_block.m_pool, m_block.m_pBlock);
        }
        m_block.m_pBlock = 0;
        m_block.m_uSize = 0;
    }

    TUnk_CtxBlock m_block;
};

// A playlist walker (constructor fn_7100986F70, destructor fn_7100986FA0, both out of line in this unit); 0x58 bytes,
// held by the sequence context TUnk_E56A60 at +0x98 (lead, inferred: the SDK's CAkRSIterator). Placeholder members
// keep their addresses; role names, not the original's.
class TUnk_986F70 {
public:
    TUnk_986F70();
    ~TUnk_986F70();
    void fn_71009875C0();  // empties the walker (TUnk_E56A60's destructor calls it first)
    void fn_71009878C0();  // TUnk_E56A60's slot 17 forwards to it
    // The first kept block, taken out of m_blocks ({0, 0, -1} when there is none); a walker restored from it
    // (fn_71009872D0) hands its kept play-list infos back to the track (TUnk_E54A90::fn_710097AC40) until one fails.
    // TUnk_E56A60's slot 39 hands the block to its parent's slot 20.
    TUnk_988FC0Ref fn_7100988FC0();
    // Keeps the walk as it is now: fn_7100988EF0's block added to m_blocks, then fn_71009878E0 (TUnk_E56A60::fn_710098E090
    // calls it).
    void fn_7100988DA0();
    // The kept play-list info for in_pNode (modes 1 and 3): the one in m_infos for its id, else a copy of the track's
    // for its child count (slot 4), else a new one (fn_7100986900), kept in m_infos; null when it cannot be made.
    TUnk_PlaylistInfo* fn_7100986740(TUnk_E56578* in_pNode);
    // Pushes a level for in_pNode: its mode, its loop count (drawn between its loop bounds when it has them), the two
    // flags and its play-list info (kept for modes 1 and 3, else a new one, destroyed again when the level cannot be
    // added); AK_Fail without an info or room.
    AKRESULT fn_7100987420(TUnk_E56578* in_pNode);
    // The next child index of io_level's node (sequence: in order, counting the level's loops down; random:
    // fn_7100988460), then the client's choice (TUnk_A56450::fn_7100A57100, kept when it is in range); out_bDone when
    // the level has no more children to give (not written: lane v151 wip, the mode range test).
    AkUInt16 fn_71009877A0(TUnk_WalkerLevel& io_level, bool& out_bDone);
    // The random levels' next child index (not written, 0x25C bytes: TUnk_E5CE20 weights / avoid-repeat list).
    AkUInt16 fn_7100988460(TUnk_WalkerLevel& io_level, bool& out_bDone);
    // Forwards to fn_71009878E0 (fn_710098E430 calls it on the context's walker at +0x98).
    void fn_7100988FB0();
    void fn_71009878E0();  // not written (0x330 bytes; fn_7100988DA0 and fn_7100988FB0 call it)
    // The walk written into a new block (fn_7100989100 twice: counted, then into a pool-0 buffer reserved to that
    // size); {0, 0, -1} when a write fails. The block's first word is fn_7100989100's leading 1 (the count the
    // block's holders count down; inferred).
    TUnk_988FC0Ref fn_7100988EF0();
    // Restores the walk from a kept block (the third argument of TUnk_E56A60's slot 38 is a TUnk_CtxValue: it reads the
    // block's size at +0x10 and passes its block at +8 here): true when fn_71009892F0 succeeds.
    bool fn_7100989290(const TUnk_CtxBlock& in_block);
    // Restores only the walk's head and its kept play-list infos from a block fn_7100988EF0 wrote (the levels are left
    // alone): false when a read fails.
    bool fn_71009872D0(const TUnk_CtxBlock& in_block);
    // Reads the walk back: a word that is not kept, m_uSegmentID, m_uPlaylistItemID, m_bValid (a byte), m_iLoopCount,
    // then the kept play-list infos (fn_7100989420) and the levels (fn_7100989780).
    AKRESULT fn_71009892F0(AK::IReadBytes* in_pReader);
    // Reads the kept play-list infos into m_infos (fn_7100989620's form): per info a new play-list info (fn_7100986E80
    // for the kind and item count) set for its key, then its history (slot 6).
    AKRESULT fn_7100989420(AK::IReadBytes* in_pReader);
    // Reads the levels into m_levels: a u16 count (reserved at once), then each level (TUnk_WalkerLevel::fn_7100986C40)
    // down from the track's play-list root (not written: lane v151 wip, register allocation).
    AKRESULT fn_7100989780(AK::IReadBytes* in_pReader);
    // Writes the kept play-list infos: their count (u16), then per info its key, its kind as a byte (1 for a sequence,
    // 3 for a random info: fn_7100986E80's modes), its item count and the info's own history (slot 5).
    // Writes the walk (version 1, m_uSegmentID, m_uPlaylistItemID, m_bValid as a byte, m_iLoopCount, the kept infos,
    // the level count as a u16 and each level): what fn_71009892F0 reads back.
    AKRESULT fn_7100989100(AK::IWriteBytes* in_pWriter);
    AKRESULT fn_7100989620(AK::IWriteBytes* in_pWriter);

    // +0x0..+0x10: the track, a value and a time fn_7100986FC0 takes (the time is -1 from the constructor); roles unproven.
    TUnk_E54A90* m_pTrack;  // +0x0
    AkUInt32 m_uValue;      // +0x8: passed to TUnk_A56450::fn_7100A57100 (role unproven)
    AkInt64 m_iTime;        // +0x10
    AkNodeArray<TUnk_WalkerLevel> m_levels;  // +0x18
    AkUInt32 m_uSegmentID;       // +0x28: the current leaf's id (+0x20 of the leaf; role unproven)
    AkUInt32 m_uPlaylistItemID;  // +0x2C: the current leaf's m_uPlaylistItemID
    bool m_bValid;  // +0x30: cleared by the constructor and TUnk_E56A60's slot 37; m_uSegmentID != 0 (role unproven)
    AkInt16 m_iLoopCount;  // +0x32: drawn from the leaf's m_loop by fn_7100986FC0 (role unproven)
    AkStateMap<AkUInt32, TUnk_WalkerInfo> m_infos;  // +0x38: by play-list node id (the SDK's AkKeyArray role)
    AkNodeArray<TUnk_WalkerBlock> m_blocks;  // +0x48
};

// A playing window over the chained contexts (0x130 bytes, built on the stack by the music contexts' members; lead,
// inferred: the SDK's CAkScheduleWindow): a stack of up to 32 switch-chain items (TUnk_97EF00) above the current
// chain position, the level slot 24 walks at, and the time left to the next item. Constructors fn_7100989F50 /
// fn_7100989F80, destructor fn_7100989FF0 (empty), all out of line in this unit. Role names, not the original's.
class TUnk_97EF00;
class TUnk_989F50 {
public:
    explicit TUnk_989F50(bool in_bFlag);
    // Filled by in_pCtx's slot 24 (with false), then m_bInverse = !in_bFlag.
    TUnk_989F50(TUnk_E54930* in_pCtx, bool in_bFlag);
    ~TUnk_989F50();
    // The window's start in time: the chain position's start plus the offsets of every stacked item's context.
    AkInt64 fn_710098A0A0();
    // The same from the current level's item up (fn_71009814E0 compares it with the next item's offset).
    AkInt64 fn_710098AAE0();
    // Sets the chain position; m_bSkipCurrent from whether its context answers slot 34 (called by slot 24).
    void fn_710098A9E0(const TUnk_ChainIter& in_it);
    // Puts in_pItem at the current level: kept when it is already there, else the stack is cut above the level and
    // the chain position cleared.
    void fn_710098AA30(TUnk_97EF00* const& in_pItem);
    // The item at the current level, null above the stack's top.
    TUnk_97EF00* fn_710098AAA0();
    // The segment node of the current item, with its parent node in *out_ppParentNode (when asked); without a segment
    // context, null, and the chain context's node (else its parent's) in *out_ppParentNode.
    TUnk_E551D8* fn_710098A000(TUnk_E54108** out_ppParentNode);
    // Moves the current item's commands due after in_iTime (a window time) to io_list (TUnk_ChainItem::fn_7100971C80).
    void fn_710098A720(AkListBareLight<TUnk_ChainCmd>& io_list, AkInt64 in_iTime);
    // The current item's music callbacks for a range at in_iTime (a window time; TUnk_ChainItem::fn_7100971D80); nothing
    // without a segment context.
    void fn_710098A860(AkInt64 in_iTime, AkInt32 in_iRangeSize, AkUInt32 in_uFlags, AkUInt32 in_playingID,
                       AkReal32 in_fSpeed);
    // Whether in_iTime (a window time) falls on the end of the current item's segment (its last item position less
    // its first); false without a segment context (fn_7100981BA0 asks).
    bool fn_710098A5C0(AkInt64 in_iTime);
    // The sum of the stacked items' context offsets (inline: the window's members each add them up the same way).
    AkInt64 stackOffset() {
        AkInt64 iOffset = 0;
        for (AkUInt32 i = 0; i < m_uDepth; ++i) {
            iOffset += m_stack[i]->m_pCtx->m_uOffset;
        }
        return iOffset;
    }
    // The sum of the stacked items' context offsets from level in_uLevel up (out of line; TUnk_971F40's frame work
    // takes it from level 0).
    AkInt64 fn_710098AC20(AkUInt32 in_uLevel);
    // Sets the time left (slot 25, and fn_71009814E0 when it finds a nearer item).
    void fn_710098AAD0(AkInt64 in_iTimeLeft, bool in_bUnbounded);

    TUnk_97EF00* m_stack[32];  // +0x0
    AkUInt32 m_uDepth;         // +0x100: the items in m_stack
    TUnk_ChainIter m_iter;     // +0x108: the chain position
    AkUInt32 m_uLevel;         // +0x118: counted up and down around each slot 24 call (fn_71009814E0)
    AkInt64 m_iTimeLeft;       // +0x120
    bool m_bUnbounded;         // +0x128: no time left set (true from the constructors)
    bool m_bSkipCurrent;       // +0x129: the chain position's context answered false to slot 34
    bool m_bInverse;           // +0x12A: the negated second constructor's flag after slot 24 (role unproven)
    bool m_bFlag;              // +0x12B: the constructors' flag (role unproven)
};

#endif
