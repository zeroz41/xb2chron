// libopus 1.3 silk/dec_API.c (rest), silk/init_decoder.c and the start of silk/CNG.c (C code). The function names
// are placeholders (stripped); libopus's names are given in opus/opus.h and opus/silk.h as inferred names.
#include <string.h>
#include "opus/opus.h"
#include "opus/silk.h"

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
