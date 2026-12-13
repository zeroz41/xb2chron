// libopus 1.3 (C code): silk/log2lin.c, NLSF_decode.c, NLSF_stabilize.c, sort.c, decode_pitch.c, decode_core.c,
// stereo_MS_to_LR.c, then the start of celt/celt_decoder.c. The function names are placeholders (stripped);
// libopus's names are given in opus/opus.h, opus/celt.h and opus/silk.h as inferred names.
#include <string.h>
#include "opus/opus.h"
#include "opus/celt.h"
#include "opus/silk.h"

// libopus: log2lin.c

// approximation of 2^() (very close inverse of silk_lin2log()); convert input to a linear scale
opus_int32 fn_710099F950(const opus_int32 inLog_Q7) {
    opus_int32 out, frac_Q7;

    if (inLog_Q7 < 0) {
        return 0;
    } else if (inLog_Q7 >= 3967) {
        return 0x7FFFFFFF;
    }

    out = 1 << (inLog_Q7 >> 7);
    frac_Q7 = inLog_Q7 & 0x7F;
    if (inLog_Q7 < 2048) {
        // piece-wise parabolic approximation
        out = silk_ADD_RSHIFT32(out, silk_MUL(out, silk_SMLAWB(frac_Q7, silk_SMULBB(frac_Q7, 128 - frac_Q7), -174)), 7);
    } else {
        // piece-wise parabolic approximation
        out = silk_MLA(out, out >> 7, silk_SMLAWB(frac_Q7, silk_SMULBB(frac_Q7, 128 - frac_Q7), -174));
    }
    return out;
}

