#ifndef NN_MOVIE_H
#define NN_MOVIE_H

// NintendoSDK's nn::movie library (Switch 2 SDK, imported): only what the game's movie player reaches. Return types
// are not known (the callers ignore them).

namespace nn { namespace movie {

void Initialize();
void Finalize();

// a media buffer (the audio handler frees its storage and then the buffer itself through its allocator)
class Buffer {
public:
    void GetBuffer(void** base, unsigned long* capacity, unsigned long* size) const;
};

class MediaExtractor {
public:
    void Finalize();
};

}}  // namespace nn::movie

#endif
