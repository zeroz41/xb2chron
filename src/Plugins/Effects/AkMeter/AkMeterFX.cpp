#include "Plugins/Effects/AkMeter/AkMeterFX.h"

// AK_PLUGIN_NEW's __FILE__; the line number passed with it is the original's __LINE__.
static const char s_file[] = "D:/wwise/SDK/source/SoundEngine/Plugins/Effects/AkMeter/AkMeterFX.cpp";

AK::IAkPlugin* CreateAkMeterFX(AK::IAkPluginMemAlloc* in_pAllocator) {
    return new (in_pAllocator, s_file, 32) CAkMeterFX();
}
