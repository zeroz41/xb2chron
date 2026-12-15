// libopus 1.3 (C code): the end of the CELT layer (celt/*.c), then src/opus.c and src/opus_multistream.c, then
// opusfile 0.12's opusfile.c and info.c. The function names are placeholders (stripped); the libraries' names are given
// in opus/celt.h, opus/opus.h and opus/opusfile.h as inferred names. The unit spans several of the libraries' files:
// the bodies whose callees live in another of those files (op_clear, op_decode_clear, op_update_gain,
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
