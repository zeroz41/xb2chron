#ifndef AK_DSP_AKDELAYLINEMEMORY_H
#define AK_DSP_AKDELAYLINEMEMORY_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "AK/Tools/NX/AkPlatformFuncs.h"

namespace AK {
namespace DSP {

// Per-channel delay lines (0x18 bytes): the header named by the allocations' __FILE__ string
// "../../../../../../include\AK/DSP/AkDelayLineMemory.h" (lines 61 and 82). Only inlined copies exist (the delay
// effect's DSP state, unit_71009487C0); the class name follows the SDK header and is inferred.
template <class T_SAMPLETYPE>
class CAkDelayLineMemory {
public:
    CAkDelayLineMemory() : m_ppDelay(NULL), m_uDelayLineLength(0), m_uOffset(0), m_uNumChannels(0) {}

    AKRESULT Init(AK::IAkPluginMemAlloc* in_pAllocator, AkUInt32 in_uDelayLineLength, AkUInt32 in_uNumChannels) {
        m_ppDelay = (T_SAMPLETYPE**)in_pAllocator->Malloc(in_uNumChannels * sizeof(T_SAMPLETYPE*),
                                                          "../../../../../../include\\AK/DSP/AkDelayLineMemory.h", 61);
        if (m_ppDelay == NULL) {
            return AK_InsufficientMemory;
        }
        AKPLATFORM::AkMemSet(m_ppDelay, 0, in_uNumChannels * sizeof(T_SAMPLETYPE*));
        m_uOffset = 0;
        m_uNumChannels = in_uNumChannels;
        // Rounded up to 4 samples.
        m_uDelayLineLength = (in_uDelayLineLength + 3) & ~3;
        if (m_uDelayLineLength) {
            for (AkUInt32 i = 0; i < m_uNumChannels; i++) {
                m_ppDelay[i] = (T_SAMPLETYPE*)in_pAllocator->Malloc(
                    m_uDelayLineLength * sizeof(T_SAMPLETYPE), "../../../../../../include\\AK/DSP/AkDelayLineMemory.h",
                    82);
                if (m_ppDelay[i] == NULL) {
                    return AK_InsufficientMemory;
                }
            }
        }
        return AK_Success;
    }

    // The channel array itself is freed but not cleared (the binary stores no null).
    void Term(AK::IAkPluginMemAlloc* in_pAllocator) {
        if (m_ppDelay) {
            for (AkUInt32 i = 0; i < m_uNumChannels; i++) {
                if (m_ppDelay[i]) {
                    in_pAllocator->Free(m_ppDelay[i]);
                    m_ppDelay[i] = NULL;
                }
            }
            in_pAllocator->Free(m_ppDelay);
        }
        m_uDelayLineLength = 0;
        m_uNumChannels = 0;
    }

    void Reset() {
        if (m_uDelayLineLength) {
            for (AkUInt32 i = 0; i < m_uNumChannels; i++) {
                if (m_ppDelay[i]) {
                    AKPLATFORM::AkMemSet(m_ppDelay[i], 0, m_uDelayLineLength * sizeof(T_SAMPLETYPE));
                }
            }
        }
        m_uOffset = 0;
    }

    AkUInt32 GetDelayLength() const { return m_uDelayLineLength; }

    T_SAMPLETYPE** m_ppDelay;      // 0x00: one line per channel
    AkUInt32 m_uDelayLineLength;   // 0x08: samples per line
    AkUInt32 m_uOffset;            // 0x0C: write position
    AkUInt32 m_uNumChannels;       // 0x10
};

}  // namespace DSP
}  // namespace AK

#endif
