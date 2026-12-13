#ifndef CLASSES_GF_GFWEAPON_H
#define CLASSES_GF_GFWEAPON_H

#include "classes/gf/GfAppendHandles.h"
#include "mm/mtl/FixedVector.h"

namespace fw { class SoundPack; }
namespace gf { class QuestID; struct SDataGameSavedEvent; }
namespace gf {
// table 0x7100B54DE8: its slot 0 is GfAppendHandles's destructor, so the destructor is inline
class GfWeapon : public ::gf::GfAppendHandles {
public:
    virtual ~GfWeapon() {}  // slot 0
    // Placeholder name: nothing names it in either version (1.0.0's copy at 0x710031E054 is unnamed too). A member
    // because GfGameMount::attach calls it on its m_weapon (x0) twice, once per set. What it does: for each of the
    // ten objects of the set in use whose GfObj has a GfComAsm (obj+0x48, isKindOf GfComAsm::m_rtti), it makes the
    // idle state name GfGameUtil::makeWeaponStateIdle gives for the weapon's owner (GfGameUtil::getWeaponOwner of the
    // object's handle) and whether that owner is in battle, and sets it on layer 0 (GfComAsm::setState).
    void fn_710030BD20();
    // the resource ID (GfAppend::getRscID) of the first append in the append list of the object in use's first
    // (right) and second (left) handle; 0 without appends (the original zero-extends it: a wider return type)
    unsigned int getRscRight() const;
    unsigned int getRscLeft() const;
};
// Placeholder name: new in 3.0.1, nothing in 1.0.0's place names it. A free function because its address is in
// GfWeapon's unit next to GfGameUtil::getDriverModel, its caller (no this). What it does: the model name of the first of the
// driver's three accessories (GfDataDriver::getEquipAcce) whose GfBdatItem::getPcEquipModel name is non-empty and whose
// getPcEquipDriver is the driver ("pc/pc110602" instead of "pc/pc110601" for driver 6 with flag set); none otherwise.
// GfGameUtil::getDriverModel and GfGameUtil::getAcceDriverModel try it first.
const char* fn_71003420D0(unsigned int driverId, bool flag);
// Placeholder name: new in 3.0.1 and unnamed in 1.0.0 too (1.0.0's fn_7100356C34, called at the same places of
// GfGameUtil::setWatchedEvent). A free function because its address is in GfWeapon's unit among free placeholders
// and it takes no object of a class. What it does: fills a saved event row: the event, the time of day
// (GfFieldTime::getGameTime when GfFieldTime exists), the map weather id and weather type
// (GfFieldWeather::getCurrentMapWeatherID / getCurrentWtrType(false)) and drivers 1-9's equipped weapon and blade.
void fn_71002EEDC0(SDataGameSavedEvent& row, unsigned int event);
// Placeholder name: new in 3.0.1, nothing in 1.0.0's place names it. A free function because its address is in
// GfWeapon's unit among free placeholders and it takes only a blade id. What it does: true when
// GfGameManager::isGameTypeIra holds, the blade's trust rank (GfDataBlade::getTrustRank) is 5 and its
// getKizunaringMax equals getKizunaringCompleteNum. GfMenuObjBlKizunaRing::procAchieve passes the reference blade.
bool fn_7100354910(unsigned int blade);
// Placeholder name: new in 3.0.1, nothing in 1.0.0's place names it. A free function, placed as fn_7100354910.
// What it does: under fn_7100354910's conditions (with max <= complete), clears the byte at 0x8A1 of the blade's
// GfDataBlade::getSDataBlade, GfGameUtil::addTrustRankForKizunaRing, then GfQuestUtil::execReward of
// GfKizunaringUtil::getCompleteKizunaringReward when that gives one. GfMenuObjBlKizunaRing::procAchieve calls it
// when fn_7100354910 holds.
void fn_71003547F0(unsigned int blade);
// Placeholder name: the symbols leave it unnamed. A free function because its address is in GfWeapon's unit
// (right after GfGameUtilHana::setupDefaultParts, its one caller; no object). What it does: unless the party already
// holds as many items of the item's BDAT range as GfItemUtil::getEnableStock(item) allows (item 0 skips that test),
// takes one away (addItemBox(id, -1)) of the id of the range the box holds most of that has an unequipped handle.
void fn_710034D800(unsigned int item);
// Placeholder name: the symbols leave it unnamed. A free function: its code is in GfWeapon's unit and it takes no
// this (GfGameUtil::addTrusuPointByLastKizunaTalk is its one caller). What it does: appends the driver's three
// engaged blades (GfDataDriver::getBlade slots 0-2) that are no dummy blade and not in the list yet.
void fn_7100345840(mm::mtl::FixedVector<unsigned short, 422>& list, unsigned int driver);
// Placeholder name: new in 3.0.1, nothing in 1.0.0's place names it. A free function: its code is in GfWeapon's unit
// and it takes no this. What it does: true for quest 0x8FD, and for quest 0x80B's task 1 (it builds that task's
// QuestTaskParam first); false otherwise. Callers: GfQuestTarget::getIconType, fn_7100371D90 and
// GfMenuLocation::refreshLocatorFromQuest, which makes no locator for a task it holds for.
bool fn_7100354780(QuestID quest, unsigned int task);
// Placeholder name: new in 3.0.1, nothing in 1.0.0's place names it. A free function because its address is in
// GfWeapon's unit among free placeholders (no this). What it does: GfGameUtil::addExpBattle's per-driver step
// (it tail-calls it for one driver and calls it for each party driver): the driver's battle experience, level up
// (GfDataDriver::setLevel, SCOM_FIELD_VOICE::createLevelup, SCOM_MAXIMUM_HEAL, GfEvent::callDriverLevel).
void fn_710033CFE0(unsigned int driver, unsigned int exp);
// Placeholder name: new in 3.0.1, nothing in 1.0.0's place names it. A free function because its address is in
// GfWeapon's unit among free placeholders (no this). What it does: GfGameUtil::addExpInn's per-driver step (the
// Switch 2 copy at 0x710033CBB0 of Switch 1's fn_71002DA8FC; also called by fn_710033CC60 and fn_7100355160): adds
// experience through DataParamAcc and GfDataDriver.
void fn_710033CBB0(unsigned int driver, unsigned int exp);
// Placeholder name: the symbols leave it unnamed (1.0.0 inlines it into fn_71002DA8FC). A free function because its
// address is in GfWeapon's unit among free placeholders (no this). What it does: fn_710033CBB0's driver-1 step: the
// same experience for each of drivers 2, 3, 4 and 6 that is in the party (GfDataDriver::isAttachedParty) and
// GfDataDriver::isActivateUnuse (driver 5 is tested but never added).
void fn_7100355160(unsigned int exp);
// Placeholder names: new in 3.0.1, nothing in 1.0.0's place names them. Free functions because their addresses are in
// GfWeapon's unit among free placeholders (no this). Each takes the party's drivers (fn_710033C440's list) and adds
// to every one of them: fn_710033CC60 experience through fn_710033CBB0 (drivers 2-6 in the party and
// GfDataDriver::isActivateUnuse are dropped while driver 1 is in it), fn_710033DA40 weapon points to each weapon type
// 1-37 but 27 (DataParamAcc::addWeaponPoint, unless isScenarioMask; driver 0 stands for the party leader),
// fn_710033DDC0 SP (GfGameUtil::addSp). GfMenuObjMnu320Amiibo::fn_7100400AE0 gives an amiibo's reward through them.
void fn_710033CC60(unsigned int exp);
// Placeholder name: new in 3.0.1, nothing in 1.0.0's place names it. A free function because its address is in
// GfWeapon's unit among free placeholders (no this). What it does: the party's drivers for fn_710033CC60,
// fn_710033DA40 and fn_710033DDC0: GfPartySelect::getDriverList's lists 2 and 5, without drivers 7 and 8 and
// without the drivers not attached to the party (GfDataDriver::isAttachedParty).
void fn_710033C440(mm::mtl::FixedVector<unsigned short, 32>& drivers);
void fn_710033DA40(int point);
void fn_710033DDC0(int sp);
}  // namespace gf

#endif
