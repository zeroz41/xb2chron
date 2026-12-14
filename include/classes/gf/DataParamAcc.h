#ifndef CLASSES_GF_DATAPARAMACC_H
#define CLASSES_GF_DATAPARAMACC_H

namespace gf { class GF_OBJ_HANDLE; }
namespace gf { class SDataEnemy; }
namespace gf { class IDataObj; }
namespace gf { struct ParamObj; }
namespace gf { struct SDataIdea; }
// 2.0.0's symbols name gf::PTPOS (a party position, 0..2); GfGameParty::getHandleDriver indexes with it
// zero-extended in 2.0.0 and 3.0.1 alike, so it is unsigned
namespace gf { enum PTPOS : unsigned int; }

namespace gf {
// what kind of object a DataParamAcc reads (its constructor's third argument)
enum GimmickType : int {};  // 1: a treasure box (DataObjGmk reads its GfBdatRsc TboxList rows)

namespace _gfdac {
// room for any one IDataObj (the largest is 0x90 bytes; the name of the field is not the original's)
struct ACCMEM {
    unsigned long m_mem[0x90 / 8];
};
}  // namespace _gfdac

// table 0x7100B4C800; 0x18 bytes on GfMenuFieldSkillList::addFieldSkillFromBlade's stack. It builds the object's
// IDataObj in one of 128 slots of _gfdac::s_accbuf and forwards each accessor to it while it is valid.
class DataParamAcc {
public:
    DataParamAcc(const ParamObj& obj);
    DataParamAcc(GF_OBJ_HANDLE* handle);
    DataParamAcc(unsigned int type, unsigned int id, GimmickType gimmick);
    virtual ~DataParamAcc();  // slot 0
    void setupObjHandle(GF_OBJ_HANDLE* handle);
    void setupObjId(unsigned int type, unsigned int id, GimmickType gimmick);
    bool isValid() const;
    const char* getName() const;
    const char* getVoiceStr() const;
    // 2.0.0's symbols name getExp, getBattleExp, getDriverArts, isHideInitExtraParts, setVirtualEquipWpnAcce. What they
    // do: getDriverArts forwards its three arguments to IDataObj slot 76 (1.0.0's two-argument getDriverArts; 3.0.1's
    // DataObjDriver override picks its arts table by the third), 0 for an invalid object; isHideInitExtraParts forwards
    // a part to slot 42 (not in 1.0.0; DataObjEnemy's override), true for an invalid object; setVirtualEquipWpnAcce
    // forwards an item to slot 52 (not in 1.0.0; DataObjDriver's override asks GfDataItem::getItemType of it).
    unsigned int getObjType() const;
    const char* getModelResourceName() const;
    const char* getMotionResourceName() const;
    const char* getEffectResourceName() const;
    unsigned int getBdatId() const;  // the SCOM_ENBOOK_* creates store it (0 for an invalid object)
    // the driver's bdat id: getBdatId of a valid object of type 3 (a driver), else 0. Switch 2 emits it out of line
    // in gf_game_manager (GfGameManager::isEnableFieldAccess, GfMenuCharDataAdapter::update, GfObjUtil::
    // createVolumeFade call it); Switch 1 inlines it everywhere. Defined in gf_game_manager.cpp: an inline body
    // here gets inlined into GfMenuCharDataAdapter::update, which the original calls. The name is a placeholder.
    unsigned int fn_71003081B0() const;
    unsigned int getHp() const;
    unsigned int getLevel(bool flag) const;
    unsigned int getExp() const;
    unsigned int getBattleExp() const;
    unsigned int getExpNext(bool flag) const;
    unsigned int getWeaponPoint(unsigned int index) const;
    void addWeaponPoint(unsigned int index, int value);
    unsigned int getSkillPoint() const;
    unsigned int getDriverArts(unsigned int index, unsigned int index2, PTPOS index3) const;  // 2.0.0's symbols name it: see the comment above the block
    bool setDriverArts(unsigned int index, int value, unsigned int index2);  // was setDriverArts by position; forwards IDataObj slot 77 (see NOTES)
    unsigned int getDriverArtsLevel(unsigned int index) const;
    void setDriverArtsLevel(unsigned int index, unsigned int index2);
    unsigned int getHpMax(bool flag) const;
    unsigned int getStrength(bool flag) const;
    unsigned int getPowerEther(bool flag) const;
    unsigned int getDex(bool flag) const;
    unsigned int getAgility(bool flag) const;
    unsigned int getLuck(bool flag) const;
    unsigned int getPArmor(bool flag) const;
    // Switch 2 only: forward IDataObj::fn_7100270FB0 / fn_7100270FD0 / fn_7100270FF0 (the virtuals after getPArmor,
    // getEArmor and getCriticalRate); fn_7100547020 calls all three
    unsigned int fn_7100263C50(bool flag) const;
    unsigned int getEArmor(bool flag) const;
    unsigned int fn_7100263D10(bool flag) const;
    unsigned int getCriticalRate(bool flag) const;
    unsigned int fn_7100263DD0(bool flag) const;
    unsigned int getGuardRate(bool flag) const;
    unsigned int getAutoHate(bool flag) const;
    unsigned int getArtsHate(bool flag) const;
    unsigned int getWeaponDamage(bool flag) const;
    unsigned int getWeaponStability(bool flag) const;
    unsigned int getChestHeight() const;
    unsigned int getLandingHeight() const;
    int getIconData() const;
    unsigned int getQuestRace() const;
    unsigned int getGender() const;
    unsigned int getAttribute(int value, bool flag) const;
    // Switch 2 only (0x71002A4FA0, placed in GfDataBlade's unit): the attribute of the blade at index, through
    // TUnk_E43D70::fn_710062E580's remap (DataObjBlade(blade).getAttribute(false, index)) when the blade maps, else
    // getAttribute(index, false); GfGameUtil::getObjAttribute and setBladeSelect call it where Switch 1 called
    // getAttribute(-1, false)
    unsigned int fn_71002A4FA0(int index) const;
    // Switch 2 only (0x71002A5040, placed after fn_71002A4FA0 in GfDataBlade's unit): the blade set of the blade
    // TUnk_E43D70::fn_710062E680 maps the object's blade to, else getBladeSet(false); GfGameScene::
    // checkFieldBladeChange and the battle's blade checks call it
    int fn_71002A5040() const;
    bool isDispInitExtraParts(unsigned int index) const;
    bool isHideInitExtraParts(unsigned int index) const;  // placeholder: see the comment above the block
    bool isScenarioMask() const;
    unsigned int getRole(bool flag) const;
    int getMenuOffset() const;
    unsigned int getFootStep() const;
    unsigned int getEyeRotControl() const;
    const char* getRotateBone() const;
    unsigned int getPersonality() const;
    unsigned int getCoolTime() const;
    unsigned int getNorAtkDmgMin(bool flag) const;
    unsigned int getNorAtkDmgMax(bool flag) const;
    unsigned int getEquipAcce(unsigned int index, bool flag) const;
    int getBladeSet(bool flag) const;
    void setBladeSet(int value);
    unsigned int getBlade(int value, bool flag) const;
    unsigned int getClass(bool flag) const;
    unsigned int getEquipWeapon(int value, bool flag) const;
    unsigned int getWeaponType(int value, bool flag) const;
    unsigned int getBladePower(bool flag) const;
    unsigned int getBladeArts(unsigned int index, bool flag) const;
    unsigned int getBladeArtsEnhance(unsigned int index, bool flag) const;
    unsigned int getBladeArtsLevel(unsigned int index, bool flag) const;
    unsigned int getBladeArtsN(unsigned int index, bool flag) const;
    unsigned int getBladeArtsNH(unsigned int index, bool flag) const;
    unsigned int getBladeSkill(unsigned int index, bool flag) const;
    unsigned int getBladeSkillLevel(unsigned int index, bool flag) const;
    unsigned int getFieldSkill(unsigned int index, bool flag) const;
    unsigned int getFieldSkillLevel(unsigned int index, bool flag) const;
    unsigned int getBladeArtsH(unsigned int index, bool flag) const;
    unsigned int getBladeArtsEx(bool flag) const;
    unsigned int getBladeArtsExH(bool flag) const;
    unsigned int getBladeArtsEx2(bool flag) const;
    unsigned int getBladeArtsEx2H(bool flag) const;
    void setVirtualEquipAcc(unsigned int index, unsigned int index2);  // was setVirtualEquipAcc by position; forwards IDataObj slot 48 (see NOTES)
    void setVirtualSetBlade(unsigned int index, int value);  // was setVirtualSetBlade by position; forwards IDataObj slot 49 (see NOTES)
    void setVirtualEquipWpnChip(unsigned int index);
    void setVirtualEquipOrb(unsigned int index, unsigned int index2);
    void setVirtualEquipWpnAcce(unsigned int index);  // placeholder: see the comment above the block
    void setMenuParam();
    unsigned int getBdatIdEnParam() const;  // was isGuardFront by position; forwards IDataObj slot 112 (see NOTES)
    unsigned int getResistancePower() const;  // was getResistanceCombo by position; forwards IDataObj slot 119 (see NOTES)
    unsigned int getResistanceEther() const;  // was getInvincibleCombo by position; forwards IDataObj slot 120 (see NOTES)
    unsigned int getLevelGold() const;
    unsigned int getLevelExp() const;
    unsigned int getLevelWp() const;
    unsigned int getLevelSp() const;
    unsigned int getGenus() const;
    bool isLinkGenus() const;
    float getLinkRadius() const;
    unsigned int getGoldDivide() const;
    unsigned int getGoldDivideRev() const;
    const SDataEnemy* getSDataEnemy() const;
    void setVirtualLevel(unsigned int index);
    bool isEnbaleTarget() const;
    bool isNoCameraFade() const;
    bool isWeaponDrawDisp() const;
    const char* getCenterBone() const;
    const char* getCamBone() const;

    IDataObj* m_obj;  // 0x8: built in s_accbuf by setupObjHandle / setupObjId (the name is not the original's)
    GF_OBJ_HANDLE* m_handle;  // the object setupObjHandle was given (the name is not the original's)
};

// an object's ideas (DataParamAcc's IDataObj::getIdea), and whether it is a blade's (object type 4)
class DataIdeaAcc {
public:
    DataIdeaAcc(DataParamAcc& acc);
    DataIdeaAcc(SDataIdea& idea, bool isBlade);
    unsigned int getLevel(unsigned int idea) const;
    // adds to an idea's point through SDataIdea::setPoint; returns 0 (the return type is a guess from the code)
    unsigned int addPoint(unsigned int idea, unsigned int point);

    SDataIdea* m_idea;  // (the names are not the original's)
    bool m_isBlade;
};
}  // namespace gf

#endif
