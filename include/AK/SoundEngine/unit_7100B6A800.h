#ifndef AK_SOUNDENGINE_UNIT_7100B6A800_H
#define AK_SOUNDENGINE_UNIT_7100B6A800_H

#include "AK/SoundEngine/Common/IAkPlugin.h"

// The Vorbis decoder unit (codec id 4, AKCODECID_VORBIS in the SDK's AkTypes.h). Its codec descriptor
// (lbl_7100E902F0) holds these factories; each allocates (pool 5) and constructs one object.
// Vorbis source decoder (0xF8 bytes); file and bank source factory.
IAkSoftwareCodec* fn_7100B6BE10(TUnk_E5BE80* in_pCtx);
// File codec object (a TUnk_E618B0, unit_7100B6D5C0.h).
IAkFileCodec* fn_7100B6BE60();
// Grain codec object (a TUnk_E61A18, unit_7100B6D5C0.h; 0x138 bytes, constructed by fn_7100B6E7A0).
IAkGrainCodec* fn_7100B6BEA0();

#endif
