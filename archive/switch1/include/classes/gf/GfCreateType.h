#ifndef CLASSES_GF_GFCREATETYPE_H
#define CLASSES_GF_GFCREATETYPE_H

namespace gf {
// the values of GfInitParam::m_createType (GfObjSetup's constructor copies it) by the function that stores or tests
// them (the names are not the original's; a number where nothing names it). Switch 2 renumbers them and adds four:
// the setups store 1 (GfInitParamBlade::setupForParty), 4 (the setupForEvent of Weapon, Enemy and Blade), 5
// (setupForEventCS, setupBladeForEvent*CS), 9 (GfInitParamEnemy::setupBlade, which GfObjFactory::createEnemy calls),
// 10 (the setupForUi of Enemy and Blade); GfInitParamEnemy's constructor 6 (createGmkEnemy's stack store),
// GfChainAttack::createPartyDriver 11, GfTrinityAttack::startAttack 12, GfGameEvent::createSalvage 13,
// createUiWeapon's driver 14, event::ModelObj::setupModel and createDummyMover 15; the event tests take the bits
// 0x8030 (4, 5, 15), the UI ones 0x10C00 (10, 11, 16, GfObjUtil::getSoundCategoryNormal's table from 10), the salvage
// ones 0x22000 (13, 17), createDriverWeapon's range 14..17
enum GfCreateType : int {
    GF_CREATE_TYPE_0 = 0,
    GF_CREATE_TYPE_PARTY = 1,
    GF_CREATE_TYPE_EVENT = 2,
    GF_CREATE_TYPE_EVENT_CS = 3,
    GF_CREATE_TYPE_4 = 4,
    GF_CREATE_TYPE_ENEMY_BLADE = 5,
    GF_CREATE_TYPE_UI = 6,
    GF_CREATE_TYPE_CHAIN_ATTACK = 7,
    GF_CREATE_TYPE_TRINITY = 8,
    GF_CREATE_TYPE_SALVAGE = 9,
    GF_CREATE_TYPE_10 = 10,
    GF_CREATE_TYPE_EVENT_MODEL = 11,
    GF_CREATE_TYPE_12 = 12,
    GF_CREATE_TYPE_13 = 13,
};

// a party member's create types (the name is not the original's; Switch 2 adds GF_CREATE_TYPE_SW2_2:
// isFollowObjNotReady tests 1..2, fn_71005260B8 the bits 0x806)
inline bool isPartyCreateType(int type) {
    return type == GF_CREATE_TYPE_PARTY;
}

// an enemy blade's create types (the name is not the original's; Switch 2 adds GF_CREATE_TYPE_SW2_8: isEnemyBlade,
// GfObjAcc::getBladeId and the asset setups test (type & ~1) == 8)
inline bool isEnemyBladeCreateType(int type) {
    return type == GF_CREATE_TYPE_ENEMY_BLADE;
}
}  // namespace gf

#endif
