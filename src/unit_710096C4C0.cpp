// The meter effect's registration (id 129, with its global callback). The SDK places it in
// "D:/wwise/SDK/source/SoundEngine/Plugins/Effects/AkMeter/AkMeterFX.cpp"; the current split ends this unit with it.
#include "Plugins/Effects/AkMeter/AkMeterFX.h"
#include "Plugins/Effects/AkMeter/AkMeterFXParams.h"

AK::PluginRegistration AkMeterFXRegistration(AkPluginTypeEffect, AKCOMPANYID_AUDIOKINETIC, 129, CreateAkMeterFX,
                                             CreateAkMeterFXParams, fn_710096EBB0, NULL);
