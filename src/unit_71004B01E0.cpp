#include "classes/gf/unit_71004B01E0.h"
#include "classes/gf/GfMenuWaveBattleAdapter.h"
#include "classes/gf/unit_710054C580.h"
#include "classes/gf/GfAllocator.h"
#include "classes/ui/UIEventManager.h"
#include "gf/GfMenuObjUtil.h"
#include "mm/mtl/FixStr.h"
#include "classes/gf/GfMenuObject.h"
#include "classes/ui/UIManager.h"
#include "classes/ui/UIObjectAcc.h"
#include "ui/EventData.h"
#include "gf/FileStaticVec3.h"   // Switch 2: this unit constructs its two constants

namespace gf {

GfMenuObjMnu300Bonus::GfMenuObjMnu300Bonus(unsigned int handle)
    : GfMenuObject(handle), m_main(0), m_powerTexts(getAllocator(ALLOCATOR(0))),
      m_armorTexts(getAllocator(ALLOCATOR(0))), m_hasteTexts(getAllocator(ALLOCATOR(0))) {
    m_textFade.m_methods = 0x10000000;
    m_textFade.m_motionLib = "cmn_fade_emotion";
    m_textFade.m_motion = "fade_in_select";
    m_textFade.m_startFlags = 8;
    m_textFade.m_setDefault = true;
    m_fadeIn.m_methods = 0x10000000;
    m_fadeIn.m_motionLib = "cmn_fade_motion_lr";
    m_fadeIn.m_motion = "fade_in_l";
    m_fadeIn.m_startFlags = 8;
    m_fadeIn.m_setDefault = true;
    m_fadeOut.m_methods = 0x10000000;
    m_fadeOut.m_motionLib = "cmn_fade_motion_lr";
    m_fadeOut.m_motion = "fade_out_l";
    m_fadeOut.m_setDefault = true;
    m_fadeOut.m_startFlags = 10;
}

void GfMenuObjMnu300Bonus::initialize() {
    ui::UIObjectAcc acc(m_handle);
    m_main = acc.searchChild("LAY_main");
    ui::UIObjectAcc main(m_main);
    if (main.m_object != nullptr) {
        MainListener* listener = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) MainListener(this);
        listener->addRef();
        ui::UIEventManager::get()->registObjectListener(m_main, listener);
        if (listener != nullptr) {
            listener->release();
        }
        GfMenuObject::attachExternalCall(0x87, m_main);
        static const char* const numNames[3] = {"TXT_power_num", "TXT_armor_num", "TXT_haste_num"};
        for (int i = 0; i < 3; i++) {
            GfMenuWaveBattleAdapter::create(main.searchChild(numNames[i]), i, true, nullptr);
        }
        if (unsigned int text = main.searchChild("TXT_power_num")) {
            m_powerTexts.push_back(text);
        }
        if (unsigned int text = main.searchChild("TXT_power_unit")) {
            m_powerTexts.push_back(text);
        }
        if (unsigned int text = main.searchChild("TXT_armor_num")) {
            m_armorTexts.push_back(text);
        }
        if (unsigned int text = main.searchChild("TXT_armor_unit")) {
            m_armorTexts.push_back(text);
        }
        if (unsigned int text = main.searchChild("TXT_haste_num")) {
            m_hasteTexts.push_back(text);
        }
        if (unsigned int text = main.searchChild("TXT_haste_unit")) {
            m_hasteTexts.push_back(text);
        }
        unsigned int powerGauge = main.searchChild("IMG_power_gauge_gauge");
        unsigned int armorGauge = main.searchChild("IMG_armor_gauge_gauge");
        unsigned int hasteGauge = main.searchChild("IMG_haste_gauge_gauge");
        {
            ui::UIObjectAcc gauge(powerGauge);
            if (gauge.m_object != nullptr) {
                gauge.startAnimation("progress_ctrl", true);
            }
        }
        {
            ui::UIObjectAcc gauge(armorGauge);
            if (gauge.m_object != nullptr) {
                gauge.startAnimation("progress_ctrl", true);
            }
        }
        {
            ui::UIObjectAcc gauge(hasteGauge);
            if (gauge.m_object != nullptr) {
                gauge.startAnimation("progress_ctrl", true);
            }
        }
        static const char* const subNames[3] = {"IMG_power_gauge_sub%d", "IMG_armor_gauge_sub%d", "IMG_haste_gauge_sub%d"};
        mm::mtl::FixStr<32> name;
        for (int level = 1; level <= 3; level++) {
            for (int i = 0; i < 3; i++) {
                name.format(subNames[i], level);
                m_subGauges[i][level - 1].setup(main.searchChild(name.m_str), level);
            }
        }
        GfMenuWaveBattleAdapter::create(powerGauge, 3, true, [this](int value) {
            for (int level = 0; level < 3; level++) {
                m_subGauges[0][level].setValue(value);
            }
        });
        GfMenuWaveBattleAdapter::create(armorGauge, 4, true, [this](int value) {
            for (int level = 0; level < 3; level++) {
                m_subGauges[1][level].setValue(value);
            }
        });
        GfMenuWaveBattleAdapter::create(hasteGauge, 5, true, [this](int value) {
            for (int level = 0; level < 3; level++) {
                m_subGauges[2][level].setValue(value);
            }
        });
        GfMenuWaveBattleAdapter::create(main.searchChild("LAY_power"), 6, true, [this](int) {
            for (unsigned int text : m_powerTexts) {
                GfMenuObjUtil::startCtrl(text, m_textFade, nullptr);
            }
        });
        GfMenuWaveBattleAdapter::create(main.searchChild("LAY_armor"), 7, true, [this](int) {
            for (unsigned int text : m_armorTexts) {
                GfMenuObjUtil::startCtrl(text, m_textFade, nullptr);
            }
        });
        GfMenuWaveBattleAdapter::create(main.searchChild("LAY_haste"), 8, true, [this](int) {
            for (unsigned int text : m_hasteTexts) {
                GfMenuObjUtil::startCtrl(text, m_textFade, nullptr);
            }
        });
        GfMenuObject::hookAnimationEvent(main.m_handle, 0, 0);
    }
    GfMenuObject::initialize();
}

void GfMenuObjMnu300Bonus::finalize() {
    GfMenuObject::finalize();
}

void GfMenuObjMnu300Bonus::update(const fw::UpdateInfo& info) {
    for (int level = 0; level < 3; level++) {
        for (int i = 0; i < 3; i++) {
            m_subGauges[i][level].m_seq.update(info);
        }
    }
    GfMenuObject::update(info);
}

void GfMenuObjMnu300Bonus::MainListener::reciveEvent(const ui::EventData& event, unsigned int handle) {
    ui::UIObjectAcc acc(handle);
    switch (event.m_type) {
    case 1:
        acc.setDisp(false);
        m_open = 0;
        break;
    case 2:
        GfMenuObject::termCallContext(handle);
        acc.setTerm();
        break;
    case 3:
    case 0xC:
        if (m_open == 0) {
            acc.setDisp(false);
            GfMenuObject::termCallContext(handle);
        }
        break;
    case 0x21:
        acc.setDisp(true);
        GfMenuObjUtil::startCtrl(acc.m_handle, m_owner->m_fadeIn, nullptr);
        m_open = 1;
        break;
    case 0x22:
        GfMenuObjUtil::startCtrl(acc.m_handle, m_owner->m_fadeOut, nullptr);
        m_open = 0;
        GfMenuObject::termCallContext(handle);
        break;
    case 0x100:
        m_owner->fn_71004B1510();
        break;
    default:
        UIObjectListener::reciveEvent(event, handle);
        break;
    }
}

void GfMenuObjMnu300Bonus::fn_71004B1510() {
    for (int level = 0; level < 3; level++) {
        for (int i = 0; i < 3; i++) {
            m_subGauges[i][level].reset();
        }
    }
}

void GfMenuObjMnu300Bonus::fn_71004B16D0(GfMenuCallContext* context) {
    unsigned int handle = GfMenuObject::getAttachedObject(0x87);
    ui::UIObjectAcc acc(handle);
    if (acc.m_object != nullptr && !acc.isTerm()) {
        GfMenuObject::startCallContext(context, 0x87, handle);
        ui::EventData event;
        event.m_type = 0x21;
        GfMenuObject::sendEvent(handle, event, 0.0f);
    }
}

void GfMenuObjMnu300Bonus::fn_71004B1760() {
    unsigned int handle = GfMenuObject::getAttachedObject(0x87);
    ui::UIObjectAcc acc(handle);
    if (acc.m_object != nullptr && !acc.isTerm()) {
        ui::EventData event;
        event.m_type = 0x22;
        GfMenuObject::sendEvent(handle, event, 0.0f);
    }
}

void GfMenuObjMnu300Bonus::fn_71004B17E0() {
    unsigned int handle = GfMenuObject::getAttachedObject(0x87);
    ui::UIObjectAcc acc(handle);
    if (acc.m_object != nullptr && !acc.isTerm()) {
        ui::EventData event;
        event.m_type = 0x100;
        GfMenuObject::sendEvent(handle, event, 0.0f);
    }
}

GfMenuObjMnu300Bonus::SubGauge::SubGauge() : m_handle(0), m_level(0), m_value(0), m_ctrl(-1), m_seq(this) {}

GfMenuObjMnu300Bonus::SubGauge::~SubGauge() {}

bool GfMenuObjMnu300Bonus::SubGauge::fn_71004B18C0(float deltaTime) {
    GfWaveBattleSoundCtrl* sound = GfGameWaveBattle::sys()->fn_710054D6B0();
    switch (m_level) {
    case 1:
        sound->fn_710056F260(27);
        break;
    case 2:
        sound->fn_710056F260(28);
        break;
    case 3:
        sound->fn_710056F260(29);
        break;
    }
    GfMenuObjUtil::CtrlParam param;
    param.m_methods = 0x10000000;
    param.m_motionLib = "cmn_fade_motion_zoom_2";
    param.m_motion = "fade_in";
    param.m_setDefault = true;
    m_ctrl = GfMenuObjUtil::startCtrl(m_handle, param, nullptr);
    return true;
}

bool GfMenuObjMnu300Bonus::SubGauge::fn_71004B1970(float deltaTime) {
    if (m_ctrl != -1) {
        if (GfMenuObjUtil::isBusyCtrl(m_ctrl)) {
            return false;
        }
        m_ctrl = -1;
    }
    return true;
}

bool GfMenuObjMnu300Bonus::SubGauge::fn_71004B19C0(float deltaTime) {
    GfMenuObjUtil::CtrlParam param;
    param.m_methods = 0x10000000;
    param.m_motionLib = "cmn_fade_motion_zoom_2";
    param.m_motion = "fade_out";
    param.m_setDefault = true;
    param.m_startFlags = 10;
    m_ctrl = GfMenuObjUtil::startCtrl(m_handle, param, nullptr);
    return true;
}


GfMenuObjMnu305EnemyStatus::GfMenuObjMnu305EnemyStatus(unsigned int handle)
    : GfMenuObject(handle), m_target(reinterpret_cast<GF_OBJ_HANDLE*>(-1)), m_adapters(), m_active(false), m_ctrl(-1),
      m_elemCount(0), m_elemSlot(), m_elemOffsets{m_elemOffsets1, m_elemOffsets2, m_elemOffsets3}, m_indicator() {}

GfMenuObjMnu305EnemyStatus::~GfMenuObjMnu305EnemyStatus() {}

void GfMenuObjMnu305EnemyStatus::finalize() {
    GfMenuObject::finalize();
}

void GfMenuObjMnu305EnemyStatus::fn_71004B2670() {
    unsigned int handle = GfMenuObject::getAttachedObject(0x8C);
    bool exists = ui::UIObjectAcc(handle).m_object != nullptr;
    if (exists) {
        bool term = ui::UIObjectAcc(handle).isTerm();
        if (!term) {
            ui::EventData event;
            event.m_type = 0x102;
            ui::UIManager::get()->requestObjectEvent(handle, event, 0.0f);
        }
    }
}

void GfMenuObjMnu305EnemyStatus::fn_71004B2710() {
    unsigned int handle = GfMenuObject::getAttachedObject(0x8C);
    bool exists = ui::UIObjectAcc(handle).m_object != nullptr;
    if (exists) {
        bool term = ui::UIObjectAcc(handle).isTerm();
        if (!term) {
            ui::EventData event;
            event.m_type = 0x103;
            ui::UIManager::get()->requestObjectEvent(handle, event, 0.0f);
        }
    }
}

void GfMenuObjMnu305EnemyStatus::fn_71004B27B0(bool disp) {
    ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(0x8D));
    if (acc.m_object != nullptr && !acc.isTerm()) {
        acc.setDisp(disp);
    }
}

void GfMenuObjMnu305EnemyStatus::fn_71004B2820(unsigned int value) {
    unsigned int handle = GfMenuObject::getAttachedObject(0x8C);
    bool exists = ui::UIObjectAcc(handle).m_object != nullptr;
    if (exists) {
        bool term = ui::UIObjectAcc(handle).isTerm();
        if (!term) {
            ui::EventData event;
            event.m_type = 0x105;
            event.m_param0 = value;
            ui::UIManager::get()->requestObjectEvent(handle, event, 0.0f);
        }
    }
}

bool GfMenuObjMnu305EnemyStatus::Indicator::fn_71004B4550(float) {
    ui::UIObjectAcc acc(m_handle);
    if (acc.m_object != nullptr) {
        acc.setDisp(true);
        acc.startAnimation("down_loop", false);
    }
    return true;
}

bool GfMenuObjMnu305EnemyStatus::Indicator::fn_71004B45B0(float) {
    ui::UIObjectAcc acc(m_handle);
    if (acc.m_object != nullptr) {
        acc.setDisp(true);
        acc.startAnimation("recover", false);
    }
    return true;
}

bool GfMenuObjMnu305EnemyStatus::Indicator::fn_71004B4610(float) {
    ui::UIObjectAcc acc(m_handle);
    if (acc.m_object != nullptr && acc.isPlayingAnimation()) {
        return false;
    }
    return true;
}

bool GfMenuObjMnu305EnemyStatus::Indicator::fn_71004B4670(float) {
    ui::UIObjectAcc acc(m_handle);
    if (acc.m_object != nullptr) {
        acc.setDisp(false);
        acc.stopAnimation();
    }
    return true;
}

}  // namespace gf
