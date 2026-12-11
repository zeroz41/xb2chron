#include "classes/gf/GfMenuWaveSlotAdapter.h"
#include "classes/gf/unit_710054C580.h"
#include "classes/gf/unit_71005B6980.h"
#include "classes/gf/WaveChrData.h"
#include "classes/gf/GfObj.h"
#include "classes/gf/GfAllocator.h"
#include "classes/ui/UIObjectAcc.h"
#include "classes/ui/UIObjectPlugin.h"
#include "gf/GfObjUtil.h"
#include "mm/mtl/FixStr.h"
#include "gf/FileStaticVec3.h"  // Switch 2: these units construct its two constants

namespace gf {

// Not here yet (kept in the lane's wip): the members that show an enemy's or member's values, update and changeGfObj
// (block-layout near misses). update is the key function: until it is here neither the vtable nor the inline
// deleting destructor is emitted from this unit.

GfMenuWaveSlotAdapter::GfMenuWaveSlotAdapter(ui::UIObjectPlugin* plugin, bool changed)
    : GfMenuAdapter(plugin, false, changed), m_handle(reinterpret_cast<GF_OBJ_HANDLE*>(-1)), m_slot(-1),
      m_fixed(false), m_reserved(0), m_index(0) {}

// per type: the update member update shows and the plugin create makes
static const GfMenuWaveSlotAdapter::TypeSetup s_typeSetups[] = {
    {&GfMenuWaveSlotAdapter::fn_71003B7C10, {2, 0, 0}},
    {&GfMenuWaveSlotAdapter::fn_71003B7C90, {0, 0, 99999}},
    {&GfMenuWaveSlotAdapter::fn_71003B7CD0, {0, 0, 100}},
    {&GfMenuWaveSlotAdapter::fn_71003B7D10, {0, 1, 999}},
    {&GfMenuWaveSlotAdapter::fn_71003B7D90, {2, 0, 0}},
    {&GfMenuWaveSlotAdapter::fn_71003B7DA0, {1, 0, 0}},
    {&GfMenuWaveSlotAdapter::fn_71003B7E30, {2, 0, 0}},
    {&GfMenuWaveSlotAdapter::fn_71003B7E40, {0, 0, 100}},
    {&GfMenuWaveSlotAdapter::fn_71003B7EC0, {3, 0, 0}},
    {&GfMenuWaveSlotAdapter::fn_71003B7ED0, {0, 0, 2}},
    {&GfMenuWaveSlotAdapter::fn_71003B7EE0, {0, 0, 100}},
    {&GfMenuWaveSlotAdapter::fn_71003B7F60, {3, 0, 0}},
    {&GfMenuWaveSlotAdapter::fn_71003B7FE0, {1, 0, 0}},
    {&GfMenuWaveSlotAdapter::fn_71003B8080, {8, 0, 0}},
    {&GfMenuWaveSlotAdapter::fn_71003B8130, {3, 0, 0}},
    {&GfMenuWaveSlotAdapter::fn_71003B8140, {1, 0, 0}},
    {&GfMenuWaveSlotAdapter::fn_71003B81E0, {3, 0, 0}},
    {&GfMenuWaveSlotAdapter::fn_71003B8290, {1, 0, 0}},
    {&GfMenuWaveSlotAdapter::fn_71003B8350, {1, 0, 0}},
    {&GfMenuWaveSlotAdapter::fn_71003B83F0, {3, 0, 0}},
    {&GfMenuWaveSlotAdapter::fn_71003B8460, {0, 0, 100}},
};

// inline (the name is not the original's): the slot's property as an enemy's
static GfComPropertyWaveEnemy* getSlotEnemy(int index) {
    GfWaveBattleObjWatcher::Slot* slot = GfGameWaveBattle::sys()->fn_710054D630()->fn_7100556F50(index);
    if (slot != nullptr && slot->isUsed()) {
        return static_cast<GfComPropertyWaveEnemy*>(slot->m_property);
    }
    return nullptr;
}

GfMenuWaveSlotAdapter* GfMenuWaveSlotAdapter::create(unsigned int handle, unsigned int type, int slot,
                                                     bool changed) {
    ui::UIObjectAcc acc(handle);
    if (acc.m_object == nullptr) {
        return nullptr;
    }
    const TypeSetup& setup = s_typeSetups[type];
    ui::UIObjectPlugin* plugin = createPlugin(handle, setup.plugin);
    if (plugin == nullptr) {
        return nullptr;
    }
    GfMenuWaveSlotAdapter* adapter = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8)
        GfMenuWaveSlotAdapter(plugin, changed);
    if (adapter != nullptr) {
        adapter->m_update.set(adapter, setup.func);
        adapter->m_slot = slot;
        adapter->m_fixed = slot >= 0;
    }
    plugin->release();
    return adapter;
}

bool GfMenuWaveSlotAdapter::fn_71003B7C90(int slot) {
    setNumber(fn_71003B84E0(slot));
    return true;
}

bool GfMenuWaveSlotAdapter::fn_71003B7CD0(int slot) {
    setNumber(fn_71003B85C0(slot));
    return true;
}

bool GfMenuWaveSlotAdapter::fn_71003B7D90(int slot) {
    return false;
}

bool GfMenuWaveSlotAdapter::fn_71003B7E30(int slot) {
    return false;
}

bool GfMenuWaveSlotAdapter::fn_71003B7EC0(int slot) {
    return false;
}

bool GfMenuWaveSlotAdapter::fn_71003B7ED0(int slot) {
    return false;
}

bool GfMenuWaveSlotAdapter::fn_71003B8080(int slot) {
    GfComPropertyWaveEnemy* enemy = getSlotEnemy(slot);
    if (enemy != nullptr) {
        unsigned char element = enemy->fn_71005B88C0();
        if (element >= 1 && element <= 8) {
            mm::mtl::FixStr<32> color;
            color.format("elemental%02d", element);
            setColor(color.m_str);
        }
    }
    return true;
}

bool GfMenuWaveSlotAdapter::fn_71003B8130(int slot) {
    return false;
}

}  // namespace gf
