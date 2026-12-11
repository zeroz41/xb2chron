#include "classes/gf/GfMenuWaveEnemyAdapter.h"
#include "classes/gf/unit_71005B6980.h"
#include "classes/gf/WaveChrData.h"
#include "classes/gf/GfMenuManager.h"
#include "classes/gf/GfObj.h"
#include "classes/gf/GfComSlot.h"
#include "classes/gf/GfAllocator.h"
#include "classes/ui/UIObjectAcc.h"
#include "classes/ui/UIObjectPlugin.h"
#include "gf/GfObjUtil.h"
#include "gf/FileStaticVec3.h"  // Switch 2: these units construct its two constants

namespace gf {

// per type: the update member update shows and the plugin create makes (HP number, disp, image, level number)
static const GfMenuWaveEnemyAdapter::TypeSetup s_typeSetups[] = {
    {&GfMenuWaveEnemyAdapter::fn_71003B7650, {0, 0, 9999}},
    {&GfMenuWaveEnemyAdapter::fn_71003B76E0, {3, 0, 0}},
    {&GfMenuWaveEnemyAdapter::fn_71003B7770, {1, 0, 0}},
    {&GfMenuWaveEnemyAdapter::fn_71003B7780, {3, 0, 0}},
    {&GfMenuWaveEnemyAdapter::fn_71003B77B0, {0, 1, 999}},
    {&GfMenuWaveEnemyAdapter::fn_71003B7830, {1, 0, 0}},
    {&GfMenuWaveEnemyAdapter::fn_71003B78D0, {1, 0, 0}},
};

// inline (the name is not the original's): the object's property as a wave-battle enemy's, none for another kind
static GfComPropertyWaveEnemy* getWaveEnemy(GF_OBJ_HANDLE* handle) {
    GfObj* obj = GfObjUtil::getObj(handle);
    if (obj == nullptr) {
        return nullptr;
    }
    return obj->getComponent<GfComPropertyWaveEnemy>(GFCOM_SLOT_PROPERTY);
}

GfMenuWaveEnemyAdapter* GfMenuWaveEnemyAdapter::create(unsigned int handle, unsigned int type, GF_OBJ_HANDLE* obj,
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
    GfMenuWaveEnemyAdapter* adapter = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8)
        GfMenuWaveEnemyAdapter(plugin, changed, obj, setup.func);
    plugin->release();
    return adapter;
}

bool GfMenuWaveEnemyAdapter::fn_71003B7650(GF_OBJ_HANDLE* handle) {
    GfComPropertyWaveEnemy* enemy = getWaveEnemy(handle);
    if (enemy == nullptr) {
        return false;
    }
    setNumberMax(enemy->fn_71005B8780());
    setNumber(enemy->m_hp);
    return true;
}

bool GfMenuWaveEnemyAdapter::fn_71003B76E0(GF_OBJ_HANDLE* handle) {
    if (GfMenuManager::getTargetObjHandle() != handle) {
        return false;
    }
    GfComPropertyWaveEnemy* enemy = getWaveEnemy(handle);
    if (enemy != nullptr && (enemy->m_flags & 0x1) != 0 && enemy->fn_71005B8800() && (enemy->m_flags & 0x4000) != 0) {
        return true;
    }
    return false;
}

bool GfMenuWaveEnemyAdapter::fn_71003B7770(GF_OBJ_HANDLE* handle) {
    return false;
}

bool GfMenuWaveEnemyAdapter::fn_71003B7780(GF_OBJ_HANDLE* handle) {
    return GfMenuManager::getTargetObjHandle() == handle;
}

bool GfMenuWaveEnemyAdapter::fn_71003B77B0(GF_OBJ_HANDLE* handle) {
    GfComPropertyWaveEnemy* enemy = getWaveEnemy(handle);
    if (enemy == nullptr) {
        return false;
    }
    setNumber(enemy->fn_71005B8770());
    return true;
}

bool GfMenuWaveEnemyAdapter::fn_71003B7830(GF_OBJ_HANDLE* handle) {
    GfComPropertyWaveEnemy* enemy = getWaveEnemy(handle);
    if (enemy == nullptr) {
        return false;
    }
    WaveChrData* data = enemy->m_chrData;
    if (data == nullptr) {
        return false;
    }
    setNumber(data->m_altIcon ? 2 : data->m_icon);
    return true;
}

bool GfMenuWaveEnemyAdapter::fn_71003B78D0(GF_OBJ_HANDLE* handle) {
    return false;
}

void GfMenuWaveEnemyAdapter::update(const fw::UpdateInfo& info) {
    if ((m_flags & 3) != 0 && m_update.isValid()) {
        setDisp(m_handle != reinterpret_cast<GF_OBJ_HANDLE*>(-1) ? m_update(m_handle) : false);
        m_flags &= ~1;
    }
}

void GfMenuWaveEnemyAdapter::changeGfObj(GF_OBJ_HANDLE* handle) {
    if (m_handle != handle) {
        m_handle = handle;
        setChange();
    }
}

GfMenuWaveEnemyAdapter::GfMenuWaveEnemyAdapter(ui::UIObjectPlugin* plugin, bool changed, GF_OBJ_HANDLE* handle,
                                               bool (GfMenuWaveEnemyAdapter::*func)(GF_OBJ_HANDLE*))
    : GfMenuAdapter(plugin, false, changed), m_handle(handle) {
    m_update.set(this, func);
}

GfMenuWaveEnemyAdapter::~GfMenuWaveEnemyAdapter() {}

}  // namespace gf
