#ifndef AK_SOUNDENGINE_UNIT_710098CF00_H
#define AK_SOUNDENGINE_UNIT_710098CF00_H

#include "AK/SoundEngine/Common/IAkPlugin.h"

// The Opus decoder unit (codec ids 19 and 20, AKCODECID_AKOPUS / AKCODECID_AKOPUS_WEM in the SDK's AkTypes.h). Its
// two codec descriptors hold these factories; each allocates (pool 5) and constructs one object.
// Opus source decoder (0xC8 bytes, constructed by fn_7100992050 over the context); file and bank source factory.
IAkSoftwareCodec* fn_7100990860(void* in_pCtx);
// File codec object (8 bytes: vtable lbl_7100E56FC8 + 0x10 only).
IAkFileCodec* fn_71009908A0();
// The second codec's source decoder factory.
IAkSoftwareCodec* fn_71009908E0(void* in_pCtx);
// The second codec's file codec object.
IAkFileCodec* fn_7100990930();

#endif
