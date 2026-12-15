#include "classes/gf/GfMenuBtlchAdapter.h"
#include "classes/gf/GfMenuBtlchAdapter/IConverter.h"
#include "classes/gf/GfMenuBtlchAdapter/ListConverter.h"
#include "classes/gf/GfMenuBtlchAdapter/ReferenceConverter.h"
#include "classes/gf/GfMenuIDList.h"
#include "classes/gf/GfMenuReference.h"
#include "classes/gf/GfMenuReferenceNumber.h"
#include "classes/gf/GfGameManager.h"
#include "classes/gf/GfDataBdat.h"
#include "classes/gf/GfBdatBtl.h"
#include "classes/gf/GfAllocator.h"
#include "classes/ui/UIObjectAcc.h"
#include "classes/ui/UIObjectPlugin.h"
#include "ui/UIStr.h"
#include "ui/uiDateTime.h"
#include "gf/FileStaticVec3.h"   // Switch 2: these units construct its two constants

namespace gf {

// Proposed name, not the original's: the symbols leave it unnamed (lbl_7100B5A670). The display callback and plugin
// settings for each adapter type, in create's index order.
static GfMenuBtlchAdapter::TypeSetup s_typeSetups[] = {
    {&GfMenuBtlchAdapter::update_TextTitle, {2, 0, 0}},
    {&GfMenuBtlchAdapter::update_DispComplete, {3, 0, 0}},
    {&GfMenuBtlchAdapter::update_NumDifficulty, {0, 0, 9}},
    {&GfMenuBtlchAdapter::update_TextSummary, {2, 0, 0}},
    {&GfMenuBtlchAdapter::update_TextNotAvailable, {2, 0, 0}},
    {&GfMenuBtlchAdapter::update_TimeLimit, {7, 4, 0}},
    {&GfMenuBtlchAdapter::update_NumLimitLv, {0, 0, 99}},
    {&GfMenuBtlchAdapter::update_DispLimitLv, {3, 0, 0}},
    {&GfMenuBtlchAdapter::update_DispWpnLimit, {3, 0, 0}},
    {&GfMenuBtlchAdapter::update_DispPartyLimit, {3, 0, 0}},
    {&GfMenuBtlchAdapter::update_NumWaveCount, {0, 0, 99}},
    {&GfMenuBtlchAdapter::update_TimeRecord, {7, 4, 0}},
    {&GfMenuBtlchAdapter::update_NumRecordEcube, {0, 0, 99999}},
    {&GfMenuBtlchAdapter::update_NumRecordScore, {0, 0, 99999}},
    {&GfMenuBtlchAdapter::update_TimeClear, {7, 4, 0}},
};

GfMenuBtlchAdapter::GfMenuBtlchAdapter(ui::UIObjectPlugin* plugin, bool changed)
    : GfMenuAdapter(plugin, false, changed), m_update(), m_id(0), m_mode(6), m_converter(nullptr) {}

GfMenuBtlchAdapter::~GfMenuBtlchAdapter() {
    if (m_converter != nullptr) {
        delete m_converter;
        m_converter = nullptr;
    }
}

GfMenuBtlchAdapter* GfMenuBtlchAdapter::create(unsigned int handle, unsigned int type, unsigned int id, bool changed) {
    ui::UIObjectAcc acc(handle);
    if (acc.m_object == nullptr) {
        return nullptr;
    }
    const TypeSetup& setup = s_typeSetups[type];
    ui::UIObjectPlugin* plugin = createPlugin(handle, setup.plugin);
    if (plugin == nullptr) {
        return nullptr;
    }
#line 157
    GfMenuBtlchAdapter* adapter = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfMenuBtlchAdapter(plugin, changed);
    adapter->m_update.set(adapter, setup.func);
    adapter->m_id = id;
    plugin->release();
    return adapter;
}

bool GfMenuBtlchAdapter::update_TextTitle(unsigned int id) {
    ArenaMenuInfo record;
    if (!GfGameManager::getBattleArenaMenuInfo(record, id, static_cast<GFDIFF>(GfMenuReference::getReferenceBtlchDifficulty()))) {
        return false;
    }
    ui::UIStr text(GfDataBdat::getFP(BDAT_btl_chbtl_ms), record.m_valueE);
    setText(text);
    return true;
}

bool GfMenuBtlchAdapter::update_DispComplete(unsigned int id) {
    ArenaMenuInfo record;
    if (!GfGameManager::getBattleArenaMenuInfo(record, id, static_cast<GFDIFF>(GfMenuReference::getReferenceBtlchDifficulty()))) {
        return false;
    }
    return record.m_rule.m_value0 != 0;
}

bool GfMenuBtlchAdapter::update_NumDifficulty(unsigned int id) {
    ArenaMenuInfo record;
    if (!GfGameManager::getBattleArenaMenuInfo(record, id, static_cast<GFDIFF>(GfMenuReference::getReferenceBtlchDifficulty()))) {
        return false;
    }
    if (record.m_valueC == 0) {
        return false;
    }
    setNumber(record.m_valueC - 1);
    return true;
}

bool GfMenuBtlchAdapter::update_TextSummary(unsigned int id) {
    ArenaMenuInfo record;
    if (!GfGameManager::getBattleArenaMenuInfo(record, id, static_cast<GFDIFF>(GfMenuReference::getReferenceBtlchDifficulty()))) {
        return false;
    }
    ui::UIStr text(GfDataBdat::getFP(BDAT_btl_chbtl_ms), record.m_value10);
    setText(text);
    return true;
}

bool GfMenuBtlchAdapter::update_TextNotAvailable(unsigned int id) {
    ArenaMenuInfo record;
    if (!GfGameManager::getBattleArenaMenuInfo(record, id, static_cast<GFDIFF>(GfMenuReference::getReferenceBtlchDifficulty()))) {
        return false;
    }
    unsigned int message;
    if (record.m_flag12) {
        if (record.m_text14.m_flag) {
            return false;
        }
        message = record.m_value18;
    } else {
        message = record.m_text14.m_message;
    }
    ui::UIStr text(GfDataBdat::getFP(BDAT_btl_chbtl_ms), message);
    setText(text);
    return true;
}

bool GfMenuBtlchAdapter::update_TimeLimit(unsigned int id) {
    ArenaMenuInfo record;
    if (!GfGameManager::getBattleArenaMenuInfo(record, id, static_cast<GFDIFF>(GfMenuReference::getReferenceBtlchDifficulty()))) {
        return false;
    }
    unsigned int seconds = record.m_value4;
    if (seconds == 0) {
        return false;
    }
    ui::uiDateTime time = {};
    time.sec = seconds % 60;
    time.minute = seconds / 60;
    setTime(time);
    return true;
}

bool GfMenuBtlchAdapter::update_NumLimitLv(unsigned int id) {
    ArenaMenuInfo record;
    if (!GfGameManager::getBattleArenaMenuInfo(record, id, static_cast<GFDIFF>(GfMenuReference::getReferenceBtlchDifficulty()))) {
        return false;
    }
    if (record.m_value8 == 0) {
        return false;
    }
    setNumber(record.m_value8);
    return true;
}

bool GfMenuBtlchAdapter::update_DispLimitLv(unsigned int id) {
    ArenaMenuInfo record;
    if (!GfGameManager::getBattleArenaMenuInfo(record, id, static_cast<GFDIFF>(GfMenuReference::getReferenceBtlchDifficulty()))) {
        return false;
    }
    if (record.m_kind == 3) {
        return false;
    }
    return record.m_value8 != 0;
}

bool GfMenuBtlchAdapter::update_DispWpnLimit(unsigned int id) {
    ArenaMenuInfo record;
    if (!GfGameManager::getBattleArenaMenuInfo(record, id, static_cast<GFDIFF>(GfMenuReference::getReferenceBtlchDifficulty()))) {
        return false;
    }
    if (record.m_kind == 3) {
        return false;
    }
    return !record.m_lists.m_listE0.empty();
}

bool GfMenuBtlchAdapter::update_DispPartyLimit(unsigned int id) {
    ArenaMenuInfo record;
    if (!GfGameManager::getBattleArenaMenuInfo(record, id, static_cast<GFDIFF>(GfMenuReference::getReferenceBtlchDifficulty()))) {
        return false;
    }
    if (record.m_valueA < 3) {
        return true;
    }
    for (int i = 0; i < 3; i++) {
        if (record.m_values1E[i] != 0) {
            return true;
        }
    }
    return false;
}

bool GfMenuBtlchAdapter::update_NumWaveCount(unsigned int id) {
    setNumber(GfBdatBtl::sys()->getBTL_ChBtlWave(id));
    return true;
}

bool GfMenuBtlchAdapter::update_TimeRecord(unsigned int id) {
    ArenaMenuInfo record;
    if (!GfGameManager::getBattleArenaMenuInfo(record, id, static_cast<GFDIFF>(GfMenuReference::getReferenceBtlchDifficulty()))) {
        return false;
    }
    unsigned int seconds = record.m_rule.m_value0;
    if (seconds == 0) {
        return false;
    }
    ui::uiDateTime time = {};
    time.minute = seconds / 60;
    time.sec = seconds % 60;
    setTime(time);
    return true;
}

bool GfMenuBtlchAdapter::update_NumRecordEcube(unsigned int id) {
    ArenaMenuInfo record;
    if (!GfGameManager::getBattleArenaMenuInfo(record, id, static_cast<GFDIFF>(GfMenuReference::getReferenceBtlchDifficulty()))) {
        return false;
    }
    setNumber(record.getRule().m_value8);
    return true;
}

bool GfMenuBtlchAdapter::update_NumRecordScore(unsigned int id) {
    bool found;
    {
        ArenaMenuInfo record;
        found = GfGameManager::getBattleArenaMenuInfo(record, id, static_cast<GFDIFF>(GfMenuReference::getReferenceBtlchDifficulty())) && record.m_kind != 0;
    }
    if (!found) {
        return false;
    }
    ArenaMenuInfo record;
    GfGameManager::getBattleArenaMenuInfo(record, id, static_cast<GFDIFF>(GfMenuReference::getReferenceBtlchDifficulty()));
    setNumber(record.m_rule.m_value4);
    return true;
}

bool GfMenuBtlchAdapter::update_TimeClear(unsigned int id) {
    ArenaMenuInfo record;
    // Switch 2 returns this flag on both paths
    bool cleared = GfGameManager::getBattleArenaMenuInfo(record, id, static_cast<GFDIFF>(GfMenuReference::getReferenceBtlchDifficulty())) && record.m_flagAEC != 0;
    if (cleared) {
        unsigned int seconds = GfGameManager::getBattleArenaMenuInfo()->m_value30;
        ui::uiDateTime time = {};
        time.sec = seconds % 60;
        time.minute = seconds / 60;
        setTime(time);
    }
    return cleared;
}

GfMenuBtlchAdapter* GfMenuBtlchAdapter::createFromCoverter(unsigned int handle, unsigned int type, IConverter* converter,
                                             bool changed) {
    GfMenuBtlchAdapter* adapter = create(handle, type, converter->getBtlchID(), changed);
    if (adapter != nullptr) {
        adapter->m_converter = converter;
    }
    return adapter;
}

GfMenuBtlchAdapter* GfMenuBtlchAdapter::createFromList(unsigned int handle, unsigned int type, GfMenuIDList* list, int index,
                                        bool changed) {
#line 173
    IConverter* converter = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) ListConverter(list, index);
    return createFromCoverter(handle, type, converter, changed);
}

GfMenuBtlchAdapter* GfMenuBtlchAdapter::createFromReference(unsigned int handle, unsigned int type,
                                        mm::mtl::IntrusivePtr<GfMenuReferenceNumber> reference, bool changed) {
#line 182
    IConverter* converter = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) ReferenceConverter(reference);
    return createFromCoverter(handle, type, converter, changed);
}

unsigned short GfMenuBtlchAdapter::getScoreType(unsigned int id) {
    ArenaMenuInfo record;
    if (!GfGameManager::getBattleArenaMenuInfo(record, id, static_cast<GFDIFF>(GfMenuReference::getReferenceBtlchDifficulty()))) {
        return 0;
    }
    return record.m_kind;
}

void GfMenuBtlchAdapter::update(const fw::UpdateInfo& info) {
    if (m_converter != nullptr) {
        unsigned int id = m_converter->getBtlchID();
        if (m_id != id) {
            m_id = id;
            setChange();
        }
    }
    if (m_mode != GfMenuReference::getReferenceBtlchDifficulty()) {
        m_mode = GfMenuReference::getReferenceBtlchDifficulty();
        setChange();
    }
    if (m_update.isValid() && (m_flags & 3) != 0) {
        if (m_id == 0) {
            setDisp(false);
        } else {
            setDisp(m_update(m_id));
        }
        m_flags &= ~1;
    }
}

}  // namespace gf
