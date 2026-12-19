#ifndef OPUS_CELT_H
#define OPUS_CELT_H

// libopus 1.3's CELT layer and the range decoder SILK and CELT share (C code). The structures keep libopus's layout
// and names; the functions are stripped, so their symbols keep fn_ placeholders and libopus's names are given as
// inferred names in the comments. Float build (opus_val16 is float, see opus/opus.h).
#include "opus/opus.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef unsigned int ec_window;

// the range decoder state (libopus entcode.h, 0x38 bytes)
typedef struct ec_ctx {
    unsigned char* buf;       // buffered input
    opus_uint32 storage;      // size of the buffer
    opus_uint32 end_offs;     // raw bits read from the end
    ec_window end_window;     // bits buffered from the end
    int nend_bits;            // number of valid bits in end_window
    int nbits_total;          // bits read so far (ec_tell)
    opus_uint32 offs;         // range-coded bytes read from the front
    opus_uint32 rng;          // number of values in the current range
    opus_uint32 val;          // difference between the top of the range and the input
    opus_uint32 ext;          // saved normalization factor from ec_decode()
    int rem;                  // buffered input byte
    int error;                // nonzero if an error occurred
} ec_ctx;

typedef ec_ctx ec_dec;
typedef ec_ctx ec_enc;

typedef float celt_sig;
typedef float opus_val32;

#define OPUS_RESET_STATE 4028

// the MDCT tables of a mode
typedef struct kiss_fft_state kiss_fft_state;
typedef struct {
    int n;
    int maxshift;
    const kiss_fft_state* kfft[4];
    const float* trig;
} mdct_lookup;

// the pulse cache of a mode
typedef struct {
    int size;
    const short* index;
    const unsigned char* bits;
    const unsigned char* caps;
} PulseCache;

// a CELT mode (0xA0 bytes; the decoder's one static mode is lbl_7100E570C0, 48 kHz / 960)
typedef struct OpusCustomMode {
    opus_int32 Fs;
    int overlap;
    int nbEBands;
    int effEBands;
    opus_val16 preemph[4];
    const short* eBands;  // definition of each "pseudo-critical band"
    int maxLM;
    int nbShortMdcts;
    int shortMdctSize;
    int nbAllocVectors;                  // number of lines in the matrix below
    const unsigned char* allocVectors;  // number of bits in each band for several rates
    const short* logN;
    const opus_val16* window;
    mdct_lookup mdct;
    PulseCache cache;
} OpusCustomMode;

typedef OpusCustomMode CELTMode;

// the CELT decoder state (0x68 bytes before its buffers; libopus's struct OpusCustomDecoder)
struct OpusCustomDecoder {
    const OpusCustomMode* mode;
    int overlap;
    int channels;
    int stream_channels;
    int downsample;
    int start, end;
    int signalling;
    int disable_inv;
    int arch;
    // everything from here on is cleared on a reset (DECODER_RESET_START)
    opus_uint32 rng;
    int error;
    int last_pitch_index;
    int loss_count;
    int skip_plc;
    int postfilter_period;
    int postfilter_period_old;
    opus_val16 postfilter_gain;
    opus_val16 postfilter_gain_old;
    int postfilter_tapset;
    int postfilter_tapset_old;
    celt_sig preemph_memD[2];
    celt_sig _decode_mem[1];  // size = channels*(DECODE_BUFFER_SIZE+mode->overlap)
};

#define DECODE_BUFFER_SIZE 2048
#define LPC_ORDER 24
#define BITRES 3
#define MAX_FINE_BITS 8
#define IMIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX16(a, b) ((a) > (b) ? (a) : (b))

// the number of bits read so far (libopus's ec_tell)
static inline int ec_tell(ec_ctx* _this) {
    return _this->nbits_total - (32 - __builtin_clz(_this->rng));
}


// celt_decoder.c (unit_710099F950); celt_decoder_get_size and celt_decoder_init are declared in opus/opus.h

// modes.c, celt.c (unit_71009A1B80)
CELTMode* fn_71009A6150(opus_int32 Fs, int frame_size, int* error);  // inferred opus_custom_mode_create
int fn_71009A61B0(opus_int32 rate);                                  // inferred resampling_factor

// celt.c, quant_bands.c, entcode.c, laplace.c, bands.c (unit_71009A6560)
void fn_71009A6560(const CELTMode* m, int* cap, int LM, int C);  // inferred init_caps
void fn_71009A65E0(const CELTMode* m, int start, int end, opus_val16* oldEBands, int intra, ec_dec* dec, int C,
                   int LM);  // inferred unquant_coarse_energy
void fn_71009A6800(const CELTMode* m, int start, int end, opus_val16* oldEBands, int* fine_quant, ec_dec* dec,
                   int C);  // inferred unquant_fine_energy
void fn_71009A6900(const CELTMode* m, int start, int end, opus_val16* oldEBands, int* fine_quant, int* fine_priority,
                   int bits_left, ec_dec* dec, int C);  // inferred unquant_energy_finalise
opus_uint32 fn_71009A6AF0(ec_ctx* _this);                         // inferred ec_tell_frac
int fn_71009A6B40(ec_dec* dec, unsigned fs, int decay);           // inferred ec_laplace_decode
opus_uint32 fn_71009A7E80(opus_uint32 seed);                      // inferred celt_lcg_rand

// entdec.c (unit_710099CB00)
void fn_710099D5A0(ec_dec* _this, unsigned char* _buf, opus_uint32 _storage);  // inferred ec_dec_init
unsigned fn_710099D6C0(ec_dec* _this, unsigned _ft);                             // inferred ec_decode
unsigned fn_710099D6E0(ec_dec* _this, unsigned _bits);                           // inferred ec_decode_bin
void fn_710099D720(ec_dec* _this, unsigned _fl, unsigned _fh, unsigned _ft);     // inferred ec_dec_update
int fn_710099D7E0(ec_dec* _this, unsigned _logp);                                // inferred ec_dec_bit_logp
int fn_710099D8A0(ec_dec* _this, const unsigned char* _icdf, unsigned _ftb);     // inferred ec_dec_icdf
opus_uint32 fn_710099D960(ec_dec* _this, opus_uint32 _ft);                       // inferred ec_dec_uint
opus_uint32 fn_710099DBC0(ec_dec* _this, unsigned _bits);                        // inferred ec_dec_bits

// entenc.c (unit_710099CB00; linked for the shared encode/decode band code)
void fn_710099ED00(ec_enc* _this, unsigned _fl, unsigned _fh, unsigned _ft);  // inferred ec_encode
void fn_710099EE80(ec_enc* _this, int _val, unsigned _logp);                    // inferred ec_enc_bit_logp
void fn_710099EFE0(ec_enc* _this, opus_uint32 _fl, opus_uint32 _ft);            // inferred ec_enc_uint
void fn_710099F100(ec_enc* _this, opus_uint32 _fl, unsigned _bits);             // inferred ec_enc_bits

// celt/ecintrin.h: the integer log (the bit count of _x; _x != 0)
#define EC_CLZ0 ((int)sizeof(unsigned) * 8)
#define EC_CLZ(_x) (__builtin_clz(_x))
#define EC_ILOG(_x) (EC_CLZ0 - EC_CLZ(_x))

// celt/mathops.c (unit_71009AF7A0)
unsigned fn_71009AF7A0(opus_uint32 _val);  // inferred isqrt32

// celt/pitch.h (unit_71009AF7A0): the float cross-correlation kernel, emitted out of line once for its callers
// 0x71009B07C0 and 0x71009B0CE0 (inferred celt_pitch_xcorr_c and celt_fir_c)
void fn_71009B0B40(const opus_val16* x, const opus_val16* y, opus_val32 sum[4], int len);  // inferred xcorr_kernel_c
// celt/pitch.c (unit_71009A8060)
void fn_71009AC920(const opus_val16* _x, const opus_val16* _y, opus_val32* xcorr, int len, int max_pitch,
                   int arch);  // inferred celt_pitch_xcorr_c
// celt/celt_lpc.c (unit_71009AF7A0)
void fn_71009B04C0(opus_val16* _lpc, const opus_val32* ac, int p);  // inferred _celt_lpc
void fn_71009B0CE0(const opus_val32* _x, const opus_val16* den, opus_val32* _y, int N, int ord, opus_val16* mem,
                   int arch);  // inferred celt_iir
int fn_71009B1340(const opus_val16* x, opus_val32* ac, const opus_val16* window, int overlap, int lag, int n,
                  int arch);  // inferred _celt_autocorr
// celt/celt_lpc.c (unit_71009AF7A0)
void fn_71009B07C0(const opus_val16* x, const opus_val16* num, opus_val16* y, int N, int ord, int arch);  // inferred celt_fir_c

#ifdef __cplusplus
}
#endif

#endif
