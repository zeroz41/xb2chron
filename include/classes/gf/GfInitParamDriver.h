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
    // 2.0.0's symbols name it. What it does: creation type 3, object id driverId, m_layer = 7, m_fadeIn and
    // m_cameraFade cleared, m_bladeId = bladeId; when GfDataDriver::isIra(driverId) accepts the driver, m_bladeId
    // becomes GfDataDriver::getIraBlade(driverId, -1) instead.
    void setupForEventCS(unsigned int driverId, unsigned int bladeId);

    // inline: no copy of it exists (event::ModelObj::setupModel builds one on the stack)
    GfInitParamDriver() : GfInitParam(3), m_weapons() {
        m_assetSetup = nullptr;
        m_weaponId = 0;
        m_weaponType = 0;
        pad_1a8 = 1.0f;
        m_bladeId = 0;
        pad_1a0 = 0;
        m_isAllWeapon = false;
        pad_1a2 = false;
        pad_84 = 1;
        m_cameraFade = 1;
    }

    // an element of m_weapons: 8 bytes (GfAssetSetupDriverForUi::setup indexes it by 8): a weapon's slot, its id and
    // a blade id (the names are not the original's)
    struct Entry {
        signed char m_slot;  // the weapon's file slot, < 0: the element's index
        unsigned char m_weaponId;  // GfDataWeapon::getAsmWeaponType's argument
        unsigned char pad_2[0x4 - 0x2];
        unsigned short m_bladeId;  // makeAssetNameWpnType's "_bl<n>"
        unsigned char pad_6[0x8 - 0x6];
    };

    // Switch 2 orders these otherwise (GfObjSetupDriver's constructor, setupForEventCS, isAllWeapon); the
    // comments are in the Switch 1 layout below. Which of 0x180 and 0x184 is m_weaponId is not known (both zeroed).
    // the weapons the driver carries (the factory's weapon setup takes an all-weapon driver's blade and weapon
    // type from the first; GfAssetSetupDriverForUi::setup loads each one's file; the name is not the original's)
    mm::mtl::FixedVector<Entry, 32> m_weapons;  // 0x78
    // an all-weapon driver's weapon: createUiWeapon stores the equipped one, the factory's weapon setup looks one
    // up by m_weaponType when it is 0 (the name is not the original's)
    unsigned int m_weaponId;  // 0x180
    // the weapon type the factory's weapon setup picks the weapon by when m_weaponId is 0 (compared with
    // getPcWpnWpnType; the name is not the original's)
    unsigned int m_weaponType;
    float pad_1a8;  // 0x188
    unsigned int m_bladeId;  // 0x18c
    unsigned char pad_1a0;  // 0x190 (GfObjSetup::createSetupParam)
    bool m_isAllWeapon;  // 0x191
    bool pad_1a2;
    unsigned char pad_1a3;
};
}  // namespace gf

#endif
