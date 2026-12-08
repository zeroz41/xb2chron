#include "classes/gf/GfBdatChrEnMP.h"
#include "plugin/Bdat.h"
#include "classes/gf/GfAllocator.h"
#include "classes/gf/GfDataBdat.h"

namespace gf {

// GfBdatChrEnMP's column handles (the names are not the original's: table + column string)
static unsigned char* s_memberChrEnMPParamID;  // lbl_7100F2A7C0, CHR_En_MP "ParamID"
static unsigned char* s_memberChrEnMPColliderShape;  // lbl_7100F2A7C8, CHR_En_MP "ColliderShape"
static unsigned char* s_memberChrEnMPColliderID;  // lbl_7100F2A7D0, CHR_En_MP "ColliderID"
static unsigned char* s_memberChrEnMPColliderOffsetX;  // lbl_7100F2A7D8, CHR_En_MP "ColliderOffsetX"
static unsigned char* s_memberChrEnMPColliderOffsetZ;  // lbl_7100F2A7E0, CHR_En_MP "ColliderOffsetZ"
static unsigned char* s_memberChrEnMPColliderOffsetY;  // lbl_7100F2A7E8, CHR_En_MP "ColliderOffsetY"
static unsigned char* s_memberChrEnMPKnockBackResistivity;  // lbl_7100F2A7F0, CHR_En_MP "KnockBackResistivity"
static unsigned char* s_memberChrEnMPFloatingHeight;  // lbl_7100F2A7F8, CHR_En_MP "FloatingHeight"
static unsigned char* s_memberChrEnMPDownAsmSpeed;  // lbl_7100F2A800, CHR_En_MP "DownAsmSpeed"
static unsigned char* s_memberChrEnMPMoveSpeedMaxRev;  // lbl_7100F2A808, CHR_En_MP "MoveSpeedMaxRev"
static unsigned char* s_memberChrEnMPHpMaxRev;  // lbl_7100F2A810, CHR_En_MP "HpMaxRev"
static unsigned char* s_memberChrEnMPStrengthRev;  // lbl_7100F2A818, CHR_En_MP "StrengthRev"
static unsigned char* s_memberChrEnMPPowEtherRev;  // lbl_7100F2A820, CHR_En_MP "PowEtherRev"
static unsigned char* s_memberChrEnMPMPAiID;  // lbl_7100F2A828, CHR_En_MP "MPAiID"
static unsigned char* s_memberChrEnMPBodyTrunk;  // lbl_7100F2A830, CHR_En_MP "BodyTrunk"
static unsigned char* s_memberChrEnMPArtsNum1Start;  // lbl_7100F2A838, CHR_En_MP "ArtsNum1Start"
static unsigned char* s_memberChrEnMPArtsNum1End;  // lbl_7100F2A840, CHR_En_MP "ArtsNum1End"
static unsigned char* s_memberChrEnMPArtsNum2Start;  // lbl_7100F2A848, CHR_En_MP "ArtsNum2Start"
static unsigned char* s_memberChrEnMPArtsNum2End;  // lbl_7100F2A850, CHR_En_MP "ArtsNum2End"
static unsigned char* s_memberChrEnMPArtsNum3Start;  // lbl_7100F2A858, CHR_En_MP "ArtsNum3Start"
static unsigned char* s_memberChrEnMPArtsNum3End;  // lbl_7100F2A860, CHR_En_MP "ArtsNum3End"
static unsigned char* s_memberChrEnMPArtsNum4Start;  // lbl_7100F2A868, CHR_En_MP "ArtsNum4Start"
static unsigned char* s_memberChrEnMPArtsNum4End;  // lbl_7100F2A870, CHR_En_MP "ArtsNum4End"
static unsigned char* s_memberChrEnMPArtsNum5Start;  // lbl_7100F2A878, CHR_En_MP "ArtsNum5Start"
static unsigned char* s_memberChrEnMPArtsNum5End;  // lbl_7100F2A880, CHR_En_MP "ArtsNum5End"
static unsigned char* s_memberChrEnMPArtsNum6Start;  // lbl_7100F2A888, CHR_En_MP "ArtsNum6Start"
static unsigned char* s_memberChrEnMPArtsNum6End;  // lbl_7100F2A890, CHR_En_MP "ArtsNum6End"
static unsigned char* s_memberChrEnMPArtsNum7Start;  // lbl_7100F2A898, CHR_En_MP "ArtsNum7Start"
static unsigned char* s_memberChrEnMPArtsNum7End;  // lbl_7100F2A8A0, CHR_En_MP "ArtsNum7End"
static unsigned char* s_memberChrEnMPArtsNum8Start;  // lbl_7100F2A8A8, CHR_En_MP "ArtsNum8Start"
static unsigned char* s_memberChrEnMPArtsNum8End;  // lbl_7100F2A8B0, CHR_En_MP "ArtsNum8End"
static unsigned char* s_memberChrEnMPArtsNum9Start;  // lbl_7100F2A8B8, CHR_En_MP "ArtsNum9Start"
static unsigned char* s_memberChrEnMPArtsNum9End;  // lbl_7100F2A8C0, CHR_En_MP "ArtsNum9End"
static unsigned char* s_memberChrEnMPArtsNum10Start;  // lbl_7100F2A8C8, CHR_En_MP "ArtsNum10Start"
static unsigned char* s_memberChrEnMPArtsNum10End;  // lbl_7100F2A8D0, CHR_En_MP "ArtsNum10End"
static unsigned char* s_memberChrEnMPArtsNum11Start;  // lbl_7100F2A8D8, CHR_En_MP "ArtsNum11Start"
static unsigned char* s_memberChrEnMPArtsNum11End;  // lbl_7100F2A8E0, CHR_En_MP "ArtsNum11End"
static unsigned char* s_memberChrEnMPArtsNum12Start;  // lbl_7100F2A8E8, CHR_En_MP "ArtsNum12Start"
static unsigned char* s_memberChrEnMPArtsNum12End;  // lbl_7100F2A8F0, CHR_En_MP "ArtsNum12End"
static unsigned char* s_memberChrEnMPArtsNum13Start;  // lbl_7100F2A8F8, CHR_En_MP "ArtsNum13Start"
static unsigned char* s_memberChrEnMPArtsNum13End;  // lbl_7100F2A900, CHR_En_MP "ArtsNum13End"
static unsigned char* s_memberChrEnMPArtsNum14Start;  // lbl_7100F2A908, CHR_En_MP "ArtsNum14Start"
static unsigned char* s_memberChrEnMPArtsNum14End;  // lbl_7100F2A910, CHR_En_MP "ArtsNum14End"
static unsigned char* s_memberChrEnMPArtsNum15Start;  // lbl_7100F2A918, CHR_En_MP "ArtsNum15Start"
static unsigned char* s_memberChrEnMPArtsNum15End;  // lbl_7100F2A920, CHR_En_MP "ArtsNum15End"
static unsigned char* s_memberChrEnMPArtsNum16Start;  // lbl_7100F2A928, CHR_En_MP "ArtsNum16Start"
static unsigned char* s_memberChrEnMPArtsNum16End;  // lbl_7100F2A930, CHR_En_MP "ArtsNum16End"
static unsigned char* s_memberMPDropItemSettingsDropItem1ID;  // lbl_7100F2A938, MP_DropItem_Settings "DropItem1ID"
static unsigned char* s_memberMPDropItemSettingsDropItem1Count;  // lbl_7100F2A940, MP_DropItem_Settings "DropItem1Count"
static unsigned char* s_memberMPDropItemSettingsDropItem1Percentage;  // lbl_7100F2A948, MP_DropItem_Settings "DropItem1Percentage"
static unsigned char* s_memberMPDropItemSettingsDropItem2ID;  // lbl_7100F2A950, MP_DropItem_Settings "DropItem2ID"
static unsigned char* s_memberMPDropItemSettingsDropItem2Count;  // lbl_7100F2A958, MP_DropItem_Settings "DropItem2Count"
static unsigned char* s_memberMPDropItemSettingsDropItem2Percentage;  // lbl_7100F2A960, MP_DropItem_Settings "DropItem2Percentage"
static unsigned char* s_memberMPDropItemSettingsDropItem3ID;  // lbl_7100F2A968, MP_DropItem_Settings "DropItem3ID"
static unsigned char* s_memberMPDropItemSettingsDropItem3Count;  // lbl_7100F2A970, MP_DropItem_Settings "DropItem3Count"
static unsigned char* s_memberMPDropItemSettingsDropItem3Percentage;  // lbl_7100F2A978, MP_DropItem_Settings "DropItem3Percentage"

// per column: init looks its handle up, get reads a row's value (the init names are not the original's; the
// out-of-line getters are placeholders)
// CHR_En_MP "ParamID"
void initChrEnMPParamID(const CBdatWrapper& bdat) {
    s_memberChrEnMPParamID = bdat.getMember("ParamID");
}

unsigned int fn_71002011A0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrEnMPParamID != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberChrEnMPParamID, id, 2);
    }
    return 0;
}

// CHR_En_MP "ColliderShape"
void initChrEnMPColliderShape(const CBdatWrapper& bdat) {
    s_memberChrEnMPColliderShape = bdat.getMember("ColliderShape");
}

unsigned int fn_71002012B0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrEnMPColliderShape != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned char)bdat.getValCheck(s_memberChrEnMPColliderShape, id, 1);
    }
    return 0;
}

// CHR_En_MP "ColliderID"
void initChrEnMPColliderID(const CBdatWrapper& bdat) {
    s_memberChrEnMPColliderID = bdat.getMember("ColliderID");
}

unsigned int fn_71002013C0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrEnMPColliderID != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberChrEnMPColliderID, id, 2);
    }
    return 0;
}

// CHR_En_MP "ColliderOffsetX"
void initChrEnMPColliderOffsetX(const CBdatWrapper& bdat) {
    s_memberChrEnMPColliderOffsetX = bdat.getMember("ColliderOffsetX");
}

float fn_71002014D0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrEnMPColliderOffsetX != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberChrEnMPColliderOffsetX, id, 8);
        return val.value;
    }
    return 0.0f;
}

// CHR_En_MP "ColliderOffsetZ"
void initChrEnMPColliderOffsetZ(const CBdatWrapper& bdat) {
    s_memberChrEnMPColliderOffsetZ = bdat.getMember("ColliderOffsetZ");
}

float fn_71002015D0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrEnMPColliderOffsetZ != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberChrEnMPColliderOffsetZ, id, 8);
        return val.value;
    }
    return 0.0f;
}

// CHR_En_MP "ColliderOffsetY"
void initChrEnMPColliderOffsetY(const CBdatWrapper& bdat) {
    s_memberChrEnMPColliderOffsetY = bdat.getMember("ColliderOffsetY");
}

float fn_71002016D0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrEnMPColliderOffsetY != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberChrEnMPColliderOffsetY, id, 8);
        return val.value;
    }
    return 0.0f;
}

// CHR_En_MP "KnockBackResistivity"
void initChrEnMPKnockBackResistivity(const CBdatWrapper& bdat) {
    s_memberChrEnMPKnockBackResistivity = bdat.getMember("KnockBackResistivity");
}

float fn_71002017D0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrEnMPKnockBackResistivity != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberChrEnMPKnockBackResistivity, id, 8);
        return val.value;
    }
    return 0.0f;
}

// CHR_En_MP "FloatingHeight"
void initChrEnMPFloatingHeight(const CBdatWrapper& bdat) {
    s_memberChrEnMPFloatingHeight = bdat.getMember("FloatingHeight");
}

float fn_71002018D0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrEnMPFloatingHeight != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberChrEnMPFloatingHeight, id, 8);
        return val.value;
    }
    return 0.0f;
}

// CHR_En_MP "DownAsmSpeed"
void initChrEnMPDownAsmSpeed(const CBdatWrapper& bdat) {
    s_memberChrEnMPDownAsmSpeed = bdat.getMember("DownAsmSpeed");
}

float fn_71002019D0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrEnMPDownAsmSpeed != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberChrEnMPDownAsmSpeed, id, 8);
        return val.value;
    }
    return 0.0f;
}

// CHR_En_MP "MoveSpeedMaxRev"
void initChrEnMPMoveSpeedMaxRev(const CBdatWrapper& bdat) {
    s_memberChrEnMPMoveSpeedMaxRev = bdat.getMember("MoveSpeedMaxRev");
}

unsigned int fn_7100201AD0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrEnMPMoveSpeedMaxRev != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberChrEnMPMoveSpeedMaxRev, id, 2);
    }
    return 0;
}

// CHR_En_MP "HpMaxRev"
void initChrEnMPHpMaxRev(const CBdatWrapper& bdat) {
    s_memberChrEnMPHpMaxRev = bdat.getMember("HpMaxRev");
}

unsigned int fn_7100201BE0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrEnMPHpMaxRev != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberChrEnMPHpMaxRev, id, 2);
    }
    return 0;
}

// CHR_En_MP "StrengthRev"
void initChrEnMPStrengthRev(const CBdatWrapper& bdat) {
    s_memberChrEnMPStrengthRev = bdat.getMember("StrengthRev");
}

unsigned int fn_7100201CF0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrEnMPStrengthRev != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberChrEnMPStrengthRev, id, 2);
    }
    return 0;
}

// CHR_En_MP "PowEtherRev"
void initChrEnMPPowEtherRev(const CBdatWrapper& bdat) {
    s_memberChrEnMPPowEtherRev = bdat.getMember("PowEtherRev");
}

unsigned int fn_7100201E00(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrEnMPPowEtherRev != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberChrEnMPPowEtherRev, id, 2);
    }
    return 0;
}

// CHR_En_MP "MPAiID"
void initChrEnMPMPAiID(const CBdatWrapper& bdat) {
    s_memberChrEnMPMPAiID = bdat.getMember("MPAiID");
}

unsigned int fn_7100201F10(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrEnMPMPAiID != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberChrEnMPMPAiID, id, 2);
    }
    return 0;
}

// CHR_En_MP "BodyTrunk" (no getter is left: none reads it)
void initChrEnMPBodyTrunk(const CBdatWrapper& bdat) {
    s_memberChrEnMPBodyTrunk = bdat.getMember("BodyTrunk");
}

// CHR_En_MP "ArtsNum1Start"
void initChrEnMPArtsNum1Start(const CBdatWrapper& bdat) {
    s_memberChrEnMPArtsNum1Start = bdat.getMember("ArtsNum1Start");
}

unsigned int fn_7100202020(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrEnMPArtsNum1Start != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberChrEnMPArtsNum1Start, id, 2);
    }
    return 0;
}

// CHR_En_MP "ArtsNum1End"
void initChrEnMPArtsNum1End(const CBdatWrapper& bdat) {
    s_memberChrEnMPArtsNum1End = bdat.getMember("ArtsNum1End");
}

unsigned int fn_7100202130(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrEnMPArtsNum1End != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberChrEnMPArtsNum1End, id, 2);
    }
    return 0;
}

// CHR_En_MP "ArtsNum2Start"
void initChrEnMPArtsNum2Start(const CBdatWrapper& bdat) {
    s_memberChrEnMPArtsNum2Start = bdat.getMember("ArtsNum2Start");
}

unsigned int fn_7100202240(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrEnMPArtsNum2Start != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberChrEnMPArtsNum2Start, id, 2);
    }
    return 0;
}

// CHR_En_MP "ArtsNum2End"
void initChrEnMPArtsNum2End(const CBdatWrapper& bdat) {
    s_memberChrEnMPArtsNum2End = bdat.getMember("ArtsNum2End");
}

unsigned int fn_7100202350(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrEnMPArtsNum2End != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberChrEnMPArtsNum2End, id, 2);
    }
    return 0;
}

// CHR_En_MP "ArtsNum3Start"
void initChrEnMPArtsNum3Start(const CBdatWrapper& bdat) {
    s_memberChrEnMPArtsNum3Start = bdat.getMember("ArtsNum3Start");
}

unsigned int fn_7100202460(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrEnMPArtsNum3Start != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberChrEnMPArtsNum3Start, id, 2);
    }
    return 0;
}

// CHR_En_MP "ArtsNum3End"
void initChrEnMPArtsNum3End(const CBdatWrapper& bdat) {
    s_memberChrEnMPArtsNum3End = bdat.getMember("ArtsNum3End");
}

unsigned int fn_7100202570(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrEnMPArtsNum3End != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberChrEnMPArtsNum3End, id, 2);
    }
    return 0;
}

// CHR_En_MP "ArtsNum4Start"
void initChrEnMPArtsNum4Start(const CBdatWrapper& bdat) {
    s_memberChrEnMPArtsNum4Start = bdat.getMember("ArtsNum4Start");
}

unsigned int fn_7100202680(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrEnMPArtsNum4Start != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberChrEnMPArtsNum4Start, id, 2);
    }
    return 0;
}

// CHR_En_MP "ArtsNum4End"
void initChrEnMPArtsNum4End(const CBdatWrapper& bdat) {
    s_memberChrEnMPArtsNum4End = bdat.getMember("ArtsNum4End");
}

unsigned int fn_7100202790(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrEnMPArtsNum4End != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberChrEnMPArtsNum4End, id, 2);
    }
    return 0;
}

// CHR_En_MP "ArtsNum5Start"
void initChrEnMPArtsNum5Start(const CBdatWrapper& bdat) {
    s_memberChrEnMPArtsNum5Start = bdat.getMember("ArtsNum5Start");
}

unsigned int fn_71002028A0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrEnMPArtsNum5Start != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberChrEnMPArtsNum5Start, id, 2);
    }
    return 0;
}

// CHR_En_MP "ArtsNum5End"
void initChrEnMPArtsNum5End(const CBdatWrapper& bdat) {
    s_memberChrEnMPArtsNum5End = bdat.getMember("ArtsNum5End");
}

unsigned int fn_71002029B0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrEnMPArtsNum5End != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberChrEnMPArtsNum5End, id, 2);
    }
    return 0;
}

// CHR_En_MP "ArtsNum6Start"
void initChrEnMPArtsNum6Start(const CBdatWrapper& bdat) {
    s_memberChrEnMPArtsNum6Start = bdat.getMember("ArtsNum6Start");
}

unsigned int fn_7100202AC0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrEnMPArtsNum6Start != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberChrEnMPArtsNum6Start, id, 2);
    }
    return 0;
}

// CHR_En_MP "ArtsNum6End"
void initChrEnMPArtsNum6End(const CBdatWrapper& bdat) {
    s_memberChrEnMPArtsNum6End = bdat.getMember("ArtsNum6End");
}

unsigned int fn_7100202BD0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrEnMPArtsNum6End != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberChrEnMPArtsNum6End, id, 2);
    }
    return 0;
}

// CHR_En_MP "ArtsNum7Start"
void initChrEnMPArtsNum7Start(const CBdatWrapper& bdat) {
    s_memberChrEnMPArtsNum7Start = bdat.getMember("ArtsNum7Start");
}

unsigned int fn_7100202CE0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrEnMPArtsNum7Start != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberChrEnMPArtsNum7Start, id, 2);
    }
    return 0;
}

// CHR_En_MP "ArtsNum7End"
void initChrEnMPArtsNum7End(const CBdatWrapper& bdat) {
    s_memberChrEnMPArtsNum7End = bdat.getMember("ArtsNum7End");
}

unsigned int fn_7100202DF0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrEnMPArtsNum7End != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberChrEnMPArtsNum7End, id, 2);
    }
    return 0;
}

// CHR_En_MP "ArtsNum8Start"
void initChrEnMPArtsNum8Start(const CBdatWrapper& bdat) {
    s_memberChrEnMPArtsNum8Start = bdat.getMember("ArtsNum8Start");
}

unsigned int fn_7100202F00(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrEnMPArtsNum8Start != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberChrEnMPArtsNum8Start, id, 2);
    }
    return 0;
}

// CHR_En_MP "ArtsNum8End"
void initChrEnMPArtsNum8End(const CBdatWrapper& bdat) {
    s_memberChrEnMPArtsNum8End = bdat.getMember("ArtsNum8End");
}

unsigned int fn_7100203010(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrEnMPArtsNum8End != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberChrEnMPArtsNum8End, id, 2);
    }
    return 0;
}

// CHR_En_MP "ArtsNum9Start"
void initChrEnMPArtsNum9Start(const CBdatWrapper& bdat) {
    s_memberChrEnMPArtsNum9Start = bdat.getMember("ArtsNum9Start");
}

unsigned int fn_7100203120(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrEnMPArtsNum9Start != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberChrEnMPArtsNum9Start, id, 2);
    }
    return 0;
}

// CHR_En_MP "ArtsNum9End"
void initChrEnMPArtsNum9End(const CBdatWrapper& bdat) {
    s_memberChrEnMPArtsNum9End = bdat.getMember("ArtsNum9End");
}

unsigned int fn_7100203230(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrEnMPArtsNum9End != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberChrEnMPArtsNum9End, id, 2);
    }
    return 0;
}

// CHR_En_MP "ArtsNum10Start"
void initChrEnMPArtsNum10Start(const CBdatWrapper& bdat) {
    s_memberChrEnMPArtsNum10Start = bdat.getMember("ArtsNum10Start");
}

unsigned int fn_7100203340(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrEnMPArtsNum10Start != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberChrEnMPArtsNum10Start, id, 2);
    }
    return 0;
}

// CHR_En_MP "ArtsNum10End"
void initChrEnMPArtsNum10End(const CBdatWrapper& bdat) {
    s_memberChrEnMPArtsNum10End = bdat.getMember("ArtsNum10End");
}

unsigned int fn_7100203450(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrEnMPArtsNum10End != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberChrEnMPArtsNum10End, id, 2);
    }
    return 0;
}

// CHR_En_MP "ArtsNum11Start"
void initChrEnMPArtsNum11Start(const CBdatWrapper& bdat) {
    s_memberChrEnMPArtsNum11Start = bdat.getMember("ArtsNum11Start");
}

unsigned int fn_7100203560(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrEnMPArtsNum11Start != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberChrEnMPArtsNum11Start, id, 2);
    }
    return 0;
}

// CHR_En_MP "ArtsNum11End"
void initChrEnMPArtsNum11End(const CBdatWrapper& bdat) {
    s_memberChrEnMPArtsNum11End = bdat.getMember("ArtsNum11End");
}

unsigned int fn_7100203670(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrEnMPArtsNum11End != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberChrEnMPArtsNum11End, id, 2);
    }
    return 0;
}

// CHR_En_MP "ArtsNum12Start"
void initChrEnMPArtsNum12Start(const CBdatWrapper& bdat) {
    s_memberChrEnMPArtsNum12Start = bdat.getMember("ArtsNum12Start");
}

unsigned int fn_7100203780(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrEnMPArtsNum12Start != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberChrEnMPArtsNum12Start, id, 2);
    }
    return 0;
}

// CHR_En_MP "ArtsNum12End"
void initChrEnMPArtsNum12End(const CBdatWrapper& bdat) {
    s_memberChrEnMPArtsNum12End = bdat.getMember("ArtsNum12End");
}

unsigned int fn_7100203890(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrEnMPArtsNum12End != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberChrEnMPArtsNum12End, id, 2);
    }
    return 0;
}

// CHR_En_MP "ArtsNum13Start"
void initChrEnMPArtsNum13Start(const CBdatWrapper& bdat) {
    s_memberChrEnMPArtsNum13Start = bdat.getMember("ArtsNum13Start");
}

unsigned int fn_71002039A0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrEnMPArtsNum13Start != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberChrEnMPArtsNum13Start, id, 2);
    }
    return 0;
}

// CHR_En_MP "ArtsNum13End"
void initChrEnMPArtsNum13End(const CBdatWrapper& bdat) {
    s_memberChrEnMPArtsNum13End = bdat.getMember("ArtsNum13End");
}

unsigned int fn_7100203AB0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrEnMPArtsNum13End != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberChrEnMPArtsNum13End, id, 2);
    }
    return 0;
}

// CHR_En_MP "ArtsNum14Start"
void initChrEnMPArtsNum14Start(const CBdatWrapper& bdat) {
    s_memberChrEnMPArtsNum14Start = bdat.getMember("ArtsNum14Start");
}

unsigned int fn_7100203BC0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrEnMPArtsNum14Start != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberChrEnMPArtsNum14Start, id, 2);
    }
    return 0;
}

// CHR_En_MP "ArtsNum14End"
void initChrEnMPArtsNum14End(const CBdatWrapper& bdat) {
    s_memberChrEnMPArtsNum14End = bdat.getMember("ArtsNum14End");
}

unsigned int fn_7100203CD0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrEnMPArtsNum14End != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberChrEnMPArtsNum14End, id, 2);
    }
    return 0;
}

// CHR_En_MP "ArtsNum15Start"
void initChrEnMPArtsNum15Start(const CBdatWrapper& bdat) {
    s_memberChrEnMPArtsNum15Start = bdat.getMember("ArtsNum15Start");
}

unsigned int fn_7100203DE0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrEnMPArtsNum15Start != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberChrEnMPArtsNum15Start, id, 2);
    }
    return 0;
}

// CHR_En_MP "ArtsNum15End"
void initChrEnMPArtsNum15End(const CBdatWrapper& bdat) {
    s_memberChrEnMPArtsNum15End = bdat.getMember("ArtsNum15End");
}

unsigned int fn_7100203EF0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrEnMPArtsNum15End != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberChrEnMPArtsNum15End, id, 2);
    }
    return 0;
}

// CHR_En_MP "ArtsNum16Start"
void initChrEnMPArtsNum16Start(const CBdatWrapper& bdat) {
    s_memberChrEnMPArtsNum16Start = bdat.getMember("ArtsNum16Start");
}

unsigned int fn_7100204000(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrEnMPArtsNum16Start != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberChrEnMPArtsNum16Start, id, 2);
    }
    return 0;
}

// CHR_En_MP "ArtsNum16End"
void initChrEnMPArtsNum16End(const CBdatWrapper& bdat) {
    s_memberChrEnMPArtsNum16End = bdat.getMember("ArtsNum16End");
}

unsigned int fn_7100204110(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrEnMPArtsNum16End != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberChrEnMPArtsNum16End, id, 2);
    }
    return 0;
}

// MP_DropItem_Settings "DropItem1ID"
void initMPDropItemSettingsDropItem1ID(const CBdatWrapper& bdat) {
    s_memberMPDropItemSettingsDropItem1ID = bdat.getMember("DropItem1ID");
}

unsigned int fn_7100204220(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPDropItemSettingsDropItem1ID != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberMPDropItemSettingsDropItem1ID, id, 2);
    }
    return 0;
}

// MP_DropItem_Settings "DropItem1Count"
void initMPDropItemSettingsDropItem1Count(const CBdatWrapper& bdat) {
    s_memberMPDropItemSettingsDropItem1Count = bdat.getMember("DropItem1Count");
}

unsigned int fn_7100204330(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPDropItemSettingsDropItem1Count != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned char)bdat.getValCheck(s_memberMPDropItemSettingsDropItem1Count, id, 1);
    }
    return 0;
}

// MP_DropItem_Settings "DropItem1Percentage"
void initMPDropItemSettingsDropItem1Percentage(const CBdatWrapper& bdat) {
    s_memberMPDropItemSettingsDropItem1Percentage = bdat.getMember("DropItem1Percentage");
}

unsigned int fn_7100204440(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPDropItemSettingsDropItem1Percentage != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned char)bdat.getValCheck(s_memberMPDropItemSettingsDropItem1Percentage, id, 1);
    }
    return 0;
}

// MP_DropItem_Settings "DropItem2ID"
void initMPDropItemSettingsDropItem2ID(const CBdatWrapper& bdat) {
    s_memberMPDropItemSettingsDropItem2ID = bdat.getMember("DropItem2ID");
}

unsigned int fn_7100204550(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPDropItemSettingsDropItem2ID != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberMPDropItemSettingsDropItem2ID, id, 2);
    }
    return 0;
}

// MP_DropItem_Settings "DropItem2Count"
void initMPDropItemSettingsDropItem2Count(const CBdatWrapper& bdat) {
    s_memberMPDropItemSettingsDropItem2Count = bdat.getMember("DropItem2Count");
}

unsigned int fn_7100204660(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPDropItemSettingsDropItem2Count != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned char)bdat.getValCheck(s_memberMPDropItemSettingsDropItem2Count, id, 1);
    }
    return 0;
}

// MP_DropItem_Settings "DropItem2Percentage"
void initMPDropItemSettingsDropItem2Percentage(const CBdatWrapper& bdat) {
    s_memberMPDropItemSettingsDropItem2Percentage = bdat.getMember("DropItem2Percentage");
}

unsigned int fn_7100204770(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPDropItemSettingsDropItem2Percentage != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned char)bdat.getValCheck(s_memberMPDropItemSettingsDropItem2Percentage, id, 1);
    }
    return 0;
}

// MP_DropItem_Settings "DropItem3ID"
void initMPDropItemSettingsDropItem3ID(const CBdatWrapper& bdat) {
    s_memberMPDropItemSettingsDropItem3ID = bdat.getMember("DropItem3ID");
}

unsigned int fn_7100204880(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPDropItemSettingsDropItem3ID != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberMPDropItemSettingsDropItem3ID, id, 2);
    }
    return 0;
}

// MP_DropItem_Settings "DropItem3Count"
void initMPDropItemSettingsDropItem3Count(const CBdatWrapper& bdat) {
    s_memberMPDropItemSettingsDropItem3Count = bdat.getMember("DropItem3Count");
}

unsigned int fn_7100204990(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPDropItemSettingsDropItem3Count != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned char)bdat.getValCheck(s_memberMPDropItemSettingsDropItem3Count, id, 1);
    }
    return 0;
}

// MP_DropItem_Settings "DropItem3Percentage"
void initMPDropItemSettingsDropItem3Percentage(const CBdatWrapper& bdat) {
    s_memberMPDropItemSettingsDropItem3Percentage = bdat.getMember("DropItem3Percentage");
}

unsigned int fn_7100204AA0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberMPDropItemSettingsDropItem3Percentage != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned char)bdat.getValCheck(s_memberMPDropItemSettingsDropItem3Percentage, id, 1);
    }
    return 0;
}

// opens the tables (bdatRefresh inlines it)
inline void GfBdatChrEnMP::createFP() {
    m_fpChrEnMP = new (getAllocator(ALLOCATOR(1)), GF_NEW_FILE, GF_NEW_LINE, 8) CBdatWrapper(GfDataBdat::getFP(BDAT_CHR_En_MP));
    m_fpMPDropItemSettings = new (getAllocator(ALLOCATOR(1)), GF_NEW_FILE, GF_NEW_LINE, 8) CBdatWrapper(GfDataBdat::getFP(BDAT_MP_DropItem_Settings));
}

GfBdatChrEnMP::GfBdatChrEnMP() {
    m_fpChrEnMP = nullptr;
    m_fpMPDropItemSettings = nullptr;
    bdatRefresh();
}

GfBdatChrEnMP::~GfBdatChrEnMP() {
    fn_7100204C40();
}

// deletes the tables' wrappers (the role of GfBdatChrEnParam::destroyFP)
void GfBdatChrEnMP::fn_7100204C40() {
    if (m_fpChrEnMP != nullptr) {
        delete m_fpChrEnMP;
        m_fpChrEnMP = nullptr;
    }
    if (m_fpMPDropItemSettings != nullptr) {
        delete m_fpMPDropItemSettings;
        m_fpMPDropItemSettings = nullptr;
    }
}

void GfBdatChrEnMP::bdatRefresh() {
    fn_7100204C40();
    createFP();
    initChrEnMPParamID(*m_fpChrEnMP);
    initChrEnMPColliderShape(*m_fpChrEnMP);
    initChrEnMPColliderID(*m_fpChrEnMP);
    initChrEnMPColliderOffsetX(*m_fpChrEnMP);
    initChrEnMPColliderOffsetZ(*m_fpChrEnMP);
    initChrEnMPColliderOffsetY(*m_fpChrEnMP);
    initChrEnMPKnockBackResistivity(*m_fpChrEnMP);
    initChrEnMPFloatingHeight(*m_fpChrEnMP);
    initChrEnMPDownAsmSpeed(*m_fpChrEnMP);
    initChrEnMPMoveSpeedMaxRev(*m_fpChrEnMP);
    initChrEnMPHpMaxRev(*m_fpChrEnMP);
    initChrEnMPStrengthRev(*m_fpChrEnMP);
    initChrEnMPPowEtherRev(*m_fpChrEnMP);
    initChrEnMPMPAiID(*m_fpChrEnMP);
    initChrEnMPBodyTrunk(*m_fpChrEnMP);
    initChrEnMPArtsNum1Start(*m_fpChrEnMP);
    initChrEnMPArtsNum1End(*m_fpChrEnMP);
    initChrEnMPArtsNum2Start(*m_fpChrEnMP);
    initChrEnMPArtsNum2End(*m_fpChrEnMP);
    initChrEnMPArtsNum3Start(*m_fpChrEnMP);
    initChrEnMPArtsNum3End(*m_fpChrEnMP);
    initChrEnMPArtsNum4Start(*m_fpChrEnMP);
    initChrEnMPArtsNum4End(*m_fpChrEnMP);
    initChrEnMPArtsNum5Start(*m_fpChrEnMP);
    initChrEnMPArtsNum5End(*m_fpChrEnMP);
    initChrEnMPArtsNum6Start(*m_fpChrEnMP);
    initChrEnMPArtsNum6End(*m_fpChrEnMP);
    initChrEnMPArtsNum7Start(*m_fpChrEnMP);
    initChrEnMPArtsNum7End(*m_fpChrEnMP);
    initChrEnMPArtsNum8Start(*m_fpChrEnMP);
    initChrEnMPArtsNum8End(*m_fpChrEnMP);
    initChrEnMPArtsNum9Start(*m_fpChrEnMP);
    initChrEnMPArtsNum9End(*m_fpChrEnMP);
    initChrEnMPArtsNum10Start(*m_fpChrEnMP);
    initChrEnMPArtsNum10End(*m_fpChrEnMP);
    initChrEnMPArtsNum11Start(*m_fpChrEnMP);
    initChrEnMPArtsNum11End(*m_fpChrEnMP);
    initChrEnMPArtsNum12Start(*m_fpChrEnMP);
    initChrEnMPArtsNum12End(*m_fpChrEnMP);
    initChrEnMPArtsNum13Start(*m_fpChrEnMP);
    initChrEnMPArtsNum13End(*m_fpChrEnMP);
    initChrEnMPArtsNum14Start(*m_fpChrEnMP);
    initChrEnMPArtsNum14End(*m_fpChrEnMP);
    initChrEnMPArtsNum15Start(*m_fpChrEnMP);
    initChrEnMPArtsNum15End(*m_fpChrEnMP);
    initChrEnMPArtsNum16Start(*m_fpChrEnMP);
    initChrEnMPArtsNum16End(*m_fpChrEnMP);
    initMPDropItemSettingsDropItem1ID(*m_fpMPDropItemSettings);
    initMPDropItemSettingsDropItem1Count(*m_fpMPDropItemSettings);
    initMPDropItemSettingsDropItem1Percentage(*m_fpMPDropItemSettings);
    initMPDropItemSettingsDropItem2ID(*m_fpMPDropItemSettings);
    initMPDropItemSettingsDropItem2Count(*m_fpMPDropItemSettings);
    initMPDropItemSettingsDropItem2Percentage(*m_fpMPDropItemSettings);
    initMPDropItemSettingsDropItem3ID(*m_fpMPDropItemSettings);
    initMPDropItemSettingsDropItem3Count(*m_fpMPDropItemSettings);
    initMPDropItemSettingsDropItem3Percentage(*m_fpMPDropItemSettings);
}

int GfBdatChrEnMP::fn_7100205400(unsigned int paramId) const {
    int start = m_fpChrEnMP->getIdTop();
    int end = m_fpChrEnMP->getIdTop() + m_fpChrEnMP->getIdCount();
    // the original's bound starts past the last row by another start (the extra rows read 0)
    for (int i = start + end - 1; i >= start; i--) {
        if (fn_71002011A0(*get()->m_fpChrEnMP, i) == paramId) {
            return i;
        }
    }
    return -1;
}

// CHR_En_MP "ColliderShape"
unsigned int GfBdatChrEnMP::fn_71002054B0(unsigned int id) const {
    return fn_71002012B0(*m_fpChrEnMP, id);
}

// CHR_En_MP "ColliderID"
unsigned int GfBdatChrEnMP::fn_71002054C0(unsigned int id) const {
    return fn_71002013C0(*m_fpChrEnMP, id);
}

// CHR_En_MP "ColliderOffsetX"
float GfBdatChrEnMP::fn_71002054D0(unsigned int id) const {
    return fn_71002014D0(*m_fpChrEnMP, id);
}

// CHR_En_MP "ColliderOffsetZ"
float GfBdatChrEnMP::fn_71002054E0(unsigned int id) const {
    return fn_71002015D0(*m_fpChrEnMP, id);
}

// CHR_En_MP "ColliderOffsetY"
float GfBdatChrEnMP::fn_71002054F0(unsigned int id) const {
    return fn_71002016D0(*m_fpChrEnMP, id);
}

// CHR_En_MP "KnockBackResistivity"
float GfBdatChrEnMP::fn_7100205500(unsigned int id) const {
    return fn_71002017D0(*m_fpChrEnMP, id);
}

// CHR_En_MP "FloatingHeight"
float GfBdatChrEnMP::fn_7100205510(unsigned int id) const {
    return fn_71002018D0(*m_fpChrEnMP, id);
}

// CHR_En_MP "DownAsmSpeed"
float GfBdatChrEnMP::fn_7100205520(unsigned int id) const {
    return fn_71002019D0(*m_fpChrEnMP, id);
}

// CHR_En_MP "MoveSpeedMaxRev"
unsigned int GfBdatChrEnMP::fn_7100205530(unsigned int id) const {
    return fn_7100201AD0(*m_fpChrEnMP, id);
}

// CHR_En_MP "HpMaxRev"
unsigned int GfBdatChrEnMP::fn_7100205540(unsigned int id) const {
    return fn_7100201BE0(*m_fpChrEnMP, id);
}

// CHR_En_MP "StrengthRev"
unsigned int GfBdatChrEnMP::fn_7100205550(unsigned int id) const {
    return fn_7100201CF0(*m_fpChrEnMP, id);
}

// CHR_En_MP "PowEtherRev"
unsigned int GfBdatChrEnMP::fn_7100205560(unsigned int id) const {
    return fn_7100201E00(*m_fpChrEnMP, id);
}

// CHR_En_MP "MPAiID"
unsigned int GfBdatChrEnMP::fn_7100205570(unsigned int id) const {
    return fn_7100201F10(*m_fpChrEnMP, id);
}

// CHR_En_MP "ArtsNum1Start"
unsigned int GfBdatChrEnMP::fn_7100205580(unsigned int id) const {
    return fn_7100202020(*m_fpChrEnMP, id);
}

// CHR_En_MP "ArtsNum1End"
unsigned int GfBdatChrEnMP::fn_7100205590(unsigned int id) const {
    return fn_7100202130(*m_fpChrEnMP, id);
}

// CHR_En_MP "ArtsNum2Start"
unsigned int GfBdatChrEnMP::fn_71002055A0(unsigned int id) const {
    return fn_7100202240(*m_fpChrEnMP, id);
}

// CHR_En_MP "ArtsNum2End"
unsigned int GfBdatChrEnMP::fn_71002055B0(unsigned int id) const {
    return fn_7100202350(*m_fpChrEnMP, id);
}

// CHR_En_MP "ArtsNum3Start"
unsigned int GfBdatChrEnMP::fn_71002055C0(unsigned int id) const {
    return fn_7100202460(*m_fpChrEnMP, id);
}

// CHR_En_MP "ArtsNum3End"
unsigned int GfBdatChrEnMP::fn_71002055D0(unsigned int id) const {
    return fn_7100202570(*m_fpChrEnMP, id);
}

// CHR_En_MP "ArtsNum4Start"
unsigned int GfBdatChrEnMP::fn_71002055E0(unsigned int id) const {
    return fn_7100202680(*m_fpChrEnMP, id);
}

// CHR_En_MP "ArtsNum4End"
unsigned int GfBdatChrEnMP::fn_71002055F0(unsigned int id) const {
    return fn_7100202790(*m_fpChrEnMP, id);
}

// CHR_En_MP "ArtsNum5Start"
unsigned int GfBdatChrEnMP::fn_7100205600(unsigned int id) const {
    return fn_71002028A0(*m_fpChrEnMP, id);
}

// CHR_En_MP "ArtsNum5End"
unsigned int GfBdatChrEnMP::fn_7100205610(unsigned int id) const {
    return fn_71002029B0(*m_fpChrEnMP, id);
}

// CHR_En_MP "ArtsNum6Start"
unsigned int GfBdatChrEnMP::fn_7100205620(unsigned int id) const {
    return fn_7100202AC0(*m_fpChrEnMP, id);
}

// CHR_En_MP "ArtsNum6End"
unsigned int GfBdatChrEnMP::fn_7100205630(unsigned int id) const {
    return fn_7100202BD0(*m_fpChrEnMP, id);
}

// CHR_En_MP "ArtsNum7Start"
unsigned int GfBdatChrEnMP::fn_7100205640(unsigned int id) const {
    return fn_7100202CE0(*m_fpChrEnMP, id);
}

// CHR_En_MP "ArtsNum7End"
unsigned int GfBdatChrEnMP::fn_7100205650(unsigned int id) const {
    return fn_7100202DF0(*m_fpChrEnMP, id);
}

// CHR_En_MP "ArtsNum8Start"
unsigned int GfBdatChrEnMP::fn_7100205660(unsigned int id) const {
    return fn_7100202F00(*m_fpChrEnMP, id);
}

// CHR_En_MP "ArtsNum8End"
unsigned int GfBdatChrEnMP::fn_7100205670(unsigned int id) const {
    return fn_7100203010(*m_fpChrEnMP, id);
}

// CHR_En_MP "ArtsNum9Start"
unsigned int GfBdatChrEnMP::fn_7100205680(unsigned int id) const {
    return fn_7100203120(*m_fpChrEnMP, id);
}

// CHR_En_MP "ArtsNum9End"
unsigned int GfBdatChrEnMP::fn_7100205690(unsigned int id) const {
    return fn_7100203230(*m_fpChrEnMP, id);
}

// CHR_En_MP "ArtsNum10Start"
unsigned int GfBdatChrEnMP::fn_71002056A0(unsigned int id) const {
    return fn_7100203340(*m_fpChrEnMP, id);
}

// CHR_En_MP "ArtsNum10End"
unsigned int GfBdatChrEnMP::fn_71002056B0(unsigned int id) const {
    return fn_7100203450(*m_fpChrEnMP, id);
}

// CHR_En_MP "ArtsNum11Start"
unsigned int GfBdatChrEnMP::fn_71002056C0(unsigned int id) const {
    return fn_7100203560(*m_fpChrEnMP, id);
}

// CHR_En_MP "ArtsNum11End"
unsigned int GfBdatChrEnMP::fn_71002056D0(unsigned int id) const {
    return fn_7100203670(*m_fpChrEnMP, id);
}

// CHR_En_MP "ArtsNum12Start"
unsigned int GfBdatChrEnMP::fn_71002056E0(unsigned int id) const {
    return fn_7100203780(*m_fpChrEnMP, id);
}

// CHR_En_MP "ArtsNum12End"
unsigned int GfBdatChrEnMP::fn_71002056F0(unsigned int id) const {
    return fn_7100203890(*m_fpChrEnMP, id);
}

// CHR_En_MP "ArtsNum13Start"
unsigned int GfBdatChrEnMP::fn_7100205700(unsigned int id) const {
    return fn_71002039A0(*m_fpChrEnMP, id);
}

// CHR_En_MP "ArtsNum13End"
unsigned int GfBdatChrEnMP::fn_7100205710(unsigned int id) const {
    return fn_7100203AB0(*m_fpChrEnMP, id);
}

// CHR_En_MP "ArtsNum14Start"
unsigned int GfBdatChrEnMP::fn_7100205720(unsigned int id) const {
    return fn_7100203BC0(*m_fpChrEnMP, id);
}

// CHR_En_MP "ArtsNum14End"
unsigned int GfBdatChrEnMP::fn_7100205730(unsigned int id) const {
    return fn_7100203CD0(*m_fpChrEnMP, id);
}

// CHR_En_MP "ArtsNum15Start"
unsigned int GfBdatChrEnMP::fn_7100205740(unsigned int id) const {
    return fn_7100203DE0(*m_fpChrEnMP, id);
}

// CHR_En_MP "ArtsNum15End"
unsigned int GfBdatChrEnMP::fn_7100205750(unsigned int id) const {
    return fn_7100203EF0(*m_fpChrEnMP, id);
}

// CHR_En_MP "ArtsNum16Start"
unsigned int GfBdatChrEnMP::fn_7100205760(unsigned int id) const {
    return fn_7100204000(*m_fpChrEnMP, id);
}

// CHR_En_MP "ArtsNum16End"
unsigned int GfBdatChrEnMP::fn_7100205770(unsigned int id) const {
    return fn_7100204110(*m_fpChrEnMP, id);
}

// MP_DropItem_Settings "DropItem1ID"
unsigned int GfBdatChrEnMP::fn_7100205780(unsigned int id) const {
    return fn_7100204220(*m_fpMPDropItemSettings, id);
}

// MP_DropItem_Settings "DropItem1Count"
unsigned int GfBdatChrEnMP::fn_7100205790(unsigned int id) const {
    return fn_7100204330(*m_fpMPDropItemSettings, id);
}

// MP_DropItem_Settings "DropItem1Percentage"
unsigned int GfBdatChrEnMP::fn_71002057A0(unsigned int id) const {
    return fn_7100204440(*m_fpMPDropItemSettings, id);
}

// MP_DropItem_Settings "DropItem2ID"
unsigned int GfBdatChrEnMP::fn_71002057B0(unsigned int id) const {
    return fn_7100204550(*m_fpMPDropItemSettings, id);
}

// MP_DropItem_Settings "DropItem2Count"
unsigned int GfBdatChrEnMP::fn_71002057C0(unsigned int id) const {
    return fn_7100204660(*m_fpMPDropItemSettings, id);
}

// MP_DropItem_Settings "DropItem2Percentage"
unsigned int GfBdatChrEnMP::fn_71002057D0(unsigned int id) const {
    return fn_7100204770(*m_fpMPDropItemSettings, id);
}

// MP_DropItem_Settings "DropItem3ID"
unsigned int GfBdatChrEnMP::fn_71002057E0(unsigned int id) const {
    return fn_7100204880(*m_fpMPDropItemSettings, id);
}

// MP_DropItem_Settings "DropItem3Count"
unsigned int GfBdatChrEnMP::fn_71002057F0(unsigned int id) const {
    return fn_7100204990(*m_fpMPDropItemSettings, id);
}

// MP_DropItem_Settings "DropItem3Percentage"
unsigned int GfBdatChrEnMP::fn_7100205800(unsigned int id) const {
    return fn_7100204AA0(*m_fpMPDropItemSettings, id);
}


}  // namespace gf
