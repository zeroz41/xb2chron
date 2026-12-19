#ifndef UNIT_7100A35800_H
#define UNIT_7100A35800_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "unit_7100A48490.h"  // AkNodeArray
#include "unit_7100A31FE0.h"  // TUnk_E5B720
#include "unit_7100A39CA0.h"  // TUnk_A39CA0Shared (members defined in this unit)
#include "unit_710096A780.h"  // AkDelete

// Wwise (Audiokinetic) 2024.1 sound engine code of unit_7100A35800. No symbols or RTTI: the names are not the
// original's. Lead (inferred, not applied): the SDK's modulator engine and modulator data (AkModulatorMgr.cpp); the
// contexts are TUnk_E5B720 (unit_7100A31FE0.h).

// An array of referenced contexts (pool 0): adding one takes a reference and counts it in the context's m_iEnd,
// removing them gives both back (deleting a context at its last reference). The play-and-continue action keeps one at
// +0x120. Named after its member fn_7100A38D40; the name is not the original's.
class TUnk_A38D40 {
public:
    // Releases every context and gives the block back (TUnk_E58418's destructor calls it).
    void fn_7100A38C60();
    // Releases every context, then copies in_rOther's (fn_7100A38E00) and returns itself (lead, inferred: a copy
    // assignment).
    TUnk_A38D40& fn_7100A38D40(const TUnk_A38D40& in_rOther);
    // Reserves room for in_rOther's contexts and adds each (fn_7100A38FC0): AK_InsufficientMemory when it cannot.
    AKRESULT fn_7100A38E00(const TUnk_A38D40& in_rOther);
    // Adds in_pCtx at the end (growing by half), taking a reference and counting it in m_iEnd.
    void fn_7100A38FC0(TUnk_E5B720* in_pCtx);
    // True when in_pCtx is one of its contexts.
    bool fn_7100A391A0(TUnk_E5B720* in_pCtx);

    AkNodeArray<TUnk_E5B720*> m_ctxs;  // +0x0

private:
    // Gives back each context's count and reference (deleting it at the last one) and empties the array (inline in
    // fn_7100A38C60 and fn_7100A38D40; role name).
    void ReleaseAll() {
        if (m_ctxs.m_length != 0) {
            for (AkNodeArray<TUnk_E5B720*>::Iterator it = m_ctxs.BeginIt(); it != m_ctxs.EndIt(); ++it) {
                --(*it)->m_iEnd;
                TUnk_E5B720* pCtx = *it;
                if (--pCtx->m_iRefCount == 0) {
                    AkDelete(0, pCtx);
                }
            }
        }
        m_ctxs.m_length = 0;
    }
};

// A list linked through its items' m_pNextItem with a count and a last item (inferred the SDK's AkListBare with its
// count and last policies, the policies' members first; inline; the name is not the original's).
template <class T>
struct TUnk_A35840List {
    // An item and the one before it (inferred AkListBare::IteratorEx; role names).
    struct IteratorEx {
        T* pItem;
        T* pPrevItem;

        void operator++() {
            pPrevItem = pItem;
            pItem = pItem->m_pNextItem;
        }
        bool operator!=(const IteratorEx& in_rOp) const { return pItem != in_rOp.pItem; }
    };
    IteratorEx BeginEx() {
        IteratorEx it;
        it.pItem = m_pFirst;
        it.pPrevItem = 0;
        return it;
    }
    IteratorEx EndEx() {
        IteratorEx it;
        it.pItem = 0;
        return it;
    }
    void AddLast(T* in_pItem) {
        in_pItem->m_pNextItem = 0;
        if (m_pFirst == 0) {
            m_pFirst = in_pItem;
        } else {
            m_pLast->m_pNextItem = in_pItem;
        }
        m_pLast = in_pItem;
        ++m_ulNumListItems;
    }
    // Unlinks in_pItem (in_pPrevItem before it) and counts it out (inferred AkListBare::RemoveItem).
    void RemoveItem(T* in_pItem, T* in_pPrevItem) {
        if (in_pItem == m_pFirst) {
            m_pFirst = in_pItem->m_pNextItem;
        } else {
            in_pPrevItem->m_pNextItem = in_pItem->m_pNextItem;
        }
        if (in_pItem == m_pLast) {
            m_pLast = in_pPrevItem;
        }
        --m_ulNumListItems;
    }
    // Removes the iterator's item and returns the iterator on the next one (inferred AkListBare::Erase).
    IteratorEx Erase(const IteratorEx& in_rIter) {
        IteratorEx returnedIt;
        returnedIt.pItem = in_rIter.pItem->m_pNextItem;
        returnedIt.pPrevItem = in_rIter.pPrevItem;
        RemoveItem(in_rIter.pItem, in_rIter.pPrevItem);
        return returnedIt;
    }

    AkUInt32 m_ulNumListItems;  // +0x0
    T* m_pLast;                 // +0x8
    T* m_pFirst;                // +0x10
};

// Growable array with 16-byte aligned blocks from pool 0 (AkNodeArray's members over fn_710096C380 / fn_710096C3A0;
// inferred the SDK's AkArray with its aligned SIMD allocator). Named after its instance fn_7100A37780; the name is not
// the original's.
template <typename T>
struct TUnk_A37780Vector {
    T* m_items;
    AkUInt32 m_length;
    AkUInt32 m_reserved;

    TUnk_A37780Vector() : m_items(0), m_length(0), m_reserved(0) {}

    bool GrowArray(AkUInt32 in_uGrowBy) {
        AkUInt32 uNewReserve = m_reserved + in_uGrowBy;
        size_t cbNewSize = sizeof(T) * uNewReserve;
        T* pNewItems;
        if (m_items) {
            pNewItems = static_cast<T*>(fn_710096C3A0(0, m_items, cbNewSize, 16));
            if (!pNewItems) {
                return false;
            }
        } else {
            AkUInt32 cItems = m_length;
            pNewItems = static_cast<T*>(fn_710096C380(0, cbNewSize, 16));
            if (!pNewItems) {
                return false;
            }
            if (m_items && m_items != pNewItems) {
                for (AkUInt32 i = 0; i < cItems; ++i) {
                    AkPlacementNew(pNewItems + i) T;
                    pNewItems[i] = m_items[i];
                }
                fn_710096C3B0(0, m_items);
            }
        }
        m_items = pNewItems;
        m_reserved = uNewReserve;
        return true;
    }
    // By half the reserve, at least one item.
    bool GrowArray() { return GrowArray(m_reserved == 0 ? 1 : m_reserved + (m_reserved >> 1)); }
    AKRESULT Reserve(AkUInt32 in_uReserve) {
        if (in_uReserve > m_reserved && !GrowArray(in_uReserve - m_reserved)) {
            return AK_InsufficientMemory;
        }
        return AK_Success;
    }
    // A default-built item at the end, null when the array cannot grow.
    T* AddLast() {
        AkUInt32 cItems = m_length;
        if (cItems >= m_reserved && !GrowArray()) {
            return 0;
        }
        if (cItems < m_reserved) {
            T* pEnd = m_items + m_length++;
            AkPlacementNew(pEnd) T;
            return pEnd;
        }
        return 0;
    }
    void removeAll() {
        for (T *it = m_items, *end = m_items + m_length; it != end; ++it) {
            it->~T();
        }
        m_length = 0;
    }
    void term() {
        if (m_items) {
            removeAll();
            fn_710096C3B0(0, m_items);
            m_items = 0;
            m_reserved = 0;
        }
    }
};

// What a context hands its job node each frame (0x18 bytes; copied from TUnk_E5B720's fields of the same names; the
// names are not the original's).
struct TUnk_E5B720Params {
    // Copies the context's fields (the derived items' Set run it after their own; inline, role name).
    void SetBase(const TUnk_E5B720* in_pCtx) {
        m_iPointValue = in_pCtx->m_iPointValue;
        m_uElapsed = in_pCtx->m_uElapsed;
        m_uReleaseStart = in_pCtx->m_uReleaseStart;
        m_uIdle = in_pCtx->m_uIdle;
        m_fOutput = in_pCtx->m_fOutput;
        m_uFrames = in_pCtx->m_uFrames;
    }

    AkInt32 m_iPointValue;     // +0x0
    AkUInt32 m_uIdle;          // +0x4
    AkUInt32 m_uReleaseStart;  // +0x8
    AkUInt32 m_uElapsed;       // +0xC
    AkReal32 m_fOutput;        // +0x10
    AkUInt32 m_uFrames;        // +0x14
};

// A kind 0 context's job item (0x58 bytes, filled by TUnk_E5B780::fn_7100A37350; the names are not the original's).
struct TUnk_E5B780Params : TUnk_E5B720Params {
    TUnk_E5B780Params() : m_osc() {}

    void Set(TUnk_E5B780* in_pCtx) { in_pCtx->fn_7100A37350(this); }

    // +0x18..+0x34: the context's fields of the same names (role names as there)
    AkReal32 m_fDepth;      // +0x18
    AkUInt32 m_uAttack;     // +0x1C

    AkReal32 m_fPhaseOffset;  // +0x20
    AkUInt32 m_eWaveform;   // +0x24
    AkReal32 m_fFrequency;  // +0x28
    AkReal32 m_fSmoothing;  // +0x2C
    AkReal32 m_fPWM;        // +0x30

private:
    AkUInt8 pad_34[0x4];

public:
    TUnk_E5B780Osc m_osc;  // +0x38: zeroed when built
};

// A kind 1 context's job item (0x30 bytes, fn_7100A35E10 copies it from a TUnk_E5B7E0; the names are not the
// original's).
struct TUnk_E5B7E0Params : TUnk_E5B720Params {
    void Set(const TUnk_E5B7E0* in_pCtx) {
        m_fLevel = in_pCtx->m_fLevel;
        m_uAttack = in_pCtx->m_uAttack;
        m_fAttackCurve = in_pCtx->m_fAttackCurve;
        m_fSustain = in_pCtx->m_fSustain;
        m_uDecay = in_pCtx->m_uDecay;
        m_uRelease = in_pCtx->m_uRelease;
        SetBase(in_pCtx);
    }

    AkReal32 m_fLevel;        // +0x18
    AkUInt32 m_uAttack;       // +0x1C
    AkReal32 m_fAttackCurve;  // +0x20
    AkReal32 m_fSustain;      // +0x24
    AkUInt32 m_uDecay;        // +0x28
    AkUInt32 m_uRelease;      // +0x2C
};

// A kind 2 context's job item (0x28 bytes, fn_7100A35FE0 copies it from a TUnk_E5B840; the names are not the
// original's).
struct TUnk_E5B840Params : TUnk_E5B720Params {
    void Set(const TUnk_E5B840* in_pCtx) {
        m_uDuration = in_pCtx->m_uDuration;
        m_uLoops = in_pCtx->m_uLoops;
        m_fValue = in_pCtx->m_fValue;
        SetBase(in_pCtx);
    }

    AkUInt32 m_uDuration;  // +0x18
    AkUInt32 m_uLoops;     // +0x1C
    AkReal32 m_fValue;     // +0x20

private:
    AkUInt8 pad_24[0x4];  // +0x24: not copied by Set (the item is 0x28 bytes: fn_7100A37B40, fn_7100A37F00)
};

// A kind 0 context's output (0x38 bytes): the point and its oscillator state, zeroed when built (the name is not the
// original's).
struct TUnk_E5B780Point : TUnk_E5B720Point {
    TUnk_E5B780Point() : m_osc() {}

    TUnk_E5B780Osc m_osc;  // +0x18
};

// Kind 1's and kind 2's outputs: the point alone, as two types (their arrays' growth is two functions, fn_7100A37780
// and fn_7100A37D20; the names are not the original's).
struct TUnk_E5B7E0Point : TUnk_E5B720Point {};
struct TUnk_E5B840Point : TUnk_E5B720Point {};

// What TUnk_A35840's job lists link (the name is not the original's).
struct TUnk_A35840Node {
    TUnk_A35840Node* m_pNextItem;  // +0x0
};
typedef TUnk_A35840List<TUnk_A35840Node> TUnk_A35840NodeList;

// A job of one context kind (0x38 bytes, pool 0): the contexts' items and their outputs, and one block of per-frame
// values the outputs point into (inferred: the SDK's modulator job; the name is not the original's).
template <class TParams, class TOutput>
struct TUnk_A35840Job : TUnk_A35840Node {
    TUnk_A35840Job() : m_uFrames(0), m_uAllocated(0), m_pBuffer(0) { m_pNextItem = 0; }
    ~TUnk_A35840Job() {
        if (m_pBuffer) {
            fn_710096C3B0(0, m_pBuffer);
        }
        m_uAllocated = 0;
        m_pBuffer = 0;
        m_params.term();
        m_outputs.term();
    }
    // Makes m_pBuffer hold m_uFrames values (freeing the smaller one first): AK_Fail when it cannot (inline in the
    // runners fn_7100A36500, fn_7100A36780 and fn_7100A368C0; role name).
    AKRESULT ReserveBuffer() {
        if (m_uFrames > m_uAllocated) {
            if (m_pBuffer) {
                fn_710096C3B0(0, m_pBuffer);
            }
            m_uAllocated = 0;
            m_pBuffer = 0;
            m_pBuffer = static_cast<AkReal32*>(fn_710096C380(0, m_uFrames * sizeof(AkReal32), 16));
            if (!m_pBuffer) {
                return AK_Fail;
            }
            m_uAllocated = m_uFrames;
        }
        return AK_Success;
    }
    // Reserves room for in_uCount items and outputs (one instance per kind: fn_7100A36C20, fn_7100A375A0,
    // fn_7100A37B40).
    AKRESULT fn_7100A36C20(AkUInt32 in_uCount) {
        if (m_params.Reserve(in_uCount) != AK_Success) {
            return AK_InsufficientMemory;
        }
        return m_outputs.Reserve(in_uCount);
    }

    TUnk_A37780Vector<TParams> m_params;   // +0x8
    TUnk_A37780Vector<TOutput> m_outputs;  // +0x18
    AkUInt32 m_uFrames;                    // +0x28: the frames of its contexts this frame (role name)
    AkUInt32 m_uAllocated;                 // +0x2C: the buffer's size in frames (role name)
    AkReal32* m_pBuffer;                   // +0x30
};

typedef TUnk_A35840Job<TUnk_E5B780Params, TUnk_E5B780Point> TUnk_A35840Job0;
typedef TUnk_A35840Job<TUnk_E5B7E0Params, TUnk_E5B7E0Point> TUnk_A35840Job1;
typedef TUnk_A35840Job<TUnk_E5B840Params, TUnk_E5B840Point> TUnk_A35840Job2;

// The object TUnk_1CA668 (g_pRenderHook) points at: its list of contexts and a list of jobs per context kind.
// Named after its member fn_7100A35840; the name is not the original's.
class TUnk_A35840 {
public:
    // Empty, out of line (fn_7100A354F0, unit_7100A34280): fn_7100A34230 runs it before giving the block back.
    ~TUnk_A35840();
    // Drops every context (fn_7100A330A0, fn_7100A32560, then its reference) and deletes every job of the three
    // lists (unit_7100A34280; TUnk_1CA668::fn_7100A34280 and fn_7100A34230 call it; inferred a term).
    void fn_7100A35500();
    // Deletes every job of io_rList (one instance per kind: fn_7100A355C0 kind 1, fn_7100A35680 kind 0,
    // fn_7100A35740 kind 2) and empties it.
    template <class TJob>
    static void fn_7100A355C0(TUnk_A35840NodeList& io_rList);
    // Takes a reference on in_pCtx and adds it at the end of the list (fn_7100A342A0 and fn_7100A34500 call it).
    void fn_7100A35800(TUnk_E5B720* in_pCtx);
    // The per-frame pass over in_uFrames frames (TUnk_1CA668::fn_7100A34B80): adds each running context's item to a
    // job of its kind, frees the unused jobs, points each context at its output, runs the jobs, then fn_7100A330E0 on
    // every context and fn_7100A36B00. AK_InsufficientMemory when a job could not be added.
    AKRESULT fn_7100A35840(AkUInt32 in_uFrames);
    // Adds a context's item (TJob's params Set from in_pCtx) to the job io_rIt is on, moving to the next job when it
    // is full and adding one (16 items) at the end when there is none: AK_InsufficientMemory when it cannot (one
    // instance per kind: fn_7100A35C90 kind 0, fn_7100A35E10 kind 1, fn_7100A35FE0 kind 2).
    template <class TJob, class TCtx>
    AKRESULT fn_7100A35C90(TUnk_A35840NodeList& io_rList, TUnk_A35840NodeList::IteratorEx& io_rIt, TCtx* in_pCtx);
    // When the job io_rIt is on uses less than half its room, deletes the jobs after it (one instance per kind:
    // fn_7100A361A0, fn_7100A362C0, fn_7100A363E0, identical).
    template <class TJob>
    void fn_7100A361A0(TUnk_A35840NodeList& io_rList, TUnk_A35840NodeList::IteratorEx& io_rIt);
    // Run the jobs from in_pFirst on (kinds 0, 1 and 2): each job sizes its buffer (ReserveBuffer), then fills each
    // item's output and hands it its part of the buffer (not identical yet).
    static AKRESULT fn_7100A36500(TUnk_A35840Job0* in_pFirst, AkUInt32 in_uFrames);
    static AKRESULT fn_7100A36780(TUnk_A35840Job1* in_pFirst, AkUInt32 in_uFrames);
    static AKRESULT fn_7100A368C0(TUnk_A35840Job2* in_pFirst, AkUInt32 in_uFrames);
    // Kind 1's item over in_uFrames frames: fn_7100A380D0 when the context has no frames of its own (the output's
    // values), fn_7100A384C0 when it has (also out_pBuffer's values). Not written (envelope stages).
    static void fn_7100A380D0(const TUnk_E5B7E0Params* in_pParams, AkUInt32 in_uFrames, TUnk_E5B7E0Point* out_pOutput,
                              AkReal32* out_pBuffer);
    static void fn_7100A384C0(const TUnk_E5B7E0Params* in_pParams, AkUInt32 in_uFrames, TUnk_E5B7E0Point* out_pOutput,
                              AkReal32* out_pBuffer);
    // Takes the finished contexts (TUnk_E5B720::IsFinished) out of the list, then has each run fn_7100A32560 and
    // drops its reference (deleting it at the last one).
    void fn_7100A36B00();

    TUnk_A35840List<TUnk_E5B720> m_ctxs;  // +0x0
    TUnk_A35840NodeList m_jobs1;          // +0x18: kind 1's jobs (TUnk_A35840Job1; role name)
    TUnk_A35840NodeList m_jobs0;          // +0x30: kind 0's jobs (TUnk_A35840Job0; role name)
    TUnk_A35840NodeList m_jobs2;          // +0x48: kind 2's jobs (TUnk_A35840Job2; role name)

};

#endif
