#ifndef AK_SOUNDENGINE_UNIT_71009CF7B0_H
#define AK_SOUNDENGINE_UNIT_71009CF7B0_H

// The sound engine's public calls (split unit unit_71009CF7B0) that Switch 2's sound library (classes/fw/
// unit_7100728860.h) makes. Placeholders: the arguments read like the Wwise SDK's AK::SoundEngine functions named
// in each comment, an inference from the argument lists and AKRESULT values, not a name from a symbol.

// sets an RTPC's value: id (a name's hash), value, game object (~0 for all), change time in milliseconds, fade curve,
// bypass of the interpolation (inferred AK::SoundEngine::SetRTPCValue; fn_710072CBB0 sets the master volume with it)
int fn_71009CFA90(unsigned int rtpcId, float value, unsigned long gameObject, int durationMs, int curve, bool bypass);
// renders the audio frame; 102 (AK_NotInitialized) before the engine runs (inferred AK::SoundEngine::RenderAudio;
// fn_710072B280 calls it after pausing every sound)
int fn_71009D2000(bool allowSyncRender);

#endif
