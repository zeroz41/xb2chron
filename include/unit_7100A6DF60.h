#ifndef UNIT_7100A6DF60_H
#define UNIT_7100A6DF60_H

#include "unit_7100A48490.h"
#include "unit_7100A6FA10.h"  // TUnk_A6F9E0

#include "AK/Tools/Common/AkLock.h"
#include "unit_710096A780.h"  // fn_710096C380 / fn_710096C3B0
#include "unit_7100A90C90.h"  // the thread-local slots

// Wwise (Audiokinetic) code with no symbols: the allocator object at lbl_71011CAE80 (g_akJobAllocator, 0x48 bytes)
// AkHashTable's job pool takes its dependency arrays from. It hands out pieces of fixed-size, size-aligned blocks
// from pool 18; each thread bump-allocates downwards in its own current block (a thread-local slot holds it) and a
// block is reused once every piece handed out of it came back. The names are not the original's.
class AkJobAllocator {
public:
    // The trailer at the end of each block (m_uHeaderOffset into it).
    struct BlockHeader {
        BlockHeader* pNextItem;
        AkUInt32 uFree;     // bytes still free below the trailer (pieces are taken from the top down)
        AkUInt32 uAllocs;   // pieces handed out of the block
        AkUInt32 uFrees;    // pieces given back; bit 31 set once the owning thread retires the block
        AkUInt32 uInUse;    // 1 while a thread owns the block
    };

    // fn_7100A6DF60: the static initializer of lbl_71011CAE80 calls it out of line.
    AkJobAllocator();
    // Init: in_uBlockSize must be a power of two (31 otherwise); takes the thread-local slot (9 when none is free)
    // and preallocates in_uBlocks blocks in one piece (52 when out of memory).
    AKRESULT fn_7100A6DFC0(AkUInt32 in_uBlocks, AkUInt32 in_uBlockSize);
    // Term: frees the blocks allocated later one by one, then the preallocated piece, and the thread-local slot.
    void fn_7100A6E100();
    // Gives up this thread's current block (it becomes free for any thread).
    void fn_7100A6E1A0();
    // A piece of in_uSize bytes aligned to in_uAlign from this thread's block (null when too big or out of memory).
    void* fn_7100A6E200(AkUInt32 in_uSize, AkUInt32 in_uAlign);
    // A free block (a reset one when all its pieces came back), or a new one from pool 18.
    BlockHeader* fn_7100A6E300();
    // Gives a piece back to its block (null is ignored); the block is free again once its owner retired it and
    // the last piece came back. AkHashTable's job pool calls it.
    void fn_7100A6E430(void* in_pPiece);

    BlockHeader* m_pFirst;   // +0x00 every block, last allocated first
    CAkLock m_lock;          // +0x08 guards m_pFirst
    AkUInt32 m_uTlsKey;      // +0x28 the thread-local slot holding each thread's current block
    AkUInt32 m_uBlockSize;   // +0x2C
    AkUInt32 m_uHeaderOffset;  // +0x30 m_uBlockSize - sizeof(BlockHeader)
    AkUInt64 m_uBlockMask;   // +0x38 ~(m_uBlockSize - 1): a piece's address masked gives its block
    AkUInt32 m_uBlocks;      // +0x40 preallocated blocks (one allocation)
    AkUInt32 m_uExtraBlocks;  // +0x44 blocks allocated one by one since

private:
    // The start of the block holding in_pAddress (blocks are aligned to their size).
    char* BlockStart(const void* in_pAddress) const {
        return reinterpret_cast<char*>(reinterpret_cast<AkUInt64>(in_pAddress) & m_uBlockMask);
    }
    // Puts in_pBlock first in the list (the SDK's AkListBareLight::AddFirst form).
    void AddFirst(BlockHeader* in_pBlock) {
        if (m_pFirst == 0) {
            m_pFirst = in_pBlock;
            in_pBlock->pNextItem = 0;
        } else {
            in_pBlock->pNextItem = m_pFirst;
            m_pFirst = in_pBlock;
        }
    }
    // in_uCount blocks in one piece from pool 18, aligned to their size.
    char* AllocBlocks(AkUInt32 in_uCount) {
        return static_cast<char*>(fn_710096C380(18, m_uBlockSize * in_uCount, m_uBlockSize));
    }
    // A new trailer at the end of in_pBlock, all of the block free.
    BlockHeader* NewHeader(char* in_pBlock) {
        BlockHeader* pHeader = AkPlacementNew(in_pBlock + m_uHeaderOffset) BlockHeader();
        pHeader->uFree = m_uHeaderOffset;
        return pHeader;
    }
};

// Wwise (Audiokinetic) 2024.1 sound engine node classes of unit_7100A6DF60. No symbols or RTTI: the names are not
// the original's.

// table 0x7100E5DA90 (constructor fn_7100A6EE80, destructor fn_7100A6EED0 with no work of its own; abstract, 0xE0
// bytes): a node level over TUnk_E5C258. Overrides named after TUnk_E5C258's slots (signatures as declared there);
// slots 2/3/28/30..34/54/86 are defined in the next unit (0x7100A6F280..).
class TUnk_E5DA90 : public TUnk_E5C258 {
public:
    TUnk_E5DA90();
    ~TUnk_E5DA90() override;
    // The loop count: property 0x4A of the +0x88 properties (1 without it) plus a random offset within the range the
    // +0xD0 modifiers give for it (g_akRandomSeed); the voice's fn_7100A42AC0 keeps it in m_uLoopCount (unit
    // 0x7100A6EE80; placeholder, inferred the SDK's CAkSoundBase::Loop role).
    AkInt32 fn_7100A6F8C0();
    // Runs an action on each of the node's pending voices (TUnk_E5BE80::fn_7100A42B20) and ORs the answers; the
    // concrete node's slot 21 (fn_7100A6E8C0) calls it when the node has voices. m_pChildData is not tested here.
    bool fn_7100A6EF40(AkNodeActionParams& io_params);
    void fn_7100A10380(AkUInt32 in_index, const TUnk_A70410* in_pGameObj) override;  // slot 2: fn_7100A6F500
    void fn_7100977320() override;  // slot 3: fn_7100A6F5A0
    void fn_71009764A0(TUnk_A70410* in_pGameObj, TUnk_A4BE10* in_pNode, AkUInt32 in_playingID) override;  // slot 23: fn_7100A6EFC0
    void fn_7100975180(TUnk_975C60Params& in_rParams) override;  // slot 24: fn_7100A6F100
    void fn_7100976540(AkReal32 in_fMuteRatio, const TUnk_A43A80Arg* in_pItem, bool in_bIsFromBus) override;  // slot 26: fn_7100A6F160
    void fn_7100976700(AkReal32 in_fMuteRatio, TUnk_A70410* in_pGameObj, const TUnk_A43A80Arg* in_pItem,
                       bool in_bFlag) override;  // slot 27: fn_7100A6F1C0
    // slot 28: fn_7100A6F3A0
    void fn_7100976840(AkUInt32 in_id, TUnk_A70410* in_pGameObj, AkReal32 in_fValue) override;
    void fn_7100976980() override;  // slot 30: fn_7100A6F4C0
    void fn_7100976A80(TUnk_976A80Func in_pFunc, const TUnk_SwitchRtpcKey& in_key, void* in_pCookie) override;  // slot 31: fn_7100A6F280
    void fn_7100976BA0(bool in_bFlag, TUnk_A70410* in_pGameObj) override;  // slot 32: fn_7100A6F5E0
    void fn_7100976CE0(AkUInt32 in_uValue, bool in_bFlag, TUnk_A70410* in_pGameObj) override;  // slot 33: fn_7100A6F680
    void fn_7100976E20(TUnk_A70410* in_pGameObj) override;  // slot 34: fn_7100A6F720
    void fn_7100977340(bool in_bA, bool in_bB) override;  // slot 54: fn_7100A6F460
    bool fn_7100A53120(TUnk_E54428* in_pNode) override;                              // slot 86: fn_7100A6F7A0
};

// table 0x7100E5D688 (0x100 bytes, pool 2): the one concrete level over TUnk_E5DA90 in this unit, with a source
// description (TUnk_A6F9E0) at +0xE0. Constructor fn_7100A6E480 (out of line: the factory fn_7100A6E600 calls it),
// destructor fn_7100A6E4D0 (it clears the description first), D0 fn_7100A6E550. Named after its table; the name is not
// the original's (it reads like the SDK's sound node, inferred).
class TUnk_E5D688 : public TUnk_E5DA90 {
public:
    TUnk_E5D688();
    ~TUnk_E5D688() override;
    // A new node from pool 2 (null when the pool is out of memory; inferred the SDK's static Create).
    static TUnk_E5D688* fn_7100A6E600();

    void fn_7100A4CB70(TUnk_A4BE10* in_pChild) override;  // slot 13: fn_7100A6EE30, empty
    // slot 20: fn_7100A6EE10, true when the source is given by name, else whether its media is ready
    bool fn_7100976490() override;
    // slot 21: fn_7100A6E8C0, the action on the pending voices while the child data counts active ones
    bool fn_7100977330(AkNodeActionParams& io_params) override;
    // Sets the source's id (fn_7100A6E9D0; TUnk_1CA618::fn_71009DD060 calls it).
    void fn_7100A6E9D0(AkUInt32 in_uId);
    // The indexable type slots: fn_7100A6EE40 (0) and fn_7100A6EE50 (3); their thunks for the +0x10 base
    // (fn_7100A6EE60, fn_7100A6EE70) have the bodies inlined.
    AkUInt32 fn_7100A083C0() override;
    AkUInt32 fn_7100A083D0() override;
    // slot 87: fn_7100A6E640 (not written: it takes an argument the base's declaration lacks, hands it to
    // fn_7100A6E690 and, when that answers 1, to fn_7100A935A0 with m_source)
    AKRESULT fn_71009F7400(TUnk_97A5F0Params& in_rParams) override;

    TUnk_A6F9E0 m_source;  // +0xE0
};

#endif
