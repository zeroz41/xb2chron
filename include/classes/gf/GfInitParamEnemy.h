#ifndef CLASSES_GF_GFINITPARAMENEMY_H
#define CLASSES_GF_GFINITPARAMENEMY_H

#include "classes/gf/GfInitParam.h"
#include "classes/gf/SubViewCamera.h"

namespace gf {
// table 0x7100B3FB98
class GfInitParamEnemy : public ::gf::GfInitParam {
public:
    // a setup to use instead of the factory's own (the name is not the original's). A member of each kind,
    // not of GfInitParam: the copy assignments copy it with the kind's own fields, apart from the base's
    // (GfInitParamDriver::operator=, GfObjSetupBlade's constructor)
    GfAssetSetup* m_assetSetup;
    virtual unsigned int getBladeID() const { return m_bladeId; }  // slot 1
    virtual unsigned int getEnArrangeID() const { return m_arrangeId; }  // slot 2
    virtual unsigned int fn_7100147020() const { return m_popId; }  // slot 3 (0x7100147070)
    void setupForEvent(unsigned int arrangeId);
    void setupBlade(const GfInitParamEnemy& param);
    // Switch 2 only (placeholder name): setupBlade with create type GF_CREATE_TYPE_SW2_8; fn_7100609CC0 calls it
    void fn_7100632760(const GfInitParamEnemy& param);
    void setupForUi(unsigned int arrangeId, VIEWCAM camera);

    // inline: no copy of it exists (event::ModelObj::setupModel builds one on the stack)
    GfInitParamEnemy()
        : GfInitParam(5), pad_90(), m_paramId(0), m_arrangeId(0), m_popId(0), m_bladeId(0), pad_a4(0),
          pad_sw2_a0(0) {
        m_assetSetup = nullptr;
        m_actMoveId = 0;
        pad_ac = 1;
        pad_ae = 0;
        pad_af = 0;
        pad_b0 = 0;
        m_createType = GF_CREATE_TYPE_4;
        m_cameraFade = 1;
    }
    // Switch 2 orders the fields otherwise and adds two (GfObjFactory::createGmkEnemy's stack stores, setupBlade,
    // GfObjSetupEnemy's constructor); the comments are in the Switch 1 layout below. pad_a4 moves to 0x90
    // (setupForEvent stores the resource id again there)
    unsigned char pad_90[0x80 - 0x78];
    unsigned int m_paramId;  // 0x80
    unsigned int m_arrangeId;  // 0x84
    // Switch 2 only: the second id of a gmk::GmkEnemyInsts pop entry, which fn_7100609980 stores after the arrange
    // id; slot 3 returns it and GfObjSetupEnemy's constructor copies it (the name is not the original's)
    unsigned int m_popId;
    unsigned int m_bladeId;  // 0x8c
    unsigned int pad_a4;  // 0x90
    // 0x94: the enemy setup's act-move id when not 0 (GfObjSetup::createSetupParam copies it to
    // GfObjSetupEnemy::m_actMoveId); setupBlade sets 1 (the name is not the original's)
    unsigned int m_actMoveId;
    unsigned short pad_ac;  // 0x98
    signed char pad_ae;
    unsigned char pad_af;
    unsigned int pad_b0;  // 0x9c
    unsigned char pad_sw2_a0;  // Switch 2 only (zeroed; GfObjSetupEnemy's constructor reads it)
};
}  // namespace gf

#endif
