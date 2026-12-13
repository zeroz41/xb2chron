// libopus 1.3 (C code): celt/celt_decoder.c (rest), celt/modes.c and the start of celt/celt.c. The function names are
// placeholders (stripped); libopus's names are given in opus/celt.h as inferred names.
#include "opus/opus.h"
#include "opus/celt.h"

// libopus: celt.c

int fn_71009A61B0(opus_int32 rate) {
    switch (rate) {
    case 48000:
        return 1;
    case 24000:
        return 2;
    case 16000:
        return 3;
    case 12000:
        return 4;
    case 8000:
        return 6;
    default:
        return 0;
    }
}
