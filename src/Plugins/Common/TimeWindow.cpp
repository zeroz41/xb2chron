// "D:/wwise/SDK/source/SoundEngine/Plugins/Common/TimeWindow.cpp".
#include "Plugins/Common/TimeWindow.h"

void TimeWindow::fn_710095DFA0(AK::IAkPluginMemAlloc* in_pAllocator) {
    if (m_pfWindow) {
        in_pAllocator->Free(m_pfWindow);
        m_pfWindow = NULL;
    }
}
