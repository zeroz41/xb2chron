#ifndef CLASSES_GF_UNIT_710056B020_H
#define CLASSES_GF_UNIT_710056B020_H

namespace gf { class GF_OBJ_HANDLE; }
namespace gf { class GfGameWaveBattle; class TUnk_E3FD40; }
#include "mm/mtl/Vector.h"
#include "mm/mtl/FixedVector.h"

namespace gf {
// Switch 2 only: an object of unit_710056B020 that GfGameWaveBattle holds at 0x98 (fn_710054D6A0 returns it). Its
// first field points back at the GfGameWaveBattle; fn_710056C730 answers the handle of the mover the player controls
// in the wave battle. No symbol, RTTI or donor names it (the name is not the original's).
class GfWaveBattleMoverCtrl {
public:
    // GfGameWaveBattle's constructor makes it (0x40 bytes) and its destructor deletes it; both out of line
    // (fn_710056B7A0 / fn_710056B7E0)
    explicit GfWaveBattleMoverCtrl(GfGameWaveBattle* owner);
    ~GfWaveBattleMoverCtrl();

    // the party setup of the wave (0x36 bytes of data at 0x8): GfWaveBattleParty::fn_7100556A60 passes it to
    // fn_7100563C40, the Mercenaries Plus root menu (fn_71004BC820) builds one and sets it (fn_710056B800). Its
    // user-declared constructor keeps it non-POD, so assigning it copies 0x36 bytes, not 0x38 (fn_710056B800). The
    // names are not the original's.
    struct Settings {
        Settings() : m_bladeIds(), m_values(), m_flags{true} {}

        unsigned int m_bladeIds[6];  // 0x0: DataParamAcc ids of the members (fn_7100563D80 reads the six)
        int m_values[6];             // 0x18: per member (fn_710056C980; gf_obj_factory's fn_7100614BE0 reads it)
        bool m_flags[6];             // 0x30: per member (fn_710056C990; the first is set)
    };
    Settings* fn_710056B7F0();
    void fn_710056B800(const Settings& settings);
    // destroys the objects of the wave's party members (their TUnk_E3FD40 properties) and appends each destroyed
    // handle to handles (TUnk_E456C8::exec waits for them, as SCOM_DESTROY_PARTY_OBJ's with GfGameUnit::destroyParty)
    void fn_710056BB90(mm::mtl::FixedVector<GF_OBJ_HANDLE*, 32>* handles);
    int fn_710056C980(int index);
    bool fn_710056C990(int index);
    // the battle's current member index (fn_7100545C60 of the battle's +0xA0 object's +0x78 one's +0x18, at most 5)
    // picks the member (fn_7100556F50) whose first field is the handle; -1 without one
    GF_OBJ_HANDLE* fn_710056C730();
    // the handle of member index (fn_7100556F50 of the battle's watcher), -1 past 5 or without one
    // (GfWaveBattleFsmCtrl::StatePlayerNotActive asks it per pad slot)
    GF_OBJ_HANDLE* fn_710056C5E0(unsigned int index);
    // fills ids with the ids of the battle's movers (the 0x1D8-byte placeholder in unit_710056B020; unit_71005B9C90's
    // fn_71005B9F00 and fn_710065A1E0 pass an empty vector)
    void fn_710056C7A0(mm::mtl::Vector<unsigned int>& ids);

    GfGameWaveBattle* m_owner;  // the constructor's argument (the name is not the original's)
    Settings m_settings;        // 0x8 (the constructor sets the first three blade ids 1002, 1043, 1045)
};

// Switch 2 only (Mercenaries Plus): 0x48 bytes, no table: the party's shared HP, at GfWaveBattleParty's 0x58 (its
// constructor news it; constructor fn_710056B020 zeroes it). It keeps the party members' properties; the maximum is
// the sum of their WaveEffectWork first values (TUnk_E3FD40::fn_71005BBFD0), and a member joining or leaving keeps
// the current HP's rate (at least 1). The member properties ask it through TUnk_E3FD40::fn_71005BC030..fn_71005BC130.
// No symbol, RTTI or donor names it or its fields (the names are not the original's).
class GfWaveBattlePartyHp {
public:
    GfWaveBattlePartyHp();
    // drops every member (fn_710056B040, out of line: GfWaveBattleParty's destructor calls it before its delete)
    ~GfWaveBattlePartyHp();
    // adds a member / removes one, then sets the maximum and the HP at the old rate
    void fn_710056B060(TUnk_E3FD40* member);
    void fn_710056B140(TUnk_E3FD40* member);
    // when the rate fell to 0.2 or below since the last call, a random member says voice 5 (fn_71005BC810)
    void fn_710056B260();
    // sets the HP (0..m_hpMax)
    void fn_710056B2E0(int hp);

    // after a member joined or left: the HP rate (1 at no maximum), the maximum summed again over the members, and
    // the HP at that rate of it (1..m_hpMax); both 0 without members (the name is not the original's)
    void resetMax();  // inline: fn_710056B060's and fn_710056B140's code

    mm::mtl::FixedVector<TUnk_E3FD40*, 6> m_members;
    int m_hp;          // 0x38
    int m_hpMax;       // 0x3C
    float m_lastRate;  // 0x40: the rate fn_710056B260 saw last
};
}  // namespace gf

#endif
