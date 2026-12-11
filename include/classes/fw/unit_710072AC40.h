#ifndef CLASSES_FW_UNIT_710072AC40_H
#define CLASSES_FW_UNIT_710072AC40_H

namespace fw { enum SoundCategory : int; }
namespace fw { enum SoundVolumeType : int; }
namespace mm { class Vec3; }
#include "mm/mtl/FixStr.h"

// Switch 2's sound system, part 3 (split unit unit_710072AC40): see classes/fw/unit_7100728860.h. Placeholders;
// each comment names the SoundManager member that forwards to it (Switch 1's ISoundDriver call there).
namespace fw {
bool fn_710072AC40(unsigned long handle);  // isValid: the handle's sound exists
bool fn_710072AD70(unsigned long handle);  // isPrepared (isReady); isPreparing returns its negation
void fn_710072AD90(unsigned long handle, bool pause, float fade);  // pause
void fn_710072AAC0(int kind);  // stopBgmAll passes 1, stopSeAll 2
bool fn_710072B0E0(unsigned long handle);  // isPause
void fn_710072B280(bool pause, float fade);  // pauseAll's driver call
float fn_710072B380(unsigned long handle);  // getPlayTime's time
float fn_710072B4C0(unsigned long handle);  // getTotalTime's time
void fn_710072B5F0(unsigned long handle, float volume, float fade);  // setVolume
// getVolume's (Switch 2 does not pass getVolume's volume type: fn_710072BA40 reads no second argument)
float fn_710072BA40(unsigned long handle);
void fn_710072BB70(unsigned long handle, float pitch);  // setPitch (its fade is not passed)
void fn_710072BDC0(unsigned long handle, const mm::Vec3& pos);  // setPos
void fn_710072C3C0(SoundCategory category, float volume, float fade);  // setCategoryVolume
void fn_710072C480(SoundCategory category, float pitch, float fade);  // setCategoryPitch
void fn_710072C500(unsigned long handle, SoundCategory category);  // setCategory
bool fn_710072C630(unsigned long handle);  // isLoop(handle)
bool fn_710072CA10(unsigned long handle, float time);  // setPlayTime
void fn_710072CBB0(int category, float volume, float fade);  // update: the master volume (category 0, fade 0)
void fn_710072E190(bool flag);  // setupGameType hands it its flag
bool fn_710072C900(const mm::mtl::FixStr<128>& name);  // isLoop(id, pack): whether the sound of that name loops
bool fn_710072D490(const mm::mtl::FixStr<128>& bank);  // SoundManager::fn_7100199120: the bank ("<pack>.bnk") is loaded
// SoundManager::fn_7100198970's: releases a bank by name ("<name>.bnk": GfEvtSe::destroySe; the manager's
// destructor and finalize call it too). The resident banks (Init.bnk and the 14 startup ones) are kept. The name is a
// plain string: the original calls strcmp on it, which a pointer of known size (a FixStr) would have expanded
void fn_710072CEC0(const char* bank);
// loads a bank by name ("<name>.bnk": SoundManager::registPack and fn_71001987C0; every caller passes 0 as the
// second, a 32-bit value fn_710072CC40 stores with the request)
void fn_710072CC10(const mm::mtl::FixStr<128>& bank, int param);
// stores value in the sound system's object (lbl_71011BEFC8 +0xF4) when there is one (SoundManager::fn_710019A6A0)
void fn_710072E4D0(float value);
// sets up a sound category of the sound system's object (lbl_71011BEFC8): looks the category up by id and copies
// its name ("<NAME>(<id>)", strlen/strcpy) and volume in (SoundManager::initialize, ids 1..17, volume 1)
void fn_710072C120(int category, float volume, const char* name);
// requests the startup banks (a 14-entry table of names, fn_710072CC40 per entry) when the sound system's object
// exists; true then, false without it (SoundManager::initialize, after the categories)
bool fn_710072D200();
// Switch 2's SoundSsdDriver::reloadBgmVolume: when the sound system's object (lbl_71011BEFC8) exists, loads
// "sound/ira_vol.csvb" (dlc != 0) or "sound/bgm_vol.csvb" into its volume table (+0xA238); a negative dlc reads
// SoundManager's (TitleStateChangeGameType::update passes the Ira flag)
void fn_710072E450(int dlc);
}  // namespace fw

#endif
