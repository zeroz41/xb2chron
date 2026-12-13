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
    unsigned char pad_24[0x1];
    unsigned char m_attr;  // 0x25: the element GfComPropertyWaveEnemy::fn_71005B8790 falls back to
    unsigned char pad_26[0x2];
    // 0x28: times m_effectRate / 100, the scale GfComPropertyWaveEnemy::fn_71005B9540 places its effect with
    float m_effectScale;
    // 0x2C: how far above the enemy's position its effects and kizuna line end sit when it has no bone for them
    // (fn_7100561C90, GfComPropertyWaveEnemy::fn_71005B7FE0)
    float m_effectHeight;
    unsigned char pad_30[0x8];
    int m_hpMax;  // 0x38: GfComPropertyWaveEnemy::fn_71005B8780 returns it
    unsigned char pad_3C[0xC];
    // 0x48, 0x4C: what GfComPropertyWaveEnemy::fn_71005B87C0 / fn_71005B87D0 hand out; the damage code
    // (fn_71005A5B70) picks one by the attack's kind (1: the first)
    int m_defenseA;
    int m_defenseB;
    float m_resist;  // 0x50: GfComPropertyWaveEnemy::fn_71005B87E0's; the damage code scales by 1 - it
    unsigned char pad_54[0x14];
    // 0x68, 0x6C: the turn blend's bounds (WaveMoveTurn::m_blendLow / m_blendHigh) of its move and attack-begin states
    float m_turnLow;
    float m_turnHigh;
    unsigned char pad_70[0x8];
    unsigned int m_handle;  // 0x78: the object's handle (the tables are searched by it; DataParamAcc type 5 id)
    unsigned int m_arrangeId;  // 0x7C: the CHR_EnArrange_MP row GfComPropertyWaveEnemy::fn_71005B9600 asks about
    // 0x80: the GfBdatRsc row of its ball sizes (WaveComboBallEffect::fn_71005BE210's getRscEnBallRadius/Height,
    // getRscEnChestHeight2)
    unsigned int m_rscId;
    unsigned char pad_84[0x4];
    // 0x88: its bdat 8 row (WaveAttrChange reads its "ChangeAtr"; 0 for none)
    unsigned int m_paramId;
    // 0x8C: the BDAT 0x3B (SePack) row of its attack voice (GfComBehaviorWaveEnemy::fn_71005A4D90's)
    unsigned int m_sePack;
    unsigned short m_effectRate;  // 0x90: percent (see m_effectScale)
    unsigned char pad_92[0x1];
    unsigned char m_icon;  // 0x93: the icon GfMenuWaveEnemyAdapter's type 5 shows
    bool m_altIcon;        // 0x94: shows icon 2 instead of m_icon
    bool m_kind;  // 0x95: set for one whose master's property answers GfComPropertyWaveEnemy::fn_71005B8800
    // 0x96: 1 for one that wears the "cmn_000_011" effect like a kind-1 one (GfComPropertyWaveEnemy::fn_71005B7D40)
    unsigned char m_effectKind;
    unsigned char pad_97[0x9];
};
}  // namespace gf

#endif
