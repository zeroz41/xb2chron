#ifndef OPUS_SILK_H
#define OPUS_SILK_H

// libopus 1.3's SILK decoder (C code; SILK is fixed-point in every libopus build). The structures keep libopus's
// layout and names (silk/structs.h, silk/main.h): silk_decoder is 0x2198 bytes (silk_Get_Decoder_Size stores 8600),
// silk_decoder_state 0x10C0 (silk_InitDecoder inits the second channel at +0x10C0). The functions are stripped, so
// their symbols keep fn_ placeholders and libopus's names are given as inferred names in the comments.
#include "opus/opus.h"
#include "opus/celt.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef signed char opus_int8;
typedef unsigned char opus_uint8;
typedef short opus_int16;
typedef unsigned short opus_uint16;
typedef long long opus_int64;
typedef int opus_int;

#define MAX_FRAME_LENGTH 320
#define MAX_SUB_FRAME_LENGTH 80
#define MAX_LPC_ORDER 16
#define MAX_NB_SUBFR 4
#define MAX_FRAMES_PER_PACKET 3
#define LTP_ORDER 5
#define DECODER_NUM_CHANNELS 2
#define NLSF_QUANT_MAX_AMPLITUDE 4
#define SILK_RESAMPLER_MAX_FIR_ORDER 36
#define SILK_RESAMPLER_MAX_IIR_ORDER 6
enum { silk_int16_MAX = 0x7FFF, silk_int16_MIN = -0x8000 };  // libopus macros

// silk/macros.h and silk/SigProc_FIX.h arithmetic, libopus's own macros (OPUS_FAST_INT64 build: 64-bit products;
// as inline functions instead, silk_log2lin's product stays 48-bit and no longer matches)
#define silk_SMULWB(a32, b32) ((opus_int32)(((a32) * (opus_int64)((opus_int16)(b32))) >> 16))
#define silk_SMLAWB(a32, b32, c32) ((opus_int32)((a32) + (((b32) * (opus_int64)((opus_int16)(c32))) >> 16)))
#define silk_SMULWW(a32, b32) ((opus_int32)(((opus_int64)(a32) * (b32)) >> 16))
#define silk_SMULBB(a32, b32) ((opus_int32)((opus_int16)(a32)) * (opus_int32)((opus_int16)(b32)))
#define silk_SMLABB(a32, b32, c32) ((a32) + ((opus_int32)((opus_int16)(b32))) * (opus_int32)((opus_int16)(c32)))
#define silk_MUL(a32, b32) ((a32) * (b32))
#define silk_MLA(a32, b32, c32) ((a32) + ((b32) * (c32)))
#define silk_ADD_RSHIFT32(a, b, shift) ((a) + ((b) >> (shift)))
#define silk_RSHIFT_ROUND(a, shift) ((shift) == 1 ? ((a) >> 1) + ((a) & 1) : (((a) >> ((shift) - 1)) + 1) >> 1)
#define silk_LSHIFT(a, shift) ((a) << (shift))
#define silk_LSHIFT32(a, shift) ((a) << (shift))
#define silk_RSHIFT(a, shift) ((a) >> (shift))
#define silk_ADD32(a, b) ((a) + (b))
#define silk_ADD_LSHIFT32(a, b, shift) ((a) + ((b) << (shift)))
#define silk_min(a, b) (((a) < (b)) ? (a) : (b))
#define silk_CLZ32(in32) ((in32) ? __builtin_clz(in32) : 32)
#define silk_SAT16(a) ((a) > silk_int16_MAX ? silk_int16_MAX : ((a) < silk_int16_MIN ? silk_int16_MIN : (a)))
#define silk_LIMIT(a, limit1, limit2)                                                                         \
    ((limit1) > (limit2) ? ((a) > (limit1) ? (limit1) : ((a) < (limit2) ? (limit2) : (a)))                   \
                         : ((a) > (limit2) ? (limit2) : ((a) < (limit1) ? (limit1) : (a))))
static inline opus_int silk_max_int(opus_int a, opus_int b) {
    return (((a) > (b)) ? (a) : (b));
}
static inline opus_int32 silk_min_32(opus_int32 a, opus_int32 b) {
    return (((a) < (b)) ? (a) : (b));
}

// a resampler (0x130 bytes)
typedef struct {
    opus_int32 sIIR[SILK_RESAMPLER_MAX_IIR_ORDER];  // must be the first element
    union {
        opus_int32 i32[SILK_RESAMPLER_MAX_FIR_ORDER];
        opus_int16 i16[SILK_RESAMPLER_MAX_FIR_ORDER];
    } sFIR;
    opus_int16 delayBuf[48];
    opus_int resampler_function;
    opus_int batchSize;
    opus_int32 invRatio_Q16;
    opus_int FIR_Order;
    opus_int FIR_Fracs;
    opus_int Fs_in_kHz;
    opus_int Fs_out_kHz;
    opus_int inputDelay;
    const opus_int16* Coefs;
} silk_resampler_state_struct;

// an NLSF codebook
typedef struct {
    const opus_int16 nVectors;
    const opus_int16 order;
    const opus_int16 quantStepSize_Q16;
    const opus_int16 invQuantStepSize_Q6;
    const opus_uint8* CB1_NLSF_Q8;
    const opus_int16* CB1_Wght_Q9;
    const opus_uint8* CB1_iCDF;
    const opus_uint8* pred_Q8;
    const opus_uint8* ec_sel;
    const opus_uint8* ec_iCDF;
    const opus_uint8* ec_Rates_Q5;
    const opus_int16* deltaMin_Q15;
} silk_NLSF_CB_struct;

// the quantization indices of one frame
typedef struct {
    opus_int8 GainsIndices[MAX_NB_SUBFR];
    opus_int8 LTPIndex[MAX_NB_SUBFR];
    opus_int8 NLSFIndices[MAX_LPC_ORDER + 1];
    opus_int16 lagIndex;
    opus_int8 contourIndex;
    opus_int8 signalType;
    opus_int8 quantOffsetType;
    opus_int8 NLSFInterpCoef_Q2;
    opus_int8 PERIndex;
    opus_int8 LTP_scaleIndex;
    opus_int8 Seed;
} SideInfoIndices;

// the comfort noise generation state
typedef struct {
    opus_int32 CNG_exc_buf_Q14[MAX_FRAME_LENGTH];
    opus_int16 CNG_smth_NLSF_Q15[MAX_LPC_ORDER];
    opus_int32 CNG_synth_state[MAX_LPC_ORDER];
    opus_int32 CNG_smth_Gain_Q16;
    opus_int32 rand_seed;
    opus_int fs_kHz;
} silk_CNG_struct;

// the packet loss concealment state
typedef struct {
    opus_int32 pitchL_Q8;
    opus_int16 LTPCoef_Q14[LTP_ORDER];
    opus_int16 prevLPC_Q12[MAX_LPC_ORDER];
    opus_int last_frame_lost;
    opus_int32 rand_seed;
    opus_int16 randScale_Q14;
    opus_int32 conc_energy;
    opus_int conc_energy_shift;
    opus_int16 prevLTP_scale_Q14;
    opus_int32 prevGain_Q16[2];
    opus_int fs_kHz;
    opus_int nb_subfr;
    opus_int subfr_length;
} silk_PLC_struct;

// the decoder state of one channel (0x10C0 bytes)
typedef struct {
    opus_int32 prev_gain_Q16;
    opus_int32 exc_Q14[MAX_FRAME_LENGTH];
    opus_int32 sLPC_Q14_buf[MAX_LPC_ORDER];
    opus_int16 outBuf[MAX_FRAME_LENGTH + 2 * MAX_SUB_FRAME_LENGTH];
    opus_int lagPrev;
    opus_int8 LastGainIndex;
    opus_int fs_kHz;
    opus_int32 fs_API_hz;
    opus_int nb_subfr;
    opus_int frame_length;
    opus_int subfr_length;
    opus_int ltp_mem_length;
    opus_int LPC_order;
    opus_int16 prevNLSF_Q15[MAX_LPC_ORDER];
    opus_int first_frame_after_reset;
    const opus_uint8* pitch_lag_low_bits_iCDF;
    const opus_uint8* pitch_contour_iCDF;
    opus_int nFramesDecoded;
    opus_int nFramesPerPacket;
    opus_int ec_prevSignalType;
    opus_int16 ec_prevLagIndex;
    opus_int VAD_flags[MAX_FRAMES_PER_PACKET];
    opus_int LBRR_flag;
    opus_int LBRR_flags[MAX_FRAMES_PER_PACKET];
    silk_resampler_state_struct resampler_state;
    const silk_NLSF_CB_struct* psNLSF_CB;
    SideInfoIndices indices;
    silk_CNG_struct sCNG;
    opus_int lossCnt;
    opus_int prevSignalType;
    int arch;
    silk_PLC_struct sPLC;
} silk_decoder_state;

// the decoder control of one frame (0x8C bytes)
typedef struct {
    opus_int pitchL[MAX_NB_SUBFR];
    opus_int32 Gains_Q16[MAX_NB_SUBFR];
    opus_int16 PredCoef_Q12[2][MAX_LPC_ORDER];
    opus_int16 LTPCoef_Q14[LTP_ORDER * MAX_NB_SUBFR];
    opus_int LTP_scale_Q14;
} silk_decoder_control;

// the stereo state
typedef struct {
    opus_int16 pred_prev_Q13[2];
    opus_int16 sMid[2];
    opus_int16 sSide[2];
} stereo_dec_state;

// the SILK decoder (0x2198 bytes)
typedef struct silk_decoder {
    silk_decoder_state channel_state[DECODER_NUM_CHANNELS];
    stereo_dec_state sStereo;
    opus_int nChannelsAPI;
    opus_int nChannelsInternal;
    opus_int prev_decode_only_middle;
} silk_decoder;

// silk/tables_other.c data (reached through the GOT; names proposed from libopus, the contents are libopus 1.3's)
extern const opus_int16 silk_stereo_pred_quant_Q13[16];  // lbl_7100C37BDC
extern const opus_uint8 silk_stereo_pred_joint_iCDF[25];  // lbl_7100C37BFC
extern const opus_uint8 silk_stereo_only_code_mid_iCDF[2];  // lbl_7100C37C15
extern const opus_uint8 silk_uniform3_iCDF[3];  // lbl_7100C37C40
extern const opus_uint8 silk_uniform5_iCDF[5];  // lbl_7100C37C47
// silk/resampler_rom.c: the fractional interpolation coefficients of the 2x-upsampled IIR_FIR resampler (contents
// checked against libopus 1.3: {189, -600, 617, 30567}, ...)
extern const opus_int16 silk_resampler_frac_FIR_12[12][4];  // lbl_7100C37D76
// silk/tables_other.c, tables_gain.c, tables_pitch_lag.c, tables_LTP.c: the iCDFs silk_decode_indices reads (sizes
// match libopus 1.3's; names proposed from libopus by position in silk_decode_indices)
extern const opus_uint8 silk_type_offset_VAD_iCDF[4];  // lbl_7100C37C26
extern const opus_uint8 silk_type_offset_no_VAD_iCDF[2];  // lbl_7100C37C2A
extern const opus_uint8 silk_delta_gain_iCDF[41];  // lbl_7100C38BC8
extern const opus_uint8 silk_gain_iCDF[3][8];  // lbl_7100C38BB0
extern const opus_uint8 silk_uniform8_iCDF[8];  // lbl_7100C37C52
extern const opus_uint8 silk_NLSF_EXT_iCDF[7];  // lbl_7100C37C5A
extern const opus_uint8 silk_NLSF_interpolation_factor_iCDF[5];  // lbl_7100C37C2C
extern const opus_uint8 silk_pitch_delta_iCDF[21];  // lbl_7100C37DF6
extern const opus_uint8 silk_pitch_lag_iCDF[32];  // lbl_7100C37DD6
extern const opus_uint8 silk_LTP_per_index_iCDF[3];  // lbl_7100C38BF1
extern const opus_uint8* const silk_LTP_gain_iCDF_ptrs[3];  // lbl_7100E57090
extern const opus_uint8 silk_LTPscale_iCDF[3];  // lbl_7100C37C23
extern const opus_uint8 silk_uniform4_iCDF[4];  // lbl_7100C37C43
// silk/tables_pulses_per_block.c, tables_other.c, tables_LTP.c: read by silk_decode_pulses, silk_shell_decoder,
// silk_decode_signs and silk_decode_parameters (sizes match libopus 1.3's; names proposed from libopus by position)
extern const opus_uint8 silk_rate_levels_iCDF[2][9];  // lbl_7100C38DF8
extern const opus_uint8 silk_pulses_per_block_iCDF[10][18];  // lbl_7100C38D44
extern const opus_uint8 silk_lsb_iCDF[2];  // lbl_7100C37C21
extern const opus_uint8 silk_shell_code_table0[152];  // lbl_7100C38E0A
extern const opus_uint8 silk_shell_code_table1[152];  // lbl_7100C38EA2
extern const opus_uint8 silk_shell_code_table2[152];  // lbl_7100C38F3A
extern const opus_uint8 silk_shell_code_table3[152];  // lbl_7100C38FD2
extern const opus_uint8 silk_shell_code_table_offsets[17];  // lbl_7100C3906A
extern const opus_uint8 silk_sign_iCDF[42];  // lbl_7100C3907B
extern const opus_int8* const silk_LTP_vq_ptrs_Q7[3];  // lbl_7100E570A8
extern const opus_int16 silk_LTPScales_table_Q14[3];  // lbl_7100C37C3A

// init_decoder.c, CNG.c (unit_7100997890)
opus_int fn_7100998630(silk_decoder_state* psDec);  // inferred silk_init_decoder
void fn_7100998680(silk_decoder_state* psDec);      // inferred silk_CNG_Reset

// log2lin.c (unit_710099F950)
opus_int32 fn_710099F950(const opus_int32 inLog_Q7);  // inferred silk_log2lin

// bwexpander_32.c, PLC.c, bwexpander.c, sum_sqr_shift.c (unit_71009987A0)
void fn_7100999180(opus_int16* a_Q12, const opus_int16* NLSF, const opus_int d, int arch);  // inferred silk_NLSF2A
void fn_710099A1E0(opus_int32* ar, const opus_int d, opus_int32 chirp_Q16);  // inferred silk_bwexpander_32
void fn_710099AE50(silk_decoder_state* psDec);                               // inferred silk_PLC_Reset
void fn_710099C1A0(opus_int16* ar, const opus_int d, opus_int32 chirp_Q16);  // inferred silk_bwexpander
void fn_710099C300(opus_int32* energy, opus_int* shift, const opus_int16* x,
                   opus_int len);  // inferred silk_sum_sqr_shift

// resampler_private_up2_HQ.c, gain_quant.c (unit_710099CB00)
void fn_710099CB00(opus_int32* S, opus_int16* out, const opus_int16* in,
                   opus_int32 len);  // inferred silk_resampler_private_up2_HQ
void fn_710099CC40(silk_resampler_state_struct* S, opus_int16* out, const opus_int16* in,
                   opus_int32 len);  // inferred silk_resampler_private_up2_HQ_wrapper (libopus takes void*)
void fn_710099CC60(silk_resampler_state_struct* S, opus_int16 out[], const opus_int16 in[],
                   opus_int32 inLen);  // inferred silk_resampler_private_IIR_FIR (libopus takes void*)
void fn_710099CE20(silk_resampler_state_struct* S, opus_int16 out[], const opus_int16 in[],
                   opus_int32 inLen);  // inferred silk_resampler_private_down_FIR (libopus takes void*)
void fn_710099D4A0(opus_int32 S[], opus_int32 out_Q8[], const opus_int16 in[], const opus_int16 A_Q14[],
                   opus_int32 len);  // inferred silk_resampler_private_AR2

// resampler.c (unit_71009987A0)
opus_int fn_710099C990(silk_resampler_state_struct* S, opus_int16 out[], const opus_int16 in[],
                       opus_int32 inLen);  // inferred silk_resampler
void fn_710099F860(opus_int32 gain_Q16[MAX_NB_SUBFR], const opus_int8 ind[MAX_NB_SUBFR], opus_int8* prev_ind,
                   const opus_int conditional, const opus_int nb_subfr);  // inferred silk_gains_dequant

// CNG.c, PLC.c (unit_71009987A0)
void fn_71009987A0(silk_decoder_state* psDec, silk_decoder_control* psDecCtrl, opus_int16 frame[],
                   opus_int length);  // inferred silk_CNG
void fn_710099AE80(silk_decoder_state* psDec, silk_decoder_control* psDecCtrl, opus_int16 frame[], opus_int lost,
                   int arch);  // inferred silk_PLC
void fn_710099BCA0(silk_decoder_state* psDec, opus_int16 frame[], opus_int length);  // inferred silk_PLC_glue_frames

// decode_frame.c, decode_indices.c, decode_pulses.c, decode_parameters.c (unit_710099CB00)
opus_int fn_710099DDD0(silk_decoder_state* psDec, ec_dec* psRangeDec, opus_int16 pOut[], opus_int32* pN,
                       opus_int lostFlag, opus_int condCoding, int arch);  // inferred silk_decode_frame
void fn_710099DF80(silk_decoder_state* psDec, ec_dec* psRangeDec, opus_int FrameIndex, opus_int decode_LBRR,
                   opus_int condCoding);  // inferred silk_decode_indices
void fn_710099E400(ec_dec* psRangeDec, opus_int16 pulses[], const opus_int signalType,
                   const opus_int quantOffsetType, const opus_int frame_length);  // inferred silk_decode_pulses
void fn_710099E8F0(opus_int16* pulses0, ec_dec* psRangeDec, const opus_int pulses4);  // inferred silk_shell_decoder
void fn_710099F1A0(ec_dec* psRangeDec, opus_int16 pulses[], opus_int length, const opus_int signalType,
                   const opus_int quantOffsetType, const opus_int sum_pulses[]);  // inferred silk_decode_signs
void fn_710099F560(silk_decoder_state* psDec, silk_decoder_control* psDecCtrl,
                   opus_int condCoding);  // inferred silk_decode_parameters

// decode_core.c (unit_710099F950)
void fn_71009A0760(silk_decoder_state* psDec, silk_decoder_control* psDecCtrl, opus_int16 xq[],
                   const opus_int16 pulses[MAX_FRAME_LENGTH], int arch);  // inferred silk_decode_core

// NLSF_decode.c, NLSF_stabilize.c, decode_pitch.c (unit_710099F950)
void fn_710099F9C0(opus_int16* pNLSF_Q15, opus_int8* NLSFIndices,
                   const silk_NLSF_CB_struct* psNLSF_CB);  // inferred silk_NLSF_decode
void fn_710099FBC0(opus_int16* NLSF_Q15, const opus_int16* NDeltaMin_Q15,
                   const opus_int L);  // inferred silk_NLSF_stabilize
void fn_71009A04C0(opus_int16 lagIndex, const opus_int8 contourIndex, opus_int pitch_lags[], const opus_int Fs_kHz,
                   const opus_int nb_subfr);  // inferred silk_decode_pitch

// sort.c (unit_710099F950)
void fn_71009A02C0(opus_int16* a, const opus_int L);  // inferred silk_insertion_sort_increasing_all_values_int16

// stereo_decode_pred.c, NLSF_unpack.c (unit_710099CB00)
void fn_710099DC50(ec_dec* psRangeDec, opus_int32 pred_Q13[]);       // inferred silk_stereo_decode_pred
void fn_710099DD90(ec_dec* psRangeDec, opus_int* decode_only_mid);  // inferred silk_stereo_decode_mid_only
void fn_710099E360(opus_int16 ec_ix[], opus_uint8 pred_Q8[], const silk_NLSF_CB_struct* psNLSF_CB,
                   const opus_int CB1_index);  // inferred silk_NLSF_unpack

#ifdef __cplusplus
}
#endif

#endif
