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
// a name's id: the FNV-1 hash of its lowercased characters, 0x811C9DC5 for none (inferred
// AK::SoundEngine::GetIDFromString; SoundLibrary keys its banks by it)
unsigned int fn_71009CFD80(const char* name);
// loads a bank by name at once, its id out; 1 (AK_Success) when it loaded (inferred AK::SoundEngine::LoadBank, the
// synchronous form; fw::SoundLibrary::fn_710072CC40 with its flag)
int fn_71009D33E0(const char* name, unsigned int& bankId, int bankType);
// starts loading a bank by name, its id out; the callback gets the bank id, its memory, the result and the cookie
// when it finishes (inferred AK::SoundEngine::LoadBank, the asynchronous form; fw::SoundLibrary::fn_710072CC40)
int fn_71009D35C0(const char* name, void (*callback)(unsigned int, const void*, int, void*), void* cookie,
                  unsigned int& bankId, int bankType);
// starts unloading a bank by its id (and memory, null for a file bank); the callback as fn_71009D35C0's (inferred
// AK::SoundEngine::UnloadBank, the asynchronous form; fw::SoundLibrary::fn_710072D040)
int fn_71009D3920(unsigned int bankId, const void* memory, void (*callback)(unsigned int, const void*, int, void*),
                  void* cookie, int bankType);

#endif
