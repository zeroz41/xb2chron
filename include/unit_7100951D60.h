#ifndef UNIT_7100951D60_H
#define UNIT_7100951D60_H

#include "AK/SoundEngine/Common/IAkPlugin.h"

// The FFT library of the phase vocoders (unit_7100951D60: plan, setup, the forward/inverse drivers and the stage
// butterflies). A mixed-radix FFT in the KISS FFT style: the size is factored into radix-3, radix-4 (a radix-2 left
// over merges with one into radix-8) and radix-5 stages plus one generic stage for any other factor, and a real FFT
// (kind 1) runs a half-size complex FFT plus one split stage. No symbols: every name here is a role name, not the
// original's (KISS FFT is a lead for the algorithm only).

// One complex value of the FFT buffers (8 bytes).
struct AkFFTComplex {
    AkReal32 r;
    AkReal32 i;
};

// One stage of a plan: (length, the stage's two plan values, input, its twiddles/data, output).
typedef void (*AkFFTStageFunc)(AkUInt32 in_uLength, AkUInt32 in_uParamA, AkUInt32 in_uParamB,
                               const AkFFTComplex* in_pIn, const AkFFTComplex* in_pTwiddles, AkFFTComplex* out_pOut);

// The FFT state (0x40-byte header followed by its arrays; fn_7100953760 gives the whole size, fn_71009539E0 builds it).
struct AkFFTState {
    AkFFTComplex** m_ppStageData;       // 0x00: per stage, its twiddles (laid out by fn_7100952320)
    AkUInt32* m_puStageParamA;          // 0x08: per stage, first value passed to its function (role unproven)
    AkUInt32* m_puStageParamB;          // 0x10: per stage, second value passed to its function (role unproven)
    AkFFTStageFunc* m_pfnForward;       // 0x18: per stage, the forward function
    AkFFTStageFunc* m_pfnInverse;       // 0x20: per stage, the inverse function
    AkUInt32 m_uNumStages;              // 0x28
    AkUInt32 m_uSize;                   // 0x2C: the FFT size
    AkUInt32 m_eKind;                   // 0x30: 1 = real input (a half-size complex FFT plus the split stage)
    AkUInt8 pad_34[0xC];
};

// Fills in_pKinds (one stage kind per stage, 0..10) for a plan of in_eKind and in_uSize (not written).
void fn_7100951E20(AkInt32* out_pKinds, AkUInt32 in_eKind, AkUInt32 in_uSize);
// Lays the stage data out after out_ppStageData (one pointer per stage, each block 16-aligned) and returns the bytes
// used including the pointer table.
AkUInt32 fn_7100952320(AkFFTComplex** out_ppStageData, const AkFFTState* in_pState, const AkInt32* in_pKinds);
// Fills the stage data, values and functions (not written).
void fn_7100952440(AkFFTState* io_pState, const AkInt32* in_pKinds);
void fn_7100953500(AkFFTState* io_pState, const AkInt32* in_pKinds);  // not written
// Points the state's arrays into the block after its header; returns the state's whole size.
AkUInt32 fn_71009536D0(AkFFTState* io_pState, const AkInt32* in_pKinds);
// Bytes of the FFT state for (in_eKind, in_uSize); 0 when the size gives no stage.
AkUInt32 fn_7100953760(AkUInt32 in_eKind, AkUInt32 in_uSize);
// Bytes of the scratch buffer a transform needs (one complex value per point).
AkUInt32 fn_71009539D0(const AkFFTState* in_pState);
// Builds the state in io_pState (fn_7100953760's size); a real FFT of an odd size is refused.
void fn_71009539E0(AkFFTState* io_pState, AkUInt32 in_eKind, AkUInt32 in_uSize, AkUInt32 in_uOption);
// Runs the stages (inverse when in_bInverse; a real inverse runs the split stage first), ping-ponging between io_pA
// and io_pB so the last stage writes io_pB.
void fn_7100953C80(const AkFFTComplex* in_pIn, AkFFTComplex* io_pA, AkFFTComplex* io_pB, AkUInt32 in_bInverse,
                   const AkFFTState* in_pState);
// The forward transform (the forward functions only).
void fn_7100953E00(const AkFFTComplex* in_pIn, AkFFTComplex* io_pA, AkFFTComplex* io_pB, const AkFFTState* in_pState);
// The inverse transform: fn_7100953C80 with in_bInverse 1.
void fn_7100953EF0(const AkFFTComplex* in_pIn, AkFFTComplex* io_pA, AkFFTComplex* io_pB, const AkFFTState* in_pState);

#endif
