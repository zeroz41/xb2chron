#ifndef PLUGINS_COMMON_TIMEWINDOW_H
#define PLUGINS_COMMON_TIMEWINDOW_H

#include "AK/SoundEngine/Common/IAkPlugin.h"

// The phase vocoders' analysis window (0x10 bytes): the class of
// "D:/wwise/SDK/source/SoundEngine/Plugins/Common/TimeWindow.cpp" (the string its Init fn_710095D6A0 allocates the
// window with; class name from that file, the SDK's own not applied). AkPhaseVocoder holds one at its start: its
// constructor zeroes all three fields, its Term frees the window through fn_710095DFA0. Field names are roles (not the
// original's).
class TimeWindow {
public:
    TimeWindow() : m_pfWindow(NULL), m_uWindowSize(0), m_fWindowScale(0.0f) {}

    // Init: stores the size, allocates size / 2 floats and fills them by window type (1..3) and the two options.
    AKRESULT fn_710095D6A0(AK::IAkPluginMemAlloc* in_pAllocator, AkUInt32 in_uWindowSize, AkUInt32 in_eWindowType,
                           bool in_bOption1, bool in_bOption2);
    // Term: frees the window.
    void fn_710095DFA0(AK::IAkPluginMemAlloc* in_pAllocator);

    AkReal32* m_pfWindow;     // 0x00
    AkUInt32 m_uWindowSize;   // 0x08
    AkReal32 m_fWindowScale;  // 0x0C: read as a float by the vocoder's Execute fn_710095F060
};

#endif
