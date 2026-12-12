#include "gf/GfItemUtil.h"
#include "classes/gf/GfMenuItemList.h"
#include "classes/gf/GfMenuItemList.h"
#include "classes/gf/GfAllocator.h"
#include "classes/gf/GfDataBdat.h"
#include "gf/GfDataItem.h"
#include "gf/GfItemUtil.h"
#include "gf/GfMenuBdat.h"
#include "gf/GfMenuItemUtil.h"
#include "gf/GfMenuObjUtil.h"
#include "classes/gf/GfBdatBtl.h"
#include "classes/gf/GfBdatItem.h"
#include "classes/gf/SCOM_ADD_ITEM.h"
#include "plugin/Bdat.h"
#include "classes/gf/GfMenuIDList.h"
#include "classes/gf/GfGameMercenaries.h"
#include "gf/GfQuestUtil.h"
#include "gf/GfQuestReward.h"
#include "mm/mtl/FixStr.h"
#include "mm/mtl/FixedVector.h"
#include "gf/FileStaticVec3.h"   // Switch 2: these units construct its two constants

namespace gf {

GfMenuItemList::GfMenuItemList() : ::ui::UIListInfo< ::gf::MenuItemInfo>(getAllocator(ALLOCATOR(0))) {}

GfMenuItemList::~GfMenuItemList() {
    ;  // the original stores the table: its body had a statement the build compiles away
}

GfMenuItemList* GfMenuItemList::create() {
#line 67
    GfMenuItemList* list = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfMenuItemList;
    list->addRef();
    return list;
}

void GfMenuItemList::filterRarity(const FiltertInfo& filter) {
    for (unsigned int i = 0; i < getSize();) {
        MenuItemInfo item = getContents(i);
        unsigned int rarity = GfDataItem::getRarity(item.m_id);
        if (rarity == filter.m_rarity) {
            ++i;
        } else {
            decItem(item, false);
        }
    }
}

void GfMenuItemList::filterRarityMore(const FiltertInfo& filter) {
    for (unsigned int i = 0; i < getSize();) {
        MenuItemInfo item = getContents(i);
        unsigned int rarity = GfDataItem::getRarity(item.m_id);
        if (rarity < filter.m_rarity) {
            ++i;
        } else {
            decItem(item, false);
        }
    }
}

void GfMenuItemList::filterCollectionType(const FiltertInfo& filter) {
    for (unsigned int i = 0; i < getSize();) {
        MenuItemInfo item = getContents(i);
        ItemProperty property;
        GfItemUtil::getProperty(property, item.m_id, 0);
        if (property.m_type == 7 && property.m_collectionKey == filter.m_collectionKey) {
            ++i;
        } else {
            decItem(item, false);
        }
    }
}

void GfMenuItemList::filterFavoriteType(const FiltertInfo& filter) {
    for (unsigned int i = 0; i < getSize();) {
        MenuItemInfo item = getContents(i);
        ItemProperty property;
        GfItemUtil::getProperty(property, item.m_id, 0);
        if (property.m_type == 10 && property.m_favoriteKey == filter.m_favoriteKey) {
            ++i;
        } else {
            decItem(item, false);
        }
    }
}

void GfMenuItemList::filterIraAccWpn(const FiltertInfo& filter) {
    if (!GfMenuObjUtil::isValidExpansion(3)) {
        return;
    }
    for (unsigned int i = 0; i < getSize();) {
        MenuItemInfo item = getContents(i);
        ItemProperty property;
        GfItemUtil::getProperty(property, item.m_id, 0);
        if (property.m_type != 2) {
            decItem(item, false);
        } else if (filter.m_armorTypeMode == 0 && GfBdatItem::sys()->getPcEquipArmorType(item.m_id) == 2) {
            decItem(item, false);
        } else if (filter.m_armorTypeMode == 1 && GfBdatItem::sys()->getPcEquipArmorType(item.m_id) != 2) {
            decItem(item, false);
        } else if (filter.m_armorTypeMode == 1 && GfBdatItem::sys()->getPcEquipIcon(item.m_id) != filter.m_equipIcon) {
            decItem(item, false);
        } else {
            ++i;
        }
    }
}

void GfMenuItemList::updateCount() {
    for (unsigned int i = 0; i < getSize(); ++i) {
        MenuItemInfo& item = getContents(i);
        if (GfMenuItemUtil::canCountStack(item.m_type) && item.m_id != 0) {
            item.m_count = GfItemUtil::getItemBoxCount(item.m_id);
        }
    }
}

void GfMenuItemList::setupFromQuestReward(const QuestRewardSetup& setup) {
    mm::mtl::FixedVector<MenuItemInfo, 4> items;
    GfQuestReward reward;
    if (setup.m_reward == 0 || !GfQuestUtil::getReward(reward, setup.m_reward, false)) {
        return;
    }
    for (unsigned int i = 8; i < 12; ++i) {
        unsigned short id = reward.m_items[i].m_low;
        if (id != 0) {
            MenuItemInfo item;
            item.m_type = GfDataItem::getItemType(id);
            item.m_id = id;
            item.m_count = reward.m_items[i].m_high;
            items.push_back(item);
        }
    }
    if (items.empty()) {
        clear();
        return;
    }
    UIListInfo<MenuItemInfo>::setup(getAllocator(ALLOCATOR(0)), setup.m_setup);
    if (isValid()) {
        for (unsigned int i = 0; i < items.size(); ++i) {
            addContents(items[i]);
        }
    }
}

void GfMenuItemList::setupFromMissionReward(const MissionRewardSetup& setup) {
    mm::mtl::FixedVector<MenuItemInfo, 4> items;
    for (unsigned int i = 8; i < 12; ++i) {
        unsigned int id;
        unsigned int count;
        if (GfGameMercenaries::getRewardItem(id, count, setup.m_reward, static_cast<QUEST_REWARD>(i))) {
            MenuItemInfo item;
            item.m_id = id;
            item.m_type = GfDataItem::getItemType(id);
            item.m_count = count;
            items.push_back(item);
        }
    }
    if (items.empty()) {
        clear();
        return;
    }
    UIListInfo<MenuItemInfo>::setup(getAllocator(ALLOCATOR(0)), setup.m_setup);
    if (isValid()) {
        for (unsigned int i = 0; i < items.size(); ++i) {
            addContents(items[i]);
        }
    }
}

void GfMenuItemList::setupFromShopExcTask(const ItemShopExcSetup& setup) {
    ui::UIListInfoBase::SetupParam param = setup.m_setup;
    mm::mtl::FixedVector<MenuItemInfo, 16> items;
    unsigned char* fp = GfDataBdat::getFP(BDAT_MNU_ShopChangeTask);
    if (fp == nullptr || !GfMenuBdat::isValidBdatID(fp, setup.m_id)) {
        return;
    }
    mm::mtl::FixStr<32> member;
    int i = 1;
    member.format("SetItem%d", i);
    while (Bdat::getMember(fp, member.m_str) != nullptr) {
        unsigned short id = Bdat::getVal(fp, member.m_str, setup.m_id);
        if (id != 0) {
            member.format("SetNumber%d", i);
            short count = Bdat::getVal(fp, member.m_str, setup.m_id);
            MenuItemInfo item;
            item.m_type = GfDataItem::getItemType(id);
            item.m_id = id;
            item.m_count = count;
            items.push_back(item);
            if (items.size() == 16) {
                break;
            }
        }
        member.format("SetItem%d", ++i);
    }
    if (items.empty()) {
        return;
    }
    UIListInfo<MenuItemInfo>::setup(getAllocator(ALLOCATOR(0)), param);
    if (isValid()) {
        for (unsigned int i = 0; i < items.size(); ++i) {
            addContents(items[i]);
        }
    }
}

void GfMenuItemList::setupFromHanaParts(const HanaPartsSetup& setup) {
    ui::UIListInfoBase::SetupParam param = setup.m_setup;
    UIListInfo<MenuItemInfo>::setup(getAllocator(ALLOCATOR(0)), param);
    if (!isValid()) {
        return;
    }
    switch (setup.m_type) {  // a switch: the original tests type - 16 > 4, a compare pair folds to type - 21
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
        break;
    default:
        return;
    }
    unsigned char* fp = GfDataBdat::getFP(setup.m_type + 0x40);
    unsigned int top = Bdat::getIdTop(fp);
    unsigned int end = Bdat::getIdEnd(fp);
    for (unsigned int id = top; id <= end; ++id) {
        ItemProperty property;
        GfItemUtil::getProperty(property, id, 0);
        if (property.m_needEther != 0) {
            MenuItemInfo item;
            item.m_type = setup.m_type;
            item.m_id = id;
            item.m_count = GfItemUtil::getItemBoxCount(id);
            addContents(item);
        }
    }
}

void GfMenuItemList::addItem(const MenuItemInfo& item, bool request) {
    unsigned int type = item.m_type;
    unsigned int id = item.m_id;
    unsigned int index = 0xFFFFFFFF;
    for (unsigned int i = 0; i < getSize(); ++i) {
        const MenuItemInfo& contents = getContents(i);
        if (contents.m_type == type && contents.m_id == id) {
            index = i;
            break;
        }
    }
    if (index != 0xFFFFFFFF) {
        getContents(index).m_count += item.m_count;
    } else {
        addContents(item);
    }
    if (request) {
        SCOM_ADD_ITEM::create(item.m_id, item.m_count);
    }
}

void GfMenuItemList::decItem(const MenuItemInfo& item, bool request) {
    unsigned int type = item.m_type;
    unsigned int id = item.m_id;
    unsigned int index = 0xFFFFFFFF;
    for (unsigned int i = 0; i < getSize(); ++i) {
        const MenuItemInfo& contents = getContents(i);
        if (contents.m_type == type && contents.m_id == id) {
            index = i;
            break;
        }
    }
    if (index != 0xFFFFFFFF) {
        decItem(index, item.m_count, request);
    }
}

void GfMenuItemList::decItem(unsigned int index, unsigned int count, bool request) {
    if (index >= getSize()) {
        return;
    }
    MenuItemInfo& item = getContents(index);
    unsigned int id = item.m_id;
    int rest = item.m_count - count;
    if (rest <= 0) {
        m_list.erase(m_list.begin() + index);
        subSize(1);
        m_changed = true;
    } else {
        item.m_count = rest;
    }
    if (request) {
        SCOM_ADD_ITEM::create(id, -count);
    }
}

void GfMenuItemList::decItemH(const MenuItemInfo& item, bool request) {
    unsigned int index = findItemH(item);
    if (index != 0xFFFFFFFF) {
        decItem(index, item.m_count, request);
    }
}

unsigned int GfMenuItemList::findItemH(const MenuItemInfo& item) {
    for (unsigned int i = 0; i < getSize(); ++i) {
        const MenuItemInfo& contents = getContents(i);
        if (contents.m_type == item.m_type && contents.m_id == item.m_id && contents.m_entry.m_handle == item.m_entry.m_handle) {
            return i;
        }
    }
    return 0xFFFFFFFF;
}

void GfMenuItemList::sort(unsigned int order, bool ascending) {
    if (getSize() == 0) {
        return;
    }
    std::function<bool(const MenuItemInfo&, const MenuItemInfo&)> compare;
    switch (order) {
    case 1: {
        unsigned int* times = new (getAllocator(ALLOCATOR(0)), nullptr, 0, 8) unsigned int[static_cast<unsigned int>(getSize())];
        for (unsigned int i = 0; i < getSize(); i++) {
            times[i] = GfItemUtil::getItemTime(getContents(i).m_id, getContents(i).m_entry);
            getContents(i).m_sortIndex = i;
        }
        if (ascending) {
            UIListInfo<MenuItemInfo>::sort([times](const MenuItemInfo& a, const MenuItemInfo& b) {
                unsigned int timeA = times[a.m_sortIndex];
                unsigned int timeB = times[b.m_sortIndex];
                if (timeA == timeB) {
                    return a.m_id < b.m_id;
                }
                return timeA < timeB;
            });
        } else {
            UIListInfo<MenuItemInfo>::sort([times](const MenuItemInfo& a, const MenuItemInfo& b) {
                unsigned int timeA = times[a.m_sortIndex];
                unsigned int timeB = times[b.m_sortIndex];
                if (timeA == timeB) {
                    return a.m_id < b.m_id;
                }
                return timeA > timeB;
            });
        }
        delete[] times;
        return;
    }
    case 2:
        compare = ascending ? sortNameDescending : sortNameAscending;
        break;
    case 3:
        compare = ascending ? sortRareAscending : sortRareDescending;
        break;
    case 5:
        if (GfItemUtil::getType((m_list.size() != 0 ? m_list[0] : m_dummy).m_id) == 2 && GfMenuObjUtil::isValidExpansion(3)) {
            unsigned int i = 0;
            for (; i < getSize(); i++) {
                if (GfBdatItem::sys()->getPcEquipArmorType(getContents(i).m_id) != 2) {
                    break;
                }
            }
            if (i == getSize()) {
                compare = ascending ? sortTypeWpnAccesoryAscending : sortTypeWpnAccesoryDescending;
            }
        }
        break;
    case 7:
        compare = ascending ? sortSellPriceAscending : sortSellPriceDescending;
        break;
    case 8:
        compare = ascending ? sortFavoriteTimeAscending : sortFavoriteTimeDescending;
        break;
    case 9:
        switch (GfItemUtil::getType((m_list.size() != 0 ? m_list[0] : m_dummy).m_id)) {
        case 2:
            if (!GfMenuObjUtil::isValidExpansion(3)) {
                compare = ascending ? sortTypeAccesoryAscending : sortTypeAccesoryDescending;
            } else {
                unsigned int i = 0;
                for (; i < getSize(); i++) {
                    if (GfBdatItem::sys()->getPcEquipArmorType(getContents(i).m_id) != 2) {
                        break;
                    }
                }
                if (i == getSize()) {
                    compare = ascending ? sortTypeWpnAccesoryAscending : sortTypeWpnAccesoryDescending;
                } else {
                    compare = ascending ? sortTypeAccesoryAscending : sortTypeAccesoryDescending;
                }
            }
            break;
        case 3:
            compare = ascending ? sortTypeAsCoreEquipAscending : sortTypeAsCoreEquipDescending;
            break;
        case 7:
            compare = ascending ? sortTypeCollectionAscending : sortTypeCollectionDescending;
            break;
        case 8:
            compare = ascending ? sortTypeTreasureAscending : sortTypeTreasureDescending;
            break;
        case 9:
            compare = ascending ? sortTypeAsCoreAscending : sortTypeAsCoreDescending;
            break;
        case 10:
            compare = ascending ? sortTypeFavoriteAscending : sortTypeFavoriteDescending;
            break;
        case 12:
            compare = ascending ? sortTypeBoosterAscending : sortTypeBoosterDescending;
            break;
        }
        break;
    case 10:
        compare = ascending ? sortWpnRankAscending : sortWpnRankDescending;
        break;
    case 12:
        compare = ascending ? sortGetAreaAscending : sortGetAreaDescending;
        break;
    case 13:
        compare = ascending ? sortIdAscending : sortIdDescending;
        break;
    default:
        if (order > 0x50) {
            sortFromBuff(order - 0x50);
        } else if (order > 0x40) {
            sortFromRole(order - 0x40);
        } else if (order > 0x20) {
            sortFromEnhance(order - 0x20);
        }
        return;
    }
    UIListInfo<MenuItemInfo>::sort(compare);
}

bool GfMenuItemList::sortTypeWpnAccesoryAscending(const MenuItemInfo& a, const MenuItemInfo& b) {
    ItemProperty propA;
    ItemProperty propB;
    GfItemUtil::getProperty(propA, a.m_id, 0);
    GfItemUtil::getProperty(propB, b.m_id, 0);
    if (propA.m_type != 2) {
        return false;
    }
    if (propB.m_type != 2) {
        return true;
    }
    unsigned int keyA = GfBdatItem::sys()->getPcEquipAddAtr(a.m_id);
    unsigned int keyB = GfBdatItem::sys()->getPcEquipAddAtr(b.m_id);
    if (keyA == keyB) {
        GfBdatBtl* btl = GfBdatBtl::sys();
        unsigned int effectA = btl->getBTL_EnhanceEnhanceEffect(propA.m_enhance2);
        unsigned int effectB = btl->getBTL_EnhanceEnhanceEffect(propB.m_enhance2);
        if (effectA == 0) {
            return false;
        }
        if (effectB == 0) {
            return true;
        }
        if (effectA == effectB) {
            float paramA = btl->getBTL_EnhanceParam1(propA.m_enhance2);
            float paramB = btl->getBTL_EnhanceParam1(propB.m_enhance2);
            if (paramA == paramB) {
                float param2A = btl->getBTL_EnhanceParam2(propA.m_enhance2);
                float param2B = btl->getBTL_EnhanceParam2(propB.m_enhance2);
                if (param2A == param2B) {
                    return a.m_id < b.m_id;
                }
                return param2A > param2B;
            }
            return paramA > paramB;
        }
        return effectA > effectB;
    }
    return keyA > keyB;
}

bool GfMenuItemList::sortTypeWpnAccesoryDescending(const MenuItemInfo& a, const MenuItemInfo& b) {
    ItemProperty propA;
    ItemProperty propB;
    GfItemUtil::getProperty(propA, a.m_id, 0);
    GfItemUtil::getProperty(propB, b.m_id, 0);
    if (propA.m_type != 2) {
        return false;
    }
    if (propB.m_type != 2) {
        return true;
    }
    unsigned int keyA = GfBdatItem::sys()->getPcEquipAddAtr(a.m_id);
    unsigned int keyB = GfBdatItem::sys()->getPcEquipAddAtr(b.m_id);
    if (keyA == keyB) {
        GfBdatBtl* btl = GfBdatBtl::sys();
        unsigned int effectA = btl->getBTL_EnhanceEnhanceEffect(propA.m_enhance2);
        unsigned int effectB = btl->getBTL_EnhanceEnhanceEffect(propB.m_enhance2);
        if (effectA == 0) {
            return false;
        }
        if (effectB == 0) {
            return true;
        }
        if (effectA == effectB) {
            float paramA = btl->getBTL_EnhanceParam1(propA.m_enhance2);
            float paramB = btl->getBTL_EnhanceParam1(propB.m_enhance2);
            if (paramA == paramB) {
                float param2A = btl->getBTL_EnhanceParam2(propA.m_enhance2);
                float param2B = btl->getBTL_EnhanceParam2(propB.m_enhance2);
                if (param2A == param2B) {
                    return a.m_id < b.m_id;
                }
                return param2A > param2B;
            }
            return paramA > paramB;
        }
        return effectA < effectB;
    }
    return keyA < keyB;
}

bool GfMenuItemList::sortTypeAccesoryAscending(const MenuItemInfo& a, const MenuItemInfo& b) {
    GfBdatItem* item = GfBdatItem::sys();
    if (GfItemUtil::getItemCategory(a.m_id) != 2) {
        return false;
    }
    if (GfItemUtil::getItemCategory(b.m_id) != 2) {
        return true;
    }
    GfBdatBtl* btl = GfBdatBtl::sys();
    unsigned int enhanceA = item->getPcEquipEnhance1(a.m_id);
    unsigned int enhanceB = item->getPcEquipEnhance1(b.m_id);
    unsigned int effectA = btl->getBTL_EnhanceEnhanceEffect(enhanceA);
    unsigned int effectB = btl->getBTL_EnhanceEnhanceEffect(enhanceB);
    if (effectA == 0) {
        return false;
    }
    if (effectB == 0) {
        return true;
    }
    if (effectA == effectB) {
        float paramA = btl->getBTL_EnhanceParam1(enhanceA);
        float paramB = btl->getBTL_EnhanceParam1(enhanceB);
        if (paramA == paramB) {
            float param2A = btl->getBTL_EnhanceParam2(enhanceA);
            float param2B = btl->getBTL_EnhanceParam2(enhanceB);
            if (param2A == param2B) {
                return a.m_id < b.m_id;
            }
            return param2A > param2B;
        }
        return paramA > paramB;
    }
    return effectA > effectB;
}

bool GfMenuItemList::sortTypeAccesoryDescending(const MenuItemInfo& a, const MenuItemInfo& b) {
    GfBdatItem* item = GfBdatItem::sys();
    if (a.m_type != 2) {
        return false;
    }
    if (b.m_type != 2) {
        return true;
    }
    GfBdatBtl* btl = GfBdatBtl::sys();
    unsigned int enhanceA = item->getPcEquipEnhance1(a.m_id);
    unsigned int enhanceB = item->getPcEquipEnhance1(b.m_id);
    unsigned int effectA = btl->getBTL_EnhanceEnhanceEffect(enhanceA);
    unsigned int effectB = btl->getBTL_EnhanceEnhanceEffect(enhanceB);
    if (effectA == 0) {
        return false;
    }
    if (effectB == 0) {
        return true;
    }
    if (effectA == effectB) {
        float paramA = btl->getBTL_EnhanceParam1(enhanceA);
        float paramB = btl->getBTL_EnhanceParam1(enhanceB);
        if (paramA == paramB) {
            float param2A = btl->getBTL_EnhanceParam2(enhanceA);
            float param2B = btl->getBTL_EnhanceParam2(enhanceB);
            if (param2A == param2B) {
                return a.m_id < b.m_id;
            }
            return param2A > param2B;
        }
        return paramA > paramB;
    }
    return effectA < effectB;
}

bool GfMenuItemList::sortNameDescending(const MenuItemInfo& a, const MenuItemInfo& b) {
    const char* key = GfMenuBdat::getSortKeyName();
    unsigned int keyB;  // declared before keyA: the original's else-branch copies run in this order
    unsigned int keyA;
    if (key != nullptr) {
        keyA = (unsigned int)Bdat::getVal(GfMenuBdat::getItemDataFP(a.m_type, a.m_id), key, a.m_id);
        keyB = (unsigned int)Bdat::getVal(GfMenuBdat::getItemDataFP(b.m_type, b.m_id), key, b.m_id);
    } else {
        keyA = a.m_id;
        keyB = b.m_id;
    }
    if (keyA == keyB) {
        return a.m_id < b.m_id;
    }
    return keyA > keyB;
}

bool GfMenuItemList::sortNameAscending(const MenuItemInfo& a, const MenuItemInfo& b) {
    const char* key = GfMenuBdat::getSortKeyName();
    unsigned int keyB;  // declared before keyA: the original's else-branch copies run in this order
    unsigned int keyA;
    if (key != nullptr) {
        keyA = (unsigned int)Bdat::getVal(GfMenuBdat::getItemDataFP(a.m_type, a.m_id), key, a.m_id);
        keyB = (unsigned int)Bdat::getVal(GfMenuBdat::getItemDataFP(b.m_type, b.m_id), key, b.m_id);
    } else {
        keyA = a.m_id;
        keyB = b.m_id;
    }
    if (keyA == keyB) {
        return a.m_id < b.m_id;
    }
    return keyA < keyB;
}

bool GfMenuItemList::sortRareAscending(const MenuItemInfo& a, const MenuItemInfo& b) {
    unsigned int rarityA = getSortRarity(a);
    unsigned int rarityB = getSortRarity(b);
    if (rarityA == rarityB) {
        return a.m_id < b.m_id;
    }
    return rarityA < rarityB;
}

bool GfMenuItemList::sortRareDescending(const MenuItemInfo& a, const MenuItemInfo& b) {
    unsigned int rarityA = getSortRarity(a);
    unsigned int rarityB = getSortRarity(b);
    if (rarityA == rarityB) {
        return a.m_id < b.m_id;
    }
    return rarityA > rarityB;
}

bool GfMenuItemList::sortSellPriceAscending(const MenuItemInfo& a, const MenuItemInfo& b) {
    ItemPrice priceA;
    ItemPrice priceB;
    GfItemUtil::getPrice(priceA, a.m_id, 0);
    GfItemUtil::getPrice(priceB, b.m_id, 0);
    if (priceA.m_sellPrice == priceB.m_sellPrice) {
        return a.m_id < b.m_id;
    }
    return priceA.m_sellPrice < priceB.m_sellPrice;
}

bool GfMenuItemList::sortSellPriceDescending(const MenuItemInfo& a, const MenuItemInfo& b) {
    ItemPrice priceA;
    ItemPrice priceB;
    GfItemUtil::getPrice(priceA, a.m_id, 0);
    GfItemUtil::getPrice(priceB, b.m_id, 0);
    if (priceA.m_sellPrice == priceB.m_sellPrice) {
        return a.m_id < b.m_id;
    }
    return priceA.m_sellPrice > priceB.m_sellPrice;
}

bool GfMenuItemList::sortTypeBoosterAscending(const MenuItemInfo& a, const MenuItemInfo& b) {
    ItemProperty propA;
    ItemProperty propB;
    GfItemUtil::getProperty(propA, a.m_id, 0);
    GfItemUtil::getProperty(propB, b.m_id, 0);
    if (propA.m_type != 12) {
        return false;
    }
    if (propB.m_type != 12) {
        return true;
    }
    if (propA.m_boosterKey == propB.m_boosterKey) {
        return a.m_id < b.m_id;
    }
    return propA.m_boosterKey < propB.m_boosterKey;
}

bool GfMenuItemList::sortTypeBoosterDescending(const MenuItemInfo& a, const MenuItemInfo& b) {
    ItemProperty propA;
    ItemProperty propB;
    GfItemUtil::getProperty(propA, a.m_id, 0);
    GfItemUtil::getProperty(propB, b.m_id, 0);
    if (propA.m_type != 12) {
        return false;
    }
    if (propB.m_type != 12) {
        return true;
    }
    if (propA.m_boosterKey == propB.m_boosterKey) {
        return a.m_id < b.m_id;
    }
    return propA.m_boosterKey > propB.m_boosterKey;
}

bool GfMenuItemList::sortTypeCollectionAscending(const MenuItemInfo& a, const MenuItemInfo& b) {
    ItemProperty propA;
    ItemProperty propB;
    GfItemUtil::getProperty(propA, a.m_id, 0);
    GfItemUtil::getProperty(propB, b.m_id, 0);
    if (propA.m_type != 7) {
        return false;
    }
    if (propB.m_type != 7) {
        return true;
    }
    if (propA.m_collectionKey == propB.m_collectionKey) {
        return a.m_id < b.m_id;
    }
    return propA.m_collectionKey < propB.m_collectionKey;
}

bool GfMenuItemList::sortTypeCollectionDescending(const MenuItemInfo& a, const MenuItemInfo& b) {
    ItemProperty propA;
    ItemProperty propB;
    GfItemUtil::getProperty(propA, a.m_id, 0);
    GfItemUtil::getProperty(propB, b.m_id, 0);
    if (propA.m_type != 7) {
        return false;
    }
    if (propB.m_type != 7) {
        return true;
    }
    if (propA.m_collectionKey == propB.m_collectionKey) {
        return a.m_id < b.m_id;
    }
    return propA.m_collectionKey > propB.m_collectionKey;
}

bool GfMenuItemList::sortTypeFavoriteAscending(const MenuItemInfo& a, const MenuItemInfo& b) {
    ItemProperty propA;
    ItemProperty propB;
    GfItemUtil::getProperty(propA, a.m_id, 0);
    GfItemUtil::getProperty(propB, b.m_id, 0);
    if (propA.m_type != 10) {
        return false;
    }
    if (propB.m_type != 10) {
        return true;
    }
    if (propA.m_favoriteKey == propB.m_favoriteKey) {
        return a.m_id < b.m_id;
    }
    return propA.m_favoriteKey < propB.m_favoriteKey;
}

bool GfMenuItemList::sortTypeFavoriteDescending(const MenuItemInfo& a, const MenuItemInfo& b) {
    ItemProperty propA;
    ItemProperty propB;
    GfItemUtil::getProperty(propA, a.m_id, 0);
    GfItemUtil::getProperty(propB, b.m_id, 0);
    if (propA.m_type != 10) {
        return false;
    }
    if (propB.m_type != 10) {
        return true;
    }
    if (propA.m_favoriteKey == propB.m_favoriteKey) {
        return a.m_id < b.m_id;
    }
    return propA.m_favoriteKey > propB.m_favoriteKey;
}

bool GfMenuItemList::sortTypeAsCoreAscending(const MenuItemInfo& a, const MenuItemInfo& b) {
    ItemProperty propA;
    ItemProperty propB;
    GfItemUtil::getProperty(propA, a.m_id, 0);
    GfItemUtil::getProperty(propB, b.m_id, 0);
    if (propA.m_type != 9) {
        return false;
    }
    if (propB.m_type != 9) {
        return true;
    }
    GfItemUtil::getProperty(propA, propA.m_enhance, 0);
    GfItemUtil::getProperty(propB, propB.m_enhance, 0);
    if (propA.m_coreKey == propB.m_coreKey) {
        return a.m_id < b.m_id;
    }
    return propA.m_coreKey < propB.m_coreKey;
}

bool GfMenuItemList::sortTypeAsCoreDescending(const MenuItemInfo& a, const MenuItemInfo& b) {
    ItemProperty propA;
    ItemProperty propB;
    GfItemUtil::getProperty(propA, a.m_id, 0);
    GfItemUtil::getProperty(propB, b.m_id, 0);
    if (propA.m_type != 9) {
        return false;
    }
    if (propB.m_type != 9) {
        return true;
    }
    GfItemUtil::getProperty(propA, propA.m_enhance, 0);
    GfItemUtil::getProperty(propB, propB.m_enhance, 0);
    if (propA.m_coreKey == propB.m_coreKey) {
        return a.m_id < b.m_id;
    }
    return propA.m_coreKey > propB.m_coreKey;
}

bool GfMenuItemList::sortTypeAsCoreEquipAscending(const MenuItemInfo& a, const MenuItemInfo& b) {
    ItemProperty propA;
    ItemProperty propB;
    GfItemUtil::getProperty(propA, a.m_id, 0);
    GfItemUtil::getProperty(propB, b.m_id, 0);
    if (propA.m_type != 3) {
        return false;
    }
    if (propB.m_type != 3) {
        return true;
    }
    if (propA.m_coreKey == propB.m_coreKey) {
        return a.m_id < b.m_id;
    }
    return propA.m_coreKey < propB.m_coreKey;
}

bool GfMenuItemList::sortTypeAsCoreEquipDescending(const MenuItemInfo& a, const MenuItemInfo& b) {
    ItemProperty propA;
    ItemProperty propB;
    GfItemUtil::getProperty(propA, a.m_id, 0);
    GfItemUtil::getProperty(propB, b.m_id, 0);
    if (propA.m_type != 3) {
        return false;
    }
    if (propB.m_type != 3) {
        return true;
    }
    if (propA.m_coreKey == propB.m_coreKey) {
        return a.m_id < b.m_id;
    }
    return propA.m_coreKey > propB.m_coreKey;
}

bool GfMenuItemList::sortTypeTreasureAscending(const MenuItemInfo& a, const MenuItemInfo& b) {
    ItemProperty propA;
    ItemProperty propB;
    GfItemUtil::getProperty(propA, a.m_id, 0);
    GfItemUtil::getProperty(propB, b.m_id, 0);
    if (propA.m_type != 8) {
        return false;
    }
    if (propB.m_type != 8) {
        return true;
    }
    if (propA.m_treasureKey == propB.m_treasureKey) {
        return a.m_id < b.m_id;
    }
    return propA.m_treasureKey < propB.m_treasureKey;
}

bool GfMenuItemList::sortTypeTreasureDescending(const MenuItemInfo& a, const MenuItemInfo& b) {
    ItemProperty propA;
    ItemProperty propB;
    GfItemUtil::getProperty(propA, a.m_id, 0);
    GfItemUtil::getProperty(propB, b.m_id, 0);
    if (propA.m_type != 8) {
        return false;
    }
    if (propB.m_type != 8) {
        return true;
    }
    if (propA.m_treasureKey == propB.m_treasureKey) {
        return a.m_id < b.m_id;
    }
    return propA.m_treasureKey > propB.m_treasureKey;
}

bool GfMenuItemList::sortWpnRankAscending(const MenuItemInfo& a, const MenuItemInfo& b) {
    ItemProperty propA;
    ItemProperty propB;
    GfItemUtil::getProperty(propA, a.m_id, 0);
    GfItemUtil::getProperty(propB, b.m_id, 0);
    if (propA.m_type != 1) {
        return false;
    }
    if (propB.m_type != 1) {
        return true;
    }
    if (propA.m_weaponRank == propB.m_weaponRank) {
        return a.m_id < b.m_id;
    }
    return propA.m_weaponRank < propB.m_weaponRank;
}

bool GfMenuItemList::sortWpnRankDescending(const MenuItemInfo& a, const MenuItemInfo& b) {
    ItemProperty propA;
    ItemProperty propB;
    GfItemUtil::getProperty(propA, a.m_id, 0);
    GfItemUtil::getProperty(propB, b.m_id, 0);
    if (propA.m_type != 1) {
        return false;
    }
    if (propB.m_type != 1) {
        return true;
    }
    if (propA.m_weaponRank == propB.m_weaponRank) {
        return a.m_id < b.m_id;
    }
    return propA.m_weaponRank > propB.m_weaponRank;
}

bool GfMenuItemList::sortFavoriteTimeAscending(const MenuItemInfo& a, const MenuItemInfo& b) {
    ItemProperty propA;
    ItemProperty propB;
    GfItemUtil::getProperty(propA, a.m_id, 0);
    GfItemUtil::getProperty(propB, b.m_id, 0);
    if (propA.m_type != 10) {
        return false;
    }
    if (propB.m_type != 10) {
        return true;
    }
    if (propA.m_favoriteTime == propB.m_favoriteTime) {
        return a.m_id < b.m_id;
    }
    return propA.m_favoriteTime < propB.m_favoriteTime;
}

bool GfMenuItemList::sortFavoriteTimeDescending(const MenuItemInfo& a, const MenuItemInfo& b) {
    ItemProperty propA;
    ItemProperty propB;
    GfItemUtil::getProperty(propA, a.m_id, 0);
    GfItemUtil::getProperty(propB, b.m_id, 0);
    if (propA.m_type != 10) {
        return false;
    }
    if (propB.m_type != 10) {
        return true;
    }
    if (propA.m_favoriteTime == propB.m_favoriteTime) {
        return a.m_id < b.m_id;
    }
    return propA.m_favoriteTime > propB.m_favoriteTime;
}

bool GfMenuItemList::sortGetAreaAscending(const MenuItemInfo& a, const MenuItemInfo& b) {
    unsigned int areaB;  // declared before areaA: the original's else-branch copies run in this order
    unsigned int areaA;
    if (a.m_type == 8) {
        unsigned char* fp = GfDataBdat::getFP(BDAT_ITM_TresureList);
        areaA = (unsigned short)Bdat::getVal(fp, "Zone", a.m_id);
        areaB = (unsigned short)Bdat::getVal(fp, "Zone", b.m_id);
    } else {
        areaA = a.m_id;
        areaB = b.m_id;
    }
    if (areaA == areaB) {
        return a.m_id < b.m_id;
    }
    return areaA < areaB;
}

bool GfMenuItemList::sortGetAreaDescending(const MenuItemInfo& a, const MenuItemInfo& b) {
    unsigned int areaB;  // declared before areaA: the original's else-branch copies run in this order
    unsigned int areaA;
    if (a.m_type == 8) {
        unsigned char* fp = GfDataBdat::getFP(BDAT_ITM_TresureList);
        areaA = (unsigned short)Bdat::getVal(fp, "Zone", a.m_id);
        areaB = (unsigned short)Bdat::getVal(fp, "Zone", b.m_id);
    } else {
        areaA = a.m_id;
        areaB = b.m_id;
    }
    if (areaA == areaB) {
        return a.m_id < b.m_id;
    }
    return areaA > areaB;
}

bool GfMenuItemList::sortIdAscending(const MenuItemInfo& a, const MenuItemInfo& b) {
    return a.m_id < b.m_id;
}

bool GfMenuItemList::sortIdDescending(const MenuItemInfo& a, const MenuItemInfo& b) {
    return a.m_id > b.m_id;
}

// 2.0.0's symbols name them
unsigned int GfMenuItemList::s_PrioEnhanceSortCat;
unsigned int GfMenuItemList::s_PrioRole;
unsigned int GfMenuItemList::s_PrioBuff;

void GfMenuItemList::sortFromBuff(unsigned int order) {
    s_PrioBuff = order;
    unsigned int* keys = new (getAllocator(ALLOCATOR(0)), nullptr, 0, 8) unsigned int[static_cast<unsigned int>(getSize())];
    for (unsigned int i = 0; i < getSize(); i++) {
        const MenuItemInfo& item = getContents(i);
        ItemProperty prop;
        GfItemUtil::getProperty(prop, item.m_id, 0);
        unsigned int key = 10;
        if (item.m_type == 19 && prop.m_partsSortKey != 0) {
            key = prop.m_partsSortKey == s_PrioBuff ? 0 : prop.m_partsSortKey;
        }
        keys[i] = key;
        getContents(i).m_sortIndex = i;
    }
    UIListInfo<MenuItemInfo>::sort([keys](const MenuItemInfo& a, const MenuItemInfo& b) {
        unsigned int keyA = keys[a.m_sortIndex];
        unsigned int keyB = keys[b.m_sortIndex];
        if (keyA == keyB) {
            return sortNameAscending(a, b);
        }
        return keyA < keyB;
    });
    delete[] keys;
}

void GfMenuItemList::sortFromRole(unsigned int order) {
    s_PrioRole = order;
    unsigned int* keys = new (getAllocator(ALLOCATOR(0)), nullptr, 0, 8) unsigned int[static_cast<unsigned int>(getSize())];
    for (unsigned int i = 0; i < getSize(); i++) {
        const MenuItemInfo& item = getContents(i);
        ItemProperty prop;
        GfItemUtil::getProperty(prop, item.m_id, 0);
        unsigned int key = 4;
        if (item.m_type == 16 && prop.m_role != 0) {
            key = prop.m_role == s_PrioRole ? 0 : prop.m_role;
        }
        keys[i] = key;
        getContents(i).m_sortIndex = i;
    }
    UIListInfo<MenuItemInfo>::sort([keys](const MenuItemInfo& a, const MenuItemInfo& b) {
        unsigned int keyA = keys[a.m_sortIndex];
        unsigned int keyB = keys[b.m_sortIndex];
        if (keyA == keyB) {
            return sortNameAscending(a, b);
        }
        return keyA < keyB;
    });
    delete[] keys;
}

void GfMenuItemList::sortFromEnhance(unsigned int order) {
    s_PrioEnhanceSortCat = order;
    unsigned int* keys = new (getAllocator(ALLOCATOR(0)), nullptr, 0, 8) unsigned int[static_cast<unsigned int>(getSize())];
    for (unsigned int i = 0; i < getSize(); i++) {
        keys[i] = getEnhanceSortCat(getContents(i));
        getContents(i).m_sortIndex = i;
    }
    UIListInfo<MenuItemInfo>::sort([keys](const MenuItemInfo& a, const MenuItemInfo& b) {
        unsigned int keyA = keys[a.m_sortIndex];
        unsigned int keyB = keys[b.m_sortIndex];
        if (keyA == keyB) {
            return sortNameAscending(a, b);
        }
        return keyA < keyB;
    });
    delete[] keys;
}

unsigned int GfMenuItemList::getEnhanceSortCat(const MenuItemInfo& item) {
    auto getCat = [](const ItemProperty& prop) -> unsigned int {
        if (prop.m_enhance2 == 0) {
            return 24;
        }
        GfBdatBtl* btl = GfBdatBtl::sys();
        unsigned int effect = btl->getBTL_EnhanceEnhanceEffect(prop.m_enhance2);
        if (effect == 0) {
            return 24;
        }
        unsigned int cat = btl->getBTL_EnhanceEffSortCat(effect);
        return cat == s_PrioEnhanceSortCat ? 0 : cat;
    };
    // prop in its own scope: the types the switch does not list return 24 after it ends, through the block the
    // two "no effect" returns share (the original's layout)
    {
        ItemProperty prop;
        GfItemUtil::getProperty(prop, item.m_id, 0);
        switch (item.m_type) {
        case 2:
        case 3:
            return getCat(prop);
        case 9:
            GfItemUtil::getProperty(prop, prop.m_enhance, 0);
            return getCat(prop);
        case 18:
        case 20:
            return getCat(prop);
        }
    }
    return 24;
}

}  // namespace gf

// the ID list's comparator swap (GfMenuIDList::sortFromWork, gf_menu_id_list, calls it; the original keeps its copy here)
template void std::function<bool(const gf::MenuID&, const gf::MenuID&)>::swap(std::function<bool(const gf::MenuID&, const gf::MenuID&)>&);
