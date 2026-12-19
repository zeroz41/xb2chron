#ifndef CLASSES_TUNK_E5D488_H
#define CLASSES_TUNK_E5D488_H

#include "unit_7100A70AE0.h"  // SpatialListedComponent
#include "unit_7100A89490.h"  // AkStateMap

// Wwise (Audiokinetic) 2024.1 code of unit_7100A66EA0 with no symbols, no RTTI. The names are not the original's.

// The 8-byte value TUnk_E5D488 keeps per key (copied whole; role names, not the original's).
struct TUnk_E5D488Value {
    AkUInt32 m_uFirst;   // +0x0 (role unproven)
    AkUInt32 m_uSecond;  // +0x4 (role unproven)
};

// table 0x7100E5D488 (no RTTI; D2 fn_7100A6A710, D0 fn_7100A6A7C0): a listed component of a game object (its base's
// table 0x7100E5D4B0, D2 fn_7100A6A860, D0 fn_7100A6A8D0; list lbl_71011CA248), 0x30 bytes from pool 4, built by the
// registry's fn_7100A69700 into TUnk_A70410::m_pKeyedValues (slot 5). It keeps a TUnk_E5D488Value per 32-bit key (its
// array grows through fn_7100A6A940). The name is not the original's.
class TUnk_E5D488 : public SpatialListedComponent<TUnk_E5D488> {
public:
    virtual ~TUnk_E5D488() { m_values.Term(); }  // fn_7100A6A710 (D0 fn_7100A6A7C0)

    AkStateMap<AkUInt32, TUnk_E5D488Value> m_values;  // +0x20 (role name)
};

#endif
