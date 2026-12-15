#ifndef CLASSES_GF_GFINITPARAMBLADE_H
#define CLASSES_GF_GFINITPARAMBLADE_H

#include "classes/gf/GfInitParam.h"
#include "classes/gf/SubViewCamera.h"

namespace gf {
// table 0x7100B3FB48
class GfInitParamBlade : public ::gf::GfInitParam {
public:
    // a setup to use instead of the factory's own (the name is not the original's). A member of each kind,
    // not of GfInitParam: the copy assignments copy it with the kind's own fields, apart from the base's
    // (GfInitParamDriver::operator=, GfObjSetupBlade's constructor)
    GfAssetSetup* m_assetSetup;
    virtual bool isAllWeapon() const { return m_isAllWeapon; }  // slot 0
    void setupForParty(unsigned int objId, int bladeSet, unsigned int bladeId, GF_OBJ_HANDLE* handle, bool flag);
    void setupForEvent(unsigned int bladeId, bool flag);
    void setupForUi(unsigned int bladeId, VIEWCAM camera);

    // inline: no copy of it exists (event::ModelObj::setupModel builds one on the stack)
    GfInitParamBlade() : GfInitParam(4) {
        m_assetSetup = nullptr;
        pad_a0 = 0;
        m_weaponId = 0;
        m_bladeSet = -1;
        pad_90 = false;
        pad_91 = true;
        m_isAllWeapon = false;
        pad_a4 = false;
        pad_a5 = false;
        pad_84 = 1;
        m_cameraFade = 1;
    }
    // setupForParty: 1, and its bool argument
    // Switch 2 orders the fields otherwise (GfObjSetupBlade's constructor, isAllWeapon); the comments are in the
    // Switch 1 layout below. m_weaponId is at 0x7c (GfEvtModelBlade::create stores the default weapon there);
    // which of 0x87 and 0x88 is pad_a4 is not known
    unsigned int pad_a0;  // 0x78
    unsigned int m_weaponId;  // 0x7c
    // setupForParty: the blade set (GfObjSetupBlade::m_bladeSet takes it; -1 at first; the name is not the original's)
    int m_bladeSet;  // 0x80
    bool pad_90;  // 0x84
    bool pad_91;
    bool m_isAllWeapon;  // 0x86
    bool pad_a4;
    bool pad_a5;
};
}  // namespace gf

#endif
