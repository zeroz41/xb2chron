#ifndef CLASSES_GF_GFINITPARAMENWEAPON_H
#define CLASSES_GF_GFINITPARAMENWEAPON_H

#include "classes/gf/GfInitParam.h"
#include "gf/GfAppend.h"
#include "gf/GFATTACH.h"

namespace gf {
// table 0x7100B69FD0
class GfInitParamEnWeapon : public ::gf::GfInitParam {
public:
    // a setup to use instead of the factory's own (the name is not the original's). A member of each kind,
    // not of GfInitParam: the copy assignments copy it with the kind's own fields, apart from the base's
    // (GfInitParamDriver::operator=, GfObjSetupBlade's constructor)
    GfAssetSetup* m_assetSetup;
    virtual unsigned int getEnArrangeID() const;  // slot 2
#ifdef XC2_SW2
    // Switch 2: m_append right after m_assetSetup (0x78, GfObjFactory::createEnWeapon), then m_ownerHandle (0x100),
    // m_attach (0x108) and m_enArrangeId (0x10C, getEnArrangeID); where Switch 1's pad_90 went is not known
    GfAppend m_append;
    GF_OBJ_HANDLE* m_ownerHandle;
    GFATTACH m_attach;
    unsigned int m_enArrangeId;
#else
    unsigned char pad_90[0x98 - 0x90];
    // the weapon's model: createSetupParam takes its getMountIndex()
    GfAppend m_append;
    // what getEnArrangeID returns (the name is not the original's)
    unsigned int m_enArrangeId;
    // the enemy GfObjFactory::createEnWeapon hands GfAppendUtil::setupEnemy (the name is not the original's)
    GF_OBJ_HANDLE* m_ownerHandle;
    // the mount point GfObjFactory::createEnWeapon hands GfAppendUtil's setups (the name is not the original's)
    GFATTACH m_attach;
#endif
};
}  // namespace gf

#endif
