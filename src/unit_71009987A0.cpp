// libopus 1.3 SILK decoder files (C code): silk/CNG.c (rest), NLSF2A.c, LPC_fit.c, bwexpander_32.c,
// LPC_inv_pred_gain.c, LPC_analysis_filter.c, PLC.c, bwexpander.c and sum_sqr_shift.c. The function names are
// placeholders (stripped); libopus's names are given in opus/silk.h as inferred names.
#include "opus/opus.h"
#include "opus/silk.h"

// libopus: bwexpander_32.c

void fn_710099A1E0(opus_int32* ar, const opus_int d, opus_int32 chirp_Q16) {
    opus_int i;
    opus_int32 chirp_minus_one_Q16 = chirp_Q16 - 65536;

    for (i = 0; i < d - 1; i++) {
        ar[i] = silk_SMULWW(chirp_Q16, ar[i]);
        chirp_Q16 += silk_RSHIFT_ROUND(chirp_Q16 * chirp_minus_one_Q16, 16);
    }
    ar[d - 1] = silk_SMULWW(chirp_Q16, ar[d - 1]);
}

// libopus: PLC.c

void fn_710099AE50(silk_decoder_state* psDec) {
    psDec->sPLC.pitchL_Q8 = psDec->frame_length << (8 - 1);
    psDec->sPLC.prevGain_Q16[0] = 1 << 16;
    psDec->sPLC.prevGain_Q16[1] = 1 << 16;
    psDec->sPLC.subfr_length = 20;
    psDec->sPLC.nb_subfr = 2;
}

// libopus: bwexpander.c

void fn_710099C1A0(opus_int16* ar, const opus_int d, opus_int32 chirp_Q16) {
    opus_int i;
    opus_int32 chirp_minus_one_Q16 = chirp_Q16 - 65536;

    // silk_RSHIFT_ROUND(silk_MUL()) rather than silk_SMULWB: the bias in silk_SMULWB can lead to unstable filters
    for (i = 0; i < d - 1; i++) {
        ar[i] = (opus_int16)silk_RSHIFT_ROUND(chirp_Q16 * ar[i], 16);
        chirp_Q16 += silk_RSHIFT_ROUND(chirp_Q16 * chirp_minus_one_Q16, 16);
    }
    ar[d - 1] = (opus_int16)silk_RSHIFT_ROUND(chirp_Q16 * ar[d - 1], 16);
}

// libopus: sum_sqr_shift.c

void fn_710099C300(opus_int32* energy, opus_int* shift, const opus_int16* x, opus_int len) {
    opus_int i, shft;
    opus_uint32 nrg_tmp;
    opus_int32 nrg;

    // a first run with the maximum shift we could have
    shft = 31 - silk_CLZ32(len);
    // conservative rounding: start with nrg = len
    nrg = len;
    for (i = 0; i < len - 1; i += 2) {
        nrg_tmp = silk_SMULBB(x[i], x[i]);
        nrg_tmp = nrg_tmp + (opus_uint32)silk_SMULBB(x[i + 1], x[i + 1]);
        nrg = (opus_int32)((opus_uint32)nrg + (nrg_tmp >> shft));
    }
    if (i < len) {
        // one sample left to process
        nrg_tmp = silk_SMULBB(x[i], x[i]);
        nrg = (opus_int32)((opus_uint32)nrg + (nrg_tmp >> shft));
    }
    // make sure the result fits in a 32-bit signed integer with two bits of headroom
    shft = shft + 3 - silk_CLZ32(nrg);
    if (shft < 0) shft = 0;
    nrg = 0;
    for (i = 0; i < len - 1; i += 2) {
        nrg_tmp = silk_SMULBB(x[i], x[i]);
        nrg_tmp = nrg_tmp + (opus_uint32)silk_SMULBB(x[i + 1], x[i + 1]);
        nrg = (opus_int32)((opus_uint32)nrg + (nrg_tmp >> shft));
    }
    if (i < len) {
        // one sample left to process
        nrg_tmp = silk_SMULBB(x[i], x[i]);
        nrg = (opus_int32)((opus_uint32)nrg + (nrg_tmp >> shft));
    }

    *shift = shft;
    *energy = nrg;
}
