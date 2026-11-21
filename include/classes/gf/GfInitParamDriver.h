#ifndef CLASSES_GF_GFINITPARAMDRIVER_H
#define CLASSES_GF_GFINITPARAMDRIVER_H

#include "classes/gf/GfInitParam.h"
#include "mm/mtl/FixedVector.h"

namespace gf {
// table 0x7100B3FB20
class GfInitParamDriver : public ::gf::GfInitParam {
public:
    // a setup to use instead of the factory's own (the name is not the original's). A member of each kind,
    // not of GfInitParam: the copy assignments copy it with the kind's own fields, apart from the base's
    // (GfInitParamDriver::operator=, GfObjSetupBlade's constructor)
    GfAssetSetup* m_assetSetup;
    virtual bool isAllWeapon() const { return m_isAllWeapon; }  // slot 0
    // 2.0.0's symbols name it. What it does: creation type 3, object id driverId, pad_40 = 7, pad_81/pad_82 cleared,
    // m_bladeId = bladeId; when GfDataDriver::isIra(driverId) accepts the driver, m_bladeId becomes
    // GfDataDriver::getIraBlade(driverId, -1) instead.
    void setupForEventCS(unsigned int driverId, unsigned int bladeId);

    // inline: no copy of it exists (event::ModelObj::setupModel builds one on the stack)
    GfInitParamDriver() : GfInitParam(3), pad_98() {
        m_assetSetup = nullptr;
        pad_90 = 0;
        pad_1a0 = 0;
        m_isAllWeapon = false;
        pad_1a2 = false;
        pad_1a4 = 0;
        pad_1a8 = 1.0f;
        m_bladeId = 0;
        pad_84 = 1;
        pad_82 = 1;
    }

    // an element of pad_98: 8 bytes (GfAssetSetupDriverForUi::setup indexes it by 8): a weapon's slot, its id and
    // a blade id (the names are not the original's)
    struct Entry {
        signed char m_slot;  // the weapon's file slot, < 0: the element's index
        unsigned char m_weaponId;  // GfDataWeapon::getAsmWeaponType's argument
        unsigned char pad_2[0x4 - 0x2];
        unsigned short m_bladeId;  // makeAssetNameWpnType's "_bl<n>"
        unsigned char pad_6[0x8 - 0x6];
    };

#ifdef XC2_SW2
    // Switch 2 orders these otherwise (GfObjSetupDriver's constructor, setupForEventCS, isAllWeapon); the
    // comments are in the Switch 1 layout below. Which of 0x180 and 0x184 is pad_90 is not known (both zeroed).
    mm::mtl::FixedVector<Entry, 32> pad_98;  // 0x78
    unsigned int pad_90;  // 0x180
    unsigned int pad_1a4;
    float pad_1a8;  // 0x188
    unsigned int m_bladeId;  // 0x18c
    unsigned char pad_1a0;  // 0x190 (GfObjSetup::createSetupParam)
    bool m_isAllWeapon;  // 0x191
    bool pad_1a2;
    unsigned char pad_1a3;
#else
    unsigned int pad_90;
    // emptied by the (implicit) destructor: ModelObj::setupModel clears its size after making the driver
    mm::mtl::FixedVector<Entry, 32> pad_98;
    unsigned char pad_1a0;
    // what isAllWeapon returns (the name is not the original's)
    bool m_isAllWeapon;
    // GfGameEvent::createDriver sets it for an event's driver unless GfGameManager::isInMetJIJI
    bool pad_1a2;
    unsigned char pad_1a3;
    unsigned int pad_1a4;
    float pad_1a8;
    // the driver's blade: GfEvtModelDriver keeps it, reading the driver's own when it is 0 (the name is not the
    // original's)
    unsigned int m_bladeId;
#endif
};
}  // namespace gf

#endif
