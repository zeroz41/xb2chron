#ifndef AKAUDIOLIB_COMMON_TUNK_E5ACF8_H
#define AKAUDIOLIB_COMMON_TUNK_E5ACF8_H

#include "AkAudiolib/Common/TUnk_E5B198.h"
#include "unit_7100A276B0.h"  // TUnk_E5B138
#include "unit_7100A13620.h"  // TUnk_E5ACA8
#include "unit_71009CF7B0.h"  // TUnk_E57C70Source
#include "unit_7100A39CA0.h"  // TUnk_A39CA0

// Wwise (Audiokinetic) 2024.1 code with no symbols or RTTI (unit_7100A227E0): the container of table lbl_7100E5ACF8.
// It holds TUnk_E5B138 children (inferred the SDK's CAkLayer) and has type id 7 next to the switch container's 6
// (inferred the SDK's CAkLayerCntr). The class name is a placeholder and the member names roles: none is the
// original's.

class TUnk_E5B118;  // below: a context of the container (m_contexts)
class TUnk_A4BE10;  // unit_7100A48490.h
class TUnk_E5BE80;  // the voice (unit_7100979E10.h)

// TUnk_E5ACF8::m_contexts: the contexts ordered by playing id (m_source.m_uC). Role name, not the original's.
struct TUnk_E5ACF8Contexts : AkNodeArray<TUnk_E5B118*> {
    // Removes the item, the later ones move down (the SDK's AkArray::Erase role). By pointer: the original compares
    // the last item with it (cmp last, item), the Iterator& form the other way round.
    void Erase(TUnk_E5B118** in_pItem) {
        TUnk_E5B118** pLastItem = m_items + (m_length - 1);
        if (in_pItem < pLastItem) {
            AKPLATFORM::AkMemMove(in_pItem, in_pItem + 1, (AkUInt32)(pLastItem - in_pItem) * sizeof(TUnk_E5B118*));
        }
        m_length--;
    }
};

// table 0x7100E5ACF8 (constructor fn_7100A24200, destructor fn_7100A24260, deleting destructor fn_7100A24370; made by
// fn_7100A25970 from pool 2); 0x130 bytes; type id 7 (slot fn_7100A083D0), 1 from fn_7100A083C0.
class TUnk_E5ACF8 : public TUnk_E5B8A0 {
public:
    TUnk_E5ACF8();
    // Clears every layer's owner and releases it, then empties both arrays.
    virtual ~TUnk_E5ACF8();
    static TUnk_E5ACF8* fn_7100A25970();
    // Reads its bank data (unit_7100A227E0, not written; the bank reader TUnk_9F3320::fn_71009F0760 calls it on a new object;
    // inferred the SDK's SetInitialValues).
    AKRESULT fn_7100A24CC0(AkUInt8* in_pData, AkUInt32 in_ulDataSize);

    // Slot 5 (fn_7100A24420): while the node has active or user counts, takes every context out of m_contexts, terms
    // it and gives it back to the pool (slot 40 first for an owner with m_bContinuousValidation); then the base's.
    void fn_7100A4BFC0() override;
    bool fn_7100977330(AkNodeActionParams& io_params) override;  // slot 21: fn_7100A259C0 (not written)
    bool fn_71009772D0(AkNodeActionParams& io_params) override;  // slot 22: fn_7100A25D50, fn_7100A25AE0's
    AKRESULT fn_7100A4ACF0(TUnk_A4ACF0Params& io_params, bool in_bNewInstance, bool in_bSwitchingBus) override;  // slot 37: fn_7100A26420 (not written)
    void fn_7100A4AE90(TUnk_A4ACF0Params& io_params) override;  // slot 38: fn_7100A265A0 (not written)
    bool fn_7100A52050(AkUInt16 in_uForwardFlags) override;      // slot 39: fn_7100A267A0 (not written)
    // Slot 40 (fn_7100A26800): with one user left, takes out, terms and frees the contexts whose m_uDepth is 0 (as in
    // slot 5); then the base's and fn_7100A4D3B0.
    void fn_7100A52140(bool in_bBoth) override;
    // Slot 46 (fn_7100A25800): for every layer whose list holds in_params' id (+0) and that is in m_contexts, hands
    // in_params to the modulator manager for the layer; then the base's.
    void fn_7100A4CE90(const TUnk_9FA500Record& in_params, const TUnk_A4CE90Scope& in_scope,
                       TUnk_A39CA0* io_pData) override;
    void fn_7100A488A0() override;                               // slot 48: fn_7100A25180 (not written)
    AKRESULT fn_71009F7400(TUnk_97A5F0Params& in_rParams) override;  // slot 87: fn_7100A25D60 (not written)
    // Marks the contexts (m_contexts) io_params selects by its type, game object and playing id (+0x78 set to 1);
    // 1 when one was found (0x264 bytes, not written; slots 21 and 22 call it; role unproven).
    bool fn_7100A25AE0(AkNodeActionParams& io_params);
    // Takes in_pContext out of m_contexts (the first one with its playing id, then forward while the id holds), runs
    // slot 40 for an owner with m_bContinuousValidation, terms it and gives it back to the pool; nothing when it is
    // not listed (role unproven).
    void fn_7100A24B80(TUnk_E5B118* in_pContext);
    AkUInt32 fn_7100A083C0() override { return 1; }
    AkUInt32 fn_7100A083D0() override { return 7; }

    AkNodeArray<TUnk_E5B138*> m_layers;               // +0x108: the children (fn_7100A24CC0 sets their owner)
    // +0x118: its contexts, ordered by m_source.m_uC (fn_7100A24B80 halves the array on it; role unproven).
    TUnk_E5ACF8Contexts m_contexts;
    bool m_bContinuousValidation;                     // +0x128 (role unproven)
};

// One child node a TUnk_E5B118 context plays (0x18 bytes): the node, which it holds a reference on, and the voices it
// plays it with (their voice-context level TUnk_E5BF98 at +0x18 is what fn_7100A22F00 hands each layer's entries
// to). Role names, not the original's.
struct TUnk_E5B118Record {
    TUnk_A4BE10* m_pNode;                // +0x0 (released by fn_7100A22F00)
    AkNodeArray<TUnk_E5BE80*> m_voices;  // +0x8 (pool 0)
};

// table 0x7100E5B118: a context of the container TUnk_E5ACF8 (0xA8 bytes; made by TUnk_E5ACF8::fn_71009F7400 from
// the pool s_layerContextPool (unit_7100A227E0), whose New fn_7100A24880 runs the inline constructor; fn_7100A22F00 terms it before
// the pool's Delete fn_7100A24A40 runs the inline destructor). It derives from the switch watcher TUnk_E5ACA8: slot 0
// is the base's, slot 1 (fn_7100A23D20, not written) takes a watched group's new value. Lead, inferred: the SDK's
// layer container continuous-play item. Named after its table; the member names are roles, not the original's.
struct TUnk_E5B118Item;

// final: the destructor the pool's Delete runs stores no table before the member destructors (clang skips that store
// for a final class).
class TUnk_E5B118 final : public TUnk_E5ACA8 {
public:
    // The base's defaults, the source block zeroed (value-initialized), the arrays empty; m_pOwner, +0x78 and +0x90
    // are left for fn_7100A229A0.
    TUnk_E5B118() : m_source() {}

    // Slot 1 (fn_7100A23D20, 0x4DC bytes, not written).
    void fn_710097F0E0(TUnk_SwitchArg in_arg, TUnk_SwitchRtpcKey* in_pKey, const AkUInt32* in_pOldValue,
                       const AkUInt32* in_pValue) override;

    // Terms the context before the pool takes it back: hands every layer's entries that hold a played child's id
    // (TUnk_E5B138::m_children) to that child's voices whose slot-7 mask has the entry's bit (fn_7100A47A80),
    // releases the children and empties m_records, unregisters every layer's group, drops the playing id (when the
    // owner's m_bContinuousValidation is set) and the owner, then the shared block, the game object and the
    // +0x48 array (role unproven).
    void fn_7100A22F00();

    // +0x48: 8-byte items, reserved to the owner's slot-90 count by fn_7100A229A0 (element type not recovered; role
    // unproven).
    AkNodeArray<TUnk_E5B118Item*> m_ownerItems;
    TUnk_E5ACF8* m_pOwner;                     // +0x58: the container (a reference)
    TUnk_E57C70Source m_source;                // +0x60: m_uC (+0x74) is the playing id
    AkUInt32 m_uMarked;                        // +0x78: fn_7100A25AE0 sets it to 1 (role unproven)
    AkUInt8 pad_7C[0x4];
    TUnk_A39CA0 m_shared;                      // +0x80
    AkUInt32 m_uParamValue;                    // +0x90: fn_7100A229A0 copies its parameters' +0x94 (role unproven)
    AkUInt32 m_uDepth;                         // +0x94: fn_71009F7400 raises it around fn_7100A260E0 (role unproven)
    AkNodeArray<TUnk_E5B118Record> m_records;  // +0x98: the child nodes it plays
};

// The object pool the layer-container contexts come from (s_layerContextPool in unit_7100A227E0; a list of chunks, each 128 items and a
// free list). Lead, inferred: the SDK's chunked object pool; the names are not the original's.
template <class T>
class TUnk_1CB220Pool {
public:
    // A free item: its first 8 bytes link the next free one.
    union Slot {
        Slot* pNextFree;
        AkUInt8 m_data[sizeof(T)];
    };
    // 0x5418 bytes from pool 0: the items, the next chunk, the free count and the free list.
    struct Chunk {
        bool Contains(Slot* in_pSlot) const { return in_pSlot >= m_slots && in_pSlot < m_slots + 128; }

        Slot m_slots[128];   // +0x0
        Chunk* pNextItem;    // +0x5400
        AkUInt32 m_uFree;    // +0x5408
        Slot* m_pFreeList;   // +0x5410
    };

    // A new T from the first chunk with a free item (a new chunk first when none has one); null without memory (the
    // pool's New role).
    T* fn_7100A24880() {
        Chunk* pChunk;
        for (pChunk = m_pFirst; pChunk; pChunk = pChunk->pNextItem) {
            if (pChunk->m_pFreeList) {
                break;
            }
        }
        if (!pChunk) {
            pChunk = static_cast<Chunk*>(fn_710096C370(0, sizeof(Chunk)));
            if (!pChunk) {
                return 0;
            }
            // Every item free, linked from the last one down.
            pChunk->pNextItem = 0;
            Slot* pPrev = 0;
            for (AkUInt32 i = 0; i < 128; ++i) {
                pChunk->m_slots[i].pNextFree = pPrev;
                pPrev = &pChunk->m_slots[i];
            }
            pChunk->m_pFreeList = pPrev;
            pChunk->m_uFree = 128;
            if (!m_pFirst) {
                m_pFirst = pChunk;
                pChunk->pNextItem = 0;
            } else {
                pChunk->pNextItem = m_pFirst;
                m_pFirst = pChunk;
            }
        }
        Slot* pSlot = pChunk->m_pFreeList;
        if (!pSlot) {
            return 0;
        }
        pChunk->m_pFreeList = pSlot->pNextFree;
        pSlot->pNextFree = 0;
        --pChunk->m_uFree;
        return AkPlacementNew(pSlot) T;
    }
    // Not identical yet (59 words: the chunk search loop comes out with ccmp where the original branches twice and
    // reads the next chunk through the items' end); emitted here because slot 5 (fn_7100A24420, identical) calls it.
    // Destroys in_pItem and frees its item; a chunk with every item free leaves the list and goes back to pool 0
    // (the pool's Delete role).
    void fn_7100A24A40(T* in_pItem) {
        in_pItem->~T();
        Slot* pSlot = reinterpret_cast<Slot*>(in_pItem);  // the item's storage, back on the free list
        Chunk* pPrev = 0;
        Chunk* pChunk;
        for (pChunk = m_pFirst; pChunk; pChunk = pChunk->pNextItem) {
            if (pChunk->Contains(pSlot)) {
                break;
            }
            pPrev = pChunk;
        }
        if (!pChunk->m_pFreeList) {
            pChunk->m_pFreeList = pSlot;
            pSlot->pNextFree = 0;
        } else {
            pSlot->pNextFree = pChunk->m_pFreeList;
            pChunk->m_pFreeList = pSlot;
        }
        if (++pChunk->m_uFree == 128) {
            if (m_pFirst == pChunk) {
                m_pFirst = pChunk->pNextItem;
            } else {
                pPrev->pNextItem = pChunk->pNextItem;
            }
            fn_710096C3B0(0, pChunk);
        }
    }

    Chunk* m_pFirst;
};

#endif
