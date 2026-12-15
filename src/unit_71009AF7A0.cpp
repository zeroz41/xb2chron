// libopus 1.3 (C code): the end of the CELT layer (celt/*.c), then src/opus.c and src/opus_multistream.c, then
// opusfile 0.12's opusfile.c and info.c. The function names are placeholders (stripped); the libraries' names are given
// in opus/celt.h, opus/opus.h and opus/opusfile.h as inferred names. The unit spans several of the libraries' files:
// the bodies whose callees live in another of those files (op_clear, op_decode_clear, op_update_gain,
// op_collect_audio_packets) are left out until the unit is split, as clang would inline the callees here.
#include <math.h>
#include "opus/celt.h"
#include "opus/opus.h"
#include "opus/opusfile.h"

// libopus: celt/mathops.c

unsigned fn_71009AF7A0(opus_uint32 _val) {
    unsigned b;
    unsigned g;
    int bshift;
    g = 0;
    bshift = (EC_ILOG(_val) - 1) >> 1;
    b = 1U << bshift;
    do {
        opus_uint32 t;
        t = (((opus_uint32)g << 1) + b) << bshift;
        if (t <= _val) {
            g += b;
            _val -= t;
        }
        b >>= 1;
        bshift--;
    } while (bshift >= 0);
    return g;
}

// libopus: opus.c

int fn_71009B2E90(const unsigned char* data, opus_int32 Fs) {
    int audiosize;
    if (data[0] & 0x80) {
        audiosize = ((data[0] >> 3) & 0x3);
        audiosize = (Fs << audiosize) / 400;
    } else if ((data[0] & 0x60) == 0x60) {
        audiosize = (data[0] & 0x08) ? Fs / 50 : Fs / 100;
    } else {
        audiosize = ((data[0] >> 3) & 0x3);
        if (audiosize == 3)
            audiosize = Fs * 60 / 1000;
        else
            audiosize = (Fs << audiosize) / 100;
    }
    return audiosize;
}

#define MIN16(a, b) ((a) < (b) ? (a) : (b))
#define MAX16(a, b) ((a) > (b) ? (a) : (b))
#define ABS16(x) ((float)fabs(x))

// libopus: opus_multistream.c

int fn_71009B3540(const ChannelLayout* layout) {
    int i, max_channel;

    max_channel = layout->nb_streams + layout->nb_coupled_streams;
    if (max_channel > 255) return 0;
    for (i = 0; i < layout->nb_channels; i++) {
        if (layout->mapping[i] >= max_channel && layout->mapping[i] != 255) return 0;
    }
    return 1;
}

int fn_71009B35A0(const ChannelLayout* layout, int stream_id, int prev) {
    int i;
    i = (prev < 0) ? 0 : prev + 1;
    for (; i < layout->nb_channels; i++) {
        if (layout->mapping[i] == stream_id * 2) return i;
    }
    return -1;
}

int fn_71009B3600(const ChannelLayout* layout, int stream_id, int prev) {
    int i;
    i = (prev < 0) ? 0 : prev + 1;
    for (; i < layout->nb_channels; i++) {
        if (layout->mapping[i] == stream_id * 2 + 1) return i;
    }
    return -1;
}

int fn_71009B3660(const ChannelLayout* layout, int stream_id, int prev) {
    int i;
    i = (prev < 0) ? 0 : prev + 1;
    for (; i < layout->nb_channels; i++) {
        if (layout->mapping[i] == stream_id + layout->nb_coupled_streams) return i;
    }
    return -1;
}

// opusfile: opusfile.c

int fn_71009B36B0(ogg_int64_t* _dst_gp, ogg_int64_t _src_gp, opus_int32 _delta) {
    if (_delta > 0) {
        // Adding this amount to the granule position would overflow its 64-bit range.
        if (OP_UNLIKELY(_src_gp < 0) && OP_UNLIKELY(_src_gp >= -1 - _delta)) return OP_EINVAL;
        if (OP_UNLIKELY(_src_gp > OP_INT64_MAX - _delta)) {
            _delta -= (opus_int32)(OP_INT64_MAX - _src_gp) + 1;
            _src_gp = OP_INT64_MIN;
        }
    } else if (_delta < 0) {
        // Subtracting this amount from the granule position would underflow its 64-bit range.
        if (_src_gp >= 0 && OP_UNLIKELY(_src_gp < -_delta)) return OP_EINVAL;
        if (OP_UNLIKELY(_src_gp < OP_INT64_MIN - _delta)) {
            _delta += (opus_int32)(_src_gp - OP_INT64_MIN) + 1;
            _src_gp = OP_INT64_MAX;
        }
    }
    *_dst_gp = _src_gp + _delta;
    return 0;
}

// inferred op_test_callbacks (inlined into op_open_callbacks)
static OggOpusFile* op_test_callbacks(void* _stream, const OpusFileCallbacks* _cb, const unsigned char* _initial_data,
                                      size_t _initial_bytes, int* _error) {
    OggOpusFile* of;
    int ret;
    of = (OggOpusFile*)fn_7100990970(sizeof(*of));
    ret = OP_EFAULT;
    if (OP_LIKELY(of != NULL)) {
        ret = fn_71009B37B0(of, _stream, _cb, _initial_data, _initial_bytes);
        if (OP_LIKELY(ret >= 0)) {
            if (_error != NULL) *_error = 0;
            return of;
        }
        // Don't auto-close the stream on failure.
        of->callbacks.close = NULL;
        fn_71009B3A20(of);
        fn_7100990990(of);
    }
    if (_error != NULL) *_error = ret;
    return NULL;
}

OggOpusFile* fn_71009B3AF0(void* _stream, const OpusFileCallbacks* _cb, const unsigned char* _initial_data,
                           size_t _initial_bytes, int* _error) {
    OggOpusFile* of;
    of = op_test_callbacks(_stream, _cb, _initial_data, _initial_bytes, _error);
    if (OP_LIKELY(of != NULL)) {
        int ret;
        ret = fn_71009B3BE0(of);
        if (OP_LIKELY(ret >= 0)) return of;
        if (_error != NULL) *_error = ret;
        fn_7100990990(of);
    }
    return NULL;
}

// inferred op_open_close_on_failure (inlined into op_open_memory)
static OggOpusFile* op_open_close_on_failure(void* _stream, const OpusFileCallbacks* _cb, int* _error) {
    OggOpusFile* of;
    if (OP_UNLIKELY(_stream == NULL)) {
        if (_error != NULL) *_error = OP_EFAULT;
        return NULL;
    }
    of = fn_71009B3AF0(_stream, _cb, NULL, 0, _error);
    if (OP_UNLIKELY(of == NULL)) (*_cb->close)(_stream);
    return of;
}

OggOpusFile* fn_71009B4C20(const unsigned char* _data, size_t _size, int* _error) {
    OpusFileCallbacks cb;
    return op_open_close_on_failure(fn_71009B8BD0(&cb, _data, _size), &cb, _error);
}

void fn_71009B4CC0(OggOpusFile* _of) {
    if (_of != NULL) {
        fn_71009B3A20(_of);
        fn_7100990990(_of);
    }
}

// opusfile: info.c

int fn_71009B87D0(OpusTags* _tags, size_t _ncomments) {
    char** user_comments;
    int* comment_lengths;
    int cur_ncomments;
    size_t size;
    if (OP_UNLIKELY(_ncomments >= (size_t)0x7FFFFFFF)) return OP_EFAULT;
    size = sizeof(*_tags->comment_lengths) * (_ncomments + 1);
    if (size / sizeof(*_tags->comment_lengths) != _ncomments + 1) return OP_EFAULT;
    cur_ncomments = _tags->comments;
    // We only support growing.
    comment_lengths = (int*)fn_7100990980(_tags->comment_lengths, size);
    if (OP_UNLIKELY(comment_lengths == NULL)) return OP_EFAULT;
    if (_tags->comment_lengths == NULL) {
        comment_lengths[cur_ncomments] = 0;
    }
    comment_lengths[_ncomments] = comment_lengths[cur_ncomments];
    _tags->comment_lengths = comment_lengths;
    size = sizeof(*_tags->user_comments) * (_ncomments + 1);
    if (size / sizeof(*_tags->user_comments) != _ncomments + 1) return OP_EFAULT;
    user_comments = (char**)fn_7100990980(_tags->user_comments, size);
    if (OP_UNLIKELY(user_comments == NULL)) return OP_EFAULT;
    if (_tags->user_comments == NULL) {
        user_comments[cur_ncomments] = NULL;
    }
    user_comments[_ncomments] = user_comments[cur_ncomments];
    _tags->user_comments = user_comments;
    return 0;
}

// inferred opus_tagncompare (inlined)
static int opus_tagncompare(const char* _tag_name, int _tag_len, const char* _comment) {
    int ret;
    ret = fn_71009B8B80(_tag_name, _comment, _tag_len);
    return ret ? ret : '=' - _comment[_tag_len];
}

// inferred opus_tags_get_gain (inlined into the album and track getters)
static int opus_tags_get_gain(const OpusTags* _tags, int* _gain_q8, const char* _tag_name, size_t _tag_len) {
    char** comments;
    int ncomments;
    int ci;
    comments = _tags->user_comments;
    ncomments = _tags->comments;
    // Look for the first valid tag with the name _tag_name and use that.
    for (ci = 0; ci < ncomments; ci++) {
        if (opus_tagncompare(_tag_name, (int)_tag_len, comments[ci]) == 0) {
            char* p;
            opus_int32 gain_q8;
            int negative;
            p = comments[ci] + _tag_len + 1;
            negative = 0;
            if (*p == '-') {
                negative = -1;
                p++;
            } else if (*p == '+')
                p++;
            gain_q8 = 0;
            while (*p >= '0' && *p <= '9') {
                gain_q8 = 10 * gain_q8 + *p - '0';
                if (gain_q8 > 32767 - negative) break;
                p++;
            }
            // This didn't look like a signed 16-bit decimal integer: not a valid gain tag.
            if (*p != '\0') continue;
            *_gain_q8 = (int)(gain_q8 + negative ^ negative);
            return 0;
        }
    }
    return OP_FALSE;
}

int fn_71009B88C0(const OpusTags* _tags, int* _gain_q8) {
    return opus_tags_get_gain(_tags, _gain_q8, "R128_ALBUM_GAIN", 15);
}

int fn_71009B8A20(const OpusTags* _tags, int* _gain_q8) {
    return opus_tags_get_gain(_tags, _gain_q8, "R128_TRACK_GAIN", 15);
}
