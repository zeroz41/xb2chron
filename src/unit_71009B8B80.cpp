// The head of this unit's range is opusfile 0.12's internal.c (op_strncasecmp) and stream.c's memory stream (C code
// the Opus decoder links after unit_71009AF7A0's opusfile.c and info.c); split lead: they belong to their own unit.
// Then the AkParametricEQFX registration (id 105; its factory reads
// "D:/wwise/SDK/source/SoundEngine/Plugins/Effects/AkParametricEQ/AkParametricEQFX.cpp"). The SDK places it in
// AkParametricEQFX.cpp; the current split puts the start of this unit's range on it.
#include <stddef.h>
#include "opus/opusfile.h"
#include "AK/SoundEngine/Common/IAkPlugin.h"

// internal.c

// inferred op_strncasecmp
int fn_71009B8B80(const char* _a, const char* _b, int _n) {
    int i;
    for (i = 0; i < _n; i++) {
        int a;
        int b;
        int d;
        a = _a[i];
        b = _b[i];
        if (a >= 'a' && a <= 'z') a -= 'a' - 'A';
        if (b >= 'a' && b <= 'z') b -= 'a' - 'A';
        d = a - b;
        if (d) return d;
    }
    return 0;
}

// stream.c

// opus/opusfile.h supplies SEEK_SET and SEEK_CUR (the SDK's stdio.h has none); stream.c also seeks from the end.
#ifndef SEEK_END
#define SEEK_END 2
#endif

#define OP_MEM_SIZE_MAX (~(size_t)0 >> 1)
#define OP_MEM_DIFF_MAX ((ptrdiff_t)OP_MEM_SIZE_MAX)

// op_mem_read (fn_71009B8C40) is not written: the original keeps its frame around the early returns (wip).

// inferred op_mem_seek (SEEK_END subtracts the offset, as opusfile's does)
int fn_71009B8CD0(void* _stream, opus_int64 _offset, int _whence) {
    OpusMemStream* stream;
    ptrdiff_t pos;
    stream = (OpusMemStream*)_stream;
    pos = stream->pos;
    switch (_whence) {
    case SEEK_SET: {
        if (_offset < 0 || _offset > OP_MEM_DIFF_MAX) return -1;
        pos = (ptrdiff_t)_offset;
    } break;
    case SEEK_CUR: {
        if (_offset < -pos || _offset > OP_MEM_DIFF_MAX - pos) return -1;
        pos = (ptrdiff_t)(pos + _offset);
    } break;
    case SEEK_END: {
        ptrdiff_t size;
        size = stream->size;
        if (_offset > size || _offset < size - OP_MEM_DIFF_MAX) return -1;
        pos = (ptrdiff_t)(size - _offset);
    } break;
    default:
        return -1;
    }
    stream->pos = pos;
    return 0;
}

// inferred op_mem_tell
opus_int64 fn_71009B8D50(void* _stream) {
    OpusMemStream* stream;
    stream = (OpusMemStream*)_stream;
    return stream->pos;
}

// inferred op_mem_close
int fn_71009B8D60(void* _stream) {
    fn_7100990990(_stream);
    return 0;
}

// inferred OP_MEM_CALLBACKS (lbl_7100E572F8)
static const OpusFileCallbacks OP_MEM_CALLBACKS = {fn_71009B8C40, fn_71009B8CD0, fn_71009B8D50, fn_71009B8D60};

// inferred op_mem_stream_create
void* fn_71009B8BD0(OpusFileCallbacks* _cb, const unsigned char* _data, size_t _size) {
    OpusMemStream* stream;
    if (_size > OP_MEM_SIZE_MAX) return NULL;
    stream = (OpusMemStream*)fn_7100990970(sizeof(*stream));
    if (stream != NULL) {
        *_cb = *&OP_MEM_CALLBACKS;
        stream->data = _data;
        stream->size = _size;
        stream->pos = 0;
    }
    return stream;
}

AK_IMPLEMENT_PLUGIN_FACTORY(AkParametricEQFX, AkPluginTypeEffect, AKCOMPANYID_AUDIOKINETIC, 105)
