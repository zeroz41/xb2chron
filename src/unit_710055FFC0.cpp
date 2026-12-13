// Switch 2 only: wave-battle helpers with no symbol, RTTI or donor naming them or this unit (free functions in gf:
// nothing shows a class they would belong to).
#include "gf/FileStaticVec3.h"  // this file constructs the two constants (its static initializer)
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
#include "classes/gf/GfGameMercenaries.h"
#include "gf/GfDataMercenaries.h"
#include "gf/GfDataBlade.h"
#include "gf/GfMenuObjUtil.h"
#include "classes/gf/unit_7100566080.h"
#include "classes/gf/GfMenuBladeList.h"
#include <algorithm>
#include <cstring>

namespace gf {

// the attribute each attribute pairs with (fn_7100563860, fn_71005640A0, fn_7100564BE0; the name is not the
// original's: lbl_7100C321B4)
static const unsigned char s_pairAttribute[9] = {0, 2, 1, 6, 5, 4, 3, 8, 7};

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

bool fn_7100562260(unsigned int row, GfMenuBladeList* bladeList, GfMenuBladeList* out) {
    out->clear();
    GfMenuBladeList list;
    for (const MenuBladeInfo& info : bladeList->m_list) {
        if (info.m_blade != 0 && !GfDataBlade::isCommonBlade(info.m_blade)) {
            list.addContents(info);
        }
    }
    MissionBladeEntries entries;
    if (!fn_7100562580(&list, entries)) {
        return false;
    }
    MissionBladeIndices role2;
    MissionBladeIndices role1;
    MissionBladeIndices role3;
    if (!fn_71005628A0(row, entries, role2, role1, role3, &list, true)) {
        return false;
    }
    for (unsigned int index : role2) {
        out->addContents(list.getContents(entries[index].m_index));
    }
    for (unsigned int index : role1) {
        out->addContents(list.getContents(entries[index].m_index));
    }
    for (unsigned int index : role3) {
        out->addContents(list.getContents(entries[index].m_index));
    }
    return out->getSize() != 0;
}

// MP_Common_Difficulty's float "Value" of row (the helper's name is not the original's)
static inline float difficultyValue(unsigned char* fp, int row) {
    Bdat::uVal value;
    value.ulong = Bdat::getValCheck(fp, "Value", row, 8);
    return value.real;
}

// the MP_Common_Difficulty "Value" a blade's attack is divided by for its role (rows 14, 13, 15 for roles 1..3; the
// helper's name is not the original's)
static inline float roleValue(unsigned char* fp, unsigned int role) {
    switch (role) {
    case 1: return difficultyValue(fp, 14);
    case 2: return difficultyValue(fp, 13);
    case 3: return difficultyValue(fp, 15);
    }
    return 0.0f;
}

bool fn_7100562580(const GfMenuBladeList* bladeList, MissionBladeEntries& entries) {
    if (bladeList->getSize() == 0) {
        return false;
    }
    unsigned char* fp = GfDataBdat::getFP(BDAT_MP_Common_Difficulty);
    for (unsigned int i = 0; i < bladeList->getSize(); i++) {
        unsigned int blade = bladeList->getContents(i).m_blade;
        float attack;
        {
            DataParamAcc acc(4, blade, GimmickType(0));
            unsigned int min = acc.getNorAtkDmgMin(true);
            unsigned int max = acc.getNorAtkDmgMax(true);
            attack = static_cast<float>((min + max) / 2) / roleValue(fp, GfDataBlade::getRole(blade));
        }
        float base = difficultyValue(fp, 17);
        float trust = static_cast<float>(GfDataBlade::getTrustRank(blade)) * difficultyValue(fp, 16);
        MissionBladeEntry entry = {};
        entry.m_blade = blade;
        entry.m_index = i;
        entry.m_role = GfDataBlade::getRole(blade);
        entry.m_power = attack + trust + base;
        entries.emplace_back(entry);
    }
    std::sort(entries.begin(), entries.end(),
              [](const MissionBladeEntry& a, const MissionBladeEntry& b) { return a.m_power > b.m_power; });
    return entries.size() != 0;
}

bool fn_71005633C0(unsigned int row, GfMenuBladeList* bladeList, float* rate, unsigned int* message) {
    MissionBladeEntries entries;
    if (!fn_7100562580(bladeList, entries)) {
        return false;
    }
    MissionBladeIndices role2;
    MissionBladeIndices role1;
    MissionBladeIndices role3;
    for (unsigned int i = 0; i < static_cast<unsigned int>(entries.size()); i++) {
        MissionBladeIndices* list;
        switch (entries[i].m_role) {
        case 2: list = &role2; break;
        case 1: list = &role1; break;
        default: list = &role3; break;
        }
        list->push_back(i);
    }
    if (!fn_7100563860(row, entries, role2, role1, role3, rate)) {
        return false;
    }
    unsigned char* fp = GfDataBdat::getFP(BDAT_MP_Common);
    unsigned char* difficultyFp = GfDataBdat::getFP(BDAT_MP_Common_Difficulty);
    unsigned int count = bladeList->getSize();
    bool lacking = role2.size() == 0 || role3.size() == 0;
    int limitRow = 0;
    switch (count) {
    case 1: limitRow = 5; break;
    case 2: limitRow = 6; break;
    case 3: limitRow = 7; break;
    case 4: limitRow = 8; break;
    case 5:
        if (lacking) {
            limitRow = 9;
        }
        break;
    case 6:
        if (lacking) {
            limitRow = 10;
        }
        break;
    }
    float limit = limitRow != 0 ? difficultyValue(difficultyFp, limitRow) : 1.0f;
    float value;
    if (limit != 1.0f) {
        float max = limit * 100.0f;
        value = max < *rate ? max : *rate;
    } else {
        float max = fn_7100563C00();
        value = max < *rate ? max : *rate;
    }
    *rate = value;
    int messageRow = 0;
    if (count < 4) {
        messageRow = 0x43;
    } else if (role3.size() == 0) {
        messageRow = 0x44;
    } else if (role2.size() == 0) {
        messageRow = 0x45;
    } else if (*rate < 100.0f) {
        messageRow = 0x43;
    } else if (count != 4) {
        messageRow = 0x42;
    }
    *message = messageRow != 0 ? Bdat::getValCheckU16(fp, "Value", messageRow) : 0;
    return count != 0;
}

// marks the first two listed blades whose attributes pair (s_pairAttribute), unless one is marked already (inlined
// into fn_71005640A0 and fn_7100563860; the name is not the original's)
static void markAttributePairs(MissionBladeEntries& entries, const MissionBladeIndices& list) {
    for (unsigned int index : list) {
        if (entries[index].m_attrPair) {
            return;
        }
    }
    for (unsigned int index : list) {
        MissionBladeEntry& entry = entries[index];
        unsigned char pair = s_pairAttribute[GfDataBlade::getAttribute(entry.m_blade)];
        for (unsigned int otherIndex : list) {
            if (index == otherIndex) {
                continue;
            }
            MissionBladeEntry& other = entries[otherIndex];
            if (pair == GfDataBlade::getAttribute(other.m_blade)) {
                entry.m_attrPair = true;
                other.m_attrPair = true;
                return;
            }
        }
    }
}

bool fn_7100563860(unsigned int row, MissionBladeEntries& entries, const MissionBladeIndices& role2,
                   const MissionBladeIndices& role1, const MissionBladeIndices& role3, float* rate) {
    unsigned char* fp = GfDataBdat::getFP(BDAT_MP_Common_Difficulty);
    MissionBladeIndices all;
    all.insert(all.end(), role2.begin(), role2.end());
    all.insert(all.end(), role1.begin(), role1.end());
    all.insert(all.end(), role3.begin(), role3.end());
    bool result = all.size() != 0;  // size() and not empty(): the original compares end with begin
    if (result) {
        fn_7100565AC0(row, entries, all);
        markAttributePairs(entries, all);
        fn_7100565CE0(entries, all);
        float pairRate = 1.0f;
        for (unsigned int index : all) {
            if (entries[index].m_attrPair == true) {
                pairRate = difficultyValue(fp, 11);
                break;
            }
        }
        float comboRate = 1.0f;
        for (unsigned int index : all) {
            if (entries[index].m_combo == true) {
                comboRate = difficultyValue(fp, 12);
                break;
            }
        }
        float power = 0.0f;
        for (unsigned int index : all) {
            power += entries[index].m_power;
        }
        unsigned short reference =
            Bdat::getValCheckU16(GfDataBdat::getFP(BDAT_MP_MissionList), "DifficultyReference", row);
        float value = comboRate * (pairRate * power);
        if (value <= 0.0f) {
            value = 1.0f;
        }
        *rate = value / static_cast<float>(reference * 3 * 2) * 100.0f;
    }
    return result;
}

float fn_7100563C00() {
    Bdat::uVal value;
    value.ulong = Bdat::getValCheck(GfDataBdat::getFP(BDAT_MP_Common_Difficulty), "Value", 18, 8);
    return value.real;
}

bool fn_7100563C40(unsigned int row, const GfWaveBattleMoverCtrl::Settings* settings) {
    unsigned int mission = mm::mtl::PtrSingleton<GfBdatMP>::sys()->fn_7100238A00(row);
    GfRequestBladeData data = {};
    if (GfGameMercenaries::getMissionFlag(mission) == 0) {
        return false;
    }
    for (unsigned int i = 0; i < 3; i++) {
        if (GfDataMercenaries::fn_71002A15F0(data, mission, row, i)) {
            if (fn_7100563D80(data, settings) < static_cast<unsigned int>(data.m_count == 0 ? 1 : data.m_count)) {
                return false;
            }
        }
    }
    return true;
}

// the condition's arts and field skill and their levels, 0 for a condition of another type (for the second and
// third arts and skills the code tests the type again; the helpers' names are not the original's)
static inline unsigned int condArts(const GfRequestBladeData& data) { return data.m_type == 5 ? data.m_param : 0; }
static inline unsigned int condArtsLevel(const GfRequestBladeData& data) {
    return data.m_type == 5 ? data.m_level : 0;
}
static inline unsigned int condFieldSkill(const GfRequestBladeData& data) {
    return data.m_type == 6 ? data.m_param : 0;
}
static inline unsigned int condFieldSkillLevel(const GfRequestBladeData& data) {
    return data.m_type == 6 ? data.m_level : 0;
}

unsigned int fn_7100563D80(const GfRequestBladeData& data, const GfWaveBattleMoverCtrl::Settings* settings) {
    unsigned int count = 0;
    for (int i = 0; i < 6; i++) {
        unsigned int id = settings->m_bladeIds[i];
        if (id == 0) {
            continue;
        }
        DataParamAcc acc(4, id, GimmickType(0));
        switch (data.m_type) {
        case 1:
            if (data.m_param == GfMenuObjUtil::fn_7100528A90(acc.getWeaponType(-1, false))) {
                count++;
            }
            break;
        case 2:
            if (data.m_level <= GfDataBlade::getBladePower(acc.isValid() ? acc.getBdatId() : 0)) {
                count++;
            }
            break;
        case 3:
            if (data.m_param == acc.getQuestRace()) {
                count++;
            }
            break;
        case 4:
            if (data.m_param == acc.getGender()) {
                count++;
            }
            break;
        case 5:
            for (unsigned int j = 0; j < 3; j++) {
                if (condArts(data) == acc.getBladeArts(j, false) &&
                    condArtsLevel(data) <= acc.getBladeArtsLevel(j, false)) {
                    count++;
                    break;
                }
            }
            break;
        case 6:
            for (unsigned int j = 0; j < 3; j++) {
                if (condFieldSkill(data) == acc.getFieldSkill(j, false) &&
                    condFieldSkillLevel(data) <= acc.getFieldSkillLevel(j, false)) {
                    count++;
                    break;
                }
            }
            break;
        case 7:
            if (data.m_param == acc.getAttribute(-1, false)) {
                count++;
            }
            break;
        }
    }
    return count;
}

void fn_71005640A0(unsigned int row, MissionBladeEntries& entries, MissionBladeIndices& role2,
                   MissionBladeIndices& role1, MissionBladeIndices& role3, int role, unsigned int index,
                   bool mark) {
    MissionBladeIndices* list;
    if (role == 2) {
        list = &role2;
    } else if (role == 1) {
        list = &role1;
    } else {
        list = &role3;
    }
    entries[index].m_selected = true;
    list->push_back(index);
    if (GfMenuObjUtil::isBladeHana(entries[index].m_blade)) {
        for (MissionBladeEntry& entry : entries) {
            if (GfMenuObjUtil::isBladeHana(entry.m_blade)) {
                entry.m_blocked = true;
            }
        }
    }
    if (mark && role2.size() + role1.size() + role3.size() >= 2) {
        MissionBladeIndices all;
        all.insert(all.end(), role2.begin(), role2.end());
        all.insert(all.end(), role1.begin(), role1.end());
        all.insert(all.end(), role3.begin(), role3.end());
        fn_7100565AC0(row, entries, all);
        markAttributePairs(entries, all);
        fn_7100565CE0(entries, all);
    }
}

// the rank of a success rate: 1 from MP_Common_Difficulty "Value" 1 on, 2 from "Value" 2, 3 from "Value" 3, 4 from
// "Value" 4, else 5 (the helper's name is not the original's)
static inline unsigned int rateRank(float rate) {
    unsigned char* fp = GfDataBdat::getFP(BDAT_MP_Common_Difficulty);
    if (rate >= difficultyValue(fp, 1)) {
        return 1;
    }
    if (rate >= difficultyValue(fp, 2)) {
        return 2;
    }
    if (rate >= difficultyValue(fp, 3)) {
        return 3;
    }
    if (rate >= difficultyValue(fp, 4)) {
        return 4;
    }
    return 5;
}

bool fn_71005643E0(MissionBladeEntries& entries, MissionBladeIndices& role2, MissionBladeIndices& role1,
                   MissionBladeIndices& role3, int role) {
    MissionBladeIndices* plist;
    if (role == 2) {
        plist = &role2;
    } else if (role == 1) {
        plist = &role1;
    } else {
        plist = &role3;
    }
    MissionBladeIndices& list = *plist;
    // a found index, not the loop counter tested after the loop: with `if (i < 0)` the break joins the code after
    // the loop and the last bonus test reads as `cmp #1` instead of the original's `tbnz`
    int found = -1;
    for (int i = list.size() - 1; i >= 0; i--) {
        MissionBladeEntry& entry = entries[list[i]];
        if (!entry.m_combo && !entry.m_attrPair && !entry.m_missionSkill) {
            entry.m_selected = false;
            found = i;
            break;
        }
    }
    if (found < 0) {
        return false;
    }
    if (GfMenuObjUtil::isBladeHana(entries[list[found]].m_blade)) {
        for (MissionBladeEntry& other : entries) {
            if (GfMenuObjUtil::isBladeHana(other.m_blade)) {
                other.m_blocked = false;
            }
        }
    }
    list.erase(list.begin() + found);
    return true;
}

bool fn_7100564520(unsigned int row, MissionBladeEntries& entries, MissionBladeIndices& role2,
                   MissionBladeIndices& role1, MissionBladeIndices& role3, int role, unsigned int index,
                   unsigned int rank) {
    MissionBladeIndices* plist;
    if (role == 2) {
        plist = &role2;
    } else if (role == 1) {
        plist = &role1;
    } else {
        plist = &role3;
    }
    MissionBladeIndices& list = *plist;
    if (list.size() == 0) {
        return false;
    }
    int i;
    for (i = list.size() - 1; i >= 0; i--) {
        MissionBladeEntry& leaving = entries[list[i]];
        if (!leaving.m_combo && !leaving.m_attrPair && !leaving.m_missionSkill) {
            break;
        }
    }
    if (i < 0) {
        return false;
    }
    list.erase(list.begin() + i);
    MissionBladeEntry& entry = entries[index];
    MissionBladeIndices* addList;
    if (entry.m_role == 2) {
        addList = &role2;
    } else if (entry.m_role == 1) {
        addList = &role1;
    } else {
        addList = &role3;
    }
    addList->push_back(entry.m_index);
    float rate = 0.0f;
    if (!fn_7100563860(row, entries, role2, role1, role3, &rate)) {
        return false;
    }
    return rateRank(rate) <= rank;
}

void fn_7100565AC0(unsigned int row, MissionBladeEntries& entries, const MissionBladeIndices& list) {
    for (unsigned int index : list) {
        if (entries[index].m_missionSkill) {
            return;
        }
    }
    std::unordered_set<unsigned int, std::hash<unsigned int>, std::equal_to<unsigned int>,
                       mm::mtl::StlAllocator<unsigned int> >
        skills = fn_7100566080(row);
    for (unsigned int index : list) {
        MissionBladeEntry& entry = entries[index];
        DataParamAcc acc(4, entry.m_blade, GimmickType(0));
        for (unsigned int i = 0; i < 3; i++) {
            if (acc.getFieldSkillLevel(i, false) != 0 &&
                std::find(skills.begin(), skills.end(), acc.getFieldSkill(i, false)) != skills.end()) {
                entry.m_missionSkill = true;
            }
        }
    }
}

std::unordered_set<unsigned int, std::hash<unsigned int>, std::equal_to<unsigned int>,
                   mm::mtl::StlAllocator<unsigned int> >
fn_7100566080(unsigned int row) {
    unsigned int mission = GfBdatMP::sys()->fn_7100238A00(row);
    std::unordered_set<unsigned int, std::hash<unsigned int>, std::equal_to<unsigned int>,
                       mm::mtl::StlAllocator<unsigned int> >
        skills;
    for (unsigned int slot = 0; slot < 3; slot++) {
        unsigned int skill = GfDataMercenaries::fn_71002A0FD0(mission, row, slot);
        if (skill != 0) {
            skills.insert(skill);
        }
    }
    return skills;
}

}  // namespace gf
