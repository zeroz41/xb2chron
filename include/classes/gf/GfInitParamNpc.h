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
    GfInitParamNpc() : GfInitParam(6), pad_98(nullptr), pad_a0() {
        m_assetSetup = nullptr;
        pad_90 = false;
        m_cameraFade = 1;
    }

    // Switch 2 moves pad_90 to the end (GfObjFactory::createGmkNpc's stack stores: pad_98 at 0x78, pad_a0 at
    // 0x80, pad_90 at 0x88; createNpc reads pad_a0 at 0x80); the comments are in the Switch 1 layout below
    void* pad_98;
    unsigned short pad_a0[4];
    bool pad_90;
};
}  // namespace gf

#endif
