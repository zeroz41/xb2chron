#ifndef CLASSES_GF_WAVECOMBOBALLS_H
#define CLASSES_GF_WAVECOMBOBALLS_H

#include "mm/Vec3.h"
#include "mm/mtl/FixedVector.h"

namespace fw { class UpdateInfo; }
namespace gf { class GfComPropertyWaveEnemy; class WaveComboBalls; }

namespace gf {
// Switch 2 only: the combo balls' two MP "Value" settings (8 bytes, the first member of WaveComboBalls; constructor
// fn_71005BEFD0, unit_71005BEF20's range). No symbol, RTTI or donor names it (the names are not the original's).
struct WaveComboBallParam {
    WaveComboBallParam();  // fn_71005BEFD0

    // 0x0: MP "Value" row 22, a new ball's level (a ball's m_level falls from it to 0 over m_duration)
    int m_level;
    float m_duration;  // 0x4: MP "Value" row 21, how long a ball lasts
};

// Switch 2 only: one combo ball's effect (0x50 bytes, no table): the fw::EffectManager combo ball circling the enemy
// (createComboBall, updateComboBall, destroyComboBall). Its code is unit_71005BD540's. No symbol, RTTI or donor names
// it (the names are not the original's).
class WaveComboBallEffect {
public:
    explicit WaveComboBallEffect(GfComPropertyWaveEnemy* owner);  // fn_71005BE180
    ~WaveComboBallEffect();                                       // fn_71005BE1C0: destroy()
    // creates the combo ball of element attr and sets up its orbit from the enemy's sizes (GfBdatRsc) and scale
    void fn_71005BE210(unsigned char attr);
    // the burst effect of the ball's element (FixStr format, EffectManager::setParam, an MP bdat row)
    void fn_71005BEAA0();
    // one step of the ball's orbit (EffectManager::updateComboBall)
    void fn_71005BEBF0(const fw::UpdateInfo& info);

    // a ball is up, shown or hidden (inline; the name is not the original's)
    bool isActive() const { return m_handle != 0 || m_hiddenAttr != 0; }
    // destroys the combo ball effect (inline: the destructor's body; the name is not the original's)
    inline void destroy();
    // forgets the element, shown or hidden (inline; the name is not the original's)
    void clearAttr() {
        m_attr = 0;
        m_hiddenAttr = 0;
    }

    GfComPropertyWaveEnemy* m_owner;  // 0x0
    unsigned int m_handle;            // 0x8: the fw::EffectManager combo ball
    mm::Vec3 m_position;              // 0x10
    mm::Vec3 m_prevPosition;          // 0x20
    float m_tilt;                     // 0x30: the orbit's tilt, at most atan(m_height / m_radius)
    float m_angle;                    // 0x34: a random start angle (0..2 pi)
    float m_speed;                    // 0x38
    float m_radius;                   // 0x3C: the enemy's ball radius times its scale, at least 1.35 of it or +1
    float m_scale;                    // 0x40: 0.01 from fn_71005BE210
    float m_size;                     // 0x44: 0.25..2.5
    float m_height;                   // 0x48: the enemy's chest height (percent) times its scale
    unsigned char m_attr;             // 0x4C: the ball's element
    unsigned char m_hiddenAttr;       // 0x4D: the element of a hidden ball (WaveComboBalls::fn_71005BE0A0)
};

// Switch 2 only: one combo ball (0x28 bytes, no table; constructor fn_71005BEF20 and destructor fn_71005BEF90 in
// unit_71005BEF20's range). No symbol, RTTI or donor names it (the names are not the original's).
class WaveComboBall {
public:
    WaveComboBall(WaveComboBalls* balls, GfComPropertyWaveEnemy* owner);  // fn_71005BEF20
    ~WaveComboBall();                                                     // fn_71005BEF90
    // one step: the ball's level falls from the param's to 0 over its duration; at the end the ball goes and the
    // enemy loses its element (GfComPropertyWaveEnemy::fn_71005B8CA0); a dead enemy's ball goes at once
    void fn_71005BD810(const fw::UpdateInfo& info);
    // bursts: the combo ball goes with its burst effect and the ball forgets its element (inline; the name is not
    // the original's)
    void burst() {
        m_effect->destroy();
        m_effect->fn_71005BEAA0();
        m_effect->clearAttr();
    }

    WaveComboBalls* m_balls;           // 0x0: its param (MP "Value" rows 21 and 22)
    GfComPropertyWaveEnemy* m_owner;   // 0x8
    WaveComboBallEffect* m_effect;     // 0x10
    int m_count;                       // 0x18: the hits of its element it takes before it bursts (2 when made)
    int m_level;                       // 0x1C
    float m_time;                      // 0x20: since it was made
};

// Switch 2 only: a wave-battle enemy's element combo balls (0x30 bytes, no table), kept by GfComPropertyWaveEnemy
// (m_comboBalls); its code is unit_71005BD540's (EffectManager::destroyComboBall). No symbol, RTTI or donor names it
// or its members (the names are not the original's).
class WaveComboBalls {
public:
    explicit WaveComboBalls(GfComPropertyWaveEnemy* owner);  // fn_71005BD610: three balls
    ~WaveComboBalls();  // fn_71005BD740
    // the elements of the balls that are up, a bit per element (bit attr - 1)
    unsigned int fn_71005BD940();
    // the element that counters attr (a table of 9; it does not read the object)
    unsigned char fn_71005BDAA0(unsigned char attr);
    // the element of the oldest ball that is up (0 for none)
    unsigned char fn_71005BDAC0();
    // the oldest ball's level over the param's, 0..1 (GfComPropertyWaveEnemy::fn_71005B8870 shows it in percent)
    float fn_71005BDC60();
    // a hit of element attr: a ball of the element that counters it bursts (2); one of its own element takes a hit
    // (1, or 2 when it bursts); else a free ball is made (0); else the lowest ball no party member counters takes a
    // hit. out is the element it settled on. The damage code (fn_71005A5B70) branches on the result
    int fn_71005BDE00(unsigned char attr, unsigned char* out);
    // one step of every ball (WaveComboBall::fn_71005BD810)
    void fn_71005BD7C0(const fw::UpdateInfo& info);
    // shows (show) or hides the balls' effects
    void fn_71005BE0A0(bool show);

    WaveComboBallParam m_param;        // 0x0
    GfComPropertyWaveEnemy* m_owner;   // 0x8
    mm::mtl::FixedVector<WaveComboBall*, 3> m_balls;  // 0x10
};
}  // namespace gf

#endif
