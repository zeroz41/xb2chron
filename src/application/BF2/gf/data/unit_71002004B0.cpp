#include "classes/gf/GfBdatChrEnArrangeMP.h"
#include "plugin/Bdat.h"
#include "classes/gf/GfAllocator.h"
#include "classes/gf/GfDataBdat.h"

namespace gf {

// GfBdatChrEnArrangeMP's column handles (the names are not the original's: table + column string)
static unsigned char* s_memberChrEnArrangeMPArrangeID;  // lbl_7100F2A770, CHR_EnArrange_MP "ArrangeID"
static unsigned char* s_memberChrEnArrangeMPName;  // lbl_7100F2A778, CHR_EnArrange_MP "Name"
static unsigned char* s_memberChrEnArrangeMPDebug_Name;  // lbl_7100F2A780, CHR_EnArrange_MP "Debug_Name"
static unsigned char* s_memberChrEnArrangeMPLv;  // lbl_7100F2A788, CHR_EnArrange_MP "Lv"
static unsigned char* s_memberChrEnArrangeMPScale;  // lbl_7100F2A790, CHR_EnArrange_MP "Scale"
static unsigned char* s_memberChrEnArrangeMPChrSize;  // lbl_7100F2A798, CHR_EnArrange_MP "ChrSize"
static unsigned char* s_memberChrEnArrangeMPParamRev;  // lbl_7100F2A7A0, CHR_EnArrange_MP "ParamRev"
static unsigned char* s_memberChrEnArrangeMPDropEtherID;  // lbl_7100F2A7A8, CHR_EnArrange_MP "DropEtherID"
static unsigned char* s_memberChrEnArrangeMPDropItemSettingsID;  // lbl_7100F2A7B0, CHR_EnArrange_MP "DropItemSettingsID"

// per column: init looks its handle up, get reads a row's value (the init names are not the original's; the
// out-of-line getters are placeholders)
// CHR_EnArrange_MP "ArrangeID"
void initChrEnArrangeMPArrangeID(const CBdatWrapper& bdat) {
    s_memberChrEnArrangeMPArrangeID = bdat.getMember("ArrangeID");
}

unsigned int fn_71002004B0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrEnArrangeMPArrangeID != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberChrEnArrangeMPArrangeID, id, 2);
    }
    return 0;
}

// CHR_EnArrange_MP "Name"
void initChrEnArrangeMPName(const CBdatWrapper& bdat) {
    s_memberChrEnArrangeMPName = bdat.getMember("Name");
}

unsigned int fn_71002005C0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrEnArrangeMPName != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberChrEnArrangeMPName, id, 2);
    }
    return 0;
}

// CHR_EnArrange_MP "Debug_Name" (no getter is left: none reads it)
void initChrEnArrangeMPDebug_Name(const CBdatWrapper& bdat) {
    s_memberChrEnArrangeMPDebug_Name = bdat.getMember("Debug_Name");
}

// CHR_EnArrange_MP "Lv"
void initChrEnArrangeMPLv(const CBdatWrapper& bdat) {
    s_memberChrEnArrangeMPLv = bdat.getMember("Lv");
}

unsigned int fn_71002006D0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrEnArrangeMPLv != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned char)bdat.getValCheck(s_memberChrEnArrangeMPLv, id, 1);
    }
    return 0;
}

// CHR_EnArrange_MP "Scale"
void initChrEnArrangeMPScale(const CBdatWrapper& bdat) {
    s_memberChrEnArrangeMPScale = bdat.getMember("Scale");
}

unsigned int fn_71002007E0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrEnArrangeMPScale != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberChrEnArrangeMPScale, id, 2);
    }
    return 0;
}

// CHR_EnArrange_MP "ChrSize"
void initChrEnArrangeMPChrSize(const CBdatWrapper& bdat) {
    s_memberChrEnArrangeMPChrSize = bdat.getMember("ChrSize");
}

unsigned int fn_71002008F0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrEnArrangeMPChrSize != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned char)bdat.getValCheck(s_memberChrEnArrangeMPChrSize, id, 1);
    }
    return 0;
}

// CHR_EnArrange_MP "ParamRev"
void initChrEnArrangeMPParamRev(const CBdatWrapper& bdat) {
    s_memberChrEnArrangeMPParamRev = bdat.getMember("ParamRev");
}

unsigned int fn_7100200A00(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrEnArrangeMPParamRev != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberChrEnArrangeMPParamRev, id, 2);
    }
    return 0;
}

// CHR_EnArrange_MP "DropEtherID"
void initChrEnArrangeMPDropEtherID(const CBdatWrapper& bdat) {
    s_memberChrEnArrangeMPDropEtherID = bdat.getMember("DropEtherID");
}

unsigned int fn_7100200B10(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrEnArrangeMPDropEtherID != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberChrEnArrangeMPDropEtherID, id, 2);
    }
    return 0;
}

// CHR_EnArrange_MP "DropItemSettingsID"
void initChrEnArrangeMPDropItemSettingsID(const CBdatWrapper& bdat) {
    s_memberChrEnArrangeMPDropItemSettingsID = bdat.getMember("DropItemSettingsID");
}

unsigned int fn_7100200C20(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrEnArrangeMPDropItemSettingsID != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberChrEnArrangeMPDropItemSettingsID, id, 2);
    }
    return 0;
}

// deletes the table's wrapper (the dtor and bdatRefresh inline it)
inline void GfBdatChrEnArrangeMP::destroyFP() {
    if (m_fpChrEnArrangeMP != nullptr) {
        delete m_fpChrEnArrangeMP;
        m_fpChrEnArrangeMP = nullptr;
    }
}

// opens the table (bdatRefresh inlines it)
inline void GfBdatChrEnArrangeMP::createFP() {
    m_fpChrEnArrangeMP = new (getAllocator(ALLOCATOR(1)), GF_NEW_FILE, GF_NEW_LINE, 8) CBdatWrapper(GfDataBdat::getFP(BDAT_CHR_EnArrange_MP));
}

GfBdatChrEnArrangeMP::GfBdatChrEnArrangeMP() {
    m_fpChrEnArrangeMP = nullptr;
    bdatRefresh();
}

GfBdatChrEnArrangeMP::~GfBdatChrEnArrangeMP() {
    destroyFP();
}

void GfBdatChrEnArrangeMP::bdatRefresh() {
    destroyFP();
    createFP();
    initChrEnArrangeMPArrangeID(*m_fpChrEnArrangeMP);
    initChrEnArrangeMPName(*m_fpChrEnArrangeMP);
    initChrEnArrangeMPDebug_Name(*m_fpChrEnArrangeMP);
    initChrEnArrangeMPLv(*m_fpChrEnArrangeMP);
    initChrEnArrangeMPScale(*m_fpChrEnArrangeMP);
    initChrEnArrangeMPChrSize(*m_fpChrEnArrangeMP);
    initChrEnArrangeMPParamRev(*m_fpChrEnArrangeMP);
    initChrEnArrangeMPDropEtherID(*m_fpChrEnArrangeMP);
    initChrEnArrangeMPDropItemSettingsID(*m_fpChrEnArrangeMP);
}

// CHR_EnArrange_MP first id
unsigned int GfBdatChrEnArrangeMP::fn_7100201090() const {
    return Bdat::getIdTop(m_fpChrEnArrangeMP->m_fp);
}

// CHR_EnArrange_MP end id
unsigned int GfBdatChrEnArrangeMP::fn_71002010A0() const {
    return Bdat::getIdTop(m_fpChrEnArrangeMP->m_fp) + Bdat::getIdCount(m_fpChrEnArrangeMP->m_fp);
}

// CHR_EnArrange_MP "ArrangeID"
unsigned int GfBdatChrEnArrangeMP::fn_71002010E0(unsigned int id) const {
    return fn_71002004B0(*m_fpChrEnArrangeMP, id);
}

// CHR_EnArrange_MP "Name"
unsigned int GfBdatChrEnArrangeMP::fn_71002010F0(unsigned int id) const {
    return fn_71002005C0(*m_fpChrEnArrangeMP, id);
}

// CHR_EnArrange_MP "Lv"
unsigned int GfBdatChrEnArrangeMP::fn_7100201100(unsigned int id) const {
    return fn_71002006D0(*m_fpChrEnArrangeMP, id);
}

// CHR_EnArrange_MP "Scale"
unsigned int GfBdatChrEnArrangeMP::fn_7100201110(unsigned int id) const {
    return fn_71002007E0(*m_fpChrEnArrangeMP, id);
}

// CHR_EnArrange_MP "ChrSize"
unsigned int GfBdatChrEnArrangeMP::fn_7100201120(unsigned int id) const {
    return fn_71002008F0(*m_fpChrEnArrangeMP, id);
}

// CHR_EnArrange_MP "ParamRev"
unsigned int GfBdatChrEnArrangeMP::fn_7100201130(unsigned int id) const {
    return fn_7100200A00(*m_fpChrEnArrangeMP, id);
}

// CHR_EnArrange_MP "DropEtherID"
unsigned int GfBdatChrEnArrangeMP::fn_7100201140(unsigned int id) const {
    return fn_7100200B10(*m_fpChrEnArrangeMP, id);
}

// CHR_EnArrange_MP "DropItemSettingsID"
unsigned int GfBdatChrEnArrangeMP::fn_7100201150(unsigned int id) const {
    return fn_7100200C20(*m_fpChrEnArrangeMP, id);
}
}  // namespace gf
