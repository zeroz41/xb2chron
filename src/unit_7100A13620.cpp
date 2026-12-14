// Wwise (Audiokinetic) 2024.1 code of unit_7100A13620 (no symbols, no RTTI): the switch watchers (unit_7100A13620.h)
// and the game object's registry hand-offs. The names are not the original's.
#include "unit_7100A13620.h"
#include "unit_71009F6DB0.h"  // TUnk_A70410
#include "unit_7100A66EA0.h"  // TUnk_1CA628
#include "unit_71009CF7B0.h"  // g_pObjectRegistry
#include "unit_710096A780.h"  // AkDelete
#include "unit_7100A70AE0.h"  // SpatialComponentBase

// The component slots are cleared in the body: the original stores the count and the flag first.
TUnk_A70410::TUnk_A70410(AkUInt64 in_id) : m_id(in_id), m_lRef(1), m_bInRegistry(true) {
    m_pPositions = 0;
    m_pOtherComponent = 0;
    m_pLinkedComp = 0;
    for (AkUInt32 i = 0; i < 2; ++i) {
        m_pMidComponents[i] = 0;
    }
    m_pKeyedValues = 0;
    m_pTracker = 0;
    m_pLateComponents[0] = 0;
    m_pLateComponents[1] = 0;
    m_pTracked = 0;
}

void fn_7100A13660(SpatialComponentBase*& io_pComponent) {
    if (io_pComponent) {
        AkDelete(4, io_pComponent);
    }
    io_pComponent = 0;
}

void TUnk_A70410::fn_7100A138A0() {
    g_pObjectRegistry->fn_7100A67C20(this);
}

void TUnk_A70410::fn_7100A138C0() {
    g_pObjectRegistry->fn_7100A67D20(this);
}
