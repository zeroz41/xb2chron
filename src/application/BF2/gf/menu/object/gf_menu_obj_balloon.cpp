#include "classes/gf/GfMenuObjBalloon.h"
#include "classes/gf/GfDataBdat.h"
#include "classes/gf/GfGameManager.h"
#include "classes/gf/GfGameParty.h"
#include "gf/GfObjAcc.h"
#include "classes/gf/GfMenuCallContext.h"
#include "classes/gf/GfMenuCallManager.h"
#include "classes/gf/GfMenuStrLinker.h"
#include "gf/GfMenuObjUtil.h"
#include "classes/gf/GfMenuObjFade.h"
#include "classes/gf/GfMenuObjOperationInfo.h"
#include "classes/gf/GfAllocator.h"
#include "classes/gf/GfMenuPosAdapter.h"
#include "classes/gf/GfReqManager.h"
#include "classes/ui/UICtrlCursorSelect.h"
#include "classes/ui/UIObjectAcc.h"
#include "classes/ui/UISelectObjList.h"
#include "classes/ui/UITagParser.h"
#include "gf/GfDataHana.h"
#include "gf/GfDataItem.h"
#include "gf/GfItemUtil.h"
#include "classes/gf/SCOM_ADD_ITEM.h"
#include "gf/GfMenuItemUtil.h"
#include "gf/GfReqCommand.h"
#include "mm/Col3.h"
#include "mm/mtl/FixStr.h"
#include "plugin/Bdat.h"
#include "ui/EventData.h"
#include "ui/UIStr.h"
#include "ui/UIUtil.h"
#include "mm/mtl/Delegate.h"
#include "gf/FileStaticVec3.h"   // Switch 2: these units construct its two constants

namespace gf {

GfMenuObjBalloon::GfMenuObjBalloon(unsigned int handle)
    : GfMenuObject(handle), m_selectCursor(nullptr), m_selectList(nullptr), m_itemList(nullptr), m_moneyList(nullptr),
      m_seq(this), m_reserved(false), m_money(0), m_moneyType(0), m_saveRequest(-1) {
    m_getItems.assign(mm::mtl::IntrusivePtr<GfMenuReferenceItem>());
}

GfMenuObjBalloon::~GfMenuObjBalloon() {
    m_getItems.assign(mm::mtl::IntrusivePtr<GfMenuReferenceItem>());
    m_values.clear();
    if (m_moneyList != nullptr) {
        m_moneyList->release();
        m_moneyList = nullptr;
    }
    if (m_itemList != nullptr) {
        m_itemList->release();
        m_itemList = nullptr;
    }
    if (m_selectList != nullptr) {
        m_selectList->release();
        m_selectList = nullptr;
    }
}

void GfMenuObjBalloon::finalize() {
    GfMenuObject::finalize();
}

void GfMenuObjBalloon::update(const fw::UpdateInfo& info) {
    m_seq.update(info);
    GfMenuObject::update(info);
}

int GfMenuObjBalloon::setupEvTalk(unsigned int handle, int msgId, int nameId) {
    ui::UIObjectAcc acc(handle);
    acc.fn_7100789EC0();  // Switch 2: on the balloon's children before its text
    int kind = 0;
    {
        ui::UIObjectAcc msg(acc.m_handle, "TXT_ev_talk_msg");
        if (msg.m_object != nullptr) {
            ui::UIStr text(GfMenuObject::getString(msgId));
            const char* feeling = ui::UITagParser::sys()->parseTagParam(text.c_str(), "ML:Feeling", "kind");
            if (feeling != nullptr) {
                if (strcmp(feeling, "Normal") == 0) {
                    kind = 0;
                } else if (strcmp(feeling, "Anger") == 0) {
                    kind = 1;
                } else if (strcmp(feeling, "Think") == 0) {
                    kind = 2;
                }
            }
            msg.setText(text);
            GfMenuObject::releaseString(msgId);
        }
    }
    {
        ui::UIObjectAcc layout(acc.m_handle, "LAY_ev_talk_msg");
        layout.updateLayoutSize();
    }
    if (nameId != -1) {
        ui::UIObjectAcc name(acc.m_handle, "TXT_ev_talk_name");
        if (name.m_object != nullptr) {
            GfMenuObject::setText(name.m_handle, nameId);
        }
    }
    {
        mm::mtl::FixStr<32> child;
        for (int i = 0; i < 3; i++) {
            child.format("IMG_ev_talk_win@%02d", i + 1);
            acc.setDispChild(kind == i, child.m_str);
            child.format("IMG_ev_talk_arrow@%02d", i + 1);
            acc.setDispChild(kind == i, child.m_str);
            child.format("IMG_ev_talk_arrow_sh@%02d", i + 1);
            acc.setDispChild(kind == i, child.m_str);
        }
    }
    ui::UIObjectAcc(acc.m_handle, "IMG_ev_talk_cursor").setMulColor(mm::Col3(144.0f / 255.0f, 150.0f / 255.0f, 178.0f / 255.0f));
    acc.updateLayoutSize();
    return kind;
}

void GfMenuObjBalloon::setupEvSelect(unsigned int handle, int msgId, int nameId) {
    ui::UIObjectAcc acc(handle);
    {
        ui::UIObjectAcc title(acc.m_handle, "TXT_ev_select_msg_title");
        if (title.m_object != nullptr) {
            GfMenuObject::setText(title.m_handle, msgId);
        }
    }
    if (nameId != -1) {
        ui::UIObjectAcc name(acc.m_handle, "TXT_ev_select_name");
        if (name.m_object != nullptr) {
            GfMenuObject::setText(name.m_handle, nameId);
        }
    }
    GfMenuStrLinker& linker = GfMenuCallManager::sys()->m_strLinker;
    mm::mtl::FixStr<32> str;
    for (int i = 0; i < 2; i++) {
        str.format("TXT_ev_select_msg@%02d", i + 1);
        ui::UIObjectAcc msg(acc.searchChild(str.m_str));
        if (msg.m_object != nullptr) {
            str.format("LAY_ev_select_msg@%02d", i + 1);
            int num = linker.m_selectStrings.size();
            if (i < num) {
                msg.setText(linker.m_selectStrings[i]);
            }
            acc.setDispChild(i < num, str.m_str);
        }
    }
    linker.clearSelectString();
}

bool GfMenuObjBalloon::seqSave() {
    m_saveRequest = GfReqCommand::reqSaveForLastGame(SAVESLOT(0x16));
    GfMenuObjFade::dispSaving(true, 0);
    return true;
}

bool GfMenuObjBalloon::seqSaveWait() {
    if (GfReqManager::isValid(m_saveRequest)) {
        return false;
    }
    GfMenuObjFade::dispSaving(false, 0);
    m_saveRequest = -1;
    GfMenuObject::addResultCallContext(ui::UIObjectAcc(m_handle, "LAY_select").m_handle, 2, 0);
    return true;
}

bool GfMenuObjBalloon::canGetExpReward() {
    if (m_moneyType != 0) {
        unsigned char* bdat = GfDataBdat::getFP(BDAT_FLD_AddItem);
        unsigned int row = m_moneyType;
        mm::mtl::FixStr<32> column;
        if (bdat == nullptr) {
            return false;
        }
        for (int i = 1; i <= 3; i++) {
            column.format("ItemID%d", i);
            unsigned int id = static_cast<unsigned short>(Bdat::getVal(bdat, column.m_str, row));

            column.format("ItemNumber%d", i);
            signed char num = Bdat::getVal(bdat, column.m_str, row);
            int count;
            if (GfMenuItemUtil::canCountStack(GfDataItem::getItemType(id))) {
                count = GfItemUtil::getItemBoxCount(id);
            } else {
                count = GfItemUtil::getCountByType(static_cast<ItemType::Type>(GfDataItem::getItemType(id)));
            }
            if (static_cast<unsigned int>(count + num) > static_cast<unsigned int>(GfItemUtil::getEnableStock(id))) {
                return false;
            }
        }
    }
    if (m_money != 0 && GfDataHana::getEther() + m_money > 999999999) {
        return false;
    }
    return true;
}

void GfMenuObjBalloon::GetItemListener::reciveEvent(const ui::EventData& event, unsigned int handle) {
    ui::UIObjectAcc acc(handle);
    switch (event.m_type) {
    case 1:
        GfMenuObject::disableInput(acc.m_handle);
        acc.setDisp(false);
        acc.setSuspend(true);
        break;
    case 3:
        if (event.m_param0 == 1) {
            GfMenuObject::enableInput(acc.m_handle);
        } else if (event.m_param0 == 2) {
            GfMenuObject::termCallContext(acc.m_handle);
            acc.setSuspend(true);
        }
        break;
    case 8:
        if (event.m_param1 == 1) {
            for (int i = 0; i < 3; i++) {
                MenuItemInfo item;
                m_owner->m_getItems[i]->getItem(item);
                if (item.m_id != 0) {
                    SCOM_ADD_ITEM::create(item.m_id, item.m_count);
                }
            }
            {
                ui::UIObjectAcc root(acc.m_handle);
                root.setDisp(true);
                GfMenuObjUtil::CtrlParam param;
                param.m_time = 0.25f;
                param.m_eventId = 2;
                param.m_methods = 2;
                GfMenuObjUtil::startCtrl(root.m_handle, param, nullptr);
            }
            GfMenuObject::disableInput(acc.m_handle);
            GfMenuObject::releaseTimer(acc.m_handle);
            GfMenuObjUtil::playSECommonDecide();
        }
        break;
    case 0x21: {
        int row = event.m_param0;
        unsigned char* bdat = GfDataBdat::getFP(BDAT_FLD_AddItem);
        mm::mtl::FixStr<32> name;
        if (bdat == nullptr) {
            break;
        }
        int i = 0;
        for (; i < 3; i++) {
            name.format("ItemID%d", i + 1);
            unsigned int id = static_cast<unsigned short>(Bdat::getVal(bdat, name.m_str, row));
            name.format("ItemNumber%d", i + 1);
            short num = static_cast<signed char>(Bdat::getVal(bdat, name.m_str, row));
            name.format("LAY_get_item@%02d", i + 1);
            if (id == 0 || num == 0) {
                break;
            }
            MenuItemInfo item;
            item.m_type = GfItemUtil::getType(id);
            item.m_id = id;
            item.m_count = num;
            m_owner->m_getItems[i]->m_item = item;
            acc.setDispChild(true, name.m_str);
        }
        for (; i < 3; i++) {
            m_owner->m_getItems[i]->m_item = MenuItemInfo();
            name.format("LAY_get_item@%02d", i + 1);
            acc.setDispChild(false, name.m_str);
        }
        [&acc]() {
            ui::UIObjectAcc root(acc.m_handle);
            root.setDisp(true);
            GfMenuObjUtil::CtrlParam param;
            param.m_time = 0.25f;
            param.m_methods = 1;
            root.setAlpha(0.5f);
            param.m_alpha = 1.0f;
            param.m_eventId = 1;
            GfMenuObjUtil::startCtrl(root.m_handle, param, nullptr);
        }();
        ui::UIObjectAcc ok(acc.m_handle, "TXT_get_item_btn_ok");
        GfMenuObjUtil::setDockPos(acc.searchChild("IMG_get_item_cursor_l"), ok.m_handle, 1, true);
        GfMenuObjUtil::addPos(acc.searchChild("IMG_get_item_cursor_l"), -10, 0);
        GfMenuObjUtil::setDockPos(acc.searchChild("IMG_get_item_cursor_r"), ok.m_handle, 2, true);
        GfMenuObjUtil::addPos(acc.searchChild("IMG_get_item_cursor_r"), 10, 0);
        break;
    }
    case 0x103: {
        ui::UIObjectAcc root(acc.m_handle);
        root.setDisp(true);
        GfMenuObjUtil::CtrlParam param;
        param.m_time = 0.25f;
        param.m_eventId = 2;
        param.m_methods = 2;
        GfMenuObjUtil::startCtrl(root.m_handle, param, nullptr);
    }
        GfMenuObject::disableInput(acc.m_handle);
        break;
    default:
        UIObjectListener::reciveEvent(event, handle);
        break;
    }
}

void GfMenuObjBalloon::AutoTalkListener::reciveEvent(const ui::EventData& event, unsigned int handle) {
    ui::UIObjectAcc acc(handle);
    switch (event.m_type) {
    case 1:
        break;
    case 0x100: {
        unsigned short text = event.m_param0;
        ui::UIObjectAcc talk(acc.searchDuplicatedChild("LAY_auto_talk", event.m_param3));
        if (talk.m_object != nullptr) {
            {
                ui::UIObjectAcc msg(talk.m_handle, "TXT_auto_talk_msg");
                GfMenuObject::setText(msg.m_handle, text);
            }
            GfMenuObjUtil::CtrlParam param;
            param.m_methods = 0x10000000;
            param.m_motionLib = "cmn_fade_emotion";
            param.m_motion = "fade_in";
            GfMenuObjUtil::startCtrl(talk.m_handle, param, nullptr);
        }
        break;
    }
    case 0x103: {
        ui::UIObjectAcc talk(acc.searchDuplicatedChild("LAY_auto_talk", event.m_param3));
        if (talk.m_object != nullptr) {
            GfMenuObjUtil::CtrlParam param;
            param.m_methods = 0x10000000;
            param.m_motionLib = "cmn_fade_emotion";
            param.m_motion = "fade_out";
            param.m_startFlags = 1;
            GfMenuObjUtil::startCtrl(talk.m_handle, param, nullptr);
            GfMenuObject::termCallContext(talk.m_handle);
        }
        break;
    }
    default:
        UIObjectListener::reciveEvent(event, handle);
        break;
    }
}

void GfMenuObjBalloon::EvSelectListener::reciveEvent(const ui::EventData& event, unsigned int handle) {
    ui::UIObjectAcc acc(handle);
    switch (event.m_type) {
    case 1:
        m_select = 0;
        GfMenuObject::disableInput(acc.m_handle);
        break;
    case 3:
        if (event.m_param0 == 1) {
            ui::UIObjectAcc select(m_select);
            if (select.m_object != nullptr) {
                GfMenuObject::enableInput(acc.m_handle);
                GfMenuObjOperationInfo::open(acc.m_handle, 0, 0, 0);
                GfMenuObjOperationInfo::setGuideDisp(false);
                GfMenuObjOperationInfo::setActionEnable(acc.m_handle, 1, false);
            }
        }
        break;
    case 6: {
        int index = event.m_param0;
        int prev = event.m_param1;
        ui::UIObjectAcc select(m_select);
        if (index == -1) {
            select.setDispChild(false, "LAY_ev_select_cursor");
        } else {
            mm::mtl::FixStr<32> name;
            m_owner->m_selectList->setIndex(index);
            if (prev != -1) {
                name.format("TXT_ev_select_msg@%02d", prev + 1);
                ui::UIObjectAcc text(select.m_handle, name.m_str);
                text.loadDefColor();
            }
            name.format("TXT_ev_select_msg@%02d", index + 1);
            ui::UIObjectAcc text(select.m_handle, name.m_str);
            GfMenuObjUtil::setColMulandAdd(text.m_handle, "txt_normal");
            select.setDispChild(true, "LAY_ev_select_cursor");
            GfMenuObjOperationInfo::setActionEnable(acc.m_handle, 1, true);
        }
        break;
    }
    case 8:
        if (event.m_param1 == 1) {
            int index = event.m_param0;
            ui::UIObjectAcc select(m_select);
            if (index != -1 && select.m_object != nullptr) {
                GfMenuObject::addResultCallContext(select.m_handle, 2, event.m_param0);
                GfMenuObject::disableInput(acc.m_handle);
                GfMenuObjOperationInfo::close();
                GfMenuObjUtil::playSECommonDecide();
            }
        }
        break;
    case 0x100: {
        int text = event.m_param0;
        int nameId = event.m_param2;
        ui::UIObjectAcc select(acc.searchDuplicatedChild("LAY_ev_select", event.m_param3));
        if (select.m_object != nullptr) {
            GfMenuObjBalloon::setupEvSelect(select.m_handle, text, nameId);
            GfMenuObjUtil::CtrlParam param;
            param.m_methods = 0x10000000;
            param.m_motionLib = "cmn_fade_emotion";
            param.m_motion = "fade_in";
            param.m_eventId = 1;
            int ctrl = GfMenuObjUtil::startCtrl(select.m_handle, param, nullptr);
            GfMenuObject::hookCtrlEvent(acc.m_handle, ctrl);
            GfMenuObject::disableInput(acc.m_handle);
            if (m_owner->m_selectCursor != nullptr) {
                m_owner->m_selectCursor->release();
                m_owner->m_selectCursor = nullptr;
            }
            if (m_owner->m_selectList != nullptr) {
                m_owner->m_selectList->release();
                m_owner->m_selectList = nullptr;
            }
            {
                ui::UISelectObjList::CreateParam create;
                create.m_allocator = getAllocator(ALLOCATOR(0));
                m_owner->m_selectList = ui::UISelectObjList::create(create);
            }
            m_owner->m_selectList->pickupObject(select.m_handle, "LAY_ev_select_msg@%02d", 1);
            {
                ui::UICtrlCursorSelect::CursorSetting setting;
                setting.setType(0);
                setting.m_dockType = 0;
                setting.m_outer = false;
                m_owner->m_selectCursor = ui::UICtrlCursorSelect::create(select.searchChild("LAY_ev_select_cursor"),
                                                                         setting, m_owner->m_selectList);
            }
            GfMenuObject::setupInputSelection(acc.m_handle, -1, m_owner->m_selectList->getSize());
            m_select = select.m_handle;
        }
        break;
    }
    case 0x103: {
        ui::UIObjectAcc select(acc.searchDuplicatedChild("LAY_ev_select", event.m_param3));
        if (select.m_object != nullptr) {
            GfMenuObjUtil::CtrlParam param;
            param.m_methods = 0x10000000;
            param.m_motionLib = "cmn_fade_emotion";
            param.m_motion = "fade_out";
            param.m_eventId = 1;
            param.m_startFlags = 1;
            GfMenuObjUtil::startCtrl(select.m_handle, param, nullptr);
            if (select.m_handle == m_select) {
                GfMenuObject::disableInput(acc.m_handle);
                m_select = 0;
            }
            GfMenuObject::termCallContext(select.m_handle);
        }
        break;
    }
    default:
        UIObjectListener::reciveEvent(event, handle);
        break;
    }
}

void GfMenuObjBalloon::close(GfMenuCallContext* context, bool flag) {
    if (!context->isActive()) {
        return;
    }
    if (context->isTerm()) {
        return;
    }
    unsigned int handle = 0;
    switch (context->m_objectId) {
    case 2:
    case 3:
        handle = GfMenuObject::getAttachedObject(2);
        break;
    case 4:
        handle = GfMenuObject::getAttachedObject(4);
        break;
    case 5:
        handle = GfMenuObject::getAttachedObject(5);
        break;
    case 7:
        handle = GfMenuObject::getAttachedObject(7);
        break;
    case 8:
        handle = GfMenuObject::getAttachedObject(8);
        break;
    case 9:
        handle = GfMenuObject::getAttachedObject(9);
        break;
    }
    unsigned int target = context->m_handle;
    if (ui::UIUtil::isValid(target)) {
        GfMenuObject::nextCallContext(context, 6);
        ui::EventData event;
        event.m_type = 0x103;
        event.m_param2 = flag;
        event.m_param3 = ui::UIObjectAcc(target).getDuplicateIndex();
        GfMenuObject::sendEvent(handle, event, 0.0f);
    }
}

void GfMenuObjBalloon::nextEvent(GfMenuCallContext* context, const NextParam& param) {
    if (context->isActive() && (context->m_objectId & ~1u) == 2) {
        unsigned int handle = GfMenuObject::getAttachedObject(2);
        unsigned int target = context->m_handle;
        if (ui::UIUtil::isValid(target)) {
            GfMenuObject::nextCallContext(context, 3);
            unsigned short text = GfMenuObject::registString(ui::UIStr(param.m_bdat, param.m_msgId));
            ui::EventData event;
            event.m_type = 0x104;
            event.m_param0 = text;
            event.m_param3 = ui::UIObjectAcc(target).getDuplicateIndex();
            GfMenuObject::sendEvent(handle, event, 0.0f);
        }
    }
}

void GfMenuObjBalloon::openEvent(GfMenuCallContext* context, const OpenParam& param) {
    if (context->getState() != 0) {
        return;
    }
    ui::UIObjectAcc attached(GfMenuObject::getAttachedObject(2));
    ui::UIObjectAcc acc(attached.duplicateChild("LAY_ev_talk"));
    if (acc.m_object != nullptr) {
        {
            GfMenuPosAdapter* pos =
                GfMenuPosAdapter::create(acc.searchChild("LAY_ev_talk_main"), param.m_object, &param.m_offset);
            pos->setPosOffsMode(1);
            pos->m_screenOffset = mm::Pnt<short>(32, -32);
            pos->setPosAdjustSizeOffs(-64, -32);
            pos->setPosAdjustScreen(true);
            pos->m_cameraCheck = true;
            GfMenuPosAdapter::createDiffOffset(acc.searchChild("LAY_ev_talk_arrow"), param.m_object, &param.m_offset,
                                               96, 0);
        }
        {
            unsigned int arrow = acc.searchChild("LAY_ev_talk_arrow");
            unsigned int main = acc.searchChild("LAY_ev_talk_main");
            mm::Pnt<short> dockOffs(0, -35);
            GfMenuObjUtil::createDockPlugin(arrow, main, 3, dockOffs, 0);
        }
        {
            unsigned int sh = acc.searchChild("LAY_ev_talk_arrow_sh");
            unsigned int arrow = acc.searchChild("LAY_ev_talk_arrow");
            GfMenuObjUtil::createSyncPlugin(sh, arrow, 62);
        }
        {
            mm::mtl::FixStr<32> name;
            GfMenuObjUtil::FitOption option;
            option.m_addHalfSize = true;
            option.m_minWidth = 450;
            for (int i = 1; i <= 3; i++) {
                name.format("IMG_ev_talk_win@%02d", i);
                ui::UIObjectAcc win(acc.m_handle, name.m_str);
                GfMenuObjUtil::createFitPlugin(win.m_handle, acc.searchChild("LAY_ev_talk_msg"), 0, 0, option);
            }
            {
                unsigned int cursor = acc.searchChild("IMG_ev_talk_cursor");
                unsigned int msg = acc.searchChild("LAY_ev_talk_msg");
                mm::Pnt<short> dockOffs(0, 0);
                GfMenuObjUtil::createDockPlugin(cursor, msg, 3, dockOffs, 0);
            }
            option = GfMenuObjUtil::FitOption();
            option.m_keepScaleY = true;
            option.m_addHalfSize = true;
            option.m_marginWidthCut = 40;
            GfMenuObjUtil::createFitPlugin(acc.searchChild("IMG_ev_talk_name_base"),
                                           acc.searchChild("TXT_ev_talk_name"), 0, 0, option);
            ui::UIObjectAcc nameLay(acc.m_handle, "LAY_ev_talk_name");
            short w;
            short h;
            nameLay.getSize(false, w, h);
            unsigned int nameChild = acc.searchChild("LAY_ev_talk_name");
            unsigned int win = acc.searchChild("LAY_ev_talk_win");
            mm::Pnt<short> pos;
            pos.x = w;
            pos.y = h;
            GfMenuObjUtil::createDockPlugin(nameChild, win, 4, pos, 0);
        }
        int nameStr = -1;
        if (param.m_nameBdat != nullptr && param.m_nameId != 0) {
            nameStr = GfMenuObject::registString(ui::UIStr(param.m_nameBdat, param.m_nameId));
            if (GfGameParty::getPartyId(param.m_object) == -1) {
                const char* color = nullptr;
                if (!GfGameManager::isEvent(false)) {
                    color = "green";
                } else {
                    GfObjAcc obj(param.m_object);
                    if (obj.getType() == 3 || obj.getType() == 4) {
                        color = "green";
                    } else {
                        color = "green";
                    }
                }
                ui::UIObjectAcc(acc.m_handle, "IMG_ev_talk_name_base").setMulColor(color);
            }
        }
        int msgStr = -1;
        if (param.m_bdat != nullptr && param.m_msgId != 0) {
            msgStr = GfMenuObject::registString(ui::UIStr(param.m_bdat, param.m_msgId));
        }
        {
            ui::EventData event;
            event.m_type = 0x100;
            event.m_param0 = msgStr;
            event.m_param1 = 0;
            event.m_param2 = nameStr;
            event.m_param3 = acc.getDuplicateIndex();
            GfMenuObject::sendEvent(attached.m_handle, event, 0.0f);
        }
        GfMenuObject::startCallContext(context, 2, acc.m_handle);
    }
}

void GfMenuObjBalloon::openAutoTalk(GfMenuCallContext* context, const OpenParam& param) {
    if (context->getState() != 0) {
        return;
    }
    ui::UIObjectAcc attached(GfMenuObject::getAttachedObject(5));
    ui::UIObjectAcc acc(attached.duplicateChild("LAY_auto_talk"));
    if (acc.m_object != nullptr) {
        GfMenuPosAdapter* pos =
            GfMenuPosAdapter::create(acc.searchChild("LAY_auto_talk_main"), param.m_object, &param.m_offset);
        pos->setPosOffsMode(1);
        pos->m_screenOffset = mm::Pnt<short>(32, 0);
        {
            GfMenuObjUtil::FitOption option;
            option.m_addHalfSize = true;
            option.m_minWidth = 350;
            unsigned int win = acc.searchChild("IMG_auto_talk_win");
            unsigned int msg = acc.searchChild("LAY_auto_talk_msg");
            GfMenuObjUtil::createFitPlugin(win, msg, 16, 16, option);
        }
        unsigned int arrow = acc.searchChild("IMG_auto_talk_arrow");
        unsigned int win = acc.searchChild("IMG_auto_talk_win");
        mm::Pnt<short> dockOffs(0, -32);
        GfMenuObjUtil::createDockPlugin(arrow, win, 3, dockOffs, 0);
        unsigned short text = 0;
        if (param.m_bdat != nullptr && param.m_msgId != 0) {
            text = GfMenuObject::registString(ui::UIStr(param.m_bdat, param.m_msgId));
        }
        ui::EventData event;
        event.m_type = 0x100;
        event.m_param0 = text;
        event.m_param1 = 0;
        event.m_param2 = 0;
        event.m_param3 = acc.getDuplicateIndex();
        GfMenuObject::sendEvent(attached.m_handle, event, 0.0f);
        GfMenuObject::startCallContext(context, 5, acc.m_handle);
    }
}

void GfMenuObjBalloon::openEventSelectBox(GfMenuCallContext* context, const OpenSelectBoxParam& param) {
    if (context->getState() == 0 && param.m_selectIds.size() != 0) {
        unsigned int handle = GfMenuObject::getAttachedObject(7);
        unsigned short text = GfMenuObject::registString(ui::UIStr(param.m_bdat, param.m_msgId));
        for (int i = 0; i < (int)param.m_selectIds.size(); i++) {
            GfMenuCallManager::sys()->m_strLinker.addSelectString(ui::UIStr(param.m_selectBdat, param.m_selectIds[i]));
        }
        if (context != nullptr) {
            GfMenuObject::startCallContext(context, 7, handle);
        }
        ui::EventData event;
        event.m_type = 0x105;
        event.m_param0 = text;
        event.m_param1 = 0;
        GfMenuObject::sendEvent(handle, event, 0.0f);
        ui::UIObjectAcc(handle).setSuspend(false);
    }
}

void GfMenuObjBalloon::openEventSelectMoney(GfMenuCallContext* context, const OpenSelectMoneyParam& param) {
    if (GfMenuObjUtil::checkCCStart(context) && param.m_selectIds.size() != 0) {
        unsigned int handle = GfMenuObject::getAttachedObject(8);
        if (context != nullptr) {
            GfMenuObject::startCallContext(context, 8, handle);
        }
        ui::EventData event;
#line 2939
        OpenSelectMoneyParam* copy = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) OpenSelectMoneyParam();
        *copy = param;
        event.m_type = 0x21;
        event.m_paramPtr = copy;
        GfMenuObject::sendEvent(handle, event, 0.0f);
        ui::UIObjectAcc(handle).setSuspend(false);
    }
}

void GfMenuObjBalloon::openEventSelectExp(GfMenuCallContext* context, const OpenSelectExpParam& param) {
    if (GfMenuObjUtil::checkCCStart(context)) {
        if (param.m_values.size() == 0) {
            context->abort();
            return;
        }
        unsigned int handle = GfMenuObject::getAttachedObject(8);
        if (context != nullptr) {
            GfMenuObject::startCallContext(context, 8, handle);
        }
        ui::EventData event;
#line 2977
        OpenSelectExpParam* copy = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) OpenSelectExpParam();
        *copy = param;
        event.m_type = 0x21;
        event.m_paramPtr = copy;
        event.m_param2 = 1;
        GfMenuObject::sendEvent(handle, event, 0.0f);
        ui::UIObjectAcc(handle).setSuspend(false);
    }
}
}  // namespace gf

template bool mm::mtl::Delegate<bool(float)>::memberFuncInvoker<gf::GfMenuObjBalloon>(const mm::mtl::Delegate<bool(float)>*, float);

namespace gf {

}  // namespace gf
