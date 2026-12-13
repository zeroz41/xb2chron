#ifndef CLASSES_GF_GFASSETSETUPDRIVER_H
#define CLASSES_GF_GFASSETSETUPDRIVER_H

#include "mm/mtl/RTTI.h"
#include "classes/gf/GfAssetSetup.h"

namespace gf { class GF_ASSET_HANDLE; }
namespace gf { enum GfAssetType : int; }
namespace gf { class GfInitParamDriver; }
namespace gf { class GfAssetFilesInfo; }

namespace gf {
// table 0x7100B437D8
class GfAssetSetupDriver : public ::gf::GfAssetSetup {
public:
    GfAssetSetupDriver();
    virtual const mm::mtl::RTTI* getRTTI() const { return &m_rtti; }  // slot 0
    virtual ~GfAssetSetupDriver() {}  // slot 1
    virtual const char* getMdlFile(gf::GfAssetType type);  // slot 4
    virtual const char* getArcFile(gf::GfAssetType type);  // slot 5
    virtual const char* getMotFile(gf::GfAssetType type);  // slot 6
    virtual const char* getEfpFile(gf::GfAssetType type);  // slot 11
    virtual const char* getEabFile(gf::GfAssetType type);  // slot 12
    virtual const char* getEfbFile(gf::GfAssetType type);  // slot 13
    virtual const char* getEfTailFile(gf::GfAssetType type);  // slot 14
    virtual const char* getStpFile(gf::GfAssetType type);  // slot 15
    virtual int getMdlSlot() const;  // slot 19
    virtual int getArcSlot() const;  // slot 20
    virtual int getMotSlot() const;  // slot 21
    virtual int getEfpSlot() const;  // slot 26
    virtual int getEabSlot() const;  // slot 27
    virtual int getEfbSlot() const;  // slot 28
    virtual int getStpSlot() const;  // slot 29
    virtual const char* getPath() const;  // slot 33
    virtual GfAssetType getAssetType() const;  // slot 39
    virtual void setup(gf::GF_ASSET_HANDLE*, gf::GfInitParamDriver const&);  // slot 40
    virtual GfAssetType getAssetTypeMot() const;  // slot 41 (1.0.0's symbols name it)
    virtual GfAssetType getAssetTypeEvtMot() const;  // slot 42
    static mm::mtl::RTTI m_rtti;
    // the weapon type's added animation name with "_bl<blade>" for the asset name; false without one (1.0.0's
    // symbols name it)
    static bool makeAssetNameWpnType(mm::mtl::FixStr<128>& name, GfAssetType type, unsigned int driver,
                                     unsigned int weaponType, unsigned int blade);
    // the weapon type's added animation name with "_<attribute file name>" for the effect asset name; false without
    // one (2.0.0's symbols name it; blade is not read, the parameter names are not the original's)
    static bool makeAssetNameWpnTypeEff(mm::mtl::FixStr<128>& name, GfAssetType type, unsigned int driver,
                                        unsigned int weaponType, unsigned int blade, unsigned int attribute);
    // for an Ira driver: the "IraD" and "IraB" SE packs (CHR_Dr's Ira SE files, slots 54 and 55) named after the
    // driver's model (1.0.0's symbols name it; void is inferred)
    void requestIraSePackFile(GfAssetFilesInfo& info);

    int pad_1fc;  // the constructor sets -1
};
}  // namespace gf

#endif
