#include "classes/gf/GfMenuManyObjects.h"
#include "classes/gf/GfMenuObjPartyStatus2.h"
#include "classes/gf/GfMenuObjExpGet.h"
#include "classes/gf/gf_menu_obj_exp_get.h"
#include "classes/gf/GfMenuObjExpGet/ExpGetInfo.h"
#include "classes/gf/GfMenuObjExpGet/ListListener.h"
#include "classes/gf/GfMenuObjExpGet.h"
#include "classes/gf/GfMenuObjExpGet/ExpGetInfo.h"
#include "classes/gf/GfMenuObjExpGet/ListListener.h"
#include "classes/gf/GfMenuManyObjects.h"
#include "classes/gf/GfMenuObjPartyStatus2.h"
#include "classes/gf/GfMenuPosAdapter.h"
#include "classes/gf/GfDataBdat.h"
#include "gf/GfMenuObjUtil.h"
#include "gf/GfMenuBdat.h"
#include "gf/MenuOffset.h"
#include "gf/GfDataParty.h"
#include "gf/GfObjAcc.h"
#include "plugin/Bdat.h"
#include "mm/mtl/FixedQueue.h"
#include "ui/EventData.h"
#include "ui/UIUtil.h"
#include "classes/gf/GfMenuObject.h"
#include "classes/gf/GfAllocator.h"
#include "classes/ui/UIEventManager.h"
#include "classes/ui/UIObjectAcc.h"
#include "gf/FileStaticVec3.h"   // Switch 2: these units construct its two constants

namespace gf {

namespace {
// per screen type with a plugin: the layer that moves and the background fitted over it, and its margin (the names
// are not the original's)
struct PluginInfo {
    const char* m_layer;
    const char* m_bg;
    int m_margin;
};
PluginInfo s_plugins[] = {
    {"LAY_exp_move", "IMG_exp_bg", 0x1e},
    {"LAY_sp_move", "IMG_sp_bg", 0x1e},
    {"LAY_wp_move", "IMG_wp_bg", 0x1e},
};

// the open object at that place of a kind's queue, none while the kind's opens are held (the name is not the
// original's)
GfMenuObjExpGet::ExpGetInfo* getOpenInfo(unsigned int kind, unsigned int position) {
    GfMenuManyObjects* objects = GfMenuManyObjects::get();
    mm::mtl::Vector<GfMenuObjExpGet::ExpGetInfo>* queue = GfMenuManyObjects::getQueue<GfMenuObjExpGet::ExpGetInfo>(kind);
    if (!objects->m_hold[kind] && queue != nullptr && !queue->empty()) {
        return &(*queue)[position];
    }
    return nullptr;
}
}  // namespace

// 2.0.0's symbols name it
mm::mtl::FixedQueue<GfMenuObjExpGet::OpenParam, 64> GfMenuObjExpGet::s_queue;

GfMenuObjExpGet::GfMenuObjExpGet(unsigned int handle) : GfMenuObject(handle) {}

GfMenuObjExpGet::~GfMenuObjExpGet() {
    GfMenuManyObjects::destroy<ExpGetInfo>(4);
    GfMenuManyObjects::destroy<ExpGetInfo>(5);
}

void GfMenuObjExpGet::initialize() {
    ui::UIObjectAcc acc(m_handle);
    unsigned int list = acc.searchChild("LAY_main");
    if (ui::UIObjectAcc(list).m_object != nullptr) {
        GfMenuObject::attachExternalCall(0x2e, list);
#line 101
        ListListener* listener = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) ListListener(this);
        listener->addRef();
        ui::UIEventManager::get()->registObjectListener(list, listener);
        if (listener != nullptr) {
            listener->release();
        }
    }
    ui::UIObjectAcc(m_handle).setTerm();
    GfMenuObject::initialize();
    GfMenuManyObjects::createQueue<ExpGetInfo>(4, 64);
    GfMenuManyObjects::createQueue<ExpGetInfo>(5, 64);
    s_queue.clear();
}

void GfMenuObjExpGet::finalize() {
    GfMenuObject::finalize();
}

void GfMenuObjExpGet::update(const fw::UpdateInfo& info) {
    const mm::mtl::FixedQueue<OpenParam, 64>& requests = s_queue;
    for (mm::mtl::FixedQueue<OpenParam, 64>::const_iterator it = requests.begin(); it != requests.end(); ++it) {
        myOpen(*it);
    }
    s_queue.clear();
    GfMenuObject::update(info);
}

unsigned int GfMenuObjExpGet::myOpen(const OpenParam& param) {
    if (GfMenuObjUtil::isMenuObjectFull()) {
        return 0;
    }
    unsigned int root = GfMenuObject::getAttachedObject(0x2e);
    if (ui::UIObjectAcc(root).m_object == nullptr) {
        return 0;
    }
    if (ui::UIObjectAcc(root).isTerm()) {
        return 0;
    }
    if (param.m_value == 0) {
        return 0;
    }
    GfObjAcc obj(param.m_object);
    if (obj.m_obj == nullptr || obj.getType() != 3) {
        return 0;
    }
    if (param.m_type == 3) {
        int party = GfDataParty::getDriverPartyID(obj.getBdatId());
        if (party != -1) {
            GfMenuObjPartyStatus2::levelup(party);
        }
        return 0;
    }
    unsigned int handle = ui::UIObjectAcc(root).duplicateChild("LAY_main_root");
    if (ui::UIObjectAcc(handle).m_object == nullptr) {
        return 0;
    }
    unsigned short id = Bdat::getVal(GfDataBdat::getFP(BDAT_CHR_Dr), "OffsetID", obj.getBdatId());
    int offsetId = id == 0 ? 1 : id;
    MenuOffset offset;
    offset.m_offset = mm::Vec3(0.0f, 0.0f, 0.0f);
    offset.m_bone = nullptr;
    GfMenuBdat::getMenuOffset(offsetId, offset);
    if (param.m_type == 1 || param.m_type == 2) {
        offset.m_offset.y += 0.25f;
    } else if (param.m_type == 3) {
        offset.m_offset.y += -0.5f;
    }
    GfMenuPosAdapter::create(ui::UIObjectAcc(handle).searchChild("LAY_group_root"), param.m_object, &offset);
    setupPlugin(handle, param.m_type);
    int unused;  // the original sets nothing in the fourth argument's register
    setupScreen(handle, param.m_type, param.m_value, unused, param.m_bonus);
    ui::UIObjectAcc(handle).setDisp(false);
    ExpGetInfo info(handle, param);
    if (info.m_param.m_type == 1) {
        GfMenuManyObjects::add<ExpGetInfo>(5, info, &close2);
    } else {
        GfMenuManyObjects::add<ExpGetInfo>(4, info, &close);
        sendOpen(root, info);
    }
    return handle;
}


inline void GfMenuObjExpGet::removeObject2(ui::UIObjectAcc screen) {
    GfMenuManyObjects::remove<ExpGetInfo>(5, screen.m_handle);
    screen.setDisp(false);
    screen.setTerm();
}

inline void GfMenuObjExpGet::removeObject(ui::UIObjectAcc screen) {
    GfMenuManyObjects::remove<ExpGetInfo>(4, screen.m_handle);
    screen.setDisp(false);
    screen.setTerm();
}

inline void GfMenuObjExpGet::sendOpen(unsigned int root, const ExpGetInfo& info) {
    ui::EventData event;
    event.m_type = 0x21;
    event.m_param0 = info.m_param.m_type;
    event.m_param1 = info.m_param.m_value;
    event.m_paramShort[4] = ui::UIObjectAcc(info.m_handle).getDuplicateIndex();
    event.m_paramShort[5] = info.m_param.m_extra;
    event.m_param3 = info.m_param.m_bonus;
    GfMenuObject::sendEvent(root, event, 0.0f);
}

void GfMenuObjExpGet::ListListener::reciveEvent(const ui::EventData& event, unsigned int handle) {
    ui::UIObjectAcc acc(handle);
    switch (event.m_type) {
    case 1:
        break;
    case 0x21: {
        ui::UIObjectAcc screen(acc.searchDuplicatedChild("LAY_main_root", event.m_paramShort[4]));
        if (screen.m_object != nullptr) {
            int type = event.m_param0;
            ui::UIObjectAcc target(screen.m_handle);
            GfMenuObjUtil::CtrlParam param;
            switch (type) {
            case 0:
                param.m_methods = 1;
                param.m_time = 1.0f;
                break;
            case 1:
            case 2:
                param.m_motionLib = "cmn_fade_btresult";
                param.m_methods = 0x10000000;
                param.m_motion = "fadein";
                break;
            case 3:
                param.m_motionLib = "cmn_zoomin_a";
                param.m_methods = 0x10000000;
                param.m_motion = "fadein";
                break;
            }
            param.m_eventId = (type << 24) | (event.m_paramShort[4] << 8) | 1;
            int ctrl = GfMenuObjUtil::startCtrl(target.m_handle, param, nullptr);
            if (ctrl == -1) {
                if (type == 1) {
                    removeObject2(screen);
                } else {
                    removeObject(screen);
                }
            } else {
                GfMenuObject::hookCtrlEvent(acc.m_handle, ctrl);
            }
        }
        break;
    }
    case 0x22: {
        ui::UIObjectAcc screen(acc.searchDuplicatedChild("LAY_main_root", event.m_paramShort[0]));
        if (screen.m_object != nullptr) {
            if (event.m_paramShort[1] == 0) {
                removeObject(screen);
                if (!GfMenuManyObjects::get()->m_hold[4]) {
                    mm::mtl::Vector<ExpGetInfo>* queue = GfMenuManyObjects::getQueue<ExpGetInfo>(4);
                    if (queue != nullptr && !queue->empty()) {
                        ExpGetInfo info = queue->front();
                        sendOpen(handle, info);
                    }
                }
            } else {
                removeObject2(screen);
                if (!GfMenuManyObjects::get()->m_hold[5]) {
                    mm::mtl::Vector<ExpGetInfo>* queue = GfMenuManyObjects::getQueue<ExpGetInfo>(5);
                    if (queue != nullptr && !queue->empty()) {
                        ExpGetInfo info = queue->front();
                        sendOpen(handle, info);
                    }
                }
            }
        }
        break;
    }
    case 3: {
        // the control's end: the type << 24, the screen's index << 8, then 1 opened, 2 shown, 3 closed
        unsigned int id = event.m_param0;
        if (id == 0) {
            break;
        }
        ui::UIObjectAcc screen(acc.searchDuplicatedChild("LAY_main_root", id >> 8));
        if (screen.m_object == nullptr) {
            break;
        }
        unsigned int type = id >> 24;
        switch (id & 0xff) {
        case 1: {
            GfMenuObjUtil::CtrlParam param;
            if (type == 3) {
                ui::UIObjectAcc anim(screen.searchChild("IMG_lvup_anim"));
                anim.startAnimation("start", false);
                param.m_time = 2.0f;
            } else if (type == 0) {
                param.m_time = 2.0f;
            } else {
                param.m_time = 0.01f;
            }
            param.m_eventId = (type << 24) | (id & 0xffff00) | 2;
            param.m_methods = 0;
            int ctrl = GfMenuObjUtil::startCtrl(screen.m_handle, param, nullptr);
            if (ctrl == -1) {
                removeExpGet(acc, screen, type);
            } else {
                GfMenuObject::hookCtrlEvent(acc.m_handle, ctrl);
            }
            break;
        }
        case 2: {
            GfMenuObjUtil::CtrlParam param;
            switch (type) {
            case 3:
                param.m_motionLib = "cmn_zoomin_a";
                param.m_methods = 0x10000000;
                param.m_motion = "fadeout";
                break;
            case 0:
                param.m_methods = 2;
                param.m_time = 1.0f;
                break;
            default:
                param.m_methods = 0;
                param.m_time = 0.01f;
                break;
            }
            param.m_eventId = (type << 24) | (id & 0xffff00) | 3;
            int ctrl = GfMenuObjUtil::startCtrl(screen.m_handle, param, nullptr);
            if (ctrl == -1) {
                removeExpGet(acc, screen, type);
            } else {
                GfMenuObject::hookCtrlEvent(acc.m_handle, ctrl);
            }
            break;
        }
        case 3:
            removeExpGet(acc, screen, type);
            break;
        }
        break;
    }
    default:
        UIObjectListener::reciveEvent(event, handle);
        break;
    }
}


void GfMenuObjExpGet::removeExpGet(ui::UIObjectAcc root, ui::UIObjectAcc screen, unsigned int type) {
    if (type == 1) {
        removeObject2(screen);
    } else {
        removeObject(screen);
        if (type == 2) {
            if (!GfMenuManyObjects::get()->m_hold[5]) {
                mm::mtl::Vector<ExpGetInfo>* queue = GfMenuManyObjects::getQueue<ExpGetInfo>(5);
                if (queue != nullptr && !queue->empty()) {
                    ExpGetInfo info = queue->front();
                    sendOpen(root.m_handle, info);
                    GfMenuManyObjects::remove<ExpGetInfo>(5, info.m_handle);
                }
            }
        }
    }
    // a guarded do/while: a for loop tests the queue before the hold (its loads are shared with the condition early)
    unsigned long i = 0;
    unsigned long count = 0;
    if (GfMenuManyObjects::getQueue<ExpGetInfo>(4)->size() != 0) {
        do {
            if (!GfMenuManyObjects::get()->m_hold[4] && GfMenuManyObjects::getQueue<ExpGetInfo>(4) != nullptr &&
                !GfMenuManyObjects::getQueue<ExpGetInfo>(4)->empty()) {
                if ((*GfMenuManyObjects::getQueue<ExpGetInfo>(4))[static_cast<unsigned int>(i)].m_param.m_type == 2) {
                    count++;
                }
            }
        } while (++i < GfMenuManyObjects::getQueue<ExpGetInfo>(4)->size());
    }
    if (count == 0 && !GfMenuManyObjects::getQueue<ExpGetInfo>(5)->empty()) {
        GfMenuManyObjects::closeAll<ExpGetInfo>(5, &close2);
    }
}


void GfMenuObjExpGet::close2(unsigned int handle) {
    ui::UIObjectAcc root(GfMenuObject::getAttachedObject(0x2e));
    if (root.m_object != nullptr && !root.isTerm()) {
        ui::UIObjectAcc screen(handle);
        if (screen.m_object != nullptr && screen.isDuplicate()) {
            ui::EventData event;
            event.m_type = 0x22;
            event.m_paramShort[0] = ui::UIObjectAcc(handle).getDuplicateIndex();
            event.m_paramShort[1] = 1;
            GfMenuObject::sendEvent(root.m_handle, event, 0.0f);
        }
    }
}

const char* GfMenuObjExpGet::setupScreen(unsigned int handle, int type, int value, int unused, int bonus) {
    ui::UIObjectAcc acc(handle);
    const char* layer;
    switch (type) {
    case 0:
        GfMenuObjUtil::createNumberPlugin(ui::UIObjectAcc(handle, "TXT_exp_num").m_handle, value);
        GfMenuObjUtil::setChildDisp(handle, "IMG_exp_bonus", bonus != 0);
        layer = "LAY_exp";
        GfMenuObjUtil::setChildDisp(handle, "LAY_exp", true);
        GfMenuObjUtil::setChildDisp(handle, "LAY_sp", false);
        GfMenuObjUtil::setChildDisp(handle, "LAY_wp", false);
        GfMenuObjUtil::setChildDisp(handle, "LAY_lvup", false);
        break;
    case 1:
        GfMenuObjUtil::createNumberPlugin(ui::UIObjectAcc(handle, "TXT_sp_num").m_handle, value);
        GfMenuObjUtil::setChildDisp(handle, "IMG_sp_bonus", bonus != 0);
        GfMenuObjUtil::setChildDisp(handle, "LAY_exp", false);
        layer = "LAY_sp";
        GfMenuObjUtil::setChildDisp(handle, "LAY_sp", true);
        GfMenuObjUtil::setChildDisp(handle, "LAY_wp", false);
        GfMenuObjUtil::setChildDisp(handle, "LAY_lvup", false);
        break;
    case 2:
        GfMenuObjUtil::createNumberPlugin(ui::UIObjectAcc(handle, "TXT_wp_num").m_handle, value);
        GfMenuObjUtil::setChildDisp(handle, "IMG_wp_bonus", bonus != 0);
        GfMenuObjUtil::setChildDisp(handle, "LAY_exp", false);
        GfMenuObjUtil::setChildDisp(handle, "LAY_sp", false);
        layer = "LAY_wp";
        GfMenuObjUtil::setChildDisp(handle, "LAY_wp", true);
        GfMenuObjUtil::setChildDisp(handle, "LAY_lvup", false);
        break;
    case 3: {
        ui::UIObjectAcc number(handle, "TXT_lvup_num");
        number.setDisp(false);
        GfMenuObjUtil::setChildDisp(handle, "LAY_exp", false);
        GfMenuObjUtil::setChildDisp(handle, "LAY_sp", false);
        GfMenuObjUtil::setChildDisp(handle, "LAY_wp", false);
        layer = "LAY_lvup";
        GfMenuObjUtil::setChildDisp(handle, "LAY_lvup", true);
        break;
    }
    default:
        layer = nullptr;
        break;
    }
    return layer;
}

void GfMenuObjExpGet::setupPlugin(unsigned int handle, unsigned int type) {
    if (type < 3) {
        unsigned int layer = ui::UIUtil::searchChild(handle, s_plugins[type].m_layer);
        if (ui::UIUtil::isValid(layer)) {
            unsigned int bg = ui::UIUtil::searchChild(handle, s_plugins[type].m_bg);
            if (ui::UIUtil::isValid(bg)) {
                GfMenuObjUtil::FitOption option;
                option.m_offsetWidth = 0;
                GfMenuObjUtil::createFitPlugin(bg, layer, s_plugins[type].m_margin, 0, option);
            }
        }
    }
}

unsigned int GfMenuObjExpGet::open(const OpenParam& param) {
    if (s_queue.full()) {
        s_queue.pop();
    }
    s_queue.push_back(param);
    return 0;
}

void GfMenuObjExpGet::close(unsigned int handle) {
    ui::UIObjectAcc root(GfMenuObject::getAttachedObject(0x2e));
    if (root.m_object != nullptr && !root.isTerm()) {
        ui::UIObjectAcc screen(handle);
        if (screen.m_object != nullptr && screen.isDuplicate()) {
            ui::EventData event;
            event.m_type = 0x22;
            event.m_paramShort[0] = ui::UIObjectAcc(handle).getDuplicateIndex();
            event.m_paramShort[1] = 0;
            GfMenuObject::sendEvent(root.m_handle, event, 0.0f);
        }
    }
}

void GfMenuObjExpGet::closeAll() {
    GfMenuManyObjects::closeAll<ExpGetInfo>(4, &close);
    GfMenuManyObjects::closeAll<ExpGetInfo>(5, &close2);
    s_queue.clear();
}

bool fn_7100482A60(GfMenuCallContext* context) {
    ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(0x9A));
    if (acc.m_object == nullptr) {
        return false;
    }
    GfMenuObject::startCallContext(context, 0x9A, acc.m_handle);
    return true;
}

}  // namespace gf

// the info queue's operations (their callers, myOpen and the list listener's, are not written yet)
template void gf::GfMenuManyObjects::remove<gf::GfMenuObjExpGet::ExpGetInfo>(unsigned int, unsigned int);
