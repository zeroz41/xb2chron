#ifndef CLASSES_GF_UNIT_71005B5DC0_H
#define CLASSES_GF_UNIT_71005B5DC0_H

#include "classes/gf/unit_71005B5620.h"
#include "classes/gf/unit_71005439D0.h"

namespace gf {
// Switch 2 only (Mercenaries Plus): the wave battle's three hit components (GfComSlot.h's slot 5), each keeping one
// shape of its kind in the party's GfWaveBattleHitWorld (made by slots 8/10, let go by 9/11 and the destructor) and
// handing it the parameters set here. The builders fn_71005A4620, fn_71005A6B50 and fn_71005A7E20 make the one
// GfBdatChrEnMP picks (0 box, 1 capsule, 2 sphere). No symbol, RTTI or donor names them (the class, member and field
// names are not the original's).
// 0x60 bytes, table lbl_7100E3FB50, m_rtti lbl_7100E3FB38
class GfComWaveHitBox : public GfComWaveHit {
public:
    GfComWaveHitBox();            // fn_71005B5DC0
    ~GfComWaveHitBox() override;  // fn_71005B5E40 (D0 fn_71005B5E80)
    const mm::mtl::RTTI* getRTTI() const override;  // fn_71005B60E0
    // the size (the builder passes three GfBdatMP values)
    void fn_71005B5EB0(const mm::Vec3& size);
    void fn_71005B5EF0(const fw::Transform& transform) override;
    void fn_71005B5DA0(int owner) override;   // fn_71005B5F40
    void fn_71005B5DB0(void* user) override;  // fn_71005B5F60
    void fn_71005B5F80() override;
    void fn_71005B5FF0() override;
    void fn_71005B6030() override;
    void fn_71005B60A0() override;

    static mm::mtl::RTTI m_rtti;

    GfWaveBattleHitBox* m_shape;      // 0x20
    GfWaveBattleHitBoxParam m_param;  // 0x30
};

// 0x60 bytes, table lbl_7100E3FBD8, m_rtti lbl_7100E3FBC0
class GfComWaveHitCapsule : public GfComWaveHit {
public:
    GfComWaveHitCapsule();            // fn_71005B60F0
    ~GfComWaveHitCapsule() override;  // fn_71005B6160 (D0 fn_71005B61A0)
    const mm::mtl::RTTI* getRTTI() const override;  // fn_71005B6420
    // the length and the radius (the builder passes GfBdatMP values)
    void fn_71005B61D0(float length);
    void fn_71005B6200(float radius);
    void fn_71005B5EF0(const fw::Transform& transform) override;  // fn_71005B6230
    void fn_71005B5DA0(int owner) override;                       // fn_71005B6280
    void fn_71005B5DB0(void* user) override;                      // fn_71005B62A0
    void fn_71005B5F80() override;                                // fn_71005B62C0
    void fn_71005B5FF0() override;                                // fn_71005B6330
    void fn_71005B6030() override;                                // fn_71005B6370
    void fn_71005B60A0() override;                                // fn_71005B63E0

    static mm::mtl::RTTI m_rtti;

    GfWaveBattleHitCapsule* m_shape;      // 0x20
    GfWaveBattleHitCapsuleParam m_param;  // 0x30
};

// 0x50 bytes, table lbl_7100E3FC60, m_rtti lbl_7100E3FC48
class GfComWaveHitSphere : public GfComWaveHit {
public:
    GfComWaveHitSphere();            // fn_71005B6430
    ~GfComWaveHitSphere() override;  // fn_71005B6490 (D0 fn_71005B64D0)
    const mm::mtl::RTTI* getRTTI() const override;  // fn_71005B6710
    // the radius (the builder passes a GfBdatMP value)
    void fn_71005B6500(float radius);
    void fn_71005B5EF0(const fw::Transform& transform) override;  // fn_71005B6530 (takes the position)
    void fn_71005B5DA0(int owner) override;                       // fn_71005B6570
    void fn_71005B5DB0(void* user) override;                      // fn_71005B6590
    void fn_71005B5F80() override;                                // fn_71005B65B0
    void fn_71005B5FF0() override;                                // fn_71005B6620
    void fn_71005B6030() override;                                // fn_71005B6660
    void fn_71005B60A0() override;                                // fn_71005B66D0

    static mm::mtl::RTTI m_rtti;

    GfWaveBattleHitSphere* m_shape;      // 0x20
    GfWaveBattleHitSphereParam m_param;  // 0x30
};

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
    // sets it up: the kind to ask for, the count, the listener (fn_71005BA6E0 calls it for both triggers)
    void fn_71005B6750(unsigned char kind, int count, IWaveSoundListener* listener);
    // stops it: neither counting nor ready, nothing elapsed (fn_71005B3A80, fn_71005B42E0)
    void fn_71005B6780();
    // starts it counting (fn_71005B41C0, fn_71005B4400)
    void fn_71005B6790();
    // while counting, adds elapsed; once it reaches the count, asks the listener for its kind and stops counting,
    // ready (fn_71005A5B70)
    void fn_71005B67A0(int elapsed);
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
