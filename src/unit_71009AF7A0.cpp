// libopus 1.3 (C code): the end of the CELT layer (celt/*.c), then src/opus.c and src/opus_multistream.c, then
// opusfile's code. The function names are placeholders (stripped); libopus's names are given in opus/opus.h as
// inferred names.
#include <math.h>
#include "opus/opus.h"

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
