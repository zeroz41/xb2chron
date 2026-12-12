#ifndef CLASSES_GF_WAVEATTRCHANGE_H
#define CLASSES_GF_WAVEATTRCHANGE_H

namespace gf { class GfComPropertyWaveEnemy; }
namespace mm { class Vec3; }

namespace gf {
// Switch 2 only: a wave-battle enemy's attribute change (the "ChangeAtr" bdat column, effect "cmn_000_025"), kept by
// GfComPropertyWaveEnemy (m_attrChange) and deleted through its table's slot 1; its code is unit_71005BF090's. No
// symbol, RTTI or donor names it or its members (the names are not the original's).
class WaveAttrChange {
public:
    explicit WaveAttrChange(GfComPropertyWaveEnemy* owner);  // fn_71005BF3D0
    virtual ~WaveAttrChange();
    // starts (start) or ends the change: with a chara data "ChangeAtr" row it picks the attribute and creates the
    // effect, or, already changed, keeps the shorter of the times; returns whether it did anything
    bool fn_71005BF560(float time, bool start);
    // one step: places the effect on the owner and counts time down; at 0 the change ends (fn_7100561C90)
    void fn_71005BF480(float dt);
    // an arts (bdat 6) row the owner took: a "Normal" named one of "ArtsType" 1 or 2 spends a use (m_uses)
    void fn_71005BF890(unsigned short arts);
    // plays "btl_sys_<id>" at the owner's sound component with the chara data's element, at pos less the owner's
    // position (zero without one)
    void fn_71005BF780(unsigned int id, const mm::Vec3* pos, bool withoutSlow);

    GfComPropertyWaveEnemy* m_owner;  // 0x8: its chara data (0x78) holds the "ChangeAtr" row
    unsigned int m_effect;            // 0x10: the "cmn_000_025" effect
    bool m_active;                    // 0x14: while changed (GfComPropertyWaveEnemy::fn_71005B8840 returns it as a bool)
    unsigned char m_artsUsed;         // 0x15: fn_71005BF890 sets it when it spends a use
    unsigned char m_uses;             // 0x16
    unsigned char m_attr;             // 0x17: the attribute it changed to (an element, under 9)
    float m_time;                     // 0x18: the time left (-1 when ended)
};
}  // namespace gf

#endif
