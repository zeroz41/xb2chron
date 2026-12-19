#ifndef UNIT_710096F2D0_H
#define UNIT_710096F2D0_H

#include "AK/SoundEngine/Common/IAkPlugin.h"

class TUnk_9EB7D0;
class TUnk_A70410;
class TUnk_E54108;
struct TUnk_CtxTransition;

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
// Tell every music context (the list at lbl_71011CA268+8, each one's +0x60 context's +0x50 part) that the loaded bank
// in_pSlot / the media data in_pData goes away (TUnk_E57CE8::fn_71009CD520 / fn_71009CD5E0, the bools passed on).
// Called by the hooks fn_7100979270 / fn_7100979280 (unit_71009743E0) with in_bReload true.
void fn_7100970840(TUnk_9EB7D0* in_pSlot, bool in_bReload);
void fn_71009708C0(const AkUInt8* in_pData, bool in_bReload, bool in_bArg3);
// Stop / pause / resume the music node in_pNode's contexts (for in_pGameObj and in_playingID, null / 0 for all) with
// the transition in_rTrans; resume also takes the action's +0x1E flag. The music node's slots 21 and 24 (the action
// kinds 0, 1, 2) call them. Lead, inferred: the SDK's CAkMusicRenderer::Stop / Pause / Resume.
bool fn_710096FE80(TUnk_E54108* in_pNode, TUnk_A70410* in_pGameObj, TUnk_CtxTransition& in_rTrans,
                   AkUInt32 in_playingID);
bool fn_7100970040(TUnk_E54108* in_pNode, TUnk_A70410* in_pGameObj, TUnk_CtxTransition& in_rTrans,
                   AkUInt32 in_playingID);
bool fn_71009701C0(TUnk_E54108* in_pNode, TUnk_A70410* in_pGameObj, TUnk_CtxTransition& in_rTrans,
                   bool in_bIsMasterResume, AkUInt32 in_playingID);

#endif
