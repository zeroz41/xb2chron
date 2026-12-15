// Wwise (Audiokinetic) 2024.1 code of unit_7100A90C90 (no symbols): the sound engine's thread-local slots
// (unit_7100A90C90.h) and the transition's structors (TUnk_A90F80, unit_7100A90F00.h). The names are not the
// original's.
#include "unit_7100A90C90.h"

#include "unit_7100A90F00.h"

volatile AkUInt32 g_akTlsSlots[4] = {0x80, 0, 0, 0};

// fn_7100A90C90 (take a slot), fn_7100A90D90 / fn_7100A90E10 (this thread's value, thread-local arrays at thread-pointer
// offsets 0x28 and 0x48) and the transition's constructor fn_7100A90E90 are not written yet.

void fn_7100A90D60(AkUInt32 in_key) {
    AkUInt32 uIndex = in_key & 0x7F;
    if (__atomic_load_n(&g_akTlsSlots[uIndex], __ATOMIC_SEQ_CST) == in_key) {
        __atomic_compare_exchange_n(&g_akTlsSlots[uIndex], &in_key, in_key & 0x7FFFFFFF, false, __ATOMIC_SEQ_CST,
                                    __ATOMIC_SEQ_CST);
    }
}

TUnk_A90F80::~TUnk_A90F80() {
    m_users.term();
}
