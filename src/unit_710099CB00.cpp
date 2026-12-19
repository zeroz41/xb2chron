// libopus 1.3 (C code): the SILK resampler files (silk/resampler_private_*.c), celt/entdec.c (the range decoder),
// silk/stereo_decode_pred.c, decode_frame.c, decode_indices.c, NLSF_unpack.c, decode_pulses.c, shell_coder.c and
// more. The function names are placeholders (stripped); libopus's names are given in opus/celt.h and opus/silk.h as
// inferred names.
#include <string.h>
#include "opus/opus.h"
#include "opus/celt.h"
#include "opus/silk.h"

// libopus: resampler_private_up2_HQ.c

// the all-pass coefficients (libopus's resampler_rom.h statics: silk_resampler_up2_hq_0/1)
static const opus_int16 silk_resampler_up2_hq_0[3] = {1746, 14986, 39083 - 65536};
static const opus_int16 silk_resampler_up2_hq_1[3] = {6854, 25769, 55542 - 65536};

// upsample by a factor 2, high quality; uses 2nd order allpass filters for the 2x upsampling, followed by a notch
// filter just above Nyquist
void fn_710099CB00(opus_int32* S, opus_int16* out, const opus_int16* in, opus_int32 len) {
    opus_int32 k;
    opus_int32 in32, out32_1, out32_2, Y, X;

    // internal variables and state are in Q10 format
    for (k = 0; k < len; k++) {
        // convert to Q10
        in32 = (opus_int32)in[k] << 10;

        // first all-pass section for even output sample
        Y = in32 - S[0];
        X = silk_SMULWB(Y, silk_resampler_up2_hq_0[0]);
        out32_1 = S[0] + X;
        S[0] = in32 + X;

        // second all-pass section for even output sample
        Y = out32_1 - S[1];
        X = silk_SMULWB(Y, silk_resampler_up2_hq_0[1]);
        out32_2 = S[1] + X;
        S[1] = out32_1 + X;

        // third all-pass section for even output sample
        Y = out32_2 - S[2];
        X = silk_SMLAWB(Y, Y, silk_resampler_up2_hq_0[2]);
        out32_1 = S[2] + X;
        S[2] = out32_2 + X;

        // apply gain in Q15, convert back to int16 and store to output
        out[2 * k] = (opus_int16)silk_SAT16(silk_RSHIFT_ROUND(out32_1, 10));

        // first all-pass section for odd output sample
        Y = in32 - S[3];
        X = silk_SMULWB(Y, silk_resampler_up2_hq_1[0]);
        out32_1 = S[3] + X;
        S[3] = in32 + X;

        // second all-pass section for odd output sample
        Y = out32_1 - S[4];
        X = silk_SMULWB(Y, silk_resampler_up2_hq_1[1]);
        out32_2 = S[4] + X;
        S[4] = out32_1 + X;

        // third all-pass section for odd output sample
        Y = out32_2 - S[5];
        X = silk_SMLAWB(Y, Y, silk_resampler_up2_hq_1[2]);
        out32_1 = S[5] + X;
        S[5] = out32_2 + X;

        // apply gain in Q15, convert back to int16 and store to output
        out[2 * k + 1] = (opus_int16)silk_SAT16(silk_RSHIFT_ROUND(out32_1, 10));
    }
}

// libopus: resampler_private_up2_HQ.c (the wrapper; libopus types the state void*, here it is typed)

void fn_710099CC40(silk_resampler_state_struct* S, opus_int16* out, const opus_int16* in, opus_int32 len) {
    fn_710099CB00(S->sIIR, out, in, len);
}

// libopus: resampler_private_IIR_FIR.c

#define RESAMPLER_ORDER_FIR_12 8

static inline opus_int16* silk_resampler_private_IIR_FIR_INTERPOL(opus_int16* out, opus_int16* buf,
                                                                  opus_int32 max_index_Q16,
                                                                  opus_int32 index_increment_Q16) {
    opus_int32 index_Q16, res_Q15;
    opus_int16* buf_ptr;
    opus_int32 table_index;

    // interpolate upsampled signal and store in output array
    for (index_Q16 = 0; index_Q16 < max_index_Q16; index_Q16 += index_increment_Q16) {
        table_index = silk_SMULWB(index_Q16 & 0xFFFF, 12);
        buf_ptr = &buf[index_Q16 >> 16];

        res_Q15 = silk_SMULBB(buf_ptr[0], silk_resampler_frac_FIR_12[table_index][0]);
        res_Q15 = silk_SMLABB(res_Q15, buf_ptr[1], silk_resampler_frac_FIR_12[table_index][1]);
        res_Q15 = silk_SMLABB(res_Q15, buf_ptr[2], silk_resampler_frac_FIR_12[table_index][2]);
        res_Q15 = silk_SMLABB(res_Q15, buf_ptr[3], silk_resampler_frac_FIR_12[table_index][3]);
        res_Q15 = silk_SMLABB(res_Q15, buf_ptr[4], silk_resampler_frac_FIR_12[11 - table_index][3]);
        res_Q15 = silk_SMLABB(res_Q15, buf_ptr[5], silk_resampler_frac_FIR_12[11 - table_index][2]);
        res_Q15 = silk_SMLABB(res_Q15, buf_ptr[6], silk_resampler_frac_FIR_12[11 - table_index][1]);
        res_Q15 = silk_SMLABB(res_Q15, buf_ptr[7], silk_resampler_frac_FIR_12[11 - table_index][0]);
        *out++ = (opus_int16)silk_SAT16(silk_RSHIFT_ROUND(res_Q15, 15));
    }
    return out;
}

// upsample using a combination of allpass-based 2x upsampling and FIR interpolation
void fn_710099CC60(silk_resampler_state_struct* S, opus_int16 out[], const opus_int16 in[], opus_int32 inLen) {
    opus_int32 nSamplesIn;
    opus_int32 max_index_Q16, index_increment_Q16;
    VARDECL(opus_int16, buf);

    ALLOC(buf, 2 * S->batchSize + RESAMPLER_ORDER_FIR_12, opus_int16);

    // copy buffered samples to start of buffer
    // &S->sFIR: the start of the state union (libopus spells it S->sFIR.i16)
    memcpy(buf, &S->sFIR, RESAMPLER_ORDER_FIR_12 * sizeof(opus_int16));

    // iterate over blocks of frameSizeIn input samples
    index_increment_Q16 = S->invRatio_Q16;
    while (1) {
        nSamplesIn = silk_min(inLen, S->batchSize);

        // upsample 2x
        fn_710099CB00(S->sIIR, &buf[RESAMPLER_ORDER_FIR_12], in, nSamplesIn);

        max_index_Q16 = silk_LSHIFT32(nSamplesIn, 16 + 1);  // + 1 because 2x upsampling
        out = silk_resampler_private_IIR_FIR_INTERPOL(out, buf, max_index_Q16, index_increment_Q16);
        in += nSamplesIn;
        inLen -= nSamplesIn;

        if (inLen > 0) {
            // more iterations to do; copy last part of filtered signal to beginning of buffer
            memcpy(buf, &buf[nSamplesIn << 1], RESAMPLER_ORDER_FIR_12 * sizeof(opus_int16));
        } else {
            break;
        }
    }

    // copy last part of filtered signal to the state for the next call
    memcpy(&S->sFIR, &buf[nSamplesIn << 1], RESAMPLER_ORDER_FIR_12 * sizeof(opus_int16));
}

// libopus: resampler_private_AR2.c

// second order AR filter with single delay elements
// noinline: resampler_private_AR2.c is its own file in libopus, so down_FIR calls it; this unit holds several files
__attribute__((noinline)) void fn_710099D4A0(opus_int32 S[], opus_int32 out_Q8[], const opus_int16 in[], const opus_int16 A_Q14[],
                   opus_int32 len) {
    opus_int32 k;
    opus_int32 out32;

    for (k = 0; k < len; k++) {
        out32 = silk_ADD_LSHIFT32(S[0], (opus_int32)in[k], 8);
        out_Q8[k] = out32;
        out32 = silk_LSHIFT(out32, 2);
        S[0] = silk_SMLAWB(S[1], out32, A_Q14[0]);
        S[1] = silk_SMULWB(out32, A_Q14[1]);
    }
}

// libopus: entdec.c

#define EC_SYM_BITS (8)
#define EC_CODE_BITS (32)
#define EC_SYM_MAX ((1U << EC_SYM_BITS) - 1)
#define EC_CODE_TOP (((opus_uint32)1U) << (EC_CODE_BITS - 1))
#define EC_CODE_BOT (EC_CODE_TOP >> EC_SYM_BITS)
#define EC_CODE_EXTRA ((EC_CODE_BITS - 2) % EC_SYM_BITS + 1)
#define EC_WINDOW_SIZE ((int)sizeof(ec_window) * 8)
#define EC_UINT_BITS (8)
#define EC_MINI(_a, _b) ((_a) + (((_b) - (_a)) & -((_b) < (_a))))
#define EC_ILOG(_x) ((int)sizeof(unsigned) * 8 - __builtin_clz(_x))

static int ec_read_byte(ec_dec* _this) {
    return _this->offs < _this->storage ? _this->buf[_this->offs++] : 0;
}

static int ec_read_byte_from_end(ec_dec* _this) {
    return _this->end_offs < _this->storage ? _this->buf[_this->storage - ++(_this->end_offs)] : 0;
}

// if the range is too small, rescale it and input some bits
static void ec_dec_normalize(ec_dec* _this) {
    while (_this->rng <= EC_CODE_BOT) {
        int sym;
        _this->nbits_total += EC_SYM_BITS;
        _this->rng <<= EC_SYM_BITS;
        // use up the remaining bits from our last symbol
        sym = _this->rem;
        // read the next value from the input
        _this->rem = ec_read_byte(_this);
        // take the rest of the bits we need from this new symbol
        sym = (sym << EC_SYM_BITS | _this->rem) >> (EC_SYM_BITS - EC_CODE_EXTRA);
        // and subtract them from val, capped to be less than EC_CODE_TOP
        _this->val = ((_this->val << EC_SYM_BITS) + (EC_SYM_MAX & ~sym)) & (EC_CODE_TOP - 1);
    }
}

void fn_710099D5A0(ec_dec* _this, unsigned char* _buf, opus_uint32 _storage) {
    _this->buf = _buf;
    _this->storage = _storage;
    _this->end_offs = 0;
    _this->end_window = 0;
    _this->nend_bits = 0;
    // the offset from which ec_tell() subtracts partial bits
    _this->nbits_total = EC_CODE_BITS + 1 - ((EC_CODE_BITS - EC_CODE_EXTRA) / EC_SYM_BITS) * EC_SYM_BITS;
    _this->offs = 0;
    _this->rng = 1U << EC_CODE_EXTRA;
    _this->rem = ec_read_byte(_this);
    _this->val = _this->rng - 1 - (_this->rem >> (EC_SYM_BITS - EC_CODE_EXTRA));
    _this->error = 0;
    // normalize the interval
    ec_dec_normalize(_this);
}

unsigned fn_710099D6C0(ec_dec* _this, unsigned _ft) {
    unsigned s;
    _this->ext = _this->rng / _ft;
    s = (unsigned)(_this->val / _this->ext);
    return _ft - EC_MINI(s + 1, _ft);
}

unsigned fn_710099D6E0(ec_dec* _this, unsigned _bits) {
    unsigned s;
    _this->ext = _this->rng >> _bits;
    s = (unsigned)(_this->val / _this->ext);
    return (1U << _bits) - EC_MINI(s + 1U, 1U << _bits);
}

opus_uint32 fn_710099DBC0(ec_dec* _this, unsigned _bits) {
    ec_window window;
    int available;
    opus_uint32 ret;
    window = _this->end_window;
    available = _this->nend_bits;
    if ((unsigned)available < _bits) {
        do {
            window |= (ec_window)ec_read_byte_from_end(_this) << available;
            available += EC_SYM_BITS;
        } while (available <= EC_WINDOW_SIZE - EC_SYM_BITS);
    }
    ret = (opus_uint32)window & (((opus_uint32)1 << _bits) - 1U);
    window >>= _bits;
    available -= _bits;
    _this->end_window = window;
    _this->nend_bits = available;
    _this->nbits_total += _bits;
    return ret;
}

// libopus: stereo_decode_pred.c

void fn_710099DC50(ec_dec* psRangeDec, opus_int32 pred_Q13[]) {
    opus_int n, ix[2][3];
    opus_int32 low_Q13, step_Q13;

    // entropy decoding
    n = fn_710099D8A0(psRangeDec, silk_stereo_pred_joint_iCDF, 8);
    ix[0][2] = n / 5;
    ix[1][2] = n - 5 * ix[0][2];
    for (n = 0; n < 2; n++) {
        ix[n][0] = fn_710099D8A0(psRangeDec, silk_uniform3_iCDF, 8);
        ix[n][1] = fn_710099D8A0(psRangeDec, silk_uniform5_iCDF, 8);
    }

    // dequantize
    for (n = 0; n < 2; n++) {
        ix[n][0] += 3 * ix[n][2];
        low_Q13 = silk_stereo_pred_quant_Q13[ix[n][0]];
        step_Q13 = silk_SMULWB(silk_stereo_pred_quant_Q13[ix[n][0] + 1] - low_Q13, 6554);  // SILK_FIX_CONST(0.5 / 5, 16)
        pred_Q13[n] = silk_SMLABB(low_Q13, step_Q13, 2 * ix[n][1] + 1);
    }

    // subtract the second from the first predictor (helps when actually applying these)
    pred_Q13[0] -= pred_Q13[1];
}

void fn_710099DD90(ec_dec* psRangeDec, opus_int* decode_only_mid) {
    // decode the flag that only the mid channel is coded
    *decode_only_mid = fn_710099D8A0(psRangeDec, silk_stereo_only_code_mid_iCDF, 8);
}

// libopus: decode_frame.c

#define FLAG_DECODE_NORMAL 0
#define FLAG_DECODE_LBRR 2
#define SHELL_CODEC_FRAME_LENGTH 16

// decodes one frame (silk_decode_frame)
opus_int fn_710099DDD0(silk_decoder_state* psDec, ec_dec* psRangeDec, opus_int16 pOut[], opus_int32* pN,
                       opus_int lostFlag, opus_int condCoding, int arch) {
    VARDECL(silk_decoder_control, psDecCtrl);
    opus_int L, mv_len, ret = 0;

    L = psDec->frame_length;
    ALLOC(psDecCtrl, 1, silk_decoder_control);
    psDecCtrl->LTP_scale_Q14 = 0;

    if (lostFlag == FLAG_DECODE_NORMAL ||
        (lostFlag == FLAG_DECODE_LBRR && psDec->LBRR_flags[psDec->nFramesDecoded] == 1)) {
        VARDECL(opus_int16, pulses);
        ALLOC(pulses, (L + SHELL_CODEC_FRAME_LENGTH - 1) & ~(SHELL_CODEC_FRAME_LENGTH - 1), opus_int16);
        // decode quantization indices of side info
        fn_710099DF80(psDec, psRangeDec, psDec->nFramesDecoded, lostFlag, condCoding);

        // decode quantization indices of excitation
        fn_710099E400(psRangeDec, pulses, psDec->indices.signalType, psDec->indices.quantOffsetType,
                      psDec->frame_length);

        // decode parameters and pulse signal
        fn_710099F560(psDec, psDecCtrl, condCoding);

        // run inverse NSQ
        fn_71009A0760(psDec, psDecCtrl, pOut, pulses, arch);

        // update PLC state
        fn_710099AE80(psDec, psDecCtrl, pOut, 0, arch);

        psDec->lossCnt = 0;
        psDec->prevSignalType = psDec->indices.signalType;

        // a frame has been decoded without errors
        psDec->first_frame_after_reset = 0;
    } else {
        // handle packet loss by extrapolation
        psDec->indices.signalType = psDec->prevSignalType;
        fn_710099AE80(psDec, psDecCtrl, pOut, 1, arch);
    }

    // update output buffer
    mv_len = psDec->ltp_mem_length - psDec->frame_length;
    memmove(psDec->outBuf, &psDec->outBuf[psDec->frame_length], mv_len * sizeof(opus_int16));
    memcpy(&psDec->outBuf[mv_len], pOut, psDec->frame_length * sizeof(opus_int16));

    // comfort noise generation / estimation
    fn_71009987A0(psDec, psDecCtrl, pOut, L);

    // ensure smooth connection of extrapolated and good frames
    fn_710099BCA0(psDec, pOut, L);

    // update some decoder state variables
    psDec->lagPrev = psDecCtrl->pitchL[psDec->nb_subfr - 1];

    // set output frame length
    *pN = L;

    return ret;
}

// libopus: NLSF_unpack.c

void fn_710099E360(opus_int16 ec_ix[], opus_uint8 pred_Q8[], const silk_NLSF_CB_struct* psNLSF_CB,
                   const opus_int CB1_index) {
    opus_int i;
    opus_uint8 entry;
    const opus_uint8* ec_sel_ptr;

    ec_sel_ptr = &psNLSF_CB->ec_sel[CB1_index * psNLSF_CB->order / 2];
    for (i = 0; i < psNLSF_CB->order; i += 2) {
        entry = *ec_sel_ptr++;
        ec_ix[i] = silk_SMULBB((entry >> 1) & 7, 2 * NLSF_QUANT_MAX_AMPLITUDE + 1);
        pred_Q8[i] = psNLSF_CB->pred_Q8[i + (entry & 1) * (psNLSF_CB->order - 1)];
        ec_ix[i + 1] = silk_SMULBB((entry >> 5) & 7, 2 * NLSF_QUANT_MAX_AMPLITUDE + 1);
        pred_Q8[i + 1] = psNLSF_CB->pred_Q8[i + ((entry >> 4) & 1) * (psNLSF_CB->order - 1) + 1];
    }
}

// libopus: decode_pulses.c

#define CODE_CONDITIONALLY 2
#define TYPE_VOICED 2

#define LOG2_SHELL_CODEC_FRAME_LENGTH 4
#define MAX_NB_SHELL_BLOCKS (MAX_FRAME_LENGTH / SHELL_CODEC_FRAME_LENGTH)
#define SILK_MAX_PULSES 16
#define N_RATE_LEVELS 10

// decode quantization indices of excitation
void fn_710099E400(ec_dec* psRangeDec, opus_int16 pulses[], const opus_int signalType,
                   const opus_int quantOffsetType, const opus_int frame_length) {
    opus_int i, j, k, iter, abs_q, nLS, RateLevelIndex;
    opus_int sum_pulses[MAX_NB_SHELL_BLOCKS], nLshifts[MAX_NB_SHELL_BLOCKS];
    opus_int16* pulses_ptr;
    const opus_uint8* cdf_ptr;

    // decode rate level
    RateLevelIndex = fn_710099D8A0(psRangeDec, silk_rate_levels_iCDF[signalType >> 1], 8);

    // calculate number of shell blocks
    iter = silk_RSHIFT(frame_length, LOG2_SHELL_CODEC_FRAME_LENGTH);
    if (iter * SHELL_CODEC_FRAME_LENGTH < frame_length) {
        iter++;  // only happens for 10 ms @ 12 kHz
    }

    // sum-weighted-pulses decoding
    cdf_ptr = silk_pulses_per_block_iCDF[RateLevelIndex];
    for (i = 0; i < iter; i++) {
        nLshifts[i] = 0;
        sum_pulses[i] = fn_710099D8A0(psRangeDec, cdf_ptr, 8);

        // LSB indication
        while (sum_pulses[i] == SILK_MAX_PULSES + 1) {
            nLshifts[i]++;
            // when we've already got 10 LSBs, we shift the table to not allow (SILK_MAX_PULSES + 1)
            sum_pulses[i] =
                fn_710099D8A0(psRangeDec, silk_pulses_per_block_iCDF[N_RATE_LEVELS - 1] + (nLshifts[i] == 10), 8);
        }
    }

    // shell decoding
    for (i = 0; i < iter; i++) {
        if (sum_pulses[i] > 0) {
            fn_710099E8F0(&pulses[silk_SMULBB(i, SHELL_CODEC_FRAME_LENGTH)], psRangeDec, sum_pulses[i]);
        } else {
            memset(&pulses[silk_SMULBB(i, SHELL_CODEC_FRAME_LENGTH)], 0,
                   SHELL_CODEC_FRAME_LENGTH * sizeof(pulses[0]));
        }
    }

    // LSB decoding
    for (i = 0; i < iter; i++) {
        if (nLshifts[i] > 0) {
            nLS = nLshifts[i];
            pulses_ptr = &pulses[silk_SMULBB(i, SHELL_CODEC_FRAME_LENGTH)];
            for (k = 0; k < SHELL_CODEC_FRAME_LENGTH; k++) {
                abs_q = pulses_ptr[k];
                for (j = 0; j < nLS; j++) {
                    abs_q = silk_LSHIFT(abs_q, 1);
                    abs_q += fn_710099D8A0(psRangeDec, silk_lsb_iCDF, 8);
                }
                pulses_ptr[k] = abs_q;
            }
            // mark the number of pulses non-zero for sign decoding
            sum_pulses[i] |= nLS << 5;
        }
    }

    // decode and add signs to pulse signal
    fn_710099F1A0(psRangeDec, pulses, frame_length, signalType, quantOffsetType, sum_pulses);
}

// libopus: shell_coder.c

static inline void decode_split(opus_int16* p_child1, opus_int16* p_child2, ec_dec* psRangeDec, const opus_int p,
                                const opus_uint8* shell_table) {
    if (p > 0) {
        p_child1[0] = fn_710099D8A0(psRangeDec, &shell_table[silk_shell_code_table_offsets[p]], 8);
        p_child2[0] = p - p_child1[0];
    } else {
        p_child1[0] = 0;
        p_child2[0] = 0;
    }
}

// shell decoder, operates on one shell code frame of 16 pulses
void fn_710099E8F0(opus_int16* pulses0, ec_dec* psRangeDec, const opus_int pulses4) {
    opus_int16 pulses3[2], pulses2[4], pulses1[8];

    decode_split(&pulses3[0], &pulses3[1], psRangeDec, pulses4, silk_shell_code_table3);

    decode_split(&pulses2[0], &pulses2[1], psRangeDec, pulses3[0], silk_shell_code_table2);

    decode_split(&pulses1[0], &pulses1[1], psRangeDec, pulses2[0], silk_shell_code_table1);
    decode_split(&pulses0[0], &pulses0[1], psRangeDec, pulses1[0], silk_shell_code_table0);
    decode_split(&pulses0[2], &pulses0[3], psRangeDec, pulses1[1], silk_shell_code_table0);

    decode_split(&pulses1[2], &pulses1[3], psRangeDec, pulses2[1], silk_shell_code_table1);
    decode_split(&pulses0[4], &pulses0[5], psRangeDec, pulses1[2], silk_shell_code_table0);
    decode_split(&pulses0[6], &pulses0[7], psRangeDec, pulses1[3], silk_shell_code_table0);

    decode_split(&pulses2[2], &pulses2[3], psRangeDec, pulses3[1], silk_shell_code_table2);

    decode_split(&pulses1[4], &pulses1[5], psRangeDec, pulses2[2], silk_shell_code_table1);
    decode_split(&pulses0[8], &pulses0[9], psRangeDec, pulses1[4], silk_shell_code_table0);
    decode_split(&pulses0[10], &pulses0[11], psRangeDec, pulses1[5], silk_shell_code_table0);

    decode_split(&pulses1[6], &pulses1[7], psRangeDec, pulses2[3], silk_shell_code_table1);
    decode_split(&pulses0[12], &pulses0[13], psRangeDec, pulses1[6], silk_shell_code_table0);
    decode_split(&pulses0[14], &pulses0[15], psRangeDec, pulses1[7], silk_shell_code_table0);
}

// libopus: entenc.c

#define EC_CODE_SHIFT (EC_CODE_BITS - EC_SYM_BITS - 1)

static int ec_write_byte(ec_enc* _this, unsigned _value) {
    if (_this->offs + _this->end_offs >= _this->storage) return -1;
    _this->buf[_this->offs++] = (unsigned char)_value;
    return 0;
}

static int ec_write_byte_at_end(ec_enc* _this, unsigned _value) {
    if (_this->offs + _this->end_offs >= _this->storage) return -1;
    _this->buf[_this->storage - ++(_this->end_offs)] = (unsigned char)_value;
    return 0;
}

// outputs a symbol, with a carry bit; buffers runs of 0xFF until the carry is known
static void ec_enc_carry_out(ec_enc* _this, int _c) {
    if (_c != EC_SYM_MAX) {
        // no further carry propagation possible, flush the buffer
        int carry;
        carry = _c >> EC_SYM_BITS;
        // don't output a byte on the first write
        if (_this->rem >= 0) _this->error |= ec_write_byte(_this, _this->rem + carry);
        if (_this->ext > 0) {
            unsigned sym;
            sym = (EC_SYM_MAX + carry) & EC_SYM_MAX;
            do _this->error |= ec_write_byte(_this, sym);
            while (--(_this->ext) > 0);
        }
        _this->rem = _c & EC_SYM_MAX;
    } else
        _this->ext++;
}

static inline void ec_enc_normalize(ec_enc* _this) {
    // if the range is too small, output some bits and rescale it
    while (_this->rng <= EC_CODE_BOT) {
        ec_enc_carry_out(_this, (int)(_this->val >> EC_CODE_SHIFT));
        // move the next-to-high-order symbol into the high-order position
        _this->val = (_this->val << EC_SYM_BITS) & (EC_CODE_TOP - 1);
        _this->rng <<= EC_SYM_BITS;
        _this->nbits_total += EC_SYM_BITS;
    }
}

void fn_710099ED00(ec_enc* _this, unsigned _fl, unsigned _fh, unsigned _ft) {
    opus_uint32 r;
    r = _this->rng / _ft;
    if (_fl > 0) {
        _this->val += _this->rng - r * (_ft - _fl);
        _this->rng = r * (_fh - _fl);
    } else
        _this->rng -= r * (_ft - _fh);
    ec_enc_normalize(_this);
}

// the probability of having a "one" is 1/(1<<_logp)
void fn_710099EE80(ec_enc* _this, int _val, unsigned _logp) {
    opus_uint32 r;
    opus_uint32 s;
    opus_uint32 l;
    r = _this->rng;
    l = _this->val;
    s = r >> _logp;
    r -= s;
    if (_val) _this->val = l + r;
    _this->rng = _val ? s : r;
    ec_enc_normalize(_this);
}

void fn_710099F100(ec_enc* _this, opus_uint32 _fl, unsigned _bits) {
    ec_window window;
    int used;
    window = _this->end_window;
    used = _this->nend_bits;
    if (used + _bits > EC_WINDOW_SIZE) {
        do {
            _this->error |= ec_write_byte_at_end(_this, (unsigned)window & EC_SYM_MAX);
            window >>= EC_SYM_BITS;
            used -= EC_SYM_BITS;
        } while (used >= EC_SYM_BITS);
    }
    window |= (ec_window)_fl << used;
    used += _bits;
    _this->end_window = window;
    _this->nend_bits = used;
    _this->nbits_total += _bits;
}

// libopus: code_signs.c

// shifting avoids if-statement
#define silk_dec_map(a) (silk_LSHIFT((a), 1) - 1)

// decodes signs of excitation
void fn_710099F1A0(ec_dec* psRangeDec, opus_int16 pulses[], opus_int length, const opus_int signalType,
                   const opus_int quantOffsetType, const opus_int sum_pulses[]) {
    opus_int i, j, p;
    opus_uint8 icdf[2];
    opus_int16* q_ptr;
    const opus_uint8* icdf_ptr;

    icdf[1] = 0;
    q_ptr = pulses;
    i = silk_SMULBB(7, silk_ADD_LSHIFT32(quantOffsetType, signalType, 1));
    icdf_ptr = &silk_sign_iCDF[i];
    length = silk_RSHIFT(length + SHELL_CODEC_FRAME_LENGTH / 2, LOG2_SHELL_CODEC_FRAME_LENGTH);
    for (i = 0; i < length; i++) {
        p = sum_pulses[i];
        if (p > 0) {
            icdf[0] = icdf_ptr[silk_min(p & 0x1F, 6)];
            for (j = 0; j < SHELL_CODEC_FRAME_LENGTH; j++) {
                if (q_ptr[j] > 0) {
                    // attach sign (implementation with shift, subtraction, multiplication)
                    q_ptr[j] *= silk_dec_map(fn_710099D8A0(psRangeDec, icdf, 8));
                }
            }
        }
        q_ptr += SHELL_CODEC_FRAME_LENGTH;
    }
}

// libopus: decode_parameters.c

#define BWE_AFTER_LOSS_Q16 63570

// decode parameters from payload
void fn_710099F560(silk_decoder_state* psDec, silk_decoder_control* psDecCtrl, opus_int condCoding) {
    opus_int i, k, Ix;
    opus_int16 pNLSF_Q15[MAX_LPC_ORDER], pNLSF0_Q15[MAX_LPC_ORDER];
    const opus_int8* cbk_ptr_Q7;

    // dequant gains
    fn_710099F860(psDecCtrl->Gains_Q16, psDec->indices.GainsIndices, &psDec->LastGainIndex,
                  condCoding == CODE_CONDITIONALLY, psDec->nb_subfr);

    // decode NLSFs
    fn_710099F9C0(pNLSF_Q15, psDec->indices.NLSFIndices, psDec->psNLSF_CB);

    // convert NLSF parameters to AR prediction filter coefficients
    fn_7100999180(psDecCtrl->PredCoef_Q12[1], pNLSF_Q15, psDec->LPC_order, psDec->arch);

    // if just reset, e.g., because internal Fs changed, do not allow interpolation; improves the case of packet loss
    // in the first frame after a switch
    if (psDec->first_frame_after_reset == 1) {
        psDec->indices.NLSFInterpCoef_Q2 = 4;
    }

    if (psDec->indices.NLSFInterpCoef_Q2 < 4) {
        // calculation of the interpolated NLSF0 vector from the interpolation factor, the previous NLSF1, and the
        // current NLSF1
        for (i = 0; i < psDec->LPC_order; i++) {
            pNLSF0_Q15[i] = psDec->prevNLSF_Q15[i] +
                            silk_RSHIFT(silk_MUL(psDec->indices.NLSFInterpCoef_Q2, pNLSF_Q15[i] - psDec->prevNLSF_Q15[i]),
                                        2);
        }

        // convert NLSF parameters to AR prediction filter coefficients
        fn_7100999180(psDecCtrl->PredCoef_Q12[0], pNLSF0_Q15, psDec->LPC_order, psDec->arch);
    } else {
        // copy LPC coefficients for first half from second half
        memcpy(psDecCtrl->PredCoef_Q12[0], psDecCtrl->PredCoef_Q12[1], psDec->LPC_order * sizeof(opus_int16));
    }

    memcpy(psDec->prevNLSF_Q15, pNLSF_Q15, psDec->LPC_order * sizeof(opus_int16));

    // after a packet loss do BWE of LPC coefs
    if (psDec->lossCnt) {
        fn_710099C1A0(psDecCtrl->PredCoef_Q12[0], psDec->LPC_order, BWE_AFTER_LOSS_Q16);
        fn_710099C1A0(psDecCtrl->PredCoef_Q12[1], psDec->LPC_order, BWE_AFTER_LOSS_Q16);
    }

    if (psDec->indices.signalType == TYPE_VOICED) {
        // decode pitch values
        fn_71009A04C0(psDec->indices.lagIndex, psDec->indices.contourIndex, psDecCtrl->pitchL, psDec->fs_kHz,
                      psDec->nb_subfr);

        // decode codebook index
        cbk_ptr_Q7 = silk_LTP_vq_ptrs_Q7[psDec->indices.PERIndex];  // set pointer to start of codebook

        for (k = 0; k < psDec->nb_subfr; k++) {
            Ix = psDec->indices.LTPIndex[k];
            for (i = 0; i < LTP_ORDER; i++) {
                psDecCtrl->LTPCoef_Q14[k * LTP_ORDER + i] = silk_LSHIFT(cbk_ptr_Q7[Ix * LTP_ORDER + i], 7);
            }
        }

        // decode LTP scaling
        Ix = psDec->indices.LTP_scaleIndex;
        psDecCtrl->LTP_scale_Q14 = silk_LTPScales_table_Q14[Ix];
    } else {
        memset(psDecCtrl->pitchL, 0, psDec->nb_subfr * sizeof(opus_int));
        memset(psDecCtrl->LTPCoef_Q14, 0, LTP_ORDER * psDec->nb_subfr * sizeof(opus_int16));
        psDec->indices.PERIndex = 0;
        psDecCtrl->LTP_scale_Q14 = 0;
    }
}

// libopus: gain_quant.c

#define MIN_QGAIN_DB 2
#define MAX_QGAIN_DB 88
#define N_LEVELS_QGAIN 64
#define MIN_DELTA_GAIN_QUANT -4
#define MAX_DELTA_GAIN_QUANT 36
#define OFFSET ((MIN_QGAIN_DB * 128) / 6 + 16 * 128)
#define INV_SCALE_Q16 ((65536 * (((MAX_QGAIN_DB - MIN_QGAIN_DB) * 128) / 6)) / (N_LEVELS_QGAIN - 1))

// gain scalar dequantization, uniform on log scale
// noinline: gain_quant.c is its own file in libopus, so silk_decode_parameters calls it; this unit holds several files
__attribute__((noinline)) void fn_710099F860(opus_int32 gain_Q16[MAX_NB_SUBFR], const opus_int8 ind[MAX_NB_SUBFR], opus_int8* prev_ind,
                   const opus_int conditional, const opus_int nb_subfr) {
    opus_int k, ind_tmp, double_step_size_threshold;

    for (k = 0; k < nb_subfr; k++) {
        if (k == 0 && conditional == 0) {
            // the gain index is not allowed to go down more than 16 steps (~21.8 dB)
            *prev_ind = silk_max_int(ind[k], *prev_ind - 16);
        } else {
            // delta index
            ind_tmp = ind[k] + MIN_DELTA_GAIN_QUANT;

            // accumulate deltas
            double_step_size_threshold = 2 * MAX_DELTA_GAIN_QUANT - N_LEVELS_QGAIN + *prev_ind;
            if (ind_tmp > double_step_size_threshold) {
                *prev_ind += (ind_tmp << 1) - double_step_size_threshold;
            } else {
                *prev_ind += ind_tmp;
            }
        }
        *prev_ind = silk_LIMIT(*prev_ind, 0, N_LEVELS_QGAIN - 1);

        // scale and convert to linear scale; 3967 = 31 in Q7
        gain_Q16[k] = fn_710099F950(silk_min_32(silk_SMULWB(INV_SCALE_Q16, *prev_ind) + OFFSET, 3967));
    }
}
