#include "classes/gf/GfMenuObjMainMenu2.h"
#include "classes/gf/GfMenuObjMainMenu2BG.h"
#include "classes/gf/SelectionChecker.h"
#include "classes/gf/GfAllocator.h"
#include "classes/gf/GfDataBdat.h"
#include "classes/gf/GfMenuCharDataAdapter.h"
#include "classes/gf/GfMenuBladeList.h"
#include "classes/gf/GfMenuCallContext.h"
#include "classes/gf/GfMenuDriverList.h"
#include "classes/gf/GfMenuFullScreen.h"
#include "classes/gf/GfMenuManager.h"
#include "classes/gf/GfMenuObjMainMenu2/ChrChangeListener.h"
#include "classes/gf/GfMenuObjMainMenu2/CloseListener.h"
#include "classes/gf/GfMenuObjMainMenu2/ContentsListener.h"
#include "classes/gf/GfMenuObjMainMenu2/IndexListener.h"
#include "classes/gf/GfMenuObjMainMenu2/MainListener.h"
#include "classes/gf/GfMenuObjAnnounce.h"
#include "classes/gf/GfMenuObjGiftBox.h"
#include "classes/gf/GfMenuGameAdapter.h"
#include "classes/ui/UIEventManager.h"
#include "classes/ui/UICtrlCursorSelect.h"
#include "classes/ui/UISelectObjList.h"
#include "mm/Rect.h"
#include "mm/Pnt.h"
#include "classes/gf/GfMenuObjOperationInfo.h"
#include "classes/gf/GfMenuReference.h"
#include "classes/gf/GfMenuSoundManager.h"
#include "classes/ui/UIObjectAcc.h"
#include "gf/GfMenuObjUtil.h"
#include "gf/GfMenuTypes.h"
#include "gf/GfPartySelect.h"
#include "gf/GfDataDriver.h"
#include "gf/GfDataBlade.h"
#include "classes/gf/GfGameManager.h"
#include "classes/gf/GfMenuObjPopup.h"
#include "gf/GfMenuBdat.h"
#include "classes/gf/GfGameParty.h"
#include "classes/gf/DataParamAcc.h"
#include "mm/mtl/FixStr.h"
#include "plugin/Bdat.h"
#include "ui/UIStr.h"
#include "gf/GfDataUtil.h"
#include "gf/FileStaticVec3.h"   // Switch 2: these units construct its two constants

namespace gf {

unsigned int GfMenuObjMainMenu2::s_contentsCount;
int GfMenuObjMainMenu2::s_lastContentsIndex;
unsigned int GfMenuObjMainMenu2::s_openMenuID;
bool GfMenuObjMainMenu2::s_openDirect;
bool GfMenuObjMainMenu2::s_cancelEnable;
bool GfMenuObjMainMenu2::s_closeLock;
bool GfMenuObjMainMenu2::s_IraPartyFormDirect;
bool GfMenuObjMainMenu2::s_IraHitonowaDirect;
unsigned int GfMenuObjMainMenu2::s_IraSubIndexText;

GfMenuObjMainMenu2::GfMenuObjMainMenu2(unsigned int handle)
    : GfMenuObject(handle), m_cursor(nullptr), m_context(nullptr), pad_38(false), pad_39(false), m_contentsIndex(-1), pad_40(-1), m_menuId(0),
      m_driverList(nullptr), m_bladeList(nullptr), m_checker(nullptr), m_chrChangeTarget(0), pad_8C(false), m_seq(this),
      m_jobStarted(false) {
    m_driverList = GfMenuDriverList::create();
    m_bladeList = GfMenuBladeList::create();
    m_checker = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE_SW1(210), 8) SelectionChecker;
    if (GfDataUtil::isIra()) s_lastContentsIndex = 0;
    m_contentsIndex = s_lastContentsIndex;
    s_openMenuID = 0;
    s_IraPartyFormDirect = false;
    s_IraHitonowaDirect = false;
}

GfMenuObjMainMenu2::~GfMenuObjMainMenu2() {
    if (m_bladeList != nullptr) {
        m_bladeList->release();
        m_bladeList = nullptr;
    }
    if (m_driverList != nullptr) {
        m_driverList->release();
        m_driverList = nullptr;
    }
    if (m_cursor != nullptr) {
        m_cursor->release();
        m_cursor = nullptr;
    }
    if (m_context != nullptr) {
        m_context->release();
        m_context = nullptr;
    }
    if (m_checker != nullptr) {
        delete m_checker;
        m_checker = nullptr;
    }
    s_openMenuID = 0;
    s_IraHitonowaDirect = false;
}

void GfMenuObjMainMenu2::initialize() {
    ui::UIObjectAcc acc(m_handle);
    unsigned char* bdat = GfDataBdat::getFP(GfMenuObjUtil::isValidExpansion(3) ? BDAT_MNU_MainOrder_ira : BDAT_MNU_MainOrder);
    m_contentsIds.clear();
    for (unsigned int i = 0; i < (unsigned int)Bdat::getIdCount(bdat); i++) {
        if (GfMenuObjUtil::isValidExpansion(3)) {
            if (7 == Bdat::getIdTop(bdat) + i || Bdat::getIdTop(bdat) + i == 8) {
                continue;
            }
        } else {
            if (Bdat::getIdTop(bdat) + i == 8 && !GfMenuObjAnnounce::hasAnyDLC()) {
                continue;
            }
            if (Bdat::getIdTop(bdat) + i == 9 && GfMenuObjAnnounce::hasAnyDLC()) {
                continue;
            }
        }
        m_contentsIds.push_back(Bdat::getIdTop(bdat) + i);
    }
    s_contentsCount = m_contentsIds.size();
    unsigned int main = acc.searchChild("LAY_main");
#line 276
    MainListener* mainListener = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) MainListener(this);
    mainListener->addRef();
    ui::UIEventManager::get()->registObjectListener(main, mainListener);
    if (mainListener != nullptr) {
        mainListener->release();
    }
    GfMenuObject::attachExternalCall(0x5F, main);
    unsigned int contents = acc.searchChild("LAY_contents");
    ContentsListener* contentsListener =
#line 282
        new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) ContentsListener(this);
    contentsListener->addRef();
    ui::UIEventManager::get()->registObjectListener(contents, contentsListener);
    if (contentsListener != nullptr) {
        contentsListener->release();
    }
    unsigned int index = acc.searchChild("LAY_index");
#line 286
    IndexListener* indexListener = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) IndexListener(this);
    indexListener->addRef();
    ui::UIEventManager::get()->registObjectListener(index, indexListener);
    if (indexListener != nullptr) {
        indexListener->release();
    }
    unsigned int close = acc.searchChild("LAY_close");
#line 291
    CloseListener* closeListener = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) CloseListener(this);
    closeListener->addRef();
    ui::UIEventManager::get()->registObjectListener(close, closeListener);
    if (closeListener != nullptr) {
        closeListener->release();
    }
    unsigned int chrChange = acc.searchChild("LAY_chr_change");
    ChrChangeListener* chrListener =
#line 299
        new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) ChrChangeListener(this);
    chrListener->addRef();
    ui::UIEventManager::get()->registObjectListener(chrChange, chrListener);
    if (chrListener != nullptr) {
        chrListener->release();
    }
    m_context = GfMenuCallContext::create();
    acc.setDispChild(GfMenuManager::isClearCheck(), "IMG_clear_mark");
    s_openDirect = false;
    GfMenuObject::initialize();
}

void GfMenuObjMainMenu2::initChrChangeDr(ui::UIObjectAcc& acc, GfMenuDriverList* list) {
    ui::UIObjectAcc change(acc.searchChild("LAY_chr_change"));
    mm::mtl::FixStr<32> name;
    unsigned int count = change.countChild("LAY_chr_change_dr@%02d", 1);
    mm::mtl::FixedVector<unsigned short, 32> drivers;
    GfPartySelect::getDriverList(drivers, GfPartySelect::LIST_TYPE(0), 0);
    unsigned int party = drivers.size();
    for (unsigned int i = 0; i < count; i++) {
        name.format("IMG_chr_change_dr_icon@%02d", i + 1);
        GfMenuCharDataAdapter* adapter =
            GfMenuCharDataAdapter::createFromDriverList(change.searchChild(name.m_str), 3, list, i, false);
        if (adapter != nullptr) {
            name.format("LAY_chr_change_dr@%02d", i + 1);
            adapter->m_rowHandle = change.searchChild(name.m_str);
        }
        name.format("IMG_chr_change_no@%02d", i + 1);
        ui::UIObjectAcc number(change.searchChild(name.m_str));
        if (i < party) {
            number.setImageIndex(i);
            number.setDisp(true);
        } else {
            number.setDisp(false);
        }
    }
}

void GfMenuObjMainMenu2::initChrChangeBl(ui::UIObjectAcc& acc, GfMenuBladeList* list) {
    ui::UIObjectAcc change(acc.searchChild("LAY_chr_change"));
    mm::mtl::FixStr<32> name;
    unsigned int count = change.countChild("LAY_chr_change_bl@%02d", 1);
    for (unsigned int i = 0; i < count; i++) {
        name.format("IMG_chr_change_bl_icon@%02d", i + 1);
        GfMenuCharDataAdapter* adapter =
            GfMenuCharDataAdapter::createFromBladeList(change.searchChild(name.m_str), 3, list, i, false);
        if (adapter != nullptr) {
            name.format("LAY_chr_change_bl@%02d", i + 1);
            adapter->m_rowHandle = change.searchChild(name.m_str);
            adapter->fn_71003A4AD0(true);  // Switch 2
        }
    }
}

void GfMenuObjMainMenu2::finalize() {
    GfMenuSoundManager::fadeInFieldBgm(1.0f);
    GfMenuObject::finalize();
}

void GfMenuObjMainMenu2::update(const fw::UpdateInfo& info) {
    if (m_menuId != 0x28) {
        s_openMenuID = m_menuId;
    }
    m_seq.update(info);
    GfMenuObject::update(info);
}

// 1.0.0's moveMainMenu (0x7100485C14), inlined into the main listener in 1.0.0 and 3.0.1 alike: LAY_move placed for
// that direction (3-6) and a control that moves it by move_guide_line's height; the control's end event is the
// direction. 1.0.0's code never reads the bool.
inline int GfMenuObjMainMenu2::moveMainMenu(ui::UIObjectAcc& acc, unsigned int dir, bool) {
    ui::UIObjectAcc move(acc.searchChild("LAY_move"));
    GfMenuObjUtil::CtrlParam param;
    param.m_curve = 1;
    mm::Rect<short> rect;
    move.getLayoutRect("move_guide_line", rect);
    param.m_distance = rect.y;
    param.m_time = GfGameManager::isGameTypeIra() ? 0.35f : 0.16f;
    mm::Pnt<short> pos(0, 0);
    switch (dir) {
    case 3:
        move.setPos(pos);
        param.m_eventId = 3;
        param.m_methods = 0x20;
        break;
    case 4:
        pos.y = -param.m_distance;
        move.setPos(pos);
        param.m_eventId = 4;
        param.m_methods = 0x40;
        break;
    case 5:
        move.setPos(pos);
        param.m_eventId = 5;
        param.m_methods = 0;
        break;
    case 6:
        pos.y = -param.m_distance;
        move.setPos(pos);
        param.m_eventId = 6;
        param.m_methods = 0;
        break;
    }
    return GfMenuObjUtil::startCtrl(move.m_handle, param, nullptr);
}

void GfMenuObjMainMenu2::MainListener::reciveEvent(ui::EventData const& event, unsigned int handle) {
    ui::UIObjectAcc owner(m_owner->m_handle);
    ui::UIObjectAcc acc(handle);
    switch (event.m_type) {
    case 1:
        setupMainMenu(acc, m_owner->m_contentsIds);
        acc.setDisp(true);
        m_state = 1;
        GfMenuSoundManager::fadeFieldBgm(1.0f, 0.5f);
        GfMenuObjPopup::pausePickup();
        break;
    case 2:
        m_owner->m_seq.clear();
        m_owner->m_seq.addWait(16);
        m_owner->m_seq.addJob(&GfMenuObjMainMenu2::seqExecTerm);
        break;
    case 3: {
        int kind = event.m_param0;
        if (kind == 2) {
            sendEvent(handle, 0x107, 0);
        } else if (kind == 4) {
            GfMenuObjUtil::CtrlParam param;
            param.m_methods = 0;
            param.m_time = 0.1f;
            param.m_eventId = 7;
            GfMenuObject::hookCtrlEvent(handle, GfMenuObjUtil::startCtrl(acc.m_handle, param, nullptr));
        } else if (kind == 7) {
            GfMenuObject::enableInput(owner.searchChild("LAY_contents"));
            sendEvent(handle, 0x103, 1);
        }
        break;
    }
    case 0x21:
        acc.setDisp(true);
        break;
    case 0x22:
        GfMenuObject::hookCtrlEvent(handle, GfMenuObjUtil::setCommonFadeOut(handle, 2, 0));
        break;
    case 0x103: {
        int value = event.m_param0;
        ui::UIObjectAcc(acc.m_handle, "LAY_contents_input").setAlpha(value == 1 ? 1.0f : 0.5f);
        if (value == 1) {
            ui::UIObjectAcc(acc.m_handle, "LAY_contents_bg_sep").setAlpha(1.0f);
        } else {
            GfMenuObjUtil::CtrlParam param;
            param.m_methods = 4;
            param.m_alpha = 0.5f;
            param.m_time = 0.33f;
            GfMenuObjUtil::startCtrl(acc.m_handle, param, "LAY_contents_bg_sep");
        }
        if (m_owner->m_cursor != nullptr) {
            mm::mtl::FixStr<32> name;
            m_owner->m_cursor->setDisp(value == 1);
            int index = m_owner->m_cursor->m_list->getIndex(false);
            name.format("TXT_contents_item@%02d", index + 1);
            {
                ui::UIObjectAcc text(acc.m_handle, name.m_str);
                if (value == 1) {
                    GfMenuObjUtil::setColMulandAdd(text.m_handle, "txt_title_sel");
                } else {
                    GfMenuObjUtil::setColMulandAdd(text.m_handle, "txt_sys_disable");
                }
            }
            name.format("IMG_contents_item_bg@%02d", index + 1);
            {
                ui::UIObjectAcc bg(acc.m_handle, name.m_str);
                bg.startAnimation(value == 1 ? "loop" : "idol", false);
                if (value == 1) {
                    bg.setMulColor("white");
                    bg.setAddColor("black");
                } else {
                    bg.setMulColor("black");
                    bg.setAddColor("sys_disable");
                }
            }
            for (int i = 0; i < 8; i++) {
                if (i != m_owner->m_contentsIndex) {
                    name.format("TXT_contents_item@%02d", i + 1);
                    ui::UIObjectAcc text(acc.m_handle, name.m_str);
                    text.setDisp(value == 1);
                }
            }
        }
        break;
    }
    case 0x105: {
        GfMenuObject::hookCtrlEvent(handle, moveMainMenu(owner, 4, true));
        GfMenuObjOperationInfo::open(owner.searchChild("LAY_close"), owner.searchChild("LAY_contents"), 0, 0);
        setDispGold(true);
        if (GfMenuManager::hasGift()) {
            acc.setDispChild(GfMenuObjGiftBox::hasGetableGift(true), "LAY_gift_icon");
        }
        unsigned char* fp = GfDataBdat::getFP(GfMenuObjUtil::isValidExpansion(3) ? BDAT_MNU_MainOrder_ira : BDAT_MNU_MainOrder);
        GfMenuObjOperationInfo::setGuideText(
            (unsigned short)Bdat::getVal(fp, "guide", m_owner->m_contentsIds[m_owner->m_contentsIndex]), 0);
        fp = GfDataBdat::getFP(GfMenuObjUtil::isValidExpansion(3) ? BDAT_MNU_MainOrder_ira : BDAT_MNU_MainOrder);
        setSubIndexText((unsigned short)Bdat::getVal(fp, "subTitle", m_owner->m_contentsIds[m_owner->m_contentsIndex]));
        m_owner->m_menuId = 0;
        setCloseKeyEnable(true);
        break;
    }
    case 0x106: {
        bool enable = event.m_param0 == 1;
        GfMenuObject::setInputActionEnable(owner.searchChild("LAY_close"), 2, enable);
        break;
    }
    case 0x107:
        if (!GfMenuManager::isSwitchingFullScreen()) {
            GfMenuObject::closeFSLayer(owner.m_handle, true, true);
            GfMenuObjUtil::playSE(4);
        }
        break;
    case 0x108:
        if (!m_owner->pad_8C) {
            m_owner->m_menuId = event.m_param0;
        }
        break;
    case 0x10A: {
        ui::UIStr text;
        if (event.m_param0 == 0) {
            ui::UIStr empty(" ", false);
            text.copy(empty);
        } else {
            unsigned int name = (unsigned short)Bdat::getVal(GfDataBdat::getFP(BDAT_MNU_Msg_OperationGuide), "name", event.m_param0);
            ui::UIStr str(GfDataBdat::getFP(BDAT_menu_operation_guide), name);
            text.copy(str);
        }
        ui::UIObjectAcc guide(acc.searchChild("TXT_guide"));
        guide.setText(text);
        GfMenuObjUtil::CtrlParam param;
        param.m_methods = 0x10000000;
        param.m_motionLib = "cmn_fade_motion_lr";
        param.m_motion = "fade_in_l";
        param.m_setDefault = true;
        param.m_startFlags = 8;
        param.m_time = 0.2f;
        GfMenuObjUtil::startCtrl(guide.m_handle, param, nullptr);
        break;
    }
    case 0x10B:
        if (m_state != event.m_param0) {
            if (event.m_param0 == 1) {
                GfMenuObjUtil::setCommonFadeIn(acc.m_handle, 0, 0);
            } else {
                GfMenuObjUtil::setCommonFadeOut(acc.m_handle, 0, 0);
            }
            m_state = event.m_param0;
        }
        break;
    case 0x10E:
        m_owner->m_jobStarted = true;
        break;
    default:
        UIObjectListener::reciveEvent(event, handle);
        break;
    }
}

void GfMenuObjMainMenu2::setupMainMenu(ui::UIObjectAcc& acc, const mm::mtl::FixedVector<unsigned int, 8>& ids) {
    mm::mtl::FixStr<32> name;
    mm::mtl::FixStr<32> layout;
    for (unsigned int i = 0; i < s_contentsCount; i++) {
        unsigned int no = i + 1;
        name.format("TXT_contents_item@%02d", no);
        unsigned int item = acc.searchChild(name.m_str);
        if (item == 0) {
            continue;
        }
        setContentsText(item, ids[i] - 1);
        if (GfMenuObjUtil::isValidExpansion(3)) {
            if (ids.size() == 7) {
                name.format("IMG_contents_item_bg@%02d", no);
                layout.format("mnu075_menu_anim_%02d", no);
                acc.setLayout(acc.searchChild(name.m_str), layout.m_str);
                name.format("TXT_contents_item@%02d", no);
                layout.format("text%02d", no);
                acc.setLayout(acc.searchChild(name.m_str), layout.m_str);
                name.format("LAY_contents_item@%02d", no);
                acc.setDispChild(true, name.m_str);
            }
        } else {
            if (ids.size() == 8) {
                name.format("IMG_contents_item_bg@%02d", no);
                layout.format("mnu075_menu_anim_pres%02d", no);
                acc.setLayout(acc.searchChild(name.m_str), layout.m_str);
                name.format("TXT_contents_item@%02d", no);
                layout.format("text_pres%02d", no);
                acc.setLayout(acc.searchChild(name.m_str), layout.m_str);
                name.format("LAY_contents_item@%02d", no);
                acc.setDispChild(true, name.m_str);
            }
        }
        GfMenuObjUtil::setColMulandAdd(item, "txt_main_title");
    }
    GfMenuGameAdapter::create(acc.searchChild("TXT_info_time"), 0, true);
    GfMenuGameAdapter::create(acc.searchChild("TXT_info_money"), 1, true);
    if (GfMenuManager::hasGift()) {
        acc.setDispChild(GfMenuObjGiftBox::hasGetableGift(true), "LAY_gift_icon");
    }
    ui::UIObjectAcc bg(acc.searchChild("IMG_contents_bg"));
    bg.startAnimation("loop", false);
}

bool GfMenuObjMainMenu2::seqExecTerm(float deltaTime) {
    ui::UIObjectAcc acc(m_handle);
    ui::UIObjectAcc main(acc.searchChild("LAY_main"));
    if (GfMenuObjUtil::isValidExpansion(3)) {
        if (m_jobStarted) {
            m_jobStarted = false;
        } else if (!GfGameManager::isEvent(false) && !GfGameManager::isTalking()) {
            if (!s_IraPartyFormDirect ||
                (GfDataUtil::getScenarioFlag() != 0x2B38 && GfDataUtil::getScenarioFlag() != 0x2B74)) {
                GfMenuObjPopup::continuePickup(0x14);
            }
        }
        GfMenuReference::setIraFlag(6, false);
    } else {
        if (m_jobStarted) {
            m_jobStarted = false;
        } else {
            GfMenuObjPopup::continuePickup(0x14);
        }
    }
    main.setTerm();
    return true;
}

void GfMenuObjMainMenu2::setDispGold(bool disp) {
    unsigned int handle = GfMenuObject::getAttachedObject(0x5F);
    if (ui::UIObjectAcc(handle).m_object != nullptr) {
        if (!ui::UIObjectAcc(handle).isTerm()) {
            GfMenuObjUtil::setChildDisp(handle, "LAY_info_money", disp);
            GfMenuObjUtil::setChildDisp(handle, "LAY_info_time", disp);
            GfMenuObjUtil::setChildDisp(handle, "LAY_clear_mark", disp);
        }
    }
}

void GfMenuObjMainMenu2::ContentsListener::reciveEvent(ui::EventData const& event, unsigned int handle) {
    ui::UIObjectAcc acc(handle);
    ui::UIObjectAcc owner(m_owner->m_handle);
    switch (event.m_type) {
    case 2:
        GfMenuObject::termCallContext(handle);
        GfMenuObject::setInputSelectionChecker(handle, nullptr);
        acc.setTerm();
        break;
    case 8:
        if (event.m_param1 == 1) {
            int index = m_owner->m_contentsIndex;
            unsigned char* fp = GfDataBdat::getFP(GfMenuObjUtil::isValidExpansion(3) ? BDAT_MNU_MainOrder_ira : BDAT_MNU_MainOrder);
            if (index < (int)m_owner->m_contentsIds.size()) {
                unsigned int id = m_owner->m_contentsIds[index];
                if (id == 2 && GfMenuObjUtil::isValidExpansion(1) && GfMenuObjUtil::isInChallengeBattleMap()) {
                    GfMenuManager::openCommonWindow(0x11D);
                    break;
                }
                if (GfMenuObjUtil::getMenuCondition((unsigned short)Bdat::getVal(fp, "useCond", id))) {
                    m_owner->m_menuId = (unsigned short)Bdat::getVal(fp, "layer", id);
                    GfMenuObject::changeFSSubLayer(owner.m_handle, 1, m_owner->m_menuId, false);
                    moveMainMenu(owner, 3, true);
                    sendEvent(owner.searchChild("LAY_main"), 0x103, 0);
                    GfMenuObject::disableInput(handle);
                    cancelEnableMainMenu(false);
                    GfMenuObjOperationInfo::remove(handle, 0, 0, 0);
                    GfMenuObjUtil::playSECommonDecide();
                }
            }
            setDispGold(false);
        } else if (event.m_param1 == 10) {
            GfMenuObject::sendOpenEvent(acc.searchSibiling("LAY_chr_change"), 0, 0.0f);
        }
        break;
    case 1: {
        m_owner->pad_38 = false;
        m_owner->pad_39 = false;
        if (GfMenuObjUtil::isValidExpansion(3)) {
            ui::UIObjectAcc parent(acc.getParentHandle());
            parent.setAlpha(1.0f);
        }
        GfMenuObjUtil::CursorParam cursor;
        cursor.m_parent = ui::UIObjectAcc(handle).getParentHandle();
        cursor.m_cursor = acc.searchChild("IMG_contents_cursor_base");
        cursor.m_type = 0;
        cursor.m_setting.m_dockType = 0;
        cursor.m_setting.m_outer = false;
        cursor.m_pickup = "LAY_contents_item@%02d";
        m_owner->m_cursor = GfMenuObjUtil::createCursor(cursor);
        m_owner->m_cursor->open(0);
        GfMenuObjUtil::createSyncPlugin(acc.searchChild("IMG_contents_cursor"), cursor.m_cursor, 0x32);
        m_owner->pad_8C = false;
        int index = 0;
        {
            GfMenuTypes::Param layer;
            if (GfMenuObject::getFSLayerParam(m_owner->m_fsLayer, layer)) {
                index = layer.m_menuId;
                m_owner->pad_8C = true;
                GfMenuObject::removeFSLayerParam(m_owner->m_fsLayer);
            }
        }
        sendEvent(owner.searchChild("LAY_close"), 0x21, 0);
        if (m_owner->pad_8C) {
            setCloseKeyEnable(false);
        }
        GfMenuObject::setupInputSelection(handle, index, s_contentsCount);
        GfMenuObject::enableInput(handle);
        sendEvent(owner.searchChild("LAY_index"), 0x101, index);
        GfMenuObject::startCallContext(m_owner->m_context, 0x5F, handle);
        GfMenuObject::setCallContextEventHandler(m_owner->m_context, handle);
        GfMenuObject::registFSLayerObject(9, handle);
        GfMenuObject::setInputSelectionChecker(handle, m_owner->m_checker);
        m_owner->m_contentsIndex = -1;
        m_owner->pad_40 = -1;
        m_owner->m_menuId = 0;
        unsigned char* fp = GfDataBdat::getFP(GfMenuObjUtil::isValidExpansion(3) ? BDAT_MNU_MainOrder_ira : BDAT_MNU_MainOrder);
        GfMenuObjOperationInfo::setGuideText(
            (unsigned short)Bdat::getVal(fp, "guide", m_owner->m_contentsIds[index]), 0);
        if (!m_owner->pad_8C) {
            GfMenuObjOperationInfo::open(owner.searchChild("LAY_close"), handle, 0, 0);
            moveMainMenu(owner, 5, true);
        } else {
            if (!GfMenuObjUtil::isValidExpansion(3)) {
                GfMenuObjOperationInfo::open(0, 0, 0, 0);
                GfMenuObject::setInputActionEnable(owner.searchChild("LAY_close"), 2, false);
            } else {
                GfMenuObjOperationInfo::open(owner.searchChild("LAY_close"), 0, 0, 0);
                GfMenuObjOperationInfo::setActionEnable(owner.searchChild("LAY_close"), 2, false);
            }
            moveMainMenu(owner, 6, true);
            setDispGold(false);
            unsigned int id = m_owner->m_contentsIds[index];
            unsigned char* bdat = GfDataBdat::getFP(GfMenuObjUtil::isValidExpansion(3) ? BDAT_MNU_MainOrder_ira : BDAT_MNU_MainOrder);
            if (GfMenuObjUtil::getMenuCondition((unsigned short)Bdat::getVal(bdat, "useCond", id))) {
                bool layer3 = GfMenuObjUtil::isValidExpansion(3);
                if (layer3 && id == 1) {
                    m_owner->m_menuId = 0x28;
                    s_IraPartyFormDirect = true;
                } else {
                    m_owner->m_menuId = (unsigned short)Bdat::getVal(bdat, "layer", id);
                }
                GfMenuObject::changeFSSubLayer(owner.m_handle, 1, m_owner->m_menuId, false);
                sendEvent(owner.searchChild("LAY_main"), 0x103, 0);
                GfMenuObject::disableInput(handle);
                GfMenuObjOperationInfo::remove(handle, 0, 0, 0);
                s_openDirect = true;
                if (GfMenuObjUtil::isValidExpansion(3) && m_owner->m_menuId == 0x12F) {
                    ui::UIObjectAcc parent(acc.getParentHandle());
                    parent.setAlpha(0.0f);
                    s_IraHitonowaDirect = true;
                }
            }
        }
        break;
    }
    case 6: {
        int index = event.m_param0;
        int prev = event.m_param1;
        m_owner->m_cursor->inputChange(index);
        GfMenuObjUtil::playAnime(acc.m_handle, "IMG_contents_cursor", "loop");
        sendEvent(owner.searchChild("LAY_index"), 0x101, index);
        const GfMenuObjUtil::ParamMenu* menu = GfMenuObjUtil::getParamMenu();
        if (m_owner->pad_38) {
            GfMenuObjMainMenu2BG::OpenMainMenuBg bg;
            bg.m_move = index;
            bg.m_count = s_contentsCount;
            bg.m_time = menu != nullptr ? menu->m_mainMenuBgTime : 0.0f;
            GfMenuObjMainMenu2BG::move(m_owner->m_context, handle, bg);
            mm::mtl::FixStr<32> name;
            if (index > prev) {
                if (index == s_contentsCount - 1 && prev == 0) {
                    name = "IMG_contents_input_l";
                } else {
                    name = "IMG_contents_input_r";
                }
            } else if (index == 0 && prev == s_contentsCount - 1) {
                name = "IMG_contents_input_r";
            } else {
                name = "IMG_contents_input_l";
            }
            ui::UIObjectAcc inputAcc(acc.searchChild(name.m_str));
            inputAcc.setAddColor("black");
            GfMenuObjUtil::CtrlParam param;
            param.m_methods = 0x40000000;
            param.m_curve = 3;
            param.m_time = 0.2f;
            param.m_bright = 1.0f;
            GfMenuObjUtil::startCtrl(inputAcc.m_handle, param, nullptr);
        }
        mm::mtl::FixStr<32> name;
        if (prev != -1) {
            name.format("TXT_contents_item@%02d", prev + 1);
            GfMenuObjUtil::setColMulandAdd(acc.searchChild(name.m_str), "txt_main_title");
            GfMenuObjUtil::playSE(5);
        }
        name.format("TXT_contents_item@%02d", index + 1);
        GfMenuObjUtil::setColMulandAdd(acc.searchChild(name.m_str), "txt_main_select");
        name.format("IMG_contents_item_bg@%02d", prev + 1);
        GfMenuObjUtil::playAnime(acc.m_handle, name.m_str, "idol");
        name.format("IMG_contents_item_bg@%02d", index + 1);
        GfMenuObjUtil::playAnime(acc.m_handle, name.m_str, "loop");
        m_owner->m_contentsIndex = index;
        m_owner->pad_40 = prev;
        m_owner->m_menuId = 0;
        unsigned char* fp = GfDataBdat::getFP(GfMenuObjUtil::isValidExpansion(3) ? BDAT_MNU_MainOrder_ira : BDAT_MNU_MainOrder);
        GfMenuObjOperationInfo::setGuideText(
            (unsigned short)Bdat::getVal(fp, "guide", m_owner->m_contentsIds[index]), 0);
        m_owner->pad_38 = true;
        m_owner->pad_39 = false;
        break;
    }
    case 0x41:
    case 0x43:
        break;
    default:
        UIObjectListener::reciveEvent(event, handle);
        break;
    }
}

void GfMenuObjMainMenu2::setCloseKeyEnable(bool enable) {
    if (!(GfMenuObjUtil::isValidExpansion(3) && s_closeLock)) {
        ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(0x5F));
        if (acc.m_object != nullptr) {
            GfMenuObject::setInputActionEnable(acc.searchChild("LAY_close"), 3, enable);
        }
    }
}

void GfMenuObjMainMenu2::setSystemKeyEnable(bool enable) {
    ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(0x5F));
    if (acc.m_object != nullptr) {
        ui::EventData event;
        event.m_type = 0x106;
        event.m_param0 = enable;
        ui::UIManager::sys()->requestObjectEvent(acc.m_handle, event, 0.0f);
        s_cancelEnable = enable;
    }
}

void GfMenuObjMainMenu2::IndexListener::reciveEvent(const ui::EventData& event, unsigned int handle) {
    ui::UIObjectAcc acc(handle);
    if (event.m_type == 1) {
        acc.searchChild("TXT_index");
        GfMenuObjUtil::setChildDisp(acc.m_handle, "LAY_index", false);
        acc.searchChild("TXT_index_shadow");
        GfMenuObjUtil::setChildDisp(acc.m_handle, "LAY_index", false);
        ui::UIObjectAcc icon(acc.searchChild("IMG_index_icon"));
        icon.setImageIndex(0);
        acc.setDisp(true);
    } else if (event.m_type == 0x102) {
        unsigned int index = event.m_param0;
        ui::UIObjectAcc title(acc.searchChild("LAY_title"));
        if (index != 0) {
            setContentsSubText(acc.searchChild("TXT_index"), index, acc.m_handle);
            setContentsSubText(acc.searchChild("TXT_index_shadow"), index, acc.m_handle);
            GfMenuObjUtil::CtrlParam param;
            param.m_methods = 1;
            param.m_curve = 1;
            param.m_time = 0.3f;
            GfMenuObjUtil::startCtrl(title.m_handle, param, nullptr);
            title.setDisp(true);
        } else {
            title.setDisp(false);
        }
        if (GfMenuObjUtil::isValidExpansion(3)) {
            s_IraSubIndexText = index;
        }
    } else if (event.m_type == 0x101) {
        int index = event.m_param0;
        unsigned char* fp = GfDataBdat::getFP(GfMenuObjUtil::isValidExpansion(3) ? BDAT_MNU_MainOrder_ira : BDAT_MNU_MainOrder);
        unsigned int id = m_owner->m_contentsIds[index];
        unsigned int text = (unsigned short)Bdat::getVal(fp, "subTitle", id);
        if (handle != 0) {
            ui::EventData sub;
            sub.m_type = 0x102;
            sub.m_param0 = text;
            ui::UIManager::sys()->requestObjectEvent(handle, sub, 0.0f);
        }
        unsigned int image = (unsigned short)Bdat::getVal(fp, "titleIcon", id);
        ui::UIObjectAcc icon(acc.searchChild("IMG_index_icon"));
        icon.setImageIndex(image);
    } else {
        UIObjectListener::reciveEvent(event, handle);
    }
}

void GfMenuObjMainMenu2::setContentsSubText(unsigned int handle, unsigned int index, unsigned int owner) {
    bool disp = false;
    if (index != 0) {
        ui::UIObjectAcc acc(handle);
        unsigned int name = (unsigned short)Bdat::getVal(GfDataBdat::getFP(BDAT_MNU_Msg_SubContents), "name", index);
        acc.setText(ui::UIStr(GfDataBdat::getFP(BDAT_menu_sub_contents_ms), name));
        disp = true;
    }
    GfMenuObjUtil::setChildDisp(owner, "LAY_index", disp);
}

void GfMenuObjMainMenu2::closeCharChange() {
    ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(0x5F));
    if (acc.m_object != nullptr) {
        ui::UIObjectAcc change(acc.searchChild("LAY_chr_change"));
        ui::EventData event;
        event.m_type = 0x22;
        ui::UIManager::sys()->requestObjectEvent(change.m_handle, event, 0.0f);
    }
}

void GfMenuObjMainMenu2::refreshCharChangeDr(ui::UIObjectAcc& acc, GfMenuDriverList* list) {
    ui::UIObjectAcc change(acc.m_handle, "LAY_chr_change_dr");
    mm::mtl::FixStr<32> name;
    unsigned int party;
    {
        mm::mtl::FixedVector<unsigned short, 32> drivers;
        GfPartySelect::getDriverList(drivers, GfPartySelect::LIST_TYPE(0), 0);
        party = drivers.size();
    }
    for (unsigned int i = 0; i < list->getSize(); i++) {
        name.format("IMG_chr_change_dr_cursor@%02d", i + 1);
        ui::UIObjectAcc cursor(change.m_handle, name.m_str);
        name.format("IMG_chr_change_no@%02d", i + 1);
        ui::UIObjectAcc number(change.m_handle, name.m_str);
        if (i < party) {
            if (GfMenuObjUtil::isValidExpansion(3)) {
                unsigned int driver = list->getContents(i).m_driver;
                if (GfDataDriver::isActivateUnuse(driver)) {
                    number.setImageIndex(i);
                } else {
                    number.setImageIndex(GfGameParty::getPartyId(3, driver));
                }
            } else {
                number.setImageIndex(i);
            }
            number.setDisp(true);
        } else {
            number.setDisp(false);
        }
        if (i == list->getIndex(false)) {
            cursor.setDisp(true);
            cursor.startAnimation("loop", false);
        } else {
            cursor.stopAnimation();
            cursor.setDisp(false);
        }
    }
}

void GfMenuObjMainMenu2::refreshCharChangeBl(ui::UIObjectAcc& acc, GfMenuBladeList* list) {
    ui::UIObjectAcc change(acc.m_handle, "LAY_chr_change_bl");
    mm::mtl::FixStr<32> name;
    for (unsigned int i = 0; i < list->getPageSize(); i++) {
        name.format("IMG_chr_change_bl_cursor@%02d", i + 1);
        ui::UIObjectAcc cursor(change.m_handle, name.m_str);
        if (i == list->getIndex(true)) {
            cursor.setDisp(true);
            cursor.startAnimation("loop", false);
        } else {
            cursor.stopAnimation();
            cursor.setDisp(false);
        }
    }
    ui::UIObjectAcc left(change.m_handle, "IMG_chr_change_bl_icon_l");
    left.setDisp(false);
    unsigned int first = list->getPageIndex(0);
    if (first != 0) {
        DataParamAcc blade(4, list->getContents(first - 1).m_blade, GimmickType(0));
        int icon = GfMenuObjUtil::getFaceIconID(blade);
        if (icon != 0) {
            left.setImageIndex(GfMenuBdat::getIconImageIndex(icon));
            left.setDisp(true);
        }
    }
    ui::UIObjectAcc right(change.m_handle, "IMG_chr_change_bl_icon_r");
    right.setDisp(false);
    unsigned int count = list->getPageSize();
    if (count != 0) {
        unsigned int last = list->getPageIndex(count - 1);
        if (last < list->getSize() - 1U) {
            DataParamAcc blade(4, list->getContents(last + 1).m_blade, GimmickType(0));
            int icon = GfMenuObjUtil::getFaceIconID(blade);
            if (icon != 0) {
                right.setImageIndex(GfMenuBdat::getIconImageIndex(icon));
                right.setDisp(true);
            }
        }
    }
}

void GfMenuObjMainMenu2::openChrChange2Sub(ui::UIObjectAcc& acc, ChrChangeParam& param) {
    mm::Rect<short> icon1;
    acc.getLayoutRect("chr_icon_1", icon1);
    mm::Rect<short> icon2;
    acc.getLayoutRect("chr_icon_2", icon2);
    if (param.m_listKind == 0) {
        unsigned int count = param.m_driverList->getSize();
        GfMenuObjUtil::placeObjectHLeft(acc.m_handle, "LAY_chr_change_dr@%02d", count,
                                        mm::Pnt<short>(icon1.x + icon1.w / 2, icon1.y + icon1.h / 2),
                                        icon2.x - icon1.x);
    } else {
        unsigned int count = param.m_bladeList->getSize();
        if (count > 5) {
            count = 5;
        }
        GfMenuObjUtil::placeObjectHLeft(acc.m_handle, "LAY_chr_change_bl@%02d", count,
                                        mm::Pnt<short>(icon1.x + icon1.w / 2, icon1.y + icon1.h / 2),
                                        icon2.x - icon1.x);
    }
}

void GfMenuObjMainMenu2::inputChrChangeSub(ui::UIObjectAcc& acc, ChrChangeParam& param, int index) {
    switch (param.m_listKind) {
    case 1:
    case 2: {
        if (index == -1) {
            return;
        }
        param.m_bladeList->setIndex(index);
        refreshCharChangeBl(acc, param.m_bladeList);
        if (GfMenuReference::getReferenceBladeID(0) ==
            param.m_bladeList->getContents(param.m_bladeList->getIndex(false)).m_blade) {
            return;
        }
        ui::EventData event;
        event.m_type = 0x140;
        event.m_param0 = param.m_bladeList->getContents(param.m_bladeList->getIndex(false)).m_blade;
        event.m_param1 = index;
        GfMenuObject::sendEvent(param.m_target, event, 0.0f);
        break;
    }
    case 0: {
        if (index == -1) {
            return;
        }
        param.m_driverList->setIndex(index);
        refreshCharChangeDr(acc, param.m_driverList);
        if (GfMenuReference::getReferenceDriverID(0) ==
            param.m_driverList->getContents(param.m_driverList->getIndex(false)).m_driver) {
            return;
        }
        ui::EventData event;
        event.m_type = 0x140;
        event.m_param0 = param.m_driverList->getContents(param.m_driverList->getIndex(false)).m_driver;
        event.m_param1 = index;
        GfMenuObject::sendEvent(param.m_target, event, 0.0f);
        break;
    }
    }
}

void GfMenuObjMainMenu2::closeChrChangeSub(ui::UIObjectAcc& acc, ChrChangeParam& param) {
    unsigned int list;
    if (param.m_listKind == 0) {
        list = acc.searchChild("LAY_chr_change_dr");
    } else {
        list = acc.searchChild("LAY_chr_change_bl");
    }
    GfMenuObjUtil::CtrlParam ctrl;
    ctrl.m_methods = 0x10000000;
    ctrl.m_motionLib = "cmn_fade_motion_lr";
    ctrl.m_motion = "fade_out_r";
    ctrl.m_setDefault = true;
    ctrl.m_startFlags = 10;
    ctrl.m_eventId = 2;
    int slot = GfMenuObjUtil::startCtrl(list, ctrl, nullptr);
    GfMenuObjUtil::startCtrl(acc.searchChild("LAY_chr_change_input"), ctrl, nullptr);
    ctrl = GfMenuObjUtil::CtrlParam();
    ctrl.m_methods = 2;
    ctrl.m_time = 0.2f;
    GfMenuObjUtil::startCtrl(acc.searchChild("IMG_chr_change_base"), ctrl, nullptr);
    GfMenuObject::hookCtrlEvent(acc.m_handle, slot);
    GfMenuObject::disableInput(acc.m_handle);
}

bool GfMenuObjMainMenu2::isOpenCharMenu() {
    if (GfMenuObjUtil::isValidExpansion(3) && s_IraPartyFormDirect) {
        return true;
    }
    return s_openMenuID == 0x27 || s_openMenuID == 0x12D;
}

bool GfMenuObjMainMenu2::isOpenHitonowaDirect() {
    return GfMenuObjUtil::isValidExpansion(3) && s_IraHitonowaDirect;
}

bool GfMenuObjMainMenu2::isOpenDirect() {
    return s_openDirect;
}

unsigned int GfMenuObjMainMenu2::getSubIndexTextID() {
    return GfMenuObjUtil::isValidExpansion(3) ? s_IraSubIndexText : 0;
}

// the main menu's contents layout gets event 0x10F (GfMenuObjExTips's body listener calls it)
void GfMenuObjMainMenu2::openMainMenu() {
    ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(0x5F), "LAY_contents");
    if (acc.m_object != nullptr) {
        ui::EventData event;
        event.m_type = 0x10F;
        ui::UIManager::get()->requestObjectEvent(acc.m_handle, event, 0.0f);
    }
}

void GfMenuObjMainMenu2::ChrChangeListener::reciveEvent(ui::EventData const& event, unsigned int handle) {
    ui::UIObjectAcc owner(m_owner->m_handle);
    ui::UIObjectAcc acc(handle);
    switch (event.m_type) {
    case 1:
        initChrChangeDr(owner, m_owner->m_driverList);
        initChrChangeBl(owner, m_owner->m_bladeList);
        acc.setDisp(false);
        GfMenuObject::disableInput(acc.m_handle);
        m_chr.m_state = 0;
        m_chr.m_listKind = -1;
        m_chr.m_subHandle = 0;
        break;
    case 3:
        switch (event.m_param0) {
        case 0:
            return;
        case 1:
            if (m_chr.m_listKind == 1 || m_chr.m_listKind == 2) {
                GfMenuObject::resetInputSelection(acc.m_handle);
                GfMenuObject::setupInputSelectionFromList(acc.m_handle, *m_owner->m_bladeList);
            } else if (m_chr.m_listKind == 0) {
                GfMenuObject::resetInputSelection(acc.m_handle);
                GfMenuObject::setupInputSelectionFromList(acc.m_handle, *m_owner->m_driverList);
            }
            if (m_owner->m_chrChangeTarget != 0) {
                GfMenuObject::enableInput(acc.m_handle);
            } else {
                GfMenuObject::disableInput(acc.m_handle);
            }
            break;
        case 2:
            GfMenuObject::termCallContext(acc.m_handle);
            acc.setDisp(false);
            break;
        case 3:
            sendEvent(handle, 0x10C, 0);
            break;
        }
        UIObjectListener::reciveEvent(event, handle);
        break;
    case 6: {
        int index = event.m_param0;
        int prev = event.m_param1;
        ChrChangeParam param;
        param.m_listKind = m_chr.m_listKind;
        param.m_target = m_owner->m_chrChangeTarget;
        param.m_driverList = m_owner->m_driverList;
        param.m_bladeList = m_owner->m_bladeList;
        inputChrChangeSub(acc, param, index);
        if (prev != -1 && index != prev) {
            GfMenuObjUtil::playSECommonTab();
        }
        break;
    }
    case 0x21: {
        int kind = event.m_param0;
        int mode = event.m_param2;
        m_owner->m_chrChangeTarget = event.m_param1;
        ChrChangeParam param;
        if (kind == 3) {
            kind = 0;
            param.pad_2C = false;
        }
        param.m_listKind = kind;
        param.pad_04 = mode == 1;
        param.m_prevKind = m_chr.m_listKind;
        param.m_isOpen = m_chr.m_state == 1;
        param.m_target = m_owner->m_chrChangeTarget;
        param.m_driverList = m_owner->m_driverList;
        param.m_bladeList = m_owner->m_bladeList;
        param.m_driverId = GfMenuReference::getReferenceDriverID(0);
        param.m_subHandle = m_chr.m_subHandle;
        unsigned int sub = 0;
        if (openChrChangeSub(acc, param, sub)) {
            m_chr.m_state = 1;
            m_chr.m_listKind = kind;
            m_chr.m_subHandle = sub;
        }
        break;
    }
    case 0x22: {
        ChrChangeParam param;
        param.m_listKind = m_chr.m_listKind;
        closeChrChangeSub(acc, param);
        m_chr.m_state = 0;
        break;
    }
    case 0x109:
        m_owner->m_chrChangeTarget = 0;
        break;
    case 0x10C: {
        ChrChangeParam param;
        param.m_listKind = m_chr.m_listKind;
        param.m_driverList = m_owner->m_driverList;
        param.m_bladeList = m_owner->m_bladeList;
        openChrChange2Sub(acc, param);
        break;
    }
    default:
        UIObjectListener::reciveEvent(event, handle);
        break;
    }
}

namespace {
// Inferred name, not the original's: 3.0.1 and 1.0.0 both inline it into CloseListener::reciveEvent (no symbol);
// the frame shows an inlined helper (its event sits above the listener's own UI accessors). What it does: sends an
// event of that type to the main menu object attached at 0x5F, when there is one (as setSubLayer, setGuideText and
// execMapJump do with theirs).
inline void sendMainMenuEvent(unsigned short type) {
    ui::UIObjectAcc main(GfMenuObject::getAttachedObject(0x5F));
    if (main.m_object != nullptr) {
        ui::EventData event;
        event.m_type = type;
        ui::UIManager::sys()->requestObjectEvent(main.m_handle, event, 0.0f);
    }
}
}  // namespace

void GfMenuObjMainMenu2::CloseListener::reciveEvent(const ui::EventData& event, unsigned int handle) {
    ui::UIObjectAcc owner(m_owner->m_handle);
    ui::UIObjectAcc acc(handle);
    switch (event.m_type) {
    case 1:
        GfMenuObject::disableInput(handle);
        s_cancelEnable = false;
        s_closeLock = false;
        break;
    case 8:
        switch (event.m_param1) {
        case 2:
            if (!s_cancelEnable || GfMenuManager::isSwitchingFullScreen()) {
                break;
            }
            if (m_owner->m_menuId != 0) {
                GfMenuObject::returnFSSubLayer(handle, 1);
                sendMainMenuEvent(0x105);
                GfMenuObjUtil::playSECommonCancel();
                break;
            }
            sendEvent(owner.searchChild("LAY_main"), 0x107, 0);
            GfMenuObject::disableInput(handle);
            break;
        case 3:
            if (GfMenuManager::isSwitchingFullScreen()) {
                break;
            }
            sendEvent(owner.searchChild("LAY_main"), 0x107, 0);
            GfMenuObject::disableInput(handle);
            break;
        }
        break;
    case 0x21:
        GfMenuObject::enableInput(handle);
        s_cancelEnable = true;
        break;
    case 0x10D:
        GfMenuObjOperationInfo::open(handle, 0, 0, 0);
        break;
    default:
        UIObjectListener::reciveEvent(event, handle);
        break;
    }
}

void GfMenuObjMainMenu2::getContentsText(unsigned int index, unsigned char*& bdat, unsigned int& text) {
    unsigned char* menu = GfDataBdat::getFP(GfMenuObjUtil::isValidExpansion(3) ? BDAT_MNU_MainOrder_ira : BDAT_MNU_MainOrder);
    int top = Bdat::getIdTop(menu);
    if (GfMenuObjUtil::getMenuCondition((unsigned short)Bdat::getVal(menu, "useCond", top + index))) {
        bdat = GfDataBdat::getFP(BDAT_menu_main_contents_ms);
        text = (unsigned short)Bdat::getVal(menu, "title", top + index);
    } else {
        bdat = GfDataBdat::getFP(BDAT_menu_ms);
        text = 0x67E;  // Switch 2's menu_ms has two more texts before it (the original's mov #0x67e)
    }
}

void GfMenuObjMainMenu2::setSubIndexText(unsigned int text) {
    unsigned int handle = GfMenuObject::getAttachedObject(0x5F);
    if (ui::UIObjectAcc(handle).m_object != nullptr) {
        if (!ui::UIObjectAcc(handle).isTerm()) {
            ui::EventData event;
            event.m_type = 0x102;
            event.m_param0 = text;
            ui::UIObjectAcc acc(handle);
            ui::UIManager::sys()->requestObjectEvent(acc.searchChild("LAY_index"), event, 0.0f);
        }
    }
}

void GfMenuObjMainMenu2::cancelEnableMainMenu(bool enable) {
    ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(0x5F));
    if (acc.m_object != nullptr) {
        ui::EventData event;
        event.m_type = 0x106;
        event.m_param0 = enable;
        ui::UIManager::sys()->requestObjectEvent(acc.m_handle, event, 0.0f);
        s_cancelEnable = enable;
    }
}

void GfMenuObjMainMenu2::lockCloseKey(bool lock) {
    if (GfMenuObjUtil::isValidExpansion(3) && s_closeLock != lock) {
        if (lock) {
            setCloseKeyEnable(false);
        }
        s_closeLock = lock;
    }
}

void GfMenuObjMainMenu2::openCharChange(unsigned int handle, unsigned int kind, bool flag) {
    ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(0x5F));
    if (acc.m_object != nullptr) {
        ui::UIObjectAcc change(acc.searchChild("LAY_chr_change"));
        ui::EventData event;
        event.m_type = 0x21;
        event.m_param0 = kind;
        event.m_param1 = handle;
        event.m_param2 = flag;
        ui::UIManager::sys()->requestObjectEvent(change.m_handle, event, 0.0f);
    }
}

void GfMenuObjMainMenu2::disableCharChange() {
    ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(0x5F));
    if (acc.m_object != nullptr) {
        ui::UIObjectAcc change(acc.searchChild("LAY_chr_change"));
        ui::EventData event;
        event.m_type = 0x109;
        ui::UIManager::sys()->requestObjectEvent(change.m_handle, event, 0.0f);
        GfMenuObject::disableInput(change.m_handle);
    }
}

void GfMenuObjMainMenu2::registOpenParam(const OpenParam& param) {
    GfMenuTypes::Param layer;
    layer.m_menuId = param.m_page;
    GfMenuFullScreen::registLayerParam(GfMenuFullScreen::getScreenLayerID(1), layer);
}

void GfMenuObjMainMenu2::setSubLayer(unsigned int layer) {
    ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(0x5F));
    if (acc.m_object != nullptr) {
        sendEvent(acc.m_handle, 0x108, layer);
    }
}

void GfMenuObjMainMenu2::setGuideText(unsigned int text) {
    ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(0x5F));
    if (acc.m_object != nullptr) {
        sendEvent(acc.m_handle, 0x10A, text);
    }
}

void GfMenuObjMainMenu2::dispGuide(bool disp) {
    ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(0x5F));
    if (acc.m_object != nullptr) {
        sendEvent(acc.m_handle, 0x10B, disp);
    }
}

void GfMenuObjMainMenu2::dispCloseButton() {
    ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(0x5F));
    if (acc.m_object != nullptr) {
        sendEvent(acc.searchChild("LAY_close"), 0x10D, 0);
    }
}

void GfMenuObjMainMenu2::execMapJump() {
    ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(0x5F));
    if (acc.m_object != nullptr) {
        sendEvent(acc.m_handle, 0x10E, 0);
    }
}

bool SelectionChecker::isEnableSelect(unsigned int id, int select) {
    unsigned char* bdat = GfDataBdat::getFP(GfMenuObjUtil::isValidExpansion(3) ? BDAT_MNU_MainOrder_ira : BDAT_MNU_MainOrder);
    return GfMenuObjUtil::getMenuCondition(static_cast<unsigned short>(
        Bdat::getVal(bdat, "useCond", Bdat::getIdTop(bdat) + select)));
}

}  // namespace gf
