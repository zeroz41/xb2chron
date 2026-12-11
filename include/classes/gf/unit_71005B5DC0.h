#ifndef CLASSES_GF_UNIT_71005B5DC0_H
#define CLASSES_GF_UNIT_71005B5DC0_H

namespace gf {
// (the name is not the original's) the interface of what WaveSoundTrigger's set-up (fn_71005B6750) takes, by its one
// implementation, unit_71005BA290's property's sound listener (TUnk_E3FD88, TU-local there)
class IWaveSoundListener {
public:
    virtual ~IWaveSoundListener() {}  // slots 0-1
    // asks the sound for kind (0 or 1); true once made
    virtual bool fn_71005BCDE0(unsigned char kind) = 0;
};

// Switch 2 only: a tableless 0x18-byte member of unit_71005BA290's property (TUnk_E3FD40), two of them (0x168 and
// 0x180); its constructor zeroes 0x0-0xA, stores 0 at 0xC and 1 at 0x10. Its code is unit_71005B5DC0's. No symbol,
// RTTI or donor names it: it is named after its member in the property, m_soundTriggers (the name is not the original's).
class WaveSoundTrigger {
public:
    WaveSoundTrigger();   // fn_71005B6720
    ~WaveSoundTrigger();  // fn_71005B6740 (does nothing)
    // fn_71005B6750's last argument (a pointer: the property's sound triggers sit 8-aligned after its 0x14-byte
    // WaveSlowTimer)
    IWaveSoundListener* m_listener;
    // what fn_71005B6750 sets from its arguments (the names are not the original's)
    unsigned char m_kind;  // 0x8: the kind it asks the listener for
    bool m_counting;       // 0x9: its count is positive
    bool m_ready;          // 0xA: its count is not positive (GfMenuObjMnu314PcGauge's role and special parts show
                           // their buttons while it is set)
    int m_elapsed;         // 0xC: 0 at set-up
    int m_count;           // 0x10
};
}  // namespace gf

#endif
