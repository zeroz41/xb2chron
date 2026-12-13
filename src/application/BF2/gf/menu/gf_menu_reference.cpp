#include "gf/FileStaticVec3.h"
#include "classes/gf/GfMenuReference.h"
#include "classes/gf/GfMenuEnemyList.h"
#include "classes/gf/GfAllocator.h"
#include "classes/gf/GfMenuEnemyList.h"
#include "classes/gf/GfMenuItemList.h"
#include "classes/gf/GfMenuObjArtsPalette.h"
#include "classes/gf/GfMenuObjPartyStatus.h"
#include "classes/gf/GfMenuReference.h"
#include "classes/gf/GfMenuObjArtsPalette.h"
#include "classes/gf/GfMenuObjPartyStatus.h"
#include "classes/gf/GfMenuObjPartyGauge.h"
#include "classes/gf/GfMenuObjBladeChange.h"
#include "classes/gf/GfMenuObjCharChange.h"
#include "classes/gf/GfMenuObjOCG.h"
#include "gf/GfMenuObjUtil.h"
#include "classes/gf/GfMenuManager.h"
#include "classes/gf/GfObjPropertyEnemy.h"
#include "gf/GfObjAcc.h"
#include "gf/GfObjUtil.h"
#include "classes/gf/DataParamAcc.h"
#include "classes/gf/GfGameParty.h"
#include "gf/GfSelectBlade.h"
#include "classes/gf/GfInfo.h"

namespace gf {

GfMenuReference::~GfMenuReference() {}

void GfMenuReference::build(const GfSetupParam& param) {
#line 72
    new (getAllocator(ALLOCATOR(1)), GF_NEW_FILE, GF_NEW_LINE, 8) GfMenuReference(param);
}

void GfMenuReference::destroy() {
    GfMenuReference* menu = get();
    menu->finalize();
    delete menu;
}

void GfMenuReference::finalize() {
    if (m_enemyLinkList) {
        m_enemyLinkList->release();
        m_enemyLinkList = nullptr;
    }
    if (m_itemLinkList) {
        m_itemLinkList->release();
        m_itemLinkList = nullptr;
    }
    while (!m_refList.empty()) {
        GfSleep(1);
    }
    m_initialized = false;
}

bool GfMenuReference::isInitialized() {
    GfMenuReference* menu = get();
    if (menu) return menu->m_initialized;
    return false;
}

void GfMenuReference::resetDriverVirtual() {
    GfMenuReference* menu = get();
    if (menu) {
        menu->m_driverVirtualLevel = 0;
        menu->m_driverVirtualBladeID = 0;
        menu->m_driverVirtualBladeSlot = 0;
        menu->m_driverVirtualEquipAcc = 0;
        menu->m_driverVirtualEquipAccSlot = 0;
        menu->m_driverAddIdeaLv[0] = 0;
        menu->m_driverAddIdeaLv[1] = 0;
        menu->m_driverAddIdeaLv[2] = 0;
        menu->m_driverAddIdeaLv[3] = 0;
    }
}

void GfMenuReference::resetBladeVirtual() {
    GfMenuReference* menu = get();
    if (menu) {
        menu->m_bladeVirtualEquipWpnChip = 0;
        menu->m_bladeVirtualEquipOrb.m_orb = 0;
        menu->m_bladeVirtualEquipOrb.m_slot = 0;
    }
}

void GfMenuReference::setupIraOperation(const IraOperationBtnSetting& values) {
    GfMenuReference* menu = get();
    if (menu) {
        for (unsigned int i = 0; i < 4; i++) {
            LayerCommand& command = menu->m_layerCommand[i];
            command.m_value = values.m_command[i];
            command.m_flags.reset();
            command.m_flags.set(0, true);
            command.m_state = 0;
        }
    }
}
}  // namespace gf

// instantiated for gf::GfMenuReference::postUpdate (not written yet)
template mm::mtl::FixedList<gf::GfMenuReference::REFLIST*, 32>::iterator mm::mtl::FixedList<gf::GfMenuReference::REFLIST*, 32>::erase(mm::mtl::FixedList<gf::GfMenuReference::REFLIST*, 32>::iterator);

namespace gf {

void GfMenuReference::postReset() {
    GfMenuReference* menu = get();
    if (menu) {
        for (unsigned int i = 0; i < 4; i++) {
            menu->m_reversePaletteBtnState[i].set(2, false);
        }
    }
}

// slots 0..2 also store into the extended record at slot - 3 (no else between the two tests, as the original's
// code shows)
void GfMenuReference::setArtsPaletteEnable(unsigned char slot, bool enable, unsigned int disable) {
    GfMenuReference* menu = get();
    if (menu) {
        if (slot < 3) {
            menu->m_artsPalette[slot].m_enable = enable;
            menu->m_artsPalette[slot].m_disable = disable;
        }
        if (slot < 9) {
            menu->m_artsPaletteEx[slot - 3].m_enable = enable;
            menu->m_artsPaletteEx[slot - 3].m_disable = disable;
        }
    }
}

// the arts palette getters index with the slot widened to 64 bits: the original folds the extended records' -3
// into the field offset
const GfMenuReference::ArtsPaletteInfo* GfMenuReference::getArtsPaletteInfo(unsigned char slot) {
    static ArtsPaletteInfo s_dummy;
    GfMenuReference* menu = get();
    if (!menu) return &s_dummy;
    unsigned long index = slot;
    if (index < 3) return &menu->m_artsPalette[index].m_info;
    if (index < 9) return &menu->m_artsPaletteEx[index - 3].m_info;
    return &s_dummy;
}

const GfMenuReference::ArtsPaletteIconInfo* GfMenuReference::getArtsPaletteIconInfo(unsigned char slot) {
    static ArtsPaletteIconInfo s_dummy;
    GfMenuReference* menu = get();
    if (!menu) return &s_dummy;
    unsigned long index = slot;
    if (index < 3) return &menu->m_artsPalette[index].m_iconInfo;
    if (index < 9) return &menu->m_artsPaletteEx[index - 3].m_iconInfo;
    return &s_dummy;
}

int GfMenuReference::getArtsPaletteElementType(unsigned char slot) {
    GfMenuReference* menu = get();
    if (menu) {
        unsigned long index = slot;
        if (index < 3) return menu->m_artsPalette[index].m_elementType;
        if (index < 9) return menu->m_artsPaletteEx[index - 3].m_elementType;
    }
    return 0;
}

bool GfMenuReference::isArtsPaletteEnable(unsigned char slot) {
    GfMenuReference* menu = get();
    if (menu) {
        unsigned long index = slot;
        if (index < 3) return menu->m_artsPalette[index].m_enable;
        if (index < 9) return menu->m_artsPaletteEx[index - 3].m_enable;
    }
    return false;
}

unsigned int GfMenuReference::getArtsPaletteDisable(unsigned char slot) {
    GfMenuReference* menu = get();
    if (menu) {
        unsigned long index = slot;
        if (index < 3) return menu->m_artsPalette[index].m_disable;
        if (index < 9) return menu->m_artsPaletteEx[index - 3].m_disable;
    }
    return 0;
}

void GfMenuReference::setChainNum(unsigned int num) {
    GfMenuReference* menu = get();
    if (menu) menu->m_chainNum = num;
}

int GfMenuReference::getChainNum() {
    GfMenuReference* menu = get();
    if (menu) return menu->m_chainNum;
    return 0;
}

void GfMenuReference::setWeaponJustRange(bool range) {
    GfMenuReference* menu = get();
    if (menu) menu->m_weaponJustRange = range;
}

bool GfMenuReference::isWeaponJustRange() {
    GfMenuReference* menu = get();
    if (menu) return menu->m_weaponJustRange;
    return false;
}

void GfMenuReference::setAwakeningRestTimeRatio(float ratio) {
    GfMenuReference* menu = get();
    if (menu) menu->m_awakeningRestTimeRatio = ratio;
}

float GfMenuReference::getAwakeningRestTimeRatio() {
    GfMenuReference* menu = get();
    if (menu) return menu->m_awakeningRestTimeRatio;
    return 0.0f;
}

float GfMenuReference::getChainAttackActionRecast() {
    GfMenuReference* menu = get();
    if (menu) return menu->m_chainAttackActionRecast;
    return 0.0f;
}

void GfMenuReference::setChainAttackActionPartyID(int party) {
    GfMenuReference* menu = get();
    if (menu) menu->m_chainAttackActionPartyID = party;
}

int GfMenuReference::getChainAttackActionPartyID() {
    GfMenuReference* menu = get();
    if (menu) return menu->m_chainAttackActionPartyID;
    return -1;
}

int GfMenuReference::getChainAttackActionCount() {
    GfMenuReference* menu = get();
    if (menu) return menu->m_chainAttackActionCount;
    return 0;
}

void GfMenuReference::setChainAttackDamageRatio(float ratio) {
    GfMenuReference* menu = get();
    if (menu) menu->m_chainAttackDamageRatio = ratio;
}

float GfMenuReference::getChainAttackDamageRatio() {
    GfMenuReference* menu = get();
    if (menu) return menu->m_chainAttackDamageRatio;
    return 0.0f;
}

float GfMenuReference::getChainAttackExpRatio() {
    GfMenuReference* menu = get();
    if (menu) return menu->m_chainAttackExpRatio;
    return 0.0f;
}

void GfMenuReference::setChainAttackTotalDamage(unsigned int damage) {
    GfMenuReference* menu = get();
    if (menu) menu->m_chainAttackTotalDamage = damage;
}

int GfMenuReference::getChainAttackTotalDamage() {
    GfMenuReference* menu = get();
    if (menu) return menu->m_chainAttackTotalDamage;
    return 0;
}

void GfMenuReference::setChainAttackBurstCount(unsigned int count) {
    GfMenuReference* menu = get();
    if (menu) menu->m_chainAttackBurstCount = count;
}

int GfMenuReference::getChainAttackBurstCount() {
    GfMenuReference* menu = get();
    if (menu) return menu->m_chainAttackBurstCount;
    return 0;
}

void GfMenuReference::setChainAttackOverkillBonus(unsigned int number) {
    GfMenuReference* menu = get();
    if (menu) menu->m_chainAttackExtraNumber = number;
}

unsigned int GfMenuReference::getChainAttackOverkillBonus() {
    GfMenuReference* menu = get();
    if (menu) return menu->m_chainAttackExtraNumber;
    return 0;
}

void GfMenuReference::setBattleTime(float seconds) {
    GfMenuReference* menu = get();
    if (menu) menu->m_timeSeconds = seconds;
}

float GfMenuReference::getBattleTime() {
    GfMenuReference* menu = get();
    if (menu) return menu->m_timeSeconds;
    return 0.0f;
}

void GfMenuReference::setVisionTimeRatio(float ratio) {
    GfMenuReference* menu = get();
    if (menu) {
        mm::clampSelf(ratio, 0.0f, 1.0f);
        menu->m_challengeRatio = ratio;
    }
}

float GfMenuReference::getVisionTimeRatio() {
    GfMenuReference* menu = get();
    if (menu) return menu->m_challengeRatio;
    return 0.0f;
}

void GfMenuReference::setBattleMode(BTL_MODE value) {
    GfMenuReference* menu = get();
    if (menu) {
        if (menu->m_bladeChangeValue != value) GfMenuObjBladeChange::refreshBattleMode();
        menu->m_bladeChangeValue = value;
    }
}

unsigned int GfMenuReference::getBattleMode() {
    GfMenuReference* menu = get();
    if (menu) return menu->m_bladeChangeValue;
    return 0;
}

void GfMenuReference::setElemComboRootInfo(unsigned int route, const ElemComboRoot& info) {
    if (route < 7) {
        GfMenuReference* menu = get();
        if (menu) {
            menu->m_elemComboRoot[route] = info;
        }
    }
}

const GfMenuReference::ElemComboRoot* GfMenuReference::getElementComboRootInfo(unsigned int route) {
    static ElemComboRoot s_dummy;
    GfMenuReference* menu = get();
    if (menu && route < 7) return &menu->m_elemComboRoot[route];
    return &s_dummy;
}

int GfMenuReference::getElementComboRootCurrent() {
    GfMenuReference* menu = get();
    if (menu) {
        GF_OBJ_HANDLE* target = GfMenuManager::getTargetObjHandle();
        if (target != reinterpret_cast<GF_OBJ_HANDLE*>(-1)) {
            if (GfObjAcc(target).getType() == 5) {
                GfObjProperty* property = GfObjUtil::getProperty(target);
                if (property) {
                    GfObjPropertyEnemy* enemy = property->getEnemy();
                    if (enemy) {
                        unsigned int combo = enemy->m_elementComboId;
                        if (combo != 0) {
                            for (int i = 0; i < 7; i++) {
                                if (menu->m_elemComboRoot[i].m_comboId == combo) return i;
                            }
                        }
                    }
                }
            }
        }
    }
    return 7;
}

void GfMenuReference::setElementComboParty(unsigned int index, unsigned int party, float timeLeft) {
    if (index < 2) {
        GfMenuReference* menu = get();
        if (menu) {
            menu->m_elementComboParty[index].m_party = party;
            menu->m_elementComboParty[index].m_timeLeft = timeLeft;
        }
    }
}

int GfMenuReference::getElementComboParty(unsigned int index) {
    GfMenuReference* menu = get();
    if (index < 2 && menu) return menu->m_elementComboParty[index].m_party;
    return 0;
}

float GfMenuReference::getElementComboPartyTimeLeft(unsigned int index) {
    if (index < 2) {
        GfMenuReference* menu = get();
        if (menu) return menu->m_elementComboParty[index].m_timeLeft;
    }
    return 0.0f;
}

void GfMenuReference::setHomuraModeInBattle(HOMURA_MODE mode) {
    GfMenuReference* menu = get();
    if (menu) menu->m_homuraModeInBattle = mode;
}

GfMenuReference::HOMURA_MODE GfMenuReference::getHomuraModeInBattle() {
    GfMenuReference* menu = get();
    if (menu) return menu->m_homuraModeInBattle;
    return HOMURA_MODE(0);
}

void GfMenuReference::setPaletteModeReverse(bool reverse) {
    GfMenuReference* menu = get();
    if (menu) {
        if (menu->m_paletteModeReverse != reverse) GfMenuObjArtsPalette::reverse(reverse);
        menu->m_paletteModeReverse = reverse;
    }
}

bool GfMenuReference::isReversePaletteBtnState(unsigned int slot, unsigned int state) {
    GfMenuReference* menu = get();
    if (slot < 4 && menu) return menu->m_reversePaletteBtnState[slot].test(state);
    return false;
}

int GfMenuReference::getBladeSetIDFromParty(unsigned int party, unsigned int slot) {
    DataParamAcc acc(GfGameParty::getHandleDriver(party, static_cast<PTPOS>(0)));
    int result = -1;
    if (acc.isValid()) {
        unsigned int max = GfMenuObjUtil::getBladeSlotMax();
        if (slot < max) {
            int set = acc.getBladeSet(false);
            if (GfMenuManager::isBattleState(0) || GfMenuManager::isBattleState(1)) {
                set = GfSelectBlade::getStartBattleSetId(party);
            }
            int top = set;
            if (acc.isValid() && acc.getObjType() == 3) {
                unsigned int driver = acc.getBdatId();
                if ((set == 3 || set == 4) && driver == 1) {
                    for (int i = 0; i < 3; i++) {
                        if (acc.getBlade(i, false) == 1001) {
                            top = i;
                            break;
                        }
                    }
                }
            }
            unsigned int index = top + slot;
            if (index >= max) index -= max;
            result = index;
        }
    }
    return result;
}

bool GfMenuReference::setIraCharInfo(unsigned int slot, const IraCharInfo& owner) {
    bool changed = false;
    if (GfMenuObjUtil::isValidExpansion(3)) {
        GfMenuReference* menu = get();
        if (slot < 3 && menu) {
            IraCharInfo& record = menu->m_bladeOwner[slot];
            changed = record.m_driver != owner.m_driver || record.m_gauge.m_type != owner.m_gauge.m_type;
            record = owner;
        }
    }
    return changed;
}

const GfMenuReference::IraCharInfo* GfMenuReference::getIraCharInfoFromFromID(unsigned int blade) {
    if (GfMenuObjUtil::isValidExpansion(3)) {
        GfMenuReference* menu = get();
        if (menu) {
            for (const IraCharInfo& owner : menu->m_bladeOwner) {
                if (owner.m_gauge.m_type == blade) return &owner;
            }
        }
    }
    return nullptr;
}

const GfMenuReference::IraCharProperty* GfMenuReference::getIraCharProperty(unsigned int driver) {
    if (GfMenuObjUtil::isValidExpansion(3)) {
        GfMenuReference* menu = get();
        if (menu) {
            for (unsigned int i = 0; i < 3; i++) {
                if (menu->m_bladeOwner[i].m_driver == driver) return &menu->m_bladeOwner[i].m_gauge;
            }
        }
    }
    return nullptr;
}

void GfMenuReference::resetIraCharRecast() {
    if (GfMenuObjUtil::isValidExpansion(3)) {
        GfMenuReference* menu = get();
        if (menu) {
            for (unsigned int i = 0; i < 3; i++) {
                menu->m_bladeOwner[i].m_gauge.m_rate = 0.0f;
            }
        }
    }
}

void GfMenuReference::setIraCharProperty(unsigned int driver, const IraCharProperty& gauge) {
    if (!GfMenuObjUtil::isValidExpansion(3)) return;
    GfMenuReference* menu = get();
    if (!menu) return;
    unsigned int added = 0;
    for (unsigned int i = 0; i < 3; i++) {
        IraCharInfo& record = menu->m_bladeOwner[i];
        if (record.m_driver == driver) {
            if (!(menu->m_gaugeTypeBits & (1 << gauge.m_type)) && record.m_gauge.m_type != gauge.m_type) {
                added = 1 << gauge.m_type;
            }
            record.m_gauge = gauge;
            break;
        }
    }
    menu->m_gaugeTypeBits |= added;
    if ((added & 3) && (menu->m_gaugeTypeBits & 3) == 3) {
        GfMenuObjCharChange::changeFormation();
    }
    if ((added & 4) && (menu->m_gaugeTypeBits & 4)) {
        GfMenuObjCharChange::changeBlade();
    }
}

int GfMenuReference::getIraCharForm(unsigned int driver) {
    if (GfMenuObjUtil::isValidExpansion(3)) {
        GfMenuReference* menu = get();
        if (menu) {
            for (unsigned int i = 0; i < 3; i++) {
                if (menu->m_bladeOwner[i].m_driver == driver) return menu->m_bladeOwner[i].m_gauge.m_type;
            }
            return 0xFF;
        }
    }
    return -1;
}

void GfMenuReference::setIraSpecialArtsRecast(float ratio) {
    if (GfMenuObjUtil::isValidExpansion(3)) {
        GfMenuReference* menu = get();
        if (menu) menu->m_layerRatio = ratio;
    }
}

float GfMenuReference::getIraSpecialArtsRecast() {
    if (GfMenuObjUtil::isValidExpansion(3)) {
        GfMenuReference* menu = get();
        if (menu) return menu->m_layerRatio;
    }
    return 0.0f;
}

void GfMenuReference::setIraSpecialArtsLv(unsigned int index) {
    if (GfMenuObjUtil::isValidExpansion(3)) {
        GfMenuReference* menu = get();
        if (menu) menu->m_layerIndex = index;
    }
}

int GfMenuReference::getIraSpecialArtsLv() {
    if (GfMenuObjUtil::isValidExpansion(3)) {
        GfMenuReference* menu = get();
        if (menu) return menu->m_layerIndex;
        return 0;
    }
    return 0;
}

unsigned int GfMenuReference::getIraOperationBtnCommand(unsigned int index) {
    if (GfMenuObjUtil::isValidExpansion(3)) {
        GfMenuReference* menu = get();
        if (index < 4 && menu) return menu->m_layerCommand[index].m_value;
        return 0;
    }
    return 0;
}

void GfMenuReference::setIraOperationDisp(bool flag) {
    if (GfMenuObjUtil::isValidExpansion(3)) {
        GfMenuReference* menu = get();
        if (menu) {
            if (menu->m_layerFlag != flag) GfMenuObjCharChange::reverse(flag);
            menu->m_layerFlag = flag;
        }
    }
}

bool GfMenuReference::isIraOperationBtnState(IRA_OPERATION_BTN index, BTN_STATUS flag) {
    if (GfMenuObjUtil::isValidExpansion(3)) {
        GfMenuReference* menu = get();
        if (index < 4 && menu) return menu->m_layerCommand[index].m_flags.test(flag);
        return false;
    }
    return false;
}

void GfMenuReference::setIraFlag(unsigned int bit, bool on) {
    if (GfMenuObjUtil::isValidExpansion(3)) {
        GfMenuReference* menu = get();
        if (menu) menu->m_layerBits.set(bit, on);
    }
}

bool GfMenuReference::isIraFlag(unsigned int bit) {
    if (GfMenuObjUtil::isValidExpansion(3)) {
        GfMenuReference* menu = get();
        if (menu) return menu->m_layerBits.test(bit);
    }
    return false;
}

void GfMenuReference::setIraSirenInfoGauge(unsigned int index, float ratio) {
    if (GfMenuObjUtil::isValidExpansion(3)) {
        GfMenuReference* menu = get();
        if (index < 2 && menu) {
            float& value = menu->m_layerGauge[index].m_ratio;
            value = ratio;
            if (ratio < 0.0f) {
                value = 0.0f;
            } else if (ratio > 1.0f) {
                value = 1.0f;
            }
        }
    }
}

void GfMenuReference::setIraSirenInfoLv(unsigned int index, unsigned char count) {
    if (GfMenuObjUtil::isValidExpansion(3)) {
        GfMenuReference* menu = get();
        if (index < 2 && menu) menu->m_layerGauge[index].m_count = count;
    }
}

void GfMenuReference::setIraSirenInfoDown(unsigned int index, bool on) {
    if (GfMenuObjUtil::isValidExpansion(3)) {
        GfMenuReference* menu = get();
        if (index < 2 && menu) {
            LayerGauge& gauge = menu->m_layerGauge[index];
            bool old = gauge.m_stateA;
            gauge.m_stateA = on;
            if (old != on) {
                switch (index) {
                case 0:
                    GfMenuObjPartyGauge::setLockSirenEN(on);
                    break;
                case 1:
                    GfMenuObjPartyGauge::setLock(on);
                    break;
                }
            }
        }
    }
}

void GfMenuReference::setIraSirenInfoCompete(unsigned int index, bool on) {
    if (GfMenuObjUtil::isValidExpansion(3)) {
        GfMenuReference* menu = get();
        if (index < 2 && menu) {
            LayerGauge& gauge = menu->m_layerGauge[index];
            bool old = gauge.m_stateB;
            gauge.m_stateB = on;
            if (old != on) {
                switch (index) {
                case 0:
                    if (on) {
                        GfMenuObjPartyGauge::closeSirenEN();
                    } else {
                        GfMenuObjPartyGauge::openSirenEN();
                    }
                    break;
                case 1:
                    GfMenuObjPartyGauge::dispSirenPT(!on);
                    break;
                }
            }
        }
    }
}

const GfMenuReference::LayerGauge* GfMenuReference::getIraSirenInfo(unsigned int index) {
    static LayerGauge s_dummy;
    const LayerGauge* info = &s_dummy;
    if (GfMenuObjUtil::isValidExpansion(3)) {
        GfMenuReference* menu = get();
        if (index < 2 && menu) info = &menu->m_layerGauge[index];
    }
    return info;
}

void GfMenuReference::setIraChainInfo(unsigned int index, unsigned int gimmickId, float ratio) {
    if (GfMenuObjUtil::isValidExpansion(3)) {
        GfMenuReference* menu = get();
        if (index < 3 && menu) {
            menu->m_layerGimmick[index].m_gimmickId = gimmickId;
            menu->m_layerGimmick[index].m_ratio = ratio;
        }
    }
}

const GfMenuReference::LayerGimmick* GfMenuReference::getIraChainInfo(unsigned int index) {
    static LayerGimmick s_dummy;
    const LayerGimmick* gimmick = &s_dummy;
    if (GfMenuObjUtil::isValidExpansion(3)) {
        GfMenuReference* menu = get();
        if (index < 3 && menu) gimmick = &menu->m_layerGimmick[index];
    }
    return gimmick;
}

const GfMenuReference::IraBladeComboInfo* GfMenuReference::getIraBladeComboInfo() {
    static IraBladeComboInfo s_dummy;
    const IraBladeComboInfo* state = &s_dummy;
    if (GfMenuObjUtil::isValidExpansion(3)) {
        GfMenuReference* menu = get();
        if (menu) state = &menu->m_comboRoute;
    }
    return state;
}

void GfMenuReference::openOCG() {
    GfMenuObjOCG::openGear();
}

void GfMenuReference::closeOCG() {
    GfMenuObjOCG::closeGear();
}

void GfMenuReference::setOCGInfo(const OCGInfo& result) {
    GfMenuReference* menu = get();
    if (menu) {
        OCGInfo& current = menu->m_layerResult;
        float ratio = current.m_ratio;
        current = result;
        if (current.m_number > 999) current.m_number = 999;
        for (int i = 0; i < 3; i++) {
            if (current.m_numbers[i] > 999) current.m_numbers[i] = 999;
        }
        if (current.m_ratio > 1.0f) current.m_ratio = 1.0f;
        if (result.m_ratio > ratio) GfMenuObjOCG::noticeExtend();
    }
}

const GfMenuReference::OCGInfo* GfMenuReference::getOCGInfo() {
    static OCGInfo s_dummy;
    GfMenuReference* menu = get();
    if (menu) return &menu->m_layerResult;
    return &s_dummy;
}

void GfMenuReference::startOCGResult(GfMenuCallContext* context, const OCGResult& pair) {
    GfMenuObjOCG::openResult(context, pair.m_first, pair.m_second);
}

void GfMenuReference::clearLinkList() {
    GfMenuReference* menu = get();
    if (menu) {
        if (menu->m_enemyLinkList) menu->m_enemyLinkList->clear();
        if (menu->m_itemLinkList) menu->m_itemLinkList->clear();
    }
}

void GfMenuReference::addEnemyLink(unsigned int enemy) {
    GfMenuReference* menu = get();
    if (menu && menu->m_enemyLinkList) {
        MenuEnemyInfo info;
        info.m_enemyId = enemy;
        menu->m_enemyLinkList->addContents(info);
    }
}

void GfMenuReference::addItemLink(const MenuItemInfo& item) {
    GfMenuReference* menu = get();
    if (menu && menu->m_itemLinkList) menu->m_itemLinkList->addContents(item);
}

GfMenuEnemyList* GfMenuReference::getEnemyLinkList() {
    GfMenuReference* menu = get();
    if (menu) return menu->m_enemyLinkList;
    return nullptr;
}

GfMenuItemList* GfMenuReference::getItemLinkList() {
    GfMenuReference* menu = get();
    if (menu) return menu->m_itemLinkList;
    return nullptr;
}

void GfMenuReference::resetReferenceParam() {
    GfMenuReference* menu = get();
    if (menu) {
        for (int i = 0; i < 8; i++) menu->m_referenceDriverID[i] = 0;
    }
    menu = get();
    if (menu) {
        for (int i = 0; i < 8; i++) menu->m_referenceBladeID[i] = 0;
        menu->m_referenceTeamID = 0;
        menu->m_referenceZoneID = 0;
        menu->m_referenceMissionID = 0;
        menu->m_referenceShopID = 0;
        menu->m_referenceWorldMapID = 0;
        menu->m_challengeBattleMode = 0;
        menu->m_referenceItemType = 0;
    }
    resetDriverVirtual();
    resetBladeVirtual();
}

void GfMenuReference::setReferenceDriverID(unsigned int index, unsigned int driver) {
    if (index < 8) {
        GfMenuReference* menu = get();
        if (menu) menu->m_referenceDriverID[index] = driver;
    }
}

void GfMenuReference::setReferenceBladeID(unsigned int index, unsigned int blade) {
    if (index < 8) {
        GfMenuReference* menu = get();
        if (menu) menu->m_referenceBladeID[index] = blade;
    }
}

unsigned int GfMenuReference::getReferenceDriverID(unsigned int index) {
    GfMenuReference* menu = get();
    if (index < 8 && menu) return menu->m_referenceDriverID[index];
    return 0;
}

unsigned int GfMenuReference::getReferenceBladeID(unsigned int index) {
    GfMenuReference* menu = get();
    if (index < 8 && menu) return menu->m_referenceBladeID[index];
    return 0;
}

void GfMenuReference::setReferenceNumber(unsigned int index, int number) {
    if (index < 8) {
        GfMenuReference* menu = get();
        if (menu) menu->m_referenceNumber[index].m_number = number;
    }
}

int GfMenuReference::getReferenceNumber(unsigned int index) {
    GfMenuReference* menu = get();
    if (index < 8 && menu) return menu->m_referenceNumber[index].m_number;
    return 0;
}

int GfMenuReference::getReferenceNumberMin(unsigned int index) {
    GfMenuReference* menu = get();
    if (index < 8 && menu) return menu->m_referenceNumber[index].m_min;
    return 0;
}

int GfMenuReference::getReferenceNumberMax(unsigned int index) {
    GfMenuReference* menu = get();
    if (index < 8 && menu) return menu->m_referenceNumber[index].m_max;
    return 0;
}

void GfMenuReference::setReferenceTeamID(unsigned int team) {
    GfMenuReference* menu = get();
    if (menu) menu->m_referenceTeamID = team > 3 ? 3 : team;
}

unsigned int GfMenuReference::getReferenceTeamID() {
    GfMenuReference* menu = get();
    if (menu) return menu->m_referenceTeamID;
    return 0;
}

void GfMenuReference::setReferenceZoneID(unsigned int zone) {
    GfMenuReference* menu = get();
    if (menu) menu->m_referenceZoneID = zone == 0 ? 1 : zone > 8 ? 8 : zone;
}

unsigned int GfMenuReference::getReferenceZoneID() {
    GfMenuReference* menu = get();
    if (menu) return menu->m_referenceZoneID;
    return 0;
}

void GfMenuReference::setReferenceMissionID(unsigned int mission) {
    GfMenuReference* menu = get();
    if (menu) menu->m_referenceMissionID = mission == 0 ? 1 : mission > 500 ? 500 : mission;
}

unsigned int GfMenuReference::getReferenceMissionID() {
    GfMenuReference* menu = get();
    if (menu) return menu->m_referenceMissionID;
    return 0;
}

void GfMenuReference::setReferenceShopID(unsigned int shop) {
    GfMenuReference* menu = get();
    if (menu) menu->m_referenceShopID = shop;
}

unsigned int GfMenuReference::getReferenceShopID() {
    GfMenuReference* menu = get();
    if (menu) return menu->m_referenceShopID;
    return 0;
}

void GfMenuReference::setReferenceWorldMapID(unsigned int map) {
    GfMenuReference* menu = get();
    if (menu) menu->m_referenceWorldMapID = map == 0 ? 1 : map > 77 ? 77 : map;
}

unsigned int GfMenuReference::getReferenceWorldMapID() {
    GfMenuReference* menu = get();
    if (menu) return menu->m_referenceWorldMapID;
    return 0;
}

void GfMenuReference::setReferenceBtlchDifficulty(GFDIFF mode) {
    GfMenuReference* menu = get();
    if (menu) menu->m_challengeBattleMode = mode;
}

unsigned int GfMenuReference::getReferenceBtlchDifficulty() {
    GfMenuReference* menu = get();
    if (menu) return menu->m_challengeBattleMode;
    return 0;
}

void GfMenuReference::setReferenceItemType(ItemType::Type type) {
    GfMenuReference* menu = get();
    if (menu) menu->m_referenceItemType = type;
}

unsigned int GfMenuReference::getReferenceItemType() {
    GfMenuReference* menu = get();
    if (menu) return menu->m_referenceItemType;
    return 0;
}

void GfMenuReference::setDriverVirtualLevel(unsigned int value) {
    GfMenuReference* menu = get();
    if (menu) menu->m_driverVirtualLevel = value;
}

unsigned int GfMenuReference::getDriverVirtualLevel() {
    GfMenuReference* menu = get();
    if (menu) return menu->m_driverVirtualLevel;
    return 0;
}

void GfMenuReference::setDriverVirtualBladeID(unsigned int value) {
    GfMenuReference* menu = get();
    if (menu) menu->m_driverVirtualBladeID = value;
}

unsigned int GfMenuReference::getDriverVirtualBladeID() {
    GfMenuReference* menu = get();
    if (menu) return menu->m_driverVirtualBladeID;
    return 0;
}

void GfMenuReference::setDriverVirtualBladeSlot(unsigned int value) {
    GfMenuReference* menu = get();
    if (menu) menu->m_driverVirtualBladeSlot = value;
}

unsigned int GfMenuReference::getDriverVirtualBladeSlot() {
    GfMenuReference* menu = get();
    if (menu) return menu->m_driverVirtualBladeSlot;
    return 0;
}

void GfMenuReference::setDriverVirtualEquipAcc(unsigned int value) {
    GfMenuReference* menu = get();
    if (menu) menu->m_driverVirtualEquipAcc = value;
}

unsigned int GfMenuReference::getDriverVirtualEquipAcc() {
    GfMenuReference* menu = get();
    if (menu) return menu->m_driverVirtualEquipAcc;
    return 0;
}

void GfMenuReference::setDriverVirtualEquipAccSlot(unsigned int value) {
    GfMenuReference* menu = get();
    if (menu) menu->m_driverVirtualEquipAccSlot = value;
}

unsigned int GfMenuReference::getDriverVirtualEquipAccSlot() {
    GfMenuReference* menu = get();
    if (menu) return menu->m_driverVirtualEquipAccSlot;
    return 0;
}

void GfMenuReference::resetDriverAddIdeaLv() {
    GfMenuReference* menu = get();
    if (menu) {
        menu->m_driverAddIdeaLv[0] = 0;
        menu->m_driverAddIdeaLv[1] = 0;
        menu->m_driverAddIdeaLv[2] = 0;
        menu->m_driverAddIdeaLv[3] = 0;
    }
}

void GfMenuReference::setDriverAddIdeaLv(unsigned int index, int level) {
    if (index < 4) {
        GfMenuReference* menu = get();
        if (menu) menu->m_driverAddIdeaLv[index] = level;
    }
}

int GfMenuReference::getDriverAddIdeaLv(unsigned int index) {
    GfMenuReference* menu = get();
    if (index < 4 && menu) return menu->m_driverAddIdeaLv[index];
    return 0;
}

void GfMenuReference::setBladeVirtualEquipWpnChip(unsigned int value) {
    GfMenuReference* menu = get();
    if (menu) menu->m_bladeVirtualEquipWpnChip = value;
}

unsigned int GfMenuReference::getBladeVirtualEquipWpnChip() {
    GfMenuReference* menu = get();
    if (menu) return menu->m_bladeVirtualEquipWpnChip;
    return 0;
}

void GfMenuReference::setBladeVirtualEquipOrb(unsigned int value) {
    GfMenuReference* menu = get();
    if (menu) menu->m_bladeVirtualEquipOrb.m_orb = value;
}

unsigned int GfMenuReference::getBladeVirtualEquipOrb() {
    GfMenuReference* menu = get();
    if (menu) return menu->m_bladeVirtualEquipOrb.m_orb;
    return 0;
}

void GfMenuReference::setBladeVirtualEquipOrbSlot(unsigned int value) {
    GfMenuReference* menu = get();
    if (menu) menu->m_bladeVirtualEquipOrb.m_slot = value;
}

unsigned int GfMenuReference::getBladeVirtualEquipOrbSlot() {
    GfMenuReference* menu = get();
    if (menu) return menu->m_bladeVirtualEquipOrb.m_slot;
    return 0;
}

const ui::UIStr& GfMenuReference::getReferenceString(unsigned short index) {
    GfMenuReference* menu = get();
    return menu->m_referenceString[index];
}

void GfMenuReference::setReferenceString(ui::UIStr& text, unsigned short index) {
    get()->m_referenceString[index].copy(text);
}

void GfMenuReference::setPartyStatusLock(unsigned int index, bool lock) {
    GfMenuReference* menu = get();
    if (menu) {
        bool locked = menu->m_partyStatusLock.any();
        menu->m_partyStatusLock.set(index, lock);
        if (locked != isPartyStatusLock()) {
            if (isPartyStatusLock()) {
                menu->m_partyStatusUnlockWait = 0;
                GfMenuObjPartyStatus::lock(isPartyStatusLock());
            } else {
                menu->m_partyStatusUnlockWait = 30;
            }
        }
    }
}

void GfMenuReference::clearPartyStatusLock() {
    GfMenuReference* menu = get();
    if (menu) menu->m_partyStatusLock.reset();
    GfMenuObjPartyStatus::lock(false);
}

}  // namespace gf
