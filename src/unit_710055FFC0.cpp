// Switch 2 only: wave-battle helpers with no symbol, RTTI or donor naming them or this unit (free functions in gf:
// nothing shows a class they would belong to).
#include "unit_710055FFC0.h"
#include "classes/gf/unit_71005B6980.h"
#include "classes/gf/WaveChrData.h"
#include "classes/gf/GfComEffectCaster.h"
#include "classes/gf/GfComSlot.h"
#include "classes/gf/GfObj.h"
#include "classes/fw/EffectManager.h"
#include "fw/Transform.h"
#include "gf/GfObjAcc.h"
#include "mm/Mat44.h"
#include "classes/gf/GfBdatMP.h"
#include "classes/gf/GfDataBdat.h"
#include "classes/gf/DataParamAcc.h"
#include "gf/GfBdatId.h"
#include "gf/GfDataMap.h"
#include "gf/SDataWeather.h"
#include "plugin/Bdat.h"
#include "classes/gmk/AGmkBase.h"
#include "classes/gf/GfMountManager.h"
#include "classes/gf/GfWeapon.h"
#include "classes/fw/EffectPoint.h"
#include "mm/mtl/FixStr.h"
#include <cstring>

namespace gf {

void fn_710055FFC0(unsigned int mission, unsigned int mapJump) {
    GfBdatMP* mp = mm::mtl::PtrSingleton<GfBdatMP>::sys();
    unsigned int mapId = GfDataMap::getMapID(mapJump);
    unsigned int weather = mp->fn_7100238A10(mission);
    WeatherParam* env = GfDataMap::getWeatherParam(mapId);
    if (env->m_mapId == mapId) {
        env->m_id = static_cast<WEATHERID>(weather < 4 ? weather + 1 : 5);
        env->m_time = 0.0f;
        env->m_timeMax = 100.0f;
    }
}

float fn_7100560600(float value) {
    float limit = Bdat::getValCheckU16(GfDataBdat::getFP(BDAT_MP_Common), "Value", 24) / 100.0f;
    if (value >= limit) {
        return 0.0f;
    }
    return 1.0f - value * (1.0f / limit);
}

int fn_7100560680(unsigned char level) {
    switch (level) {
    case 1: return 10;
    case 2: return 11;
    case 3: return 12;
    case 4: return 13;
    case 5: return 14;
    case 6: return 15;
    case 7: return 16;
    case 8: return 17;
    }
    return 0;
}

int fn_71005606A0(unsigned char kind, unsigned char side, bool alt) {
    switch (side) {
    case 0:
        switch (kind) {
        case 1: return alt ? 2 : 1;
        case 2: return alt ? 4 : 3;
        }
        break;
    case 1:
        switch (kind) {
        case 1: return alt ? 6 : 5;
        case 2: return alt ? 8 : 7;
        }
        break;
    }
    return 0;
}

int fn_7100560760(const char* packName) {
    if (packName != nullptr && packName[0] != '\0') {
        unsigned char* fp = GfDataBdat::getFP(BDAT_BTL_SE);
        int top = Bdat::getIdTop(fp);
        int count = Bdat::getIdCount(fp);
        for (int id = top; id < top + count; id++) {
            const char* name = reinterpret_cast<const char*>(Bdat::getValCheck(fp, "PackName", id, 7));
            if (name != nullptr && std::strcmp(name, packName) == 0) {
                return id;
            }
        }
    }
    return 0;
}

bool fn_7100560810(mm::mtl::FixedVector<fw::EffectPack*, 8>& packs, GfObj* obj, int kind, int id,
                   unsigned char flag) {
    if (GfComEffectCaster* caster = obj->getComponent<GfComEffectCaster>(GFCOM_SLOT_EFFECT_CASTER)) {
        if (kind == 0) {
            caster->getEffectPack(packs);
        } else if (kind == 1) {
            caster->getWeaponEffectPack(packs, id, flag);
        }
    }
    return false;
}

// whether the FLD_FieldSkillSetting row's field skill 1 or 2 is one gimmick has at its level or higher (the
// helper's name is not the original's; ids outside [top, end) have none)
static inline bool hasRowFieldSkill(unsigned char* fp, int row, int top, int end, unsigned int gimmick) {
    if (top <= row && row < end) {
        unsigned short skill = Bdat::getValCheckU16(fp, "FieldSkillID1", row);
        if (skill != 0) {
            unsigned char level = Bdat::getValCheckU8(fp, "FieldSkillLevel1", row);
            if (fn_7100560C00(gimmick, skill) >= level) {
                return true;
            }
        }
        skill = Bdat::getValCheckU16(fp, "FieldSkillID2", row);
        if (skill != 0) {
            unsigned char level = Bdat::getValCheckU8(fp, "FieldSkillLevel2", row);
            if (fn_7100560C00(gimmick, skill) >= level) {
                return true;
            }
        }
    }
    return false;
}

bool fn_71005608B0(GF_OBJ_HANDLE* gmkHandle, unsigned int id) {
    bool result = false;
    if (gmkHandle != reinterpret_cast<GF_OBJ_HANDLE*>(-1)) {
        gmk::AGmkBase* gmk = gmk::getBindedGmkInst(gmkHandle);
        if (gmk != nullptr) {
            unsigned short rsc =
                Bdat::getValCheckU16(gmk->getBindedBdatFp(), "RSC_ID", gmk->m_createInfo.m_bdatId);
            unsigned char* rscFp = GfDataBdat::getFP(BDAT_RSC_MPlusGmkList);
            int fsid1 = Bdat::getValCheckU16(rscFp, "FSID1", rsc);
            int fsid2 = Bdat::getValCheckU16(rscFp, "FSID2", rsc);
            int fsid3 = Bdat::getValCheckU16(rscFp, "FSID3", rsc);
            unsigned char* fp = GfDataBdat::getFP(BDAT_FLD_FieldSkillSetting);
            int top = Bdat::getIdTop(fp);
            int end = top + Bdat::getIdCount(fp);
            if (hasRowFieldSkill(fp, fsid1, top, end, id) || hasRowFieldSkill(fp, fsid2, top, end, id) ||
                hasRowFieldSkill(fp, fsid3, top, end, id)) {
                result = true;
            }
        }
    }
    return result;
}

short fn_7100560C00(unsigned int gimmick, unsigned short skill) {
    DataParamAcc acc(4, gimmick, GimmickType(0));
    for (unsigned int i = 0; i < 3; i++) {
        if (acc.getFieldSkill(i, false) == skill) {
            return acc.getFieldSkillLevel(i, false);
        }
    }
    return 0xFFFF;
}

bool fn_7100561340(GF_OBJ_HANDLE* handle, unsigned int kind, int index, mm::Mat44& point, mm::Mat44& objMatrix) {
    switch (kind) {
    case 0:
        break;
    case 1:
    case 2:
    {
        GfWeapon* weapon = GfMountManager::getGfWeapon(handle, GFATTACH(0));
        handle = weapon->getObjHandle(index > 100, weapon->m_useSecond);
        break;
    }
    default:
        return false;
    }
    if (handle == reinterpret_cast<GF_OBJ_HANDLE*>(-1)) {
        return false;
    }
    GfObjAcc acc(handle);
    GfComEffectCaster* caster = acc.getObj()->getComponent<GfComEffectCaster>(GFCOM_SLOT_EFFECT_CASTER);
    if (caster == nullptr) {
        return false;
    }
    static const char* const formats[] = {"EFP_ATK_%03d", "EFP_MZL_%03d", "EFP_WPN_%03d"};
    mm::mtl::FixStr<32> name;
    name.format(formats[kind], index);
    fw::EffectPoint* points = caster->getEffectPoint();
    int pointIndex = points->getPointIndex(name.m_str);
    if (pointIndex < 0 || pointIndex >= points->getPointCount()) {
        return false;
    }
    point = points->getPointTransform(pointIndex);
    objMatrix = acc.fn_71006010E0();
    return true;
}

bool fn_7100561740(const fw::Transform& frame, const mm::Vec3& extent, const mm::Vec3& offset, const mm::Vec3& dir,
                   mm::Vec3& out) {
    return fn_7100561760(frame, extent, offset, dir, 0x10000, out);
}

bool fn_7100561C80(const fw::Transform& frame, const mm::Vec3& extent, const mm::Vec3& offset, const mm::Vec3& dir,
                   mm::Vec3& out) {
    return fn_7100561760(frame, extent, offset, dir, 0x20000, out);
}

bool fn_7100562200(unsigned int row, GfMenuBladeList* bladeList, unsigned int* difficulty) {
    *difficulty = Bdat::getValCheckU8(GfDataBdat::getFP(BDAT_MP_MissionList), "Difficulty", row);
    return true;
}

float fn_7100563C00() {
    Bdat::uVal value;
    value.ulong = Bdat::getValCheck(GfDataBdat::getFP(BDAT_MP_Common_Difficulty), "Value", 18, 8);
    return value.real;
}

}  // namespace gf
