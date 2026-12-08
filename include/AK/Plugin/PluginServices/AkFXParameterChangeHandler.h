#ifndef AK_PLUGIN_PLUGINSERVICES_AKFXPARAMETERCHANGEHANDLER_H
#define AK_PLUGIN_PLUGINSERVICES_AKFXPARAMETERCHANGEHANDLER_H

#include "AK/SoundEngine/Common/IAkPlugin.h"

namespace AK {

// Wwise SDK parameter change bit set: one bit per parameter id, (T_MAXNUMPARAMS + 7) / 8 bytes. The effect
// parameter classes of the newer SDK form keep one after the vtable (+0x8): the constructor clears it,
// SetParamsBlock and the copy constructor set every bit (strh/strb -1), SetParam sets bytes[id / 8] |= 1 << (id % 8).
template <AkUInt32 T_MAXNUMPARAMS>
class AkFXParameterChangeHandler {
public:
    AkFXParameterChangeHandler() { ResetAllParamChanges(); }

    void SetParamChange(AkPluginParamID in_paramID) {
        const AkUInt32 uByteIndex = in_paramID / 8;
        const AkUInt32 uBitMask = 1 << (in_paramID - uByteIndex * 8);
        m_uParamBitArray[uByteIndex] |= uBitMask;
    }

    bool HasChanged(AkPluginParamID in_paramID) {
        const AkUInt32 uByteIndex = in_paramID / 8;
        const AkUInt32 uBitMask = 1 << (in_paramID - uByteIndex * 8);
        return (m_uParamBitArray[uByteIndex] & uBitMask) > 0;
    }

    void ResetAllParamChanges() {
        for (AkUInt32 i = 0; i < uSizeBitArray; i++)
            m_uParamBitArray[i] = 0;
    }

    void SetAllParamChanges() {
        for (AkUInt32 i = 0; i < uSizeBitArray; i++)
            m_uParamBitArray[i] = 0xFF;
    }

protected:
    static const AkUInt32 uSizeBitArray = (T_MAXNUMPARAMS + 7) / 8;
    AkUInt8 m_uParamBitArray[uSizeBitArray];
};

}  // namespace AK

#endif
