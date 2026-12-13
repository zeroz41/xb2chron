#ifndef NN_CODEC_H
#define NN_CODEC_H

#include "nn/os.h"  // TimeSpan, SystemEventType, Result

// NintendoSDK's nn::codec, as far as the module imports it. The size is the one ssd::StreamController's layout
// shows (its next field follows 0x30 bytes later).
namespace nn { namespace codec {

class OpusDecoder {
public:
    OpusDecoder();
    ~OpusDecoder();

    unsigned long GetWorkBufferSize(int sampleRate, int channelCount) const;
    int Initialize(int sampleRate, int channelCount, void* workBuffer, unsigned long workBufferSize);
    int DecodeInterleaved(unsigned long* outSize, int* outSampleCount, short* outBuffer, unsigned long outBufferSize,
                          const void* inBuffer, unsigned long inBufferSize);

    unsigned char storage_[0x30];
};

// The hardware Opus decoder API (C style). Sizes from the Wwise hardware Opus pool (unit_7100AD1A60.h): a manager
// takes 0x18 bytes, a decoder 0x30. A manager's first word is non-null once initialized (the pool tests it).
struct HardwareOpusDecoderManagerType {
    void* _handle;  // (the name is not the SDK's)
    unsigned char _pad_8[0x10];
};
struct HardwareOpusDecoderType {
    unsigned char _storage[0x30];
};

unsigned long GetHardwareOpusDecoderManagerWorkBufferSize(int sampleRate, int channelCount, TimeSpan frameDuration,
                                                          int decoderCount, int ioBufferCount);
Result InitializeHardwareOpusDecoderManager(HardwareOpusDecoderManagerType* manager, os::SystemEventType* event,
                                            int sampleRate, int channelCount, TimeSpan frameDuration,
                                            int decoderCount, int ioBufferCount, void* workBuffer,
                                            unsigned long workBufferSize);
void FinalizeHardwareOpusDecoderManager(HardwareOpusDecoderManagerType* manager);
int GetHardwareOpusDecoderManagerFreeIoBufferCount(const HardwareOpusDecoderManagerType* manager);
void ExecuteHardwareOpusDecoderDecoding(HardwareOpusDecoderManagerType* manager);

Result InitializeHardwareOpusDecoder(HardwareOpusDecoderType* decoder, int sampleRate, int channelCount,
                                     TimeSpan frameDuration, HardwareOpusDecoderManagerType* manager);
void FinalizeHardwareOpusDecoder(HardwareOpusDecoderType* decoder);
void ResetHardwareOpusDecoder(HardwareOpusDecoderType* decoder);
int GetHardwareOpusDecoderWaitingDecodeRequestCount(const HardwareOpusDecoderType* decoder);
int GetHardwareOpusDecoderExecutingDecodeRequestCount(const HardwareOpusDecoderType* decoder);
int GetHardwareOpusDecoderCompletedDecodeRequestCount(const HardwareOpusDecoderType* decoder);
Result DequeuePcmInterleavedDataFromHardwareOpusDecoder(HardwareOpusDecoderType* decoder, int* outSampleCount,
                                                       short* outBuffer, unsigned long outBufferSize);

}}  // namespace nn::codec

#endif
