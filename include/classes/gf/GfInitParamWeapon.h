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
#ifdef XC2_SW2
    GfInitParamWeapon()
        : GfInitParam(10, 6), m_assetSetup(nullptr), pad_98(), pad_130(), pad_120(reinterpret_cast<GF_OBJ_HANDLE*>(-1)),
          pad_1e4(0), pad_94(-1), pad_128(0), pad_12c(0), pad_90(false), pad_91(false), pad_1e0(false),
          pad_1e1(false), pad_1e8(false) {}

    // Switch 2 orders the fields otherwise (GfObjFactory::createUiWeapon's stack stores, setupForEventBlade,
    // setupBladeForEvent*CS, GfGameEvent::createWeapon); the comments are in the Switch 1 layout below.
    // GfObjFactory::createDriverWeapon stores the driver's bdat id (pad_128) at 0x1c0 and reads pad_1e4 at 0x1b8
    GfAppend pad_98;  // 0x78
    GfAppendHandles pad_130;  // 0x100
    GF_OBJ_HANDLE* pad_120;  // 0x1b0
    unsigned int pad_1e4;  // 0x1b8
    int pad_94;  // 0x1bc
    unsigned int pad_128;  // 0x1c0
    unsigned int pad_12c;  // 0x1c4
    bool pad_90;  // 0x1c8
    bool pad_91;
    bool pad_1e0;  // 0x1ca
    bool pad_1e1;
    bool pad_1e8;
#else
    GfInitParamWeapon()
        : GfInitParam(10, 6), m_assetSetup(nullptr), pad_90(false), pad_91(false), pad_94(-1), pad_98(),
          pad_120(reinterpret_cast<GF_OBJ_HANDLE*>(-1)), pad_128(0), pad_12c(0), pad_130(), pad_1e0(false),
          pad_1e1(false), pad_1e4(0), pad_1e8(false) {}

    // setupForEventBlade clears it
    bool pad_90;
    bool pad_91;
    unsigned char pad_92[0x94 - 0x92];
    int pad_94;
    GfAppend pad_98;
    GF_OBJ_HANDLE* pad_120;
    unsigned int pad_128;
    // a blade id: GfGameEvent::createWeapon gives blade 1011 its default weapon (GfBdatChrBl::getChrBlDefWeapon)
    // in event 10345
    unsigned int pad_12c;
    GfAppendHandles pad_130;
    // set by setupBladeForEventRightCS and setupBladeForEventLeftCS
    bool pad_1e0;
    bool pad_1e1;
    unsigned char pad_1e2[0x1e4 - 0x1e2];
    unsigned int pad_1e4;
    bool pad_1e8;
#endif
};
}  // namespace gf

#endif
