#ifndef CLASSES_GF_TUNK_E23600_H
#define CLASSES_GF_TUNK_E23600_H

#include "classes/gf/IDataBdat.h"
#include "classes/mm/mtl/PtrSingleton.h"

class CBdatWrapper;
namespace gf { class TUnk_E23600; }

namespace gf {
// table 0x7100E23600. Placeholder name: a table class new in Switch 2 (no RTTI), laid out like its siblings
// (GfBdatCond, GfBdatChrEnParam): PtrSingleton at 0x0, IDataBdat at 0x8 (vtable +0x10 and +0x38, slots D1, D0,
// bdatRefresh), 0x18 bytes. GfDataBdat::initialize constructs it; its bdatRefresh reads table
// BDAT_CHR_EnParamTable_MP into a cached CBdatWrapper and looks up its columns "HpMaxBase", "StrengthBase" and
// "PowEtherBase". It may be a GfBdat class for that table (inferred, not a name).
class TUnk_E23600 : public ::mm::mtl::PtrSingleton< ::gf::TUnk_E23600>, public ::gf::IDataBdat {
public:
    TUnk_E23600();
    virtual ~TUnk_E23600();  // slot 0
    virtual void bdatRefresh();  // slot 2
    // Placeholder names: a row's "HpMaxBase", "StrengthBase" and "PowEtherBase" values (fn_710020BB80,
    // fn_710020BCB0 and fn_710020BDC0 on the table); fn_7100547730 reads them
    unsigned int fn_710020C1B0(unsigned int id) const;
    unsigned int fn_710020C1C0(unsigned int id) const;
    unsigned int fn_710020C1D0(unsigned int id) const;

    // the table's wrapper, from GfDataBdat::getFP(BDAT_CHR_EnParamTable_MP) (named as the siblings name theirs)
    CBdatWrapper* m_fpChrEnParamTable_MP;  // 0x10
};

// Placeholder names: the table's column getters, as gf::_gfbep's ChrEnParamTable getters read the same columns
// (0 for an unknown column or a row outside the table); only TUnk_E23600's members call them
unsigned int fn_710020BB80(const CBdatWrapper& bdat, unsigned int id);  // "HpMaxBase"
unsigned int fn_710020BCB0(const CBdatWrapper& bdat, unsigned int id);  // "StrengthBase"
unsigned int fn_710020BDC0(const CBdatWrapper& bdat, unsigned int id);  // "PowEtherBase"
}  // namespace gf

#endif
