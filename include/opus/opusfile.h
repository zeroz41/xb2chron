#ifndef OPUS_OPUSFILE_H
#define OPUS_OPUSFILE_H

// The Ogg Opus file reader the Opus decoder links (C code, unit_71009AF7A0 from 0x71009B36B0): opusfile 0.12's
// opusfile.c and info.c as Wwise modified them: the structure has no float soft-clip and dither state
// (sizeof(OggOpusFile) is 0x3358, the allocation op_open_callbacks makes, ending at gain_offset_q8), yet the reader
// decodes floats (op_sample is 4 bytes; the decode callback gets OP_DEC_FORMAT_FLOAT 7040). The structures keep
// opusfile's layout and names (internal.h / opusfile.h; every offset the code reads agrees: links +0x30, oy +0x58,
// ready_state +0x78, os +0xA8, op +0x240, op_count +0x3214, od +0x3218, od_buffer +0x3340, gain_type +0x3350; a link is
// 0x178 bytes with serialno +0x30, head.output_gain +0x44, tags +0x158). The functions are stripped: their symbols keep
// fn_ placeholders and opusfile's names are given as inferred names in the comments.
#include "ogg/ogg.h"
#include "opus/opus.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef long long opus_int64;

// internal.h's branch hints (clang defines __GNUC__: opusfile takes the __builtin_expect forms)
#define OP_LIKELY(_x) (__builtin_expect(!!(_x), 1))
#define OP_UNLIKELY(_x) (__builtin_expect(!!(_x), 0))

#define OP_MIN(_a, _b) ((_a) < (_b) ? (_a) : (_b))
#define OP_MAX(_a, _b) ((_a) > (_b) ? (_a) : (_b))

// opusfile's error codes
#define OP_FALSE (-1)
#define OP_EOF (-2)
#define OP_HOLE (-3)
#define OP_EREAD (-128)
#define OP_EFAULT (-129)
#define OP_EINVAL (-131)
#define OP_ENOTFORMAT (-132)
#define OP_EBADHEADER (-133)
#define OP_EVERSION (-134)
#define OP_EBADLINK (-137)
#define OP_EBADTIMESTAMP (-139)
#define OP_EBADPACKET (-136)

// gain types (op_set_gain_offset)
#define OP_HEADER_GAIN (0)
#define OP_ALBUM_GAIN (3007)
#define OP_TRACK_GAIN (3008)
#define OP_ABSOLUTE_GAIN (3009)

#define OP_INT64_MAX (2 * (((opus_int64)1 << 62) - 1) | 1)
#define OP_INT64_MIN (-OP_INT64_MAX - 1)

#define OPUS_SET_GAIN_REQUEST 4034

// stdio's whence values opusfile passes to the seek callback (no stdio.h in this build's headers)
#ifndef SEEK_SET
#define SEEK_SET 0
#endif
#ifndef SEEK_CUR
#define SEEK_CUR 1
#endif

// the chunk op_fetch_headers reads ahead, and the clamped offset advance
#define OP_CHUNK_SIZE (65536)
#define OP_CHUNK_SIZE_MAX (1024 * (opus_int32)1024)
#define OP_PAGE_SIZE_MAX (65307)
#define OP_ADV_OFFSET(_offset, _amount) (OP_MIN(_offset, OP_INT64_MAX - (_amount)) + (_amount))

// the read size of op_get_next_page
#define OP_READ_SIZE (2048)

// the decoder states (OggOpusFile::ready_state)
#define OP_NOTOPEN (0)
#define OP_PARTOPEN (1)
#define OP_OPENED (2)
#define OP_STREAMSET (3)
#define OP_INITSET (4)

#define OPUS_CHANNEL_COUNT_MAX (255)

// The decode buffer holds floats (op_init_buffer allocates 4 bytes per sample; the reader decodes with
// opus_multistream_decode_float) although the soft-clip state of float builds is absent.
typedef float op_sample;

typedef int (*op_read_func)(void* _stream, unsigned char* _ptr, int _nbytes);
typedef int (*op_seek_func)(void* _stream, opus_int64 _offset, int _whence);
typedef opus_int64 (*op_tell_func)(void* _stream);
typedef int (*op_close_func)(void* _stream);

typedef struct OpusFileCallbacks {
    op_read_func read;
    op_seek_func seek;
    op_tell_func tell;
    op_close_func close;
} OpusFileCallbacks;

// the ID header of a link (0x120 bytes)
typedef struct OpusHead {
    int version;
    int channel_count;
    unsigned pre_skip;
    opus_uint32 input_sample_rate;
    int output_gain;
    int mapping_family;
    int stream_count;
    int coupled_count;
    unsigned char mapping[OPUS_CHANNEL_COUNT_MAX];
} OpusHead;

// the comment header of a link (0x20 bytes)
typedef struct OpusTags {
    char** user_comments;
    int* comment_lengths;
    int comments;
    char* vendor;
} OpusTags;

// one chained link of the file (0x178 bytes)
typedef struct OggOpusLink {
    opus_int64 offset;
    opus_int64 data_offset;
    opus_int64 end_offset;
    ogg_int64_t pcm_file_offset;
    ogg_int64_t pcm_end;
    ogg_int64_t pcm_start;
    ogg_uint32_t serialno;
    OpusHead head;
    OpusTags tags;
} OggOpusLink;

typedef int (*op_decode_cb_func)(void* _ctx, OpusMSDecoder* _decoder, void* _pcm, const ogg_packet* _op,
                                 int _nsamples, int _nchannels, int _format, int _li);

// the reader (0x3358 bytes)
typedef struct OggOpusFile {
    OpusFileCallbacks callbacks;
    void* stream;
    int seekable;
    int nlinks;
    OggOpusLink* links;
    int nserialnos;
    int cserialnos;
    ogg_uint32_t* serialnos;
    opus_int64 offset;
    opus_int64 end;
    ogg_sync_state oy;
    int ready_state;
    int cur_link;
    opus_int32 cur_discard_count;
    ogg_int64_t prev_packet_gp;
    opus_int64 prev_page_offset;
    opus_int64 bytes_tracked;
    ogg_int64_t samples_tracked;
    ogg_stream_state os;
    ogg_packet op[255];
    int op_pos;
    int op_count;
    OpusMSDecoder* od;
    op_decode_cb_func decode_cb;
    void* decode_cb_ctx;
    int od_stream_count;
    int od_coupled_count;
    int od_channel_count;
    unsigned char od_mapping[OPUS_CHANNEL_COUNT_MAX];
    op_sample* od_buffer;
    int od_buffer_pos;
    int od_buffer_size;
    int gain_type;
    opus_int32 gain_offset_q8;
} OggOpusFile;

// opusfile.c
int fn_71009B36B0(ogg_int64_t* _dst_gp, ogg_int64_t _src_gp, opus_int32 _delta);  // inferred op_granpos_add
void fn_71009B3750(OggOpusFile* _of);  // inferred op_decode_clear
// inferred op_open1
int fn_71009B37B0(OggOpusFile* _of, void* _stream, const OpusFileCallbacks* _cb, const unsigned char* _initial_data,
                  size_t _initial_bytes);
void fn_71009B3A20(OggOpusFile* _of);  // inferred op_clear
// inferred op_open_callbacks
OggOpusFile* fn_71009B3AF0(void* _stream, const OpusFileCallbacks* _cb, const unsigned char* _initial_data,
                           size_t _initial_bytes, int* _error);
int fn_71009B3BE0(OggOpusFile* _of);  // inferred op_open2 (not written)
// inferred op_open_memory
OggOpusFile* fn_71009B4C20(const unsigned char* _data, size_t _size, int* _error);
void fn_71009B4CC0(OggOpusFile* _of);  // inferred op_free
// inferred op_fetch_and_process_page
int fn_71009B4D00(OggOpusFile* _of, ogg_page* _og, opus_int64 _page_offset, int _spanp, int _ignore_holes);
// inferred op_pcm_seek: OP_EREAD when the stream has no data yet (not written)
int fn_71009B5820(OggOpusFile* _of, ogg_int64_t _pcm_offset);
void fn_71009B69C0(OggOpusFile* _of);  // inferred op_update_gain
int fn_71009B6D80(OggOpusFile* _of);   // inferred op_init_buffer
// a Wwise variant of op_open_callbacks: keeps the reader when op_open1 fails to read (OP_EREAD)
OggOpusFile* fn_71009B6ED0(void* _stream, const OpusFileCallbacks* _cb, const unsigned char* _initial_data,
                           size_t _initial_bytes, int* _error);
int fn_71009B6FA0(OggOpusFile* _of);  // the Wwise retry of an open the last read left incomplete
int fn_71009B7040(OggOpusFile* _of, OggOpusLink* _link, ogg_page* _og);  // inferred op_find_initial_pcm_offset
// inferred op_fetch_headers
int fn_71009B7420(OggOpusFile* _of, OpusHead* _head, OpusTags* _tags, ogg_uint32_t** _serialnos, int* _nserialnos,
                  int* _cserialnos, ogg_page* _og);
// inferred op_find_final_pcm_offset
int fn_71009B7B60(OggOpusFile* _of, const ogg_uint32_t* _serialnos, int _nserialnos, OggOpusLink* _link,
                  opus_int64 _offset, ogg_uint32_t _end_serialno, ogg_int64_t _end_gp, ogg_int64_t* _total_duration);
opus_int64 fn_71009B7800(OggOpusFile* _of, ogg_page* _og, opus_int64 _boundary);  // inferred op_get_next_page
int fn_71009B7A00(OggOpusFile* _of);  // inferred op_make_decode_ready
opus_int32 fn_71009B8000(OggOpusFile* _of, int _durations[255]);  // inferred op_collect_audio_packets

// info.c
int fn_71009B8110(OpusHead* _head, const unsigned char* _data, size_t _len);  // inferred opus_head_parse
void fn_71009B8300(OpusTags* _tags);  // inferred opus_tags_clear
int fn_71009B83A0(OpusTags* _tags, const unsigned char* _data, size_t _len);  // inferred opus_tags_parse
// inferred opus_tags_parse_impl
int fn_71009B8590(OpusTags* _tags, const unsigned char* _data, size_t _len);
int fn_71009B87D0(OpusTags* _tags, size_t _ncomments);  // inferred op_tags_ensure_capacity
int fn_71009B88C0(const OpusTags* _tags, int* _gain_q8);  // inferred opus_tags_get_album_gain
int fn_71009B8A20(const OpusTags* _tags, int* _gain_q8);  // inferred opus_tags_get_track_gain

// internal.c / stream.c (the next unit)
int fn_71009B8B80(const char* _a, const char* _b, int _n);  // inferred op_strncasecmp
// inferred op_mem_stream_create
void* fn_71009B8BD0(OpusFileCallbacks* _cb, const unsigned char* _data, size_t _size);
// stream.c's memory stream (0x18 bytes from the library's allocator; inferred OpusMemStream, opusfile's names)
typedef struct OpusMemStream {
    const unsigned char* data;
    ptrdiff_t size;  // +0x8
    ptrdiff_t pos;   // +0x10
} OpusMemStream;
// the memory stream's callbacks (static in stream.c; their symbols are global fn_ placeholders here)
int fn_71009B8C40(void* _stream, unsigned char* _ptr, int _buf_size);  // inferred op_mem_read
int fn_71009B8CD0(void* _stream, opus_int64 _offset, int _whence);    // inferred op_mem_seek
opus_int64 fn_71009B8D50(void* _stream);                               // inferred op_mem_tell
int fn_71009B8D60(void* _stream);                                      // inferred op_mem_close

#ifdef __cplusplus
}
#endif

#endif
