#ifndef UNIT_7100972DB0_H
#define UNIT_7100972DB0_H

#include "AK/SoundEngine/Common/IAkPlugin.h"

// table 0x7100E53FA0: a 0x28-byte object of the music context's unit with an empty destructor (D2 fn_7100973530,
// D0 fn_7100973540). Role unknown; the name is not the original's.
class TUnk_E53FA0 {
public:
    virtual ~TUnk_E53FA0();

private:
    unsigned char pad_8[0x20];
};

#endif
