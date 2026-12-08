#ifndef AK_SOUNDENGINE_COMMON_AKBANKREADHELPERS_H
#define AK_SOUNDENGINE_COMMON_AKBANKREADHELPERS_H

#include "AK/SoundEngine/Common/IAkPlugin.h"

namespace AK {

// Wwise SDK READBANKDATA: reads a T at the cursor of a packed (unaligned) parameter block and moves past it.
template <typename T>
inline T ReadBankData(const AkUInt8*& io_rptr, AkUInt32& io_rSize) {
    T value = *reinterpret_cast<const T*>(io_rptr);
    io_rptr += sizeof(T);
    io_rSize -= sizeof(T);
    return value;
}

}  // namespace AK

#endif
