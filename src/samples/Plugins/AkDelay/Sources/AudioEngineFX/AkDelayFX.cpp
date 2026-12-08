#include "samples/Plugins/AkDelay/Sources/AudioEngineFX/AkDelayFX.h"

#include "samples/Plugins/AkDelay/Sources/AudioEngineFX/AkDelayFXParams.h"

// AK_PLUGIN_NEW's __FILE__; the line numbers passed with it are the original's __LINE__.
static const char s_file[] = "D:/wwise/SDK/samples/Plugins/AkDelay/Sources/AudioEngineFX/AkDelayFX.cpp";

AK::IAkPlugin* CreateAkDelayFX(AK::IAkPluginMemAlloc* in_pAllocator) {
    return new (in_pAllocator, s_file, 29) CAkDelayFX();
}

AK::IAkPluginParam* CreateAkDelayFXParams(AK::IAkPluginMemAlloc* in_pAllocator) {
    return new (in_pAllocator, s_file, 35) CAkDelayFXParams();
}
