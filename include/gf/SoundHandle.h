#ifndef GF_SOUNDHANDLE_H
#define GF_SOUNDHANDLE_H

namespace gf {
// a playing sound, passed by value (on Switch 1: 8 bytes in a register; 4-aligned: GfMenuSoundManager keeps one in
// each 0xC-byte jingle)
class SoundHandle {
public:
#ifdef XC2_SW2
    // the Switch 2 build's id is 64 bits, -1 for no sound (its clear and constructors store x registers, isValid
    // compares with -1): the handle is 0x10 bytes (TitleMain::stopTitleBGM passes it as one ldp pair; a 4-aligned
    // 0xC-byte handle measured 15 fewer exact functions)
    typedef unsigned long Id;
    static const Id kNone = ~0ul;
#else
    typedef unsigned int Id;
    static const Id kNone = 0;
#endif
    SoundHandle();  // no sound: kNone, then 0xFFFF
    SoundHandle(Id id);  // stores id, then 0xFFFF
    bool isValid() const;  // whether it holds a sound (an id other than kNone)
    void clear();  // back to no sound
    Id m_id;  // the constructor's; the name is not the original's
    // its GfSound::SeParam's index in the low 16 bits, 0xFFFF for none (GfSound::setCategory reads 16 bits; the
    // name is not the original's)
    unsigned int m_seIndex;
};
}  // namespace gf

#endif
