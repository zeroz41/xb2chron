#include "classes/gf/GfMenuMissionAdapter.h"
#include "classes/gf/GfMenuMissionAdapter/ListConverter.h"
#include "classes/gf/GfMenuMissionAdapter/ReferenceConverter.h"
#include "classes/gf/GfMenuMissionAdapter/ReferenceMissionConverter.h"
#include "classes/gf/GfMenuBladeList.h"
#include "classes/gf/GfMenuIDList.h"
#include "classes/gf/GfMenuReference.h"
#include "classes/gf/GfMenuReferenceNumber.h"
#include "gf/GfDataMercenaries.h"
#include "classes/gf/GfGameMercenaries.h"
#include "ui/UIStr.h"
#include "fw/LangUtil.h"
#include <stdio.h>
#include "gf/GfDataBladeArts.h"
#include "gf/GfDataFieldSkill.h"
#include "classes/gf/DataParamAcc.h"
#include "classes/gf/GfDataBdat.h"
#include "classes/gf/GfBdatMP.h"
#include "plugin/Bdat.h"
#include "gf/GfDataQuest.h"
#include "ui/uiDateTime.h"
#include "gf/GfMenuObjUtil.h"
#include "classes/gf/GfFieldTime.h"
#include "classes/gf/GfAllocator.h"
#include "classes/ui/UIObjectAcc.h"
#include "classes/ui/UIObjectPlugin.h"
#include "classes/ui/UIObjectNumberPlugin.h"
#include "unit_710055FFC0.h"
#include "unit_710056D720.h"
#include "gf/FileStaticVec3.h"   // Switch 2: these units construct its two constants
#include "classes/gf/unit_71003B8DB0.h"
#include "classes/gf/TUnk_E31EF0.h"
#include "classes/gf/unit_71005BA290.h"
#include "classes/gf/GfObj.h"
#include "classes/gf/GfComSlot.h"
#include "gf/GfObjUtil.h"

namespace gf {

// TUnk_E31EA8's last callbacks, virtuals, constructor and destructor: they lie in this unit's split range (the class's
// table and fn_71003B8DB0 are unit_71003B8DB0's)
bool TUnk_E31EA8::fn_71003B90A0(GF_OBJ_HANDLE* handle) {
    GfObj* obj = GfObjUtil::getObj(handle);
    if (obj == nullptr) {
        return false;
    }
    TUnk_E3FD40* property = obj->getComponent<TUnk_E3FD40>(GFCOM_SLOT_PROPERTY);
    if (property == nullptr) {
        return false;
    }
    switch (property->fn_71005BBFB0()) {
    case 1:
        setNumber(1);
        break;
    case 2:
        setNumber(0);
        break;
    case 3:
        setNumber(2);
        break;
    }
    return true;
}

bool TUnk_E31EA8::fn_71003B9140(GF_OBJ_HANDLE* handle) {
    GfObj* obj = GfObjUtil::getObj(handle);
    if (obj == nullptr) {
        return false;
    }
    TUnk_E3FD40* property = obj->getComponent<TUnk_E3FD40>(GFCOM_SLOT_PROPERTY);
    if (property == nullptr) {
        return false;
    }
    setNumber(property->fn_71005BC950());
    return true;
}

bool TUnk_E31EA8::fn_71003B91C0(GF_OBJ_HANDLE* handle) {
    GfObj* obj = GfObjUtil::getObj(handle);
    if (obj == nullptr) {
        return false;
    }
    TUnk_E3FD40* property = obj->getComponent<TUnk_E3FD40>(GFCOM_SLOT_PROPERTY);
    if (property == nullptr) {
        return false;
    }
    setNumber(property->fn_71005BC990());
    return true;
}

void TUnk_E31EA8::update(const fw::UpdateInfo& info) {
    if ((m_flags & 3) != 0 && m_update.isValid()) {
        setDisp(m_update(m_handle));
        m_flags &= ~1;
    }
}

void TUnk_E31EA8::changeGfObj(GF_OBJ_HANDLE* handle) {
    if (m_handle != handle) {
        m_handle = handle;
        setChange();
    }
}

TUnk_E31EA8::TUnk_E31EA8(ui::UIObjectPlugin* plugin, bool changed, GF_OBJ_HANDLE* handle,
                         bool (TUnk_E31EA8::*func)(GF_OBJ_HANDLE*))
    : GfMenuAdapter(plugin, false, changed), m_handle(handle) {
    m_update.set(this, func);
}

TUnk_E31EA8::~TUnk_E31EA8() {}

// TUnk_E31EF0's types: title, message, page, thumbnail (the plugins: text, text, text, image index)
static TUnk_E31EF0::TypeSetup s_tipsTypeSetups[] = {
    {&TUnk_E31EF0::fn_71003B95A0, {2, 0, 0}},
    {&TUnk_E31EF0::fn_71003B9660, {2, 0, 0}},
    {&TUnk_E31EF0::fn_71003B9730, {2, 0, 0}},
    {&TUnk_E31EF0::fn_71003B97B0, {1, 0, 0}},
};

TUnk_E31EF0::TUnk_E31EF0(ui::UIObjectPlugin* plugin, bool changed)
    : GfMenuAdapter(plugin, false, changed), m_update(), m_id(0), m_page(0), m_pages(0), m_pageText(),
      m_idReference(nullptr), m_pageReference(nullptr) {}

TUnk_E31EF0::~TUnk_E31EF0() {
    if (m_idReference != nullptr) {
        delete m_idReference;
        m_idReference = nullptr;
    }
    if (m_pageReference != nullptr) {
        delete m_pageReference;
        m_pageReference = nullptr;
    }
}

TUnk_E31EF0* TUnk_E31EF0::create(unsigned int handle, unsigned int type, bool changed) {
    ui::UIObjectAcc acc(handle);
    if (acc.m_object == nullptr) {
        return nullptr;
    }
    const TypeSetup& setup = s_tipsTypeSetups[type];
    ui::UIObjectPlugin* plugin = createPlugin(handle, setup.plugin);
    if (plugin == nullptr) {
        return nullptr;
    }
    TUnk_E31EF0* adapter = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8)
        TUnk_E31EF0(plugin, changed);
    adapter->m_update.set(adapter, setup.func);
    plugin->release();
    return adapter;
}

bool TUnk_E31EF0::fn_71003B95A0(int id, int page, int pages) {
    if (id < 1) {
        return false;
    }
    unsigned char* tips = GfDataBdat::getFP(0x206);
    if (tips == nullptr) {
        return false;
    }
    unsigned char* texts = GfDataBdat::getFP(0x207);
    if (texts == nullptr) {
        return false;
    }
    unsigned short title = Bdat::getVal(tips, "title", id);
    if (title == 0) {
        return false;
    }
    ui::UIStr text(texts, title);
    setText(text);
    return true;
}

bool TUnk_E31EF0::fn_71003B9660(int id, int page, int pages) {
    if (id < 1 || page < 0) {
        return false;
    }
    unsigned char* tips = GfDataBdat::getFP(0x206);
    if (tips == nullptr) {
        return false;
    }
    unsigned char* texts = GfDataBdat::getFP(0x207);
    if (texts == nullptr) {
        return false;
    }
    mm::mtl::FixStr<32> column;
    column.format("text%d", page + 1);
    unsigned short message = Bdat::getVal(tips, column.m_str, id);
    if (message != 0) {
        ui::UIStr text(texts, message);
        setText(text);
    }
    return message != 0;
}

bool TUnk_E31EF0::fn_71003B9730(int id, int page, int pages) {
    bool shown = page >= 0 && pages > 1;
    if (shown) {
        m_pageText.format("%d/%d", page + 1, pages);
        ui::UIStr text;
        text.setupAllocated(m_pageText.m_str);
        setText(text);
    }
    return shown;
}

bool TUnk_E31EF0::fn_71003B97B0(int id, int page, int pages) {
    if (id < 1 || page < 0) {
        return false;
    }
    unsigned char* tips = GfDataBdat::getFP(0x206);
    if (tips == nullptr) {
        return false;
    }
    mm::mtl::FixStr<32> column;
    column.format("image%d", page + 1);
    unsigned short image = Bdat::getVal(tips, column.m_str, id);
    if (image != 0) {
        setNumber(image);
    }
    return image != 0;
}

void fn_71003B9850(unsigned int handle, unsigned int type, mm::mtl::IntrusivePtr<GfMenuReferenceNumber> first,
                   mm::mtl::IntrusivePtr<GfMenuReferenceNumber> second, bool flag) {
    TUnk_E31F18* idReference = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) TUnk_E31F18(first);
    TUnk_E31F18* pageReference = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) TUnk_E31F18(second);
    TUnk_E31EF0* adapter = TUnk_E31EF0::create(handle, type, flag);
    if (adapter != nullptr) {
        adapter->m_idReference = idReference;
        adapter->m_pageReference = pageReference;
    }
}

void TUnk_E31EF0::update(const fw::UpdateInfo& info) {
    if (m_idReference != nullptr) {
        int id = m_idReference->m_reference ? m_idReference->m_reference->m_value : 0;
        if (m_id != id) {
            m_id = id;
            setChange();
        }
    }
    if (m_pageReference != nullptr) {
        int page = 0;
        int pages = 0;
        if (m_pageReference->m_reference) {
            page = m_pageReference->m_reference->m_value;
            pages = m_pageReference->m_reference->m_max;
        }
        if (m_page != page || m_pages != pages) {
            m_page = page;
            m_pages = pages;
            setChange();
        }
    }
    if (m_update.isValid() && (m_flags & 3) != 0) {
        setDisp(m_update(m_id, m_page, m_pages));
        m_flags &= ~1;
    }
}

GfMenuMissionAdapter::GfMenuMissionAdapter(ui::UIObjectPlugin* plugin, bool changed)
    : GfMenuAdapter(plugin, false, changed), m_update(), m_converter(nullptr), m_missionId(0), m_missionRow(0),
      m_stat(0), m_member(0), m_condType(0), m_bladeList(nullptr), m_slot(0), m_useMissionList(false), m_texts(),
      m_textFlip(false), m_reservedF0(0) {}

GfMenuMissionAdapter::~GfMenuMissionAdapter() {
    if (m_converter != nullptr) {
        delete m_converter;
        m_converter = nullptr;
    }
    if (m_bladeList != nullptr) {
        m_bladeList->release();
        m_bladeList = nullptr;
    }
}

inline void GfMenuMissionAdapter::findMissionRow() {
    GfBdatMP* mp = GfBdatMP::get();
    for (unsigned int row = mp->fn_71002389B0(), end = mp->fn_71002389C0(); row < end; row++) {
        if (mp->fn_7100238A00(row) == m_missionId) {
            m_missionRow = row;
            break;
        }
    }
}

GfMenuMissionAdapter* GfMenuMissionAdapter::create(unsigned int handle, unsigned int type, unsigned int mission,
                                                   bool changed, bool findRow) {
    // Display callback and plugin settings for each adapter type, in create's index order. Switch 2 makes it a
    // local static (its fn_71003BCA20 entry's maximum is computed); the name is not the original's.
    static TypeSetup s_typeSetups[] = {
        {&GfMenuMissionAdapter::update_MissionName, {2, 0, 0}},
        {&GfMenuMissionAdapter::update_MissionSummary, {2, 0, 0}},
        {&GfMenuMissionAdapter::update_MissionSummary2, {2, 0, 0}},
        {&GfMenuMissionAdapter::update_MissionCategoryIcon, {1, 0, 0}},
        {&GfMenuMissionAdapter::update_MissionTime, {7, 3, 0}},
        {&GfMenuMissionAdapter::update_MissionTimeRemain, {7, 3, 0}},
        {&GfMenuMissionAdapter::update_MissionStatusIcon, {1, 0, 0}},
        {&GfMenuMissionAdapter::update_MissionStatus, {2, 0, 0}},
        {&GfMenuMissionAdapter::update_MissionStatusColor, {8, 0, 0}},
        {&GfMenuMissionAdapter::update_MissionRewardGold, {0, 0, 999999999}},
        {&GfMenuMissionAdapter::update_MissionRewardGoldBonus, {0, 0, 999999999}},
        {&GfMenuMissionAdapter::update_MissionRewardExp, {0, 0, 999999999}},
        {&GfMenuMissionAdapter::update_MissionRewardZone, {2, 0, 0}},
        {&GfMenuMissionAdapter::update_MissionRewardZonePoint, {0, 0, 99999}},
        {&GfMenuMissionAdapter::update_MissionRewardZonePointBonus, {0, 0, 99999}},
        {&GfMenuMissionAdapter::update_MissionRewardIdeaPoint, {0, 0, 9999}},
        {&GfMenuMissionAdapter::update_MissionRewardMerPoint, {0, 0, 99999}},
        {&GfMenuMissionAdapter::update_MissionFieldSkill, {2, 0, 0}},
        {&GfMenuMissionAdapter::update_MissionCond, {2, 0, 0}},
        {&GfMenuMissionAdapter::update_MissionCondIcon, {1, 0, 0}},
        {&GfMenuMissionAdapter::update_MissionCondParam, {0, 0, 99}},
        {&GfMenuMissionAdapter::update_MissionCondLv, {0, 0, 9}},
        {&GfMenuMissionAdapter::update_MissionCondParamIcon, {1, 0, 0}},
        {&GfMenuMissionAdapter::update_MissionCondBladeMax, {0, 0, 6}},
        {&GfMenuMissionAdapter::update_MissionCondBladeCount, {0, 0, 144}},
        {&GfMenuMissionAdapter::update_MissionCondCheckIcon, {1, 0, 0}},
        {&GfMenuMissionAdapter::update_MissionCondCheckDisp, {3, 0, 0}},
        {&GfMenuMissionAdapter::update_MissionTeamIcon, {1, 0, 0}},
        {&GfMenuMissionAdapter::update_MissionPartyIcon, {1, 0, 0}},
        {&GfMenuMissionAdapter::update_MissionStateIcon, {1, 0, 0}},
        {&GfMenuMissionAdapter::update_MissionNewDisp, {3, 0, 0}},
        {&GfMenuMissionAdapter::update_MissionProgressDisp, {3, 0, 0}},
        {&GfMenuMissionAdapter::update_MissionFieldSkillDisp, {3, 0, 0}},
        {&GfMenuMissionAdapter::update_MissionFieldSkillColor, {8, 0, 0}},
        {&GfMenuMissionAdapter::update_MemberFieldSkillLv, {0, 0, 0}},
        {&GfMenuMissionAdapter::update_MemberFieldSkillColor, {8, 0, 0}},
        {&GfMenuMissionAdapter::update_MissionTimeOriginal, {7, 3, 0}},
        {&GfMenuMissionAdapter::update_MissionTimeAdjust, {7, 3, 0}},
        {&GfMenuMissionAdapter::update_MissionFieldSkillLevelCount, {0, 0, 594}},
        {&GfMenuMissionAdapter::update_MissionFieldSkillBladeCount, {0, 0, 6}},
        {&GfMenuMissionAdapter::update_MissionFieldSkillBladeMax, {0, 0, 6}},
        {&GfMenuMissionAdapter::fn_71003BC160, {2, 0, 0}},
        {&GfMenuMissionAdapter::fn_71003BC230, {2, 0, 0}},
        {&GfMenuMissionAdapter::fn_71003BC350, {1, 0, 0}},
        {&GfMenuMissionAdapter::fn_71003BC3D0, {0, 1, 9}},
        {&GfMenuMissionAdapter::fn_71003BC480, {0, 0, 999999999}},
        {&GfMenuMissionAdapter::fn_71003BC4C0, {0, 0, 999999999}},
        {&GfMenuMissionAdapter::fn_71003BC500, {0, 0, 99999}},
        {&GfMenuMissionAdapter::fn_71003BC540, {2, 0, 0}},
        {&GfMenuMissionAdapter::fn_71003BC600, {2, 0, 0}},
        {&GfMenuMissionAdapter::fn_71003BC6C0, {2, 0, 0}},
        {&GfMenuMissionAdapter::fn_71003BC780, {0, 0, 999999999}},
        {&GfMenuMissionAdapter::fn_71003BC7A0, {2, 0, 0}},
        {&GfMenuMissionAdapter::fn_71003BCA20, {0, 0, static_cast<int>(fn_7100563C00())}},
        {&GfMenuMissionAdapter::fn_71003BCA90, {2, 0, 0}},
        {&GfMenuMissionAdapter::fn_71003BCB30, {2, 0, 0}},
    };
    ui::UIObjectAcc acc(handle);
    if (acc.m_object == nullptr) {
        return nullptr;
    }
    const TypeSetup& setup = s_typeSetups[type];
    ui::UIObjectPlugin* plugin = createPlugin(handle, setup.plugin);
    if (plugin == nullptr) {
        return nullptr;
    }
#line 234
    GfMenuMissionAdapter* adapter = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8)
        GfMenuMissionAdapter(plugin, changed);
    adapter->m_update.set(adapter, setup.func);
    adapter->m_missionId = mission;
    adapter->m_useMissionList = findRow;
    if (findRow) {
        adapter->findMissionRow();
        // the types that format with the object's own text (fn_71003BC540, fn_71003BC600, fn_71003BC6C0, fn_71003BC7A0)
        if (type == 48 || type == 49 || type == 50 || type == 52) {
            if (const char* text = acc.getTextPtr()) {
                adapter->m_texts[0] = text;
            }
        }
    }
    plugin->release();
    return adapter;
}

bool GfMenuMissionAdapter::update_MissionName() {
    unsigned char* bdat;
    unsigned int id;
    if (!GfDataMercenaries::getMsgTitleName(bdat, id, m_missionId)) {
        return false;
    }
    ui::UIStr text(bdat, id);
    setText(text);
    return true;
}

bool GfMenuMissionAdapter::update_MissionSummary() {
    unsigned char* bdat;
    unsigned int id;
    if (getStat(m_missionId, false) == 2 || getStat(m_missionId, false) == 3) {
        GfDataQuest::getResult(bdat, id, GfDataMercenaries::getMissionQuestID(m_missionId));
    } else if (!GfDataMercenaries::getMsgSummaryName(bdat, id, m_missionId)) {
        return false;
    }
    if (id == 0 || bdat == nullptr) {
        return false;
    }
    ui::UIStr text(bdat, id);
    setText(text);
    return true;
}

bool GfMenuMissionAdapter::update_MissionSummary2() {
    unsigned char* bdat;
    unsigned int id;
    if (getStat(m_missionId, false) == 3) {
        GfDataQuest::getResult(bdat, id, GfDataMercenaries::getMissionQuestID(m_missionId));
    } else if (!GfDataMercenaries::getMsgSummaryName(bdat, id, m_missionId)) {
        return false;
    }
    if (id == 0 || bdat == nullptr) {
        return false;
    }
    ui::UIStr text(bdat, id);
    setText(text);
    return true;
}

bool GfMenuMissionAdapter::update_MissionCategoryIcon() {
    setNumber(GfDataMercenaries::isOrderOnlyOne(m_missionId) ? 2 : 1);
    return true;
}

bool GfMenuMissionAdapter::update_MissionTime() {
    ui::uiDateTime time = {};
    int stat = getStat(m_missionId, false);
    if (stat == 0) {
        unsigned int minutes = GfDataMercenaries::getMissionTime(m_missionId);
        time.hour = minutes / 60;
        time.minute = minutes % 60;
    } else if (stat == 1) {
        ElapseTime remain = GfDataMercenaries::getTeamMissionTime(GfDataMercenaries::getTeamIDByMissionID(m_missionId));
        time.hour = remain.hour;
        time.minute = remain.min;
        time.sec = remain.sec;
    } else {
        return false;
    }
    setTime(time);
    return true;
}

bool GfMenuMissionAdapter::update_MissionTimeRemain() {
    ui::uiDateTime time = {};
    unsigned int team = GfDataMercenaries::getTeamIDByMissionID(m_missionId);
    if (getStat(m_missionId, false) == 1) {
        ElapseTime remain = GfDataMercenaries::getTeamMissionTime(team);
        time.hour = remain.hour;
        time.minute = remain.min;
        time.sec = remain.sec;
        if (time.hour != 0 || time.minute != 0 || time.sec != 0) {
            setTime(time);
            return true;
        }
    }
    return false;
}

bool GfMenuMissionAdapter::update_MissionStatusIcon() {
    // Switch 2 sets each status's icon straight after getStat (no table: team 1/2, party 1, complete 2, else 0)
    int stat = getStat(m_missionId, true);
    setNumber(stat == 3 ? 2 : stat);
    return true;
}

bool GfMenuMissionAdapter::update_MissionStatus() {
    int row;
    switch (getStat(m_missionId, true)) {
    case 2:
    case 3:
        row = 0xD;
        break;
    case 0:
        if (!GfMenuObjUtil::checkMissionCond(m_missionId, m_bladeList)) {
            return false;
        }
        row = 0xB;
        break;
    default:
        row = 0xC;
        break;
    }
    unsigned char* status = GfDataBdat::getFP(BDAT_MNU_Msg_Mercenaries);
    unsigned char* message = GfDataBdat::getFP(BDAT_menu_ms);
    ui::UIStr text(message, (unsigned short)Bdat::getVal(status, "name", row));
    setText(text);
    return true;
}

bool GfMenuMissionAdapter::update_MissionStatusColor() {
    // the colour of each getStat value (Switch 2 keeps no table of them)
    const char* color;
    switch (getStat(m_missionId, true)) {
    case 0:
        color = "mer_unit_ready";
        break;
    case 1:
        color = "mer_unit_active";
        break;
    default:
        color = "mer_unit_complete";
        break;
    }
    switch (m_slot) {
    case 0:
        setAddColor(color);
        return true;
    case 1:
        setMulColor(color);
        return true;
    case 2:
        if (GfDataMercenaries::getTeamIDByMissionID(m_missionId) == 0) {
            return false;
        }
        setAddColor(color);
        return true;
    }
    return false;
}

bool GfMenuMissionAdapter::update_MissionRewardGold() {
    bool team = GfDataMercenaries::isMissionOrderTeam(m_missionId);
    setNumber(GfGameMercenaries::getRewardGold(m_missionId, team));
    return true;
}

bool GfMenuMissionAdapter::update_MissionRewardGoldBonus() {
    bool team = GfDataMercenaries::isMissionOrderTeam(m_missionId);
    setNumber(GfGameMercenaries::getRewardGoldHosei(m_missionId, team));
    return true;
}

bool GfMenuMissionAdapter::update_MissionRewardExp() {
    bool team = GfDataMercenaries::isMissionOrderTeam(m_missionId);
    setNumber(GfGameMercenaries::getRewardExp(m_missionId, team));
    return true;
}

bool GfMenuMissionAdapter::update_MissionRewardZone() {
    unsigned char* bdat;
    unsigned int id;
    if (!GfDataMercenaries::getMsgZoneName(bdat, id, m_missionId)) {
        return false;
    }
    ui::UIStr text(bdat, id);
    setText(text);
    return true;
}

bool GfMenuMissionAdapter::update_MissionRewardZonePoint() {
    bool team = GfDataMercenaries::isMissionOrderTeam(m_missionId);
    int develop = GfGameMercenaries::getRewardDevelop(m_missionId, team);
    setNumber(develop - GfGameMercenaries::getRewardDevelopHosei(m_missionId, team));
    return true;
}

bool GfMenuMissionAdapter::update_MissionRewardZonePointBonus() {
    bool team = GfDataMercenaries::isMissionOrderTeam(m_missionId);
    setNumber(GfGameMercenaries::getRewardDevelopHosei(m_missionId, team));
    return true;
}

bool GfMenuMissionAdapter::update_MissionRewardIdeaPoint() {
    setNumber(GfGameMercenaries::getRewardTrust(m_missionId));
    return true;
}

bool GfMenuMissionAdapter::update_MissionRewardMerPoint() {
    setNumber(GfGameMercenaries::getRewardMercenariesPoint(m_missionId));
    return true;
}

bool GfMenuMissionAdapter::update_MissionFieldSkill() {
    unsigned char* bdat;
    unsigned int id;
    if (m_useMissionList == true && m_missionRow != 0) {
        if (!GfDataMercenaries::fn_71002A11D0(bdat, id, m_missionId, m_missionRow, m_slot)) {
            return false;
        }
    } else if (!GfDataMercenaries::getFieldSkillInfo(bdat, id, m_missionId, m_slot)) {
        return false;
    }
    ui::UIStr text(bdat, id);
    setText(text);
    return true;
}

bool GfMenuMissionAdapter::update_MissionCond() {
    if (m_slot >= 3) {
        return false;
    }
    GfRequestBladeData data = {};
    if (!getCondition(data)) {
        return false;
    }
    unsigned char* bdat = nullptr;
    unsigned int id = 0;
    switch (data.m_type) {
    case 1: {
        int index = data.m_param;  // read before getFP
        bdat = GfDataBdat::getFP(BDAT_itm_pcwpntype_ms);
        id = GfMenuObjUtil::getMsgIDFromList(BDAT_MNU_Msg_Weapon_Type, index);
        break;
    }
    case 2:
        bdat = GfDataBdat::getFP(BDAT_menu_ms);
        id = GfMenuObjUtil::getMsgIDFromList(BDAT_MNU_Msg_Mercenaries, 0x13);
        break;
    case 3: {
        int index = data.m_param;  // read before getFP
        bdat = GfDataBdat::getFP(BDAT_menu_ms);
        id = GfMenuObjUtil::getMsgIDFromList(BDAT_MNU_Msg_Race, index);
        break;
    }
    case 4: {
        int index = data.m_param;  // read before getFP
        bdat = GfDataBdat::getFP(BDAT_menu_ms);
        id = GfMenuObjUtil::getMsgIDFromList(BDAT_MNU_Msg_Gender, index);
        break;
    }
    case 5:
        if (!GfDataBladeArts::getName(bdat, id, data.m_param)) {
            return false;
        }
        break;
    case 6:
        if (!GfDataFieldSkill::getName(bdat, id, data.m_param)) {
            return false;
        }
        break;
    case 7: {
        int index = data.m_param;  // read before getFP
        bdat = GfDataBdat::getFP(BDAT_menu_attr_ms);
        id = GfMenuObjUtil::getMsgIDFromList(BDAT_MNU_Msg_Attr, index + 1);
        break;
    }
    default:
        return false;
    }
    ui::UIStr text(bdat, id);
    setText(text);
    return true;
}

bool GfMenuMissionAdapter::update_MissionCondIcon() {
    if (m_slot >= 3) {
        return false;
    }
    GfRequestBladeData data = {};
    if (!getCondition(data)) {
        return false;
    }
    setNumber(data.m_type - 1);
    return true;
}

bool GfMenuMissionAdapter::update_MissionCondParam() {
    if (m_slot >= 3) {
        return false;
    }
    GfRequestBladeData data = {};
    // returns found itself: a plain `return false` lets the type test fold into the found test (and), not the original
    bool found = getCondition(data);
    if (found) {
        if (data.m_type != 2) {
            return false;
        }
        setNumber(data.m_level);
    }
    return found;
}

bool GfMenuMissionAdapter::update_MissionCondLv() {
    if (m_slot >= 3) {
        return false;
    }
    GfRequestBladeData data = {};
    if (getCondition(data) && (data.m_type == 5 || data.m_type == 6)) {
        setNumber(data.m_level);
        return true;
    }
    return false;
}

bool GfMenuMissionAdapter::update_MissionCondParamIcon() {
    if (m_slot >= 3) {
        return false;
    }
    GfRequestBladeData data = {};
    if (getCondition(data) && data.m_type == m_condType) {
        int icon;
        if (data.m_type == 1) {
            icon = data.m_param;
        } else if (data.m_type == 3) {
            icon = data.m_param - 1;
        } else if (data.m_type == 4) {
            icon = static_cast<unsigned int>(data.m_param) >> 1;
        } else {
            return false;
        }
        setNumber(icon);
        return true;
    }
    return false;
}

bool GfMenuMissionAdapter::update_MissionCondBladeMax() {
    if (m_slot >= 3) {
        return false;
    }
    GfRequestBladeData data = {};
    if (!getCondition(data)) {
        return false;
    }
    setNumber(data.m_count == 0 ? 1 : data.m_count);
    return true;
}

bool GfMenuMissionAdapter::update_MissionCondBladeCount() {
    if (m_slot >= 3) {
        return false;
    }
    if (m_bladeList == nullptr || m_bladeList->getSize() == 0) {
        return false;
    }
    GfRequestBladeData data = {};
    if (!getCondition(data)) {
        return false;
    }
    setNumber(GfMenuObjUtil::getMissionCondBladeCount(data, m_bladeList));
    return true;
}

bool GfMenuMissionAdapter::update_MissionCondCheckIcon() {
    if (m_slot >= 3) {
        return false;
    }
    if (m_bladeList == nullptr || m_bladeList->getSize() == 0) {
        return false;
    }
    GfRequestBladeData data = {};
    if (!getCondition(data)) {
        return false;
    }
    unsigned int count = GfMenuObjUtil::getMissionCondBladeCount(data, m_bladeList);
    unsigned int need = data.m_count == 0 ? 1 : data.m_count;
    setNumber(count >= need);
    return true;
}

bool GfMenuMissionAdapter::update_MissionCondCheckDisp() {
    if (m_bladeList == nullptr || m_bladeList->getSize() == 0) {
        return false;
    }
    if (m_slot == -1) {
        return GfMenuObjUtil::checkMissionCond(m_missionId, m_bladeList);
    }
    if (m_slot >= 3) {
        return false;
    }
    GfRequestBladeData data = {};
    if (!getCondition(data)) {
        return false;
    }
    unsigned int count = GfMenuObjUtil::getMissionCondBladeCount(data, m_bladeList);
    unsigned int need = data.m_count == 0 ? 1 : data.m_count;
    return count >= need;
}

bool GfMenuMissionAdapter::update_MissionTeamIcon() {
    unsigned int team = GfDataMercenaries::getTeamIDByMissionID(m_missionId);
    if (team == 0) {
        return false;
    }
    setNumber(team - 1);
    return true;
}

bool GfMenuMissionAdapter::update_MissionPartyIcon() {
    if (!GfDataMercenaries::isMissionOrderParty(m_missionId)) {
        return false;
    }
    setNumber(0);
    return true;
}

bool GfMenuMissionAdapter::update_MissionStateIcon() {
    if (GfDataMercenaries::isMissionCompleteFlag(m_missionId)) {
        setNumber(2);
        return true;
    }
    if (GfDataMercenaries::isNewMission(m_missionId)) {
        setNumber(0);
        return true;
    }
    if (GfDataMercenaries::isMissionOrderTeam(m_missionId)) {
        setNumber(1);
        return true;
    }
    return false;
}

bool GfMenuMissionAdapter::update_MissionNewDisp() {
    if (m_missionId == 0) {
        return false;
    }
    return GfDataMercenaries::isNewMission(m_missionId);
}

bool GfMenuMissionAdapter::update_MissionProgressDisp() {
    if (m_missionId == 0) {
        return false;
    }
    return getStat(m_missionId, false) != 0;
}

bool GfMenuMissionAdapter::update_MissionFieldSkillDisp() {
    return GfDataMercenaries::getFieldSkill(m_missionId, m_slot) != 0;
}

bool GfMenuMissionAdapter::update_MissionFieldSkillColor() {
    unsigned int skill = GfDataMercenaries::getFieldSkill(m_missionId, m_slot);
    if (skill == 0) {
        return false;
    }
    unsigned short* members = GfDataMercenaries::getTeamMember(GfMenuReference::getReferenceTeamID());
    if (members == nullptr) {
        return false;
    }
    for (unsigned short* member = members; member != members + 6; member++) {
        if (*member != 0) {
            DataParamAcc acc(4, *member, GimmickType(0));
            if (acc.getFieldSkill(0, false) == skill || acc.getFieldSkill(1, false) == skill ||
                acc.getFieldSkill(2, false) == skill) {
                setMulColor(nullptr);
                return true;
            }
        }
    }
    setMulColor("darkgray");
    return true;
}

bool GfMenuMissionAdapter::update_MemberFieldSkillLv() {
    unsigned int skill = GfDataMercenaries::getFieldSkill(m_missionId, m_slot);
    if (skill == 0) {
        return false;
    }
    unsigned short* members = GfDataMercenaries::getTeamMember(GfMenuReference::getReferenceTeamID());
    if (members == nullptr) {
        return false;
    }
    unsigned short blade = members[m_member];
    if (blade == 0) {
        return false;
    }
    DataParamAcc acc(4, blade, GimmickType(0));
    unsigned int index;
    if (acc.getFieldSkill(0, false) == skill) {
        index = 0;
    } else if (acc.getFieldSkill(1, false) == skill) {
        index = 1;
    } else if (acc.getFieldSkill(2, false) == skill) {
        index = 2;
    } else {
        return false;
    }
    setNumber(acc.getFieldSkillLevel(index, false));
    return true;
}

bool GfMenuMissionAdapter::update_MemberFieldSkillColor() {
    unsigned int skill = GfDataMercenaries::getFieldSkill(m_missionId, m_slot);
    if (skill == 0) {
        return false;
    }
    unsigned short* members = GfDataMercenaries::getTeamMember(GfMenuReference::getReferenceTeamID());
    if (members == nullptr) {
        return false;
    }
    unsigned short blade = members[m_member];
    if (blade == 0) {
        return false;
    }
    DataParamAcc acc(4, blade, GimmickType(0));
    if (acc.getFieldSkill(0, false) == skill || acc.getFieldSkill(1, false) == skill ||
        acc.getFieldSkill(2, false) == skill) {
        setMulColor(nullptr);
    } else {
        setMulColor("gray");
    }
    return true;
}

bool GfMenuMissionAdapter::update_MissionTimeOriginal() {
    unsigned int minutes = GfDataMercenaries::getMissionTime(m_missionId);
    ui::uiDateTime time = {};
    time.hour = minutes / 60;
    time.minute = minutes % 60;
    if (time.hour == 0 && time.minute == 0) {
        return false;
    }
    setTime(time);
    return true;
}

bool GfMenuMissionAdapter::update_MissionTimeAdjust() {
    unsigned int team = GfDataMercenaries::getTeamIDByMissionID(m_missionId);
    if (team == 0) {
        return false;
    }
    unsigned int minutes = GfDataMercenaries::getTeamMissionTime(team, m_missionId);
    ui::uiDateTime time = {};
    time.hour = minutes / 60;
    time.minute = minutes % 60;
    setTime(time);
    return true;
}

bool GfMenuMissionAdapter::update_MissionFieldSkillLevelCount() {
    if (m_bladeList == nullptr || m_bladeList->getSize() == 0) {
        return false;
    }
    unsigned int skill = GfDataMercenaries::getFieldSkill(m_missionId, m_slot);
    if (skill == 0) {
        return false;
    }
    int level = 0;
    for (unsigned int i = 0; i < m_bladeList->getSize(); i++) {
        DataParamAcc acc(4, m_bladeList->getContents(i).m_blade, GimmickType(0));
        unsigned int index;
        if (acc.getFieldSkill(0, false) == skill) {
            index = 0;
        } else if (acc.getFieldSkill(1, false) == skill) {
            index = 1;
        } else if (acc.getFieldSkill(2, false) == skill) {
            index = 2;
        } else {
            continue;
        }
        level += acc.getFieldSkillLevel(index, false);
    }
    setNumber(level);
    return true;
}

bool GfMenuMissionAdapter::update_MissionFieldSkillBladeCount() {
    if (m_bladeList == nullptr || m_bladeList->getSize() == 0) {
        return false;
    }
    unsigned int skill = GfDataMercenaries::getFieldSkill(m_missionId, m_slot);
    if (skill == 0) {
        return false;
    }
    int count = 0;
    for (unsigned int i = 0; i < m_bladeList->getSize(); i++) {
        DataParamAcc acc(4, m_bladeList->getContents(i).m_blade, GimmickType(0));
        if (acc.getFieldSkill(0, false) == skill || acc.getFieldSkill(1, false) == skill ||
            acc.getFieldSkill(2, false) == skill) {
            count++;
        }
    }
    setNumber(count);
    return true;
}

bool GfMenuMissionAdapter::update_MissionFieldSkillBladeMax() {
    if (GfDataMercenaries::getFieldSkill(m_missionId, m_slot) == 0) {
        return false;
    }
    setNumber(6);
    return true;
}

bool GfMenuMissionAdapter::fn_71003BC160() {
    if (m_missionRow == 0) {
        return false;
    }
    GfBdatMP* mp = GfBdatMP::get();
    if (mp == nullptr) {
        return false;
    }
    unsigned char* bdat = GfDataBdat::getFP(BDAT_menu_ms);
    unsigned int collection = mp->fn_7100238A30(m_missionRow);
    unsigned int defense = mp->fn_7100238A40(m_missionRow);
    if (bdat == nullptr) {
        return false;
    }
    unsigned int id;
    if (collection != 0) {
        id = 0x76B;
    } else if (defense != 0) {
        id = 0x76A;
    } else {
        id = 0x769;
    }
    ui::UIStr text(bdat, id);
    setText(text);
    return true;
}

bool GfMenuMissionAdapter::fn_71003BC230() {
    unsigned char* bdat = nullptr;
    unsigned int id = 0;
    if (getStat(m_missionId, false) == 3) {
        GfDataQuest::getResult(bdat, id, GfDataMercenaries::getMissionQuestID(m_missionId));
    } else {
        if (m_missionRow != 0) {
            GfBdatMP* mp = GfBdatMP::get();
            if (mp != nullptr) {
                bdat = GfDataBdat::getFP(BDAT_menu_mercenaries_plus_ms);
                id = mp->fn_7100238A60(m_missionRow);
            }
        }
        if ((bdat == nullptr || id == 0) && !GfDataMercenaries::getMsgSummaryName(bdat, id, m_missionId)) {
            return false;
        }
    }
    if (id == 0 || bdat == nullptr) {
        return false;
    }
    ui::UIStr text(bdat, id);
    setText(text);
    return true;
}

bool GfMenuMissionAdapter::fn_71003BC350() {
    int state;
    if (GfDataMercenaries::isMissionCompleteFlag(m_missionId)) {
        state = 2;
    } else if (GfDataMercenaries::isNewMission(m_missionId)) {
        state = 0;
    } else if (GfDataMercenaries::isMissionOrderTeam(m_missionId)) {
        state = 1;
    } else {
        return false;
    }
    setNumber(state);
    return true;
}

bool GfMenuMissionAdapter::fn_71003BC3D0() {
    unsigned char* fp = GfDataBdat::getFP(BDAT_MP_MissionList);
    int top = Bdat::getIdTop(fp);
    int end = Bdat::getIdCount(fp) + top;
    if (m_missionRow < top || end <= m_missionRow || m_bladeList == nullptr) {
        return false;
    }
    unsigned int difficulty = 1;
    if (!fn_7100562200(m_missionRow, m_bladeList, &difficulty)) {
        difficulty = 1;
    }
    if (difficulty == 0) {
        return false;
    }
    setNumber(difficulty * 2 - 1);
    return true;
}

bool GfMenuMissionAdapter::fn_71003BC480() {
    setNumber(fn_710056E590(m_missionRow));
    return true;
}

bool GfMenuMissionAdapter::fn_71003BC4C0() {
    setNumber(fn_710056E6A0(m_missionRow));
    return true;
}

bool GfMenuMissionAdapter::fn_71003BC500() {
    setNumber(fn_710056E930(m_missionRow));
    return true;
}

inline const char* GfMenuMissionAdapter::setPairText(int idx, int otherIdx, unsigned int value, unsigned int bonus) {
    m_texts[idx].format(m_texts[0].m_str, value, bonus);
    m_texts[otherIdx].clear();
    return m_texts[idx].m_str;
}

bool GfMenuMissionAdapter::fn_71003BC540() {
    unsigned int value = fn_710056E590(m_missionRow);
    unsigned int bonus = fn_710056EA10(m_missionRow);
    bool flip = m_textFlip;
    m_textFlip = !flip;
    const char* str;
    if (!flip) {
        str = setPairText(1, 2, value, bonus);
    } else {
        str = setPairText(2, 1, value, bonus);
    }
    ui::UIStr text(str, false);
    setText(text);
    return true;
}

bool GfMenuMissionAdapter::fn_71003BC600() {
    unsigned int value = fn_710056E6A0(m_missionRow);
    unsigned int bonus = fn_710056EB60(m_missionRow);
    bool flip = m_textFlip;
    m_textFlip = !flip;
    const char* str;
    if (!flip) {
        str = setPairText(1, 2, value, bonus);
    } else {
        str = setPairText(2, 1, value, bonus);
    }
    ui::UIStr text(str, false);
    setText(text);
    return true;
}

bool GfMenuMissionAdapter::fn_71003BC6C0() {
    unsigned int value = fn_710056E930(m_missionRow);
    unsigned int bonus = fn_710056ECB0(m_missionRow);
    bool flip = m_textFlip;
    m_textFlip = !flip;
    const char* str;
    if (!flip) {
        str = setPairText(1, 2, value, bonus);
    } else {
        str = setPairText(2, 1, value, bonus);
    }
    ui::UIStr text(str, false);
    setText(text);
    return true;
}

bool GfMenuMissionAdapter::fn_71003BC780() {
    setNumber(m_reservedF0);
    return true;
}

inline const char* GfMenuMissionAdapter::setDecimalText(int idx, int otherIdx, unsigned int whole,
                                                       unsigned int decimal) {
    mm::mtl::FixStr<32>& text = m_texts[idx];
    text.format(m_texts[0].m_str, whole);
    text += ".";
    {
        char buf[64];
        snprintf(buf, sizeof(buf), "%d", decimal);
        text += buf;
    }
    int lang = fw::LangUtil::getLangType();
    if (lang == 2 || lang == 3 || lang == 4 || lang == 5 || lang == 13 || lang == 14) {
        for (int i = 0; i < text.m_nLen; i++) {
            if (text.m_str[i] == '.') {
                text.m_str[i] = ',';
            }
        }
    }
    m_texts[otherIdx].clear();
    return text.m_str;
}

bool GfMenuMissionAdapter::fn_71003BC7A0() {
    unsigned int tenths = m_reservedF0 * 0.1f;
    float value = tenths * 0.1f;
    unsigned int decimal = (value - static_cast<unsigned int>(value)) * 10.0f;
    bool flip = m_textFlip;
    m_textFlip = !flip;
    const char* str;
    if (!flip) {
        str = setDecimalText(1, 2, static_cast<unsigned int>(value), decimal);
    } else {
        str = setDecimalText(2, 1, static_cast<unsigned int>(value), decimal);
    }
    ui::UIStr text(str, false);
    setText(text);
    return true;
}

bool GfMenuMissionAdapter::fn_71003BCA20() {
    float rate = 0.0f;
    unsigned int message = 0;
    fn_71005633C0(m_missionRow, m_bladeList, &rate, &message);
    rate *= fn_7100563C00() / 150.0f;
    setNumber(rate);
    return true;
}

bool GfMenuMissionAdapter::fn_71003BCA90() {
    float rate = 0.0f;
    unsigned int message = 0;
    fn_71005633C0(m_missionRow, m_bladeList, &rate, &message);
    if (rate >= 100.0f) {
        return false;
    }
    unsigned char* bdat = GfDataBdat::getFP(BDAT_menu_mercenaries_plus_ms);
    if (bdat == nullptr || message == 0) {
        return false;
    }
    ui::UIStr text(bdat, message);
    setText(text);
    return true;
}

bool GfMenuMissionAdapter::fn_71003BCB30() {
    float rate = 0.0f;
    unsigned int message = 0;
    fn_71005633C0(m_missionRow, m_bladeList, &rate, &message);
    if (rate < 100.0f) {
        return false;
    }
    unsigned char* bdat = GfDataBdat::getFP(BDAT_menu_mercenaries_plus_ms);
    if (bdat == nullptr || message == 0) {
        return false;
    }
    ui::UIStr text(bdat, message);
    setText(text);
    return true;
}

GfMenuMissionAdapter* GfMenuMissionAdapter::createFromList(unsigned int handle, unsigned int type, GfMenuIDList* list,
                                                           unsigned int index, GfMenuBladeList* bladeList,
                                                           bool changed) {
#line 262
    IConverter* converter = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) ListConverter(list, index);
    GfMenuMissionAdapter* adapter = create(handle, type, converter->getMissionId(), changed, false);
    if (adapter != nullptr) {
        adapter->m_converter = converter;
        if (bladeList != nullptr) {
            adapter->m_bladeList = bladeList;
            bladeList->addRef();
        }
    }
    return adapter;
}

GfMenuMissionAdapter* GfMenuMissionAdapter::fn_71003BCCB0(unsigned int handle, unsigned int type, GfMenuIDList* list,
                                                          unsigned int index, GfMenuBladeList* bladeList,
                                                          bool changed) {
    IConverter* converter = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) ListConverter(list, index);
    GfMenuMissionAdapter* adapter = create(handle, type, converter->getMissionId(), changed, true);
    if (adapter != nullptr) {
        adapter->m_converter = converter;
        if (bladeList != nullptr) {
            adapter->m_bladeList = bladeList;
            bladeList->addRef();
        }
    }
    return adapter;
}

GfMenuMissionAdapter* GfMenuMissionAdapter::createFromReference(unsigned int handle, unsigned int type,
                                                                mm::mtl::IntrusivePtr<GfMenuReferenceNumber> reference,
                                                                bool changed) {
#line 285
    IConverter* converter = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) ReferenceConverter(reference);
    GfMenuMissionAdapter* adapter = create(handle, type, converter->getMissionId(), changed, false);
    if (adapter != nullptr) {
        adapter->m_converter = converter;
    }
    return adapter;
}

GfMenuMissionAdapter* GfMenuMissionAdapter::fn_71003BCE90(unsigned int handle, unsigned int type,
                                                          mm::mtl::IntrusivePtr<GfMenuReferenceNumber> reference,
                                                          bool changed) {
    IConverter* converter = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) ReferenceConverter(reference);
    GfMenuMissionAdapter* adapter = create(handle, type, converter->getMissionId(), changed, true);
    if (adapter != nullptr) {
        adapter->m_converter = converter;
    }
    return adapter;
}

GfMenuMissionAdapter* GfMenuMissionAdapter::createFromReferenceMission(unsigned int handle, unsigned int type,
                                                                       unsigned int slot, bool changed) {
#line 297
    IConverter* converter = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) ReferenceMissionConverter();
    GfMenuMissionAdapter* adapter = create(handle, type, converter->getMissionId(), changed, false);
    if (adapter != nullptr) {
        adapter->m_converter = converter;
        adapter->m_slot = slot;
    }
    return adapter;
}

GfMenuMissionAdapter* GfMenuMissionAdapter::fn_71003BD030(unsigned int handle, unsigned int type, unsigned int slot,
                                                          bool changed) {
    IConverter* converter = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) ReferenceMissionConverter();
    GfMenuMissionAdapter* adapter = create(handle, type, converter->getMissionId(), changed, true);
    if (adapter != nullptr) {
        adapter->m_converter = converter;
        adapter->m_slot = slot;
    }
    return adapter;
}

GfMenuMissionAdapter* GfMenuMissionAdapter::fn_71003BD0D0(unsigned int handle, unsigned int type,
                                                          GfMenuBladeList* bladeList, bool changed) {
    IConverter* converter = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) ReferenceMissionConverter();
    GfMenuMissionAdapter* adapter = create(handle, type, converter->getMissionId(), changed, true);
    if (adapter != nullptr) {
        adapter->m_converter = converter;
        adapter->m_bladeList = bladeList;
        bladeList->addRef();
    }
    return adapter;
}

void GfMenuMissionAdapter::fn_71003BD180(unsigned int value) {
    m_reservedF0 = value;
    setChange();
    if (ui::UIObjectNumberPlugin* number = getPlugin<ui::UIObjectNumberPlugin>()) {
        number->m_updateFlags &= ~2;
    }
}

void GfMenuMissionAdapter::update(const fw::UpdateInfo& info) {
    if (m_converter != nullptr) {
        unsigned int mission = m_converter->getMissionId();
        if (mission != m_missionId) {
            m_missionId = mission;
            if (m_useMissionList == true) {
                findMissionRow();
            }
            setChange();
        }
    }
    int stat = getStat(m_missionId, false);
    if (m_stat != stat) {
        m_stat = stat;
        setChange();
    }
    if (m_update.isValid() && (m_flags & 3) != 0) {
        setDisp(m_missionId == 0 ? false : m_update());
        m_flags &= ~1;
    }
}

unsigned int GfMenuMissionAdapter::ListConverter::getMissionId() {
    if (m_index < m_list->getSize()) {
        GfMenuIDList* list = m_list;
        return list->getContents(list->getPageIndex(m_index)).m_id;
    }
    return 0;
}

GfMenuMissionAdapter::IConverter::~IConverter() {}

unsigned int GfMenuMissionAdapter::ReferenceConverter::getMissionId() {
    return m_reference->m_value;
}

unsigned int GfMenuMissionAdapter::ReferenceMissionConverter::getMissionId() {
    return GfMenuReference::getReferenceMissionID();
}

}  // namespace gf
