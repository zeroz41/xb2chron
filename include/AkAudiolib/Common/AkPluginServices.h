#ifndef AKAUDIOLIB_COMMON_AKPLUGINSERVICES_H
#define AKAUDIOLIB_COMMON_AKPLUGINSERVICES_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "AkAudiolib/Common/AkHashTable.h"
#include "unit_71009699A0.h"
#include "unit_71009CF7B0.h"
#include "unit_710096A780.h"
#include "unit_7100A9FDC0.h"

// Wwise (Audiokinetic) plug-in services, from the "D:/wwise/SDK/source/SoundEngine/AkAudiolib/Common/
// AkPluginServices.cpp" string this unit's code allocates with. The game carries no symbols or RTTI for Wwise: the
// classes are named after their vtables (TUnk_<vtable>), the functions stay fn_<addr>. The global plug-in context's
// service entry (fn_71009D0EA0) hands out one static instance per service id through the getters below:
// 0 fn_7100A58290, 1 fn_7100A582F0, 2 fn_7100A58350, 3 fn_7100A583B0, 4 fn_7100A58470, 5 fn_7100A584D0,
// 6 fn_7100A58530, 0x10000 fn_7100A58410. Inferred SDK roles (comments only): 0 mixer, 3 audio-object priority,
// 4 hash table, 6 memory; the base is AK::IAkPluginService.

// A gain ramp (previous and next gain), passed by value in two float registers. Inferred SDK name AkRamp.
struct AkRamp {
    AkReal32 fPrev;
    AkReal32 fNext;
};

// The shared base: every service table starts with its empty destructor fn_7100A58590 (and the services' complete
// destructors are that one). Named after that destructor (it has no vtable of its own).
class TUnk_A58590 {
protected:
    virtual ~TUnk_A58590() {}
};

// Service 0 (vtable lbl_7100E5CAE8, instance lbl_7100E900B0): mixing entries forwarded to unit_7100A9FDC0.
class TUnk_E5CAE8 : public TUnk_A58590 {
public:
    virtual void fn_7100A585B0(AkAudioBuffer* in_pInput, AkAudioBuffer* in_pOutput, AkRamp in_gain) {
        fn_7100AA1950(in_pInput, in_pOutput, in_gain, 1.0f / in_pInput->uValidFrames);
    }
    virtual void fn_7100A58600(AkAudioBuffer* in_pInput, AkAudioBuffer* in_pOutput, AkRamp in_gain, void* in_pArg4,
                               void* in_pArg5) {
        AkChannelConfig channelConfig = in_pOutput->channelConfig;
        channelConfig.RemoveLFE();
        fn_7100AA1940(in_pInput, in_pOutput, channelConfig, in_gain, in_pArg4, in_pArg5,
                      1.0f / in_pOutput->MaxFrames());
    }
    virtual void fn_7100A58670(void* in_pSrc, void* io_pDst, AkReal32 in_fStartGain, AkReal32 in_fEndGain,
                               AkUInt16 in_uNumFrames) {
        if (in_uNumFrames) {
            fn_7100AA1930(in_pSrc, io_pDst, in_uNumFrames, in_fStartGain,
                          (in_fEndGain - in_fStartGain) / in_uNumFrames);
        }
    }
    virtual void fn_7100A586A0(AkAudioBuffer* in_pSrc, AkAudioBuffer* io_pDst, bool in_bFlag) {
        fn_7100AA1810(in_pSrc, io_pDst, in_bFlag);
    }
    virtual void fn_7100A586B0(AkAudioBuffer* in_pSrc, AkAudioBuffer* io_pDst, bool in_bFlag) {
        fn_7100AA1920(in_pSrc, io_pDst, in_bFlag);
    }
    virtual void fn_7100A586C0(void* in_pArg0, void* in_pArg1, void* in_pArg2, void* in_pArg3, AkUInt32 in_uArg4) {
        fn_7100AA1980(in_pArg0, in_pArg1, in_pArg2, in_pArg3, in_uArg4);
    }
    virtual void fn_7100A586E0(void* in_pArg0, void* in_pArg1, void* in_pArg2, void* in_pArg3, void* in_pArg4,
                               AkUInt32 in_uArg5, AkUInt32 in_uArg6) {
        fn_7100AA1B80(in_pArg0, in_pArg1, in_pArg2, in_pArg3, in_pArg4, in_uArg5, in_uArg6);
    }
    virtual void fn_7100A58700(void* in_pArg0, void* in_pArg1, void* in_pArg2, void* in_pArg3, void* in_pArg4,
                               void* in_pArg5, AkUInt32 in_uArg6) {
        fn_7100AA1BC0(in_pArg0, in_pArg1, in_pArg2, in_pArg3, in_pArg4, in_pArg5, in_uArg6);
    }
    virtual void fn_7100A58720(void* in_pArg0, void* in_pArg1, void* in_pArg2, void* in_pArg3, void* in_pArg4,
                               void* in_pArg5, void* in_pArg6, AkUInt32 in_uArg7, AkUInt32 in_uArg8) {
        fn_7100AA1E50(in_pArg0, in_pArg1, in_pArg2, in_pArg3, in_pArg4, in_pArg5, in_pArg6, in_uArg7, in_uArg8);
    }
};

// Service 1 (vtable lbl_7100E5CB50, instance lbl_7100E900B8): both entries advance the engine's random generator.
class TUnk_E5CB50 : public TUnk_A58590 {
public:
    virtual AkUInt64 fn_7100A58760() { return g_akRandomSeed = g_akRandomSeed * 6364136223846793005ULL + 1; }
    virtual AkUInt64 fn_7100A58790() { return g_akRandomSeed = g_akRandomSeed * 6364136223846793005ULL + 1; }
};

// Service 2 (vtable lbl_7100E5CB80, instance lbl_7100E900C0): entries over a voice's metadata (they look up item
// 0x3850009 in the context's +0x68/+0x70 array); not written yet, so declared out of line here.
class TUnk_E5CB80 : public TUnk_A58590 {
public:
    virtual void fn_7100A587E0();
    virtual void fn_7100A58860();
    virtual void fn_7100A58B30();
    virtual void fn_7100A58BB0();
    virtual void fn_7100A58C20();
    virtual void fn_7100A58C80();
    virtual void fn_7100A58CA0();
};

// What the priority service reads and writes: a byte at 0x5C of each object (inferred: AkAudioObject::priority).
// The type and member names are not the original's.
struct AkServicePriorityObject {
    AkUInt8 pad_0[0x5C];
    AkUInt8 priority;
};

// Service 3 (vtable lbl_7100E5CBD8, instance lbl_7100E900C8): copies the objects' priority bytes out and back.
class TUnk_E5CBD8 : public TUnk_A58590 {
public:
    virtual void fn_7100A58CE0(AkServicePriorityObject** in_ppObjects, AkInt32 in_iNumObjects,
                               AkUInt8* out_pPriorities) {
        for (AkInt32 i = 0; i < in_iNumObjects; ++i) {
            out_pPriorities[i] = in_ppObjects[i]->priority;
        }
    }
    virtual void fn_7100A58DC0(AkServicePriorityObject** io_ppObjects, AkInt32 in_iNumObjects,
                               const AkUInt8* in_pPriorities) {
        for (AkInt32 i = 0; i < in_iNumObjects; ++i) {
            io_ppObjects[i]->priority = in_pPriorities[i];
        }
    }
};

// Service 4 (vtable lbl_7100E5CC08, instance lbl_7100E900D8): entries forwarded to the hash-table code of
// AkHashTable.cpp.
class TUnk_E5CC08 : public TUnk_A58590 {
public:
    virtual void fn_7100A58EB0(void* io_pTable, void* in_pArg1, AkUInt32 in_uArg2, AkUInt32 in_uArg3,
                               AkUInt32 in_uArg4) {
        fn_7100A2B210(io_pTable, in_pArg1, in_uArg2, in_uArg3, in_uArg4);
    }
    virtual void fn_7100A58ED0(AkHashTableBase<AkUInt64>* io_pTable, AK::IAkPluginMemAlloc* in_pAlloc) {
        fn_7100A2B310(io_pTable, in_pAlloc);
    }
    virtual void fn_7100A58EE0(AkHashTableBase<AkUInt64>* io_pTable) { fn_7100A2B360(io_pTable); }
    virtual void fn_7100A58EF0(void* io_pTable, void* in_pArg1, void* in_pArg2) {
        fn_7100A2B3B0(io_pTable, in_pArg1, in_pArg2);
    }
    virtual void fn_7100A58F00(void* io_pTable, AkUInt32 in_uArg1) { fn_7100A2B760(io_pTable, in_uArg1); }
    virtual void fn_7100A58F10(void* io_pTable, void* in_pArg1) { fn_7100A2B920(io_pTable, in_pArg1); }
};

// Service 6 (vtable lbl_7100E5CC58, instance lbl_7100E900E8): hands out the engine's plug-in allocators. The
// flanger, guitar distortion and harmonizer Init cache this service and its fn_7100A58F50 result in statics.
class TUnk_E5CC58 : public TUnk_A58590 {
public:
    virtual TUnk_E53E80* fn_7100A58F30() { return &g_pluginServiceAllocA; }
    virtual TUnk_E53E80* fn_7100A58F40() { return &g_pluginServiceAllocB; }
    virtual TUnk_E53E38* fn_7100A58F50() { return &g_pluginServiceAllocC; }
    virtual void fn_7100A58F60() { fn_7100969C00(); }
    virtual void fn_7100A58F70(void* in_pArg) { fn_7100969E20(in_pArg); }
};

// What service 0x10000 creates (vtable lbl_7100E5CCD0, 0x10 bytes from pool 6): owns a TUnk_A40B70.
class TUnk_E5CCD0 {
public:
    explicit TUnk_E5CCD0(TUnk_A40B70* in_pPool) : m_pPool(in_pPool) {}
    virtual ~TUnk_E5CCD0();
    // Builds a job object on the stack over m_pPool (fn_7100A59160) and runs it (fn_7100A59630); not written yet.
    virtual void fn_7100A590D0();
    virtual void fn_7100A59140();

    TUnk_A40B70* m_pPool;
};

// Service 0x10000 (vtable lbl_7100E5CCA0, instance lbl_7100E900D0): creates and destroys TUnk_E5CCD0 objects.
class TUnk_E5CCA0 : public TUnk_A58590 {
public:
    virtual TUnk_E5CCD0* fn_7100A58F80();
    virtual void fn_7100A59020(TUnk_E5CCD0* in_pObject);
};

// Service 5 (vtable lbl_7100E5CD18, instance lbl_7100E900E0): its entries (fn_7100A59F30, fn_7100A59FA0) and deleting
// destructor (fn_7100A5A2E0) sit in unit_7100A59160, which continues this file (split lead).
class TUnk_E5CD18 : public TUnk_A58590 {
public:
    virtual void fn_7100A59F30();
    virtual void fn_7100A59FA0();
};

TUnk_E5CAE8* fn_7100A58290();
TUnk_E5CB50* fn_7100A582F0();
TUnk_E5CB80* fn_7100A58350();
TUnk_E5CBD8* fn_7100A583B0();
TUnk_E5CCA0* fn_7100A58410();
TUnk_E5CC08* fn_7100A58470();
TUnk_E5CD18* fn_7100A584D0();
TUnk_E5CC58* fn_7100A58530();

#endif
