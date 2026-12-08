// The end of the Vorbis decoder unit: the Vorbis codec's descriptor and registration (id 4).
#include "AK/SoundEngine/unit_7100B6A800.h"

// lbl_7100E902F0 / lbl_71011CE9B0 (the names are not the original's).
AkCodecDescriptor AkVorbisCodecDescriptor = {fn_7100B6BE10, fn_7100B6BE10, fn_7100B6BE60, fn_7100B6BEA0};

AK::PluginRegistration AkVorbisCodecRegistration(AKCOMPANYID_AUDIOKINETIC, 4, AkVorbisCodecDescriptor);
