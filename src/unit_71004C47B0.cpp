#include "classes/gf/unit_71004C47B0.h"
#include "classes/gf/GfAllocator.h"
#include "classes/gf/GfDataBdat.h"
#include "classes/gf/GfMenuCharDataAdapter.h"
#include "classes/gf/GfMenuDiffAdapter.h"
#include "classes/gf/GfMenuItemAdapter.h"
#include "classes/gf/GfMenuObjMainMenu2.h"
#include "classes/gf/GfMenuObject.h"
#include "classes/gf/GfMenuReference.h"
#include "classes/gf/GfMenuSoundManager.h"
#include "classes/gf/GfMenuWeaponAdapter.h"
#include "classes/gf/GfSound.h"
#include "classes/ui/UICtrlRadarGraph.h"
#include "classes/ui/UIEventManager.h"
#include "classes/ui/UIObjectAcc.h"
#include "classes/ui/UISelectObjList.h"
#include "gf/GfDataMercenaries.h"
#include "gf/GfMenuObjUtil.h"
#include "gf/GfMenuSequence.h"
#include "mm/Pnt.h"
#include "mm/Rect.h"
#include "mm/mtl/FixStr.h"
#include "ui/EventData.h"
#include "ui/UIStr.h"
#include "gf/FileStaticVec3.h"   // Switch 2: these units construct its two constants

namespace gf {

// The functions up to seqWaitBGStream are GfMenuObjMercenaryRoot's (gf_menu_obj_mercenary_root.cpp) with the
// differences the class comment lists; the rest are GfMenuObjCmnStatus's (gf_menu_obj_cmn_status.cpp).

bool GfMenuObjMnu308MercenaryPlusRoot::s_keepLayer;

GfMenuObjMnu308MercenaryPlusRoot::GfMenuObjMnu308MercenaryPlusRoot(unsigned int handle)
    : GfMenuObject(handle), m_bgImage(-1), m_seq(this), m_bgm(SoundHandle::kNone) {}

void GfMenuObjMnu308MercenaryPlusRoot::openBg(int image) {
    ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(0x92));
    if (acc.m_object != nullptr) {
        ui::EventData event;
        event.m_param0 = image;
        event.m_type = 0x21;
        GfMenuObject::sendEvent(acc.m_handle, event, 0.0f);
    }
}

void GfMenuObjMnu308MercenaryPlusRoot::closeBg() {
    ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(0x92));
    if (acc.m_object != nullptr) {
        ui::EventData event;
        event.m_type = 2;
        event.m_param0 = 1;
        GfMenuObject::sendEvent(acc.m_handle, event, 0.0f);
    }
}

void GfMenuObjMnu308MercenaryPlusRoot::fn_71004C48F0() {
    s_keepLayer = true;
}

void GfMenuObjMnu308MercenaryPlusRoot::initialize() {
    ui::UIObjectAcc acc(m_handle, "LAY_main");
    GfMenuObject::attachExternalCall(0x92, acc.m_handle);
    MainListener* listener = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) MainListener(this);
    listener->addRef();
    ui::UIEventManager::get()->registObjectListener(acc.m_handle, listener);
    if (listener != nullptr) {
        listener->release();
    }
    GfMenuObjMainMenu2::setCloseKeyEnable(false);
    GfMenuObject::initialize();
}

void GfMenuObjMnu308MercenaryPlusRoot::finalize() {
    GfMenuObject::finalize();
}

void GfMenuObjMnu308MercenaryPlusRoot::update(const fw::UpdateInfo& info) {
    m_seq.update(info);
    GfMenuObject::update(info);
}

void GfMenuObjMnu308MercenaryPlusRoot::MainListener::reciveEvent(const ui::EventData& event, unsigned int handle) {
    ui::UIObjectAcc acc(handle);
    switch (event.m_type) {
    case 1: {
        s_keepLayer = false;
        bool reward = false;
        for (unsigned int i = 0; i < GfDataMercenaries::getTeamNum(); i++) {
            GfDataMercenaries::Team* team = GfDataMercenaries::getTeamByIndex(i);
            if (team != nullptr && GfDataMercenaries::isTeamStateReward(team->m_teamId)) {
                reward = true;
                break;
            }
        }
        if (reward) {
            GfMenuObject::changeFSSubLayer(acc.m_handle, 2, 0x4E, true);
        } else {
            GfMenuObject::changeFSSubLayer(acc.m_handle, 2, 0x4C, true);
        }
        acc.setDispChild(false, "IMG_bg");
        acc.setDispChild(false, "IMG_bg_front");
        if (GfSound::get() != nullptr) {
            GfMenuSoundManager::fadeOutFieldBgm(0.5f);
            m_owner->m_bgm = GfMenuObjUtil::playBGM(22, false, fw::SoundCategory(17));
        } else {
            m_owner->m_bgm = SoundHandle::kNone;
        }
        break;
    }
    case 2:
        if (GfSound::get() != nullptr) {
            GfMenuSoundManager::fadeFieldBgm(1.0f, 0.5f);
            GfMenuObjUtil::stopBGM(m_owner->m_bgm, 1.0f);
            m_owner->m_bgm = SoundHandle::kNone;
        }
        acc.setTerm();
        GfMenuObjMainMenu2::setCloseKeyEnable(false);
        if (!s_keepLayer && !GfMenuObjMainMenu2::isOpenDirect() && event.m_param0 == 1) {
            GfMenuObject::returnFSSubLayer(m_owner);
        }
        if (GfMenuObjMainMenu2::isOpenDirect()) {
            GfMenuSoundManager::fadeInFieldBgm(1.0f);
            if (!s_keepLayer) {
                ui::UIObjectAcc owner(m_owner->m_handle);
                GfMenuObject::closeFSLayer(owner.m_handle, false, true);
            }
        }
        break;
    case 3:
        if (event.m_param0 == 1) {
            ui::UIObjectAcc bg(acc.m_handle, "IMG_bg");
            bg.setImageIndex(m_owner->m_bgImage);
            m_owner->m_seq.addJob(&GfMenuObjMnu308MercenaryPlusRoot::seqWaitBGStream);
        }
        break;
    default:
        UIObjectListener::reciveEvent(event, handle);
        break;
    case 0x21: {
        int image = event.m_param0;
        GfMenuObjUtil::CtrlParam param;
        param.m_methods = 1;
        param.m_time = 0.25f;
        param.m_eventId = 1;
        if (m_owner->m_bgImage == -1) {
            ui::UIObjectAcc bg(acc.m_handle, "IMG_bg");
            bg.setImageIndex(image);
            GfMenuObjUtil::startCtrl(acc.m_handle, param, "IMG_bg");
        } else {
            ui::UIObjectAcc front(acc.m_handle, "IMG_bg_front");
            front.setImageIndex(image);
            int ctrl = GfMenuObjUtil::startCtrl(acc.m_handle, param, "IMG_bg_front");
            GfMenuObject::hookCtrlEvent(acc.m_handle, ctrl);
        }
        m_owner->m_bgImage = image;
        m_owner->m_seq.clear();
        break;
    }
    case 0x22: {
        GfMenuObjUtil::CtrlParam param;
        param.m_methods = 2;
        param.m_time = 0.25f;
        param.m_eventId = 2;
        int ctrl = GfMenuObjUtil::startCtrl(acc.m_handle, param, "IMG_bg");
        GfMenuObject::hookCtrlEvent(acc.m_handle, ctrl);
        acc.setDispChild(false, "IMG_bg_front");
        break;
    }
    }
}

bool GfMenuObjMnu308MercenaryPlusRoot::seqWaitBGStream(float deltaTime) {
    ui::UIObjectAcc bg(m_handle, "IMG_bg");
    if (bg.isStreaming()) {
        return false;
    }
    ui::UIObjectAcc front(m_handle, "IMG_bg_front");
    front.setDisp(false);
    return true;
}

bool GfMenuObjMnu308MercenaryPlusStats::s_DispFlag[2];
// the twin's; lbl_71011B16C3
bool GfMenuObjMnu308MercenaryPlusStats::s_IraFrontMode;

GfMenuObjMnu308MercenaryPlusStats::GfMenuObjMnu308MercenaryPlusStats(unsigned int handle)
    : GfMenuObject(handle), m_paramLists(), m_ideaGraph(nullptr) {
    ui::UISelectObjList::CreateParam create;
    create.m_allocator = getAllocator(ALLOCATOR(0));
    m_paramLists[0] = ui::UISelectObjList::create(create);
    create = ui::UISelectObjList::CreateParam();
    create.m_allocator = getAllocator(ALLOCATOR(0));
    m_paramLists[1] = ui::UISelectObjList::create(create);
    s_IraFrontMode = false;
}

GfMenuObjMnu308MercenaryPlusStats::~GfMenuObjMnu308MercenaryPlusStats() {
    if (m_paramLists[0] != nullptr) {
        m_paramLists[0]->release();
        m_paramLists[0] = nullptr;
    }
    if (m_paramLists[1] != nullptr) {
        m_paramLists[1]->release();
        m_paramLists[1] = nullptr;
    }
    if (m_ideaGraph != nullptr) {
        m_ideaGraph->release();
        m_ideaGraph = nullptr;
    }
}

void GfMenuObjMnu308MercenaryPlusStats::openBlStatus(unsigned int eventKind, int eventIndex) {
    ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(0x93));
    if (acc.m_object != nullptr) {
        ui::EventData event;
        event.m_type = 0x21;
        event.m_param0 = eventKind;
        event.m_param1 = eventIndex;
        GfMenuObject::sendEvent(acc.searchChild("LAY_status_bl"), event, 0.0f);
        s_DispFlag[1] = true;
    }
}

void GfMenuObjMnu308MercenaryPlusStats::closeBlStatus() {
    ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(0x93));
    if (acc.m_object != nullptr) {
        ui::EventData event;
        event.m_type = 0x22;
        GfMenuObject::sendEvent(acc.searchChild("LAY_status_bl"), event, 0.0f);
        s_DispFlag[1] = false;
    }
}


void GfMenuObjMnu308MercenaryPlusStats::initialize() {
    ui::UIObjectAcc acc(m_handle, "LAY_main");
    GfMenuObject::attachExternalCall(0x93, acc.m_handle);
    MainListener* listener = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) MainListener(this);
    listener->addRef();
    ui::UIEventManager::get()->registObjectListener(acc.m_handle, listener);
    if (listener != nullptr) {
        listener->release();
    }
    CharStatusListener* dr = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) CharStatusListener(this);
    dr->addRef();
    ui::UIEventManager::get()->registObjectListener(acc.searchChild("LAY_status_dr"), dr);
    if (dr != nullptr) {
        dr->release();
    }
    CharStatusListener* bl = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) CharStatusListener(this);
    bl->addRef();
    ui::UIEventManager::get()->registObjectListener(acc.searchChild("LAY_status_bl"), bl);
    if (bl != nullptr) {
        bl->release();
    }
    GfMenuObject::initialize();
}

void GfMenuObjMnu308MercenaryPlusStats::finalize() {
    GfMenuReference::resetDriverVirtual();
    GfMenuReference::resetBladeVirtual();
    GfMenuObject::finalize();
}

void GfMenuObjMnu308MercenaryPlusStats::update(const fw::UpdateInfo& info) {
    GfMenuObject::update(info);
}

void GfMenuObjMnu308MercenaryPlusStats::MainListener::reciveEvent(const ui::EventData& event, unsigned int handle) {
    ui::UIObjectAcc acc(handle);
    switch (event.m_type) {
    case 1:
        GfMenuObject::disableInput(acc.m_handle);
        break;
    case 0x101: {
        // the object to move the input to, the selected index and the selection's kind (the names are not the
        // original's)
        unsigned int object = event.m_param0;
        int index = event.m_param1;
        int kind = event.m_param2;
        if (object != 0) {
            GfMenuObject::enableInput(acc.m_handle);
            if (kind == 1) {
                GfMenuObject::setupInputSelection(acc.m_handle, 0, index);
            }
        } else {
            GfMenuObject::disableInput(acc.m_handle);
        }
        GfMenuObject::migrateInput(acc.m_handle, object);
        break;
    }
    default:
        UIObjectListener::reciveEvent(event, handle);
        break;
    }
}

// updateBladeBase (0x71004CA890) is not written: the twin's body is 55 words off here, as it is in the twin

void GfMenuObjMnu308MercenaryPlusStats::setDrPageParamIra(unsigned int handle) {
    ui::UIObjectAcc acc(handle);
    GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_index_name_team"), 0x6D, 0, true);
    GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_index_name_tm_sk"), 0x6D, 0, true);
    GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_index_lv_team"), 0x1, 0, true);
    {
        GfMenuCharDataAdapter* dif =
            GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_index_lv_dif_team"), 0x1, 0, true);
        if (dif != nullptr) {
            dif->m_virtualMode = 1;
        }
    }
    GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_param_hp"), 0x0, 0, true);
    {
        GfMenuCharDataAdapter* now =
            GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_param_r_hp"), 0x0, 0, true);
        GfMenuCharDataAdapter* next =
            GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_param_l_hp"), 0x0, 0, true);
        if (next != nullptr) {
            next->m_virtualMode = 1;
        }
        GfMenuDiffAdapter::create(acc.searchChild("LAY_status_dr_param_now_hp"), now, next, 3, true);
        GfMenuDiffAdapter::create(acc.searchChild("LAY_status_dr_param_dif_hp"), now, next, 4, true);
        GfMenuDiffAdapter::create(acc.searchChild("TXT_status_dr_param_l_hp"), now, next, 1, true);
    }
    GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_param_str"), 0xD, 0, true);
    {
        GfMenuCharDataAdapter* now =
            GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_param_r_str"), 0xD, 0, true);
        GfMenuCharDataAdapter* next =
            GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_param_l_str"), 0xD, 0, true);
        if (next != nullptr) {
            next->m_virtualMode = 1;
        }
        GfMenuDiffAdapter::create(acc.searchChild("LAY_status_dr_param_now_str"), now, next, 3, true);
        GfMenuDiffAdapter::create(acc.searchChild("LAY_status_dr_param_dif_str"), now, next, 4, true);
        GfMenuDiffAdapter::create(acc.searchChild("TXT_status_dr_param_l_str"), now, next, 1, true);
    }
    GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_param_eth"), 0xE, 0, true);
    {
        GfMenuCharDataAdapter* now =
            GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_param_r_eth"), 0xE, 0, true);
        GfMenuCharDataAdapter* next =
            GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_param_l_eth"), 0xE, 0, true);
        if (next != nullptr) {
            next->m_virtualMode = 1;
        }
        GfMenuDiffAdapter::create(acc.searchChild("LAY_status_dr_param_now_eth"), now, next, 3, true);
        GfMenuDiffAdapter::create(acc.searchChild("LAY_status_dr_param_dif_eth"), now, next, 4, true);
        GfMenuDiffAdapter::create(acc.searchChild("TXT_status_dr_param_l_eth"), now, next, 1, true);
    }
    GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_param_dex"), 0xF, 0, true);
    {
        GfMenuCharDataAdapter* now =
            GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_param_r_dex"), 0xF, 0, true);
        GfMenuCharDataAdapter* next =
            GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_param_l_dex"), 0xF, 0, true);
        if (next != nullptr) {
            next->m_virtualMode = 1;
        }
        GfMenuDiffAdapter::create(acc.searchChild("LAY_status_dr_param_now_dex"), now, next, 3, true);
        GfMenuDiffAdapter::create(acc.searchChild("LAY_status_dr_param_dif_dex"), now, next, 4, true);
        GfMenuDiffAdapter::create(acc.searchChild("TXT_status_dr_param_l_dex"), now, next, 1, true);
    }
    GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_param_agl"), 0x10, 0, true);
    {
        GfMenuCharDataAdapter* now =
            GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_param_r_agl"), 0x10, 0, true);
        GfMenuCharDataAdapter* next =
            GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_param_l_agl"), 0x10, 0, true);
        if (next != nullptr) {
            next->m_virtualMode = 1;
        }
        GfMenuDiffAdapter::create(acc.searchChild("LAY_status_dr_param_now_agl"), now, next, 3, true);
        GfMenuDiffAdapter::create(acc.searchChild("LAY_status_dr_param_dif_agl"), now, next, 4, true);
        GfMenuDiffAdapter::create(acc.searchChild("TXT_status_dr_param_l_agl"), now, next, 1, true);
    }
    GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_param_lck"), 0x11, 0, true);
    {
        GfMenuCharDataAdapter* now =
            GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_param_r_lck"), 0x11, 0, true);
        GfMenuCharDataAdapter* next =
            GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_param_l_lck"), 0x11, 0, true);
        if (next != nullptr) {
            next->m_virtualMode = 1;
        }
        GfMenuDiffAdapter::create(acc.searchChild("LAY_status_dr_param_now_lck"), now, next, 3, true);
        GfMenuDiffAdapter::create(acc.searchChild("LAY_status_dr_param_dif_lck"), now, next, 4, true);
        GfMenuDiffAdapter::create(acc.searchChild("TXT_status_dr_param_l_lck"), now, next, 1, true);
    }
    GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_param_exp"), 0x13, 0, true);
    {
        GfMenuCharDataAdapter* now =
            GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_param_exp_n"), 0x14, 0, true);
        GfMenuCharDataAdapter* next =
            GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_param_l_exp_n"), 0x23, 0, true);
        GfMenuDiffAdapter::create(acc.searchChild("LAY_status_dr_param_now_exp_n"), now, next, 3, true);
        GfMenuDiffAdapter::create(acc.searchChild("LAY_status_dr_param_diff_exp_n"), now, next, 4, true);
    }
    GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_param_atk"), 0x7, 0, true);
    {
        GfMenuCharDataAdapter* now =
            GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_param_r_atk"), 0x7, 0, true);
        GfMenuCharDataAdapter* next =
            GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_param_l_atk"), 0x7, 0, true);
        if (next != nullptr) {
            next->m_virtualMode = 1;
        }
        GfMenuDiffAdapter::create(acc.searchChild("LAY_status_dr_param_now_atk"), now, next, 3, true);
        GfMenuDiffAdapter::create(acc.searchChild("LAY_status_dr_param_dif_atk"), now, next, 4, true);
        GfMenuDiffAdapter::create(acc.searchChild("TXT_status_dr_param_l_atk"), now, next, 1, true);
    }
    GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_param_pdef"), 0x4, 0, true);
    {
        GfMenuCharDataAdapter* now =
            GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_param_r_pdef"), 0x4, 0, true);
        GfMenuCharDataAdapter* next =
            GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_param_l_pdef"), 0x4, 0, true);
        if (next != nullptr) {
            next->m_virtualMode = 1;
        }
        GfMenuDiffAdapter::create(acc.searchChild("LAY_status_dr_param_now_pdef"), now, next, 3, true);
        GfMenuDiffAdapter::create(acc.searchChild("LAY_status_dr_param_dif_pdef"), now, next, 4, true);
        GfMenuDiffAdapter::create(acc.searchChild("TXT_status_dr_param_l_pdef"), now, next, 1, true);
    }
    GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_param_edef"), 0x5, 0, true);
    {
        GfMenuCharDataAdapter* now =
            GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_param_r_edef"), 0x5, 0, true);
        GfMenuCharDataAdapter* next =
            GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_param_l_edef"), 0x5, 0, true);
        if (next != nullptr) {
            next->m_virtualMode = 1;
        }
        GfMenuDiffAdapter::create(acc.searchChild("LAY_status_dr_param_now_edef"), now, next, 3, true);
        GfMenuDiffAdapter::create(acc.searchChild("LAY_status_dr_param_dif_edef"), now, next, 4, true);
        GfMenuDiffAdapter::create(acc.searchChild("TXT_status_dr_param_l_edef"), now, next, 1, true);
    }
    GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_param_cri"), 0x8, 0, true);
    {
        GfMenuCharDataAdapter* now =
            GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_param_r_cri"), 0x8, 0, true);
        GfMenuCharDataAdapter* next =
            GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_param_l_cri"), 0x8, 0, true);
        if (next != nullptr) {
            next->m_virtualMode = 1;
        }
        GfMenuDiffAdapter::create(acc.searchChild("LAY_status_dr_param_now_cri"), now, next, 3, true);
        GfMenuDiffAdapter::create(acc.searchChild("LAY_status_dr_param_dif_cri"), now, next, 4, true);
        GfMenuDiffAdapter::create(acc.searchChild("TXT_status_dr_param_l_cri"), now, next, 1, true);
    }
    GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_param_grd"), 0x6, 0, true);
    {
        GfMenuCharDataAdapter* now =
            GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_param_r_grd"), 0x6, 0, true);
        GfMenuCharDataAdapter* next =
            GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_param_l_grd"), 0x6, 0, true);
        if (next != nullptr) {
            next->m_virtualMode = 1;
        }
        GfMenuDiffAdapter::create(acc.searchChild("LAY_status_dr_param_now_grd"), now, next, 3, true);
        GfMenuDiffAdapter::create(acc.searchChild("LAY_status_dr_param_dif_grd"), now, next, 4, true);
        GfMenuDiffAdapter::create(acc.searchChild("TXT_status_dr_param_l_grd"), now, next, 1, true);
    }
    {
        mm::mtl::FixStr<32> name;
        for (int i = 1; i < 3; i++) {
            int slot = i - 1;
            name.format("TXT_status_dr_param_bl_name@%02d", i);
            GfMenuCharDataAdapter* blade = GfMenuCharDataAdapter::createFromReferenceBladeSet(acc.searchChild(name.m_str), 2, 0, slot, true);
            if (blade != nullptr) {
                name.format("LAY_status_dr_param_bl@%02d", i);
                blade->m_rowHandle = acc.searchChild(name.m_str);
            }
            name.format("TXT_status_dr_param_bl_comp@%02d", i);
            GfMenuCharDataAdapter::createFromReferenceBladeSet(acc.searchChild(name.m_str), 0x4D, 0, slot, true);
        }
    }
    {
        mm::mtl::FixStr<32> name;
        for (int i = 0; i < 4; i++) {
            name.format("TXT_status_dr_param_sp_name@%02d", i + 1);
            GfMenuCharDataAdapter* sp =
                GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild(name.m_str), 0x2B, 0, true);
            if (sp != nullptr) {
                sp->m_index = i;
                name.format("LAY_status_dr_param_sp@%02d", i + 1);
                sp->m_rowHandle = acc.searchChild(name.m_str);
            }
            name.format("TXT_status_dr_param_sp_cap@%02d", i + 1);
            GfMenuCharDataAdapter* cap =
                GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild(name.m_str), 0x2C, 0, true);
            if (cap != nullptr) {
                cap->m_index = i;
            }
            name.format("IMG_status_dr_param_sp_icon@%02d", i + 1);
            ui::UIObjectAcc icon(acc.m_handle, name.m_str);
            icon.setImageIndex(i + 1);
        }
    }
    {
        mm::mtl::FixStr<32> name;
        for (int i = 1; i < 4; i++) {
            int slot = i - 1;
            name.format("TXT_status_dr_group_eff@%02d", i);
            GfMenuCharDataAdapter* eff =
                GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild(name.m_str), 0x25, 0, true);
            if (eff != nullptr) {
                eff->m_index = slot;
                name.format("LAY_status_dr_group_eff@%02d", i);
                eff->m_rowHandle = acc.searchChild(name.m_str);
            }
            name.format("IMG_status_dr_group_eff_icon@%02d", i);
            GfMenuCharDataAdapter* icon =
                GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild(name.m_str), 0x27, 0, true);
            if (icon != nullptr) {
                icon->m_index = slot;
            }
            name.format("IMG_status_dr_param_sp_icon@%02d", i);
            ui::UIObjectAcc image(acc.m_handle, name.m_str);
            image.setImageIndex(i);
        }
    }
    {
        mm::mtl::FixStr<32> name;
        for (int i = 1; i < 4; i++) {
            int slot = i - 1;
            name.format("TXT_status_dr_param_acc_name@%02d", i);
            GfMenuItemAdapter* item =
                GfMenuItemAdapter::createFromReferenceDriverEquip(acc.searchChild(name.m_str), 0, 0, slot, true);
            if (item != nullptr) {
                item->m_subIndex = slot;
                name.format("LAY_status_dr_param_acc@%02d", i);
                item->m_rowHandle = acc.searchChild(name.m_str);
            }
            name.format("TXT_status_dr_param_acc_cap@%02d", i);
            GfMenuItemAdapter::createFromReferenceDriverEquip(acc.searchChild(name.m_str), 9, 0, slot, true);
            if (item != nullptr) {
                item->m_subIndex = slot;
            }
        }
    }
}

void GfMenuObjMnu308MercenaryPlusStats::setDrPageParam(unsigned int handle) {
    ui::UIObjectAcc acc(handle);
    GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_param_hp"), 0x0, 0, true);
    {
        GfMenuCharDataAdapter* now =
            GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_param_r_hp"), 0x0, 0, true);
        GfMenuCharDataAdapter* next =
            GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_param_l_hp"), 0x0, 0, true);
        if (next != nullptr) {
            next->m_virtualMode = 1;
        }
        GfMenuDiffAdapter::create(acc.searchChild("LAY_status_dr_param_now_hp"), now, next, 3, true);
        GfMenuDiffAdapter::create(acc.searchChild("LAY_status_dr_param_dif_hp"), now, next, 4, true);
        GfMenuDiffAdapter::create(acc.searchChild("TXT_status_dr_param_l_hp"), now, next, 1, true);
    }
    GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_param_str"), 0xD, 0, true);
    {
        GfMenuCharDataAdapter* now =
            GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_param_r_str"), 0xD, 0, true);
        GfMenuCharDataAdapter* next =
            GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_param_l_str"), 0xD, 0, true);
        if (next != nullptr) {
            next->m_virtualMode = 1;
        }
        GfMenuDiffAdapter::create(acc.searchChild("LAY_status_dr_param_now_str"), now, next, 3, true);
        GfMenuDiffAdapter::create(acc.searchChild("LAY_status_dr_param_dif_str"), now, next, 4, true);
        GfMenuDiffAdapter::create(acc.searchChild("TXT_status_dr_param_l_str"), now, next, 1, true);
    }
    GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_param_eth"), 0xE, 0, true);
    {
        GfMenuCharDataAdapter* now =
            GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_param_r_eth"), 0xE, 0, true);
        GfMenuCharDataAdapter* next =
            GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_param_l_eth"), 0xE, 0, true);
        if (next != nullptr) {
            next->m_virtualMode = 1;
        }
        GfMenuDiffAdapter::create(acc.searchChild("LAY_status_dr_param_now_eth"), now, next, 3, true);
        GfMenuDiffAdapter::create(acc.searchChild("LAY_status_dr_param_dif_eth"), now, next, 4, true);
        GfMenuDiffAdapter::create(acc.searchChild("TXT_status_dr_param_l_eth"), now, next, 1, true);
    }
    GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_param_dex"), 0xF, 0, true);
    {
        GfMenuCharDataAdapter* now =
            GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_param_r_dex"), 0xF, 0, true);
        GfMenuCharDataAdapter* next =
            GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_param_l_dex"), 0xF, 0, true);
        if (next != nullptr) {
            next->m_virtualMode = 1;
        }
        GfMenuDiffAdapter::create(acc.searchChild("LAY_status_dr_param_now_dex"), now, next, 3, true);
        GfMenuDiffAdapter::create(acc.searchChild("LAY_status_dr_param_dif_dex"), now, next, 4, true);
        GfMenuDiffAdapter::create(acc.searchChild("TXT_status_dr_param_l_dex"), now, next, 1, true);
    }
    GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_param_agl"), 0x10, 0, true);
    {
        GfMenuCharDataAdapter* now =
            GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_param_r_agl"), 0x10, 0, true);
        GfMenuCharDataAdapter* next =
            GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_param_l_agl"), 0x10, 0, true);
        if (next != nullptr) {
            next->m_virtualMode = 1;
        }
        GfMenuDiffAdapter::create(acc.searchChild("LAY_status_dr_param_now_agl"), now, next, 3, true);
        GfMenuDiffAdapter::create(acc.searchChild("LAY_status_dr_param_dif_agl"), now, next, 4, true);
        GfMenuDiffAdapter::create(acc.searchChild("TXT_status_dr_param_l_agl"), now, next, 1, true);
    }
    GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_param_lck"), 0x11, 0, true);
    {
        GfMenuCharDataAdapter* now =
            GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_param_r_lck"), 0x11, 0, true);
        GfMenuCharDataAdapter* next =
            GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_param_l_lck"), 0x11, 0, true);
        if (next != nullptr) {
            next->m_virtualMode = 1;
        }
        GfMenuDiffAdapter::create(acc.searchChild("LAY_status_dr_param_now_lck"), now, next, 3, true);
        GfMenuDiffAdapter::create(acc.searchChild("LAY_status_dr_param_dif_lck"), now, next, 4, true);
        GfMenuDiffAdapter::create(acc.searchChild("TXT_status_dr_param_l_lck"), now, next, 1, true);
    }
    GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_param_exp"), 0x13, 0, true);
    {
        GfMenuCharDataAdapter* now =
            GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_param_exp_n"), 0x14, 0, true);
        GfMenuCharDataAdapter* next =
            GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild("TXT_status_dr_param_l_exp_n"), 0x23, 0, true);
        GfMenuDiffAdapter::create(acc.searchChild("LAY_status_dr_param_now_exp_n"), now, next, 3, true);
        GfMenuDiffAdapter::create(acc.searchChild("LAY_status_dr_param_diff_exp_n"), now, next, 4, true);
    }
    {
        mm::mtl::FixStr<32> name;
        for (int i = 1; i < 4; i++) {
            int slot = i - 1;
            name.format("TXT_status_dr_param_bl_name@%02d", i);
            GfMenuCharDataAdapter* blade = GfMenuCharDataAdapter::createFromReferenceBladeSet(acc.searchChild(name.m_str), 2, 0, slot, true);
            if (blade != nullptr) {
                name.format("LAY_status_dr_param_bl@%02d", i);
                blade->m_rowHandle = acc.searchChild(name.m_str);
            }
            name.format("TXT_status_dr_param_bl_comp@%02d", i);
            GfMenuCharDataAdapter::createFromReferenceBladeSet(acc.searchChild(name.m_str), 0x4D, 0, slot, true);
            name.format("TXT_status_dr_param_bl_role@%02d", i);
            GfMenuCharDataAdapter::createFromReferenceBladeSet(acc.searchChild(name.m_str), 0x41, 0, slot, true);
        }
    }
    {
        mm::mtl::FixStr<32> name;
        {
            ui::UICtrlRadarGraph::Setting setting = {};
            m_ideaGraph = ui::UICtrlRadarGraph::create(acc.searchChild("POL_status_dr_idea_graph"), setting);
        }
        for (int i = 0; i < 4; i++) {
            name.format("TXT_status_dr_idea_lv@%02d", i + 1);
            GfMenuCharDataAdapter* lv = GfMenuCharDataAdapter::createFromReferenceDriver(acc.searchChild(name.m_str), 0x22, 0, true);
            if (lv != nullptr) {
                lv->m_index = i;
            }
            if (m_ideaGraph != nullptr) {
                m_ideaGraph->setNumberPlugin(i, acc.searchChild(name.m_str));
            }
            name.format("TXT_status_dr_idea_lv_index@%02d", i + 1);
            ui::UIObjectAcc index(acc.m_handle, name.m_str);
            if (index.m_object != nullptr) {
                ui::UIStr text(GfDataBdat::getFP(BDAT_menu_ideacollar_ms), i + 1);
                index.setText(text);
            }
        }
    }
}

void GfMenuObjMnu308MercenaryPlusStats::setBlPageParamIra(unsigned int handle) {
    ui::UIObjectAcc acc(handle);
    mm::mtl::FixStr<32> name;
    GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_name_role"), 0x41, 0, true);
    GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_atk"), 0x7, 0, true);
    {
        GfMenuCharDataAdapter* now =
            GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_r_atk"), 0x7, 0, true);
        GfMenuCharDataAdapter* next =
            GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_l_atk"), 0x7, 0, true);
        if (next != nullptr) {
            next->m_virtualMode = 1;
        }
        GfMenuDiffAdapter::create(acc.searchChild("LAY_status_bl_param_now_atk"), now, next, 3, true);
        GfMenuDiffAdapter::create(acc.searchChild("LAY_status_bl_param_dif_atk"), now, next, 4, true);
        GfMenuDiffAdapter::create(acc.searchChild("TXT_status_bl_param_l_atk"), now, next, 1, true);
    }
    GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_pdef"), 0x4, 0, true);
    {
        GfMenuCharDataAdapter* now =
            GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_r_pdef"), 0x4, 0, true);
        GfMenuCharDataAdapter* next =
            GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_l_pdef"), 0x4, 0, true);
        if (next != nullptr) {
            next->m_virtualMode = 1;
        }
        GfMenuDiffAdapter::create(acc.searchChild("LAY_status_bl_param_now_pdef"), now, next, 3, true);
        GfMenuDiffAdapter::create(acc.searchChild("LAY_status_bl_param_dif_pdef"), now, next, 4, true);
        GfMenuDiffAdapter::create(acc.searchChild("TXT_status_bl_param_l_pdef"), now, next, 1, true);
    }
    GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_edef"), 0x5, 0, true);
    {
        GfMenuCharDataAdapter* now =
            GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_r_edef"), 0x5, 0, true);
        GfMenuCharDataAdapter* next =
            GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_l_edef"), 0x5, 0, true);
        if (next != nullptr) {
            next->m_virtualMode = 1;
        }
        GfMenuDiffAdapter::create(acc.searchChild("LAY_status_bl_param_now_edef"), now, next, 3, true);
        GfMenuDiffAdapter::create(acc.searchChild("LAY_status_bl_param_dif_edef"), now, next, 4, true);
        GfMenuDiffAdapter::create(acc.searchChild("TXT_status_bl_param_l_edef"), now, next, 1, true);
    }
    GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_cri"), 0x8, 0, true);
    {
        GfMenuCharDataAdapter* now =
            GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_r_cri"), 0x8, 0, true);
        GfMenuCharDataAdapter* next =
            GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_l_cri"), 0x8, 0, true);
        if (next != nullptr) {
            next->m_virtualMode = 1;
        }
        GfMenuDiffAdapter::create(acc.searchChild("LAY_status_bl_param_now_cri"), now, next, 3, true);
        GfMenuDiffAdapter::create(acc.searchChild("LAY_status_bl_param_dif_cri"), now, next, 4, true);
        GfMenuDiffAdapter::create(acc.searchChild("TXT_status_bl_param_l_cri"), now, next, 1, true);
    }
    GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_grd"), 0x6, 0, true);
    {
        GfMenuCharDataAdapter* now =
            GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_r_grd"), 0x6, 0, true);
        GfMenuCharDataAdapter* next =
            GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_l_grd"), 0x6, 0, true);
        if (next != nullptr) {
            next->m_virtualMode = 1;
        }
        GfMenuDiffAdapter::create(acc.searchChild("LAY_status_bl_param_now_grd"), now, next, 3, true);
        GfMenuDiffAdapter::create(acc.searchChild("LAY_status_bl_param_dif_grd"), now, next, 4, true);
        GfMenuDiffAdapter::create(acc.searchChild("TXT_status_bl_param_l_grd"), now, next, 1, true);
    }
    GfMenuWeaponAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_name_wpn"), 0, 0, true);
    GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_txt_kzn_l"), 0x4E, 0, true);
    GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_txt_kzn_r"), 0x4F, 0, true);
    GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_ct"), 0x46, 0, true);
    {
        GfMenuCharDataAdapter* now =
            GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_r_ct"), 0x46, 0, true);
        GfMenuCharDataAdapter* next =
            GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_l_ct"), 0x46, 0, true);
        if (next != nullptr) {
            next->m_virtualMode = 1;
        }
        GfMenuDiffAdapter::create(acc.searchChild("LAY_status_bl_param_now_ct"), now, next, 3, true);
        GfMenuDiffAdapter::create(acc.searchChild("LAY_status_bl_param_dif_ct"), now, next, 4, true);
        GfMenuDiffAdapter::create(acc.searchChild("TXT_status_bl_param_l_ct"), now, next, 1, true);
    }
    GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_name_aff"), 0x4D, 0, true);
    GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_idx_buff"), 0x50, 0, true);
    GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_buff"), 0x51, 0, true);
    for (int i = 0; i < 4; i++) {
        name.format("TXT_status_bl_param_sp_name@%02d", i + 1);
        GfMenuCharDataAdapter* sp =
            GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild(name.m_str), 0x2B, 0, true);
        if (sp != nullptr) {
            sp->m_index = i;
            name.format("LAY_status_bl_param_sp@%02d", i + 1);
            sp->m_rowHandle = acc.searchChild(name.m_str);
        }
        name.format("TXT_status_bl_param_sp_cap@%02d", i + 1);
        GfMenuCharDataAdapter* cap =
            GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild(name.m_str), 0x2C, 0, true);
        if (cap != nullptr) {
            cap->m_index = i;
        }
        name.format("IMG_status_bl_param_sp_icon@%02d", i + 1);
        ui::UIObjectAcc icon(acc.m_handle, name.m_str);
        icon.setImageIndex(i + 1);
    }
    for (int i = 1; i < 4; i++) {
        int slot = i - 1;
        name.format("TXT_status_bl_param_btl_name@%02d", i);
        GfMenuCharDataAdapter* art =
            GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild(name.m_str), 0x32, 0, true);
        if (art != nullptr) {
            art->m_index = slot;
            name.format("LAY_status_bl_param_btl@%02d", i);
            art->m_rowHandle = acc.searchChild(name.m_str);
        }
        name.format("TXT_status_bl_param_btl_cap@%02d", i);
        GfMenuCharDataAdapter* cap =
            GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild(name.m_str), 0x33, 0, true);
        if (cap != nullptr) {
            cap->m_index = slot;
        }
        name.format("TXT_status_bl_param_btl_lv@%02d", i);
        GfMenuCharDataAdapter* lv =
            GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild(name.m_str), 0x34, 0, true);
        if (lv != nullptr) {
            lv->m_index = slot;
        }
    }
    for (int i = 1; i < 4; i++) {
        int slot = i - 1;
        name.format("TXT_status_bl_param_fs_name@%02d", i);
        GfMenuCharDataAdapter* art =
            GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild(name.m_str), 0x2F, 0, true);
        if (art != nullptr) {
            art->m_index = slot;
            name.format("LAY_status_bl_param_fs@%02d", i);
            art->m_rowHandle = acc.searchChild(name.m_str);
        }
        name.format("TXT_status_bl_param_fs_cap@%02d", i);
        GfMenuCharDataAdapter* cap =
            GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild(name.m_str), 0x30, 0, true);
        if (cap != nullptr) {
            cap->m_index = slot;
        }
        name.format("TXT_status_bl_param_fs_lv@%02d", i);
        GfMenuCharDataAdapter* lv =
            GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild(name.m_str), 0x31, 0, true);
        if (lv != nullptr) {
            lv->m_index = slot;
        }
    }
    for (int i = 1; i < 4; i++) {
        int slot = i - 1;
        name.format("TXT_status_bl_param_asc_name@%02d", i);
        GfMenuItemAdapter* item =
            GfMenuItemAdapter::createFromReferenceBladeEquip(acc.searchChild(name.m_str), 0, 0, slot, true);
        if (item != nullptr) {
            item->m_subIndex = slot;
            name.format("LAY_status_bl_param_asc@%02d", i);
            item->m_rowHandle = acc.searchChild(name.m_str);
        }
        name.format("TXT_status_bl_param_asc_cap@%02d", i);
        GfMenuItemAdapter::createFromReferenceBladeEquip(acc.searchChild(name.m_str), 9, 0, slot, true);
        if (item != nullptr) {
            item->m_subIndex = slot;
        }
    }
}

void GfMenuObjMnu308MercenaryPlusStats::setBlPageParam(unsigned int handle) {
    ui::UIObjectAcc acc(handle);
    mm::mtl::FixStr<32> name;
    GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_name_role"), 0x41, 0, true);
    GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_atk"), 0x7, 0, true);
    {
        GfMenuCharDataAdapter* now =
            GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_r_atk"), 0x7, 0, true);
        GfMenuCharDataAdapter* next =
            GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_l_atk"), 0x7, 0, true);
        if (next != nullptr) {
            next->m_virtualMode = 1;
        }
        GfMenuDiffAdapter::create(acc.searchChild("LAY_status_bl_param_now_atk"), now, next, 3, true);
        GfMenuDiffAdapter::create(acc.searchChild("LAY_status_bl_param_dif_atk"), now, next, 4, true);
        GfMenuDiffAdapter::create(acc.searchChild("TXT_status_bl_param_l_atk"), now, next, 1, true);
    }
    GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_pdef"), 0x4, 0, true);
    {
        GfMenuCharDataAdapter* now =
            GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_r_pdef"), 0x4, 0, true);
        GfMenuCharDataAdapter* next =
            GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_l_pdef"), 0x4, 0, true);
        if (next != nullptr) {
            next->m_virtualMode = 1;
        }
        GfMenuDiffAdapter::create(acc.searchChild("LAY_status_bl_param_now_pdef"), now, next, 3, true);
        GfMenuDiffAdapter::create(acc.searchChild("LAY_status_bl_param_dif_pdef"), now, next, 4, true);
        GfMenuDiffAdapter::create(acc.searchChild("TXT_status_bl_param_l_pdef"), now, next, 1, true);
    }
    GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_edef"), 0x5, 0, true);
    {
        GfMenuCharDataAdapter* now =
            GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_r_edef"), 0x5, 0, true);
        GfMenuCharDataAdapter* next =
            GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_l_edef"), 0x5, 0, true);
        if (next != nullptr) {
            next->m_virtualMode = 1;
        }
        GfMenuDiffAdapter::create(acc.searchChild("LAY_status_bl_param_now_edef"), now, next, 3, true);
        GfMenuDiffAdapter::create(acc.searchChild("LAY_status_bl_param_dif_edef"), now, next, 4, true);
        GfMenuDiffAdapter::create(acc.searchChild("TXT_status_bl_param_l_edef"), now, next, 1, true);
    }
    GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_cri"), 0x8, 0, true);
    {
        GfMenuCharDataAdapter* now =
            GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_r_cri"), 0x8, 0, true);
        GfMenuCharDataAdapter* next =
            GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_l_cri"), 0x8, 0, true);
        if (next != nullptr) {
            next->m_virtualMode = 1;
        }
        GfMenuDiffAdapter::create(acc.searchChild("LAY_status_bl_param_now_cri"), now, next, 3, true);
        GfMenuDiffAdapter::create(acc.searchChild("LAY_status_bl_param_dif_cri"), now, next, 4, true);
        GfMenuDiffAdapter::create(acc.searchChild("TXT_status_bl_param_l_cri"), now, next, 1, true);
    }
    GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_grd"), 0x6, 0, true);
    {
        GfMenuCharDataAdapter* now =
            GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_r_grd"), 0x6, 0, true);
        GfMenuCharDataAdapter* next =
            GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_l_grd"), 0x6, 0, true);
        if (next != nullptr) {
            next->m_virtualMode = 1;
        }
        GfMenuDiffAdapter::create(acc.searchChild("LAY_status_bl_param_now_grd"), now, next, 3, true);
        GfMenuDiffAdapter::create(acc.searchChild("LAY_status_bl_param_dif_grd"), now, next, 4, true);
        GfMenuDiffAdapter::create(acc.searchChild("TXT_status_bl_param_l_grd"), now, next, 1, true);
    }
    GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_power"), 0x37, 0, true);
    {
        GfMenuCharDataAdapter* now =
            GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_r_power"), 0x37, 0, true);
        GfMenuCharDataAdapter* next =
            GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_l_power"), 0x37, 0, true);
        if (next != nullptr) {
            next->m_virtualMode = 1;
        }
        GfMenuDiffAdapter::create(acc.searchChild("LAY_status_bl_param_now_power"), now, next, 3, true);
        GfMenuDiffAdapter::create(acc.searchChild("LAY_status_bl_param_dif_power"), now, next, 4, true);
        GfMenuDiffAdapter::create(acc.searchChild("TXT_status_bl_param_l_power"), now, next, 1, true);
    }
    GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("IMG_status_bl_param_rank"), 0x54, 0, true);
    GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("IMG_status_bl_param_rarity"), 0x55, 0, true);
    // Switch 2: this menu's blade page also shows the linked name (0x6F)
    GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_name_link"), 0x6F, 0, true);
    GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_name_owner"), 0x3D, 0, true);
    GfMenuWeaponAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_name_wpn"), 0, 0, true);
    GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_txt_kzn_l"), 0x4E, 0, true);
    GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_txt_kzn_r"), 0x4F, 0, true);
    GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_ct"), 0x46, 0, true);
    {
        GfMenuCharDataAdapter* now =
            GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_r_ct"), 0x46, 0, true);
        GfMenuCharDataAdapter* next =
            GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_l_ct"), 0x46, 0, true);
        if (next != nullptr) {
            next->m_virtualMode = 1;
        }
        GfMenuDiffAdapter::create(acc.searchChild("LAY_status_bl_param_now_ct"), now, next, 3, true);
        GfMenuDiffAdapter::create(acc.searchChild("LAY_status_bl_param_dif_ct"), now, next, 4, true);
        GfMenuDiffAdapter::create(acc.searchChild("TXT_status_bl_param_l_ct"), now, next, 1, true);
    }
    GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_name_aff"), 0x4D, 0, true);
    GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_idx_buff"), 0x50, 0, true);
    GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild("TXT_status_bl_param_buff"), 0x51, 0, true);
    for (int i = 0; i < 4; i++) {
        name.format("TXT_status_bl_param_sp_name@%02d", i + 1);
        GfMenuCharDataAdapter* sp =
            GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild(name.m_str), 0x2B, 0, true);
        if (sp != nullptr) {
            sp->m_index = i;
            name.format("LAY_status_bl_param_sp@%02d", i + 1);
            sp->m_rowHandle = acc.searchChild(name.m_str);
        }
        name.format("TXT_status_bl_param_sp_cap@%02d", i + 1);
        GfMenuCharDataAdapter* cap =
            GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild(name.m_str), 0x2C, 0, true);
        if (cap != nullptr) {
            cap->m_index = i;
        }
        name.format("IMG_status_bl_param_sp_icon@%02d", i + 1);
        ui::UIObjectAcc icon(acc.m_handle, name.m_str);
        icon.setImageIndex(i + 1);
    }
    for (int i = 1; i < 4; i++) {
        int slot = i - 1;
        name.format("TXT_status_bl_param_bs_name@%02d", i);
        GfMenuCharDataAdapter* skill =
            GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild(name.m_str), 0x2D, 0, true);
        if (skill != nullptr) {
            skill->m_index = slot;
            name.format("LAY_status_bl_param_bs@%02d", i);
            skill->m_rowHandle = acc.searchChild(name.m_str);
        }
        name.format("TXT_status_bl_param_bs_cap@%02d", i);
        GfMenuCharDataAdapter* cap =
            GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild(name.m_str), 0x2E, 0, true);
        if (cap != nullptr) {
            cap->m_index = slot;
        }
    }
    for (int i = 1; i < 4; i++) {
        int slot = i - 1;
        name.format("TXT_status_bl_param_btl_name@%02d", i);
        GfMenuCharDataAdapter* art =
            GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild(name.m_str), 0x32, 0, true);
        if (art != nullptr) {
            art->m_index = slot;
            name.format("LAY_status_bl_param_btl@%02d", i);
            art->m_rowHandle = acc.searchChild(name.m_str);
        }
        name.format("TXT_status_bl_param_btl_cap@%02d", i);
        GfMenuCharDataAdapter* cap =
            GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild(name.m_str), 0x33, 0, true);
        if (cap != nullptr) {
            cap->m_index = slot;
        }
        name.format("TXT_status_bl_param_btl_lv@%02d", i);
        GfMenuCharDataAdapter* lv =
            GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild(name.m_str), 0x34, 0, true);
        if (lv != nullptr) {
            lv->m_index = slot;
        }
    }
    for (int i = 1; i < 4; i++) {
        int slot = i - 1;
        name.format("TXT_status_bl_param_fs_name@%02d", i);
        GfMenuCharDataAdapter* art =
            GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild(name.m_str), 0x2F, 0, true);
        if (art != nullptr) {
            art->m_index = slot;
            name.format("LAY_status_bl_param_fs@%02d", i);
            art->m_rowHandle = acc.searchChild(name.m_str);
        }
        name.format("TXT_status_bl_param_fs_cap@%02d", i);
        GfMenuCharDataAdapter* cap =
            GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild(name.m_str), 0x30, 0, true);
        if (cap != nullptr) {
            cap->m_index = slot;
        }
        name.format("TXT_status_bl_param_fs_lv@%02d", i);
        GfMenuCharDataAdapter* lv =
            GfMenuCharDataAdapter::createFromReferenceBlade(acc.searchChild(name.m_str), 0x31, 0, true);
        if (lv != nullptr) {
            lv->m_index = slot;
        }
    }
    for (int i = 1; i < 4; i++) {
        int slot = i - 1;
        name.format("TXT_status_bl_param_asc_name@%02d", i);
        GfMenuItemAdapter* item =
            GfMenuItemAdapter::createFromReferenceBladeEquip(acc.searchChild(name.m_str), 0, 0, slot, true);
        if (item != nullptr) {
            item->m_subIndex = slot;
            name.format("LAY_status_bl_param_asc@%02d", i);
            item->m_rowHandle = acc.searchChild(name.m_str);
        }
        name.format("TXT_status_bl_param_asc_cap@%02d", i);
        GfMenuItemAdapter::createFromReferenceBladeEquip(acc.searchChild(name.m_str), 9, 0, slot, true);
        if (item != nullptr) {
            item->m_subIndex = slot;
        }
    }
}

void GfMenuObjMnu308MercenaryPlusStats::updateDriverBase(unsigned int id) {
    bool sk = id == 4 || id == 5;
    ui::UIObjectAcc index(m_handle, "LAY_status_dr_index");
    ui::UIObjectAcc indexSk(m_handle, "LAY_status_dr_index_sk");
    ui::UIObjectAcc base(m_handle, "IMG_status_dr_base");
    ui::UIObjectAcc baseSk(m_handle, "IMG_status_dr_base_sk");
    index.setDisp(!sk);
    base.setDisp(!sk);
    indexSk.setDisp(sk);
    baseSk.setDisp(sk);
}
}  // namespace gf
