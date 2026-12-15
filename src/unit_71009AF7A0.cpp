// libopus 1.3 (C code): the end of the CELT layer (celt/*.c), then src/opus.c and src/opus_multistream.c, then
// opusfile 0.12's opusfile.c and info.c. The function names are placeholders (stripped); the libraries' names are given
// in opus/celt.h, opus/opus.h and opus/opusfile.h as inferred names. The unit spans several of the libraries' files:
// the bodies whose callees live in another of those files (op_clear, op_update_gain,
// op_collect_audio_packets) are left out until the unit is split, as clang would inline the callees here.
#include <math.h>
#include <limits.h>
#include <string.h>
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

// libopus: celt/pitch.h

void fn_71009B0B40(const opus_val16* x, const opus_val16* y, opus_val32 sum[4], int len) {
    int j;
    opus_val16 y_0, y_1, y_2, y_3;
    y_3 = 0;  // gcc doesn't realize that y_3 can't be used uninitialized
    y_0 = *y++;
    y_1 = *y++;
    y_2 = *y++;
    for (j = 0; j < len - 3; j += 4) {
        opus_val16 tmp;
        tmp = *x++;
        y_3 = *y++;
        sum[0] = sum[0] + tmp * y_0;
        sum[1] = sum[1] + tmp * y_1;
        sum[2] = sum[2] + tmp * y_2;
        sum[3] = sum[3] + tmp * y_3;
        tmp = *x++;
        y_0 = *y++;
        sum[0] = sum[0] + tmp * y_1;
        sum[1] = sum[1] + tmp * y_2;
        sum[2] = sum[2] + tmp * y_3;
        sum[3] = sum[3] + tmp * y_0;
        tmp = *x++;
        y_1 = *y++;
        sum[0] = sum[0] + tmp * y_2;
        sum[1] = sum[1] + tmp * y_3;
        sum[2] = sum[2] + tmp * y_0;
        sum[3] = sum[3] + tmp * y_1;
        tmp = *x++;
        y_2 = *y++;
        sum[0] = sum[0] + tmp * y_3;
        sum[1] = sum[1] + tmp * y_0;
        sum[2] = sum[2] + tmp * y_1;
        sum[3] = sum[3] + tmp * y_2;
    }
    if (j++ < len) {
        opus_val16 tmp = *x++;
        y_3 = *y++;
        sum[0] = sum[0] + tmp * y_0;
        sum[1] = sum[1] + tmp * y_1;
        sum[2] = sum[2] + tmp * y_2;
        sum[3] = sum[3] + tmp * y_3;
    }
    if (j++ < len) {
        opus_val16 tmp = *x++;
        y_0 = *y++;
        sum[0] = sum[0] + tmp * y_1;
        sum[1] = sum[1] + tmp * y_2;
        sum[2] = sum[2] + tmp * y_3;
        sum[3] = sum[3] + tmp * y_0;
    }
    if (j < len) {
        opus_val16 tmp = *x++;
        y_1 = *y++;
        sum[0] = sum[0] + tmp * y_2;
        sum[1] = sum[1] + tmp * y_3;
        sum[2] = sum[2] + tmp * y_0;
        sum[3] = sum[3] + tmp * y_1;
    }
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

// inferred parse_size (inlined)
static int parse_size(const unsigned char* data, opus_int32 len, opus_int16* size) {
    if (len < 1) {
        *size = -1;
        return -1;
    } else if (data[0] < 252) {
        *size = data[0];
        return 1;
    } else if (len < 2) {
        *size = -1;
        return -1;
    } else {
        *size = 4 * data[1] + data[0];
        return 2;
    }
}

int fn_71009B2F40(const unsigned char* data, opus_int32 len, int self_delimited, unsigned char* out_toc,
                  const unsigned char* frames[48], opus_int16 size[48], int* payload_offset,
                  opus_int32* packet_offset) {
    int i, bytes;
    int count;
    int cbr;
    unsigned char ch, toc;
    int framesize;
    opus_int32 last_size;
    opus_int32 pad = 0;
    const unsigned char* data0 = data;

    if (size == NULL || len < 0) return OPUS_BAD_ARG;
    if (len == 0) return OPUS_INVALID_PACKET;

    framesize = fn_71009B2E90(data, 48000);

    cbr = 0;
    toc = *data++;
    len--;
    last_size = len;
    switch (toc & 0x3) {
    // One frame
    case 0:
        count = 1;
        break;
    // Two CBR frames
    case 1:
        count = 2;
        cbr = 1;
        if (!self_delimited) {
            if (len & 0x1) return OPUS_INVALID_PACKET;
            last_size = len / 2;
            // If last_size doesn't fit in size[0], we'll catch it later
            size[0] = (opus_int16)last_size;
        }
        break;
    // Two VBR frames
    case 2:
        count = 2;
        bytes = parse_size(data, len, size);
        len -= bytes;
        if (size[0] < 0 || size[0] > len) return OPUS_INVALID_PACKET;
        data += bytes;
        last_size = len - size[0];
        break;
    // Multiple CBR/VBR frames (from 0 to 120 ms)
    default:  // case 3:
        if (len < 1) return OPUS_INVALID_PACKET;
        // Number of frames encoded in bits 0 to 5
        ch = *data++;
        count = ch & 0x3F;
        if (count <= 0 || framesize * (opus_int32)count > 5760) return OPUS_INVALID_PACKET;
        len--;
        // Padding flag is bit 6
        if (ch & 0x40) {
            int p;
            do {
                int tmp;
                if (len <= 0) return OPUS_INVALID_PACKET;
                p = *data++;
                len--;
                tmp = p == 255 ? 254 : p;
                len -= tmp;
                pad += tmp;
            } while (p == 255);
        }
        if (len < 0) return OPUS_INVALID_PACKET;
        // VBR flag is bit 7
        cbr = !(ch & 0x80);
        if (!cbr) {
            // VBR case
            last_size = len;
            for (i = 0; i < count - 1; i++) {
                bytes = parse_size(data, len, size + i);
                len -= bytes;
                if (size[i] < 0 || size[i] > len) return OPUS_INVALID_PACKET;
                data += bytes;
                last_size -= bytes + size[i];
            }
            if (last_size < 0) return OPUS_INVALID_PACKET;
        } else if (!self_delimited) {
            // CBR case
            last_size = len / count;
            if (last_size * count != len) return OPUS_INVALID_PACKET;
            for (i = 0; i < count - 1; i++) size[i] = (opus_int16)last_size;
        }
        break;
    }
    // Self-delimited framing has an extra size for the last frame.
    if (self_delimited) {
        bytes = parse_size(data, len, size + count - 1);
        len -= bytes;
        if (size[count - 1] < 0 || size[count - 1] > len) return OPUS_INVALID_PACKET;
        data += bytes;
        // For CBR packets, apply the size to all the frames.
        if (cbr) {
            if (size[count - 1] * count > len) return OPUS_INVALID_PACKET;
            for (i = 0; i < count - 1; i++) size[i] = size[count - 1];
        } else if (bytes + size[count - 1] > last_size)
            return OPUS_INVALID_PACKET;
    } else {
        // Because it's not encoded explicitly, it's possible the size of the last packet (or all the packets, for
        // the CBR case) is larger than 1275. Reject them here.
        if (last_size > 1275) return OPUS_INVALID_PACKET;
        size[count - 1] = (opus_int16)last_size;
    }

    if (payload_offset) *payload_offset = (int)(data - data0);

    for (i = 0; i < count; i++) {
        if (frames) frames[i] = data;
        data += size[i];
    }

    if (packet_offset) *packet_offset = pad + (opus_int32)(data - data0);

    if (out_toc) *out_toc = toc;

    return count;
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

// inferred op_granpos_diff (inlined)
static int op_granpos_diff(ogg_int64_t* _delta, ogg_int64_t _gp_a, ogg_int64_t _gp_b) {
    int gp_a_negative;
    int gp_b_negative;
    gp_a_negative = OP_UNLIKELY(_gp_a < 0);
    gp_b_negative = OP_UNLIKELY(_gp_b < 0);
    if (OP_UNLIKELY(gp_a_negative ^ gp_b_negative)) {
        ogg_int64_t da;
        ogg_int64_t db;
        if (gp_a_negative) {
            // _gp_a has wrapped to a negative value but _gp_b hasn't: the difference should be positive.
            da = (OP_INT64_MIN - _gp_a) - 1;
            db = OP_INT64_MAX - _gp_b;
            if (OP_UNLIKELY(OP_INT64_MAX + da < db)) return OP_EINVAL;
            *_delta = db - da;
        } else {
            // _gp_b has wrapped to a negative value but _gp_a hasn't: the difference should be negative.
            da = _gp_a + OP_INT64_MIN;
            db = OP_INT64_MIN - _gp_b;
            if (OP_UNLIKELY(da < OP_INT64_MIN - db)) return OP_EINVAL;
            *_delta = da + db;
        }
    } else
        *_delta = _gp_a - _gp_b;
    return 0;
}

// inferred op_decode_clear (its opus_tags_clear call stays a call: info.c is another file of the original)
void fn_71009B3750(OggOpusFile* _of) {
    // We don't actually free the decoder. We might be able to re-use it for the next link.
    _of->op_count = 0;
    _of->od_buffer_size = 0;
    _of->prev_packet_gp = -1;
    _of->prev_page_offset = -1;
    if (!_of->seekable) fn_71009B8300(&_of->links[0].tags);
    _of->ready_state = OP_OPENED;
}

int fn_71009B37B0(OggOpusFile* _of, void* _stream, const OpusFileCallbacks* _cb, const unsigned char* _initial_data,
                  size_t _initial_bytes) {
    ogg_page og;
    ogg_page* pog;
    int seekable;
    int ret;
    memset(_of, 0, sizeof(*_of));
    if (OP_UNLIKELY(_initial_bytes > (size_t)LONG_MAX)) return OP_EFAULT;
    _of->end = -1;
    _of->stream = _stream;
    *&_of->callbacks = *_cb;
    // At a minimum, we need to be able to read data.
    if (OP_UNLIKELY(_of->callbacks.read == NULL)) return OP_EREAD;
    // Initialize the framing state.
    fn_7100994330(&_of->oy);
    // Perhaps some data was previously read into a buffer for testing against other stream types.
    if (_initial_bytes > 0) {
        char* buffer;
        buffer = fn_7100994390(&_of->oy, (long)_initial_bytes);
        memcpy(buffer, _initial_data, _initial_bytes * sizeof(*buffer));
        fn_7100994470(&_of->oy, (long)_initial_bytes);
    }
    // Can we seek?
    seekable = _cb->seek != NULL && (*_cb->seek)(_stream, 0, SEEK_CUR) != -1;
    // If seek is implemented, tell must also be implemented.
    if (seekable) {
        opus_int64 pos;
        if (OP_UNLIKELY(_of->callbacks.tell == NULL)) return OP_EINVAL;
        pos = (*_of->callbacks.tell)(_of->stream);
        // If the current position is not equal to the initial bytes consumed, absolute seeking will not work.
        if (OP_UNLIKELY(pos != (opus_int64)_initial_bytes)) return OP_EINVAL;
    }
    _of->seekable = seekable;
    // Don't seek yet. Set up a 'single' (current) logical bitstream entry for partial open.
    _of->links = (OggOpusLink*)fn_7100990970(sizeof(*_of->links));
    // The serialno gets filled in later by op_fetch_headers().
    if (OP_UNLIKELY(_of->links == NULL)) return OP_EFAULT;
    fn_7100994060(&_of->os, -1);
    pog = NULL;
    for (;;) {
        // Fetch all BOS pages, store the Opus header and all seen serial numbers, and load subsequent Opus setup
        // headers.
        ret = fn_71009B7420(_of, &_of->links[0].head, &_of->links[0].tags, &_of->serialnos, &_of->nserialnos,
                            &_of->cserialnos, pog);
        if (OP_UNLIKELY(ret < 0)) break;
        _of->nlinks = 1;
        _of->links[0].offset = 0;
        _of->links[0].data_offset = _of->offset;
        _of->links[0].pcm_end = -1;
        _of->links[0].serialno = _of->os.serialno;
        // Fetch the initial PCM offset.
        ret = fn_71009B7040(_of, _of->links, &og);
        if (seekable || OP_LIKELY(ret <= 0)) break;
        // This link was empty, but we already have the BOS page for the next one in og.
        // We can't seek, so start processing the next link right now.
        fn_71009B8300(&_of->links[0].tags);
        _of->nlinks = 0;
        if (!seekable) _of->cur_link++;
        pog = &og;
    }
    if (OP_LIKELY(ret >= 0)) _of->ready_state = OP_PARTOPEN;
    return ret;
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

// inferred op_get_link_from_serialno (its _of argument is promoted to nlinks and links)
static int fn_71009B7F60(const OggOpusFile* _of, int _cur_link, opus_int64 _page_offset, ogg_uint32_t _serialno) {
    const OggOpusLink* links;
    int nlinks;
    int li_lo;
    int li_hi;
    links = _of->links;
    nlinks = _of->nlinks;
    li_lo = 0;
    // Start off by guessing we're just a multiplexed page in the current link.
    li_hi = _cur_link + 1 < nlinks && _page_offset < links[_cur_link + 1].offset ? _cur_link + 1 : nlinks;
    do {
        if (_page_offset >= links[_cur_link].offset)
            li_lo = _cur_link;
        else
            li_hi = _cur_link;
        _cur_link = li_lo + (li_hi - li_lo >> 1);
    } while (li_hi - li_lo > 1);
    // We've identified the link that should contain this page. Make sure it's a page we care about.
    if (links[_cur_link].serialno != _serialno) return OP_FALSE;
    return _cur_link;
}

// inferred op_fetch_and_process_page. Not identical yet (0xAF8 bytes against 0xB04: the code is the same, but four cold
// blocks are placed elsewhere, among them the after-seek EOS block our build rotates to the loop top); kept because it
// is the only emitter of fn_71009B7F60, which is identical.
int fn_71009B4D00(OggOpusFile* _of, ogg_page* _og, opus_int64 _page_offset, int _spanp, int _ignore_holes) {
    OggOpusLink* links;
    ogg_uint32_t cur_serialno;
    int seekable;
    int cur_link;
    int ret;
    seekable = _of->seekable;
    links = _of->links;
    cur_link = seekable ? _of->cur_link : 0;
    cur_serialno = links[cur_link].serialno;
    // Handle one page.
    for (;;) {
        ogg_page og;
        // If we were given a page to use, use it.
        if (_og != NULL) {
            *&og = *_og;
            _og = NULL;
        }
        // Keep reading until we get a page with the correct serialno.
        else
            _page_offset = fn_71009B7800(_of, &og, _of->end);
        // EOF: Leave uninitialized.
        if (_page_offset < 0) return _page_offset < OP_FALSE ? (int)_page_offset : OP_EOF;
        if (OP_LIKELY(_of->ready_state >= OP_STREAMSET) && OP_UNLIKELY(cur_serialno != (ogg_uint32_t)fn_7100993F60(&og))) {
            // Two possibilities: 1) Another stream is multiplexed into this logical section, or
            if (!fn_7100993F40(&og)) continue;
            // 2) Our decoding just traversed a bitstream boundary.
            if (!_spanp) return OP_EOF;
            if (OP_LIKELY(_of->ready_state >= OP_INITSET)) fn_71009B3750(_of);
        }
        // Bitrate tracking: add the header's bytes here. The body bytes are counted when we consume the packets.
        else
            _of->bytes_tracked += og.header_len;
        // Do we need to load a new machine before submitting the page?
        if (OP_UNLIKELY(_of->ready_state < OP_STREAMSET)) {
            if (seekable) {
                ogg_uint32_t serialno;
                serialno = fn_7100993F60(&og);
                // Match the serialno to bitstream section.
                if (links[cur_link].serialno != serialno) {
                    // It wasn't a page from the current link. Is it from the next one?
                    if (OP_LIKELY(cur_link + 1 < _of->nlinks && links[cur_link + 1].serialno == serialno)) {
                        cur_link++;
                    } else {
                        int new_link;
                        new_link = fn_71009B7F60(_of, cur_link, _page_offset, serialno);
                        // Not a desired Opus bitstream section. Keep trying.
                        if (new_link < 0) continue;
                        cur_link = new_link;
                    }
                }
                cur_serialno = serialno;
                _of->cur_link = cur_link;
                fn_7100994D90(&_of->os, serialno);
                _of->ready_state = OP_STREAMSET;
                // If we're at the start of this link, initialize the granule position and pre-skip tracking.
                if (OP_LIKELY(_page_offset <= links[cur_link].data_offset)) {
                    _of->prev_packet_gp = links[cur_link].pcm_start;
                    _of->prev_page_offset = -1;
                    _of->cur_discard_count = links[cur_link].head.pre_skip;
                    // Ignore a hole at the start of a new link (this is common for streams joined in the middle) or
                    // after seeking.
                    _ignore_holes = 1;
                }
            } else {
                do {
                    // We're streaming. Fetch the two header packets, build the info struct.
                    ret = fn_71009B7420(_of, &links[0].head, &links[0].tags, NULL, NULL, NULL, &og);
                    if (OP_UNLIKELY(ret < 0)) return ret;
                    // op_find_initial_pcm_offset() will suppress any initial hole for us, so no need to set
                    // _ignore_holes.
                    ret = fn_71009B7040(_of, links, &og);
                    if (OP_UNLIKELY(ret < 0)) return ret;
                    _of->links[0].serialno = cur_serialno = _of->os.serialno;
                    _of->cur_link++;
                }
                // If the link was empty, keep going, because we already have the BOS page of the next one in og.
                while (OP_UNLIKELY(ret > 0));
                // If we didn't get any packets out of op_find_initial_pcm_offset(), keep going (this is possible if
                // end-trimming trimmed them all).
                if (_of->op_count <= 0) continue;
                // Otherwise, we're done.
                return fn_71009B7A00(_of);
            }
        }
        // The buffered page is the data we want, and we're ready for it. Add it to the stream state.
        if (OP_UNLIKELY(_of->ready_state == OP_STREAMSET)) {
            ret = fn_71009B7A00(_of);
            if (OP_UNLIKELY(ret < 0)) return ret;
        }
        // Extract all the packets from the current page.
        fn_7100994800(&_of->os, &og);
        if (_of->ready_state >= OP_INITSET) {
            opus_int32 total_duration;
            int durations[255];
            int op_count;
            int report_hole;
            report_hole = 0;
            total_duration = fn_71009B8000(_of, durations);
            if (OP_UNLIKELY(total_duration < 0)) {
                // libogg reported a hole (a gap in the page sequence numbers). Drain the packets from the page
                // anyway. If we don't, they'll still be there when we fetch the next page.
                total_duration = fn_71009B8000(_of, durations);
                if (!_ignore_holes) {
                    // Report the hole to the caller after we finish timestamping the packets.
                    report_hole = 1;
                    // We had lost or damaged pages, so reset our granule position tracking.
                    _of->prev_packet_gp = -1;
                }
            }
            op_count = _of->op_count;
            // If we found at least one audio data packet, compute per-packet granule positions for them.
            if (op_count > 0) {
                ogg_int64_t diff;
                ogg_int64_t prev_packet_gp;
                ogg_int64_t cur_packet_gp;
                ogg_int64_t cur_page_gp;
                int cur_page_eos;
                int pi;
                cur_page_gp = _of->op[op_count - 1].granulepos;
                cur_page_eos = _of->op[op_count - 1].e_o_s;
                prev_packet_gp = _of->prev_packet_gp;
                if (OP_UNLIKELY(prev_packet_gp == -1)) {
                    opus_int32 cur_discard_count;
                    // This is the first call after a raw seek. Try to reconstruct prev_packet_gp from scratch.
                    if (OP_UNLIKELY(cur_page_eos)) {
                        // If the first page we hit after our seek was the EOS page, and we didn't start from
                        // data_offset or before, we don't have enough information to do end-trimming.
                        _of->op_count = 0;
                        if (report_hole) return OP_HOLE;
                        continue;
                    }
                    // By default discard 80 ms of data after a seek, unless we seek into the pre-skip region.
                    cur_discard_count = 80 * 48;
                    cur_page_gp = _of->op[op_count - 1].granulepos;
                    // Try to initialize prev_packet_gp.
                    prev_packet_gp = links[cur_link].pcm_start;
                    if (OP_LIKELY(cur_page_gp != -1)) {
                        fn_71009B36B0(&prev_packet_gp, cur_page_gp, -total_duration);
                    }
                    if (OP_LIKELY(!op_granpos_diff(&diff, prev_packet_gp, links[cur_link].pcm_start))) {
                        opus_int32 pre_skip;
                        // If we start at the beginning of the pre-skip region, or we're at least 80 ms from the end
                        // of the pre-skip region, we discard to the end of the pre-skip region.
                        pre_skip = links[cur_link].head.pre_skip;
                        if (diff >= 0 && diff <= OP_MAX(0, pre_skip - 80 * 48)) {
                            cur_discard_count = pre_skip - (int)diff;
                        }
                    }
                    _of->cur_discard_count = cur_discard_count;
                }
                if (OP_UNLIKELY(cur_page_gp == -1)) {
                    // This page had completed packets but didn't have a valid granule position.
                    if (fn_71009B36B0(&cur_page_gp, prev_packet_gp, total_duration) < 0) {
                        // The timestamp for this page overflowed.
                        cur_page_gp = links[cur_link].pcm_end;
                    }
                }
                // If we hit the last page, handle end-trimming.
                if (OP_UNLIKELY(cur_page_eos) && OP_LIKELY(!op_granpos_diff(&diff, cur_page_gp, prev_packet_gp)) &&
                    OP_LIKELY(diff < total_duration)) {
                    cur_packet_gp = prev_packet_gp;
                    for (pi = 0; pi < op_count; pi++) {
                        // Check for overflow.
                        if (diff < 0 && OP_UNLIKELY(OP_INT64_MAX + diff < durations[pi])) {
                            diff = durations[pi] + 1;
                        } else
                            diff = durations[pi] - diff;
                        // If we have samples to trim...
                        if (diff > 0) {
                            // If we trimmed the entire packet, stop.
                            if (OP_UNLIKELY(diff > durations[pi])) break;
                            cur_packet_gp = cur_page_gp;
                            // Move the EOS flag to this packet, if necessary, so we'll trim the samples during decode.
                            _of->op[pi].e_o_s = 1;
                        } else {
                            // Update the granule position as normal.
                            fn_71009B36B0(&cur_packet_gp, cur_packet_gp, durations[pi]);
                        }
                        _of->op[pi].granulepos = cur_packet_gp;
                        op_granpos_diff(&diff, cur_page_gp, cur_packet_gp);
                    }
                } else {
                    // Propagate timestamps to earlier packets.
                    if (OP_UNLIKELY(fn_71009B36B0(&prev_packet_gp, cur_page_gp, -total_duration) < 0)) {
                        // The starting timestamp for the first packet on this page underflowed.
                        prev_packet_gp = 0;
                    }
                    for (pi = 0; pi < op_count; pi++) {
                        if (OP_UNLIKELY(fn_71009B36B0(&cur_packet_gp, cur_page_gp, -total_duration) < 0)) {
                            // The start timestamp for this packet underflowed.
                            cur_packet_gp = 0;
                        }
                        total_duration -= durations[pi];
                        fn_71009B36B0(&cur_packet_gp, cur_packet_gp, durations[pi]);
                        _of->op[pi].granulepos = cur_packet_gp;
                    }
                }
                _of->prev_packet_gp = prev_packet_gp;
                _of->prev_page_offset = _page_offset;
                _of->op_count = op_count = pi;
            }
            if (report_hole) return OP_HOLE;
            // If end-trimming didn't trim all the packets, we're done.
            if (op_count > 0) return 0;
        }
    }
}

int fn_71009B6D80(OggOpusFile* _of) {
    int nchannels_max;
    if (_of->seekable) {
        const OggOpusLink* links;
        int nlinks;
        int li;
        links = _of->links;
        nlinks = _of->nlinks;
        nchannels_max = 1;
        for (li = 0; li < nlinks; li++) {
            nchannels_max = OP_MAX(nchannels_max, links[li].head.channel_count);
        }
    } else
        nchannels_max = OPUS_CHANNEL_COUNT_MAX;
    _of->od_buffer = (op_sample*)fn_7100990970(sizeof(*_of->od_buffer) * nchannels_max * 120 * 48);
    if (_of->od_buffer == NULL) return OP_EFAULT;
    return 0;
}

OggOpusFile* fn_71009B6ED0(void* _stream, const OpusFileCallbacks* _cb, const unsigned char* _initial_data,
                           size_t _initial_bytes, int* _error) {
    OggOpusFile* of;
    int ret;
    of = (OggOpusFile*)fn_7100990970(sizeof(*of));
    ret = OP_EFAULT;
    if (OP_LIKELY(of != NULL)) {
        ret = fn_71009B37B0(of, _stream, _cb, _initial_data, _initial_bytes);
        if (OP_LIKELY(ret >= 0)) {
            if (_error != NULL) *_error = 0;
            ret = fn_71009B3BE0(of);
            if (_error != NULL) *_error = ret;
            return of;
        }
    }
    if (_error != NULL) *_error = ret;
    // A read error keeps the reader for fn_71009B6FA0 to finish the open later.
    if (of != NULL && ret != OP_EREAD) {
        // Don't auto-close the stream on failure.
        of->callbacks.close = NULL;
        fn_71009B3A20(of);
        fn_7100990990(of);
        of = NULL;
    }
    return of;
}

int fn_71009B6FA0(OggOpusFile* _of) {
    ogg_page og;
    int ret;
    ret = fn_71009B7040(_of, _of->links, &og);
    if (ret == 0) {
        _of->ready_state = OP_PARTOPEN;
        ret = fn_71009B3BE0(_of);
    }
    if (ret != OP_EREAD && ret != 0) {
        fn_71009B3A20(_of);
        fn_7100990990(_of);
    }
    return ret;
}

// inferred op_position (inlined)
static opus_int64 op_position(const OggOpusFile* _of) {
    // The current position indicator is _not_ simply offset.
    return _of->offset + _of->oy.fill - _of->oy.returned;
}

// inferred op_get_data (inlined)
static int op_get_data(OggOpusFile* _of, int _nbytes) {
    unsigned char* buffer;
    int nbytes;
    buffer = (unsigned char*)fn_7100994390(&_of->oy, _nbytes);
    if (buffer == NULL) return OP_EFAULT;
    nbytes = (int)(*_of->callbacks.read)(_of->stream, buffer, _nbytes);
    if (OP_LIKELY(nbytes > 0)) fn_7100994470(&_of->oy, nbytes);
    return nbytes;
}

opus_int64 fn_71009B7800(OggOpusFile* _of, ogg_page* _og, opus_int64 _boundary) {
    while (_boundary <= 0 || _of->offset < _boundary) {
        int more;
        more = fn_71009944A0(&_of->oy, _og);
        // Skipped (-more) bytes.
        if (OP_UNLIKELY(more < 0))
            _of->offset -= more;
        else if (more == 0) {
            int read_nbytes;
            int ret;
            // Send more paramedics.
            if (!_boundary) return OP_FALSE;
            if (_boundary < 0)
                read_nbytes = OP_READ_SIZE;
            else {
                opus_int64 position;
                position = op_position(_of);
                if (position >= _boundary) return OP_FALSE;
                read_nbytes = (int)OP_MIN(_boundary - position, OP_READ_SIZE);
            }
            ret = op_get_data(_of, read_nbytes);
            if (OP_UNLIKELY(ret < 0)) return OP_EREAD;
            if (OP_UNLIKELY(ret == 0)) {
                // Only fail cleanly on EOF if we didn't have a known boundary.
                return OP_UNLIKELY(_boundary < 0) ? OP_FALSE : OP_EBADLINK;
            }
        } else {
            // Got a page: return the page start offset and advance the internal offset past the page end.
            opus_int64 page_offset;
            page_offset = _of->offset;
            _of->offset += more;
            return page_offset;
        }
    }
    return OP_FALSE;
}

// inferred op_lookup_serialno (inlined)
static int op_lookup_serialno(ogg_uint32_t _s, const ogg_uint32_t* _serialnos, int _nserialnos) {
    int i;
    for (i = 0; i < _nserialnos && _serialnos[i] != _s; i++);
    return i < _nserialnos;
}

// inferred op_lookup_page_serialno (inlined)
static int op_lookup_page_serialno(const ogg_page* _og, const ogg_uint32_t* _serialnos, int _nserialnos) {
    return op_lookup_serialno(fn_7100993F60(_og), _serialnos, _nserialnos);
}

// inferred op_add_serialno (inlined)
static int op_add_serialno(const ogg_page* _og, ogg_uint32_t** _serialnos, int* _nserialnos, int* _cserialnos) {
    ogg_uint32_t* serialnos;
    int nserialnos;
    int cserialnos;
    ogg_uint32_t s;
    s = fn_7100993F60(_og);
    serialnos = *_serialnos;
    nserialnos = *_nserialnos;
    cserialnos = *_cserialnos;
    if (OP_UNLIKELY(nserialnos >= cserialnos)) {
        if (OP_UNLIKELY(cserialnos > (INT_MAX / (int)sizeof(*serialnos) - 1) >> 1)) {
            return OP_EFAULT;
        }
        cserialnos = 2 * cserialnos + 1;
        serialnos = (ogg_uint32_t*)fn_7100990980(serialnos, sizeof(*serialnos) * cserialnos);
        if (OP_UNLIKELY(serialnos == NULL)) return OP_EFAULT;
    }
    serialnos[nserialnos++] = s;
    *_serialnos = serialnos;
    *_nserialnos = nserialnos;
    *_cserialnos = cserialnos;
    return 0;
}

// inferred op_fetch_headers_impl (inlined into op_fetch_headers)
static int op_fetch_headers_impl(OggOpusFile* _of, OpusHead* _head, OpusTags* _tags, ogg_uint32_t** _serialnos,
                                 int* _nserialnos, int* _cserialnos, ogg_page* _og) {
    ogg_packet op;
    int ret;
    if (_serialnos != NULL) *_nserialnos = 0;
    // Extract the serialnos of all BOS pages plus the first set of Opus headers we see in the link.
    while (fn_7100993F40(_og)) {
        if (_serialnos != NULL) {
            if (OP_UNLIKELY(op_lookup_page_serialno(_og, *_serialnos, *_nserialnos))) {
                // A dupe serialnumber in an initial header packet set==invalid stream.
                return OP_EBADHEADER;
            }
            ret = op_add_serialno(_og, _serialnos, _nserialnos, _cserialnos);
            if (OP_UNLIKELY(ret < 0)) return ret;
        }
        if (_of->ready_state < OP_STREAMSET) {
            // We don't have an Opus stream in this link yet, so begin prospective stream setup.
            fn_7100994D90(&_of->os, fn_7100993F60(_og));
            fn_7100994800(&_of->os, _og);
            if (OP_LIKELY(fn_7100994DE0(&_of->os, &op) > 0)) {
                ret = fn_71009B8110(_head, op.packet, op.bytes);
                // Found a valid Opus header. Continue setup.
                if (OP_LIKELY(ret >= 0)) _of->ready_state = OP_STREAMSET;
                // If it's just a stream type we don't recognize, ignore it. Everything else is fatal.
                else if (ret != OP_ENOTFORMAT)
                    return ret;
            }
        }
        // Get the next page.
        if (OP_UNLIKELY(fn_71009B7800(_of, _og, OP_ADV_OFFSET(_of->offset, OP_CHUNK_SIZE)) < 0)) {
            return _of->ready_state < OP_STREAMSET ? OP_ENOTFORMAT : OP_EBADHEADER;
        }
    }
    if (OP_UNLIKELY(_of->ready_state != OP_STREAMSET)) return OP_ENOTFORMAT;
    // If the first non-header page belonged to our Opus stream, submit it.
    if (_of->os.serialno == fn_7100993F60(_og)) fn_7100994800(&_of->os, _og);
    // Loop getting packets.
    for (;;) {
        switch (fn_7100994DE0(&_of->os, &op)) {
        case 0: {
            // Loop getting pages.
            for (;;) {
                if (OP_UNLIKELY(fn_71009B7800(_of, _og, OP_ADV_OFFSET(_of->offset, OP_CHUNK_SIZE)) < 0)) {
                    return OP_EBADHEADER;
                }
                // If this page belongs to the correct stream, go parse it.
                if (_of->os.serialno == fn_7100993F60(_og)) {
                    fn_7100994800(&_of->os, _og);
                    break;
                }
                // If the link ends before we see the Opus comment header, abort.
                if (OP_UNLIKELY(fn_7100993F40(_og))) return OP_EBADHEADER;
                // Otherwise, keep looking.
            }
        } break;
        // We shouldn't get a hole in the headers!
        case -1:
            return OP_EBADHEADER;
        default: {
            // Got a packet. It should be the comment header.
            ret = fn_71009B83A0(_tags, op.packet, op.bytes);
            if (OP_UNLIKELY(ret < 0)) return ret;
            // Make sure the page terminated at the end of the comment header.
            ret = fn_7100994DE0(&_of->os, &op);
            if (OP_UNLIKELY(ret != 0) || OP_UNLIKELY(_og->header[_og->header_len - 1] == 255)) {
                // If we fail, the caller assumes our tags are uninitialized.
                fn_71009B8300(_tags);
                return OP_EBADHEADER;
            }
            return 0;
        }
        }
    }
}

int fn_71009B7420(OggOpusFile* _of, OpusHead* _head, OpusTags* _tags, ogg_uint32_t** _serialnos, int* _nserialnos,
                  int* _cserialnos, ogg_page* _og) {
    ogg_page og;
    int ret;
    if (!_og) {
        if (OP_UNLIKELY(fn_71009B7800(_of, &og, OP_ADV_OFFSET(_of->offset, OP_CHUNK_SIZE)) < 0)) {
            return OP_ENOTFORMAT;
        }
        _og = &og;
    }
    _of->ready_state = OP_OPENED;
    ret = op_fetch_headers_impl(_of, _head, _tags, _serialnos, _nserialnos, _cserialnos, _og);
    // Revert back from OP_STREAMSET to OP_OPENED on failure, to prevent double-free of the tags in an unseekable
    // stream.
    if (OP_UNLIKELY(ret < 0)) _of->ready_state = OP_OPENED;
    return ret;
}

int fn_71009B7A00(OggOpusFile* _of) {
    const OpusHead* head;
    int li;
    int stream_count;
    int coupled_count;
    int channel_count;
    if (_of->ready_state > OP_STREAMSET) return 0;
    if (OP_UNLIKELY(_of->ready_state < OP_STREAMSET)) return OP_EFAULT;
    li = _of->seekable ? _of->cur_link : 0;
    head = &_of->links[li].head;
    stream_count = head->stream_count;
    coupled_count = head->coupled_count;
    channel_count = head->channel_count;
    // Check to see if the current decoder is compatible with the current link.
    if (_of->od != NULL && _of->od_stream_count == stream_count && _of->od_coupled_count == coupled_count &&
        _of->od_channel_count == channel_count &&
        memcmp(_of->od_mapping, head->mapping, sizeof(*head->mapping) * channel_count) == 0) {
        fn_7100995710(_of->od, OPUS_RESET_STATE);
    } else {
        int err;
        fn_7100995E10(_of->od);
        _of->od = fn_7100995180(48000, channel_count, stream_count, coupled_count, head->mapping, &err);
        if (_of->od == NULL) return OP_EFAULT;
        _of->od_stream_count = stream_count;
        _of->od_coupled_count = coupled_count;
        _of->od_channel_count = channel_count;
        memcpy(_of->od_mapping, head->mapping, sizeof(*head->mapping) * channel_count);
    }
    _of->ready_state = OP_INITSET;
    _of->bytes_tracked = 0;
    _of->samples_tracked = 0;
    fn_71009B69C0(_of);
    return 0;
}

// opusfile: info.c

// inferred op_parse_uint32le (inlined)
static opus_uint32 op_parse_uint32le(const unsigned char* _data) {
    return _data[0] | (opus_uint32)_data[1] << 8 | (opus_uint32)_data[2] << 16 | (opus_uint32)_data[3] << 24;
}

// inferred op_strdup_with_len (inlined)
static char* op_strdup_with_len(const char* _s, size_t _len) {
    size_t size;
    char* ret;
    size = sizeof(*ret) * (_len + 1);
    if (OP_UNLIKELY(size < _len)) return NULL;
    ret = (char*)fn_7100990970(size);
    if (OP_LIKELY(ret != NULL)) {
        ret = (char*)memcpy(ret, _s, sizeof(*ret) * _len);
        ret[_len] = '\0';
    }
    return ret;
}

int fn_71009B8590(OpusTags* _tags, const unsigned char* _data, size_t _len) {
    opus_uint32 count;
    size_t len;
    int ncomments;
    int ci;
    len = _len;
    if (len < 8) return OP_ENOTFORMAT;
    if (memcmp(_data, "OpusTags", 8) != 0) return OP_ENOTFORMAT;
    if (len < 16) return OP_EBADHEADER;
    _data += 8;
    len -= 8;
    count = op_parse_uint32le(_data);
    _data += 4;
    len -= 4;
    if (count > len) return OP_EBADHEADER;
    if (_tags != NULL) {
        _tags->vendor = op_strdup_with_len((char*)_data, count);
        if (_tags->vendor == NULL) return OP_EFAULT;
    }
    _data += count;
    len -= count;
    if (len < 4) return OP_EBADHEADER;
    count = op_parse_uint32le(_data);
    _data += 4;
    len -= 4;
    // Check to make sure there's minimally sufficient data left in the packet.
    if (count > len >> 2) return OP_EBADHEADER;
    // Check for overflow (the API limits this to an int).
    if (count > (opus_uint32)INT_MAX - 1) return OP_EFAULT;
    if (_tags != NULL) {
        int ret;
        ret = fn_71009B87D0(_tags, count);
        if (ret < 0) return ret;
    }
    ncomments = (int)count;
    for (ci = 0; ci < ncomments; ci++) {
        // Check to make sure there's minimally sufficient data left in the packet.
        if ((size_t)(ncomments - ci) > len >> 2) return OP_EBADHEADER;
        count = op_parse_uint32le(_data);
        _data += 4;
        len -= 4;
        if (count > len) return OP_EBADHEADER;
        // Check for overflow (the API limits this to an int).
        if (count > (opus_uint32)INT_MAX) return OP_EFAULT;
        if (_tags != NULL) {
            _tags->user_comments[ci] = op_strdup_with_len((char*)_data, count);
            if (_tags->user_comments[ci] == NULL) return OP_EFAULT;
            _tags->comment_lengths[ci] = (int)count;
            _tags->comments = ci + 1;
            // Needed by opus_tags_clear() if we fail before parsing the (optional) binary metadata.
            _tags->user_comments[ci + 1] = NULL;
        }
        _data += count;
        len -= count;
    }
    if (len > 0 && (_data[0] & 1)) {
        if (len > (opus_uint32)INT_MAX) return OP_EFAULT;
        if (_tags != NULL) {
            _tags->user_comments[ncomments] = (char*)fn_7100990970(len);
            if (OP_UNLIKELY(_tags->user_comments[ncomments] == NULL)) return OP_EFAULT;
            memcpy(_tags->user_comments[ncomments], _data, len);
            _tags->comment_lengths[ncomments] = (int)len;
        }
    }
    return 0;
}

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
