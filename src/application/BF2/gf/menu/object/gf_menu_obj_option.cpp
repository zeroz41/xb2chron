#include "gf/SDataOption.h"
#include "gf/GfGameUtilSaveData.h"
#include "classes/gf/GfMenuObjOption.h"
#include "classes/gf/GfMenuObjOption/MainListener.h"
#include "classes/gf/GfMenuObjOption/SubMenuListener.h"
#include "classes/gf/GfMenuObjOption/ItemListListener.h"
#include "classes/gf/GfMenuObjOption/ItemSettingListener.h"
#include "mm/mtl/FixStr.h"
#include "plugin/Bdat.h"
#include "gf/GfMenuObjUtil.h"
#include "gf/GfReqCommand.h"
#include "classes/gf/GfReqManager.h"
#include "classes/gf/GfMenuObjFade.h"
#include "classes/gf/GfMenuObjMainMenu2.h"
#include "classes/gf/GfMenuObjOperationInfo.h"
#include "classes/gf/GfMenuCallContext.h"
#include "classes/gf/GfGameManager.h"
#include "classes/gf/GfMenuManager.h"
#include "classes/gf/GfDataBdat.h"
#include "classes/ui/UIObjectAcc.h"
#include "classes/ui/UISelectObjList.h"
#include "classes/ui/UICtrlCursorSelect.h"
#include "ui/UIStr.h"
#include "ui/EventData.h"
#include "gf/GfGameUtil.h"
#include "gf/GfGameUtilDiff.h"
#include "classes/gf/GfEvent.h"
#include "gf/FileStaticVec3.h"   // Switch 2: these units construct its two constants

namespace gf {

namespace {
// Proposed names, not the original's: the symbols leave them unnamed (lbl_7100B63DC0; the compiler merges the two, s_difficultyListAll at +8).
// The difficulty values GfMenuObjOption's statics list: 2 of them, or 4 once the game is cleared or the save data
// allows it
int s_difficultyList[2] = {1, 0};
int s_difficultyListAll[4] = {1, 0, 2, 4};
}  // namespace

GfMenuObjOption::GfMenuObjOption(unsigned int handle)
    : GfMenuObject(handle), m_mainList(nullptr), m_itemList(nullptr), m_cursor(nullptr), m_capBdat(nullptr),
      m_infoHandle(0), m_settingHandle(0), m_callContext(nullptr), m_seq(this), m_flag3F0(false), m_saveReq(-1),
      m_byte3F8(false), m_guideFlag(false), m_category(-1), m_flag3FB(false), m_flag3FC(false) {
    m_callContext = GfMenuCallContext::create();
}

GfMenuObjOption::~GfMenuObjOption() {
    if (m_callContext != nullptr) {
        m_callContext->release();
        m_callContext = nullptr;
    }
    if (m_cursor != nullptr) {
        m_cursor->release();
        m_cursor = nullptr;
    }
    if (m_itemList != nullptr) {
        m_itemList->release();
        m_itemList = nullptr;
    }
    if (m_mainList != nullptr) {
        m_mainList->release();
        m_mainList = nullptr;
    }
}

void GfMenuObjOption::finalize() {
    GfMenuObject::finalize();
}

void GfMenuObjOption::update(const fw::UpdateInfo& info) {
    m_seq.update(info);
    GfMenuObject::update(info);
}

void GfMenuObjOption::dispItemBase(unsigned int category, unsigned int index, bool disp) {
    mm::mtl::FixStr<32> name;
    switch (category) {
    case 0:
        name.format("IMG_cam_item_base@%02d", index + 1);
        break;
    case 1:
        name.format("IMG_snd_item_base@%02d", index + 1);
        break;
    case 2:
        name.format("IMG_dis_item_base@%02d", index + 1);
        break;
    case 3:
        name.format("IMG_gam_item_base@%02d", index + 1);
        break;
    case 4:
        name.format("IMG_gam_dlc_item_base@%02d", index + 1);
        break;
    case 5:
        name.format("IMG_dif_item_base@%02d", index + 1);
        break;
    }
    ui::UIObjectAcc acc(m_handle, name.m_str);
    acc.setAlpha(disp ? 1.0f : 0.0f);
}

void GfMenuObjOption::updateInfo(unsigned int index) {
    ui::UIObjectAcc acc(m_infoHandle);
    if (acc.m_object != nullptr) {
        acc.setText(ui::UIStr(GfDataBdat::getFP(BDAT_menu_option_cap_ms), (unsigned short)Bdat::getVal(m_capBdat, "cap_id", index + 1)));
    }
}

void GfMenuObjOption::MainListener::reciveEvent(ui::EventData const& event, unsigned int handle) {
    ui::UIObjectAcc acc(handle);
    if (event.m_type == 2) {
        SDataOption* save = GfGameUtilSaveData::getValidOptionData();
        if (m_owner->m_category != -1) {
            convLevelListToOptionData(m_owner->m_category, m_owner->m_levels, m_owner->m_option);
        }
        float scale = GfMenuObjUtil::isValidExpansion(3) ? 0.9375f : 0.875f;
        m_owner->m_option.m_soundUi.m_volume[0] = scale * m_owner->m_option.m_soundUi.m_volume[1];
        m_owner->m_option.m_soundUi.m_volume[3] = m_owner->m_option.m_soundUi.m_volume[0];
        m_owner->m_option.m_soundUi.m_volume[4] = m_owner->m_option.m_soundUi.m_volume[2];
        m_owner->m_option.m_soundUi.m_volume[9] = m_owner->m_option.m_soundUi.m_volume[8];
        m_owner->m_option.m_soundUi.m_volume[6] = m_owner->m_option.m_soundUi.m_volume[5];
        m_owner->m_option.m_soundUi.m_volume[12] = m_owner->m_option.m_soundUi.m_volume[11];
        const SDataOption& option = m_owner->m_option;
        bool dirty = false;
        for (int i = 0; i < 8; i++) {
            if (save->m_settings[i] != option.m_settings[i]) {
                dirty = true;
                break;
            }
        }
        if (!dirty) {
            dirty = save->m_soundUi.isDirty(option.m_soundUi);
        }
        GfGameUtilDiff::setCustomFollow(m_owner->m_option);
        unsigned int type = 2;
        if (dirty) {
            *save = m_owner->m_option;
            GfGameUtilSaveData::flushOptionSaveData();
            if (!m_owner->m_byte3F8) {
                GfEvent::callOrbParam(1001, 0);
                GfEvent::callOrbParam(1002, 0);
                GfMenuObjOption::fn_71004EBA60();
            }
            m_owner->m_seq.clear();
            m_owner->m_seq.addJob(&GfMenuObjOption::seqSave);
            m_owner->m_seq.addJob(&GfMenuObjOption::seqSaveWait);
            type = 0;
        }
        GfMenuObjUtil::setCommonFadeOut(acc.m_handle, type, 0);
    } else if (event.m_type == 3) {
        if (event.m_param0 == 2) {
            GfMenuObject::termCallContext(acc.m_handle);
            acc.setTerm();
        }
    } else {
        UIObjectListener::reciveEvent(event, handle);
    }
}

bool GfMenuObjOption::seqSave(float deltaTime) {
    ui::UIObjectAcc acc(m_handle, "LAY_submenu");
    GfMenuObject::disableInput(acc.m_handle);
    GfMenuObjMainMenu2::setCloseKeyEnable(false);
    m_saveReq = GfReqCommand::reqSaveOption();
    GfMenuObjFade::dispSaving(true, 0);
    return true;
}

bool GfMenuObjOption::seqSaveWait(float deltaTime) {
    if (GfReqManager::isValid(m_saveReq)) {
        return false;
    }
    {
        GfMenuObjFade::dispSaving(false, 0);
        m_saveReq = -1;
        ui::UIObjectAcc main(m_handle, "LAY_main");
        GfMenuObject::termCallContext(main.m_handle);
        main.setTerm();
        GfMenuObjMainMenu2::setCloseKeyEnable(true);
        ui::UIObjectAcc submenu(m_handle, "LAY_submenu");
        GfMenuObject::enableInput(submenu.m_handle);
    }
    return true;
}

void GfMenuObjOption::SubMenuListener::reciveEvent(ui::EventData const& event, unsigned int handle) {
    ui::UIObjectAcc acc(handle);
    switch (event.m_type) {
    case 1:
        acc.setDisp(false);
        GfMenuObject::disableInput(acc.m_handle);
        m_termOnClose = 0;
        break;
    default:
        UIObjectListener::reciveEvent(event, handle);
        break;
    case 3:
        if (event.m_param0 != 0) {
            if (event.m_param0 == 1) {
                GfMenuObject::enableInput(acc.m_handle);
            } else {
                acc.setDisp(false);
                if (m_termOnClose == 1) {
                    acc.setTerm();
                }
            }
        }
        break;
    case 6: {
        int index = event.m_param0;
        if (index == -1) {
            break;
        }
        int prev = event.m_param1;
        bool hasPrev = prev != -1;
        mm::mtl::FixStr<32> name;
        if (hasPrev) {
            name.format("IMG_submenu_item_sel@%02d", prev + 1);
            acc.setDispChild(false, name.m_str);
        }
        name.format("IMG_submenu_item_sel@%02d", index + 1);
        acc.setDispChild(true, name.m_str);
        m_owner->m_mainList->setIndex(index);
        {
            GfMenuObjUtil::CtrlParam param;
            param.m_methods = 0x10000000;
            param.m_motionLib = "cmn_fade_emotion";
            param.m_setDefault = true;
            param.m_motion = "fade_in_select";
            GfMenuObjUtil::startCtrl(m_owner->m_mainList->getSelectObject(), param, nullptr);
        }
        {
            ui::UIObjectAcc owner(m_owner->m_handle);
            ui::UIObjectAcc indexText(acc.m_handle, "TXT_submenu_index");
            ui::UIObjectAcc infoText(acc.m_handle, "TXT_submenu_info");
            unsigned int child;
            unsigned short msg = 0;
            switch (index) {
            case 0:
                child = owner.searchChild("TXT_cam_index");
                msg = 0x12;
                break;
            case 1:
                child = owner.searchChild("TXT_snd_index");
                msg = 0x13;
                break;
            case 2:
                child = owner.searchChild("TXT_dis_index");
                msg = 0x14;
                break;
            case 3:
                child = owner.searchChild("TXT_gam_index");
                msg = 0x15;
                break;
            case 4:
                child = owner.searchChild("TXT_gam_dlc_index");
                msg = 0x15;
                break;
            case 5:
                child = owner.searchChild("TXT_dif_index");
                msg = 0x15;
                break;
            }
            if (child != 0) {
                ui::UIObjectAcc text(child);
                ui::UIStr str;
                text.getText(str);
                indexText.setText(str);
            }
            if (msg != 0) {
                unsigned short id = GfMenuObjUtil::getMsgIDFromList(BDAT_MNU_Msg_MenuDescription, msg);
                infoText.setText(ui::UIStr(GfDataBdat::getFP(BDAT_menu_sub_contents_ms), id));
            }
        }
        if (hasPrev && index != prev) {
            GfMenuObjUtil::playSECommonCursor();
        }
        break;
    }
    case 8:
        if (event.m_param1 == 1) {
            int index = event.m_param0;
            if (index >= 0 && index < m_owner->m_mainList->getSize()) {
                if (index == 3 && m_owner->m_flag3FB) {
                    index = 4;
                }
                unsigned int layer;
                switch (index) {
                case 0:
                    layer = acc.searchSibiling("LAY_cam");
                    break;
                case 1:
                    layer = acc.searchSibiling("LAY_snd");
                    break;
                case 2:
                    layer = acc.searchSibiling("LAY_dis");
                    break;
                case 3:
                    layer = acc.searchSibiling("LAY_gam");
                    break;
                case 4:
                    layer = acc.searchSibiling("LAY_gam_dlc");
                    break;
                case 5:
                    layer = acc.searchSibiling("LAY_dif");
                    break;
                default:
                    return;
                }
                if (layer != 0) {
                    GfMenuObject::sendCloseEvent(acc.m_handle, 0, 0.0f);
                    GfMenuObject::sendOpenEvent(layer, 0, 0.0f);
                    GfMenuObject::disableInput(acc.m_handle);
                    GfMenuObjOperationInfo::remove(acc.m_handle, 0, 0, 0);
                    GfMenuObjUtil::playSECommonDecide();
                }
            }
        } else if (event.m_param1 == 2) {
            // the negated test first: Switch 2 tests the bool by its bit (`tbz`), the plain one compares it with 1
            if (!m_owner->m_byte3F8) {
                GfMenuObject::returnFSSubLayer(m_owner);
            } else {
                GfMenuObjOperationInfo::close();
                GfMenuObject::closeFSLayer(acc.m_handle, false, false);
            }
            GfMenuObject::disableInput(acc.m_handle);
            GfMenuObjOperationInfo::remove(acc.m_handle, 0, 0, 0);
            GfMenuObjUtil::playSECommonCancel();
        }
        break;
    case 0x21:
        GfMenuObjUtil::setCommonFadeIn(acc.searchChild("LAY_submenu_base"), 0, 0);
        {
            int ctrl = GfMenuObjUtil::setCommonFadeIn(acc.searchChild("LAY_submenu_main"), 1, 2);
            GfMenuObject::hookCtrlEvent(acc.m_handle, ctrl);
        }
        GfMenuObject::resetInputSelection(acc.m_handle);
        GfMenuObject::setupInputSelectionFromList(acc.m_handle, *m_owner->m_mainList);
        GfMenuObjOperationInfo::add(acc.m_handle, 0, 0, 0);
        GfMenuObjOperationInfo::setGuideText(0x2B, m_owner->m_guideFlag);
        acc.setDisp(true);
        break;
    case 0x22:
        GfMenuObjUtil::setCommonFadeOut(acc.searchChild("LAY_submenu_base"), 0, 0);
        {
            int ctrl = GfMenuObjUtil::setCommonFadeOut(acc.searchChild("LAY_submenu_main"), 2, 2);
            GfMenuObject::hookCtrlEvent(acc.m_handle, ctrl);
        }
        GfMenuObject::disableInput(acc.m_handle);
        break;
    }
}

void GfMenuObjOption::ItemSettingListener::reciveEvent(ui::EventData const& event, unsigned int handle) {
    ui::UIObjectAcc acc(handle);
    if (event.m_type == 1) {
        acc.setDisp(false);
        GfMenuObject::disableInput(acc.m_handle);
    } else if (event.m_type == 0x21) {
        acc.setDisp(true);
        GfMenuObject::enableInput(acc.m_handle);
        GfMenuObjOperationInfo::add(acc.m_handle, 0, 0, 0);
    } else if (event.m_type == 0x22) {
        acc.setDisp(false);
        GfMenuObject::disableInput(acc.m_handle);
        GfMenuObjOperationInfo::remove(acc.m_handle, 0, 0, 0);
    } else {
        ui::UIObjectListener::reciveEvent(event, handle);
    }
}

bool GfMenuObjOption::attach(GfMenuCallContext* context) {
    ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(0x86));
    if (acc.m_object == nullptr) {
        return false;
    }
    GfMenuObject::startCallContext(context, 0x86, acc.m_handle);
    return true;
}

static inline bool isAllDifficulty() {
    return (GfMenuObjUtil::isValidExpansion(3) && GfGameManager::isClearGame()) || GfGameUtil::isAdvancedDifficulity();
}

// the index-th value of the list in use, of the two it is handed (the name is not the original's)
static inline int getDifficulty(const int* list, const int* listAll, unsigned long index) {
    return (isAllDifficulty() ? listAll : list)[index];
}

unsigned int GfMenuObjOption::getDifficultyIndex(unsigned int value) {
    for (unsigned int i = 0; i < getDifficultyMax(); i++) {
        if (getDifficulty(s_difficultyList, s_difficultyListAll, i) == value) {
            return i;
        }
    }
    return 0;
}

unsigned int GfMenuObjOption::getDifficultyMax() {
    return isAllDifficulty() ? 4 : 2;
}

int GfMenuObjOption::getDifficultyFromIndex(unsigned int index) {
    if (index < getDifficultyMax()) {
        return getDifficulty(s_difficultyList, s_difficultyListAll, index);
    }
    return 0;
}

}  // namespace gf
