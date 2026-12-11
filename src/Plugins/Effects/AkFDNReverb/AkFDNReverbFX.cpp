#include "Plugins/Effects/AkFDNReverb/AkFDNReverbFX.h"

// AK_PLUGIN_NEW's __FILE__; the line number passed with it is the original's __LINE__.
static const char s_file[] = "D:/wwise/SDK/source/SoundEngine/Plugins/Effects/AkFDNReverb/AkFDNReverbFX.cpp";

AK::IAkPlugin* CreateAkFDNReverbFX(AK::IAkPluginMemAlloc* in_pAllocator) {
    return new (in_pAllocator, s_file, 115) CAkFDNReverbFX();
}
