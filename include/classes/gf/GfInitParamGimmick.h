#ifndef CLASSES_GF_GFINITPARAMGIMMICK_H
#define CLASSES_GF_GFINITPARAMGIMMICK_H

#include "classes/gf/GfInitParam.h"

namespace gf {
// table 0x7100B69F80
class GfInitParamGimmick : public ::gf::GfInitParam {
public:
    // a setup to use instead of the factory's own (the name is not the original's). A member of each kind,
    // not of GfInitParam: the copy assignments copy it with the kind's own fields, apart from the base's
    // (GfInitParamDriver::operator=, GfObjSetupBlade's constructor)
    GfAssetSetup* m_assetSetup;
    // inline: no copy of it exists (GfObjFactory's createGmk* build it on the stack)
    GfInitParamGimmick() : GfInitParam(8), m_name(nullptr), m_bigObj(0) {
        m_assetSetup = nullptr;
        m_gimmickType = GimmickType(0);
    }

    // the gimmick's name, its row's "name" column (a BDAT string: GfObjFactory's createGmkMapObj and createGmkEvent);
    // createSetupParam copies it into the setup (the name is not the original's)
    void* m_name;
    // whether the gimmick's resource row has the "BigObj" bit of its "flag" column (GfObjFactory::createGmkMapObj;
    // the name is not the original's)
    unsigned char m_bigObj;
};
}  // namespace gf

#endif
