#include "classes/gf/GfMenuWaveBattleAdapter.h"
#include "classes/gf/unit_710054C580.h"
#include "classes/gf/GfDataBdat.h"
#include "classes/gf/GfAllocator.h"
#include "classes/ui/UIObjectAcc.h"
#include "classes/ui/UIObjectPlugin.h"
#include "gf/GfBdatId.h"
#include "mm/mtl/Hash.h"
#include "ui/UIStr.h"
#include "ui/uiDateTime.h"

namespace gf {

// per type: the update member update shows and the plugin create makes (numbers up to 999 or 100, disp, text, time)
static GfMenuWaveBattleAdapter::TypeSetup s_typeSetups[] = {
    {&GfMenuWaveBattleAdapter::fn_71003B6600, {0, 0, 999}},
    {&GfMenuWaveBattleAdapter::fn_71003B6660, {0, 0, 999}},
    {&GfMenuWaveBattleAdapter::fn_71003B66C0, {0, 0, 999}},
    {&GfMenuWaveBattleAdapter::fn_71003B6720, {0, 0, 100}},
    {&GfMenuWaveBattleAdapter::fn_71003B6810, {0, 0, 100}},
    {&GfMenuWaveBattleAdapter::fn_71003B6900, {0, 0, 100}},
    {&GfMenuWaveBattleAdapter::fn_71003B69F0, {0, 0, 999}},
    {&GfMenuWaveBattleAdapter::fn_71003B6A90, {0, 0, 999}},
    {&GfMenuWaveBattleAdapter::fn_71003B6B30, {0, 0, 999}},
    {&GfMenuWaveBattleAdapter::fn_71003B6BD0, {0, 0, 100}},
    {&GfMenuWaveBattleAdapter::fn_71003B6CE0, {0, 0, 100}},
    {&GfMenuWaveBattleAdapter::fn_71003B6DA0, {3, 0, 0}},
    {&GfMenuWaveBattleAdapter::fn_71003B6E00, {3, 0, 0}},
    {&GfMenuWaveBattleAdapter::fn_71003B6E60, {3, 0, 0}},
    {&GfMenuWaveBattleAdapter::fn_71003B6E90, {3, 0, 0}},
    {&GfMenuWaveBattleAdapter::fn_71003B6EC0, {2, 0, 0}},
    {&GfMenuWaveBattleAdapter::fn_71003B6F80, {2, 0, 0}},
    {&GfMenuWaveBattleAdapter::fn_71003B70A0, {2, 0, 0}},
    {&GfMenuWaveBattleAdapter::fn_71003B7130, {7, 4, 0}},
};

// the party's objects while the battle runs (none otherwise)
static GfWaveBattleBonus* getBonus() {
    if (!GfGameWaveBattle::sys()->fn_710054D3A0()) {
        return nullptr;
    }
    return GfGameWaveBattle::sys()->fn_710054D590()->m_bonus;
}

static GfWaveBattleFever* getFever() {
    if (!GfGameWaveBattle::sys()->fn_710054D3A0()) {
        return nullptr;
    }
    return GfGameWaveBattle::sys()->fn_710054D590()->m_fever;
}

static GfWaveBattleObjective* getObjective() {
    if (!GfGameWaveBattle::sys()->fn_710054D3A0()) {
        return nullptr;
    }
    return GfGameWaveBattle::sys()->fn_710054D590()->m_objective;
}

GfMenuWaveBattleAdapter::GfMenuWaveBattleAdapter(ui::UIObjectPlugin* plugin, bool changed,
                                                 std::function<void(int)> listener)
    : GfMenuAdapter(plugin, false, changed), m_listener(listener), m_textHash(0) {}

GfMenuWaveBattleAdapter* GfMenuWaveBattleAdapter::create(unsigned int handle, unsigned int type, bool changed,
                                                         std::function<void(int)> listener) {
    ui::UIObjectAcc acc(handle);
    if (acc.m_object == nullptr) {
        return nullptr;
    }
    const TypeSetup& setup = s_typeSetups[type];
    ui::UIObjectPlugin* plugin = createPlugin(handle, setup.plugin);
    if (plugin == nullptr) {
        return nullptr;
    }
    GfMenuWaveBattleAdapter* adapter = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8)
        GfMenuWaveBattleAdapter(plugin, changed, listener);
    if (adapter != nullptr) {
        adapter->m_update.set(adapter, setup.func);
    }
    plugin->release();
    return adapter;
}

bool GfMenuWaveBattleAdapter::fn_71003B6600() {
    GfWaveBattleBonus* bonus = getBonus();
    setNumber(bonus != nullptr ? bonus->fn_710055A5E0() : 0);
    return true;
}

bool GfMenuWaveBattleAdapter::fn_71003B6660() {
    GfWaveBattleBonus* bonus = getBonus();
    setNumber(bonus != nullptr ? bonus->fn_710055A600() : 0);
    return true;
}

bool GfMenuWaveBattleAdapter::fn_71003B66C0() {
    GfWaveBattleBonus* bonus = getBonus();
    setNumber(bonus != nullptr ? bonus->fn_710055A620() : 0);
    return true;
}

bool GfMenuWaveBattleAdapter::fn_71003B6720() {
    GfWaveBattleBonus* bonus = getBonus();
    if (bonus == nullptr) {
        return false;
    }
    int value;
    bool top;
    if (!bonus->fn_710055A6A0(value, top)) {
        return false;
    }
    int max = getNumberMax();
    if (top) {
        setNumber(100);
    } else {
        setNumber(value % max);
    }
    if (m_listener) {
        m_listener(value / max);
    }
    return true;
}

bool GfMenuWaveBattleAdapter::fn_71003B6810() {
    GfWaveBattleBonus* bonus = getBonus();
    if (bonus == nullptr) {
        return false;
    }
    int value;
    bool top;
    if (!bonus->fn_710055A6D0(value, top)) {
        return false;
    }
    int max = getNumberMax();
    if (top) {
        setNumber(100);
    } else {
        setNumber(value % max);
    }
    if (m_listener) {
        m_listener(value / max);
    }
    return true;
}

bool GfMenuWaveBattleAdapter::fn_71003B6900() {
    GfWaveBattleBonus* bonus = getBonus();
    if (bonus == nullptr) {
        return false;
    }
    int value;
    bool top;
    if (!bonus->fn_710055A700(value, top)) {
        return false;
    }
    int max = getNumberMax();
    if (top) {
        setNumber(100);
    } else {
        setNumber(value % max);
    }
    if (m_listener) {
        m_listener(value / max);
    }
    return true;
}

bool GfMenuWaveBattleAdapter::fn_71003B69F0() {
    GfWaveBattleBonus* bonus = getBonus();
    int value = bonus != nullptr ? bonus->fn_710055A5E0() : 0;
    int old = getNumber();
    setNumber(value);
    if (old < value && m_listener) {
        m_listener(0);
    }
    return true;
}

bool GfMenuWaveBattleAdapter::fn_71003B6A90() {
    GfWaveBattleBonus* bonus = getBonus();
    int value = bonus != nullptr ? bonus->fn_710055A600() : 0;
    int old = getNumber();
    setNumber(value);
    if (old < value && m_listener) {
        m_listener(0);
    }
    return true;
}

bool GfMenuWaveBattleAdapter::fn_71003B6B30() {
    GfWaveBattleBonus* bonus = getBonus();
    int value = bonus != nullptr ? bonus->fn_710055A620() : 0;
    int old = getNumber();
    setNumber(value);
    if (old < value && m_listener) {
        m_listener(0);
    }
    return true;
}

bool GfMenuWaveBattleAdapter::fn_71003B6BD0() {
    GfWaveBattleFever* fever = getFever();
    if (fever == nullptr) {
        setNumber(0);
        if (m_listener) {
            m_listener(0);
        }
        return true;
    }
    int percent = fever->fn_710055AAB0();
    bool running = fever->m_running;
    int old = getNumber();
    setNumber(percent);
    if (!m_listener) {
        return true;
    }
    int max = getNumberMax();
    if (old != max && percent == max) {
        m_listener(1);
    } else if (old == max && running) {
        m_listener(0);
    }
    return true;
}

bool GfMenuWaveBattleAdapter::fn_71003B6CE0() {
    GfWaveBattleFever* fever = getFever();
    int percent = fever != nullptr ? fever->fn_710055AAB0() : 0;
    int old = getNumber();
    int min = getNumberMin();
    setNumber(percent);
    if (old != min && percent == min && m_listener) {
        m_listener(0);
    }
    return true;
}

bool GfMenuWaveBattleAdapter::fn_71003B6DA0() {
    GfWaveBattleObjective* objective = getObjective();
    if (objective == nullptr) {
        return false;
    }
    return objective->m_cleared == 0;
}

bool GfMenuWaveBattleAdapter::fn_71003B6E00() {
    GfWaveBattleObjective* objective = getObjective();
    if (objective == nullptr) {
        return true;
    }
    return objective->m_cleared != 0;
}

bool GfMenuWaveBattleAdapter::fn_71003B6E60() {
    return fn_71003B7230() == fn_71003B7330();
}

bool GfMenuWaveBattleAdapter::fn_71003B6E90() {
    return fn_71003B7230() < fn_71003B7330();
}

bool GfMenuWaveBattleAdapter::fn_71003B6EC0() {
    unsigned char* fp = GfDataBdat::getFP(BDAT_menu_mercenaries_plus_ms);
    if (fp == nullptr) {
        return false;
    }
    unsigned short message = 1;
    GfWaveBattleObjective* objective = getObjective();
    if (objective != nullptr) {
        message = objective->m_messageId;
        if (message == 0) {
            return false;
        }
    }
    ui::UIStr text;
    text.setupMstxt(fp, message);
    setText(text);
    return true;
}

bool GfMenuWaveBattleAdapter::fn_71003B6F80() {
    GfWaveBattleObjective* objective = getObjective();
    if (objective == nullptr) {
        return false;
    }
    std::vector<GfWaveBattleObjective::Condition*, mm::mtl::StlAllocator<GfWaveBattleObjective::Condition*> >
        conditions = objective->m_conditions;
    if (conditions.empty()) {
        return false;
    }
    const char* name = conditions.front()->m_text;
    if (name == nullptr) {
        return false;
    }
    unsigned int hash = mm::mtl::hashStrCrc(name);
    if (m_textHash != hash) {
        m_textHash = hash;
        ui::UIStr text;
        text.setupAllocated(name);
        setText(text);
    }
    return true;
}

bool GfMenuWaveBattleAdapter::fn_71003B70A0() {
    int count = fn_71003B7230();
    int total = fn_71003B7330();
    if (total > 0) {
        m_countText.format("%02d/%02d", count, total);
        ui::UIStr text;
        text.setupAllocated(m_countText.m_str);
        setText(text);
    }
    return total > 0;
}

bool GfMenuWaveBattleAdapter::fn_71003B7130() {
    unsigned int seconds = 0;
    if (GfGameWaveBattle::sys()->fn_710054D3A0()) {
        GfWaveBattleClock* clock = GfGameWaveBattle::sys()->fn_710054D590()->m_clock;
        if (clock != nullptr) {
            seconds = clock->m_seconds;
        }
    }
    ui::uiDateTime time = {};
    time.minute = seconds / 60;
    if (time.minute > 99) {
        time.minute = 99;
    }
    time.sec = seconds % 60;
    setTime(time);
    return true;
}

void GfMenuWaveBattleAdapter::update(const fw::UpdateInfo& info) {
    if (m_update.isValid() && (m_flags & 3) != 0) {
        setDisp(m_update());
        m_flags &= ~1;
    }
}

int GfMenuWaveBattleAdapter::fn_71003B7230() {
    GfWaveBattleObjective* objective = getObjective();
    if (objective == nullptr) {
        return 0;
    }
    std::vector<GfWaveBattleObjective::Condition*, mm::mtl::StlAllocator<GfWaveBattleObjective::Condition*> >
        conditions = objective->m_conditions;
    if (conditions.empty()) {
        return 0;
    }
    unsigned short enemyId = conditions.front()->m_enemyId;
    GfWaveBattleCountList* counts = GfGameWaveBattle::sys()->fn_710054D590()->m_countList;
    if (counts == nullptr) {
        return 0;
    }
    return counts->fn_7100540C80(enemyId);
}

int GfMenuWaveBattleAdapter::fn_71003B7330() {
    GfWaveBattleObjective* objective = getObjective();
    if (objective == nullptr) {
        return 0;
    }
    std::vector<GfWaveBattleObjective::Condition*, mm::mtl::StlAllocator<GfWaveBattleObjective::Condition*> >
        conditions = objective->m_conditions;
    if (conditions.empty()) {
        return 0;
    }
    return conditions.front()->m_count;
}

GfMenuWaveBattleAdapter::~GfMenuWaveBattleAdapter() {}

}  // namespace gf
