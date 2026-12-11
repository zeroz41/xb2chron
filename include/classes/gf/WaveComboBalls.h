#ifndef CLASSES_GF_WAVECOMBOBALLS_H
#define CLASSES_GF_WAVECOMBOBALLS_H

namespace fw { class UpdateInfo; }

namespace gf {
// Switch 2 only: a wave-battle enemy's element combo balls (0x30 bytes, no table), kept by GfComPropertyWaveEnemy
// (m_comboBalls); its code is unit_71005BD540's (EffectManager::destroyComboBall). No symbol, RTTI or donor names it
// or its members (the names are not the original's).
class WaveComboBalls {
public:
    ~WaveComboBalls();  // fn_71005BD740
    unsigned int fn_71005BD940();
    // the balls' element
    unsigned char fn_71005BDAC0();
    // the balls' value, 0..1 (GfComPropertyWaveEnemy::fn_71005B8870 shows it in percent)
    float fn_71005BDC60();
    // adds a ball of element attr; out is the element it settles on, the result 0 or 1 (the damage code,
    // fn_71005A5B70, branches on it)
    int fn_71005BDE00(unsigned char attr, unsigned char* out);
    // one step of every ball (fn_71005BD810)
    void fn_71005BD7C0(const fw::UpdateInfo& info);
    // shows (show) or hides the balls' effects
    void fn_71005BE0A0(bool show);

    // 0x10: the balls (fn_71005BD7C0 steps the pointers at 0x10, their count at 0x28)
    unsigned char pad_0[0x30];
};
}  // namespace gf

#endif
