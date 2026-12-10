#ifndef CLASSES_MOVIE_VIDEOHANDLER_H
#define CLASSES_MOVIE_VIDEOHANDLER_H

#include <atomic>

// The Switch 2 movie player's video side (unit 0x7100721A80; its thread is named "RenderThread"). Role name, chosen
// to pair with AudioHandler; no symbol or string names the class. Only what the movie player (MoviePlayer, unit
// 0x7100719F30) reaches is declared; function names are placeholders, fields are named by role.
class VideoHandler {
public:
    void fn_7100721C60();  // the player's Finalize calls it before movie::VideoDecoder::Finalize
    void fn_7100721FB0();  // the player calls it when it stops (as AudioHandler::fn_710071A620)
    bool fn_7100721FF0();  // whether all frames up to the limit are out (as AudioHandler::fn_710071A650)
    int fn_7100722100();
    int fn_7100722160();  // pauses (as AudioHandler::fn_710071A7C0)
    int fn_7100722260();  // resumes (as AudioHandler::fn_710071A8C0)
    int fn_7100722450(void** out);  // *out = the value at 0x288 (as AudioHandler::fn_710071AAB0)

    unsigned char pad_0[0x341];
    signed char m_frameIndex;             // 0x341: which of the two frames is current
    bool m_stateFlag;                           // 0x342
    std::atomic<bool> m_atomicFlag;              // 0x343
    unsigned char pad_344[0x4];
    void* m_frames[2];                    // 0x348
    bool m_frameFlags[2];                 // 0x358
};

#endif
