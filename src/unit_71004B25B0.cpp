// gf::GfMenuObjMnu305EnemyStatus (layout "mnu305_enemystatus"; it follows GfMenuObjMnu300Bonus's unit,
// unit_71004B01E0)
#include "classes/gf/unit_71004B01E0.h"
#include "classes/gf/GfMenuObject.h"
#include "classes/ui/UIManager.h"
#include "classes/ui/UIObjectAcc.h"
#include "ui/EventData.h"
#include "gf/FileStaticVec3.h"  // Switch 2: this unit constructs its two constants

namespace gf {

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

void GfMenuObjMnu305EnemyStatus::TUnk_E39D50::reciveEvent(const ui::EventData& event, unsigned int handle) {
    ui::UIObjectAcc acc(handle);
    switch (event.m_type) {
    case 1:
        acc.setDisp(false);
        break;
    case 0xD: {
            int value = event.m_param0;
            if (event.m_param1 == 1) {
                if (value == 5) {
                    acc.setAddColor("white");
                    GfMenuObjUtil::CtrlParam param;
                    param.m_methods = 0x4000000;
                    param.m_time = 0.5f;
                    param.m_color = GfMenuObjUtil::getPresetColor("black");
                    GfMenuObjUtil::startCtrl(acc.m_handle, param, nullptr);
                }
            } else if (event.m_param1 == 2) {
                ui::UIObjectAcc suspend(acc.m_handle, "LAY_elem_time_suspend");
                if (value == 5) {
                    suspend.setDisp(true);
                    suspend.setAlpha(0.0f);
                    GfMenuObjUtil::CtrlParam param;
                    param.m_methods = 4;
                    param.m_time = 0.5f;
                    param.m_alpha = 1.0f;
                    param.m_reserve = true;
                    param.m_curve = 3;
                    m_owner->m_ctrl = GfMenuObjUtil::startCtrl(suspend.m_handle, param, nullptr);
                } else if (m_owner->m_ctrl != -1) {
                    GfMenuObjUtil::stopCtrl(m_owner->m_ctrl);
                    m_owner->m_ctrl = -1;
                    suspend.setDisp(false);
                }
            }
        break;
    }
    default:
        ui::UIObjectListener::reciveEvent(event, handle);
        break;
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
