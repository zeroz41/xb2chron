#ifndef UNIT_7100A13620_PTR_H
#define UNIT_7100A13620_PTR_H

// Included only by unit_7100A13620.cpp.
#include "unit_710097EF80.h"  // TUnk_E5B5A0, AkIndexablePtr
#include "unit_71009CF7B0.h"  // g_pIndex

// File-local on purpose (an anonymous namespace, so each including file gets its own internal-linkage copy and
// emits no code unless it uses it): the callers in unit_7100A13620.cpp match only with an internal-linkage constructor.
namespace {

// A counted pointer to the game parameter (index 6) of an id, null when there is none (named after its constructor
// fn_7100A14340; the name is not the original's). The switch manager's game-parameter paths (fn_7100A140C0,
// fn_7100A144C0, fn_7100A14680, fn_7100A14860, fn_7100A15060) pass the pointer's address in x0 and the constructor
// clears it before the lookup. File-local: the callers keep the pointer in a register across their calls, which needs
// a constructor that is neither an alias (an exported one's complete constructor is) nor replaceable.
class TUnk_A14340Ptr : public AkIndexablePtr<TUnk_E5B5A0> {
public:
    explicit TUnk_A14340Ptr(AkUInt32 in_id) {
        Attach(g_pIndex->m_items[6].fn_71009E04C0<TUnk_E5B5A0>(in_id));
    }
};

}  // namespace

#endif
