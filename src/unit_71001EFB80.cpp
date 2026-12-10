#include <string.h>
#include "classes/gf/GfBdatChrBlMP.h"
#include "classes/gf/GfBdatChrBl.h"
#include "plugin/Bdat.h"
#include "classes/gf/GfAllocator.h"
#include "classes/gf/GfDataBdat.h"
#include "gf/GfDataBlade.h"

namespace gf {

// GfBdatChrBlMP's column handles (the names are not the original's: table + column string)
static unsigned char* s_memberChrBlMPBlade_ID;  // lbl_7100F29FA8, CHR_Bl_MP "Blade_ID"
static unsigned char* s_memberChrBlMPVoiceID;  // lbl_7100F29FB0, CHR_Bl_MP "VoiceID"
static unsigned char* s_memberChrBlMPCameraSize;  // lbl_7100F29FB8, CHR_Bl_MP "CameraSize"
static unsigned char* s_memberChrBlMPColliderShape;  // lbl_7100F29FC0, CHR_Bl_MP "ColliderShape"
static unsigned char* s_memberChrBlMPColliderID;  // lbl_7100F29FC8, CHR_Bl_MP "ColliderID"
static unsigned char* s_memberChrBlMPColliderOffsetX;  // lbl_7100F29FD0, CHR_Bl_MP "ColliderOffsetX"
static unsigned char* s_memberChrBlMPColliderOffsetZ;  // lbl_7100F29FD8, CHR_Bl_MP "ColliderOffsetZ"
static unsigned char* s_memberChrBlMPColliderOffsetY;  // lbl_7100F29FE0, CHR_Bl_MP "ColliderOffsetY"
static unsigned char* s_memberChrBlMPKnockBackResistivity;  // lbl_7100F29FE8, CHR_Bl_MP "KnockBackResistivity"
static unsigned char* s_memberChrBlMPModel;  // lbl_7100F29FF0, CHR_Bl_MP "Model"
static unsigned char* s_memberChrBlMPMotion;  // lbl_7100F29FF8, CHR_Bl_MP "Motion"
static unsigned char* s_memberChrBlMPWpnR;  // lbl_7100F2A000, CHR_Bl_MP "WpnR"
static unsigned char* s_memberChrBlMPWpnL;  // lbl_7100F2A008, CHR_Bl_MP "WpnL"
static unsigned char* s_memberChrBlMPMPAiID;  // lbl_7100F2A010, CHR_Bl_MP "MPAiID"
static unsigned char* s_memberChrBlMPOffsetID;  // lbl_7100F2A018, CHR_Bl_MP "OffsetID"
static unsigned char* s_memberChrBlMPCom_Eff;  // lbl_7100F2A020, CHR_Bl_MP "Com_Eff"
static unsigned char* s_memberChrBlMPRoleType;  // lbl_7100F2A028, CHR_Bl_MP "RoleType"
static unsigned char* s_memberChrBlMPAttributeType;  // lbl_7100F2A030, CHR_Bl_MP "AttributeType"
static unsigned char* s_memberChrBlMPMoveSpeedMaxRev;  // lbl_7100F2A038, CHR_Bl_MP "MoveSpeedMaxRev"
static unsigned char* s_memberChrBlMPRoleSkillRecastRev;  // lbl_7100F2A040, CHR_Bl_MP "RoleSkillRecastRev"
static unsigned char* s_memberChrBlMPSpecialSkillRecastRev;  // lbl_7100F2A048, CHR_Bl_MP "SpecialSkillRecastRev"
static unsigned char* s_memberChrBlMPInvalidLookAt;  // lbl_7100F2A050, CHR_Bl_MP "InvalidLookAt"
static unsigned char* s_memberChrBlMPSkill00LookAt;  // lbl_7100F2A058, CHR_Bl_MP "Skill00LookAt"
static unsigned char* s_memberChrBlMPSkill01LookAt;  // lbl_7100F2A060, CHR_Bl_MP "Skill01LookAt"
static unsigned char* s_memberChrBlMPSkill02LookAt;  // lbl_7100F2A068, CHR_Bl_MP "Skill02LookAt"
static unsigned char* s_memberChrBlMPSkill00IDStart;  // lbl_7100F2A070, CHR_Bl_MP "Skill00IDStart"
static unsigned char* s_memberChrBlMPSkill00IDEnd;  // lbl_7100F2A078, CHR_Bl_MP "Skill00IDEnd"
static unsigned char* s_memberChrBlMPSkill01IDStart;  // lbl_7100F2A080, CHR_Bl_MP "Skill01IDStart"
static unsigned char* s_memberChrBlMPSkill01IDEnd;  // lbl_7100F2A088, CHR_Bl_MP "Skill01IDEnd"
static unsigned char* s_memberChrBlMPSkill02IDStart;  // lbl_7100F2A090, CHR_Bl_MP "Skill02IDStart"
static unsigned char* s_memberChrBlMPSkill02IDEnd;  // lbl_7100F2A098, CHR_Bl_MP "Skill02IDEnd"
static unsigned char* s_memberChrBlMPSP_SkillIDStart;  // lbl_7100F2A0A0, CHR_Bl_MP "SP_SkillIDStart"
static unsigned char* s_memberChrBlMPSP_SkillIDEnd;  // lbl_7100F2A0A8, CHR_Bl_MP "SP_SkillIDEnd"
static unsigned char* s_memberChrBlMPSP_Camera;  // lbl_7100F2A0B0, CHR_Bl_MP "SP_Camera"
static unsigned char* s_memberChrBlMPElementalCombo_ID;  // lbl_7100F2A0B8, CHR_Bl_MP "ElementalCombo_ID"
static unsigned char* s_memberChrBlMPSP_SkillEffS;  // lbl_7100F2A0C0, CHR_Bl_MP "SP_SkillEffS"
static unsigned char* s_memberChrBlMPSP_SkillEffE;  // lbl_7100F2A0C8, CHR_Bl_MP "SP_SkillEffE"
static unsigned char* s_memberChrBlMPFT_EffS;  // lbl_7100F2A0D0, CHR_Bl_MP "FT_EffS"
static unsigned char* s_memberChrBlMPFT_EffE;  // lbl_7100F2A0D8, CHR_Bl_MP "FT_EffE"
static unsigned char* s_memberChrBlMPHpMin;  // lbl_7100F2A0E0, CHR_Bl_MP "HpMin"
static unsigned char* s_memberChrBlMPHpMax;  // lbl_7100F2A0E8, CHR_Bl_MP "HpMax"
static unsigned char* s_memberChrBlMPStrength;  // lbl_7100F2A0F0, CHR_Bl_MP "Strength"
static unsigned char* s_memberChrBlMPPowEther;  // lbl_7100F2A0F8, CHR_Bl_MP "PowEther"
static unsigned char* s_memberChrBlMPHateInitial;  // lbl_7100F2A100, CHR_Bl_MP "HateInitial"
static unsigned char* s_memberChrBlMPHateMin;  // lbl_7100F2A108, CHR_Bl_MP "HateMin"
static unsigned char* s_memberChrBlMPHateMax;  // lbl_7100F2A110, CHR_Bl_MP "HateMax"
static unsigned char* s_memberChrBlMPHateSpeed;  // lbl_7100F2A118, CHR_Bl_MP "HateSpeed"
static unsigned char* s_memberChrBlMPRoleHateDuration;  // lbl_7100F2A120, CHR_Bl_MP "RoleHateDuration"
static unsigned char* s_memberChrBlMPRoleHateValue;  // lbl_7100F2A128, CHR_Bl_MP "RoleHateValue"
static unsigned char* s_memberChrBlMPRoleSkillMax;  // lbl_7100F2A130, CHR_Bl_MP "RoleSkillMax"
static unsigned char* s_memberChrBlMPSPSkillMax;  // lbl_7100F2A138, CHR_Bl_MP "SPSkillMax"
static unsigned char* s_memberChrBlMPSPSkillBrowAdditiveStateWeight;  // lbl_7100F2A140, CHR_Bl_MP "SPSkillBrowAdditiveStateWeight"
static unsigned char* s_memberChrBlMPSPSkillEyeAdditiveStateWeight;  // lbl_7100F2A148, CHR_Bl_MP "SPSkillEyeAdditiveStateWeight"
static unsigned char* s_memberChrBlMPLowHitPointRatio;  // lbl_7100F2A150, CHR_Bl_MP "LowHitPointRatio"
static unsigned char* s_memberChrBlMPSearchRadius;  // lbl_7100F2A158, CHR_Bl_MP "SearchRadius"
static unsigned char* s_memberChrBlMPSearchColliderShape;  // lbl_7100F2A160, CHR_Bl_MP "SearchColliderShape"
static unsigned char* s_memberChrBlMPSearchColliderID;  // lbl_7100F2A168, CHR_Bl_MP "SearchColliderID"
static unsigned char* s_memberChrBlMPSearchColliderOffsetX;  // lbl_7100F2A170, CHR_Bl_MP "SearchColliderOffsetX"
static unsigned char* s_memberChrBlMPSearchColliderOffsetZ;  // lbl_7100F2A178, CHR_Bl_MP "SearchColliderOffsetZ"
static unsigned char* s_memberChrBlMPSearchColliderOffsetY;  // lbl_7100F2A180, CHR_Bl_MP "SearchColliderOffsetY"
static unsigned char* s_memberChrBlMPSearchAttackRadius;  // lbl_7100F2A188, CHR_Bl_MP "SearchAttackRadius"
static unsigned char* s_memberChrBlMPGuardEffectRootID;  // lbl_7100F2A190, CHR_Bl_MP "GuardEffectRootID"
static unsigned char* s_memberChrBlMPGuardEffectOffsetX;  // lbl_7100F2A198, CHR_Bl_MP "GuardEffectOffsetX"
static unsigned char* s_memberChrBlMPGuardEffectOffsetY;  // lbl_7100F2A1A0, CHR_Bl_MP "GuardEffectOffsetY"
static unsigned char* s_memberChrBlMPGuardEffectOffsetZ;  // lbl_7100F2A1A8, CHR_Bl_MP "GuardEffectOffsetZ"
static unsigned char* s_memberChrBlMPHitCountDropCount;  // lbl_7100F2A1B0, CHR_Bl_MP "HitCountDropCount"
static unsigned char* s_memberChrBlMPHitCountDropCountFever;  // lbl_7100F2A1B8, CHR_Bl_MP "HitCountDropCountFever"

// per column: init looks its handle up, get reads a row's value (the init names are not the original's; the
// out-of-line getters are placeholders)
// CHR_Bl_MP "Blade_ID"
void initChrBlMPBlade_ID(const CBdatWrapper& bdat) {
    s_memberChrBlMPBlade_ID = bdat.getMember("Blade_ID");
}

unsigned int fn_71001EFB80(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrBlMPBlade_ID != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberChrBlMPBlade_ID, id, 2);
    }
    return 0;
}

// CHR_Bl_MP "VoiceID"
void initChrBlMPVoiceID(const CBdatWrapper& bdat) {
    s_memberChrBlMPVoiceID = bdat.getMember("VoiceID");
}

unsigned int fn_71001EFC90(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrBlMPVoiceID != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberChrBlMPVoiceID, id, 2);
    }
    return 0;
}

// CHR_Bl_MP "CameraSize"
void initChrBlMPCameraSize(const CBdatWrapper& bdat) {
    s_memberChrBlMPCameraSize = bdat.getMember("CameraSize");
}

unsigned int fn_71001EFDA0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrBlMPCameraSize != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned char)bdat.getValCheck(s_memberChrBlMPCameraSize, id, 1);
    }
    return 0;
}

// CHR_Bl_MP "ColliderShape"
void initChrBlMPColliderShape(const CBdatWrapper& bdat) {
    s_memberChrBlMPColliderShape = bdat.getMember("ColliderShape");
}

unsigned int fn_71001EFEB0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrBlMPColliderShape != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned char)bdat.getValCheck(s_memberChrBlMPColliderShape, id, 1);
    }
    return 0;
}

// CHR_Bl_MP "ColliderID"
void initChrBlMPColliderID(const CBdatWrapper& bdat) {
    s_memberChrBlMPColliderID = bdat.getMember("ColliderID");
}

unsigned int fn_71001EFFC0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrBlMPColliderID != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberChrBlMPColliderID, id, 2);
    }
    return 0;
}

// CHR_Bl_MP "ColliderOffsetX"
void initChrBlMPColliderOffsetX(const CBdatWrapper& bdat) {
    s_memberChrBlMPColliderOffsetX = bdat.getMember("ColliderOffsetX");
}

float fn_71001F00D0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrBlMPColliderOffsetX != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberChrBlMPColliderOffsetX, id, 8);
        return val.value;
    }
    return 0.0f;
}

// CHR_Bl_MP "ColliderOffsetZ"
void initChrBlMPColliderOffsetZ(const CBdatWrapper& bdat) {
    s_memberChrBlMPColliderOffsetZ = bdat.getMember("ColliderOffsetZ");
}

float fn_71001F01D0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrBlMPColliderOffsetZ != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberChrBlMPColliderOffsetZ, id, 8);
        return val.value;
    }
    return 0.0f;
}

// CHR_Bl_MP "ColliderOffsetY"
void initChrBlMPColliderOffsetY(const CBdatWrapper& bdat) {
    s_memberChrBlMPColliderOffsetY = bdat.getMember("ColliderOffsetY");
}

float fn_71001F02D0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrBlMPColliderOffsetY != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberChrBlMPColliderOffsetY, id, 8);
        return val.value;
    }
    return 0.0f;
}

// CHR_Bl_MP "KnockBackResistivity"
void initChrBlMPKnockBackResistivity(const CBdatWrapper& bdat) {
    s_memberChrBlMPKnockBackResistivity = bdat.getMember("KnockBackResistivity");
}

float fn_71001F03D0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrBlMPKnockBackResistivity != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberChrBlMPKnockBackResistivity, id, 8);
        return val.value;
    }
    return 0.0f;
}

// CHR_Bl_MP "Model"
void initChrBlMPModel(const CBdatWrapper& bdat) {
    s_memberChrBlMPModel = bdat.getMember("Model");
}

const char* fn_71001F04D0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrBlMPModel != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (const char*)bdat.getValCheck(s_memberChrBlMPModel, id, 7);
    }
    return nullptr;
}

// CHR_Bl_MP "Motion"
void initChrBlMPMotion(const CBdatWrapper& bdat) {
    s_memberChrBlMPMotion = bdat.getMember("Motion");
}

const char* fn_71001F0600(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrBlMPMotion != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (const char*)bdat.getValCheck(s_memberChrBlMPMotion, id, 7);
    }
    return nullptr;
}

// CHR_Bl_MP "WpnR"
void initChrBlMPWpnR(const CBdatWrapper& bdat) {
    s_memberChrBlMPWpnR = bdat.getMember("WpnR");
}

unsigned int fn_71001F0730(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrBlMPWpnR != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberChrBlMPWpnR, id, 2);
    }
    return 0;
}

// CHR_Bl_MP "WpnL"
void initChrBlMPWpnL(const CBdatWrapper& bdat) {
    s_memberChrBlMPWpnL = bdat.getMember("WpnL");
}

unsigned int fn_71001F0840(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrBlMPWpnL != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberChrBlMPWpnL, id, 2);
    }
    return 0;
}

// CHR_Bl_MP "MPAiID"
void initChrBlMPMPAiID(const CBdatWrapper& bdat) {
    s_memberChrBlMPMPAiID = bdat.getMember("MPAiID");
}

unsigned int fn_71001F0950(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrBlMPMPAiID != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberChrBlMPMPAiID, id, 2);
    }
    return 0;
}

// CHR_Bl_MP "OffsetID"
void initChrBlMPOffsetID(const CBdatWrapper& bdat) {
    s_memberChrBlMPOffsetID = bdat.getMember("OffsetID");
}

unsigned int fn_71001F0A60(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrBlMPOffsetID != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberChrBlMPOffsetID, id, 2);
    }
    return 0;
}

// CHR_Bl_MP "Com_Eff"
void initChrBlMPCom_Eff(const CBdatWrapper& bdat) {
    s_memberChrBlMPCom_Eff = bdat.getMember("Com_Eff");
}

const char* fn_71001F0B70(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrBlMPCom_Eff != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (const char*)bdat.getValCheck(s_memberChrBlMPCom_Eff, id, 7);
    }
    return nullptr;
}

// CHR_Bl_MP "RoleType"
void initChrBlMPRoleType(const CBdatWrapper& bdat) {
    s_memberChrBlMPRoleType = bdat.getMember("RoleType");
}

unsigned int fn_71001F0CA0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrBlMPRoleType != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned char)bdat.getValCheck(s_memberChrBlMPRoleType, id, 1);
    }
    return 0;
}

// CHR_Bl_MP "AttributeType"
void initChrBlMPAttributeType(const CBdatWrapper& bdat) {
    s_memberChrBlMPAttributeType = bdat.getMember("AttributeType");
}

unsigned int fn_71001F0DB0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrBlMPAttributeType != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberChrBlMPAttributeType, id, 2);
    }
    return 0;
}

// CHR_Bl_MP "MoveSpeedMaxRev"
void initChrBlMPMoveSpeedMaxRev(const CBdatWrapper& bdat) {
    s_memberChrBlMPMoveSpeedMaxRev = bdat.getMember("MoveSpeedMaxRev");
}

unsigned int fn_71001F0EC0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrBlMPMoveSpeedMaxRev != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberChrBlMPMoveSpeedMaxRev, id, 2);
    }
    return 0;
}

// CHR_Bl_MP "RoleSkillRecastRev"
void initChrBlMPRoleSkillRecastRev(const CBdatWrapper& bdat) {
    s_memberChrBlMPRoleSkillRecastRev = bdat.getMember("RoleSkillRecastRev");
}

unsigned int fn_71001F0FD0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrBlMPRoleSkillRecastRev != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned char)bdat.getValCheck(s_memberChrBlMPRoleSkillRecastRev, id, 1);
    }
    return 0;
}

// CHR_Bl_MP "SpecialSkillRecastRev"
void initChrBlMPSpecialSkillRecastRev(const CBdatWrapper& bdat) {
    s_memberChrBlMPSpecialSkillRecastRev = bdat.getMember("SpecialSkillRecastRev");
}

unsigned int fn_71001F10E0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrBlMPSpecialSkillRecastRev != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned char)bdat.getValCheck(s_memberChrBlMPSpecialSkillRecastRev, id, 1);
    }
    return 0;
}

// CHR_Bl_MP "InvalidLookAt"
void initChrBlMPInvalidLookAt(const CBdatWrapper& bdat) {
    s_memberChrBlMPInvalidLookAt = bdat.getMember("InvalidLookAt");
}

unsigned int fn_71001F11F0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrBlMPInvalidLookAt != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned char)bdat.getValCheck(s_memberChrBlMPInvalidLookAt, id, 1);
    }
    return 0;
}

// CHR_Bl_MP "Skill00LookAt"
void initChrBlMPSkill00LookAt(const CBdatWrapper& bdat) {
    s_memberChrBlMPSkill00LookAt = bdat.getMember("Skill00LookAt");
}

unsigned int fn_71001F1300(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrBlMPSkill00LookAt != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned char)bdat.getValCheck(s_memberChrBlMPSkill00LookAt, id, 1);
    }
    return 0;
}

// CHR_Bl_MP "Skill01LookAt"
void initChrBlMPSkill01LookAt(const CBdatWrapper& bdat) {
    s_memberChrBlMPSkill01LookAt = bdat.getMember("Skill01LookAt");
}

unsigned int fn_71001F1410(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrBlMPSkill01LookAt != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned char)bdat.getValCheck(s_memberChrBlMPSkill01LookAt, id, 1);
    }
    return 0;
}

// CHR_Bl_MP "Skill02LookAt"
void initChrBlMPSkill02LookAt(const CBdatWrapper& bdat) {
    s_memberChrBlMPSkill02LookAt = bdat.getMember("Skill02LookAt");
}

unsigned int fn_71001F1520(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrBlMPSkill02LookAt != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned char)bdat.getValCheck(s_memberChrBlMPSkill02LookAt, id, 1);
    }
    return 0;
}

// CHR_Bl_MP "Skill00IDStart"
void initChrBlMPSkill00IDStart(const CBdatWrapper& bdat) {
    s_memberChrBlMPSkill00IDStart = bdat.getMember("Skill00IDStart");
}

unsigned int fn_71001F1630(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrBlMPSkill00IDStart != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberChrBlMPSkill00IDStart, id, 2);
    }
    return 0;
}

// CHR_Bl_MP "Skill00IDEnd"
void initChrBlMPSkill00IDEnd(const CBdatWrapper& bdat) {
    s_memberChrBlMPSkill00IDEnd = bdat.getMember("Skill00IDEnd");
}

unsigned int fn_71001F1740(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrBlMPSkill00IDEnd != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberChrBlMPSkill00IDEnd, id, 2);
    }
    return 0;
}

// CHR_Bl_MP "Skill01IDStart"
void initChrBlMPSkill01IDStart(const CBdatWrapper& bdat) {
    s_memberChrBlMPSkill01IDStart = bdat.getMember("Skill01IDStart");
}

unsigned int fn_71001F1850(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrBlMPSkill01IDStart != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberChrBlMPSkill01IDStart, id, 2);
    }
    return 0;
}

// CHR_Bl_MP "Skill01IDEnd"
void initChrBlMPSkill01IDEnd(const CBdatWrapper& bdat) {
    s_memberChrBlMPSkill01IDEnd = bdat.getMember("Skill01IDEnd");
}

unsigned int fn_71001F1960(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrBlMPSkill01IDEnd != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberChrBlMPSkill01IDEnd, id, 2);
    }
    return 0;
}

// CHR_Bl_MP "Skill02IDStart"
void initChrBlMPSkill02IDStart(const CBdatWrapper& bdat) {
    s_memberChrBlMPSkill02IDStart = bdat.getMember("Skill02IDStart");
}

unsigned int fn_71001F1A70(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrBlMPSkill02IDStart != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberChrBlMPSkill02IDStart, id, 2);
    }
    return 0;
}

// CHR_Bl_MP "Skill02IDEnd"
void initChrBlMPSkill02IDEnd(const CBdatWrapper& bdat) {
    s_memberChrBlMPSkill02IDEnd = bdat.getMember("Skill02IDEnd");
}

unsigned int fn_71001F1B80(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrBlMPSkill02IDEnd != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberChrBlMPSkill02IDEnd, id, 2);
    }
    return 0;
}

// CHR_Bl_MP "SP_SkillIDStart"
void initChrBlMPSP_SkillIDStart(const CBdatWrapper& bdat) {
    s_memberChrBlMPSP_SkillIDStart = bdat.getMember("SP_SkillIDStart");
}

unsigned int fn_71001F1C90(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrBlMPSP_SkillIDStart != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberChrBlMPSP_SkillIDStart, id, 2);
    }
    return 0;
}

// CHR_Bl_MP "SP_SkillIDEnd"
void initChrBlMPSP_SkillIDEnd(const CBdatWrapper& bdat) {
    s_memberChrBlMPSP_SkillIDEnd = bdat.getMember("SP_SkillIDEnd");
}

unsigned int fn_71001F1DA0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrBlMPSP_SkillIDEnd != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberChrBlMPSP_SkillIDEnd, id, 2);
    }
    return 0;
}

// CHR_Bl_MP "SP_Camera"
void initChrBlMPSP_Camera(const CBdatWrapper& bdat) {
    s_memberChrBlMPSP_Camera = bdat.getMember("SP_Camera");
}

const char* fn_71001F1EB0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrBlMPSP_Camera != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (const char*)bdat.getValCheck(s_memberChrBlMPSP_Camera, id, 7);
    }
    return nullptr;
}

// CHR_Bl_MP "ElementalCombo_ID"
void initChrBlMPElementalCombo_ID(const CBdatWrapper& bdat) {
    s_memberChrBlMPElementalCombo_ID = bdat.getMember("ElementalCombo_ID");
}

unsigned int fn_71001F1FE0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrBlMPElementalCombo_ID != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberChrBlMPElementalCombo_ID, id, 2);
    }
    return 0;
}

// CHR_Bl_MP "SP_SkillEffS"
void initChrBlMPSP_SkillEffS(const CBdatWrapper& bdat) {
    s_memberChrBlMPSP_SkillEffS = bdat.getMember("SP_SkillEffS");
}

unsigned int fn_71001F20F0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrBlMPSP_SkillEffS != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned char)bdat.getValCheck(s_memberChrBlMPSP_SkillEffS, id, 1);
    }
    return 0;
}

// CHR_Bl_MP "SP_SkillEffE"
void initChrBlMPSP_SkillEffE(const CBdatWrapper& bdat) {
    s_memberChrBlMPSP_SkillEffE = bdat.getMember("SP_SkillEffE");
}

unsigned int fn_71001F2200(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrBlMPSP_SkillEffE != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned char)bdat.getValCheck(s_memberChrBlMPSP_SkillEffE, id, 1);
    }
    return 0;
}

// CHR_Bl_MP "FT_EffS"
void initChrBlMPFT_EffS(const CBdatWrapper& bdat) {
    s_memberChrBlMPFT_EffS = bdat.getMember("FT_EffS");
}

unsigned int fn_71001F2310(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrBlMPFT_EffS != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned char)bdat.getValCheck(s_memberChrBlMPFT_EffS, id, 1);
    }
    return 0;
}

// CHR_Bl_MP "FT_EffE"
void initChrBlMPFT_EffE(const CBdatWrapper& bdat) {
    s_memberChrBlMPFT_EffE = bdat.getMember("FT_EffE");
}

unsigned int fn_71001F2420(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrBlMPFT_EffE != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned char)bdat.getValCheck(s_memberChrBlMPFT_EffE, id, 1);
    }
    return 0;
}

// CHR_Bl_MP "HpMin"
void initChrBlMPHpMin(const CBdatWrapper& bdat) {
    s_memberChrBlMPHpMin = bdat.getMember("HpMin");
}

unsigned int fn_71001F2530(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrBlMPHpMin != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberChrBlMPHpMin, id, 2);
    }
    return 0;
}

// CHR_Bl_MP "HpMax"
void initChrBlMPHpMax(const CBdatWrapper& bdat) {
    s_memberChrBlMPHpMax = bdat.getMember("HpMax");
}

unsigned int fn_71001F2640(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrBlMPHpMax != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberChrBlMPHpMax, id, 2);
    }
    return 0;
}

// CHR_Bl_MP "Strength"
void initChrBlMPStrength(const CBdatWrapper& bdat) {
    s_memberChrBlMPStrength = bdat.getMember("Strength");
}

unsigned int fn_71001F2750(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrBlMPStrength != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned char)bdat.getValCheck(s_memberChrBlMPStrength, id, 1);
    }
    return 0;
}

// CHR_Bl_MP "PowEther"
void initChrBlMPPowEther(const CBdatWrapper& bdat) {
    s_memberChrBlMPPowEther = bdat.getMember("PowEther");
}

unsigned int fn_71001F2860(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrBlMPPowEther != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned char)bdat.getValCheck(s_memberChrBlMPPowEther, id, 1);
    }
    return 0;
}

// CHR_Bl_MP "HateInitial"
void initChrBlMPHateInitial(const CBdatWrapper& bdat) {
    s_memberChrBlMPHateInitial = bdat.getMember("HateInitial");
}

unsigned int fn_71001F2970(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrBlMPHateInitial != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberChrBlMPHateInitial, id, 2);
    }
    return 0;
}

// CHR_Bl_MP "HateMin"
void initChrBlMPHateMin(const CBdatWrapper& bdat) {
    s_memberChrBlMPHateMin = bdat.getMember("HateMin");
}

unsigned int fn_71001F2A80(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrBlMPHateMin != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberChrBlMPHateMin, id, 2);
    }
    return 0;
}

// CHR_Bl_MP "HateMax"
void initChrBlMPHateMax(const CBdatWrapper& bdat) {
    s_memberChrBlMPHateMax = bdat.getMember("HateMax");
}

unsigned int fn_71001F2B90(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrBlMPHateMax != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberChrBlMPHateMax, id, 2);
    }
    return 0;
}

// CHR_Bl_MP "HateSpeed"
void initChrBlMPHateSpeed(const CBdatWrapper& bdat) {
    s_memberChrBlMPHateSpeed = bdat.getMember("HateSpeed");
}

float fn_71001F2CA0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrBlMPHateSpeed != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberChrBlMPHateSpeed, id, 8);
        return val.value;
    }
    return 0.0f;
}

// CHR_Bl_MP "RoleHateDuration"
void initChrBlMPRoleHateDuration(const CBdatWrapper& bdat) {
    s_memberChrBlMPRoleHateDuration = bdat.getMember("RoleHateDuration");
}

unsigned int fn_71001F2DA0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrBlMPRoleHateDuration != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberChrBlMPRoleHateDuration, id, 2);
    }
    return 0;
}

// CHR_Bl_MP "RoleHateValue"
void initChrBlMPRoleHateValue(const CBdatWrapper& bdat) {
    s_memberChrBlMPRoleHateValue = bdat.getMember("RoleHateValue");
}

unsigned int fn_71001F2EB0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrBlMPRoleHateValue != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberChrBlMPRoleHateValue, id, 2);
    }
    return 0;
}

// CHR_Bl_MP "RoleSkillMax"
void initChrBlMPRoleSkillMax(const CBdatWrapper& bdat) {
    s_memberChrBlMPRoleSkillMax = bdat.getMember("RoleSkillMax");
}

unsigned int fn_71001F2FC0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrBlMPRoleSkillMax != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberChrBlMPRoleSkillMax, id, 2);
    }
    return 0;
}

// CHR_Bl_MP "SPSkillMax"
void initChrBlMPSPSkillMax(const CBdatWrapper& bdat) {
    s_memberChrBlMPSPSkillMax = bdat.getMember("SPSkillMax");
}

unsigned int fn_71001F30D0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrBlMPSPSkillMax != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberChrBlMPSPSkillMax, id, 2);
    }
    return 0;
}

// CHR_Bl_MP "SPSkillBrowAdditiveStateWeight"
void initChrBlMPSPSkillBrowAdditiveStateWeight(const CBdatWrapper& bdat) {
    s_memberChrBlMPSPSkillBrowAdditiveStateWeight = bdat.getMember("SPSkillBrowAdditiveStateWeight");
}

float fn_71001F31E0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrBlMPSPSkillBrowAdditiveStateWeight != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberChrBlMPSPSkillBrowAdditiveStateWeight, id, 8);
        return val.value;
    }
    return 0.0f;
}

// CHR_Bl_MP "SPSkillEyeAdditiveStateWeight"
void initChrBlMPSPSkillEyeAdditiveStateWeight(const CBdatWrapper& bdat) {
    s_memberChrBlMPSPSkillEyeAdditiveStateWeight = bdat.getMember("SPSkillEyeAdditiveStateWeight");
}

float fn_71001F32E0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrBlMPSPSkillEyeAdditiveStateWeight != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberChrBlMPSPSkillEyeAdditiveStateWeight, id, 8);
        return val.value;
    }
    return 0.0f;
}

// CHR_Bl_MP "LowHitPointRatio"
void initChrBlMPLowHitPointRatio(const CBdatWrapper& bdat) {
    s_memberChrBlMPLowHitPointRatio = bdat.getMember("LowHitPointRatio");
}

float fn_71001F33E0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrBlMPLowHitPointRatio != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberChrBlMPLowHitPointRatio, id, 8);
        return val.value;
    }
    return 0.0f;
}

// CHR_Bl_MP "SearchRadius"
void initChrBlMPSearchRadius(const CBdatWrapper& bdat) {
    s_memberChrBlMPSearchRadius = bdat.getMember("SearchRadius");
}

float fn_71001F34E0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrBlMPSearchRadius != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberChrBlMPSearchRadius, id, 8);
        return val.value;
    }
    return 0.0f;
}

// CHR_Bl_MP "SearchColliderShape"
void initChrBlMPSearchColliderShape(const CBdatWrapper& bdat) {
    s_memberChrBlMPSearchColliderShape = bdat.getMember("SearchColliderShape");
}

unsigned int fn_71001F35E0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrBlMPSearchColliderShape != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned char)bdat.getValCheck(s_memberChrBlMPSearchColliderShape, id, 1);
    }
    return 0;
}

// CHR_Bl_MP "SearchColliderID"
void initChrBlMPSearchColliderID(const CBdatWrapper& bdat) {
    s_memberChrBlMPSearchColliderID = bdat.getMember("SearchColliderID");
}

unsigned int fn_71001F36F0(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrBlMPSearchColliderID != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned short)bdat.getValCheck(s_memberChrBlMPSearchColliderID, id, 2);
    }
    return 0;
}

// CHR_Bl_MP "SearchColliderOffsetX"
void initChrBlMPSearchColliderOffsetX(const CBdatWrapper& bdat) {
    s_memberChrBlMPSearchColliderOffsetX = bdat.getMember("SearchColliderOffsetX");
}

float fn_71001F3800(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrBlMPSearchColliderOffsetX != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberChrBlMPSearchColliderOffsetX, id, 8);
        return val.value;
    }
    return 0.0f;
}

// CHR_Bl_MP "SearchColliderOffsetZ"
void initChrBlMPSearchColliderOffsetZ(const CBdatWrapper& bdat) {
    s_memberChrBlMPSearchColliderOffsetZ = bdat.getMember("SearchColliderOffsetZ");
}

float fn_71001F3900(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrBlMPSearchColliderOffsetZ != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberChrBlMPSearchColliderOffsetZ, id, 8);
        return val.value;
    }
    return 0.0f;
}

// CHR_Bl_MP "SearchColliderOffsetY"
void initChrBlMPSearchColliderOffsetY(const CBdatWrapper& bdat) {
    s_memberChrBlMPSearchColliderOffsetY = bdat.getMember("SearchColliderOffsetY");
}

float fn_71001F3A00(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrBlMPSearchColliderOffsetY != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberChrBlMPSearchColliderOffsetY, id, 8);
        return val.value;
    }
    return 0.0f;
}

// CHR_Bl_MP "SearchAttackRadius"
void initChrBlMPSearchAttackRadius(const CBdatWrapper& bdat) {
    s_memberChrBlMPSearchAttackRadius = bdat.getMember("SearchAttackRadius");
}

float fn_71001F3B00(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrBlMPSearchAttackRadius != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberChrBlMPSearchAttackRadius, id, 8);
        return val.value;
    }
    return 0.0f;
}

// CHR_Bl_MP "GuardEffectRootID"
void initChrBlMPGuardEffectRootID(const CBdatWrapper& bdat) {
    s_memberChrBlMPGuardEffectRootID = bdat.getMember("GuardEffectRootID");
}

unsigned int fn_71001F3C00(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrBlMPGuardEffectRootID != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned char)bdat.getValCheck(s_memberChrBlMPGuardEffectRootID, id, 1);
    }
    return 0;
}

// CHR_Bl_MP "GuardEffectOffsetX"
void initChrBlMPGuardEffectOffsetX(const CBdatWrapper& bdat) {
    s_memberChrBlMPGuardEffectOffsetX = bdat.getMember("GuardEffectOffsetX");
}

float fn_71001F3D10(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrBlMPGuardEffectOffsetX != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberChrBlMPGuardEffectOffsetX, id, 8);
        return val.value;
    }
    return 0.0f;
}

// CHR_Bl_MP "GuardEffectOffsetY"
void initChrBlMPGuardEffectOffsetY(const CBdatWrapper& bdat) {
    s_memberChrBlMPGuardEffectOffsetY = bdat.getMember("GuardEffectOffsetY");
}

float fn_71001F3E10(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrBlMPGuardEffectOffsetY != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberChrBlMPGuardEffectOffsetY, id, 8);
        return val.value;
    }
    return 0.0f;
}

// CHR_Bl_MP "GuardEffectOffsetZ"
void initChrBlMPGuardEffectOffsetZ(const CBdatWrapper& bdat) {
    s_memberChrBlMPGuardEffectOffsetZ = bdat.getMember("GuardEffectOffsetZ");
}

float fn_71001F3F10(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrBlMPGuardEffectOffsetZ != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } val;
        val.bits = (unsigned int)bdat.getValCheck(s_memberChrBlMPGuardEffectOffsetZ, id, 8);
        return val.value;
    }
    return 0.0f;
}

// CHR_Bl_MP "HitCountDropCount"
void initChrBlMPHitCountDropCount(const CBdatWrapper& bdat) {
    s_memberChrBlMPHitCountDropCount = bdat.getMember("HitCountDropCount");
}

unsigned int fn_71001F4010(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrBlMPHitCountDropCount != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned char)bdat.getValCheck(s_memberChrBlMPHitCountDropCount, id, 1);
    }
    return 0;
}

// CHR_Bl_MP "HitCountDropCountFever"
void initChrBlMPHitCountDropCountFever(const CBdatWrapper& bdat) {
    s_memberChrBlMPHitCountDropCountFever = bdat.getMember("HitCountDropCountFever");
}

unsigned int fn_71001F4120(const CBdatWrapper& bdat, unsigned int id) {
    if (s_memberChrBlMPHitCountDropCountFever != nullptr && bdat.getIdTop() <= id &&
        id < bdat.getIdTop() + bdat.getIdCount()) {
        return (unsigned char)bdat.getValCheck(s_memberChrBlMPHitCountDropCountFever, id, 1);
    }
    return 0;
}

// deletes the table's wrapper (the dtor and bdatRefresh inline it)
inline void GfBdatChrBlMP::destroyFP() {
    if (m_fpChrBlMP != nullptr) {
        delete m_fpChrBlMP;
        m_fpChrBlMP = nullptr;
    }
}

// opens the table (bdatRefresh inlines it)
inline void GfBdatChrBlMP::createFP() {
    m_fpChrBlMP = new (getAllocator(ALLOCATOR(1)), GF_NEW_FILE, GF_NEW_LINE, 8) CBdatWrapper(GfDataBdat::getFP(BDAT_CHR_Bl_MP), true);
}

GfBdatChrBlMP::GfBdatChrBlMP() {
    m_fpChrBlMP = nullptr;
    bdatRefresh();
}

GfBdatChrBlMP::~GfBdatChrBlMP() {
    destroyFP();
}

void GfBdatChrBlMP::bdatRefresh() {
    destroyFP();
    createFP();
    initChrBlMPBlade_ID(*m_fpChrBlMP);
    initChrBlMPVoiceID(*m_fpChrBlMP);
    initChrBlMPCameraSize(*m_fpChrBlMP);
    initChrBlMPColliderShape(*m_fpChrBlMP);
    initChrBlMPColliderID(*m_fpChrBlMP);
    initChrBlMPColliderOffsetX(*m_fpChrBlMP);
    initChrBlMPColliderOffsetZ(*m_fpChrBlMP);
    initChrBlMPColliderOffsetY(*m_fpChrBlMP);
    initChrBlMPKnockBackResistivity(*m_fpChrBlMP);
    initChrBlMPModel(*m_fpChrBlMP);
    initChrBlMPMotion(*m_fpChrBlMP);
    initChrBlMPWpnR(*m_fpChrBlMP);
    initChrBlMPWpnL(*m_fpChrBlMP);
    initChrBlMPMPAiID(*m_fpChrBlMP);
    initChrBlMPOffsetID(*m_fpChrBlMP);
    initChrBlMPCom_Eff(*m_fpChrBlMP);
    initChrBlMPRoleType(*m_fpChrBlMP);
    initChrBlMPAttributeType(*m_fpChrBlMP);
    initChrBlMPMoveSpeedMaxRev(*m_fpChrBlMP);
    initChrBlMPRoleSkillRecastRev(*m_fpChrBlMP);
    initChrBlMPSpecialSkillRecastRev(*m_fpChrBlMP);
    initChrBlMPInvalidLookAt(*m_fpChrBlMP);
    initChrBlMPSkill00LookAt(*m_fpChrBlMP);
    initChrBlMPSkill01LookAt(*m_fpChrBlMP);
    initChrBlMPSkill02LookAt(*m_fpChrBlMP);
    initChrBlMPSkill00IDStart(*m_fpChrBlMP);
    initChrBlMPSkill00IDEnd(*m_fpChrBlMP);
    initChrBlMPSkill01IDStart(*m_fpChrBlMP);
    initChrBlMPSkill01IDEnd(*m_fpChrBlMP);
    initChrBlMPSkill02IDStart(*m_fpChrBlMP);
    initChrBlMPSkill02IDEnd(*m_fpChrBlMP);
    initChrBlMPSP_SkillIDStart(*m_fpChrBlMP);
    initChrBlMPSP_SkillIDEnd(*m_fpChrBlMP);
    initChrBlMPSP_Camera(*m_fpChrBlMP);
    initChrBlMPElementalCombo_ID(*m_fpChrBlMP);
    initChrBlMPSP_SkillEffS(*m_fpChrBlMP);
    initChrBlMPSP_SkillEffE(*m_fpChrBlMP);
    initChrBlMPFT_EffS(*m_fpChrBlMP);
    initChrBlMPFT_EffE(*m_fpChrBlMP);
    initChrBlMPHpMin(*m_fpChrBlMP);
    initChrBlMPHpMax(*m_fpChrBlMP);
    initChrBlMPStrength(*m_fpChrBlMP);
    initChrBlMPPowEther(*m_fpChrBlMP);
    initChrBlMPHateInitial(*m_fpChrBlMP);
    initChrBlMPHateMin(*m_fpChrBlMP);
    initChrBlMPHateMax(*m_fpChrBlMP);
    initChrBlMPHateSpeed(*m_fpChrBlMP);
    initChrBlMPRoleHateDuration(*m_fpChrBlMP);
    initChrBlMPRoleHateValue(*m_fpChrBlMP);
    initChrBlMPRoleSkillMax(*m_fpChrBlMP);
    initChrBlMPSPSkillMax(*m_fpChrBlMP);
    initChrBlMPSPSkillBrowAdditiveStateWeight(*m_fpChrBlMP);
    initChrBlMPSPSkillEyeAdditiveStateWeight(*m_fpChrBlMP);
    initChrBlMPLowHitPointRatio(*m_fpChrBlMP);
    initChrBlMPSearchRadius(*m_fpChrBlMP);
    initChrBlMPSearchColliderShape(*m_fpChrBlMP);
    initChrBlMPSearchColliderID(*m_fpChrBlMP);
    initChrBlMPSearchColliderOffsetX(*m_fpChrBlMP);
    initChrBlMPSearchColliderOffsetZ(*m_fpChrBlMP);
    initChrBlMPSearchColliderOffsetY(*m_fpChrBlMP);
    initChrBlMPSearchAttackRadius(*m_fpChrBlMP);
    initChrBlMPGuardEffectRootID(*m_fpChrBlMP);
    initChrBlMPGuardEffectOffsetX(*m_fpChrBlMP);
    initChrBlMPGuardEffectOffsetY(*m_fpChrBlMP);
    initChrBlMPGuardEffectOffsetZ(*m_fpChrBlMP);
    initChrBlMPHitCountDropCount(*m_fpChrBlMP);
    initChrBlMPHitCountDropCountFever(*m_fpChrBlMP);
}

// the last CHR_Bl_MP row whose Blade_ID column (fn_71001EFB80) is fn_71001F4BD0(blade), -1 if none
int GfBdatChrBlMP::fn_71001F4B20(unsigned int blade) const {
    unsigned int bladeId = fn_71001F4BD0(blade);
    int start = m_fpChrBlMP->getIdTop();
    int end = m_fpChrBlMP->getIdTop() + m_fpChrBlMP->getIdCount();
    // the original's bound starts past the last row by another start (the extra rows read 0)
    for (int i = start + end - 1; i >= start; i--) {
        if (fn_71001EFB80(*m_fpChrBlMP, i) == bladeId) {
            return i;
        }
    }
    return -1;
}

// a common blade's id in CHR_Bl_MP: 0x411/0x418/0x41F + its weapon type when its motion is CHR_Bl row 1051/1058/1065's,
// else 0x430; any other blade keeps its id
unsigned int GfBdatChrBlMP::fn_71001F4BD0(unsigned int blade) const {
    if (!GfDataBlade::isCommonBlade(blade)) {
        return blade;
    }
    GfBdatChrBl* chrBl = mm::mtl::PtrSingleton<GfBdatChrBl>::sys();
    unsigned int wpnType = GfDataBlade::getBladeWpnType(blade);
    const char* motion = GfDataBlade::getResourceNameMotion(blade);
    if (strcmp(motion, chrBl->getChrBlMotion(1051)) == 0) {
        return wpnType + 0x411;
    }
    if (strcmp(motion, chrBl->getChrBlMotion(1058)) == 0) {
        return wpnType + 0x418;
    }
    if (strcmp(motion, chrBl->getChrBlMotion(1065)) == 0) {
        return wpnType + 0x41F;
    }
    return 0x430;
}

// CHR_Bl_MP "AttributeType"
unsigned int GfBdatChrBlMP::fn_71001F4CC0(unsigned int id) const {
    return fn_71001F0DB0(*m_fpChrBlMP, id);
}

// CHR_Bl_MP "VoiceID"
unsigned int GfBdatChrBlMP::fn_71001F4CD0(unsigned int id) const {
    return fn_71001EFC90(*m_fpChrBlMP, id);
}

// CHR_Bl_MP "CameraSize"
unsigned int GfBdatChrBlMP::fn_71001F4CE0(unsigned int id) const {
    return fn_71001EFDA0(*m_fpChrBlMP, id);
}

// CHR_Bl_MP "ColliderShape"
unsigned int GfBdatChrBlMP::fn_71001F4CF0(unsigned int id) const {
    return fn_71001EFEB0(*m_fpChrBlMP, id);
}

// CHR_Bl_MP "ColliderID"
unsigned int GfBdatChrBlMP::fn_71001F4D00(unsigned int id) const {
    return fn_71001EFFC0(*m_fpChrBlMP, id);
}

// CHR_Bl_MP "ColliderOffsetX"
float GfBdatChrBlMP::fn_71001F4D10(unsigned int id) const {
    return fn_71001F00D0(*m_fpChrBlMP, id);
}

// CHR_Bl_MP "ColliderOffsetZ"
float GfBdatChrBlMP::fn_71001F4D20(unsigned int id) const {
    return fn_71001F01D0(*m_fpChrBlMP, id);
}

// CHR_Bl_MP "ColliderOffsetY"
float GfBdatChrBlMP::fn_71001F4D30(unsigned int id) const {
    return fn_71001F02D0(*m_fpChrBlMP, id);
}

// CHR_Bl_MP "KnockBackResistivity"
float GfBdatChrBlMP::fn_71001F4D40(unsigned int id) const {
    return fn_71001F03D0(*m_fpChrBlMP, id);
}

// CHR_Bl_MP "Model"
const char* GfBdatChrBlMP::fn_71001F4D50(unsigned int id) const {
    return fn_71001F04D0(*m_fpChrBlMP, id);
}

// CHR_Bl_MP "Motion"
const char* GfBdatChrBlMP::fn_71001F4D60(unsigned int id) const {
    return fn_71001F0600(*m_fpChrBlMP, id);
}

// CHR_Bl_MP "WpnR"
unsigned int GfBdatChrBlMP::fn_71001F4D70(unsigned int id) const {
    return fn_71001F0730(*m_fpChrBlMP, id);
}

// CHR_Bl_MP "WpnL"
unsigned int GfBdatChrBlMP::fn_71001F4D80(unsigned int id) const {
    return fn_71001F0840(*m_fpChrBlMP, id);
}

// CHR_Bl_MP "MPAiID"
unsigned int GfBdatChrBlMP::fn_71001F4D90(unsigned int id) const {
    return fn_71001F0950(*m_fpChrBlMP, id);
}

// CHR_Bl_MP "OffsetID"
unsigned int GfBdatChrBlMP::fn_71001F4DA0(unsigned int id) const {
    return fn_71001F0A60(*m_fpChrBlMP, id);
}

// CHR_Bl_MP "Com_Eff"
const char* GfBdatChrBlMP::fn_71001F4DB0(unsigned int id) const {
    return fn_71001F0B70(*m_fpChrBlMP, id);
}

// CHR_Bl_MP "RoleType"
unsigned int GfBdatChrBlMP::fn_71001F4DC0(unsigned int id) const {
    return fn_71001F0CA0(*m_fpChrBlMP, id);
}

// CHR_Bl_MP "MoveSpeedMaxRev"
unsigned int GfBdatChrBlMP::fn_71001F4DD0(unsigned int id) const {
    return fn_71001F0EC0(*m_fpChrBlMP, id);
}

// CHR_Bl_MP "RoleSkillRecastRev"
unsigned int GfBdatChrBlMP::fn_71001F4DE0(unsigned int id) const {
    return fn_71001F0FD0(*m_fpChrBlMP, id);
}

// CHR_Bl_MP "SpecialSkillRecastRev"
unsigned int GfBdatChrBlMP::fn_71001F4DF0(unsigned int id) const {
    return fn_71001F10E0(*m_fpChrBlMP, id);
}

// CHR_Bl_MP "InvalidLookAt"
unsigned int GfBdatChrBlMP::fn_71001F4E00(unsigned int id) const {
    return fn_71001F11F0(*m_fpChrBlMP, id);
}

// CHR_Bl_MP "Skill00LookAt"
unsigned int GfBdatChrBlMP::fn_71001F4E10(unsigned int id) const {
    return fn_71001F1300(*m_fpChrBlMP, id);
}

// CHR_Bl_MP "Skill01LookAt"
unsigned int GfBdatChrBlMP::fn_71001F4E20(unsigned int id) const {
    return fn_71001F1410(*m_fpChrBlMP, id);
}

// CHR_Bl_MP "Skill02LookAt"
unsigned int GfBdatChrBlMP::fn_71001F4E30(unsigned int id) const {
    return fn_71001F1520(*m_fpChrBlMP, id);
}

// CHR_Bl_MP "Skill00IDStart"
unsigned int GfBdatChrBlMP::fn_71001F4E40(unsigned int id) const {
    return fn_71001F1630(*m_fpChrBlMP, id);
}

// CHR_Bl_MP "Skill00IDEnd"
unsigned int GfBdatChrBlMP::fn_71001F4E50(unsigned int id) const {
    return fn_71001F1740(*m_fpChrBlMP, id);
}

// CHR_Bl_MP "Skill01IDStart"
unsigned int GfBdatChrBlMP::fn_71001F4E60(unsigned int id) const {
    return fn_71001F1850(*m_fpChrBlMP, id);
}

// CHR_Bl_MP "Skill01IDEnd"
unsigned int GfBdatChrBlMP::fn_71001F4E70(unsigned int id) const {
    return fn_71001F1960(*m_fpChrBlMP, id);
}

// CHR_Bl_MP "Skill02IDStart"
unsigned int GfBdatChrBlMP::fn_71001F4E80(unsigned int id) const {
    return fn_71001F1A70(*m_fpChrBlMP, id);
}

// CHR_Bl_MP "Skill02IDEnd"
unsigned int GfBdatChrBlMP::fn_71001F4E90(unsigned int id) const {
    return fn_71001F1B80(*m_fpChrBlMP, id);
}

// CHR_Bl_MP "SP_SkillIDStart"
unsigned int GfBdatChrBlMP::fn_71001F4EA0(unsigned int id) const {
    return fn_71001F1C90(*m_fpChrBlMP, id);
}

// CHR_Bl_MP "SP_SkillIDEnd"
unsigned int GfBdatChrBlMP::fn_71001F4EB0(unsigned int id) const {
    return fn_71001F1DA0(*m_fpChrBlMP, id);
}

// CHR_Bl_MP "SP_Camera"
const char* GfBdatChrBlMP::fn_71001F4EC0(unsigned int id) const {
    return fn_71001F1EB0(*m_fpChrBlMP, id);
}

// CHR_Bl_MP "ElementalCombo_ID"
unsigned int GfBdatChrBlMP::fn_71001F4ED0(unsigned int id) const {
    return fn_71001F1FE0(*m_fpChrBlMP, id);
}

// CHR_Bl_MP "SP_SkillEffS"
unsigned int GfBdatChrBlMP::fn_71001F4EE0(unsigned int id) const {
    return fn_71001F20F0(*m_fpChrBlMP, id);
}

// CHR_Bl_MP "SP_SkillEffE"
unsigned int GfBdatChrBlMP::fn_71001F4EF0(unsigned int id) const {
    return fn_71001F2200(*m_fpChrBlMP, id);
}

// CHR_Bl_MP "FT_EffS"
unsigned int GfBdatChrBlMP::fn_71001F4F00(unsigned int id) const {
    return fn_71001F2310(*m_fpChrBlMP, id);
}

// CHR_Bl_MP "FT_EffE"
unsigned int GfBdatChrBlMP::fn_71001F4F10(unsigned int id) const {
    return fn_71001F2420(*m_fpChrBlMP, id);
}

// CHR_Bl_MP "HpMin"
unsigned int GfBdatChrBlMP::fn_71001F4F20(unsigned int id) const {
    return fn_71001F2530(*m_fpChrBlMP, id);
}

// CHR_Bl_MP "HpMax"
unsigned int GfBdatChrBlMP::fn_71001F4F30(unsigned int id) const {
    return fn_71001F2640(*m_fpChrBlMP, id);
}

// CHR_Bl_MP "Strength"
unsigned int GfBdatChrBlMP::fn_71001F4F40(unsigned int id) const {
    return fn_71001F2750(*m_fpChrBlMP, id);
}

// CHR_Bl_MP "PowEther"
unsigned int GfBdatChrBlMP::fn_71001F4F50(unsigned int id) const {
    return fn_71001F2860(*m_fpChrBlMP, id);
}

// CHR_Bl_MP "HateInitial"
unsigned int GfBdatChrBlMP::fn_71001F4F60(unsigned int id) const {
    return fn_71001F2970(*m_fpChrBlMP, id);
}

// CHR_Bl_MP "HateMin"
unsigned int GfBdatChrBlMP::fn_71001F4F70(unsigned int id) const {
    return fn_71001F2A80(*m_fpChrBlMP, id);
}

// CHR_Bl_MP "HateMax"
unsigned int GfBdatChrBlMP::fn_71001F4F80(unsigned int id) const {
    return fn_71001F2B90(*m_fpChrBlMP, id);
}

// CHR_Bl_MP "HateSpeed"
float GfBdatChrBlMP::fn_71001F4F90(unsigned int id) const {
    return fn_71001F2CA0(*m_fpChrBlMP, id);
}

// CHR_Bl_MP "RoleHateDuration"
unsigned int GfBdatChrBlMP::fn_71001F4FA0(unsigned int id) const {
    return fn_71001F2DA0(*m_fpChrBlMP, id);
}

// CHR_Bl_MP "RoleHateValue"
unsigned int GfBdatChrBlMP::fn_71001F4FB0(unsigned int id) const {
    return fn_71001F2EB0(*m_fpChrBlMP, id);
}

// CHR_Bl_MP "RoleSkillMax"
unsigned int GfBdatChrBlMP::fn_71001F4FC0(unsigned int id) const {
    return fn_71001F2FC0(*m_fpChrBlMP, id);
}

// CHR_Bl_MP "SPSkillMax"
unsigned int GfBdatChrBlMP::fn_71001F4FD0(unsigned int id) const {
    return fn_71001F30D0(*m_fpChrBlMP, id);
}

// CHR_Bl_MP "SPSkillBrowAdditiveStateWeight"
float GfBdatChrBlMP::fn_71001F4FE0(unsigned int id) const {
    return fn_71001F31E0(*m_fpChrBlMP, id);
}

// CHR_Bl_MP "SPSkillEyeAdditiveStateWeight"
float GfBdatChrBlMP::fn_71001F4FF0(unsigned int id) const {
    return fn_71001F32E0(*m_fpChrBlMP, id);
}

// CHR_Bl_MP "LowHitPointRatio"
float GfBdatChrBlMP::fn_71001F5000(unsigned int id) const {
    return fn_71001F33E0(*m_fpChrBlMP, id);
}

// CHR_Bl_MP "SearchRadius"
float GfBdatChrBlMP::fn_71001F5010(unsigned int id) const {
    return fn_71001F34E0(*m_fpChrBlMP, id);
}

// CHR_Bl_MP "SearchColliderShape"
unsigned int GfBdatChrBlMP::fn_71001F5020(unsigned int id) const {
    return fn_71001F35E0(*m_fpChrBlMP, id);
}

// CHR_Bl_MP "SearchColliderID"
unsigned int GfBdatChrBlMP::fn_71001F5030(unsigned int id) const {
    return fn_71001F36F0(*m_fpChrBlMP, id);
}

// CHR_Bl_MP "SearchColliderOffsetX"
float GfBdatChrBlMP::fn_71001F5040(unsigned int id) const {
    return fn_71001F3800(*m_fpChrBlMP, id);
}

// CHR_Bl_MP "SearchColliderOffsetZ"
float GfBdatChrBlMP::fn_71001F5050(unsigned int id) const {
    return fn_71001F3900(*m_fpChrBlMP, id);
}

// CHR_Bl_MP "SearchColliderOffsetY"
float GfBdatChrBlMP::fn_71001F5060(unsigned int id) const {
    return fn_71001F3A00(*m_fpChrBlMP, id);
}

// CHR_Bl_MP "SearchAttackRadius"
float GfBdatChrBlMP::fn_71001F5070(unsigned int id) const {
    return fn_71001F3B00(*m_fpChrBlMP, id);
}

// CHR_Bl_MP "GuardEffectRootID"
unsigned int GfBdatChrBlMP::fn_71001F5080(unsigned int id) const {
    return fn_71001F3C00(*m_fpChrBlMP, id);
}

// CHR_Bl_MP "GuardEffectOffsetX"
float GfBdatChrBlMP::fn_71001F5090(unsigned int id) const {
    return fn_71001F3D10(*m_fpChrBlMP, id);
}

// CHR_Bl_MP "GuardEffectOffsetY"
float GfBdatChrBlMP::fn_71001F50A0(unsigned int id) const {
    return fn_71001F3E10(*m_fpChrBlMP, id);
}

// CHR_Bl_MP "GuardEffectOffsetZ"
float GfBdatChrBlMP::fn_71001F50B0(unsigned int id) const {
    return fn_71001F3F10(*m_fpChrBlMP, id);
}

// CHR_Bl_MP "HitCountDropCount"
unsigned int GfBdatChrBlMP::fn_71001F50C0(unsigned int id) const {
    return fn_71001F4010(*m_fpChrBlMP, id);
}

// CHR_Bl_MP "HitCountDropCountFever"
unsigned int GfBdatChrBlMP::fn_71001F50D0(unsigned int id) const {
    return fn_71001F4120(*m_fpChrBlMP, id);
}
}  // namespace gf
