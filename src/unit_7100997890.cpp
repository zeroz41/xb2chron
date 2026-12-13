// libopus 1.3 silk/dec_API.c (rest), silk/init_decoder.c and the start of silk/CNG.c (C code). The function names
// are placeholders (stripped); libopus's names are given in opus/opus.h and opus/silk.h as inferred names.
#include <string.h>
#include "opus/opus.h"
#include "opus/silk.h"

// libopus: dec_API.c

// silk_InitDecoder: resets both channel states and the stereo state
opus_int fn_7100997890(silk_decoder* psDec) {
    opus_int n, ret = 0;
    silk_decoder_state* channel_state = psDec->channel_state;

    for (n = 0; n < DECODER_NUM_CHANNELS; n++) {
        ret = fn_7100998630(&channel_state[n]);
    }
    memset(&psDec->sStereo, 0, sizeof(psDec->sStereo));
    // not strictly needed, but it's cleaner that way
    psDec->prev_decode_only_middle = 0;

    return ret;
}

// libopus: CNG.c

void fn_7100998680(silk_decoder_state* psDec) {
    opus_int i, NLSF_step_Q15, NLSF_acc_Q15;

    NLSF_step_Q15 = silk_int16_MAX / (psDec->LPC_order + 1);
    NLSF_acc_Q15 = 0;
    for (i = 0; i < psDec->LPC_order; i++) {
        NLSF_acc_Q15 += NLSF_step_Q15;
        psDec->sCNG.CNG_smth_NLSF_Q15[i] = NLSF_acc_Q15;
    }
    psDec->sCNG.CNG_smth_Gain_Q16 = 0;
    psDec->sCNG.rand_seed = 3176576;
}
