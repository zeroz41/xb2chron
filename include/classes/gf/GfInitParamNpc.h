#ifndef CLASSES_GF_GFINITPARAMNPC_H
#define CLASSES_GF_GFINITPARAMNPC_H

#include "classes/gf/GfInitParam.h"

namespace gf {
// table 0x7100B3FB70
class GfInitParamNpc : public ::gf::GfInitParam {
public:
    // a setup to use instead of the factory's own (the name is not the original's). A member of each kind,
    // not of GfInitParam: the copy assignments copy it with the kind's own fields, apart from the base's
    // (GfInitParamDriver::operator=, GfObjSetupBlade's constructor)
    GfAssetSetup* m_assetSetup;
    // inline: no copy of it exists (GfObjFactory::createGmkNpc builds it on the stack)
    GfInitParamNpc() : GfInitParam(6), m_name(nullptr), m_mount() {
        m_assetSetup = nullptr;
        pad_90 = false;
        m_cameraFade = 1;
    }

    // Switch 2 moves pad_90 to the end (GfObjFactory::createGmkNpc's stack stores: m_name at 0x78, m_mount at
    // 0x80, pad_90 at 0x88; createNpc reads m_mount at 0x80); the names are not the original's
    void* m_name;  // createGmkNpc/createGmkBlade: the gimmick row's "name" (a common blade's debug name)
    // createGmkNpc: the gimmick row's "MountPoint", "MountObject" (and "MountPoint2", "MountObject2" in Ira); createNpc
    // hands the four on
    unsigned short m_mount[4];
    bool pad_90;
};
}  // namespace gf

#endif
