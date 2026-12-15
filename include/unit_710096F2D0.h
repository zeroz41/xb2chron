#ifndef UNIT_710096F2D0_H
#define UNIT_710096F2D0_H

#include "AK/SoundEngine/Common/IAkPlugin.h"

// The code the split puts after AkMeterManager.cpp in its unit (0x710096F2D0..): a TU of its own (its own .init_array
// entries fn_710096F2D0 / fn_710096F310 / 0x71009712E0), the interactive music engine's (inferred: the SDK's
// AkMusicEngine.cpp: fw::SoundLibrary initializes it after the sound engine and terms it). The names are not the
// original's.

// The music engine's init settings (inferred the SDK's AkMusicSettings; the game keeps them on its stack).
struct TUnk_96F8D0Settings {
    AkReal32 m_fStreamingLookAheadRatio;  // +0x0: 1.0 by default (role inferred, unproven)
};

// The default settings (0x710096F8D0; inferred AK::MusicEngine::GetDefaultInitSettings).
void fn_710096F8D0(TUnk_96F8D0Settings& out_settings);
// Unregisters the engine's two global callbacks (location 0x10) (0x710096F8E0; inferred AK::MusicEngine::Term).
void fn_710096F8E0();
// The engine's global callbacks (registered by the init, fn_710096F480, for location 0x10).
void fn_710096F360(AK::IAkGlobalPluginContext* in_pContext, AkGlobalCallbackLocation in_eLocation, void* in_pCookie);
void fn_710096F460(AK::IAkGlobalPluginContext* in_pContext, AkGlobalCallbackLocation in_eLocation, void* in_pCookie);
// Terms the engine's state (fn_710096F460's body; also called by fn_710096F480).
void fn_710096F600();

#endif
