#include "unit_7100A48490.h"

// Wwise (Audiokinetic) 2024.1 sound engine: the node level TUnk_E5C258 (and, later in the unit, the node root
// TUnk_A4BE10). No symbols, RTTI or donor: names are placeholders.

TUnk_E5C258::TUnk_E5C258() : m_pPropBundle(0), m_uBelowThresholdMode(0), m_uVirtualQueueMode(0), m_uOtherMode(0) {}

TUnk_E5C258::~TUnk_E5C258() {
    fn_7100A537B0();
    if (m_pPropBundle) {
        fn_710096C3B0(2, m_pPropBundle);
    }
    m_pPropBundle = 0;
}

