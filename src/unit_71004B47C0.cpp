#include "classes/gf/unit_71004B47C0.h"
#include "classes/gf/GfMenuObject.h"
#include "classes/ui/UIObjectAcc.h"
#include "ui/EventData.h"
#include "gf/GfMenuObjUtil.h"
#include "classes/gf/GfMenuWaveBattleAdapter.h"
#include "classes/gf/GfAllocator.h"
#include "classes/ui/UIEventManager.h"
#include "classes/gf/GfGameMercenaries.h"
#include "classes/gf/GfGameVoice.h"
#include "classes/gf/GfMenuBladeList.h"
#include "classes/gf/GfMenuCallContext.h"
#include "classes/gf/GfMenuIDList.h"
#include "classes/gf/GfMenuManager.h"
#include "classes/gf/GfMenuReference.h"
#include "classes/gf/SCOM_FIELD_VOICE.h"
#include "classes/gf/GfMenuObjSort.h"
#include "classes/gf/GfGameManager.h"
#include "classes/gf/GfMenuAdapterManager.h"
#include "classes/gf/GfMenuCharDataAdapter.h"
#include "classes/gf/GfMenuMissionAdapter.h"
#include "classes/gf/GfMenuReferenceAdapter.h"
#include "classes/gf/SCOM_PARTY_ADD.h"
#include "classes/gf/GfMenuObjMercenaryTop.h"
#include "classes/gf/GfMenuObjCmnStatus.h"
#include "classes/gf/DataParamAcc.h"
#include "classes/gf/GfMenuObjMainMenu2.h"
#include "gf/GfDataBlade.h"
#include "gf/GfDataMercenaries.h"
#include "mm/mtl/FixStr.h"
#include <algorithm>
#include "classes/gf/GfMenuObjOperationInfo.h"
#include "classes/gf/GfMenuReferenceNumber.h"
#include "classes/ui/UICtrlCursorSelect.h"
#include "classes/ui/UISelectObjList.h"
#include "mm/Pnt.h"
#include "mm/Rect.h"
#include "mm/mtl/Vector.h"
#include "gf/FileStaticVec3.h"   // Switch 2: these units construct its two constants
#include "classes/gf/unit_71004C47B0.h"
#include "gf/GfBdatId.h"
#include "btl/Utility.h"
#include "classes/gf/GfDataBdat.h"
#include "plugin/Bdat.h"
#include "gf/FileStaticVec3.h"   // Switch 2: this unit constructs its two constants
#include "unit_710055FFC0.h"

namespace gf {

bool GfMenuObjMnu303Fever::fn_71004B47C0(GfMenuCallContext* context) {
    ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(0x8A));
    ui::EventData event;
    event.m_type = 0x21;
    GfMenuObject::sendEvent(acc.m_handle, event, 0.0f);
    GfMenuObject::startCallContext(context, 0x8A, acc.m_handle);
    return true;
}

void GfMenuObjMnu303Fever::fn_71004B4840() {
    ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(0x8A));
    if (acc.m_object != nullptr && !acc.isTerm()) {
        ui::EventData event;
        event.m_type = 0x22;
        GfMenuObject::sendEvent(acc.m_handle, event, 0.0f);
    }
}

void GfMenuObjMnu303Fever::fn_71004B48B0() {
    ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(0x8A));
    if (acc.m_object != nullptr && !acc.isTerm()) {
        ui::EventData event;
        event.m_type = 0x101;
        GfMenuObject::sendEvent(acc.m_handle, event, 0.0f);
    }
}

GfMenuObjMnu303Fever::GfMenuObjMnu303Fever(unsigned int handle)
    : GfMenuObject(handle), m_animHandle(0), m_buttonState(-1), m_seq(this) {
    ui::UIObjectAcc(m_handle).setDispChild(false, "LAY_main");
}

GfMenuObjMnu303Fever::~GfMenuObjMnu303Fever() {}

void GfMenuObjMnu303Fever::initialize() {
    ui::UIObjectAcc acc(m_handle, "LAY_main");
    unsigned int main = acc.m_handle;
    GfMenuObject::attachExternalCall(0x8A, main);
    MainListener* listener = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) MainListener(this);
    listener->addRef();
    ui::UIEventManager::get()->registObjectListener(main, listener);
    if (listener != nullptr) {
        listener->release();
    }
    unsigned int gauge = acc.searchChild("IMG_gauge");
    GfMenuWaveBattleAdapter::create(gauge, 9, true, [this](int state) { fn_71004B4FF0(state); });
    GfMenuWaveBattleAdapter::create(gauge, 10, true, [this](int) {
        {
            ui::UIObjectAcc bg(m_handle, "IMG_bg");
            bg.startAnimation("out", false);
            m_animHandle = bg.m_handle;
        }
        m_seq.clear();
        m_seq.addJob(&GfMenuObjMnu303Fever::fn_71004B5110);
        m_seq.addJob(&GfMenuObjMnu303Fever::fn_71004B5180);
    });
    ui::UIObjectAcc(gauge).startAnimation("progress_ctrl", true);
    ui::UIObjectAcc(acc.searchChild("LAY_bg")).setDisp(false);
    ui::UIObjectAcc(acc.searchChild("LAY_button")).setDisp(false);
    GfMenuObject::initialize();
}

void GfMenuObjMnu303Fever::finalize() {
    GfMenuObject::finalize();
}

void GfMenuObjMnu303Fever::update(const fw::UpdateInfo& info) {
    m_seq.update(info);
    GfMenuObject::update(info);
}

void GfMenuObjMnu303Fever::reloadParam() {
    GfMenuObject::reloadParam();
}

void GfMenuObjMnu303Fever::MainListener::reciveEvent(const ui::EventData& event, unsigned int handle) {
    ui::UIObjectAcc acc(handle);
    switch (event.m_type) {
    case 0x21: {
        acc.setDisp(true);
        GfMenuObjUtil::CtrlParam param;
        param.m_methods = 0x10000000;
        param.m_motionLib = "cmn_fade_motion_up_down"; param.m_motion = "fade_in_down";
        param.m_setDefault = true;
        param.m_startFlags = 8;
        GfMenuObjUtil::startCtrl(acc.m_handle, param, nullptr);
        m_state.m_open = 1;
        break;
    }
    case 0x22: {
        GfMenuObjUtil::CtrlParam param;
        param.m_methods = 0x10000000;
        param.m_motionLib = "cmn_fade_motion_up_down"; param.m_motion = "fade_out_down";
        param.m_setDefault = true;
        param.m_startFlags = 10;
        GfMenuObjUtil::startCtrl(acc.m_handle, param, nullptr);
        GfMenuObject::termCallContext(acc.m_handle);
        m_state.m_open = 0;
        break;
    }
    case 0x101:
        if (m_state.m_open == 1) {
            m_owner->fn_71004B4E70();
        }
        break;
    default:
        ui::UIObjectListener::reciveEvent(event, handle);
        break;
    }
}

void GfMenuObjMnu303Fever::fn_71004B4E70() {
    ui::UIObjectAcc(m_handle, "LAY_bg").setDisp(true);
    ui::UIObjectAcc bg(m_handle, "IMG_bg");
    m_seq.clear();
    m_seq.addAnimJob(bg.m_handle, "in");
    m_seq.addAnimJob(bg.m_handle, "wait_loop");
}

void GfMenuObjMnu303Fever::fn_71004B4FF0(int state) {
    if (m_buttonState != state) {
        m_buttonState = state;
        ui::UIObjectAcc button(m_handle, "LAY_button");
        if (state != 0) {
            button.setDisp(true);
            GfMenuObjUtil::CtrlParam param;
            param.m_methods = 0x10000000;
            param.m_motionLib = "cmn_fade_motion_up_down"; param.m_motion = "fade_in_down";
            param.m_setDefault = true;
            param.m_startFlags = 8;
            GfMenuObjUtil::startCtrl(button.m_handle, param, nullptr);
        } else {
            GfMenuObjUtil::CtrlParam param;
            param.m_methods = 0x10000000;
            param.m_motionLib = "cmn_fade_motion_up_down"; param.m_motion = "fade_out_down";
            param.m_setDefault = true;
            param.m_startFlags = 10;
            GfMenuObjUtil::startCtrl(button.m_handle, param, nullptr);
        }
    }
}

bool GfMenuObjMnu303Fever::fn_71004B5110(float deltaTime) {
    if (m_animHandle == 0) {
        return true;
    }
    ui::UIObjectAcc bg(m_animHandle);
    bool playing = bg.isPlayingAnimation();
    if (!playing) {
        m_animHandle = 0;
    }
    return !playing;
}

bool GfMenuObjMnu303Fever::fn_71004B5180(float deltaTime) {
    ui::UIObjectAcc(m_handle, "LAY_bg").setDisp(false);
    ui::UIObjectAcc(m_handle, "IMG_bg").startAnimation("non", false);
    return true;
}

// GfMenuObjMnu308MercenaryPlusForm

GfMenuObjMnu308MercenaryPlusForm::GfMenuObjMnu308MercenaryPlusForm(unsigned int handle)
    : GfMenuObject(handle), m_teamId(0), m_unitBlades(nullptr), m_listBlades(nullptr), m_pairList(nullptr),
      m_idList(nullptr), m_spare(), m_unitSelect(nullptr), m_unitCursor(nullptr), m_formSelect(nullptr),
      m_formCursor(nullptr), m_listSelect(nullptr), m_listCursor(nullptr), m_presetSelect(nullptr),
      m_presetCursor(nullptr), m_context(nullptr), m_numbers(), m_sortType(0), m_waitFrames(0), m_seq(this),
      m_seqStep(false), m_subSeq(this), m_formReady(false), m_voice(nullptr),
      m_leaveVoice(reinterpret_cast<GF_SCOM_HANDLE*>(-1)), m_leaveRequest(false), m_voiceStopped(false),
      m_unitOpen(false), m_noMapJump(0), m_bladePairs(), m_antiAttributes(), m_teamPairs() {
    for (int i = 0; i < 8; i++) {
        m_numbers[i] = GfMenuReferenceNumber::create();
    }
    m_context = GfMenuCallContext::create();
}

GfMenuObjMnu308MercenaryPlusForm::~GfMenuObjMnu308MercenaryPlusForm() {
    for (int i = 0; i < 8; i++) {
        m_numbers[i] = nullptr;
    }
    for (int i = 0; i < 3; i++) {
        if (m_presetBlades[i] != nullptr) {
            m_presetBlades[i]->release();
            m_presetBlades[i] = nullptr;
        }
    }
    if (m_context != nullptr) {
        m_context->release();
        m_context = nullptr;
    }
    if (m_presetCursor != nullptr) {
        m_presetCursor->release();
        m_presetCursor = nullptr;
    }
    if (m_presetSelect != nullptr) {
        m_presetSelect->release();
        m_presetSelect = nullptr;
    }
    if (m_listCursor != nullptr) {
        m_listCursor->release();
        m_listCursor = nullptr;
    }
    if (m_listSelect != nullptr) {
        m_listSelect->release();
        m_listSelect = nullptr;
    }
    if (m_unitCursor != nullptr) {
        m_unitCursor->release();
        m_unitCursor = nullptr;
    }
    if (m_unitSelect != nullptr) {
        m_unitSelect->release();
        m_unitSelect = nullptr;
    }
    if (m_pairList != nullptr) {
        m_pairList->release();
        m_pairList = nullptr;
    }
    if (m_listBlades != nullptr) {
        m_listBlades->release();
        m_listBlades = nullptr;
    }
    if (m_unitBlades != nullptr) {
        m_unitBlades->release();
        m_unitBlades = nullptr;
    }
    if (m_formSelect != nullptr) {
        m_formSelect->release();
        m_formSelect = nullptr;
    }
    if (m_formCursor != nullptr) {
        m_formCursor->release();
        m_formCursor = nullptr;
    }
    if (m_idList != nullptr) {
        m_idList->release();
        m_idList = nullptr;
    }
    for (int i = 0; i < 3; i++) {
        if (m_presetLists[i] != nullptr) {
            m_presetLists[i]->release();
            m_presetLists[i] = nullptr;
        }
    }
}

// The twin GfMenuObjMercenaryForm::initialize's layout; Switch 2 adds the pair list (m_pairList, shown on
// LAY_form_list_bl) and the IMG_add_gauge texts
void GfMenuObjMnu308MercenaryPlusForm::initialize() {
    ui::UIObjectAcc main(m_handle, "LAY_main");
    mm::mtl::FixStr<32> name;
    m_teamId = GfMenuReference::getReferenceTeamID();
    m_unitBlades = GfMenuBladeList::create();
    m_listBlades = GfMenuBladeList::create();
    m_pairList = GfMenuBladeList::create();
    {
        ui::UIListInfoBase::SetupParam param;
        param.m_pageRowSize = 6;
        m_unitBlades->setup(getAllocator(ALLOCATOR(0)), param);
        m_listBlades->setup(getAllocator(ALLOCATOR(0)), param);
        for (int i = 0; i < 3; i++) {
            m_presetBlades[i] = GfMenuBladeList::create();
            param.m_pageRowSize = 6;
            m_presetBlades[i]->setup(getAllocator(ALLOCATOR(0)), param);
        }
    }
    m_pairList->clear();
    m_pairList->fn_71003EAD00();
    unsigned short sort = GfMenuObjSort::getSortID(0xE, 0);
    if (sort >= 4 && sort <= 6) {
        m_pairList->sort(sort, true);
    } else {
        m_pairList->sort(sort, false);
    }
    fn_71004B7800();
    {
        ui::UIObjectAcc form(main.m_handle, "LAY_form");
        FormListener* listener = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) FormListener(this);
        listener->addRef();
        ui::UIEventManager::get()->registObjectListener(form.m_handle, listener);
        if (listener != nullptr) {
            listener->release();
        }
    }
    GfMenuAdapterManager::beginAddAfter();
    {
        ui::UIObjectAcc unit(main.m_handle, "LAY_form_unit_bl");
        {
            mm::mtl::IAllocator* allocator = getAllocator(ALLOCATOR(0));
            ui::UISelectObjList::CreateParam create;
            create.m_allocator = allocator;
            m_unitSelect = ui::UISelectObjList::create(create);
        }
        m_unitSelect->pickupObject(unit.m_handle, "LAY_form_unit_bl_face@%02d", 1);
        {
            ui::UICtrlCursorSelect::CursorSetting setting;
            setting.setType(0);
            setting.m_dockType = 0;
            m_unitCursor =
                ui::UICtrlCursorSelect::create(main.searchChild("IMG_form_unit_bl_cursor"), setting, m_unitSelect);
        }
        for (unsigned int i = 0; i < m_unitSelect->getSize(); i++) {
            name.format("IMG_form_unit_bl_face@%02d", i + 1);
            GfMenuCharDataAdapter::createFromBladeList(unit.searchChild(name.m_str), 3, m_unitBlades, i, false);
            name.format("IMG_form_unit_bl_lock@%02d", i + 1);
            GfMenuCharDataAdapter* adapter =
                GfMenuCharDataAdapter::createFromBladeList(unit.searchChild(name.m_str), 0x5A, m_unitBlades, i, true);
            if (adapter != nullptr) {
                adapter->setDispAlphaMode(true);
            }
            name.format("IMG_form_unit_bl_info_elem@%02d", i + 1);
            GfMenuCharDataAdapter::createFromBladeList(unit.searchChild(name.m_str), 0x2A, m_unitBlades, i, false);
            name.format("IMG_form_unit_bl_info_wpn@%02d", i + 1);
            adapter =
                GfMenuCharDataAdapter::createFromBladeList(unit.searchChild(name.m_str), 0x29, m_unitBlades, i, false);
            if (adapter != nullptr) {
                name.format("IMG_form_unit_bl_info_wpn_bg@%02d", i + 1);
                adapter->m_rowHandle = unit.searchChild(name.m_str);
            }
            name.format("IMG_form_unit_bl_info_role@%02d", i + 1);
            GfMenuCharDataAdapter::createFromBladeList(unit.searchChild(name.m_str), 0x42, m_unitBlades, i, false);
            name.format("IMG_form_unit_bl_info_dr@%02d", i + 1);
            GfMenuCharDataAdapter::fn_71003AAA20(unit.searchChild(name.m_str), 3, m_unitBlades, i, false);
        }
        UnitListener* listener = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) UnitListener(this);
        listener->addRef();
        ui::UIEventManager::get()->registObjectListener(unit.m_handle, listener);
        if (listener != nullptr) {
            listener->release();
        }
        GfMenuObject::setFSInputObject(1, unit.m_handle);
    }
    {
        ApplyListener* listener = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) ApplyListener(this);
        listener->addRef();
        ui::UIEventManager::get()->registObjectListener(main.searchChild("LAY_form_apply"), listener);
        if (listener != nullptr) {
            listener->release();
        }
    }
    {
        ui::UIObjectAcc list(main.m_handle, "LAY_form_list_bl");
        {
            mm::mtl::IAllocator* allocator = getAllocator(ALLOCATOR(0));
            ui::UISelectObjList::CreateParam create;
            create.m_allocator = allocator;
            m_listSelect = ui::UISelectObjList::create(create);
        }
        m_listSelect->pickupObject(list.m_handle, "LAY_form_lsit_bl_face@%02d", 1);
        {
            ui::UICtrlCursorSelect::CursorSetting setting;
            setting.setType(0);
            setting.m_dockType = 0;
            m_listCursor =
                ui::UICtrlCursorSelect::create(main.searchChild("IMG_form_list_bl_cursor"), setting, m_listSelect);
        }
        for (unsigned int i = 0; i < m_listSelect->getSize(); i++) {
            name.format("IMG_form_list_bl_face@%02d", i + 1);
            GfMenuCharDataAdapter* adapter =
                GfMenuCharDataAdapter::createFromBladeList(list.searchChild(name.m_str), 3, m_pairList, i, false);
            if (adapter != nullptr) {
                adapter->setSlotList(m_unitBlades);
            }
            name.format("IMG_form_list_bl_lock@%02d", i + 1);
            adapter =
                GfMenuCharDataAdapter::createFromBladeList(list.searchChild(name.m_str), 0x5A, m_pairList, i, true);
            if (adapter != nullptr) {
                adapter->setSlotList(m_unitBlades);
                adapter->setDispAlphaMode(true);
            }
            name.format("IMG_form_list_bl_info_elem@%02d", i + 1);
            GfMenuCharDataAdapter::createFromBladeList(list.searchChild(name.m_str), 0x2A, m_pairList, i, false);
            name.format("IMG_form_list_bl_info_wpn@%02d", i + 1);
            adapter =
                GfMenuCharDataAdapter::createFromBladeList(list.searchChild(name.m_str), 0x29, m_pairList, i, false);
            if (adapter != nullptr) {
                name.format("IMG_form_list_bl_info_wpn_bg@%02d", i + 1);
                adapter->m_rowHandle = list.searchChild(name.m_str);
            }
            name.format("IMG_form_list_bl_info_role@%02d", i + 1);
            GfMenuCharDataAdapter::createFromBladeList(list.searchChild(name.m_str), 0x42, m_pairList, i, false);
            name.format("IMG_form_list_bl_info_dr@%02d", i + 1);
            GfMenuCharDataAdapter::fn_71003AAA20(list.searchChild(name.m_str), 3, m_pairList, i, false);
        }
        ListListener* listener = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) ListListener(this);
        listener->addRef();
        ui::UIEventManager::get()->registObjectListener(list.m_handle, listener);
        if (listener != nullptr) {
            listener->release();
        }
        GfMenuObject::setFSInputObject(2, list.m_handle);
        GfMenuObjUtil::createVScrollBarPlugin(list.searchChild("IMG_form_list_bl_scroll_bar"), m_pairList,
                                              "IMG_form_list_bl_scroll_base", true);
    }
    {
        ui::UIObjectAcc mission(main.m_handle, "LAY_form_mission");
        for (int i = 0; i < 3; i++) {
            name.format("IMG_form_mis_cond_icon@%02d", i + 1);
            GfMenuMissionAdapter* adapter =
                GfMenuMissionAdapter::fn_71003BD030(mission.searchChild(name.m_str), 0x13, i, false);
            if (adapter != nullptr) {
                name.format("LAY_form_mis_cond@%02d", i + 1);
                adapter->m_rowHandle = mission.searchChild(name.m_str);
            }
            name.format("TXT_form_mis_cond_txt@%02d", i + 1);
            GfMenuMissionAdapter::fn_71003BD030(mission.searchChild(name.m_str), 0x12, i, false);
            unsigned int text = mission.searchChild(name.m_str);
            if (text != 0) {
                name.format("TXT_form_mis_cond_val@%02d", i + 1);
                GfMenuMissionAdapter::fn_71003BD030(mission.searchChild(name.m_str), 0x14, i, false);
                GfMenuObjUtil::createDockPlugin(mission.searchChild(name.m_str), text, 1, mm::Pnt<short>(12, 0), 0);
                name.format("TXT_form_mis_cond_lv@%02d", i + 1);
                GfMenuMissionAdapter::fn_71003BD030(mission.searchChild(name.m_str), 0x15, i, false);
                GfMenuObjUtil::createDockPlugin(mission.searchChild(name.m_str), text, 1, mm::Pnt<short>(12, 0), 0);
                name.format("TXT_form_mis_cond_num@%02d", i + 1);
                GfMenuReferenceAdapter::create(mission.searchChild(name.m_str), m_numbers[i], true);
                name.format("TXT_form_mis_cond_max@%02d", i + 1);
                GfMenuMissionAdapter::fn_71003BD030(mission.searchChild(name.m_str), 0x17, i, false);
            }
        }
        for (int i = 0; i < 3; i++) {
            name.format("TXT_form_mis_fs_name@%02d", i + 1);
            GfMenuMissionAdapter* adapter =
                GfMenuMissionAdapter::fn_71003BD030(mission.searchChild(name.m_str), 0x11, i, false);
            if (adapter != nullptr) {
                name.format("LAY_form_mis_fs@%02d", i + 1);
                adapter->m_rowHandle = mission.searchChild(name.m_str);
            }
            name.format("TXT_form_mis_fs_bl_num@%02d", i + 1);
            GfMenuReferenceAdapter::create(mission.searchChild(name.m_str), m_numbers[4 + i], true);
        }
    }
    {
        ui::UIObjectAcc leader(main.m_handle, "LAY_leader");
        LeaderListener* listener = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) LeaderListener(this);
        listener->addRef();
        ui::UIEventManager::get()->registObjectListener(leader.m_handle, listener);
        if (listener != nullptr) {
            listener->release();
        }
        GfMenuObject::setFSInputObject(4, leader.m_handle);
        {
            mm::mtl::IAllocator* allocator = getAllocator(ALLOCATOR(0));
            ui::UISelectObjList::CreateParam create;
            create.m_allocator = allocator;
            m_formSelect = ui::UISelectObjList::create(create);
        }
        {
            ui::UICtrlCursorSelect::CursorSetting setting;
            setting.setType(0);
            setting.m_dockType = 0;
            m_formCursor =
                ui::UICtrlCursorSelect::create(main.searchChild("IMG_leader_sel_list_bl_cursor"), setting, m_formSelect);
        }
        GfMenuCharDataAdapter::createFromReferenceBlade(leader.searchChild("TXT_leader_sel_index_name"), 2, 0, false);
        GfMenuCharDataAdapter::createFromReferenceBlade(leader.searchChild("TXT_leader_sel_info_name"), 0x58, 0, false);
        for (unsigned int i = 0; i < m_unitSelect->getSize(); i++) {
            name.format("IMG_leader_sel_list_bl_face@%02d", i + 1);
            GfMenuCharDataAdapter::createFromBladeList(leader.searchChild(name.m_str), 3, m_unitBlades, i, false);
        }
    }
    GfMenuAdapterManager::endAddAfter();
    {
        ui::UIObjectAcc start(main.m_handle, "LAY_start");
        for (int i = 0; i < 5; i++) {
            name.format("IMG_mis_start_bl@%02d", i + 1);
            GfMenuCharDataAdapter::createFromBladeList(start.searchChild(name.m_str), 0x36, m_unitBlades, i + 1, false);
        }
        StartListener* listener = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) StartListener(this);
        listener->addRef();
        ui::UIEventManager::get()->registObjectListener(start.m_handle, listener);
        if (listener != nullptr) {
            listener->release();
        }
    }
    {
        ui::UIObjectAcc img(main.m_handle, "LAY_bl_img");
        GfMenuCharDataAdapter::createFromReferenceBlade(img.searchChild("IMG_leader_bl_img"), 0x36, 0, false);
        BlImgListener* listener = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) BlImgListener(this);
        listener->addRef();
        ui::UIEventManager::get()->registObjectListener(img.m_handle, listener);
        if (listener != nullptr) {
            listener->release();
        }
    }
    {
        ui::UIObjectAcc preset(main.m_handle, "LAY_preset");
        {
            mm::mtl::IAllocator* allocator = getAllocator(ALLOCATOR(0));
            ui::UISelectObjList::CreateParam create;
            create.m_allocator = allocator;
            m_presetSelect = ui::UISelectObjList::create(create);
        }
        m_presetSelect->pickupObject(main.m_handle, "LAY_preset_bl_base@%02d", 1);
        {
            ui::UICtrlCursorSelect::CursorSetting setting;
            setting.setType(0);
            setting.m_dockType = 0;
            m_presetCursor = ui::UICtrlCursorSelect::create(main.searchChild("IMG_preset_cursor"), setting, m_presetSelect);
        }
        {
            ui::UIListInfoBase::SetupParam param;
            m_idList = GfMenuIDList::create();
            param.m_pageRowSize = 3;
            m_idList->setup(getAllocator(ALLOCATOR(0)), param);
            for (unsigned int i = 0; i < 8; i++) {
                m_idList->addContents(MenuID{i, 0});
            }
        }
        GfMenuObjUtil::createVScrollBarPlugin(preset.searchChild("IMG_preset_scroll_bar"), m_idList,
                                              "IMG_preset_scroll_base", false);
        for (int i = 0; i < 3; i++) {
            ui::UIListInfoBase::SetupParam param;
            param.m_pageRowSize = 6;
            m_presetLists[i] = GfMenuBladeList::create();
            m_presetLists[i]->setup(getAllocator(ALLOCATOR(0)), param);
            name.format("TXT_preset_bl_no@%02d", i + 1);
            GfMenuReferenceAdapter::create(preset.searchChild(name.m_str), m_numbers[4 + i], false);
            for (int j = 0; j < 6; j++) {
                name.format("IMG_preset_bl_face@%02d%02d", i + 1, j + 1);
                GfMenuCharDataAdapter::createFromBladeList(preset.searchChild(name.m_str), 3, m_presetLists[i], j,
                                                           false);
                GfMenuCharDataAdapter::createFromBladeList(preset.searchChild(name.m_str), 0x49, m_presetLists[i], j,
                                                           false);
                name.format("IMG_preset_bl_info_elem@%02d%02d", i + 1, j + 1);
                GfMenuCharDataAdapter::createFromBladeList(preset.searchChild(name.m_str), 0x2A, m_presetLists[i], j,
                                                           false);
                GfMenuCharDataAdapter::createFromBladeList(preset.searchChild(name.m_str), 0x39, m_presetLists[i], j,
                                                           false);
                name.format("IMG_preset_bl_info_wpn@%02d%02d", i + 1, j + 1);
                GfMenuCharDataAdapter::createFromBladeList(preset.searchChild(name.m_str), 0x29, m_presetLists[i], j,
                                                           false);
            }
        }
        PresetListener* listener = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) PresetListener(this);
        listener->addRef();
        ui::UIEventManager::get()->registObjectListener(preset.m_handle, listener);
        if (listener != nullptr) {
            listener->release();
        }
        GfMenuObject::setFSInputObject(3, preset.m_handle);
    }
    {
        ui::UIObjectAcc gauge(main.m_handle, "IMG_add_gauge");
        gauge.startAnimation("progress_ctrl", true);
        GfMenuMissionAdapter* adapter = GfMenuMissionAdapter::fn_71003BD0D0(gauge.m_handle, 0x35, m_listBlades, true);
        if (adapter != nullptr) {
            adapter->setNumberInterpolateMode(0.2f);
        }
        ui::UIObjectAcc danger(main.m_handle, "TXT_add_gauge_danger");
        GfMenuMissionAdapter::fn_71003BD0D0(danger.m_handle, 0x36, m_listBlades, true);
        ui::UIObjectAcc normal(main.m_handle, "TXT_add_gauge_normal");
        GfMenuMissionAdapter::fn_71003BD0D0(normal.m_handle, 0x37, m_listBlades, true);
    }
    MainListener* listener = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) MainListener(this);
    listener->addRef();
    ui::UIEventManager::get()->registObjectListener(main.m_handle, listener);
    if (listener != nullptr) {
        listener->release();
    }
    sendOpenEvent(main.searchChild("LAY_form_list_bl"), 0, 0.0f);
    GfMenuObject::disableFSInput();
    GfMenuObject::initialize();
}

void GfMenuObjMnu308MercenaryPlusForm::finalize() {
    if (GfMenuObjMainMenu2::isOpenDirect() && m_noMapJump == 0) {
        GfMenuObjMainMenu2::execMapJump();
    }
    GfMenuObject::finalize();
}

void GfMenuObjMnu308MercenaryPlusForm::update(const fw::UpdateInfo& info) {
    if (!m_seq.m_jobs.empty()) {
        if (m_leaveRequest && GfMenuObjUtil::isVoiceSkip()) {
            m_seqStep = false;
            m_seq.clear();
            m_seq.addJob(&GfMenuObjMnu308MercenaryPlusForm::seqLeaveBlade);
            if (m_leaveVoice != reinterpret_cast<GF_SCOM_HANDLE*>(-1)) {
                GfGameVoice::playStop(m_leaveVoice);
                m_leaveVoice = reinterpret_cast<GF_SCOM_HANDLE*>(-1);
            }
            m_leaveRequest = false;
        }
    }
    m_seq.update(info);
    m_subSeq.update(info);
    if (m_waitFrames != 0) {
        m_waitFrames--;
    }
    GfMenuObject::update(info);
}

void GfMenuObjMnu308MercenaryPlusForm::setDetailBladePos(unsigned int handle) {
    ui::UIObjectAcc detail(m_handle, "LAY_form_bl_detail_bl");
    if (handle == 0) {
        detail.setDisp(false);
    } else {
        ui::UIObjectAcc blade(handle);
        mm::Rect<short> rect;
        blade.getRect(rect, 1);
        mm::Pnt<short> pos;
        pos.x = rect.x;
        pos.y = rect.y;
        detail.setPos(pos);
        detail.setDisp(true);
    }
}

void GfMenuObjMnu308MercenaryPlusForm::MainListener::reciveEvent(const ui::EventData& event, unsigned int handle) {
    ui::UIObjectAcc acc(handle);
    switch (event.m_type) {
    case 1: {
        GfMenuObjUtil::PresetCtrlParam param;
        param.m_preset = 6;
        param.m_out = 0;
        GfMenuObjUtil::startPresetCtrl(acc.m_handle, param);
        break;
    }
    case 2: {
        GfMenuObjUtil::PresetCtrlParam param;
        param.m_out = 1;
        param.m_preset = 6;
        param.m_startFlag1 = true;
        GfMenuObjUtil::startPresetCtrl(acc.m_handle, param);
        break;
    }
    default:
        UIObjectListener::reciveEvent(event, handle);
        break;
    }
}

// Switch 2 keeps it out of line (0x71004B7960, the unit listener calls it), so it is not declared inline here
void GfMenuObjMnu308MercenaryPlusForm::sendOpenEvent(unsigned int handle, int param, float delay) {
    unsigned int target = handle != 0 ? handle : ui::UIObjectAcc(m_handle, "LAY_form_main").m_handle;
    ui::EventData open;
    open.m_type = 0x21;
    open.m_param0 = param;
    GfMenuObject::sendEvent(target, open, delay);
}

bool GfMenuObjMnu308MercenaryPlusForm::seqLeaveBlade(float deltaTime) {
    ui::UIObjectAcc image(m_handle, "LAY_bl_img");
    bool done;
    if (!m_seqStep) {
        {
            ui::EventData event;
            event.m_type = 0x101;
            GfMenuObject::sendEvent(image.m_handle, event, 0.0f);
        }
        mm::mtl::FixStr<32> motion;
        for (unsigned int i = 0; i < m_unitSelect->getSize(); i++) {
            motion.format("mnu090_anim_sub_%d", i + 1);
            GfMenuObjUtil::CtrlParam param;
            param.m_methods = 0x10000000;
            param.m_motionLib = motion.m_str;
            param.m_motion = "end";
            GfMenuObjUtil::startCtrl(m_unitSelect->getObject(i), param, nullptr);
        }
        {
            ui::UIObjectAcc effect(m_handle, "IMG_start_eff");
            effect.setDisp(true);
            effect.startAnimation("end", false);
        }
        done = false;
        m_seqStep = true;
        m_leaveRequest = false;
    } else {
        if (m_leaveVoice != reinterpret_cast<GF_SCOM_HANDLE*>(-1) && GfMenuObjUtil::isVoiceSkip()) {
            GfGameVoice::playStop(m_leaveVoice);
            m_leaveVoice = reinterpret_cast<GF_SCOM_HANDLE*>(-1);
        }
        bool busy = GfMenuObjUtil::isBusyCtrl(GfMenuObjUtil::getCtrlID(image.m_handle));
        if (!busy) {
            m_seq.addJob(&GfMenuObjMnu308MercenaryPlusForm::seqDepartureEnd);
            m_seqStep = false;
        }
        done = !busy;
    }
    return done;
}

inline void GfMenuObjMnu308MercenaryPlusForm::sendCloseEvent(unsigned int handle, int param, float delay) {
    unsigned int target = handle != 0 ? handle : ui::UIObjectAcc(m_handle, "LAY_form_main").m_handle;
    ui::EventData close;
    close.m_type = 0x22;
    close.m_param0 = param;
    GfMenuObject::sendEvent(target, close, delay);
}

void GfMenuObjMnu308MercenaryPlusForm::FormListener::reciveEvent(const ui::EventData& event, unsigned int handle) {
    ui::UIObjectAcc acc(handle);
    switch (event.m_type) {
    case 1:
        m_openState[0] = 0;
        m_openState[1] = 0;
        GfMenuObjOperationInfo::setGuideText(0x4D, 0);
        GfMenuObjMnu308MercenaryPlusStats::openBlStatus(0, -1);
        break;
    case 3:
        if (event.m_param0 == 0) {
            break;
        }
        if (event.m_param0 == 2) {
            m_owner->sendOpenEvent(acc.searchSibiling("LAY_leader"), 0, 0.0f);
        }
        UIObjectListener::reciveEvent(event, handle);
        break;
    case 0x102: {
        GfMenuObjUtil::PresetCtrlParam param;
        param.m_preset = 6;
        param.m_out = 1;
        param.m_eventId = 2;
        GfMenuObjUtil::startPresetCtrl(acc.m_handle, param);
        GfMenuObjMnu308MercenaryPlusStats::closeBlStatus();
        break;
    }
    case 0x103: {
        GfMenuObjUtil::PresetCtrlParam param;
        param.m_preset = 6;
        param.m_out = 0;
        param.m_eventId = 1;
        GfMenuObjUtil::startPresetCtrl(acc.m_handle, param);
        m_owner->sendOpenEvent(acc.searchChild("LAY_form_list_bl"), 1, 0.0f);
        GfMenuObjOperationInfo::setGuideText(0x4D, 0);
        GfMenuObjMnu308MercenaryPlusStats::openBlStatus(0, -1);
        break;
    }
    default:
        UIObjectListener::reciveEvent(event, handle);
        break;
    }
}

void GfMenuObjMnu308MercenaryPlusForm::fn_71004B88C0(unsigned int handle, unsigned int blade) {
    if (blade == 0) {
        GfMenuObjOperationInfo::setActionEnable(handle, 0xC, false);
    } else {
        bool valid = GfMenuObjUtil::isValidBlade(blade);
        GfMenuObjOperationInfo::setActionEnable(handle, 0xC, valid);
        if (valid) {
            GfMenuObjOperationInfo::changeText(handle, 0xC, GfDataBlade::isBladeLock(blade));
        }
    }
}

void GfMenuObjMnu308MercenaryPlusForm::fn_71004B9B00(bool apply) {
    fn_7100562260(GfMenuObjUtil::fn_710052F800(GfMenuReference::getReferenceMissionID()), m_pairList, m_unitBlades);
    updateBladeCount(false, apply);
    refreshBladeList();
}

bool GfMenuObjMnu308MercenaryPlusForm::chkUnitBladeList(unsigned int blade) {
    for (unsigned int i = 0; i < m_unitBlades->getSize(); i++) {
        if (m_unitBlades->getContents(i).m_blade == blade) {
            return true;
        }
        if (GfMenuObjUtil::isBladeHana(blade) && GfMenuObjUtil::isBladeHana(m_unitBlades->getContents(i).m_blade)) {
            return true;
        }
    }
    return false;
}

// the twin's seqReturnMissionSelect without its blade-set revert (Switch 2: common window 0x145)
bool GfMenuObjMnu308MercenaryPlusForm::seqReturnMissionSelect(float deltaTime) {
    ui::UIObjectAcc acc(m_handle, "LAY_main");
    bool done;
    if (!m_seqStep) {
        GfMenuManager::openCommonWindow(0x145);
        done = false;
        m_seqStep = true;
    } else if (GfMenuManager::isOpenCommonWindow()) {
        done = false;
    } else {
        short result = GfMenuManager::getCommonWindowResult();
        if (result == 0) {
            GfMenuObject::returnFSSubLayer(this);
        } else {
            GfMenuObjMainMenu2::setCloseKeyEnable(true);
            sendOpenEvent(acc.searchSibiling("LAY_form_list_bl"), 0, 0.0f);
        }
        done = true;
        m_seqStep = false;
    }
    return done;
}

void GfMenuObjMnu308MercenaryPlusForm::ApplyListener::reciveEvent(const ui::EventData& event, unsigned int handle) {
    ui::UIObjectAcc acc(handle);
    switch (event.m_type) {
    case 1: {
        acc.setDisp(true);
        ui::UIObjectAcc base(acc.m_handle, "IMG_form_apply_base");
        base.startAnimation("non", false);
        acc.setDispChild(false, "LAY_form_apply_caption");
        m_open = 0;
        break;
    }
    case 0xC:
        if (m_open == 1) {
            ui::UIObjectAcc base(acc.m_handle, "IMG_form_apply_base");
            base.startAnimation("loop", false);
        }
        break;
    case 0x21:
        if (m_open == 0) {
            ui::UIObjectAcc caption(acc.m_handle, "LAY_form_apply_caption");
            caption.setDisp(true);
            caption.setAlpha(1.0f);
            GfMenuObjUtil::CtrlParam param;
            param.m_methods = 0x10000000;
            param.m_motionLib = "cmn_fade_motion_lr";
            param.m_motion = "fade_in_r";
            param.m_setDefault = true;
            param.m_startFlags = 8;
            GfMenuObjUtil::startCtrl(caption.m_handle, param, nullptr);
            {
                ui::UIObjectAcc base(acc.m_handle, "IMG_form_apply_base");
                base.startAnimation("start", false);
                GfMenuObject::hookAnimationEvent(acc.m_handle, base.m_handle, 0);
            }
            acc.setDisp(true);
            m_open = 1;
        }
        break;
    case 0x22: {
        ui::UIObjectAcc base(acc.m_handle, "IMG_form_apply_base");
        base.startAnimation("non", false);
        {
            ui::UIObjectAcc caption(acc.m_handle, "LAY_form_apply_caption");
            int slot = GfMenuObjUtil::getCtrlID(caption.m_handle);
            if (slot != -1) {
                GfMenuObjUtil::stopCtrl(slot);
            }
            caption.setDisp(false);
        }
        m_open = 0;
        break;
    }
    default:
        UIObjectListener::reciveEvent(event, handle);
        break;
    }
}

bool GfMenuObjMnu308MercenaryPlusForm::seqPresetSave(float deltaTime) {
    bool done;
    if (!m_seqStep) {
        GfMenuManager::openCommonWindow(0x43);
        done = false;
        m_seqStep = true;
    } else if (GfMenuManager::isOpenCommonWindow()) {
        done = false;
    } else {
        short result = GfMenuManager::getCommonWindowResult();
        if (result == 0) {
            unsigned int index = m_idList->getIndex(true);
            GfMenuBladeList* list = m_presetLists[index];
            GfDataMercenaries::Preset* preset = GfDataMercenaries::getPreset(index);
            MenuBladeInfo info;
            list->clear();
            for (unsigned int i = 0; i < 6; i++) {
                if (i >= m_unitBlades->getSize()) {
                    break;
                }
                preset->m_blades[i] = m_unitBlades->getContents(i).m_blade;
                info.m_blade = preset->m_blades[i];
                info.m_creator = info.m_blade != 0 ? GfDataBlade::getCreator(info.m_blade) : 0;
                list->addContents(info);
            }
        }
        m_seq.addWait(30);
        m_seq.addJob(&GfMenuObjMnu308MercenaryPlusForm::seqPresetEnd);
        done = true;
    }
    return done;
}

void GfMenuObjMnu308MercenaryPlusForm::BlImgListener::reciveEvent(const ui::EventData& event, unsigned int handle) {
    ui::UIObjectAcc acc(handle);
    switch (event.m_type) {
    case 1:
        acc.setDisp(false);
        break;
    case 3:
        break;
    case 0x21:
        if (GfMenuReference::getReferenceBladeID(0) != 0) {
            acc.setDisp(true);
            acc.setAlpha(1.0f);
            m_owner->m_subSeq.clear();
            m_owner->m_subSeq.addJob(&GfMenuObjMnu308MercenaryPlusForm::seqOpenImage);
        }
        break;
    case 0x22: {
        ui::UIObjectAcc image(acc.m_handle, "IMG_leader_bl_img");
        GfMenuObjUtil::CtrlParam param;
        param.m_methods = 0x10000000;
        param.m_motionLib = "cmn_fade_motion_lr";
        param.m_motion = "fade_out_r";
        param.m_startFlags = 2;
        param.m_setDefault = true;
        GfMenuObjUtil::startCtrl(image.m_handle, param, nullptr);
        break;
    }
    case 0x100: {
        GfMenuObjUtil::CtrlParam param;
        param.m_methods = 0x10000000;
        param.m_motionLib = "mnu090_anim_leader";
        param.m_motion = "start";
        param.m_setDefault = true;
        GfMenuObjUtil::startCtrl(acc.m_handle, param, nullptr);
        GfMenuObjUtil::playSE(0xF);
        break;
    }
    case 0x101: {
        acc.setScale(mm::Vec2(1.0f, 1.0f));
        GfMenuObjUtil::CtrlParam param;
        param.m_methods = 0x10000000;
        param.m_motionLib = "mnu090_anim_leader";
        param.m_motion = "end";
        param.m_setDefault = true;
        GfMenuObjUtil::startCtrl(acc.m_handle, param, nullptr);
        GfMenuObjUtil::playSE("se_fld_allmap_503");
        break;
    }
    default:
        UIObjectListener::reciveEvent(event, handle);
        break;
    }
}

bool GfMenuObjMnu308MercenaryPlusForm::seqConfirmStart(float deltaTime) {
    ui::UIObjectAcc acc(m_handle, "LAY_leader");
    bool done;
    if (!m_seqStep) {
        GfMenuManager::openCommonWindow(0x144);
        done = false;
        m_seqStep = true;
    } else if (GfMenuManager::isOpenCommonWindow()) {
        done = false;
    } else {
        short result = GfMenuManager::getCommonWindowResult();
        bool yes = result == 0;
        ui::EventData event;
        // stored again although the constructor zeroes it: the original's lone early store of this parameter
        event.m_param2 = 0;
        event.m_type = 0x104;
        event.m_param0 = yes;
        GfMenuObject::sendEvent(acc.m_handle, event, 0.0f);
        done = true;
        m_seqStep = false;
    }
    return done;
}

bool GfMenuObjMnu308MercenaryPlusForm::seqOpenImage(float deltaTime) {
    ui::UIObjectAcc image(m_handle, "IMG_leader_bl_img");
    bool done;
    if (!image.isStreaming()) {
        ui::UIObjectAcc layout(m_handle, "LAY_bl_img");
        unsigned int blade = GfMenuReference::getReferenceBladeID(0);
        layout.setLayout(image.m_handle, "character");
        GfMenuObjUtil::ImageParam imageParam;
        if (GfMenuObjUtil::getImageParam(1, blade, imageParam, 1)) {
            mm::Vec2 scale;
            image.getScale(scale);
            scale.x *= imageParam.m_scale;
            scale.y *= imageParam.m_scale;
            image.setScale(scale);
            GfMenuObjUtil::addPos(image.m_handle, imageParam.m_x, imageParam.m_y);
        }
        image.setAlpha(1.0f);
        GfMenuObjUtil::CtrlParam fade;
        fade.m_methods = 0x10000000;
        fade.m_motionLib = "cmn_fade_motion_lr";
        fade.m_motion = "fade_in_r";
        fade.m_startFlags = 8;
        fade.m_setDefault = true;
        GfMenuObjUtil::startCtrl(image.m_handle, fade, nullptr);
        image.setAlpha(0.0f);
        GfMenuObjUtil::playSE("se_fld_allmap_503");
        done = true;
    } else {
        image.setAlpha(0.0f);
        done = false;
    }
    return done;
}

bool GfMenuObjMnu308MercenaryPlusForm::seqDepartureStart(float deltaTime) {
    m_seqStep = false;
    m_seq.addJob(&GfMenuObjMnu308MercenaryPlusForm::seqApperBlade);
    m_voice = SCOM_FIELD_VOICE::createMercenariesLeader(GfMenuReference::getReferenceBladeID(0));
    m_voiceStopped = false;
    return true;
}

bool GfMenuObjMnu308MercenaryPlusForm::seqPresetEnd(float deltaTime) {
    ui::UIObjectAcc preset(m_handle, "LAY_preset");
    sendCloseEvent(preset.m_handle, 0, 0.0f);
    sendOpenEvent(preset.searchSibiling("LAY_form_menu"), 0, 0.0f);
    return true;
}

}  // namespace gf
