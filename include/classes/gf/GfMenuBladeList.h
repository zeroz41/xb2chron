#ifndef CLASSES_GF_GFMENUBLADELIST_H
#define CLASSES_GF_GFMENUBLADELIST_H

#include "classes/ui/UIListInfo.h"
#include "mm/mtl/FixedVector.h"

namespace gf {
// a GfMenuBladeList's content (0xC bytes): a blade and how the list shows it
class MenuBladeInfo {
public:
    // GfMenuBladeList's ctor zeroes all three words of the list's m_dummy (str xzr [0x58], stur xzr [0x5d])
    MenuBladeInfo() : m_blade(0), m_creator(0), m_index(0), m_skillLevel(0) {}
    // GfMenuObjCommonText::KizunaListener's blade entries store the id before zeroing the rest (str [0x18] before
    // stur xzr [0x1c]), which a default-constructed info given its blade afterwards does not
    explicit MenuBladeInfo(unsigned int blade) : m_blade(blade), m_creator(0), m_index(0), m_skillLevel(0) {}
    unsigned int m_blade;  // GfDataBlade's blade id (GfMenuMercenariesAdapter::update_TeamStrength)
    // GfDataBlade::getCreator's for the blade (GfMenuBladeList::updateOwner stores it; the name is not the original's)
    unsigned int m_creator;
    // sortFromFieldSkill stores the index the content had before sorting and its field skill level (the names are not
    // the original's)
    unsigned short m_index;
    unsigned short m_skillLevel;
};
}  // namespace gf

namespace gf {
// table 0x7100B5F180
class GfMenuBladeList : public ::ui::UIListInfo< ::gf::MenuBladeInfo> {
public:
    GfMenuBladeList();
    virtual ~GfMenuBladeList();  // slot 0
    static GfMenuBladeList* create();
    // the blades a driver has, added to list (GfMenuHanaAdapter::getHanaCount passes false)
    // (keepInvalid: the slots past the first are added even when no valid blade is there; the name is not the
    // original's)
    static void getBladeFromDriver(unsigned int driver, mm::mtl::FixedVector<unsigned short, 422>& list,
                                   bool keepInvalid);
    // adds the blades of every mercenary team (GfDataMercenaries::getTeamMember, teams 1..getTeamNum) not in list yet
    void setMercenaries(mm::mtl::FixedVector<unsigned short, 422>& list);
    // drops the blades 1001-1003 from list unless driver 1 owns them (1001 and 1002 stand in for each other)
    static void applyBladeSetFilter(unsigned int driver, mm::mtl::FixedVector<unsigned short, 422>& list);
    // setupFromReleasble passes it on to setup as its SetupParam
    struct ReleasbleSetup : public ::ui::UIListInfoBase::SetupParam {};
    // the blades that can be released (GfMenuObjBladeRelease::initialize)
    void setupFromReleasble(const ReleasbleSetup& setup);
    // setupFromBook's parameter (the symbol names the type): GfMenuObjBladeBook::initialize fills only the SetupParam
    struct BladeBookSetup : public ::ui::UIListInfoBase::SetupParam {};
    // the blades of the blade book (GfMenuObjBladeBook::initialize)
    void setupFromBook(const BladeBookSetup& setup);
    // setupFromTeam's parameter (1.0.0's symbol names the type; its field names are not the original's)
    class TeamSetup {
    public:
        ::ui::UIListInfoBase::SetupParam m_param;  // handed to setup
        int m_type;  // 0: the members of mercenary team m_team (GfDataMercenaries::getTeamMember)
        unsigned int m_team;
        bool m_keepEmpty;  // type 0: an empty member slot is added too (as blade 0)
    };
    void setupFromTeam(const TeamSetup& setup);
    // Switch 2 only (0x71003EAD00, this class's unit): fills the list (3 rows x 5 columns per page) from
    // GfDataBlade::getListParty and getListLeave, reading each blade's GfMenuObjUtil::getBladeRarity;
    // GfMenuObjMnu308MercenaryPlusTop's mission list refills its blade list with it
    void fn_71003EAD00();
    // setupFromDriver's parameter (the symbol names the type; its field names are not the original's): setupFromDriver
    // reads 0x14 (GfMenuObjBlWeapon2's MainListener passes 3), 0x18 (a driver id), the bytes 0x1C and 0x1E
    class DriverSetup {
    public:
        ::ui::UIListInfoBase::SetupParam m_param;  // handed to setup
        int m_type;
        unsigned int m_driver;
        bool pad_1C;
        bool pad_1D;
        bool pad_1E;
    };
    void setupFromDriver(const DriverSetup& setup);
    void updateOwner();
    // orders the list by a sort type (1.0.0's sort has the same switch; types over 100 go to sortFromFieldSkill)
    void sort(unsigned int type, bool descending);
    // 2.0.0's symbols name it. What it does: for sort types over 100 (type - 100 = a field skill id), marks
    // each blade that has that field skill (DataParamAcc::getFieldSkill/getFieldSkillLevel, slots 0-2), stores
    // the index and skill level in the info's pad, then sorts with a lambda (table 0x7100B5F238).
    void sortFromFieldSkill(unsigned int skill);
    static bool sortTimeAscending(const MenuBladeInfo& a, const MenuBladeInfo& b);
    static bool sortTimeDescending(const MenuBladeInfo& a, const MenuBladeInfo& b);
    static bool sortNameDescending(const MenuBladeInfo& a, const MenuBladeInfo& b);
    static bool sortNameAscending(const MenuBladeInfo& a, const MenuBladeInfo& b);
    static bool sortRarityAscending(const MenuBladeInfo& a, const MenuBladeInfo& b);
    static bool sortRarityDescending(const MenuBladeInfo& a, const MenuBladeInfo& b);
    static bool sortWeaponAscending(const MenuBladeInfo& a, const MenuBladeInfo& b);
    static bool sortWeaponDescending(const MenuBladeInfo& a, const MenuBladeInfo& b);
    static bool sortAttrAscending(const MenuBladeInfo& a, const MenuBladeInfo& b);
    static bool sortAttrDescending(const MenuBladeInfo& a, const MenuBladeInfo& b);
    // 2.0.0's symbols name them. What they do: order by the creator's rank (a switch on m_creator 1-6 giving 0, 1, 5,
    // 2, 3, 4; 6 otherwise), then attribute ascending, then rarity and rank descending, then blade id. The two bodies
    // are the same.
    static bool sortCreatorAscending(const MenuBladeInfo& a, const MenuBladeInfo& b);
    static bool sortCreatorDescending(const MenuBladeInfo& a, const MenuBladeInfo& b);
    static bool sortGenderDescending(const MenuBladeInfo& a, const MenuBladeInfo& b);
    static bool sortGenderAscending(const MenuBladeInfo& a, const MenuBladeInfo& b);
    // What they do: locked blades (GfDataBlade::isBladeLock, which setBladeFavorite sets) first (sortFavoriteDescending)
    // or last (sortFavoriteAscending), then born time descending, then blade id.
    static bool sortFavoriteDescending(const MenuBladeInfo& a, const MenuBladeInfo& b);
    static bool sortFavoriteAscending(const MenuBladeInfo& a, const MenuBladeInfo& b);
    // What they do: order by trust rank (GfDataBlade::getTrustRank) ascending, then rarity and rank descending,
    // then blade id. The two bodies are the same.
    static bool sortTrustAscending(const MenuBladeInfo& a, const MenuBladeInfo& b);
    static bool sortTrustDescending(const MenuBladeInfo& a, const MenuBladeInfo& b);
};
}  // namespace gf

#endif
