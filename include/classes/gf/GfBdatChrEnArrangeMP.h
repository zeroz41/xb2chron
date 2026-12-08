#ifndef CLASSES_GF_GFBDATCHRENARRANGEMP_H
#define CLASSES_GF_GFBDATCHRENARRANGEMP_H

#include "classes/gf/IDataBdat.h"
#include "classes/mm/mtl/PtrSingleton.h"

class CBdatWrapper;
namespace gf { class GfBdatChrEnArrangeMP; }

namespace gf {
// GfBdatChrEnArrangeMP's column getters, out of line (placeholders; the column each reads in its comment)
unsigned int fn_71002004B0(const CBdatWrapper& bdat, unsigned int id);  // CHR_EnArrange_MP "ArrangeID"
unsigned int fn_71002005C0(const CBdatWrapper& bdat, unsigned int id);  // CHR_EnArrange_MP "Name"
unsigned int fn_71002006D0(const CBdatWrapper& bdat, unsigned int id);  // CHR_EnArrange_MP "Lv"
unsigned int fn_71002007E0(const CBdatWrapper& bdat, unsigned int id);  // CHR_EnArrange_MP "Scale"
unsigned int fn_71002008F0(const CBdatWrapper& bdat, unsigned int id);  // CHR_EnArrange_MP "ChrSize"
unsigned int fn_7100200A00(const CBdatWrapper& bdat, unsigned int id);  // CHR_EnArrange_MP "ParamRev"
unsigned int fn_7100200B10(const CBdatWrapper& bdat, unsigned int id);  // CHR_EnArrange_MP "DropEtherID"
unsigned int fn_7100200C20(const CBdatWrapper& bdat, unsigned int id);  // CHR_EnArrange_MP "DropItemSettingsID"

// the Switch 2 accessor of the CHR_EnArrange_MP table (the class name is not the original's; vtable lbl_7100E233D0,
// size 0x18, instance lbl_7100F2A768; GfBdatChrEnArrange-like: the MP enemies' arrangement rows)
// IDataBdat at 0x8 (GfDataBdat::initialize keeps it in its list)
class GfBdatChrEnArrangeMP : public ::mm::mtl::PtrSingleton< ::gf::GfBdatChrEnArrangeMP>, public ::gf::IDataBdat {
public:
    GfBdatChrEnArrangeMP();
    virtual ~GfBdatChrEnArrangeMP();  // slot 0
    virtual void bdatRefresh();  // slot 2
    // delete / open the table's wrapper (inline: no copy of either is left; the names are not the original's)
    void destroyFP();
    void createFP();
    unsigned int fn_7100201090() const;  // CHR_EnArrange_MP first id
    unsigned int fn_71002010A0() const;  // CHR_EnArrange_MP end id
    unsigned int fn_71002010E0(unsigned int id) const;  // CHR_EnArrange_MP "ArrangeID"
    unsigned int fn_71002010F0(unsigned int id) const;  // CHR_EnArrange_MP "Name"
    unsigned int fn_7100201100(unsigned int id) const;  // CHR_EnArrange_MP "Lv"
    unsigned int fn_7100201110(unsigned int id) const;  // CHR_EnArrange_MP "Scale"
    unsigned int fn_7100201120(unsigned int id) const;  // CHR_EnArrange_MP "ChrSize"
    unsigned int fn_7100201130(unsigned int id) const;  // CHR_EnArrange_MP "ParamRev"
    unsigned int fn_7100201140(unsigned int id) const;  // CHR_EnArrange_MP "DropEtherID"
    unsigned int fn_7100201150(unsigned int id) const;  // CHR_EnArrange_MP "DropItemSettingsID"

    CBdatWrapper* m_fpChrEnArrangeMP;  // 0x10, CHR_EnArrange_MP
};
static_assert(sizeof(GfBdatChrEnArrangeMP) == 0x18, "D0 deletes 0x18 bytes");
}  // namespace gf

#endif
