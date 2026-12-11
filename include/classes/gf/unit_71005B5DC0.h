#ifndef CLASSES_GF_UNIT_71005B5DC0_H
#define CLASSES_GF_UNIT_71005B5DC0_H

namespace gf { class TUnk_E3FD88; }

namespace gf {
// Switch 2 only: a tableless 0x18-byte member of unit_71005BA290's property (TUnk_E3FD40), two of them (0x168 and
// 0x180); its constructor zeroes 0x0-0xA, stores 0 at 0xC and 1 at 0x10. Its code is unit_71005B5DC0's. No symbol,
// RTTI or donor names it: it is named after its member in the property, m_soundTriggers (the name is not the original's).
class WaveSoundTrigger {
public:
    WaveSoundTrigger();   // fn_71005B6720
    ~WaveSoundTrigger();  // fn_71005B6740 (does nothing)
    unsigned char pad_0[0x18];
};
}  // namespace gf

#endif
