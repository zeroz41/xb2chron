#ifndef NN_UTIL_H
#define NN_UTIL_H

// NintendoSDK 3.5.0's nn::util character conversion, zlib and ReferSymbol, as far as the module imports them.
namespace nn { namespace util {

// keeps the symbol (a middleware info string) from being discarded by the linker
void ReferSymbol(const void* pSymbol);

enum CharacterEncodingResult {
    CharacterEncodingResult_Success,
    CharacterEncodingResult_InsufficientLength,
    CharacterEncodingResult_InvalidFormat,
};

CharacterEncodingResult ConvertStringUtf8ToUtf16Native(unsigned short* pOutDst, int dstLength, const char* pSrc);
CharacterEncodingResult ConvertStringUtf16NativeToUtf8(char* pOutDst, int dstLength, const unsigned short* pSrc);
CharacterEncodingResult GetLengthOfConvertedStringUtf8ToUtf16Native(int* pOutLength, const char* pSrc,
                                                                    int srcLength);
CharacterEncodingResult GetLengthOfConvertedStringUtf16NativeToUtf8(int* pOutLength, const unsigned short* pSrc,
                                                                    int srcLength);

// zlib streams: CompressZlib writes at most outCapacity bytes and their count; both use the caller's work memory
bool CompressZlib(unsigned long* pOutSize, void* pOut, unsigned long outCapacity, const void* pSrc,
                  unsigned long srcSize, void* pWork, unsigned long workSize);
bool DecompressZlib(void* pOut, unsigned long outSize, const void* pSrc, unsigned long srcSize, void* pWork,
                    unsigned long workSize);

namespace detail {
// the SDK's storage word: 32-bit for up to 32 flags, 64-bit beyond (an NpadButtonSet's tests read one 64-bit word)
template <bool Wide>
struct BitFlagSetStorage {
    typedef unsigned int Type;
};
template <>
struct BitFlagSetStorage<true> {
    typedef unsigned long Type;
};
}  // namespace detail

// the SDK's fixed-size flag set (nn::hid::GetVibrationDeviceHandles takes a BitFlagSet<32, NpadStyleTag> by value,
// its mangled name says so): Flag<i> names bit i and its mask, Test reads one. Only the module's 32-bit masks are
// built here.
template <int N, typename Tag>
struct BitFlagSet {
    typedef typename detail::BitFlagSetStorage<(N > 32)>::Type StorageType;
    static const int StorageBitCount = 8 * sizeof(StorageType);

    template <int BitIndex>
    struct Flag {
        static const int Index = BitIndex;
        static const BitFlagSet Mask;
    };

    template <typename FlagT>
    bool Test() const {
        return (_storage[FlagT::Index / StorageBitCount] >> (FlagT::Index % StorageBitCount)) & 1;
    }

    StorageType _storage[(N + StorageBitCount - 1) / StorageBitCount];
};
template <int N, typename Tag>
template <int BitIndex>
const BitFlagSet<N, Tag> BitFlagSet<N, Tag>::Flag<BitIndex>::Mask = {{1u << BitIndex}};

// the SDK's intrusive list (only named: nn::hid::VibrationPlayer::OnNextSampleRequired's import takes one)
template <class T, class Tag>
class IntrusiveListBaseNodeTraits;
template <class T, class NodeTraits>
class IntrusiveList;

// The SDK's bounded string compare (inlined: Wwise's platform sink compares the active output device's name with
// "AudioExternalOutput" over an AudioDeviceName's 0x100 characters, fn_7100AD0A20).
template <typename T>
int Strncmp(const T* s1, const T* s2, int length) {
    T c1;
    T c2;
    int i = 0;
    for (;;) {
        c1 = s1[i];
        c2 = s2[i];
        if (c1 == 0 || c1 != c2) {
            break;
        }
        if (++i == length) {
            break;
        }
    }
    return c1 - c2;
}

}}  // namespace nn::util

#endif
