#ifndef NN_AUDIO_H
#define NN_AUDIO_H

#include "nn/os.h"
#include "nn/diag.h"
#include "nn/result.h"
#include "nn/util.h"

// NintendoSDK 3.5.0's nn::audio, as far as the module imports it. Sizes are the ones ssd::SystemCorePlatform's
// layout shows.
namespace nn { namespace audio {

struct AudioRendererParameter {
    int sampleRate;
    int sampleCount;
    int mixBufferCount;
    int subMixCount;
    int voiceCount;
    int sinkCount;
    int effectCount;
    int performanceFrameCount;
    bool isVoiceDropEnabled;
    int splitterCount;
    int splitterSendChannelCount;
    int renderingDevice;
    int executionMode;
    unsigned int _magic;
};

struct AudioRendererHandle {
    void* _handle;
    void* _context;
};

// 0x70 bytes: ssd::SystemCorePlatform's at 0x168 is followed by its handle at 0x1D8
struct AudioRendererConfig {
    void* pad_0[0xE];
};

struct FinalMixType {
    void* _pMixInfo;
};
struct MemoryPoolType {
    // the pool's state (GetMemoryPoolState; fw::SoundPoolMemory compares it with 3) (values not declared here)
    enum State : int;
    void* _pMemoryPoolInfo;
};
struct DeviceSinkType {
    void* _pSinkInfo;
};
struct DelayType {
    void* _pEffectInfo;
};
struct I3dl2ReverbType {
    void* _pEffectInfo;
};
struct BufferMixerType {
    void* _pEffectInfo;
};
struct AudioDeviceName {
    char name[0x100];
};

void InitializeAudioRendererParameter(AudioRendererParameter* parameter);
bool IsValidAudioRendererParameter(const AudioRendererParameter& parameter);
unsigned long GetAudioRendererWorkBufferSize(const AudioRendererParameter& parameter);
unsigned long GetAudioRendererConfigWorkBufferSize(const AudioRendererParameter& parameter);
Result OpenAudioRenderer(AudioRendererHandle* handle, os::SystemEvent* systemEvent,
                         const AudioRendererParameter& parameter, void* workBuffer, unsigned long workBufferSize);
void CloseAudioRenderer(AudioRendererHandle handle);
Result StartAudioRenderer(AudioRendererHandle handle);
void StopAudioRenderer(AudioRendererHandle handle);
Result RequestUpdateAudioRenderer(AudioRendererHandle handle, const AudioRendererConfig* config);
void InitializeAudioRendererConfig(AudioRendererConfig* config, const AudioRendererParameter& parameter,
                                   void* buffer, unsigned long size);
bool AcquireFinalMix(AudioRendererConfig* config, FinalMixType* finalMix, int bufferCount);
bool AcquireMemoryPool(AudioRendererConfig* config, MemoryPoolType* pool, void* address, unsigned long size);
bool RequestAttachMemoryPool(MemoryPoolType* pool);
// fw::SoundPoolMemory's detach and release
bool RequestDetachMemoryPool(MemoryPoolType* pool);
MemoryPoolType::State GetMemoryPoolState(const MemoryPoolType* pool);
void ReleaseMemoryPool(AudioRendererConfig* config, MemoryPoolType* pool);
Result AddDeviceSink(AudioRendererConfig* config, DeviceSinkType* sink, FinalMixType* finalMix,
                     const signed char* input, int inputCount, const char* name);
int ListAudioDeviceName(AudioDeviceName* names, int count);
// The active output device (Wwise's platform output object, unit_7100ACD620: fn_7100AD0370, fn_7100AD04E0,
// fn_7100AD06A0, fn_7100AD07B0)
Result AcquireAudioDeviceNotificationForOutput(os::SystemEvent* systemEvent);
void GetActiveAudioDeviceName(AudioDeviceName* name);
void GetActiveAudioOutputDeviceName(AudioDeviceName* name);
int GetActiveAudioDeviceChannelCountForOutput();

// effects (ssd::SystemCorePlatform's InitDelayEffect / InitI3dl2ReverbEffect / QuitEffect / DeleteEffect)
unsigned long GetRequiredBufferSizeForDelay(TimeSpan delayTimeMax, int sampleRate, int channelCount);
Result AddDelay(AudioRendererConfig* config, DelayType* delay, void* buffer, unsigned long bufferSize,
                FinalMixType* finalMix, TimeSpan delayTimeMax, int channelCount);
void* RemoveDelay(AudioRendererConfig* config, DelayType* delay, FinalMixType* finalMix);
bool IsDelayRemovable(const DelayType* delay);
void SetDelayInputOutput(DelayType* delay, const signed char* input, const signed char* output, int count);
void SetDelayTime(DelayType* delay, TimeSpan time);
void SetDelayChannelSpread(DelayType* delay, float channelSpread);
void SetDelayDryGain(DelayType* delay, float dryGain);
void SetDelayFeedbackGain(DelayType* delay, float feedbackGain);
void SetDelayInGain(DelayType* delay, float inGain);
void SetDelayLowPassAmount(DelayType* delay, float lowPassAmount);
void SetDelayEnabled(DelayType* delay, bool enabled);

unsigned long GetRequiredBufferSizeForI3dl2Reverb(int sampleRate, int channelCount);
Result AddI3dl2Reverb(AudioRendererConfig* config, I3dl2ReverbType* reverb, void* buffer, unsigned long bufferSize,
                      FinalMixType* finalMix, int channelCount);
void* RemoveI3dl2Reverb(AudioRendererConfig* config, I3dl2ReverbType* reverb, FinalMixType* finalMix);
bool IsI3dl2ReverbRemovable(const I3dl2ReverbType* reverb);
void SetI3dl2ReverbInputOutput(I3dl2ReverbType* reverb, const signed char* input, const signed char* output,
                               int count);
void SetI3dl2ReverbRoomGain(I3dl2ReverbType* reverb, float gain);
void SetI3dl2ReverbRoomHfGain(I3dl2ReverbType* reverb, float gain);
void SetI3dl2ReverbLateReverbDecayTime(I3dl2ReverbType* reverb, TimeSpan time);
void SetI3dl2ReverbLateReverbHfDecayRatio(I3dl2ReverbType* reverb, float ratio);
void SetI3dl2ReverbReflectionsGain(I3dl2ReverbType* reverb, float gain);
void SetI3dl2ReverbReflectionDelayTime(I3dl2ReverbType* reverb, TimeSpan time);
void SetI3dl2ReverbReverbGain(I3dl2ReverbType* reverb, float gain);
void SetI3dl2ReverbLateReverbDelayTime(I3dl2ReverbType* reverb, TimeSpan time);
void SetI3dl2ReverbLateReverbDiffusion(I3dl2ReverbType* reverb, float diffusion);
void SetI3dl2ReverbLateReverbDensity(I3dl2ReverbType* reverb, float density);
void SetI3dl2ReverbHfReference(I3dl2ReverbType* reverb, float hfReference);
void SetI3dl2ReverbDryGain(I3dl2ReverbType* reverb, float gain);
void SetI3dl2ReverbEnabled(I3dl2ReverbType* reverb, bool enabled);

Result AddBufferMixer(AudioRendererConfig* config, BufferMixerType* mixer, FinalMixType* finalMix);
void RemoveBufferMixer(AudioRendererConfig* config, BufferMixerType* mixer, FinalMixType* finalMix);
bool IsBufferMixerRemovable(const BufferMixerType* mixer);
void SetBufferMixerVolume(BufferMixerType* mixer, int index, float volume);
void SetBufferMixerInputOutput(BufferMixerType* mixer, const signed char* input, const signed char* output,
                               int count);
void SetBufferMixerEnabled(BufferMixerType* mixer, bool enabled);

// a voice's source buffer (the SDK's field names)
struct WaveBuffer {
    void* buffer;
    unsigned long size;
    int startSampleOffset;
    int endSampleOffset;
    bool loop;
    bool isEndOfStream;
    const void* pContext;
    unsigned long contextSize;
};
struct VoiceType {
    // SetVoicePlayState's states (VoiceHandle::UpdateAudioInternal starts its channels with 0)
    enum PlayState { PlayState_Started, PlayState_Stopped, PlayState_Paused };

    void* _pVoiceInfo;
};
// the oldest buffer the renderer has finished with, or null
const WaveBuffer* GetReleasedWaveBuffer(VoiceType* voice);
bool IsVoiceValid(const VoiceType* voice);
long GetVoicePlayedSampleCount(const VoiceType* voice);
int GetWaveBufferCount(const VoiceType* voice);
void SetVoicePlayState(VoiceType* voice, VoiceType::PlayState state);
void ReleaseVoiceSlot(AudioRendererConfig* config, VoiceType* voice);

// audio out (the movie sample player's AudioOutRenderer). Switch 2: at most 0x168 bytes (TUnk_E4CB38 holds one at
// 0x108 and its sample format at 0x270). TUnk_E4CB38's constructor value-initializes it: 0x115 bytes cleared, 3 bytes
// skipped, then 0x50 bytes of 8-byte fields; each part is merged from more than one field (the clears are emitted
// after the object's later single fields, as the optimizer does for merged stores), so a byte field ends at 0x114
struct alignas(8) AudioOut {
    unsigned char pad_0[0x114];
    unsigned char pad_114;
    void* pad_118[10];
};
// 0x28 bytes: the renderer keeps three at 0x3A0, 0x3C8 and 0x3F0
struct alignas(8) AudioOutBuffer {
    unsigned char pad_0[0x28];
};
enum SampleFormat : int;

int GetAudioOutChannelCount(const AudioOut* audioOut);
int GetAudioOutSampleRate(const AudioOut* audioOut);
SampleFormat GetAudioOutSampleFormat(const AudioOut* audioOut);
Result StartAudioOut(AudioOut* audioOut);
void StopAudioOut(AudioOut* audioOut);
void CloseAudioOut(AudioOut* audioOut);
void SetAudioOutBufferInfo(AudioOutBuffer* buffer, void* data, unsigned long bufferSize, unsigned long dataSize);
bool AppendAudioOutBuffer(AudioOut* audioOut, AudioOutBuffer* buffer);
// the oldest buffer the audio out has played, or null
AudioOutBuffer* GetReleasedAudioOutBuffer(AudioOut* audioOut);
void* GetAudioOutBufferDataPointer(const AudioOutBuffer* buffer);
unsigned long GetAudioOutBufferDataSize(const AudioOutBuffer* buffer);

// 8 bytes: TUnk_E4CB38::fn_71007232F0 clears it, then sets the rate (word) and the channel count (halfword at 4)
struct AudioOutParameter {
    int sampleRate;
    unsigned short channelCount;
    unsigned short _reserved;
};
// 0x100 bytes: TUnk_E4CB38::fn_71007232F0 lists 16 into 0x1000 bytes and copies the first one's name
struct AudioOutInfo {
    char name[0x100];
};
void InitializeAudioOutParameter(AudioOutParameter* parameter);
int ListAudioOuts(AudioOutInfo* infos, int count);
Result OpenAudioOut(AudioOut* audioOut, os::SystemEvent* event, const char* name, const AudioOutParameter& parameter);
unsigned long GetSampleByteSize(SampleFormat format);

// TUnk_E4CB38 keeps one at 0x278 (its constructor clears 0x278..0x293, the allocator pointer follows at 0x298): three
// 8-byte fields and a 4-byte one (the clear is merged from more than one field, see AudioOut)
struct alignas(8) ResamplerType {
    void* pad_0[3];
    int pad_18;
};
unsigned long GetRequiredBufferSizeForResampler(int channelCount);
Result InitializeResampler(ResamplerType* resampler, void* buffer, unsigned long bufferSize, int inputSampleRate,
                           int outputSampleRate, int channelCount);
int GetResamplerOutputSampleCount(const ResamplerType* resampler, int inputSampleCount);
Result ProcessResamplerBuffer(ResamplerType* resampler, int* outputSampleCount, short* output, unsigned long outputSize,
                              const short* input, int inputSampleCount);

// Output streams (the Switch 2 SDK's; Wwise's platform sink, AkSink.cpp, keeps two). 0x350 bytes: the sink's
// constructor clears each with one memset.
struct alignas(8) OutputStreamType {
    unsigned char _storage[0x350];
};
// What OpenOutputStream takes by reference: the sample format, the channel count and the sample rate (the sink builds
// it on the stack as three words).
struct StreamFormat {
    SampleFormat sampleFormat;
    int channelCount;
    int sampleRate;
};
// The flag set's tag (the imports' mangled names: BitFlagSet<32, OutputStreamFlag> by value).
struct OutputStreamFlag {};
typedef util::BitFlagSet<32, OutputStreamFlag> OutputStreamFlagSet;
// The states the sink tests (1: open, not started; 2: started; the enumerator names are not the SDK's).
enum OutputStreamState : int {
    OutputStreamState_Stopped = 1,
    OutputStreamState_Started = 2,
};
// 0x18 bytes, returned in memory: the sink only reads the count at 0x10 (it counts as starvation when positive; the
// field names are not the SDK's).
struct OutputStreamStatistics {
    long pad_0[2];
    long underrunCount;
};

// The sample format's bytes, then a buffer of the format and frame count plus 0x1180 bytes, in whole 4 KiB pages:
// inlined into the sink's stream opening (its switch table lbl_7100C48118, sizes 1, 2, 4, 4, 4, sits in AkSink.cpp's
// .rodata; a format outside 1..5 is NN_UNEXPECTED_DEFAULT). The names are not the SDK's.
inline unsigned long GetOutputStreamSampleByteSize(SampleFormat format) {
    switch (format) {
    case 1:
        return 1;
    case 2:
        return 2;
    case 3:
    case 4:
    case 5:
        return 4;
    default:
        detail::UnexpectedDefaultImpl();
    }
}
// The format by value: the sink reloads it from its stack copy as one 8-byte word.
inline unsigned long GetRequiredBufferSizeForOutputStream(StreamFormat format, int frameCount) {
    return (GetOutputStreamSampleByteSize(format.sampleFormat) * format.channelCount * frameCount + 0x1180 + 0xFFF) &
           ~0xFFFul;
}

void GetDefaultVirtualOutputDevice(AudioDeviceName* name);
Result OpenOutputStream(OutputStreamType* stream, os::SystemEvent* event, void* buffer, unsigned long bufferSize,
                        const AudioDeviceName& device, const StreamFormat& format, int frameCount, int writeFrameCount,
                        OutputStreamFlagSet flags);
Result OpenOutputStream(OutputStreamType* stream, void* buffer, unsigned long bufferSize, const AudioDeviceName& device,
                        const StreamFormat& format, int frameCount, OutputStreamFlagSet flags);
void CloseOutputStream(OutputStreamType* stream);
void StartOutputStream(OutputStreamType* stream);
void StopOutputStream(OutputStreamType* stream);
void PurgeOutputStream(OutputStreamType* stream);
OutputStreamState GetOutputStreamState(const OutputStreamType* stream);
int GetOutputStreamFreeFrameCount(const OutputStreamType* stream);
int WriteOutputStream(OutputStreamType* stream, const void* data, int frameCount);
void SetOutputStreamGain(OutputStreamType* stream, float gain, TimeSpan duration);
OutputStreamStatistics GetOutputStreamStatistics(OutputStreamType* stream, bool reset);

}}  // namespace nn::audio

#endif
