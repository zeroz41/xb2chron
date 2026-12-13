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

// libopus: gain_quant.c

#define MIN_QGAIN_DB 2
#define MAX_QGAIN_DB 88
#define N_LEVELS_QGAIN 64
#define MIN_DELTA_GAIN_QUANT -4
#define MAX_DELTA_GAIN_QUANT 36
#define OFFSET ((MIN_QGAIN_DB * 128) / 6 + 16 * 128)
#define INV_SCALE_Q16 ((65536 * (((MAX_QGAIN_DB - MIN_QGAIN_DB) * 128) / 6)) / (N_LEVELS_QGAIN - 1))

// gain scalar dequantization, uniform on log scale
void fn_710099F860(opus_int32 gain_Q16[MAX_NB_SUBFR], const opus_int8 ind[MAX_NB_SUBFR], opus_int8* prev_ind,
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
