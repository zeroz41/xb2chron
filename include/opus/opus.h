#ifndef OPUS_OPUS_H
#define OPUS_OPUS_H

// The Opus codec library the Opus decoder links (C code). Its decoder code is libopus 1.3's (float build:
// opus_multistream_decode_native takes the user_data argument 1.3 added; opus_decoder_get_size(1/2) and
// OpusMSDecoder's 0x110 bytes match the 1.3 structures). The structures keep libopus's layout and names; the
// functions are stripped, so their symbols keep fn_ placeholders and libopus's names are given as inferred names in
// the comments.
#include <stdarg.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef int opus_int32;
typedef unsigned int opus_uint32;
typedef short opus_int16;
typedef float opus_val16;

#define OPUS_OK 0
#define OPUS_BAD_ARG -1
#define OPUS_INTERNAL_ERROR -3
#define OPUS_INVALID_PACKET -4
#define OPUS_ALLOC_FAIL -7

#define CELT_SET_SIGNALLING_REQUEST 10016

// libopus's celt/stack_alloc.h, USE_ALLOCA build (silk_decode_frame's scratch arrays are allocas: no stack restore
// at the end of their block, 16-byte aligned)
#define VARDECL(type, var) type* var
#define ALLOC(var, size, type) var = ((type*)__builtin_alloca(sizeof(type) * (size)))

// the channel mapping of a multistream decoder
typedef struct ChannelLayout {
    int nb_channels;
    int nb_streams;
    int nb_coupled_streams;
    unsigned char mapping[256];
} ChannelLayout;

// a multistream decoder (0x110 bytes, aligned); its stream decoders follow it
typedef struct OpusMSDecoder {
    ChannelLayout layout;
} OpusMSDecoder;

// the SILK decoder's control structure
typedef struct {
    opus_int32 nChannelsAPI;
    opus_int32 nChannelsInternal;
    opus_int32 API_sampleRate;
    opus_int32 internalSampleRate;
    int payloadSize_ms;
    int prevPitchLag;
} silk_DecControlStruct;

// one Opus decoder (0x58 bytes); its SILK and CELT states follow it at the two offsets
typedef struct OpusDecoder {
    int celt_dec_offset;
    int silk_dec_offset;
    int channels;
    opus_int32 Fs;  // sampling rate at the API level
    silk_DecControlStruct DecControl;
    int decode_gain;
    int arch;
    // everything from here on is cleared on a reset
    int stream_channels;
    int bandwidth;
    int mode;
    int prev_mode;
    int frame_size;
    int prev_redundancy;
    int last_packet_duration;
    opus_val16 softclip_mem[2];
    opus_uint32 rangeFinal;
} OpusDecoder;

typedef struct OpusCustomDecoder CELTDecoder;
typedef struct silk_decoder silk_decoder;  // defined in opus/silk.h

// libopus's align(): the alignment of a union of a pointer, an int and a float (8)
static inline int align(int i) {
    struct foo {
        char c;
        union {
            void* p;
            opus_int32 i;
            opus_val16 v;
        } u;
    };
    unsigned int alignment = offsetof(struct foo, u);
    return ((i + alignment - 1) / alignment) * alignment;
}


// a multistream decoder's output writer: one decoded stream channel into the interleaved output
typedef void (*opus_copy_channel_out_func)(void* dst, int dst_stride, int dst_channel, const opus_val16* src,
                                           int src_stride, int frame_size, void* user_data);

// opus.c / opus_multistream.c (unit_71009AF7A0)
void fn_71009B2740(float* _x, int N, int C, float* declip_mem);  // inferred opus_pcm_soft_clip
int fn_71009B2E90(const unsigned char* data, opus_int32 Fs);  // inferred opus_packet_get_samples_per_frame
int fn_71009B3540(const ChannelLayout* layout);               // inferred validate_layout

// SILK (unit_7100997880)
int fn_7100997880(int* decSizeBytes);  // inferred silk_Get_Decoder_Size
int fn_7100997890(silk_decoder* decState);  // inferred silk_InitDecoder (libopus takes void*)

// CELT (unit_710099F950)
int fn_71009A1A30(int channels);                                   // inferred celt_decoder_get_size
int fn_71009A1A80(CELTDecoder* st, opus_int32 sampling_rate, int channels);  // inferred celt_decoder_init
int fn_71009A5C60(CELTDecoder* st, int request, ...);             // inferred celt_decoder_ctl

// opus_multistream_decoder.c (unit_7100993CA0)
opus_int32 fn_7100994EE0(int nb_streams, int nb_coupled_streams);  // inferred opus_multistream_decoder_get_size
int fn_7100994F60(OpusMSDecoder* st, opus_int32 Fs, int channels, int streams, int coupled_streams,
                  const unsigned char* mapping);  // inferred opus_multistream_decoder_init
OpusMSDecoder* fn_7100995180(opus_int32 Fs, int channels, int streams, int coupled_streams,
                             const unsigned char* mapping, int* error);  // inferred opus_multistream_decoder_create
int fn_71009952C0(OpusMSDecoder* st, const unsigned char* data, opus_int32 len, void* pcm,
                  opus_copy_channel_out_func copy_channel_out, int frame_size, int decode_fec, int soft_clip,
                  void* user_data);  // inferred opus_multistream_decode_native
int fn_7100995710(OpusMSDecoder* st, int request, ...);  // inferred opus_multistream_decoder_ctl
int fn_7100995780(OpusMSDecoder* st, const unsigned char* data, opus_int32 len, opus_val16* pcm, int frame_size,
                  int decode_fec);  // inferred opus_multistream_decode_float
// the float output writer (static in libopus; inferred opus_copy_channel_out_float)
void fn_71009957C0(void* dst, int dst_stride, int dst_channel, const opus_val16* src, int src_stride,
                   int frame_size, void* user_data);
int fn_71009959A0(OpusMSDecoder* st, int request, va_list ap);  // inferred opus_multistream_decoder_ctl_va_list
void fn_7100995E10(OpusMSDecoder* st);                          // inferred opus_multistream_decoder_destroy

// opus_decoder.c (unit_7100993CA0)
int fn_7100995E20(int channels);                                    // inferred opus_decoder_get_size
int fn_7100995EA0(OpusDecoder* st, opus_int32 Fs, int channels);   // inferred opus_decoder_init
int fn_7100997550(const unsigned char packet[], opus_int32 len);   // inferred opus_packet_get_nb_frames
int fn_71009975A0(const unsigned char packet[], opus_int32 len, opus_int32 Fs);  // inferred opus_packet_get_nb_samples

// opus.c (unit_71009AF7A0)
// inferred opus_packet_parse_impl (its callers pass the packet, its length and the frame tables; the earlier
// reading as opus_pcm_soft_clip did not fit the body, which parses the TOC byte and the frame sizes)
int fn_71009B2F40(const unsigned char* data, opus_int32 len, int self_delimited, unsigned char* out_toc,
                  const unsigned char* frames[48], opus_int16 size[48], int* payload_offset,
                  opus_int32* packet_offset);

// opus_multistream.c (unit_71009AF7A0)
int fn_71009B35A0(const ChannelLayout* layout, int stream_id, int prev);  // inferred get_left_channel
int fn_71009B3600(const ChannelLayout* layout, int stream_id, int prev);  // inferred get_right_channel
int fn_71009B3660(const ChannelLayout* layout, int stream_id, int prev);  // inferred get_mono_channel

#ifdef __cplusplus
}
#endif

#endif
