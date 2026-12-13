#include "classes/gf/unit_71003B8920.h"
#include "classes/gf/unit_71003B8BF0.h"
#include "classes/gf/unit_71005B9C90.h"
#include "classes/gf/DataParamAcc.h"
#include "classes/gf/GfAllocator.h"
#include "classes/gf/GfObj.h"
#include "classes/gf/GfComSlot.h"
#include "classes/ui/UIObjectAcc.h"
#include "classes/ui/UIObjectPlugin.h"
#include "gf/GfObjUtil.h"
#include "gf/GfGameUtil.h"
#include "gf/GfMenuBdat.h"
#include "gf/GfMenuObjUtil.h"

namespace gf {

// per type: the member the adapter's update shows and the plugin fn_71003B8920 makes (disp, image index, number)
static const TUnk_E31D60::TypeSetup s_typeSetups[] = {
    {&TUnk_E31D60::fn_71003B8A20, {0, 0, 9999}},
    {&TUnk_E31D60::fn_71003B8AB0, {3, 0, 0}},
    {&TUnk_E31D60::fn_71003B8B30, {1, 0, 0}},
};

GfMenuAdapter* fn_71003B8920(unsigned int handle, unsigned int type, GF_OBJ_HANDLE* obj, bool changed) {
    ui::UIObjectAcc acc(handle);
    if (acc.m_object == nullptr) {
        return nullptr;
    }
    const TUnk_E31D60::TypeSetup& setup = s_typeSetups[type];
    ui::UIObjectPlugin* plugin = GfMenuAdapter::createPlugin(handle, setup.plugin);
    if (plugin == nullptr) {
        return nullptr;
    }
    TUnk_E31D60* adapter = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8)
        TUnk_E31D60(plugin, changed, obj, setup.func);
    plugin->release();
    return adapter;
}

bool TUnk_E31D60::fn_71003B8A20(GF_OBJ_HANDLE* handle) {
    GfObj* obj = GfObjUtil::getObj(handle);
    if (obj == nullptr) {
        return false;
    }
    TUnk_E3FD08* property = obj->getComponent<TUnk_E3FD08>(GFCOM_SLOT_PROPERTY);
    if (property == nullptr) {
        return false;
    }
    setNumberMax(property->fn_71005BA140());
    setNumber(property->fn_71005BA130());
    return true;
}

bool TUnk_E31D60::fn_71003B8AB0(GF_OBJ_HANDLE* handle) {
    GfObj* obj = GfObjUtil::getObj(handle);
    if (obj == nullptr) {
        return false;
    }
    TUnk_E3FD08* property = obj->getComponent<TUnk_E3FD08>(GFCOM_SLOT_PROPERTY);
    if (property == nullptr || (property->m_flags & 3) != 1) {
        return false;
    }
    return GfGameUtil::isUiInfoIconDistMatch(handle);
}

bool TUnk_E31D60::fn_71003B8B30(GF_OBJ_HANDLE* handle) {
    GfObj* obj = GfObjUtil::getObj(handle);
    if (obj == nullptr) {
        return false;
    }
    TUnk_E3FD08* property = obj->getComponent<TUnk_E3FD08>(GFCOM_SLOT_PROPERTY);
    if (property == nullptr) {
        return false;
    }
    unsigned int id = property->fn_71005BA090();
    if (id == 0) {
        return false;
    }
    DataParamAcc acc(4, id, GimmickType(0));
    setNumber(GfMenuBdat::getIconImageIndex(GfMenuObjUtil::getFaceIconID(acc)));
    return true;
}

}  // namespace gf
