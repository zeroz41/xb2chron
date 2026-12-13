#include "classes/gf/unit_71003B8DB0.h"
#include "classes/gf/unit_71003B8BF0.h"
#include "classes/gf/unit_71005BA290.h"
#include "classes/gf/DataParamAcc.h"
#include "classes/gf/GfAllocator.h"
#include "classes/gf/GfObj.h"
#include "classes/gf/GfComSlot.h"
#include "classes/ui/UIObjectAcc.h"
#include "classes/ui/UIObjectPlugin.h"
#include "gf/GfObjUtil.h"
#include "gf/GfMenuBdat.h"
#include "gf/GfMenuObjUtil.h"

namespace gf {

// per type: the member the adapter's update shows and the plugin fn_71003B8DB0 makes (disp, image index, number)
static const TUnk_E31EA8::TypeSetup s_typeSetups[] = {
    {&TUnk_E31EA8::fn_71003B8EB0, {3, 0, 0}},
    {&TUnk_E31EA8::fn_71003B8EC0, {3, 0, 0}},
    {&TUnk_E31EA8::fn_71003B8ED0, {3, 0, 0}},
    {&TUnk_E31EA8::fn_71003B8F70, {1, 0, 0}},
    {&TUnk_E31EA8::fn_71003B8FF0, {1, 0, 0}},
    {&TUnk_E31EA8::fn_71003B90A0, {1, 0, 0}},
    {&TUnk_E31EA8::fn_71003B9140, {0, 0, 100}},
    {&TUnk_E31EA8::fn_71003B91C0, {0, 0, 100}},
};

GfMenuAdapter* fn_71003B8DB0(unsigned int handle, unsigned int type, GF_OBJ_HANDLE* obj, bool changed) {
    ui::UIObjectAcc acc(handle);
    if (acc.m_object == nullptr) {
        return nullptr;
    }
    const TUnk_E31EA8::TypeSetup& setup = s_typeSetups[type];
    ui::UIObjectPlugin* plugin = GfMenuAdapter::createPlugin(handle, setup.plugin);
    if (plugin == nullptr) {
        return nullptr;
    }
    TUnk_E31EA8* adapter = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8)
        TUnk_E31EA8(plugin, changed, obj, setup.func);
    plugin->release();
    return adapter;
}

bool TUnk_E31EA8::fn_71003B8EB0(GF_OBJ_HANDLE* handle) {
    return handle != reinterpret_cast<GF_OBJ_HANDLE*>(-1);
}

bool TUnk_E31EA8::fn_71003B8EC0(GF_OBJ_HANDLE* handle) {
    return handle == reinterpret_cast<GF_OBJ_HANDLE*>(-1);
}

bool TUnk_E31EA8::fn_71003B8ED0(GF_OBJ_HANDLE* handle) {
    GfObj* obj = GfObjUtil::getObj(handle);
    if (obj == nullptr) {
        return false;
    }
    TUnk_E3FD40* property = obj->getComponent<TUnk_E3FD40>(GFCOM_SLOT_PROPERTY);
    if (property == nullptr) {
        return false;
    }
    return (property->m_state & 1) != 0 && property->fn_71005BC0F0() && property->fn_71005BB7B0() &&
           property->fn_71005BB7A0() == 0;
}

bool TUnk_E31EA8::fn_71003B8F70(GF_OBJ_HANDLE* handle) {
    GfObj* obj = GfObjUtil::getObj(handle);
    if (obj == nullptr) {
        return false;
    }
    TUnk_E3FD40* property = obj->getComponent<TUnk_E3FD40>(GFCOM_SLOT_PROPERTY);
    if (property == nullptr) {
        return false;
    }
    setNumber(property->fn_71005BBFA0());
    return true;
}

bool TUnk_E31EA8::fn_71003B8FF0(GF_OBJ_HANDLE* handle) {
    GfObj* obj = GfObjUtil::getObj(handle);
    if (obj == nullptr) {
        return false;
    }
    TUnk_E3FD40* property = obj->getComponent<TUnk_E3FD40>(GFCOM_SLOT_PROPERTY);
    if (property == nullptr) {
        return false;
    }
    DataParamAcc acc(4, property->fn_71005BB1C0(), GimmickType(0));
    setNumber(GfMenuBdat::getIconImageIndex(GfMenuObjUtil::getFaceIconID(acc)));
    return true;
}

}  // namespace gf
