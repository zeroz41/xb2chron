#ifndef CLASSES_GF_WAVECHRDATA_H
#define CLASSES_GF_WAVECHRDATA_H

namespace gf {
// Switch 2 only: a wave-battle enemy's chara data, one 0xA0-byte entry of the table fn_710055ED80/fn_710055EE80
// (unit_710055DF00) search by the object's handle (at 0x78). GfComPropertyWaveEnemy keeps it (m_chrData). Only the
// fields the menu code reads are named; no symbol or donor names the class or its fields (the names are not the
// original's).
class WaveChrData {
public:
    unsigned char pad_0[0x20];
    int m_level;  // 0x20: GfComPropertyWaveEnemy::fn_71005B8770 returns it
    unsigned char pad_24[0x14];
    int m_hpMax;  // 0x38: GfComPropertyWaveEnemy::fn_71005B8780 returns it
    unsigned char pad_3C[0x57];
    unsigned char m_icon;  // 0x93: the icon GfMenuWaveEnemyAdapter's type 5 shows
    bool m_altIcon;        // 0x94: shows icon 2 instead of m_icon
    unsigned char m_kind;  // 0x95: 1 for one whose master's property answers GfComPropertyWaveEnemy::fn_71005B8800
    unsigned char pad_96[0xA];
};
}  // namespace gf

#endif
