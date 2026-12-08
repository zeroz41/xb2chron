#include "plugin/Bdat.h"
#include "classes/gf/GfAllocator.h"
#include "classes/gf/GfDataBdat.h"
#include "classes/gf/TUnk_E23600.h"

namespace gf {

// Switch 2's TUnk_E23600 (BDAT_CHR_EnParamTable_MP): its own file, before gf_bdat_cond.cpp (its merged column
// handles end its .bss block, and GfBdatCond's singleton instance follows them)

// proposed names (lbl_7100F2AC50, lbl_7100F2AC58, lbl_7100F2AC60): the column handles bdatRefresh looks up
static unsigned char* s_memberHpMaxBase;
static unsigned char* s_memberStrengthBase;
static unsigned char* s_memberPowEtherBase;

unsigned int fn_710020BB80(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberHpMaxBase != nullptr && bdat.getIdTop() <= id && id < bdat.getIdTop() + bdat.getIdCount()) {
        return bdat.getValCheck(s_memberHpMaxBase, id, 3);
    }
    return 0;
}

unsigned int fn_710020BCB0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberStrengthBase != nullptr && bdat.getIdTop() <= id && id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberStrengthBase, id, 2);
    }
    return 0;
}

unsigned int fn_710020BDC0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberPowEtherBase != nullptr && bdat.getIdTop() <= id && id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberPowEtherBase, id, 2);
    }
    return 0;
}

TUnk_E23600::TUnk_E23600() {
    m_fpChrEnParamTable_MP = nullptr;
    bdatRefresh();
}

TUnk_E23600::~TUnk_E23600() {
    if (m_fpChrEnParamTable_MP != nullptr) {
        delete m_fpChrEnParamTable_MP;
        m_fpChrEnParamTable_MP = nullptr;
    }
}

void TUnk_E23600::bdatRefresh() {
    if (m_fpChrEnParamTable_MP != nullptr) {
        delete m_fpChrEnParamTable_MP;
        m_fpChrEnParamTable_MP = nullptr;
    }
    m_fpChrEnParamTable_MP = new (getAllocator(ALLOCATOR(1)), GF_NEW_FILE, GF_NEW_LINE, 8)
        CBdatWrapper(GfDataBdat::getFP(BDAT_CHR_EnParamTable_MP), true);
    s_memberHpMaxBase = m_fpChrEnParamTable_MP->getMember("HpMaxBase");
    s_memberStrengthBase = m_fpChrEnParamTable_MP->getMember("StrengthBase");
    s_memberPowEtherBase = m_fpChrEnParamTable_MP->getMember("PowEtherBase");
}

unsigned int TUnk_E23600::fn_710020C1B0(unsigned int id) const {
    return fn_710020BB80(*m_fpChrEnParamTable_MP, id);
}

unsigned int TUnk_E23600::fn_710020C1C0(unsigned int id) const {
    return fn_710020BCB0(*m_fpChrEnParamTable_MP, id);
}

unsigned int TUnk_E23600::fn_710020C1D0(unsigned int id) const {
    return fn_710020BDC0(*m_fpChrEnParamTable_MP, id);
}


} // namespace gf
