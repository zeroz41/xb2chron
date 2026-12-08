#ifndef CLASSES_GF_GFBDATCHRENMP_H
#define CLASSES_GF_GFBDATCHRENMP_H

#include "classes/gf/IDataBdat.h"
#include "classes/mm/mtl/PtrSingleton.h"

class CBdatWrapper;
namespace gf { class GfBdatChrEnMP; }

namespace gf {
// GfBdatChrEnMP's column getters, out of line (placeholders; the column each reads in its comment)
unsigned int fn_71002011A0(const CBdatWrapper& bdat, unsigned int id);  // CHR_En_MP "ParamID"
unsigned int fn_71002012B0(const CBdatWrapper& bdat, unsigned int id);  // CHR_En_MP "ColliderShape"
unsigned int fn_71002013C0(const CBdatWrapper& bdat, unsigned int id);  // CHR_En_MP "ColliderID"
float fn_71002014D0(const CBdatWrapper& bdat, unsigned int id);  // CHR_En_MP "ColliderOffsetX"
float fn_71002015D0(const CBdatWrapper& bdat, unsigned int id);  // CHR_En_MP "ColliderOffsetZ"
float fn_71002016D0(const CBdatWrapper& bdat, unsigned int id);  // CHR_En_MP "ColliderOffsetY"
float fn_71002017D0(const CBdatWrapper& bdat, unsigned int id);  // CHR_En_MP "KnockBackResistivity"
float fn_71002018D0(const CBdatWrapper& bdat, unsigned int id);  // CHR_En_MP "FloatingHeight"
float fn_71002019D0(const CBdatWrapper& bdat, unsigned int id);  // CHR_En_MP "DownAsmSpeed"
unsigned int fn_7100201AD0(const CBdatWrapper& bdat, unsigned int id);  // CHR_En_MP "MoveSpeedMaxRev"
unsigned int fn_7100201BE0(const CBdatWrapper& bdat, unsigned int id);  // CHR_En_MP "HpMaxRev"
unsigned int fn_7100201CF0(const CBdatWrapper& bdat, unsigned int id);  // CHR_En_MP "StrengthRev"
unsigned int fn_7100201E00(const CBdatWrapper& bdat, unsigned int id);  // CHR_En_MP "PowEtherRev"
unsigned int fn_7100201F10(const CBdatWrapper& bdat, unsigned int id);  // CHR_En_MP "MPAiID"
unsigned int fn_7100202020(const CBdatWrapper& bdat, unsigned int id);  // CHR_En_MP "ArtsNum1Start"
unsigned int fn_7100202130(const CBdatWrapper& bdat, unsigned int id);  // CHR_En_MP "ArtsNum1End"
unsigned int fn_7100202240(const CBdatWrapper& bdat, unsigned int id);  // CHR_En_MP "ArtsNum2Start"
unsigned int fn_7100202350(const CBdatWrapper& bdat, unsigned int id);  // CHR_En_MP "ArtsNum2End"
unsigned int fn_7100202460(const CBdatWrapper& bdat, unsigned int id);  // CHR_En_MP "ArtsNum3Start"
unsigned int fn_7100202570(const CBdatWrapper& bdat, unsigned int id);  // CHR_En_MP "ArtsNum3End"
unsigned int fn_7100202680(const CBdatWrapper& bdat, unsigned int id);  // CHR_En_MP "ArtsNum4Start"
unsigned int fn_7100202790(const CBdatWrapper& bdat, unsigned int id);  // CHR_En_MP "ArtsNum4End"
unsigned int fn_71002028A0(const CBdatWrapper& bdat, unsigned int id);  // CHR_En_MP "ArtsNum5Start"
unsigned int fn_71002029B0(const CBdatWrapper& bdat, unsigned int id);  // CHR_En_MP "ArtsNum5End"
unsigned int fn_7100202AC0(const CBdatWrapper& bdat, unsigned int id);  // CHR_En_MP "ArtsNum6Start"
unsigned int fn_7100202BD0(const CBdatWrapper& bdat, unsigned int id);  // CHR_En_MP "ArtsNum6End"
unsigned int fn_7100202CE0(const CBdatWrapper& bdat, unsigned int id);  // CHR_En_MP "ArtsNum7Start"
unsigned int fn_7100202DF0(const CBdatWrapper& bdat, unsigned int id);  // CHR_En_MP "ArtsNum7End"
unsigned int fn_7100202F00(const CBdatWrapper& bdat, unsigned int id);  // CHR_En_MP "ArtsNum8Start"
unsigned int fn_7100203010(const CBdatWrapper& bdat, unsigned int id);  // CHR_En_MP "ArtsNum8End"
unsigned int fn_7100203120(const CBdatWrapper& bdat, unsigned int id);  // CHR_En_MP "ArtsNum9Start"
unsigned int fn_7100203230(const CBdatWrapper& bdat, unsigned int id);  // CHR_En_MP "ArtsNum9End"
unsigned int fn_7100203340(const CBdatWrapper& bdat, unsigned int id);  // CHR_En_MP "ArtsNum10Start"
unsigned int fn_7100203450(const CBdatWrapper& bdat, unsigned int id);  // CHR_En_MP "ArtsNum10End"
unsigned int fn_7100203560(const CBdatWrapper& bdat, unsigned int id);  // CHR_En_MP "ArtsNum11Start"
unsigned int fn_7100203670(const CBdatWrapper& bdat, unsigned int id);  // CHR_En_MP "ArtsNum11End"
unsigned int fn_7100203780(const CBdatWrapper& bdat, unsigned int id);  // CHR_En_MP "ArtsNum12Start"
unsigned int fn_7100203890(const CBdatWrapper& bdat, unsigned int id);  // CHR_En_MP "ArtsNum12End"
unsigned int fn_71002039A0(const CBdatWrapper& bdat, unsigned int id);  // CHR_En_MP "ArtsNum13Start"
unsigned int fn_7100203AB0(const CBdatWrapper& bdat, unsigned int id);  // CHR_En_MP "ArtsNum13End"
unsigned int fn_7100203BC0(const CBdatWrapper& bdat, unsigned int id);  // CHR_En_MP "ArtsNum14Start"
unsigned int fn_7100203CD0(const CBdatWrapper& bdat, unsigned int id);  // CHR_En_MP "ArtsNum14End"
unsigned int fn_7100203DE0(const CBdatWrapper& bdat, unsigned int id);  // CHR_En_MP "ArtsNum15Start"
unsigned int fn_7100203EF0(const CBdatWrapper& bdat, unsigned int id);  // CHR_En_MP "ArtsNum15End"
unsigned int fn_7100204000(const CBdatWrapper& bdat, unsigned int id);  // CHR_En_MP "ArtsNum16Start"
unsigned int fn_7100204110(const CBdatWrapper& bdat, unsigned int id);  // CHR_En_MP "ArtsNum16End"
unsigned int fn_7100204220(const CBdatWrapper& bdat, unsigned int id);  // MP_DropItem_Settings "DropItem1ID"
unsigned int fn_7100204330(const CBdatWrapper& bdat, unsigned int id);  // MP_DropItem_Settings "DropItem1Count"
unsigned int fn_7100204440(const CBdatWrapper& bdat, unsigned int id);  // MP_DropItem_Settings "DropItem1Percentage"
unsigned int fn_7100204550(const CBdatWrapper& bdat, unsigned int id);  // MP_DropItem_Settings "DropItem2ID"
unsigned int fn_7100204660(const CBdatWrapper& bdat, unsigned int id);  // MP_DropItem_Settings "DropItem2Count"
unsigned int fn_7100204770(const CBdatWrapper& bdat, unsigned int id);  // MP_DropItem_Settings "DropItem2Percentage"
unsigned int fn_7100204880(const CBdatWrapper& bdat, unsigned int id);  // MP_DropItem_Settings "DropItem3ID"
unsigned int fn_7100204990(const CBdatWrapper& bdat, unsigned int id);  // MP_DropItem_Settings "DropItem3Count"
unsigned int fn_7100204AA0(const CBdatWrapper& bdat, unsigned int id);  // MP_DropItem_Settings "DropItem3Percentage"

// the Switch 2 accessor of the CHR_En_MP and MP_DropItem_Settings tables (the class name is not the original's;
// vtable lbl_7100E23440, size 0x20, instance lbl_7100F2A7B8; GfBdatChrEnParam-like: the MP enemies' parameters)
// IDataBdat at 0x8 (GfDataBdat::initialize keeps it in its list)
class GfBdatChrEnMP : public ::mm::mtl::PtrSingleton< ::gf::GfBdatChrEnMP>, public ::gf::IDataBdat {
public:
    GfBdatChrEnMP();
    virtual ~GfBdatChrEnMP();  // slot 0
    virtual void bdatRefresh();  // slot 2
    void fn_7100204C40();  // deletes the tables' wrappers (the role of GfBdatChrEnParam::destroyFP)
    // opens the tables (inline: no copy is left; the name is not the original's)
    void createFP();
    // the last CHR_En_MP row whose ParamID column (fn_71002011A0) is paramId, -1 if none
    int fn_7100205400(unsigned int paramId) const;
    unsigned int fn_71002054B0(unsigned int id) const;  // CHR_En_MP "ColliderShape"
    unsigned int fn_71002054C0(unsigned int id) const;  // CHR_En_MP "ColliderID"
    float fn_71002054D0(unsigned int id) const;  // CHR_En_MP "ColliderOffsetX"
    float fn_71002054E0(unsigned int id) const;  // CHR_En_MP "ColliderOffsetZ"
    float fn_71002054F0(unsigned int id) const;  // CHR_En_MP "ColliderOffsetY"
    float fn_7100205500(unsigned int id) const;  // CHR_En_MP "KnockBackResistivity"
    float fn_7100205510(unsigned int id) const;  // CHR_En_MP "FloatingHeight"
    float fn_7100205520(unsigned int id) const;  // CHR_En_MP "DownAsmSpeed"
    unsigned int fn_7100205530(unsigned int id) const;  // CHR_En_MP "MoveSpeedMaxRev"
    unsigned int fn_7100205540(unsigned int id) const;  // CHR_En_MP "HpMaxRev"
    unsigned int fn_7100205550(unsigned int id) const;  // CHR_En_MP "StrengthRev"
    unsigned int fn_7100205560(unsigned int id) const;  // CHR_En_MP "PowEtherRev"
    unsigned int fn_7100205570(unsigned int id) const;  // CHR_En_MP "MPAiID"
    unsigned int fn_7100205580(unsigned int id) const;  // CHR_En_MP "ArtsNum1Start"
    unsigned int fn_7100205590(unsigned int id) const;  // CHR_En_MP "ArtsNum1End"
    unsigned int fn_71002055A0(unsigned int id) const;  // CHR_En_MP "ArtsNum2Start"
    unsigned int fn_71002055B0(unsigned int id) const;  // CHR_En_MP "ArtsNum2End"
    unsigned int fn_71002055C0(unsigned int id) const;  // CHR_En_MP "ArtsNum3Start"
    unsigned int fn_71002055D0(unsigned int id) const;  // CHR_En_MP "ArtsNum3End"
    unsigned int fn_71002055E0(unsigned int id) const;  // CHR_En_MP "ArtsNum4Start"
    unsigned int fn_71002055F0(unsigned int id) const;  // CHR_En_MP "ArtsNum4End"
    unsigned int fn_7100205600(unsigned int id) const;  // CHR_En_MP "ArtsNum5Start"
    unsigned int fn_7100205610(unsigned int id) const;  // CHR_En_MP "ArtsNum5End"
    unsigned int fn_7100205620(unsigned int id) const;  // CHR_En_MP "ArtsNum6Start"
    unsigned int fn_7100205630(unsigned int id) const;  // CHR_En_MP "ArtsNum6End"
    unsigned int fn_7100205640(unsigned int id) const;  // CHR_En_MP "ArtsNum7Start"
    unsigned int fn_7100205650(unsigned int id) const;  // CHR_En_MP "ArtsNum7End"
    unsigned int fn_7100205660(unsigned int id) const;  // CHR_En_MP "ArtsNum8Start"
    unsigned int fn_7100205670(unsigned int id) const;  // CHR_En_MP "ArtsNum8End"
    unsigned int fn_7100205680(unsigned int id) const;  // CHR_En_MP "ArtsNum9Start"
    unsigned int fn_7100205690(unsigned int id) const;  // CHR_En_MP "ArtsNum9End"
    unsigned int fn_71002056A0(unsigned int id) const;  // CHR_En_MP "ArtsNum10Start"
    unsigned int fn_71002056B0(unsigned int id) const;  // CHR_En_MP "ArtsNum10End"
    unsigned int fn_71002056C0(unsigned int id) const;  // CHR_En_MP "ArtsNum11Start"
    unsigned int fn_71002056D0(unsigned int id) const;  // CHR_En_MP "ArtsNum11End"
    unsigned int fn_71002056E0(unsigned int id) const;  // CHR_En_MP "ArtsNum12Start"
    unsigned int fn_71002056F0(unsigned int id) const;  // CHR_En_MP "ArtsNum12End"
    unsigned int fn_7100205700(unsigned int id) const;  // CHR_En_MP "ArtsNum13Start"
    unsigned int fn_7100205710(unsigned int id) const;  // CHR_En_MP "ArtsNum13End"
    unsigned int fn_7100205720(unsigned int id) const;  // CHR_En_MP "ArtsNum14Start"
    unsigned int fn_7100205730(unsigned int id) const;  // CHR_En_MP "ArtsNum14End"
    unsigned int fn_7100205740(unsigned int id) const;  // CHR_En_MP "ArtsNum15Start"
    unsigned int fn_7100205750(unsigned int id) const;  // CHR_En_MP "ArtsNum15End"
    unsigned int fn_7100205760(unsigned int id) const;  // CHR_En_MP "ArtsNum16Start"
    unsigned int fn_7100205770(unsigned int id) const;  // CHR_En_MP "ArtsNum16End"
    unsigned int fn_7100205780(unsigned int id) const;  // MP_DropItem_Settings "DropItem1ID"
    unsigned int fn_7100205790(unsigned int id) const;  // MP_DropItem_Settings "DropItem1Count"
    unsigned int fn_71002057A0(unsigned int id) const;  // MP_DropItem_Settings "DropItem1Percentage"
    unsigned int fn_71002057B0(unsigned int id) const;  // MP_DropItem_Settings "DropItem2ID"
    unsigned int fn_71002057C0(unsigned int id) const;  // MP_DropItem_Settings "DropItem2Count"
    unsigned int fn_71002057D0(unsigned int id) const;  // MP_DropItem_Settings "DropItem2Percentage"
    unsigned int fn_71002057E0(unsigned int id) const;  // MP_DropItem_Settings "DropItem3ID"
    unsigned int fn_71002057F0(unsigned int id) const;  // MP_DropItem_Settings "DropItem3Count"
    unsigned int fn_7100205800(unsigned int id) const;  // MP_DropItem_Settings "DropItem3Percentage"

    CBdatWrapper* m_fpChrEnMP;  // 0x10, CHR_En_MP
    CBdatWrapper* m_fpMPDropItemSettings;  // 0x18, MP_DropItem_Settings
};
static_assert(sizeof(GfBdatChrEnMP) == 0x20, "D0 deletes 0x20 bytes");
}  // namespace gf

#endif
