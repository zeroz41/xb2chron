#ifndef GF_GFREQPARAM_H
#define GF_GFREQPARAM_H

#include "mm/Vec3.h"
#include "mm/mtl/FixStr.h"
#include "mm/mtl/FixedVector.h"

namespace gf {

class GF_OBJ_HANDLE;

// what a request is given (GfReqManager::addCommand takes it and deletes it once the request ran, with no
// virtual destructor)
class GfReqParam {};

// GfReqCommand::fn_7100640A90's request (8 bytes: the flag at 0, the UI object at 4); the names are not the original's
struct ReqScreenshotParam : public GfReqParam {
    bool m_keepMenu;        // set: the menus stay shown (only used when no UI object is named)
    unsigned int m_object;  // the UI object hidden for the screenshot; 0: every menu
};

// a driver's blades to set up (0xE bytes: 1.0.0's GfMenuObjBladeSet2::makeSetupBlade_Remove fills the driver,
// then the blades at 4 to 0xC). The names are not the original's.
class RQ_SETUP_BLADE {
public:
    RQ_SETUP_BLADE();
    unsigned short m_driver;
    unsigned short m_activeBlade;  // makeSetupBlade_Remove's m_blades[the driver's blade set]
    unsigned short m_blades[5];
};

// the party's drivers alone (GfGameParty::getCurrentPartyInfo fills the ten members' drivers, then the game data's
// leader). The field names are not the original's.
class RQ_SETUP_PARTY_DRIVER {
public:
    unsigned short m_drivers[10];
    unsigned int m_leader;
};

// what GfGameParty::getPartyPosition fills: one record per party slot (0x20 bytes each; the member names are
// not the original's: the constructor sets the position to mm::Vec3::zero and the rest to zero)
struct GfPartyPosInfo {
    struct Pos {
        Pos() : m_pos(mm::Vec3::zero), m_rotY(0), m_isValid(false) {}
        mm::Vec3 m_pos;
        // the y rotation setupPartyPositionByPartyPosition gives the slot's object setup (GfObjSetup::pad_30.y)
        float m_rotY;
        bool m_isValid;
    };
    Pos m_pos[9];
};

// the party to set up: ten drivers, each with the blades it engages. The names are not the original's.
class RQ_SETUP_PARTY {
public:
    // inline (SCOM_EXEC_CURRENT_BLADE::exec and the menus build one on the stack with these stores inlined; the C2
    // at 0x710028D7E8 is the weak copy GfAppendWire's unit keeps): the body resets the drivers and the Ira members
    // again
    RQ_SETUP_PARTY() : m_iraDrivers(), m_extras(), pad_114() {
        m_posInfo = GfPartyPosInfo();
        for (int i = 0; i < 10; i++) {
            m_drivers[i] = Driver();
        }
        for (int i = 0; i < 10; i++) {
            for (int j = 0; j < 3; j++) {
                m_iraDrivers[i][j] = 0;
            }
        }
    }
    // the RQ_SETUP_PARTY constructor stores these values for each driver before its own body. Not a POD, so its
    // assignment copies 0x13 bytes
    struct Driver {
        Driver() : m_driver(0), m_activeIndex(-1), m_blades(), pad_12(0) {}
        unsigned int m_driver;  // getAllBlade asks GfDataDriver::getMaxSetBladeNum with it
        unsigned int m_activeIndex;  // the engaged blade's index (replaceActBlade engages the first with the default)
        unsigned short m_blades[5];  // 0: none
        unsigned char pad_12;  // the constructor stores a byte here
    };
    // every blade the drivers engage (3.0.1's vector holds 32: its push_back asserts the size below 32)
    void getAllBlade(mm::mtl::FixedVector<unsigned int, 32>& blades) const;
    // every act blade to the common blade it stands for, and the DLC drivers to their default blades
    void replaceActBlade();

    // two more members past the drivers: replaceActBlade turns the id of one whose type is 4 into its common blade.
    // The names are not the original's.
    struct Extra {
        unsigned int m_type;
        unsigned int m_id;
    };

    Driver m_drivers[10];
    // the constructor zeroes 0xC8 to 0x115 (one memset). For an Ira game GfGameParty::getCurrentPartyInfo fills these
    // in place of m_drivers: each member's driver in the parties 0-2 (by PTPOS); the name is not the original's
    unsigned short m_iraDrivers[10][3];
    Extra m_extras[2];
    // copied with the members above (SCOM_DESTROY_PARTY_OBJ::create's copy: one memcpy of 0x115 bytes)
    unsigned char pad_114;
    // the party's positions (0x120: the constructor sets them up as GfPartyPosInfo's; the copy copies each one's
    // Vec3, float and bool). 0x240 bytes in all: GfSelectIra's copy (GfGameParty's at 0x130) ends where its
    // m_currentPartyValid (0x240) starts. The name is not the original's
    GfPartyPosInfo m_posInfo;
};

// where a map jump goes. The names are not the original's.
class GfMapjumpInfo {
public:
    // inline (no symbol; SeqManager::start_areajump/end_areajump build one on the stack). The body resets m_flags
    // as one 12-byte block (Switch 2 0x7100131AA0: str xzr [0x160] + str wzr [0x168]) and sets m_startChapter and
    // pad_162 afterwards (a separate strh 0x101 at 0x161)
    explicit GfMapjumpInfo(unsigned int map) : m_map(map), pad_4(0), pad_8(-1), pad_C(1.0f) {
        m_flags = Flags();
        m_flags.m_startChapter = true;
        m_flags.pad_162 = true;
    }
    // inline (SCOM_CREATE_PARTY_OBJ's creators build one in place): as above with no map and no flag set. The
    // positions are reset from a temporary: the original loads Vec3::zero's three floats before the first store
    GfMapjumpInfo() : m_map(0), pad_4(0), pad_8(-1), pad_C(1.0f) {
        m_posInfo = GfPartyPosInfo();
        m_flags = Flags();
    }

    // for a game loaded from save data (GfManager::startGame: the saved map, position and rotation in radians,
    // and GfDataUtil::isStartChapterSave)
    void setupForSaveData(unsigned int map, const mm::Vec3& pos, const mm::Vec3& rot, bool startChapter);

    unsigned int m_map;
    unsigned int pad_4;
    int pad_8;
    float pad_C;
    // a text of up to 31 characters (the copy runs FixStr's strlen, assert and strcpy on it)
    mm::mtl::FixStr<32> pad_10;
    // where the party stands after the jump (0x40: SCOM_CREATE_PARTY_OBJ::exec passes its copy's to
    // GfGameParty::setupPartyPositionByPartyPosition and createPos assigns one; GfMapjumpInfo's copy copies each
    // position's Vec3, then the float and the bool). The name is not the original's
    GfPartyPosInfo m_posInfo;
    // twelve bytes the constructors and the callers value-initialize as one (Switch 2: a 12-byte memset the later
    // bool stores stay apart from: GfPlayFactory::createSkipTravel keeps its strb at 0x164; Switch 1 zeroed seven
    // bytes and m_kind apart). The names are not the original's
    struct Flags {
        bool m_fromSaveData;
        bool m_startChapter;
        bool pad_162;
        bool pad_163;
        // the jump stops the player (GfPlayFactory::createMapjump wraps it in addEventPlayerStop and state 9 instead
        // of 8); the name is not the original's
        bool m_stopPlayer;
        unsigned char pad_165;
        unsigned char pad_166;
        unsigned char pad_167;
        unsigned int m_kind;  // setupForSaveData's 1
    };
    Flags m_flags;  // 0x160
};

// The requests' data (each new'd for GfReqManager::addCommand, which deletes it once the request ran). Every name
// below is inferred, not the original's.

// a save: reqSave, reqSaveForLastGame, reqAutoSave and reqSaveOption fill it
struct ReqSaveParam : public GfReqParam {
    ReqSaveParam() : m_autoSave(false), m_flag(false) {}
    unsigned int m_slot;  // a SAVESLOT; reqSaveOption's -1
    bool m_autoSave;      // reqAutoSave's
    bool m_flag;          // reqSaveForLastGame's
};

struct ReqWaitEventParam : public GfReqParam {
    float m_time;
    GF_OBJ_HANDLE* m_handle;
};

struct ReqRebuildPartyWeaponParam : public GfReqParam {
    unsigned int m_party;  // the driver's party id
    int m_bladeIndex;      // the blade's index among the driver's
};

struct ReqChangeBladeWithSetIdParam : public GfReqParam {
    unsigned int m_slot;
    int m_setId;
    bool m_flag;
};

// reqPartySwitchForIra's: it takes no arguments
struct ReqEmptyParam : public GfReqParam {};

// reqChangeParty's: the party to set up
struct ReqChangePartyParam : public GfReqParam {
    RQ_SETUP_PARTY m_party;
};

// a map execMapjump has jumped to and the controlled mover's position when it left it; the names are not the
// original's
struct MapjumpPos {
    unsigned int m_map;
    mm::Vec3 m_pos;
};

struct ReqStartScriptParam : public GfReqParam {
    mm::mtl::FixStr<32> m_name;
    unsigned int m_id;
    bool m_start;
};

// 2.0.0's symbols name it (by its destructor); the member's name is not the original's
class MapjumpPosition {
public:
    ~MapjumpPosition();
    mm::mtl::FixedVector<MapjumpPos, 1024> m_positions;
};

}  // namespace gf

#endif
