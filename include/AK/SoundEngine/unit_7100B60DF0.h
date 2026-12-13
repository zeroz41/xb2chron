#ifndef AK_SOUNDENGINE_UNIT_7100B60DF0_H
#define AK_SOUNDENGINE_UNIT_7100B60DF0_H

#include "AK/SoundEngine/Common/IAkPlugin.h"

// The stream manager's public calls (split unit unit_7100B60DF0) that Switch 2's low-level IO hook
// (AK/SoundEngine/unit_7100195770.h, TUnk_E1FAA0) makes. Placeholders: they read like the Wwise SDK's
// AK::StreamMgr functions named in each comment, an inference from their bodies and callers, not a name from a symbol.

class TUnk_E1FBA0;
class TUnk_E1FBC8;
struct TUnk_DeviceSettings;

// the file location resolver the stream manager asks (a global, 0x71011CE968) (inferred
// AK::StreamMgr::GetFileLocationResolver)
TUnk_E1FBA0* fn_7100B60E10();
// sets that resolver (inferred AK::StreamMgr::SetFileLocationResolver)
void fn_7100B60F30(TUnk_E1FBA0* resolver);
// creates a streaming device over a low-level IO hook, its id out (inferred AK::StreamMgr::CreateDevice)
AKRESULT fn_7100B60F40(const TUnk_DeviceSettings& settings, TUnk_E1FBC8* hook, AkDeviceID& deviceId);
// destroys a streaming device (inferred AK::StreamMgr::DestroyDevice)
void fn_7100B61200(AkDeviceID deviceId);
// sets the current language's name (at most 31 characters, no trailing '/'; 2 (AK_Fail) for none) (inferred
// AK::StreamMgr::SetCurrentLanguage; fw::fn_7100728A80 passes "jp" or "en")
AKRESULT fn_7100B613C0(const char* language);
// the current language's name (a buffer at 0x71011CE990) (inferred AK::StreamMgr::GetCurrentLanguage)
const char* fn_7100B614B0();

#endif
