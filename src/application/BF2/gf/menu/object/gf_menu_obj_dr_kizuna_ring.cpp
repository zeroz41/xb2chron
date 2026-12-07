#include "classes/gf/GfMenuCharDataAdapter.h"
#include "gf/GfMenuObjUtil.h"
#include "gf/GfGameUtil.h"
#include "classes/gf/GfMenuObjDrKizunaRing.h"
#include "classes/gf/GfMenuObjDrKizunaRing/MainListener.h"
#include "classes/gf/GfMenuObjDrKizunaRing/RingListener.h"
#include "classes/gf/GfMenuObjDrKizunaRing/RingPadListener.h"
#include "classes/gf/GfMenuObjDrKizunaRing/SkillDetailListener.h"
#include "classes/gf/GfMenuObjDrKizunaRing/DriverStockSPListener.h"
#include "mm/mtl/FixStr.h"
#include "mm/Pnt.h"
#include "gf/GfDataDriverSkill.h"
#include "gf/GfMenuObjUtil.h"
#include "classes/gf/GfAllocator.h"
#include "classes/gf/GfGameVoice.h"
#include "classes/gf/GfMenuAdapterManager.h"
#include "classes/gf/GfMenuCallContext.h"
#include "classes/gf/GfMenuItemList.h"
#include "classes/gf/GfMenuReference.h"
#include "classes/gf/GfMenuSkillAdapter.h"
#include "classes/ui/UICtrlFrame.h"
#include "classes/ui/UIEventManager.h"
#include "classes/ui/UIListInfoBase.h"
#include "classes/ui/UIManager.h"
#include "classes/ui/UIObjectAcc.h"
#include "classes/ui/UISelectObjList.h"
#include "ui/EventData.h"
#include "mm/Rect.h"
#include "classes/gf/GfMenuObjMainMenu2.h"
#include "classes/gf/GfMenuObjOperationInfo.h"
#include "classes/gf/GfMenuObjCharSelect.h"
#include "gf/GfMenuSequence.h"
#include "mm/mtl/Delegate.h"
#include "classes/gf/DataParamAcc.h"
#include "classes/gf/GfGameManager.h"
#include "classes/gf/GfMenuObjCommonText.h"
#include "gf/GfDataDriver.h"
#include "gf/GfItemUtil.h"
#include "gf/GfKizunaringUtil.h"
#include "gf/GfQuestReward.h"
#include "gf/GfQuestUtil.h"
#include "classes/gf/SCOM_FIELD_VOICE.h"
#ifdef XC2_SW2
#include "gf/FileStaticVec3.h"   // Switch 2: these units construct its two constants
#endif

namespace gmo_dr_kizuna_ring {
float rateTbl[2] = {1.0f, 0.5f};
}

namespace gf {

GfMenuObjDrKizunaRing::GfMenuObjDrKizunaRing(unsigned int handle)
    : GfMenuObject(handle), m_ringList(nullptr), m_ringFrame(nullptr), m_detailOpen(false), m_unlockLevel(0),
      m_selected(-1), m_subContext(nullptr), m_context(nullptr), m_round(0), m_seq(this), m_step(0),
      m_callContext(nullptr), m_itemList(nullptr), m_voice(nullptr), pad_318(0) {}

GfMenuObjDrKizunaRing::~GfMenuObjDrKizunaRing() {
    if (m_context != nullptr) {
        m_context->release();
        m_context = nullptr;
    }
    if (m_ringList != nullptr) {
        m_ringList->release();
        m_ringList = nullptr;
    }
    if (m_ringFrame != nullptr) {
        m_ringFrame->release();
        m_ringFrame = nullptr;
    }
    if (m_subContext != nullptr) {
        m_subContext->release();
        m_subContext = nullptr;
    }
    if (m_callContext != nullptr) {
        m_callContext->release();
        m_callContext = nullptr;
    }
    if (m_itemList != nullptr) {
        m_itemList->release();
        m_itemList = nullptr;
    }
}

void GfMenuObjDrKizunaRing::initialize() {
    ui::UIObjectAcc acc(m_handle);
    unsigned int handle = acc.searchChild("LAY_main");
    {
#line 155
        MainListener* listener = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) MainListener(this);
        listener->addRef();
        ui::UIEventManager::get()->registObjectListener(handle, listener);
        if (listener != nullptr) {
            listener->release();
        }
    }
    GfMenuObject::attachExternalCall(0x66, handle);
    handle = acc.searchChild("LAY_dr_main");
    {
#line 161
        RingListener* listener = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) RingListener(this);
        listener->addRef();
        ui::UIEventManager::get()->registObjectListener(handle, listener);
        if (listener != nullptr) {
            listener->release();
        }
    }
    handle = acc.searchChild("LAY_scale");
    {
#line 165
        RingPadListener* listener = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) RingPadListener(this);
        listener->addRef();
        ui::UIEventManager::get()->registObjectListener(handle, listener);
        if (listener != nullptr) {
            listener->release();
        }
    }
    handle = acc.searchChild("LAY_skill_info");
    {
#line 169
        SkillDetailListener* listener = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) SkillDetailListener(this);
        listener->addRef();
        ui::UIEventManager::get()->registObjectListener(handle, listener);
        if (listener != nullptr) {
            listener->release();
        }
    }
    handle = acc.searchChild("LAY_dr_stocksp");
    {
#line 177
        DriverStockSPListener* listener = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) DriverStockSPListener(this);
        listener->addRef();
        ui::UIEventManager::get()->registObjectListener(handle, listener);
        if (listener != nullptr) {
            listener->release();
        }
    }
    ui::UISelectObjList::CreateParam create;
    create.m_allocator = getAllocator(ALLOCATOR(0));
    m_ringList = ui::UISelectObjList::create(create);
    m_subContext = GfMenuCallContext::create();
    m_context = GfMenuCallContext::create();
    m_callContext = GfMenuCallContext::create();
    m_itemList = GfMenuItemList::create();
    {
        ui::UIListInfoBase::SetupParam param;
        m_itemList->setup(getAllocator(ALLOCATOR(0)), param);
    }
    GfMenuObject::disableInput(acc.searchChild("LAY_dr_main"));
    GfMenuObject::disableInput(acc.searchChild("LAY_scale"));
    GfMenuObject::initialize();
}

void GfMenuObjDrKizunaRing::finalize() {
    if (m_voice != nullptr) {
        GfGameVoice::playStop(m_voice);
        m_voice = nullptr;
    }
    GfMenuObject::finalize();
}

void GfMenuObjDrKizunaRing::update(GF_MENU_UPDATE_INFO) {
    m_seq.update(GF_MENU_UPDATE_ARG);
    if (m_voice != nullptr && GfGameVoice::getResult(m_voice) >= 3) {
        m_voice = nullptr;
    }
    GfMenuObject::update(GF_MENU_UPDATE_ARG);
}

void GfMenuObjDrKizunaRing::setupRing(ui::UIObjectAcc& acc) {
    mm::mtl::FixStr<32> name;
    GfMenuAdapterManager::beginAddAfter();
    for (int level = 0; level < 3; level++) {
        for (int line = 0; line < 5; line++) {
            int index = line * 3 + level + 1;
            name.format("IMG_node_icon@%02d", index);
            unsigned int icon = acc.searchChild(name.m_str);
            if (icon == 0) continue;
            GfMenuSkillAdapter::createFromReferenceDriver(icon, 3, 0, line, level + 1, 2, true);
            name.format("IMG_node_base@%02d", index);
            unsigned int base = acc.searchChild(name.m_str);
            if (base == 0) continue;
            GfMenuSkillAdapter::createFromReferenceDriver(base, 5, 0, line, level + 1, 2, true);
        }
    }
    {
        ui::UIObjectAcc image(acc.m_handle, "IMG_dr_image");
        GfMenuCharDataAdapter::createFromReferenceDriver(image.m_handle, 3, 0, false);
    }
    for (int level = 1; level <= 3; level++) {
        mm::mtl::FixStr<32> lock;
        lock.format("IMG_lock_icon@%02d", level);
        GfMenuSkillAdapter::createFromReferenceDriver(acc.searchChild(lock.m_str), 7, 0, 0, level, 2, true);
    }
    GfMenuAdapterManager::endAddAfter();
}

void GfMenuObjDrKizunaRing::setupRingList(ui::UIObjectAcc& acc, ui::UISelectObjList* list) {
    mm::mtl::FixStr<32> name;
    list->clear();
    for (int level = 1; level <= 3; level++) {
        name.format("LAY_lock@%02d", level);
        unsigned int lock = acc.searchChild(name.m_str);
        if (lock != 0) {
            list->addObject(lock);
            for (int line = 0; line < 5; line++) {
                name.format("LAY_skillspot_RL@%02d", level + line * 3);
                unsigned int spot = acc.searchChild(name.m_str);
                if (spot != 0) {
                    list->addObject(spot);
                }
            }
        }
    }
}

void GfMenuObjDrKizunaRing::refreshRing(ui::UIObjectAcc& acc) {
    unsigned int driver = GfMenuReference::getReferenceDriverID(0);
    bool round = GfMenuReference::getReferenceNumber(2) != 0;
    mm::mtl::FixStr<32> name;
    for (int level = 0; level < 3; level++) {
        for (int line = 0; line < 5; line++) {
            name.format("IMG_node_icon@%02d", level + 1 + line * 3);
            ui::UIObjectAcc icon(acc.searchChild(name.m_str));
            if (icon.m_object != nullptr) {
                name.format("IMG_node_base@%02d", level + 1 + line * 3);
                ui::UIObjectAcc base(acc.searchChild(name.m_str));
                if (base.m_object != nullptr) {
                    if (!GfDataDriverSkill::isSkillUnlock(driver, line, level + 1, round)) {
                        icon.setMulColor("white");
                        base.setMulColor("gray");
                    } else if (GfDataDriverSkill::getSkill(driver, line, level + 1, round) == 0) {
                        icon.setMulColor("black");
                        base.setMulColor("gray");
                    } else {
                        icon.setMulColor("white");
                        base.setMulColor("white");
                    }
                }
            }
        }
    }
}

void GfMenuObjDrKizunaRing::movePointer(unsigned int handle, int index, ui::UISelectObjList* list) {
    GfMenuObject::setupInputSelection(handle, index, list->getSize());
    mm::Pnt<short> pos;
    {
        ui::UIObjectAcc acc(list->getContents(index));
        acc.getPosCenter(pos);
    }
    GfMenuObject::changePointerPos(handle, pos);
}

void GfMenuObjDrKizunaRing::RingPadListener::reciveEvent(ui::EventData const& event, unsigned int handle) {
    ui::UIObjectAcc owner(m_owner->m_handle);
    ui::UIObjectAcc acc(handle);
    switch (event.m_type) {
    case 1:
        GfMenuObjOperationInfo::setActionEnable(handle, 0xD, GfGameManager::isClearGame());
        GfMenuObject::setupInputSelection(handle, 0, 6);
        GfMenuObject::disableInput(handle);
        break;
    case 6:
        break;
    case 8: {
        int next;
        int index;
        switch (event.m_param1) {
        case 1: {
            if (m_owner->m_unlockLevel == 0) {
                if (!m_owner->m_detailOpen) {
                    return;
                }
                unsigned int driver = GfMenuReference::getReferenceDriverID(0);
                unsigned int line = GfMenuReference::getReferenceNumber(0);
                unsigned int level = GfMenuReference::getReferenceNumber(1);
                int round = GfMenuReference::getReferenceNumber(2);
                unsigned int point = GfDataDriverSkill::getSkillPointFromBdat(driver, line, level, round != 0);
                bool decided = false;
                {
                    DataParamAcc param(3, driver, GimmickType(0));
                    if (GfDataDriverSkill::getSkill(driver, line, level, round != 0) == 0) {
                        if (level > getSkillUnlockLevel(driver)) {
                            GfMenuObjCommonText::openError(m_owner->m_subContext, 7, 0);
                        } else if (point > param.getSkillPoint()) {
                            GfMenuObjCommonText::openError(m_owner->m_subContext, 6, 0);
                        } else if (GfGameUtil::checkDriverSkillLevelUp(driver, line, level, round != 0) != 0) {
                            GfMenuObjCommonText::openError(m_owner->m_subContext, 8, 0);
                        } else {
                            GfMenuObjCommonText::open(m_owner->m_subContext, 0x32, 0);
                            GfMenuObject::setCallContextEventHandler(m_owner->m_subContext, acc.m_handle);
                            GfMenuObject::disableInput(handle);
                            GfMenuObjMainMenu2::setCloseKeyEnable(false);
                            GfMenuObjMainMenu2::disableCharChange();
                            sendEvent(owner.searchChild("LAY_skill_info"), 0x101, 0);
                            decided = true;
                        }
                    }
                }
                if (decided) {
                    GfMenuObjUtil::playSECommonDecide();
                    return;
                }
            }
            GfMenuObjUtil::playSECommon(2);
            return;
        }
        case 2:
            sendEvent(owner.searchChild("LAY_skill_info"), 0x22, 0);
            sendEvent(owner.searchChild("LAY_dr_skillinfo"), 0x104, 0);
            sendEvent(owner.searchChild("LAY_main"), 0x22, 0);
            GfMenuObject::disableInput(handle);
            GfMenuObjMainMenu2::disableCharChange();
            GfMenuObjUtil::playSECommonCancel();
            return;
        case 10: {
            index = m_owner->m_selected;
            if (index < 0) {
                return;
            }
            unsigned int row = index / 6U;
            unsigned int column = index % 6U;
            if (isScreenLR(column)) {
                if (index < 6U) {
                    return;
                }
                next = (row - 1) * 6 + column;
            } else {
                if (row + 1 > 2) {
                    return;
                }
                next = (row + 1) * 6 + column;
            }
            break;
        }
        case 9: {
            index = m_owner->m_selected;
            if (index < 0) {
                return;
            }
            unsigned int row = index / 6U;
            unsigned int column = index % 6U;
            if (isScreenLR(column)) {
                if (row + 1 > 2) {
                    return;
                }
                next = (row + 1) * 6 + column;
            } else {
                if (index < 6U) {
                    return;
                }
                next = (row - 1) * 6 + column;
            }
            break;
        }
        case 0xB: {
            index = m_owner->m_selected;
            if (index < 0) {
                return;
            }
            if (index % 6U < 5) {
                next = index + 1;
            } else {
                return;
            }
            break;
        }
        case 0xC: {
            index = m_owner->m_selected;
            if (index < 0 || index % 6U == 0) {
                return;
            }
            next = index - 1;
            break;
        }
        case 0xD: {
            int round = GfMenuReference::getReferenceNumber(2);
            m_owner->m_round = (round + 1) & 1;
            GfMenuReference::setReferenceNumber(2, m_owner->m_round);
            GfMenuObjOperationInfo::changeText(handle, 0xD, round == 0);
            ui::UIObjectAcc main(owner.searchChild("LAY_dr_main"));
            refreshRing(main);
            int selected = m_owner->m_selected;
            unsigned int level = GfMenuReference::getReferenceNumber(1);
            unsigned int driver = GfMenuReference::getReferenceDriverID(0);
            if (selected < 1 ||
                (isLockPos(selected) && GfDataDriverSkill::isSkillLevelUnlock(driver, level, m_owner->m_round != 0))) {
                sendEvent(owner.searchChild("LAY_skill_info"), 0x22, 0);
            } else {
                sendEvent(owner.searchChild("LAY_skill_info"), 0x21, 0);
            }
            return;
        }
        default:
            return;
        }
        GfMenuObject::changePointerPos(owner.searchChild("LAY_dr_main"), mm::Pnt<short>(0, 0));
        movePointer(owner.searchChild("LAY_dr_main"), next, m_owner->m_ringList);
        GfMenuObjUtil::playSECommonTab();
        sendEvent(handle, 0x107, 0);
        break;
    }
    case 0x41:
        if (m_owner->m_subContext->m_id != event.m_param0) {
            break;
        }
        if (event.m_paramShort[4] == 0) {
            if (m_owner->m_unlockLevel == 0) {
                m_owner->m_step = 0;
                m_owner->m_seq.clear();
                m_owner->m_seq.addJob(&GfMenuObjDrKizunaRing::seqSkillAnime);
                GfMenuObject::disableInput(handle);
                GfMenuObject::disableInput(owner.searchChild("LAY_dr_main"));
                GfMenuObjMainMenu2::setCloseKeyEnable(false);
                GfMenuObjMainMenu2::disableCharChange();
                sendEvent(owner.searchChild("LAY_dr_skillinfo"), 0x104, 0);
                ui::UIObjectAcc cursor(owner.searchChild("IMG_pointcursor"));
                cursor.setDisp(false);
            }
            sendEvent(owner.searchChild("LAY_skill_info"), 0x22, 0);
        } else {
            GfMenuObject::enableInput(handle);
            GfMenuObjMainMenu2::setCloseKeyEnable(true);
            ui::UIObjectAcc main(owner.searchChild("LAY_dr_main"));
            GfMenuObjMainMenu2::openCharChange(main.m_handle, 0, false);
        }
        break;
    case 0x107:
        m_owner->m_seq.clear();
        m_owner->m_seq.addWait(1);
        m_owner->m_seq.addJob(&GfMenuObjDrKizunaRing::seqWait);
        GfMenuObject::disableInput(handle);
        break;
    default:
        ui::UIObjectListener::reciveEvent(event, handle);
        break;
    }
}

bool GfMenuObjDrKizunaRing::seqWait(GF_MENU_SEQ_DELTA) {
    ui::UIObjectAcc acc(m_handle);
    ui::UIObjectAcc scale(acc.searchChild("LAY_scale"));
    GfMenuObject::enableInput(scale.m_handle);
    return true;
}

bool GfMenuObjDrKizunaRing::seqSkillAnime(GF_MENU_SEQ_DELTA) {
    ui::UIObjectAcc acc(m_handle);
    ui::UIObjectAcc main(acc.searchChild("LAY_dr_main"));
    ui::UIObjectAcc open(main.searchChild("IMG_skill_open"));
    int level = GfMenuReference::getReferenceNumber(0);
    int line = GfMenuReference::getReferenceNumber(1);
    if (m_step == 0) {
        mm::mtl::FixStr<32> name;
        name.format("skillspot2_R%1dL%1d", level + 1, line);
        mm::Rect<short> rect;
        main.getLayoutRect(name.m_str, rect);
        mm::Pnt<short> pos;
        pos.x = rect.x + rect.w / 2;
        pos.y = rect.y + rect.h / 2;
        open.setPosCenter(pos);
        open.startAnimation("skill_learn", false);
        open.setDisp(true);
        GfMenuObjUtil::playSE(0xF);
        bool round = GfMenuReference::getReferenceNumber(2) != 0;
        unsigned int driver = GfMenuReference::getReferenceDriverID(0);
        if (GfMenuObjUtil::isValidExpansion(3)) {
            m_voice = SCOM_FIELD_VOICE::createSkillGetIra(driver);
        } else {
            m_voice = SCOM_FIELD_VOICE::createDriverKizuna(driver);
        }
        bool unlock1 = GfDataDriverSkill::isSkillLevelUnlock(driver, 1, round);
        bool unlock2 = GfDataDriverSkill::isSkillLevelUnlock(driver, 2, round);
        bool unlock3 = GfDataDriverSkill::isSkillLevelUnlock(driver, 3, round);
        unsigned int unlock = 1;
        if (unlock1) {
            unlock = 2;
        }
        if (unlock2) {
            unlock = 3;
        }
        if (unlock3) {
            unlock = 4;
        }
        if (GfDataDriverSkill::getSkillLevelUnlockNum(driver, unlock, round) == 1) {
            m_seq.addJob(&GfMenuObjDrKizunaRing::seqUnlockAnime);
            m_seq.addJob(&GfMenuObjDrKizunaRing::seqCircleAnime);
            m_seq.addJob(&GfMenuObjDrKizunaRing::seqOpenAnime);
        }
        m_seq.addJob(&GfMenuObjDrKizunaRing::seqExecSkill);
        m_seq.addJob(&GfMenuObjDrKizunaRing::seqComplete);
        m_seq.addJob(&GfMenuObjDrKizunaRing::seqEndAnime);
        m_step++;
        return false;
    }
    if (!open.isPlayingAnimation()) {
        m_step = 0;
        refreshRing(main);
        return true;
    }
    return false;
}

void GfMenuObjDrKizunaRing::setupSkillDetail(ui::UIObjectAcc& acc) {
    GfMenuAdapterManager::beginAddAfter();
    GfMenuSkillAdapter::createFromReferenceDriverLineLevel(acc.searchChild("TXT_skif_skillname_S24_L1C12"), 0, 0, 0, 1, 2, true);
    GfMenuSkillAdapter::createFromReferenceDriverLineLevel(acc.searchChild("TXT_skif_infotxt_S24_L3C20"), 1, 0, 0, 1, 2, true);
    GfMenuSkillAdapter::createFromReferenceDriverLineLevel(acc.searchChild("TXT_skif_spnum_S20_L1C10"), 2, 0, 0, 1, 2, true);
    mm::mtl::FixStr<32> name;
    name.format("IMG_skif_icon@%02d", 1);
    GfMenuSkillAdapter::createFromReferenceDriverLineLevel(acc.searchChild(name.m_str), 3, 0, 0, 1, 2, true);
    name.format("IMG_skif_icon_base@%02d", 1);
    GfMenuSkillAdapter::createFromReferenceDriverLineLevel(acc.searchChild(name.m_str), 5, 0, 0, 1, 2, true);
    GfMenuSkillAdapter* lock =
        GfMenuSkillAdapter::createFromReferenceDriverLineLevel(acc.searchChild("TXT_skif_skillname_lock"), 10, 0, 0, 1, 2, true);
    lock->m_rowHandle = acc.searchChild("LAY_skif_lock");
    GfMenuAdapterManager::endAddAfter();
}

void GfMenuObjDrKizunaRing::DriverStockSPListener::reciveEvent(ui::EventData const& event, unsigned int handle) {
    ui::UIObjectAcc owner(m_owner->m_handle);
    ui::UIObjectAcc acc(handle);
    switch (event.m_type) {
    case 8:
    case 0x105:
    case 0x106:
        break;
    case 1:
        setupDriverSkillInfo(owner);
        break;
    default:
        ui::UIObjectListener::reciveEvent(event, handle);
        break;
    }
}

bool GfMenuObjDrKizunaRing::seqUnlockAnime(GF_MENU_SEQ_DELTA) {
    ui::UIObjectAcc acc(m_handle);
    ui::UIObjectAcc main(acc.searchChild("LAY_dr_main"));
    ui::UIObjectAcc open(main.searchChild("IMG_lock_open"));
    if (m_step == 0) {
        const char* lock = getSkillUnlockLevel(GfMenuReference::getReferenceDriverID(0)) == 1 ? "lock2" : "lock3";
        open.startAnimation("skill_open", false);
        open.setDisp(true);
        mm::Rect<short> rect;
        main.getLayoutRect(lock, rect);
        mm::Pnt<short> pos;
        pos.x = rect.x + rect.w / 2;
        pos.y = rect.y + rect.h / 2;
        open.setPosCenter(pos);
        GfMenuObjUtil::playSE(0xF);
        m_step++;
        return false;
    }
    if (!open.isPlayingAnimation()) {
        m_step = 0;
        return true;
    }
    return false;
}

bool GfMenuObjDrKizunaRing::seqCircleAnime(GF_MENU_SEQ_DELTA) {
    ui::UIObjectAcc acc(m_handle);
    ui::UIObjectAcc main(acc.searchChild("LAY_dr_main"));
    unsigned int level = getSkillUnlockLevel(GfMenuReference::getReferenceDriverID(0));
    ui::UIObjectAcc eff(main.searchChild("IMG_ring_eff"));
    if (m_step == 0) {
        eff.startAnimation(level == 1 ? "lineb" : "linec", false);
        GfMenuObjUtil::playSE(0x10);
        m_step++;
        return false;
    }
    if (!eff.isPlayingAnimation()) {
        m_step = 0;
        return true;
    }
    return false;
}

bool GfMenuObjDrKizunaRing::seqOpenAnime(GF_MENU_SEQ_DELTA) {
    ui::UIObjectAcc acc(m_handle);
    ui::UIObjectAcc main(acc.searchChild("LAY_dr_main"));
    int node = getSkillUnlockLevel(GfMenuReference::getReferenceDriverID(0)) == 1 ? 2 : 3;
    mm::mtl::FixStr<32> name;
    if (m_step == 0) {
        int index = node;
        for (int line = 0; line < 5; line++) {
            name.format("IMG_node_eff@%02d", index);
            ui::UIObjectAcc eff(main.searchChild(name.m_str));
            eff.startAnimation("skill_open", false);
            index += 3;
        }
        GfMenuObjUtil::playSE(0xF);
        m_step++;
    } else {
        name.format("IMG_node_eff@%02d", node);
        ui::UIObjectAcc eff(main.searchChild(name.m_str));
        if (!eff.isPlayingAnimation()) {
            m_step = 0;
            return true;
        }
    }
    return false;
}

bool GfMenuObjDrKizunaRing::seqEndAnime(GF_MENU_SEQ_DELTA) {
    getSkillUnlockLevel(GfMenuReference::getReferenceDriverID(0));
    ui::UIObjectAcc acc(m_handle);
    ui::UIObjectAcc main(acc.searchChild("LAY_dr_main"));
    sendEvent(acc.searchChild("LAY_dr_main"), 0x102, 0);
    sendEvent(acc.searchChild("LAY_skill_info"), 0x21, 0);
    ui::UIObjectAcc cursor(acc.searchChild("IMG_pointcursor"));
    cursor.setDisp(true);
    cursor.startAnimation("loop", false);
    GfMenuObjMainMenu2::setCloseKeyEnable(true);
    ui::UIObjectAcc ring(m_handle, "LAY_dr_main");
    GfMenuObjMainMenu2::openCharChange(ring.m_handle, 0, false);
    return true;
}
}  // namespace gf

#ifdef XC2_SW2
template bool gf::GfMenuSequence<gf::GfMenuObjDrKizunaRing, 8>::wait(float);

template bool mm::mtl::Delegate<bool(float)>::memberFuncInvoker<gf::GfMenuSequence<gf::GfMenuObjDrKizunaRing, 8>>(const mm::mtl::Delegate<bool(float)>*, float);

template bool mm::mtl::Delegate<bool(float)>::memberFuncInvoker<gf::GfMenuObjDrKizunaRing>(const mm::mtl::Delegate<bool(float)>*, float);
#else
template bool gf::GfMenuSequence<gf::GfMenuObjDrKizunaRing, 8>::wait();

template bool mm::mtl::Delegate<bool()>::memberFuncInvoker<gf::GfMenuSequence<gf::GfMenuObjDrKizunaRing, 8>>(const mm::mtl::Delegate<bool()>*);

template bool mm::mtl::Delegate<bool()>::memberFuncInvoker<gf::GfMenuObjDrKizunaRing>(const mm::mtl::Delegate<bool()>*);
#endif

namespace gf {

void GfMenuObjDrKizunaRing::MainListener::reciveEvent(ui::EventData const& event, unsigned int handle) {
    ui::UIObjectAcc acc(handle);
    switch (event.m_type) {
    case 1:
        setupMain(acc);
        setupCircle(acc, getSkillUnlockLevel(GfMenuReference::getReferenceDriverID(0)));
        GfMenuReference::setReferenceNumber(0, 0);
        GfMenuReference::setReferenceNumber(1, 1);
        GfMenuReference::setReferenceNumber(2, 0);
        GfMenuObjOperationInfo::add(acc.searchChild("LAY_scale"), acc.searchChild("LAY_dr_main"), 0, 0);
        GfMenuObjOperationInfo::setGuideText(0x10, 0);
        GfMenuObjMainMenu2::setSubIndexText(7);
        setFadeIn(handle);
        GfMenuObjUtil::setPointSpeedRate(ui::UIObjectAcc(acc.searchChild("LAY_dr_main")), gmo_dr_kizuna_ring::rateTbl[0]);
        break;
    case 3:
        if (event.m_param0 == 1) {
            sendEvent(acc.searchChild("LAY_dr_main"), 0x102, 0);
            ui::UIObjectAcc cursor(acc.searchChild("IMG_pointcursor"));
            cursor.startAnimation("loop", false);
            cursor.setDisp(true);
        } else if (event.m_param0 == 2) {
            acc.setDisp(false);
            acc.setTerm();
            GfMenuObjUtil::setPointSpeedRate(ui::UIObjectAcc(acc.searchChild("LAY_dr_main")), 1.0f);
            GfMenuObjOperationInfo::remove(acc.searchChild("LAY_scale"), acc.searchChild("LAY_dr_main"), 0, 0);
            GfMenuObjCharSelect::returnSubMenu();
            GfMenuObject::returnFSSubLayer(m_owner);
        }
        break;
    case 0x21:
        acc.setDisp(true);
        break;
    case 0x22:
        setFadeOut(handle);
        break;
    default:
        ui::UIObjectListener::reciveEvent(event, handle);
        break;
    }
}

void GfMenuObjDrKizunaRing::RingListener::reciveEvent(ui::EventData const& event, unsigned int handle) {
    ui::UIObjectAcc owner(m_owner->m_handle);
    ui::UIObjectAcc acc(handle);
    switch (event.m_type) {
    case 1: {
        setupRing(owner);
        setupRingList(acc, m_owner->m_ringList);
        refreshRing(acc);
        {
            ui::UIInputPointer::SelectionSetup setup;
            setup.m_list = m_owner->m_ringList;
            setup.m_sizeW = 0x10;
            setup.m_sizeH = 0x10;
            ui::UIObjectAcc(owner.searchChild("IMG_cursor_area")).getRect(setup.m_rect, 2);
            GfMenuObject::setupPointerSelection(handle, setup);
        }
        mm::Pnt<short> pos;
        ui::UIObjectAcc(m_owner->m_ringList->getContents(0)).getPosCenter(pos);
        GfMenuObject::changePointerPos(handle, pos);
        m_firstSelect = 1;
        {
            ui::UICtrlFrame::Setting setting;
            setting.m_contentName = "LAY_bl_icon01";
            setting.m_viewName = "IMG_maskbg";
            setting.m_centerName = "IMG_pointcursor";
            setting.m_distance = 0xC;
            setting.m_list = m_owner->m_ringList;
            m_owner->m_ringFrame = ui::UICtrlFrame::create(handle, setting);
        }
        if (m_owner->m_ringFrame != nullptr) {
            m_owner->m_ringFrame->setupEventHanding(handle, 3);
        }
        ui::UIObjectAcc cursor(acc.searchChild("IMG_pointcursor"));
        cursor.setDisp(false);
        GfMenuObject::setupInputSelection(handle, -1, m_owner->m_ringList->getSize());
        GfMenuObject::disableInput(handle);
        GfMenuObjMainMenu2::openCharChange(acc.m_handle, 0, false);
        break;
    }
    case 6: {
        int index = event.m_param0;
        unsigned int driver = GfMenuReference::getReferenceDriverID(0);
        if (index >= 1) {
            unsigned int column = index % 6U;
            int level = index / 6U + 1;
            if (column == 0) {
                GfMenuReference::setReferenceNumber(0, 5);
                GfMenuReference::setReferenceNumber(1, level);
                if (GfDataDriverSkill::isSkillLevelUnlock(driver, level, m_owner->m_round != 0)) {
                    sendEvent(owner.searchChild("LAY_skill_info"), 0x22, 0);
                } else {
                    m_owner->m_unlockLevel = level;
                    sendEvent(owner.searchChild("LAY_skill_info"), 0x21, 0);
                }
            } else {
                GfMenuReference::setReferenceNumber(0, column - 1);
                GfMenuReference::setReferenceNumber(1, level);
                m_owner->m_unlockLevel = 0;
                sendEvent(owner.searchChild("LAY_skill_info"), 0x21, 0);
            }
            unsigned int scale = owner.searchChild("LAY_scale");
            if (isScreenLR(column)) {
                GfMenuObjOperationInfo::changeText(scale, 9, false);
                GfMenuObjOperationInfo::changeText(scale, 10, false);
            } else {
                GfMenuObjOperationInfo::changeText(scale, 9, true);
                GfMenuObjOperationInfo::changeText(scale, 10, true);
            }
        } else {
            sendEvent(owner.searchChild("LAY_skill_info"), 0x22, 0);
            if (index < 0) {
                break;
            }
        }
        m_owner->m_selected = index;
        if (m_firstSelect == 1) {
            m_firstSelect = 0;
        } else {
            GfMenuObjUtil::playSECommonCursor();
        }
        break;
    }
    case 10: {
        ui::UIObjectAcc cursor(acc.m_handle, "IMG_pointcursor");
        short x = event.m_paramShort[0];
        if (m_owner->m_ringFrame != nullptr) {
            bool select = event.m_paramShort[2] == 1;
            m_owner->m_ringFrame->movePoint(mm::Pnt<short>(x, event.m_paramShort[1]), select);
        } else {
            mm::Pnt<short> pos(x, event.m_paramShort[1]);
            cursor.setPosCenter(pos);
        }
        break;
    }
    case 0x102:
        GfMenuObject::enableInput(handle);
        GfMenuObject::enableInput(owner.searchChild("LAY_scale"));
        sendEvent(owner.searchChild("LAY_dr_skillinfo"), 0x103, 0);
        refreshRing(acc);
        break;
    case 0x140: {
        unsigned int driver = event.m_param0;
        GfMenuReference::setReferenceDriverID(0, driver);
        refreshRing(acc);
        if (m_owner->m_voice != nullptr) {
            GfGameVoice::playStop(m_owner->m_voice);
            m_owner->m_voice = nullptr;
        }
        GfMenuReference::getReferenceNumber(0);
        unsigned int level = GfMenuReference::getReferenceNumber(1);
        int selected = m_owner->m_selected;
        if (selected < 1 ||
            (isLockPos(selected) && GfDataDriverSkill::isSkillLevelUnlock(driver, level, m_owner->m_round != 0))) {
            sendEvent(owner.searchChild("LAY_skill_info"), 0x22, 0);
        } else {
            sendEvent(owner.searchChild("LAY_skill_info"), 0x21, 0);
        }
        break;
    }
    default:
        ui::UIObjectListener::reciveEvent(event, handle);
        break;
    }
}

bool GfMenuObjDrKizunaRing::seqExecSkill(GF_MENU_SEQ_DELTA) {
    GfGameUtil::execDriverSkillLevelUp(GfMenuReference::getReferenceDriverID(0), GfMenuReference::getReferenceNumber(0),
                                       GfMenuReference::getReferenceNumber(1), GfMenuReference::getReferenceNumber(2) != 0);
    return true;
}

bool GfMenuObjDrKizunaRing::seqComplete(GF_MENU_SEQ_DELTA) {
    unsigned int driver = GfMenuReference::getReferenceDriverID(0);
    bool round = GfMenuReference::getReferenceNumber(2) != 0;
    if (GfDataDriver::isKizunaringComplete(driver, round)) {
        return true;
    }
    if (GfDataDriverSkill::getValidSkillNum(driver, round) < 15) {
        return true;
    }
    ui::UIObjectAcc root(m_handle);
    ui::UIObjectAcc complete(root.searchChild("LAY_complete"));
    switch (m_step) {
    case 0: {
        complete.setDisp(true);
        ui::UIObjectAcc image(complete.searchChild("IMG_complete"));
        image.startAnimation("fade_in", false);
        ui::UIObjectAcc text(complete.searchChild("TXT_complete"));
        GfMenuObjUtil::CtrlParam param;
        param.m_methods = 0x10000000;
        param.m_motionLib = "mnu89_complete_telop";
        param.m_motion = "fade_in";
        param.m_startFlags = 10;
        GfMenuObjUtil::startCtrl(text.m_handle, param, nullptr);
        GfMenuObjUtil::playJingle(0x10);
        m_step++;
        break;
    }
    case 1: {
        ui::UIObjectAcc image(complete.searchChild("IMG_complete"));
        if (!image.isPlayingAnimation()) {
            complete.setDisp(false);
            m_itemList->clear();
            GfQuestReward reward;
            if (!GfKizunaringUtil::getCompleteKizunaringRewardForDriver(reward, driver, round)) {
                return true;
            }
            for (int i = 8; i < 12; i++) {
                unsigned short id = reward.m_items[i].m_low;
                if (id != 0) {
                    MenuItemInfo info;
                    info.m_type = GfItemUtil::getType(id);
                    info.m_id = id;
                    info.m_count = reward.m_items[i].m_high;
                    m_itemList->addContents(info);
                }
            }
            GfQuestUtil::execReward(reward);
            m_callContext->reset();
            GfMenuObjCommonText::openGetItem(m_callContext, m_itemList);
            m_step++;
        }
        break;
    }
    case 2:
        if (m_callContext->isTerm()) {
            GfDataDriver::setKizunaringComplete(driver, round);
            m_step = 0;
            return true;
        }
        break;
    }
    return false;
}

void GfMenuObjDrKizunaRing::SkillDetailListener::reciveEvent(ui::EventData const& event, unsigned int handle) {
    ui::UIObjectAcc owner(m_owner->m_handle);
    ui::UIObjectAcc acc(handle);
    switch (event.m_type) {
    case 1:
        setupSkillDetail(acc);
        m_owner->m_detailOpen = false;
        acc.setDisp(false);
        break;
    case 0x21: {
        ui::UIObjectAcc caption(acc.searchChild("LAY_caption"));
        caption.setDisp(true);
        const char* name = isScreenLR(m_owner->m_selected % 6) ? "drskillinfo2_2" : "drskillinfo2_1";
        mm::Rect<short> rect;
        ui::UIObjectAcc main(owner.searchChild("LAY_dr_main"));
        main.getLayoutRect(name, rect);
        mm::Pnt<short> pos;
        pos.x = rect.x;
        pos.y = rect.y;
        acc.setPos(pos);
        if (m_owner->m_unlockLevel == 0) {
            ui::UIObjectAcc skill(acc.searchChild("LAY_skif_skill"));
            skill.setDisp(true);
            ui::UIObjectAcc lock(acc.searchChild("LAY_skif_lock"));
            lock.setDisp(false);
        } else {
            ui::UIObjectAcc skill(acc.searchChild("LAY_skif_skill"));
            skill.setDisp(false);
            ui::UIObjectAcc lock(acc.searchChild("LAY_skif_lock"));
            lock.setDisp(true);
        }
        if (!m_owner->m_detailOpen) {
            setFadeIn(handle);
            m_owner->m_detailOpen = true;
        }
        unsigned int driver = GfMenuReference::getReferenceDriverID(0);
        unsigned int line = GfMenuReference::getReferenceNumber(0);
        unsigned int level = GfMenuReference::getReferenceNumber(1);
        int round = GfMenuReference::getReferenceNumber(2);
        ui::UIObjectAcc icon(acc.searchChild("IMG_skif_icon@01"));
        ui::UIObjectAcc base(acc.searchChild("IMG_skif_icon_base@01"));
        if (!GfDataDriverSkill::isSkillUnlock(driver, line, level, round != 0)) {
            icon.setMulColor("white");
            base.setMulColor("gray");
        } else if (GfDataDriverSkill::getSkill(driver, line, level, round != 0) == 0) {
            icon.setMulColor("black");
            base.setMulColor("gray");
        } else {
            icon.setMulColor("white");
            base.setMulColor("white");
        }
        break;
    }
    case 0x22:
        if (m_owner->m_detailOpen) {
            m_owner->m_detailOpen = false;
            setFadeOut(handle);
        }
        break;
    case 0x101:
        if (!m_owner->m_detailOpen) {
            setFadeIn(handle);
            m_owner->m_detailOpen = true;
        }
        break;
    default:
        ui::UIObjectListener::reciveEvent(event, handle);
        break;
    }
}
}  // namespace gf
