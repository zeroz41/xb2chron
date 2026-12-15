#ifndef UNIT_7100A227E0_H
#define UNIT_7100A227E0_H

#include "AK/SoundEngine/Common/IAkPlugin.h"

// Wwise (Audiokinetic) code of unit_7100A227E0 with no symbols, no RTTI: the lower engine's platform functions
// (inferred the SDK's CAkLEngine platform part) and the layer container (AkAudiolib/Common/TUnk_E5ACF8.h).

struct TUnk_ThreadProperties;  // AK/SoundEngine/unit_7100B60DF0.h
struct TUnk_1CB120;            // unit_71009CF7B0.h

// Fills the first four thread settings of the platform init settings (+0x0..+0x7F) with their defaults: priority 15
// (16 for the third), stack 0x20000, any core, affinity 0x3F. Only fn_7100AD0220 calls it (role inferred).
void fn_7100A227E0(TUnk_ThreadProperties* out_pThreads);

// Empty here: the audio manager's fn_71009E3770 calls it when the engine has no audio thread, the audio thread's loop
// fn_7100ACFFE0 calls it too (role unproven).
void fn_7100A22840();

// Called where the engine's performing ends: by the audio thread's loop fn_7100ACFFE0 once it is asked to stop, and by
// the audio manager's fn_71009E3800 when the engine has no audio thread; tail-calls fn_7100A3E540.
void fn_7100A22850();

class TUnk_E5F870;  // unit_7100ABA820.h

// Deletes a lower-engine voice: fn_7100AC54B0 (in_uArg), the voice's slot 0, then gives it back to pool 5. Every
// caller passes 0, 0; the second argument is not read (roles unproven).
void fn_7100A228D0(TUnk_E5F870* in_pVoice, AkUInt32 in_uUnused, AkUInt32 in_uArg);
// Deletes the voices of the list at lbl_71011CB0D8 with fn_7100A228D0 (fn_7100A99AE0's last step; it lies in
// unit_7100A1F7E0's range; role unproven).
void fn_7100A22760();

// Copies the given platform init settings into g_platformInitSettings (4 for a zero +0xE8 count) and back, or takes
// the defaults (fn_7100AD0220) without them; the sound engine's init fn_71009D1200 calls it (inferred the lower
// engine's ApplyGlobalSettings).
void fn_7100A22860(TUnk_1CB120* io_pSettings);

// An output's settings (0x10 bytes; inferred AkOutputSettings: share set, device id, panning rule, channel
// configuration). The names are not the original's.
struct TUnk_A22960 {
    AkUInt32 m_uShareSetID;            // +0x0 (role unproven)
    AkUInt32 m_uDeviceID;              // +0x4 (role unproven)
    AkUInt8 m_ePanningRule;            // +0x8 (role unproven)
    AkChannelConfig m_channelConfig;   // +0xC (role unproven)
};

// Clears an output's settings (fn_7100AD0300 tail-calls it; inferred the lower engine's GetDefaultOutputSettings).
void fn_7100A22960(TUnk_A22960& out_settings);

// Sets the panning rule of the output device in_deviceID (fn_7100A3FC40), then refreshes every listener
// (TUnk_E58100::fn_71009D4EE0); nothing without the device (lead: the SDK's SetPanningRule; role unproven).
void fn_7100A22920(AkUInt64 in_deviceID, AkUInt8 in_ePanningRule);

// Tail-calls fn_7100A3ED70 (TUnk_1CA618::fn_71009DED20 calls it first; role unproven).
void fn_7100A22970();

// Empty, with no direct caller (role unproven).
void fn_7100A22980();

#endif
