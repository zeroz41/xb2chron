// The memory manager's per-thread hooks (inferred SDK AkMemoryMgr.cpp InitForThread / TermForThread / TrimForThread;
// see unit_710096A780.h).
#include "unit_71009691D0.h"

void fn_7100969920() {
    if (g_memSettings.pfInitForThread)
        g_memSettings.pfInitForThread();
}

void fn_7100969940() {
    if (g_memSettings.pfTermForThread)
        g_memSettings.pfTermForThread();
    fn_710096A090();
}

void fn_7100969970() {
    if (g_memSettings.pfTrimForThread)
        g_memSettings.pfTrimForThread();
    fn_710096A090();
}
