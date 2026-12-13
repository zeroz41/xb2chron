// The meter effect's registration (id 129, with its global callback). The SDK places it in
// "D:/wwise/SDK/source/SoundEngine/Plugins/Effects/AkMeter/AkMeterFX.cpp"; the current split ends this unit with it.
#include "Plugins/Effects/AkMeter/AkMeterFX.h"
#include "Plugins/Effects/AkMeter/AkMeterFXParams.h"
#include "unit_710096C4C0.h"
#include "AK/Tools/NX/AkPlatformFuncs.h"

AK::PluginRegistration AkMeterFXRegistration(AkPluginTypeEffect, AKCOMPANYID_AUDIOKINETIC, 129, CreateAkMeterFX,
                                             CreateAkMeterFXParams, fn_710096EBB0, NULL);

// Malloc, Malign and Realloc (wip): one word each (`mov x4, ...`) until fn_710096CE40, whose name argument is unused,
// is defined in this file: the original passes no name to it (dead-argument elimination within the unit).
void* TUnk_E53E80::ReallocAligned(void* in_pMemAddress, size_t in_uSize, size_t in_uAlignment, const char* in_pszFile,
                                  AkUInt32 in_uLine) {
    void* pNew = fn_710096CE40(m_poolId, m_iArg, in_uSize, in_uAlignment, in_pszFile);
    if (in_pMemAddress && pNew) {
        size_t uOldSize = static_cast<const size_t*>(in_pMemAddress)[-1];
        AKPLATFORM::AkMemCpy(pNew, in_pMemAddress, AkMin(uOldSize, in_uSize));
    }
    return pNew;
}

