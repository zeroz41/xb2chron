#ifndef CLASSES_GF_GFINITPARAMWEAPON_H
#define CLASSES_GF_GFINITPARAMWEAPON_H

#include "classes/gf/GfInitParam.h"
#include "gf/GfAppend.h"
#include "classes/gf/GfAppendHandles.h"

namespace gf {
// table 0x7100B3FBC0
class GfInitParamWeapon : public ::gf::GfInitParam {
public:
    // a setup to use instead of the factory's own (the name is not the original's). A member of each kind,
    // not of GfInitParam: the copy assignments copy it with the kind's own fields, apart from the base's
    // (GfInitParamDriver::operator=, GfObjSetupBlade's constructor)
    GfAssetSetup* m_assetSetup;
    void setupForEvent(unsigned int driverId, unsigned int bladeId);
    void setupForEventBlade(unsigned int weaponId, GF_OBJ_HANDLE* handle);
    void setupBladeForEventRightCS(unsigned int bladeId);
    void setupBladeForEventLeftCS(unsigned int bladeId);

    // inline: no copy of it exists (event::ModelObj::setupModel builds one on the stack)
    GfInitParamWeapon()
        : GfInitParam(10, 6), m_assetSetup(nullptr), m_append(), m_handles(),
          m_driverHandle(reinterpret_cast<GF_OBJ_HANDLE*>(-1)), m_attach(0), m_bladeSet(-1), m_driverId(0), m_bladeId(0),
          pad_90(false), pad_91(false), m_rightOnly(false), m_leftOnly(false), m_noDriver(false) {}

    // Switch 2 orders the fields otherwise (GfObjFactory::createUiWeapon's stack stores, setupForEventBlade,
    // setupBladeForEvent*CS, GfGameEvent::createWeapon); the comments are in the Switch 1 layout below.
    // GfObjFactory::createDriverWeapon stores the driver's bdat id (m_driverId) at 0x1c0 and reads m_attach at 0x1b8
    // 0x78: the append the weapon is made from (createDriverWeapon stores each of the driver's appends in turn; the weapon's asset
    // setup copies it into its m_append; the name is not the original's)
    GfAppend m_append;
    // 0x100: the handles createDriverWeapon/createEnemyBladeWeapon fill when the mount has none (the name is not the
    // original's)
    GfAppendHandles m_handles;
    // 0x1b0: the driver the weapon is for, -1 for none: GfObjFactory::createDriverWeapon reads its driver id and
    // blade from it and sets up its party blade (the factory's driver weapons and execRebuildPartyWeapon pass the
    // driver; the name is not the original's)
    GF_OBJ_HANDLE* m_driverHandle;
    // 0x1b8: the attach point createDriverWeapon and createEnemyBladeWeapon set up and mount at (their GFATTACH;
    // the name is not the original's)
    unsigned int m_attach;
    // 0x1bc: the driver's blade set createDriverWeapon asks DataParamAcc::getBlade for when m_bladeId is 0; -1 by
    // default (execRebuildPartyWeapon passes its request's blade index; the name is not the original's)
    int m_bladeSet;
    // 0x1c0: the driver's BDAT id (createDriverWeapon stores it from m_driverHandle, reads it with DataParamAcc of
    // type 3; GfEvtModelWeapon's constructor keeps it; the name is not the original's)
    unsigned int m_driverId;
    unsigned int m_bladeId;  // 0x1c4: the blade (setup and the factory store a blade ID; the name is not the original's)
    bool pad_90;  // 0x1c8
    bool pad_91;
    // 0x1ca: make only the right weapon (the driver's first append): setupBladeForEventRightCS sets it,
    // fn_710060ACC0 then creates append 0 alone (the name is not the original's)
    bool m_rightOnly;
    // 0x1cb: make only the left weapon (append 1): setupBladeForEventLeftCS sets it (the name is not the original's)
    bool m_leftOnly;
    // createEnemyBladeWeapon sets the blade up with no driver when set (the name is not the original's)
    bool m_noDriver;
};
}  // namespace gf

#endif
