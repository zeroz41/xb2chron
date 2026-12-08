// The end of the Opus decoder unit: the two Opus codecs' descriptors and registrations (ids 19 and 20).
#include "AK/SoundEngine/unit_710098CF00.h"

// lbl_7100E8FFA8 / lbl_7100E8FFC8; lbl_71011CA338 / lbl_71011CA3A8 (the names are not the original's).
AkCodecDescriptor AkOpusCodecDescriptor = {fn_7100990860, fn_7100990860, fn_71009908A0, NULL};
AkCodecDescriptor AkOpusWemCodecDescriptor = {fn_71009908E0, fn_71009908E0, fn_7100990930, NULL};

AK::PluginRegistration AkOpusCodecRegistration(AKCOMPANYID_AUDIOKINETIC, 19, AkOpusCodecDescriptor);
AK::PluginRegistration AkOpusWemCodecRegistration(AKCOMPANYID_AUDIOKINETIC, 20, AkOpusWemCodecDescriptor);
