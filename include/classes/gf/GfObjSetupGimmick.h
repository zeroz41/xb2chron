#ifndef CLASSES_GF_GFOBJSETUPGIMMICK_H
#define CLASSES_GF_GFOBJSETUPGIMMICK_H

#include "mm/mtl/RTTI.h"
#include "classes/gf/GfObjSetup.h"
#include "mm/mtl/FixStr.h"
#include "classes/gf/GfInitParamGimmick.h"
#include "classes/gf/DataParamAcc.h"

namespace gf {
// table 0x7100B6A648
class GfObjSetupGimmick : public ::gf::GfObjSetup {
public:
    virtual const mm::mtl::RTTI* getRTTI() const { return &m_rtti; }  // slot 0
    virtual ~GfObjSetupGimmick() {}  // slot 1
    static mm::mtl::RTTI m_rtti;

    GfObjSetupGimmick(const GfInitParamGimmick& param);

    unsigned int pad_6c;
    // the state the object starts in: "S_idle" (the name is not the original's)
    mm::mtl::FixStr<32> m_stateName;
    // the parameter's m_name (createSetupParam copies it; GfObjUtil gives a named gimmick no model base name; the
    // name is not the original's)
    void* m_name;
    // true unless the gimmick's row has the "mapobjcol" bit of its "flag" column (GfObjFactory::createGmkMapObj
    // stores the bit cleared; the constructor sets it; the name is not the original's)
    bool m_noMapObjCol;
    // whether the object gets a target menu (GfComBehaviorGmk::createMenuObj returns early without it; the constructor
    // sets it, GmkMplusFieldGimmick::createGobInst sets it again; the name is not the original's)
    bool m_hasMenuObj;
    // Switch 2 only: whether the parameter's m_gimmickType is 2 or 3 (createSetupParam sets it, the constructor
    // clears it; the name is not the original's)
    bool m_isGimmickType2Or3;
};
}  // namespace gf

#endif
