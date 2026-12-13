// libopus 1.3 (C code): celt/celt.c (rest), quant_bands.c, entcode.c, rate.c and the start of celt/bands.c. The
// function names are placeholders (stripped); libopus's names are given in opus/celt.h as inferred names.
#include "opus/opus.h"
#include "opus/celt.h"

// libopus: celt.c

void fn_71009A6560(const CELTMode* m, int* cap, int LM, int C) {
    int i;
    for (i = 0; i < m->nbEBands; i++) {
        int N;
        N = (m->eBands[i + 1] - m->eBands[i]) << LM;
        cap[i] = (m->cache.caps[m->nbEBands * (2 * LM + C - 1) + i] + 64) * C * N >> 2;
    }
}

// libopus: quant_bands.c

void fn_71009A6900(const CELTMode* m, int start, int end, opus_val16* oldEBands, int* fine_quant, int* fine_priority,
                   int bits_left, ec_dec* dec, int C) {
    int i, prio, c;

    // use up the remaining bits
    for (prio = 0; prio < 2; prio++) {
        for (i = start; i < end && bits_left >= C; i++) {
            if (fine_quant[i] >= MAX_FINE_BITS || fine_priority[i] != prio) continue;
            c = 0;
            do {
                int q2;
                opus_val16 offset;
                q2 = fn_710099DBC0(dec, 1);
                offset = (q2 - .5f) * (1 << (14 - fine_quant[i] - 1)) * (1.f / 16384);
                oldEBands[i + c * m->nbEBands] += offset;
                bits_left--;
            } while (++c < C);
        }
    }
}

// libopus: entcode.c

// a bit count with 1/8 bit resolution (ec_tell_frac)
opus_uint32 fn_71009A6AF0(ec_ctx* _this) {
    static const unsigned correction[8] = {35733, 38967, 42495, 46340, 50535, 55109, 60097, 65535};
    opus_uint32 nbits;
    opus_uint32 r;
    int l;
    unsigned b;
    nbits = _this->nbits_total << BITRES;
    l = (int)sizeof(unsigned) * 8 - __builtin_clz(_this->rng);
    r = _this->rng >> (l - 16);
    b = (r >> 12) - 8;
    b += r > correction[b];
    l = (l << 3) + b;
    return nbits - l;
}

// libopus: laplace.c

// the minimum probability of an energy delta (out of 32768)
#define LAPLACE_LOG_MINP (0)
#define LAPLACE_MINP (1 << LAPLACE_LOG_MINP)
// the minimum number of guaranteed representable energy deltas (in one direction)
#define LAPLACE_NMIN (16)

// when called, decay is positive and at most 11456
static unsigned ec_laplace_get_freq1(unsigned fs0, int decay) {
    unsigned ft;
    ft = 32768 - LAPLACE_MINP * (2 * LAPLACE_NMIN) - fs0;
    return ft * (opus_int32)(16384 - decay) >> 15;
}

int fn_71009A6B40(ec_dec* dec, unsigned fs, int decay) {
    int val = 0;
    unsigned fl;
    unsigned fm;
    fm = fn_710099D6E0(dec, 15);
    fl = 0;
    if (fm >= fs) {
        val++;
        fl = fs;
        fs = ec_laplace_get_freq1(fs, decay) + LAPLACE_MINP;
        // search the decaying part of the PDF
        while (fs > LAPLACE_MINP && fm >= fl + 2 * fs) {
            fs *= 2;
            fl += fs;
            fs = ((fs - 2 * LAPLACE_MINP) * (opus_int32)decay) >> 15;
            fs += LAPLACE_MINP;
            val++;
        }
        // everything beyond that has probability LAPLACE_MINP
        if (fs <= LAPLACE_MINP) {
            int di;
            di = (fm - fl) >> (LAPLACE_LOG_MINP + 1);
            val += di;
            fl += 2 * di * LAPLACE_MINP;
        }
        if (fm < fl + fs)
            val = -val;
        else
            fl += fs;
    }
    fn_710099D720(dec, fl, IMIN(fl + fs, 32768), 32768);
    return val;
}

// libopus: bands.c

opus_uint32 fn_71009A7E80(opus_uint32 seed) {
    return 1664525 * seed + 1013904223;
}
