#ifndef NN_MOVIE_H
#define NN_MOVIE_H

// NintendoSDK's nn::movie library (Switch 2 SDK, imported): only what the game's movie player reaches. Return types
// are not known (the callers ignore them).

namespace nn { namespace os { struct SystemEventType; } }
namespace nn { class TimeSpan; }

namespace nn { namespace movie {

void Initialize();
void Finalize();

// a media buffer (the audio handler frees its storage and then the buffer itself through its allocator)
class Buffer {
public:
    Buffer();
    void SetBuffer(void* base, unsigned long capacity, unsigned long size);
    void GetBuffer(void** base, unsigned long* capacity, unsigned long* size) const;
};

// a track's codec (the movie player keeps one per side; -1 = none). Values are the SDK's.
enum MediaMimeType {};

// how SeekTo picks the sample (the movie player passes 0). Values are the SDK's.
enum SeekMode {};

// a key/value property list (0x608 bytes; the movie player allocates one per track)
class MediaProperty {
public:
    MediaProperty();
    bool SetInt32(const char* key, int value);
    bool GetInt32(int* value, const char* key) const;
    bool GetInt64(long* value, const char* key) const;
    bool GetSize(unsigned long* value, const char* key) const;
    bool GetString(char* value, int size, const char* key) const;

private:
    // the SDK's storage: 0x608 bytes (the movie player allocates that much per track and keeps its frame
    // requirements in one on the stack)
    alignas(8) unsigned char pad_0[0x608];
};

class MediaExtractor {
public:
    MediaExtractor();
    ~MediaExtractor();
    int Initialize(void* buffer, unsigned long size, unsigned long cacheSize);
    void Finalize();
    int SetUriMedia(const char* uri, int length);
    int GetTrackCount(int* count);
    int GetTrackProperties(MediaProperty* property, int track);
    int GetTrackMimeType(MediaMimeType* mimeType, int track);
    int SelectTrack(int track);
    int GetTrackConfigurationSize(unsigned long* size, int track);
    int GetTrackConfiguration(void* buffer, unsigned long size, int track);
    int GetSampleAvailableEvent(nn::os::SystemEventType** event, int track);
    int Start();
    int SeekTo(nn::TimeSpan time, SeekMode mode);
};

}}  // namespace nn::movie

#endif
