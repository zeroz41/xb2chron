#include "classes/gf/GfBladeManager.h"
#include "classes/gf/GfBladeCreateInfo.h"
#include "classes/gf/GfAllocator.h"
#include "classes/gf/GfBdatItem.h"
#include "gf/GfDataBladeCreate.h"
#include "gf/GfItemUtil.h"
#include "ml/MTRand.h"
#include "gf/FileStaticVec3.h"   // Switch 2: these units construct its two constants

namespace gf {

GfBladeManager::GfBladeManager(const GfSetupParam& param) {
    _gfdbm::s_outofname = 1;
    m_initialized = true;
}

GfBladeManager::~GfBladeManager() {}

namespace _gfdbm {
int s_outofname = 1;
}  // namespace _gfdbm

void GfBladeManager::build(const GfSetupParam& param) {
#line 149
    new (getAllocator(ALLOCATOR(1)), GF_NEW_FILE, GF_NEW_LINE, 8) GfBladeManager(param);
}

void GfBladeManager::destroy() {
    GfBladeManager* manager = get();
    manager->m_initialized = false;
    delete manager;
}

void GfBladeManager::setupGame() {
    if (GfDataBladeCreate::getRareBladeAppearType() == 0) {
        GfDataBladeCreate::setRareBladeAppearType(ml::mtRand(5) + 1);
        GfDataBladeCreate::resetAssureCount();
    }
}

bool GfBladeManager::isBindRareBladeCrystal(unsigned int item) {
    if (item == 0 || GfItemUtil::getType(item) != 11) {
        return false;
    }
    GfBdatItem* bdat = GfBdatItem::get();
    return bdat != nullptr && bdat->getCrystalListBladeID(item) != 0;
}

GfBladeCreate::GfBladeCreate() {}

void GfBladeCreate::clear() {
    GfBladeCreateInfo::clear();
}

void GfBladeCreate::setupDriver(unsigned int driver) {
    m_driver = driver;
}

bool GfBladeCreate::setupCoreCrystal(unsigned int item) {
    if (GfItemUtil::isValidCrystal(item)) {
        m_coreCrystal = item;
        return true;
    }
    return false;
}

void GfBladeCreate::setupAddBooster(unsigned int item) {
    m_boosters.push_back(item);
    int idea = GfBdatItem::get()->getBoosterIdea(item);
    unsigned int category = GfBdatItem::get()->getBoosterCategory(item);
    m_idea.setLevel(category, m_idea.m_ideas[category].m_level + idea);
}

}  // namespace gf
