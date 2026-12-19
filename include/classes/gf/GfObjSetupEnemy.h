#ifndef CLASSES_GF_GFOBJSETUPENEMY_H
#define CLASSES_GF_GFOBJSETUPENEMY_H

#include "mm/mtl/RTTI.h"
#include "classes/gf/GfObjSetup.h"
#include "mm/mtl/FixStr.h"
namespace gf { class SDataEnemy; class SDataBlade; class GfInitParamEnemy; }

namespace gf {
// table 0x7100B6A448; its m_rtti names GfObjSetup's as its base (gf_obj_setup.cpp's static initializer)
class GfObjSetupEnemy : public ::gf::GfObjSetup {
public:
    virtual const mm::mtl::RTTI* getRTTI() const { return &m_rtti; }  // slot 0
    GfObjSetupEnemy(const GfInitParamEnemy& param);
    virtual ~GfObjSetupEnemy();  // slot 1
    virtual unsigned int getFootStep() const;  // slot 3
    virtual unsigned int getFootStepEffect() const;  // slot 4
    virtual unsigned int getEnArrangeID() const { return m_enArrangeId; }  // slot 5
    void validateBy_pop_act_type(unsigned char type);
    static mm::mtl::RTTI m_rtti;

    // Switch 2 adds three fields (the constructor 0x7100632240 stores them; isFlyInsect 0x7100591550 reads
    // m_actMoveId at 0xb0); the comments are in the Switch 1 layout below
    unsigned int m_enParamId;  // what GfObjAcc::getEnParamId returns (role from that getter; the name is not the original's)
    unsigned int m_enArrangeId;  // 0x70
    unsigned int pad_sw2_74;  // Switch 2 only: the init param's m_popId
    unsigned int pad_sw2_78;  // Switch 2 only (zeroed)
    mm::mtl::FixStr<32> m_stateName;  // 0x7c
    bool pad_98;  // 0xa0
    unsigned char pad_a1[0xa8 - 0xa1];
    SDataEnemy* m_sdata;  // 0xa8
    unsigned int m_actMoveId;  // 0xb0
    float pad_ac;  // 0xb4
    unsigned char pad_b0;  // 0xb8
    bool m_isBattleOnPop;  // the name is not the original's
    unsigned char pad_b2;
    // Switch 2 only: the init param's pad_sw2_a0; when set, the party calls out as the enemy appears (the wave
    // battle's GfWaveBattleObjWatcher::fn_7100559470 has each party member try voice 4; the name is not the original's)
    unsigned char m_partyVoice;  // 1: set
    unsigned int pad_b4;  // 0xbc
    unsigned int m_bladeId;  // 0xc0
    unsigned char pad_c4[0x4];
    SDataBlade* m_sdataBlade;  // 0xc8: DataParamAcc copies it to its m_sdataBlade (the name is not the original's)
};
}  // namespace gf

#endif
