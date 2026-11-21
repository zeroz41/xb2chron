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

#ifdef XC2_SW2
    // Switch 2 adds three fields (the constructor 0x7100632240 stores them; isFlyInsect 0x7100591550 reads
    // m_actMoveId at 0xb0); the comments are in the Switch 1 layout below
    unsigned int pad_6c;
    unsigned int m_enArrangeId;  // 0x70
    unsigned int pad_sw2_74;  // Switch 2 only: the init param's pad_sw2_88
    unsigned int pad_sw2_78;  // Switch 2 only (zeroed)
    mm::mtl::FixStr<32> m_stateName;  // 0x7c
    bool pad_98;  // 0xa0
    unsigned char pad_a1[0xa8 - 0xa1];
    SDataEnemy* m_sdata;  // 0xa8
    unsigned int m_actMoveId;  // 0xb0
    float pad_ac;  // 0xb4
    unsigned char pad_b0;  // 0xb8
    bool pad_b1;
    unsigned char pad_b2;
    unsigned char pad_sw2_bb;  // Switch 2 only: the init param's pad_sw2_a0
    unsigned int pad_b4;  // 0xbc
    unsigned int m_bladeId;  // 0xc0
    unsigned char pad_c4[0x4];
    SDataBlade* pad_c0;  // 0xc8
#else
    // the init param's arrange row (GfInitParamEnemy::getEnArrangeID's field)
    unsigned int pad_6c;
    // what getEnArrangeID returns (the name is not the original's)
    unsigned int m_enArrangeId;
    // the state the enemy starts in: validateBy_pop_act_type sets it from the pop action type (the name is not the
    // original's)
    mm::mtl::FixStr<32> m_stateName;
    // validateBy_pop_act_type clears it for pop action types 3 to 6
    bool pad_98;
    unsigned char pad_99[0xa0 - 0x99];
    // the enemy's data: DataObjEnemy(GF_OBJ_HANDLE*) reads it (the name is not the original's)
    SDataEnemy* m_sdata;
    // its actMove row (BDAT 0x6e): isFlyInsect/isFlyCircle read its actMove_Atr (the name is not the original's)
    unsigned int m_actMoveId;
    // GfComBehaviorEnemy::createBehField copies it to its field movement's pad_52a0, a time (so a float)
    float pad_ac;
    unsigned char pad_b0;
    // GfComBehaviorEnemy::onPopped: a gimmick-bound enemy without a pop action row starts in battle, and pop action
    // types 3 to 6 set the behavior's pad_54e2
    bool pad_b1;
    unsigned char pad_b2;
    unsigned char pad_b3[0xb4 - 0xb3];
    unsigned int pad_b4;
    // the enemy's blade row: DataObjEnemyBlade reads it (the name is not the original's)
    unsigned int m_bladeId;
    unsigned char pad_bc[0x4];
    // owned: the blade's data, set up by the constructor when the init param names a blade; the destructor deletes it
    SDataBlade* pad_c0;
    unsigned char pad_c8[0xd0 - 0xc8];
#endif
};
}  // namespace gf

#endif
