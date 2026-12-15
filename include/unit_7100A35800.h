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

// The object TUnk_1CA668 (g_pRenderHook) points at: a list of contexts (count, last, first, linked through
// TUnk_E5B720::m_pNextItem; inferred the SDK's AkListBare with count and last policies, the policies' members first).
// Named after its member fn_7100A35840; the name is not the original's.
class TUnk_A35840 {
public:
    // Takes a reference on in_pCtx and adds it at the end of the list (fn_7100A342A0 and fn_7100A34500 call it).
    void fn_7100A35800(TUnk_E5B720* in_pCtx);

    AkUInt32 m_ulNumListItems;  // +0x0
    TUnk_E5B720* m_pLast;       // +0x8
    TUnk_E5B720* m_pFirst;      // +0x10
};

#endif
