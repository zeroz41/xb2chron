#ifndef CLASSES_GF_UNIT_710054C580_H
#define CLASSES_GF_UNIT_710054C580_H

#include "classes/mm/mtl/PtrSingleton.h"
#include "classes/ai/State.h"
#include "classes/gf/IGfEvent.h"
#include "classes/gf/GfEvent.h"
#include "classes/fw/EffectManager.h"
#include "classes/gf/IGfObjListener.h"
#include "classes/fw/MessageObject.h"
#include "classes/fw/Camera.h"
#include "ai/Fsm.h"
#include "fw/UpdateInfo.h"
#include "mm/mtl/IntrusivePtr.h"
#include "MicroUpdater.h"
#include <new>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include "mm/mtl/StlAllocator.h"
#include "mm/mtl/FixedVector.h"
#include "mm/mtl/FixStr.h"
#include "classes/gf/GfSequentialPlay.h"  // StateResultReward deletes its signal
#include "mm/Vec3.h"
#include "mm/mtl/FixedList.h"
#include "classes/mm/mtl/List.h"  // GfWaveBattleSePlayer's played sounds
#include "classes/fw/ParamList.h"
#include "classes/gf/GfGameTarget.h"  // GfWaveBattleFsmCtrl reads GfGameTarget's parameters
#include "classes/gf/GfSound.h"  // GfWaveBattleSoundCategory's category handle
#include "gf/SoundHandle.h"
#include "gf/GfReqParam.h"  // GfWaveBattleOwnerData keeps a GfPartyPosInfo
#include "classes/gf/unit_71005519A0.h"  // GfWaveBattleEffectWorks files WaveEffectWork's modifiers

namespace fw { class Message; class SoundResource; }
class CBdatWrapper;

namespace gf { class GfSetupParam; }
namespace gf { class GfAllocator; }
namespace gf { class GfWaveBattleMoverCtrl; class GfWaveBattlePartyHp; }
namespace gf { class GfWaveBattleAiList; }
namespace gf { class GfWaveBattleResult; }
namespace gf { enum CV_PRIO : int; }
namespace gf { class GfWaveBattleProjectileList; class GfComSound; }
namespace gf { class GfMenuCallContext; class GF_OBJ_HANDLE; class GAME_VOICE_HANDLE; }
namespace gf { struct GF_PAUSE_HANDLE; }
namespace gf { class GF_SEARCH_OBJ; class GfSearchInfo; }
namespace mm { class Vec3; }
namespace gf { class GfWaveBattlePadSlotList; }
namespace gf { class GfWaveBattleArtsScene; class GfComProperty; }
namespace gf { class TUnk_E3FD40; }
namespace gf { class WaveEffectWork; struct WaveEffectParam; class IWaveEffectListener; }
namespace gf { class MsgGameWaveBattle; }

namespace gf {
// Switch 2 only: two functions of unit_710054C580 for GfGameWaveBattle (table 0x7100E3C988, 0xB0 bytes, instance at
// lbl_7101070C48), the build/destroy pair GfGameManager::initialize/finalize call like the other GfGame* modes'.
// fn_710054C580 builds the instance (operator new(0xB0), the constructor); fn_710054C5D0 deletes it through its
// virtual destructor when it exists.
void fn_710054C580(const GfSetupParam& param);
void fn_710054C5D0();

class GfGameWaveBattle;
class GfWaveBattleHitWorld;
class GfWaveBattleAttackTable;
class GfWaveBattleWork;
class GfWaveBattleObjWatcher;
class GfWaveBattleValueTable;
class GfWaveBattleObjListener;
class GfWaveBattleSoundCtrl;
class GfWaveBattleSePlayer;
class GfWaveBattleMenuContexts;
class GfWaveBattleObjective;

// table lbl_7100E3CE08 (fw::MessageObject's slots; 0x20 bytes): the object GfGameWaveBattle keeps at 0x90 and passes
// its messages to (MsgGameWaveBattle from the Mercenaries Plus play commands). Its constructor (fn_710055E030) and
// slots are in unit_710055E030's range. No symbol, RTTI or donor names it (the name is not the original's).
class GfWaveBattleMsgObj : public ::fw::MessageObject {
public:
    explicit GfWaveBattleMsgObj(GfGameWaveBattle* owner);
    virtual ~GfWaveBattleMsgObj();
    // MsgGameWaveBattle goes to fn_710055DF40 (GfArenaBattle::recieveMessage's twin)
    virtual bool recieveMessage(::fw::MessageObject* sender, ::fw::Message& msg);
    // GfArenaBattle::procMsgGameBtlArena's twin, by the message's type: 1 the owner data's fn_710055DEF0, 2 the
    // battle's fn_710054CCC0, 3 its fn_710054D2A0, 4 keeps the value as the wave id and requests state 14 when
    // fn_710054D310 holds, else makes the work (fn_710054CCE0, fn_710054D570) and requests state 4
    void fn_710055DF40(::fw::MessageObject* sender, MsgGameWaveBattle& msg);

    GfGameWaveBattle* m_owner;  // the constructor's argument (the name is not the original's)
};

// 0xC bytes that several wave-battle states keep at 0x18 (constructor fn_710055F2D0 clears its 11 bytes, the
// destructor fn_710055F2E0 is empty; both out of line). No symbol names it (the name is not the original's).
// It is a countdown: fn_710055F310 starts it for a duration, fn_710055F370 advances it (the field names are not the
// original's).
class GfWaveBattleStateData {
public:
    GfWaveBattleStateData();
    ~GfWaveBattleStateData();
    // restarts it with the duration it has: the time cleared, not finished, the first step next, running
    void fn_710055F2F0();
    // starts it for duration (the time cleared, not finished, the first step next, running)
    void fn_710055F310(float duration);
    // restarts it when it has a duration
    void fn_710055F330();
    // stops it, not finished
    void fn_710055F360();
    // while running: the first step only clears m_first; later ones add dt to the time, and once it reaches the
    // duration it stops and is finished
    void fn_710055F370(float dt);
    // finished or running (inline: EnemyStateRisingSmash's step tests both bytes through one boolean value, as
    // WaveStepTimer::fn_71005C0010 does out of line; the name is not the original's)
    bool isActive() const { return m_finished || m_running; }

    float m_duration;  // 0x0
    float m_time;      // 0x4
    bool m_finished;   // 0x8
    bool m_first;      // 0x9
    bool m_running;    // 0xA
    // 0xC bytes: unit_71005BF9A0's WaveChrParams keeps a float at 0xC, WaveStepTimer is 0xC (the property's next
    // member, 16-aligned, follows at 0xE0 from 0xC8) and unit_71005B6980's object keeps three at a stride of 0xC
};

// table lbl_7100E3C778 (fw::Camera's slots, 0xC0 bytes): the camera GfWaveBattleWork pushes on the camera manager's
// first layer (fn_710054D1B0) and pops (fn_710054D120 / its destructor). Its constructor is fn_710053EF00 (camera
// priority 0x37; it takes the allocator and the work's 0x10/0x18 objects). The name is not the original's.
// Its m_rtti (lbl_7100E3C760) has the empty name; getName returns "CameraController". Its code and vtable are
// unit_710053EF00's; its 0x10 and 0x170 objects are declared in classes/gf/unit_710053DA00.h.
class GfWaveBattleCameraWork;
struct GfWaveBattleCameraShake;

class GfWaveBattleCamera : public ::fw::Camera {
public:
    GfWaveBattleCamera(GfAllocator* allocator, GfWaveBattleValueTable* values, GfWaveBattleObjWatcher* watcher);
    virtual ~GfWaveBattleCamera();  // slot 0
    virtual const mm::mtl::RTTI* getRTTI() const;  // slot 2
    virtual const char* getName() const;  // slot 3
    virtual void onPush();  // slot 4
    virtual void onPop();  // slot 5
    virtual void onActivate();  // slot 6
    virtual void onDeactivate();  // slot 7
    // steps the controller unless paused, then looks along its view
    virtual void update(fw::UpdateInfo const& info);  // slot 8
    static mm::mtl::RTTI m_rtti;

    // hands the controller a shake (its slot 4; callers fn_71005A5B70, fn_71005A8D00)
    void fn_710053F050(const GfWaveBattleCameraShake& shake);
    // pauses (true) or resumes (false) the controller (StateExecBattle's step)
    void fn_710053F070(bool paused);
    // call the controller's slots 5, 6 and 7 (in its range, unit_710053DA00): unit_71005BA290's pad listener's
    // reset_camera, camera_front and camera_right
    void fn_710053F080();
    void fn_710053F0A0(float value);
    void fn_710053F0C0(float value);

    // the 0x10-byte object its constructor news (a flag and the 0x170-byte object fn_710053F1C0 builds from
    // the constructor's arguments) (the name is not the original's)
    GfWaveBattleCameraWork* m_work;
};

// The objects GfWaveBattleWork owns (0x10..0x70), in the order its constructor makes them. Their code is in the
// units after this one; no symbol, RTTI or donor names any of them (the names are not the original's).

// 0xBC bytes: the GfBdatMP "Value" columns, read by its constructor (fn_710053FFD0; destructor fn_7100540610)
class GfWaveBattleValueTable {
public:
    GfWaveBattleValueTable();
    ~GfWaveBattleValueTable();

    // three values blended by a factor in [-1, 1]: low at -1, mid at 0, high at 1 (the name is not the original's)
    struct Curve {
        float m_low;
        float m_mid;
        float m_high;
    };

    // the camera's values (GfWaveBattleCameraCtrl reads them through these getters); the getters keep their
    // placeholders, the field names come from the camera step's uses (fn_710053F3E0) and are not the original's
    float fn_7100540740(float t) const;  // m_pitchOffset at t (not written: see the lane's wip)
    float fn_7100540780() const;  // m_followRadius
    float fn_7100540790() const;  // m_followHeight
    float fn_71005407A0() const;  // m_followAngle
    float fn_71005407B0() const;  // m_directionRate
    float fn_71005407C0() const;  // m_followDelay
    float fn_71005407D0() const;  // m_followBlendTime
    float fn_71005407E0() const;  // m_followLead
    float fn_71005407F0() const;  // m_pitchMax
    float fn_7100540800() const;  // m_pitchMin
    float fn_7100540810() const;  // m_pitchSpeed
    float fn_7100540820() const;  // m_yawSpeed
    float fn_7100540830() const;  // m_turnBlendRate
    float fn_7100540840() const;  // m_aimTurnBlendRate
    float fn_7100540850() const;  // m_wallOffset

    float m_followRadius;      // 0x0: Value row 0
    float m_followHeight;      // 0x4
    float m_followAngle;       // 0x8: the camera compares its cosine
    float m_directionRate;     // 0xC
    float m_followDelay;       // 0x10
    float m_followBlendTime;   // 0x14
    float m_followLead;        // 0x18
    Curve m_distance[2];       // 0x1C: by distance kind (fn_7100540620, unit_710053DA00)
    Curve m_height[2];         // 0x34: by distance kind (fn_71005406B0, unit_710053DA00)
    Curve m_pitchOffset;       // 0x4C: added to the pitch
    float m_pitchMax;          // 0x58
    float m_pitchMin;          // 0x5C
    float m_pitchSpeed;        // 0x60
    float m_yawSpeed;          // 0x64
    float m_turnBlendRate;     // 0x68
    float m_aimTurnBlendRate;  // 0x6C
    float m_wallOffset;        // 0x70: the wall test's (fn_7100560CC0)
    float m_values[18];        // 0x74: the other Value rows, read elsewhere
};

// table lbl_7100E3CD28 (0x840 bytes): a GfObjManager listener (constructor fn_7100556D40, slot 0 fn_7100559920)
class GfWaveBattleObjWatcher : public ::gf::IGfObjListener {
public:
    GfWaveBattleObjWatcher();
    virtual ~GfWaveBattleObjWatcher();  // slot 1
    virtual void listenerGfObj(OBJEVT evt, GF_OBJ_HANDLE* handle, unsigned int arg);
    // switches GfWaveBattleArtsScene turns off while it plays (false) and back on after (true); in its range
    void fn_71005583A0(bool on);
    void fn_7100558440(bool on);
    void fn_71005585F0(bool on);
    void fn_7100558760(bool on);
    void fn_71005587F0(bool on);
    void fn_7100558820(bool on);
    void fn_71005589D0(bool on);
    // takes target as the current target (in its range, unit_7100556D40; -1: none); unit_71005BA290's pad listener
    // passes its property's target on pad enable and -1 on reset_target
    void fn_7100558C20(GF_OBJ_HANDLE* target);
    // while it is active, shows or hides handle's party member (TUnk_E3FD40::fn_71005BCBC0; bit 0x400 of its m_state
    // set while hidden); GfWaveBattleArtsScene::fn_71005467C0 calls it
    void fn_7100558B80(GF_OBJ_HANDLE* handle, bool on);
    // while it is active, removes the two effects of each of the six party slots' properties (TUnk_E3FD40::
    // fn_71005BCCF0, fn_71005BCD30); GfWaveBattleArtsScene::fn_71005467C0 calls it
    void fn_7100557F90();
    // when handle's enemy setup asks for it (GfObjSetupEnemy::m_partyVoice), each of the six party slots' properties
    // may call out (TUnk_E3FD40::fn_71005BC700); fn_7100558D50 calls it
    void fn_7100559470(GF_OBJ_HANDLE* handle);
    // keeps handle in the first free one of slots 67..76 (its index the slot's id) when its gimmick is of kind 3,
    // unless one of them holds it already (GfWaveBattleObjListener::fn_710055B090's form); listenerGfObj calls it
    void fn_7100559570(GF_OBJ_HANDLE* handle);
    // the same for a gimmick of kind 0x12 in slots 77..86
    void fn_7100559740(GF_OBJ_HANDLE* handle);
    // listenerGfObj's for an object of kind 5 (event 1): an enemy setup made as kind 7 or 8 has the party call out
    // (fn_7100559470) and takes the first free one of the enemy slots 6..35 (an enemy blade: 36..65) unless one holds
    // handle; only the handle is kept (event 2 fills the property)
    void fn_7100558D50(GF_OBJ_HANDLE* handle);
    // false while one of the 30 slots from the seventh holds a handle whose property passes fn_71005B8800, true
    // otherwise or while it is not active (unit_7100556D40's range; GmkMplus::fn_71006AC180 calls it on
    // GfGameWaveBattle::fn_710054D630's result)
    bool fn_7100557E60();
    // true unless, while it is active, the object at 0x640 (its handle at 0x638 not -1) is up and its property keeps
    // HP (its 0x44 above 0); GfWaveBattleParty::fn_7100556BC0 reads it as a lost defense (unit_7100556D40's range)
    bool fn_7100557EE0();
    // true unless, while it is active, one of the six party slots' properties (TUnk_E3FD40) passes fn_71005BC0F0:
    // GfWaveBattleParty::fn_7100556BC0 reads it as the party down (unit_7100556D40's range)
    bool fn_7100557D20();
    // whether, while it is active, one of the party's properties (TUnk_E3FD40) in the first slots is up and has
    // element attr (unit_7100556D40's range; WaveComboBalls::fn_71005BDE00 skips the balls a party member counters)
    bool fn_7100557B20(unsigned char attr);
    // while it is active, vibrates the pad of each of the six party slots whose property (TUnk_E3FD40) is up with
    // vibration (fw::PadManager::fn_710018D460); the fever's fn_710055AA10 passes its MP_Common row 49 when the
    // gauge fills (in unit_7100556D40's range)
    void fn_71005580A0(int vibration);
    // while it is active, sets the pad actions (TUnk_E3FD40::m_padEnable) of the six party slots' properties: 0x3FFF
    // for mode 1, 0x3F00 for 2, none otherwise (StateStartWave's onEnter passes 2, its onLeave 0; in
    // unit_7100556D40's range)
    void fn_7100558530(int mode);
    // has each of the six party slots' properties look for a target (TUnk_E3FD40::fn_71005BBD80; StateStartWave's
    // step; in unit_7100556D40's range)
    void fn_7100558C90();
    // the elements (bit element-1) the party's members up have (in unit_7100556D40's range; the element voice)
    unsigned int fn_7100557540();
    // the elements (bit element-1) of the enemies up in the 30 slots from the seventh, the ORed
    // GfComPropertyWaveEnemy::fn_71005B88B0 of those passing fn_71005B8800 (in unit_7100556D40's range)
    unsigned int fn_71005574A0();

    struct Slot;
    // the slot at index, none past the 87 (GfMenuWaveSlotAdapter's members look their slot up by it)
    Slot* fn_7100556F50(unsigned int index);
    // the slot index of handle (GfMenuWaveSlotAdapter::changeGfObj keeps it)
    int fn_7100556E20(GF_OBJ_HANDLE* handle);
    // the slot holding handle, none for -1 or when no slot holds it
    Slot* fn_7100556EE0(GF_OBJ_HANDLE* handle);
    // how many of the first six slots hold a handle
    int fn_7100556E90();
    // whether none of the first six slots holds a handle
    bool fn_7100557F50();
    // the current target's slot (fn_7100558C20 sets it)
    Slot* fn_7100558C10();
    // the slots holding a handle into out: the six party ones (fn_7100557120), the 30 enemy ones from the seventh
    // (fn_7100557260); the party property's target searches (fn_71005BBBC0, fn_71005BBD80, fn_71005BC700) ask them
    void fn_7100557120(std::vector<Slot*, ::mm::mtl::StlAllocator<Slot*> >& out);
    void fn_7100557260(std::vector<Slot*, ::mm::mtl::StlAllocator<Slot*> >& out);
    // the first party slot holding a property that is up, has an enabled pad slot of pad number 0 (the guide's
    // conditions ask it)
    Slot* fn_7100556F70();
    // while it is active: whether a party member's first sound trigger is ready
    bool fn_7100557770();
    // while it is active: whether an enemy slot's property passes fn_71005B8800 and lies within radius of pos
    bool fn_7100557A40(float radius, const ::mm::Vec3& pos);
    // while it is active: whether an enemy slot's property passes fn_71005B8800 and fn_71005B8F30
    bool fn_7100557900();
    // while it is active: whether an enemy slot's property passes fn_71005B8800 and has kind 2 or 3 (its 0x3C)
    bool fn_71005579A0();
    // slot 66 (the field gimmick's, its property a TUnk_E3FD08) into out when it holds a handle (EnemyStateBattle's
    // target pick, fn_71005ADC20)
    void fn_7100557390(std::vector<Slot*, ::mm::mtl::StlAllocator<Slot*> >& out);

    // one watched object: the constructor sets each of the 87 to {-1, null, -1}; fn_7100557120 hands the camera
    // controller the first six that hold a handle (the names are not the original's)
    struct Slot {
        GF_OBJ_HANDLE* m_handle;
        // the camera controller reads its id (+0x50) and position; for an enemy it is a GfComPropertyWaveEnemy, for a
        // party member a TUnk_E3FD40 (GfMenuWaveSlotAdapter picks by the object's type, 5 or 4)
        GfComProperty* m_property;
        int m_id;  // 0x10: -1 for none; GfMenuWaveSlotAdapter takes a slot only when it is not negative
        unsigned char pad_14[0x4];
        // inline (the name is not the original's): it holds an object, its property and an id
        bool isUsed() const {
            return m_handle != reinterpret_cast<GF_OBJ_HANDLE*>(-1) && m_property != nullptr && m_id >= 0;
        }
        // inline (the name is not the original's): it holds an enemy (the 30 enemy slots' ids follow the party's six).
        // One member so the id load is speculated with the others: callers get the original's single ccmp chain
        bool isEnemy() const { return isUsed() && m_id >= 6; }
    };

    Slot m_slots[87];
    // 0x830: the slot fn_7100558C20 takes as the current target, null for none (the name is not the original's)
    Slot* m_target;
    // fn_7100558530 changes nothing while it is clear; StateStartBattle's onLeave sets it (the name is not the
    // original's)
    bool m_active;  // 0x838
    // 0x839: set with m_active cleared, by the constructor, StateLeave's onEnter and StateResultReward's step; no
    // reader in its unit (the name is not the original's)
    bool m_idle;
    unsigned char pad_83a[0x6];
};

// 0xA8 bytes (constructor fn_7100547F50 takes the allocator; destructor fn_71005481C0): three
// std::unordered_set<GF_OBJ_HANDLE*> on that allocator (libc++'s __hash_table, 0x38 bytes each: the cityhash of the
// pointer, nodes {next, hash, handle}), each reserved for 256 by the constructor. GfFobjDropitem adds its items
// (fn_71002E1340: kinds 0-2 to the first, kind 3 to the second; fn_71002E1560 to the third) and its destroy removes
// them from all three. No symbol, RTTI or donor names it (the class, member and field names are not the original's).
class GfWaveBattleHashTable {
public:
    typedef std::unordered_set<GF_OBJ_HANDLE*, std::hash<GF_OBJ_HANDLE*>, std::equal_to<GF_OBJ_HANDLE*>,
                               ::mm::mtl::StlAllocator<GF_OBJ_HANDLE*> >
        HandleSet;

    explicit GfWaveBattleHashTable(GfAllocator* allocator);
    ~GfWaveBattleHashTable();
    // add handle to the first / second / third set
    void fn_7100548470(GF_OBJ_HANDLE* handle);
    void fn_71005484A0(GF_OBJ_HANDLE* handle);
    void fn_71005484D0(GF_OBJ_HANDLE* handle);
    // remove handle from the first / second / third set
    void fn_7100548500(GF_OBJ_HANDLE* handle);
    void fn_7100548570(GF_OBJ_HANDLE* handle);
    void fn_71005485E0(GF_OBJ_HANDLE* handle);
    // the first / second / third set (StateEndWave::fn_7100576060 reads them)
    HandleSet& fn_7100548650();
    HandleSet& fn_7100548660();
    HandleSet& fn_7100548670();
    // the handle of the first / second set's object with a transform nearest to pos and its squared distance;
    // false (handle -1) when there is none (fn_71005BC860 asks)
    bool fn_7100548680(const ::mm::Vec3& pos, GF_OBJ_HANDLE*& handle, float& distanceSq);
    bool fn_7100548780(const ::mm::Vec3& pos, GF_OBJ_HANDLE*& handle, float& distanceSq);

    HandleSet m_dropItems;       // 0x0: kinds 0-2
    HandleSet m_kind3DropItems;  // 0x38: kind 3
    HandleSet m_otherDropItems;  // 0x70: fn_71002E1560's
};

// 8 bytes tying the watcher to the hash table (constructor fn_71005491C0; destructor fn_71005495B0). Its code, the
// template instances it makes and the static init are one TU (unit_710054A650; its split starts at 0x71005491C0).
class GfWaveBattleObjLink {
public:
    // 0x150 bytes (constructor fn_7100549230; destructor fn_7100549600): each step (fn_7100549A20) it takes the
    // watcher's party slots, gives each party member and the target it heads for (an enemy or a kind 1/2 gimmick) a
    // circle, pushes the circles of members heading for one target out of that target and out of each other, and keeps
    // each member's resulting goal position and whether it is still on its way (for 0.1 seconds). No symbol, RTTI or donor
    // names it (the class, member and field names are not the original's).
    class Impl {
    public:
        // one party member's circle (0x40 bytes, made per step on the allocator)
        struct Member {
            int m_slot;               // 0x0: the property's party slot
            float m_radius;           // 0x4: 0.1 heading for a gimmick, else 1.0
            bool m_reached;           // 0x8: within the target's circle
            bool m_unused9;           // 0x9: (no reader)
            bool m_fixed;             // 0xA: (no writer seen) kept in place when pushing
            bool m_pushed;            // 0xB: moved by a neighbour this step
            ::mm::Vec3 m_position;    // 0x10
            ::mm::Vec3 m_start;       // 0x20
            ::mm::Vec3 m_goal;        // 0x30
        };
        // one target's circle (0x20 bytes, kept per handle)
        struct Target {
            GF_OBJ_HANDLE* m_handle;  // 0x0
            float m_radius;           // 0x8
            ::mm::Vec3 m_position;    // 0x10
        };
        typedef std::vector<GfWaveBattleObjWatcher::Slot*, ::mm::mtl::StlAllocator<GfWaveBattleObjWatcher::Slot*> >
            SlotList;
        typedef std::vector<Member*, ::mm::mtl::StlAllocator<Member*> > MemberList;
        typedef std::unordered_map<GF_OBJ_HANDLE*, Target*, std::hash<GF_OBJ_HANDLE*>, std::equal_to<GF_OBJ_HANDLE*>,
                                   ::mm::mtl::StlAllocator<std::pair<GF_OBJ_HANDLE* const, Target*> > >
            TargetMap;
        typedef std::unordered_map<GF_OBJ_HANDLE*, MemberList, std::hash<GF_OBJ_HANDLE*>, std::equal_to<GF_OBJ_HANDLE*>,
                                   ::mm::mtl::StlAllocator<std::pair<GF_OBJ_HANDLE* const, MemberList> > >
            GroupMap;

        Impl(GfAllocator* allocator, GfWaveBattleObjWatcher* watcher, GfWaveBattleHashTable* table);
        ~Impl();
        // forgets every member, target and group (deleting them)
        void fn_7100549740();
        void fn_7100549A20(const ::fw::UpdateInfo& info);

        GfAllocator* m_allocator;             // 0x0
        GfWaveBattleObjWatcher* m_watcher;    // 0x8
        GfWaveBattleHashTable* m_hashTable;   // 0x10
        SlotList m_slots;                     // 0x18: the watcher's party slots this step
        MemberList m_members;                 // 0x38
        TargetMap m_targets;                  // 0x58
        GroupMap m_groups;                    // 0x90: the members heading for each target
        bool m_moving[6];                     // 0xC8: per slot: its member has not reached its target (cleared 0.1
                                              // seconds after the last step that set it)
        ::mm::Vec3 m_goals[6];                // 0xD0: per slot
        float m_movingTimers[6];              // 0x130: per slot: what is left of m_moving's 0.1 seconds
    };

    GfWaveBattleObjLink(GfAllocator* allocator, GfWaveBattleObjWatcher* watcher, GfWaveBattleHashTable* table);
    ~GfWaveBattleObjLink();
    // the slot's goal position and whether its member is still on its way (the party property's fn_71005BB610 / fn_71005BC550 ask them
    // for its m_slot)
    const ::mm::Vec3& fn_710054A650(int slot);
    bool fn_710054A660(int slot);
    // StateExecBattle's step calls fn_7100549A00 then fn_7100549720, its onLeave tail-calls fn_71005499F0
    void fn_7100549720();
    void fn_71005499F0();
    void fn_7100549A00(const ::fw::UpdateInfo& info);

    Impl* m_impl;  // (the name is not the original's)
};

// table lbl_7100E3CD50 (0xF8 bytes): a second GfObjManager listener (constructor fn_710055AD50): it keeps the wave
// battle's gimmicks of kind 0x40 whose property is a TUnk_E3FD08, in ten slots of the watcher's form. Its code is in
// unit_7100559D50 after GfWaveBattleFever's. No symbol or RTTI names it (the name is not the original's).
class GfWaveBattleObjListener : public ::gf::IGfObjListener {
public:
    GfWaveBattleObjListener();
    virtual ~GfWaveBattleObjListener();  // slot 1
    // a created object (event 2, argument 8) is taken by fn_710055B090, a destroyed one (event 4) let go by
    // fn_710055B260
    virtual void listenerGfObj(OBJEVT evt, GF_OBJ_HANDLE* handle, unsigned int arg);
    // how many slots hold a handle (fn_7100578660)
    unsigned int fn_710055AE80() const;
    // GfWaveBattleArtsScene turns it off while it plays (false) and back on after (true): each kept gimmick's
    // property shows or hides its object (TUnk_E3FD08::fn_71005BA170)
    void fn_710055AF00(bool on);
    // keeps handle in the first free slot (its index the slot's id) when its gimmick is of kind 0x40 and its
    // property a TUnk_E3FD08, unless a slot holds it already
    void fn_710055B090(GF_OBJ_HANDLE* handle);
    // clears every slot holding handle
    void fn_710055B260(GF_OBJ_HANDLE* handle);

    // inline (the constructor and the destructor clear every slot; the name is not the original's)
    void clear() {
        for (GfWaveBattleObjWatcher::Slot& slot : m_slots) {
            slot.m_handle = reinterpret_cast<GF_OBJ_HANDLE*>(-1);
            slot.m_property = nullptr;
            slot.m_id = -1;
        }
    }

    GfWaveBattleObjWatcher::Slot m_slots[10];  // 0x8 (m_property: the gimmick's TUnk_E3FD08)
};

// 0xE0 bytes with an ai::Fsm of its own (constructor fn_710055B430; destructor fn_710055B700)
// It is the wave battle's GfGameTarget (its twin: the same parameter list, searches, fading targets and state
// machine, per party member; its two states' getName strings name them). The member names follow GfGameTarget's
// and are not the original's.
class GfWaveBattleFsmCtrl {
public:
    class StatePlayerNotActive;
    class StateAutoTargetGimmick;
    // a party member's target (0x10 bytes, fn_710055C040 news one per member), GfGameTarget's m_target/m_fading/
    // m_fadeTimer (the names are not the original's)
    struct Target {
        GF_OBJ_HANDLE* m_target;  // -1 for none
        bool m_fading;            // a target losing its validity stays the parameter's m_fadeTime
        float m_fadeTimer;

        // fn_710055C040's inline construction: no target
        Target() : m_target(reinterpret_cast<GF_OBJ_HANDLE*>(-1)), m_fading(false), m_fadeTimer(0.0f) {}

        // GfGameTarget's inline setTarget/resetTarget, and the fading start of its StateAutoTarget::update
        void set(GF_OBJ_HANDLE* target) {
            if (m_target != target) {
                m_target = target;
                m_fading = false;
            }
        }
        void reset() {
            if (m_target != reinterpret_cast<GF_OBJ_HANDLE*>(-1)) {
                m_target = reinterpret_cast<GF_OBJ_HANDLE*>(-1);
                m_fading = false;
            }
        }
        void fade() {
            if (m_target != reinterpret_cast<GF_OBJ_HANDLE*>(-1) && !m_fading) {
                m_fading = true;
                m_fadeTimer = 0.0f;
            }
        }
    };

    GfWaveBattleFsmCtrl();
    ~GfWaveBattleFsmCtrl();
    // GfGameTarget::setup's twin: takes the parameter list and sets up the two states (once: m_setup); the
    // constructor calls it
    void fn_710055B600();
    // GfGameTarget::cleanup's twin (once set up); the destructor calls it
    void fn_710055B7E0();
    // GfGameTarget::updateImpl's twin: the fading targets' timers, then the state machine
    void fn_710055B900(const fw::UpdateInfo& info);
    // GfGameTarget::createSearchObj's twin: a search around each player
    void fn_710055BD00();
    // a Target per player (fn_710055C040)
    void fn_710055C040();
    // GfGameTarget::setTargetNearest's twin for player index's target
    bool fn_710055C1C0(unsigned int index, const ::mm::mtl::FixedList<GfSearchInfo*, 256>& list);
    // GfGameTarget's inline getParam
    const GfGameTarget::Param* getParam() const {
        return static_cast<const GfGameTarget::Param*>(m_paramList->getAdapter(0).m_entry->m_data);
    }
    // GfGameTarget::gevSwapFormation's twin: the player at index1 takes index0's place (its search follows the new
    // player's frame, its target is reset); GfWaveBattleWork's slot 2 passes its two indices on
    void fn_710055B980(unsigned int index0, unsigned int index1);
    // the target of the member whose object handle is handle (its 0x98 handles beside its 0xB8 targets); -1 when
    // it is not one (in its range, unit_710055B430; the wave player's access plugin asks it)
    GF_OBJ_HANDLE* fn_710055BBE0(GF_OBJ_HANDLE* handle) const;
    // whether target (not -1, an object with attribute bit 0) is the target of another member than handle's
    // (in its range; the wave player's access plugin passes its old target on only when not)
    bool fn_710055BC40(GF_OBJ_HANDLE* handle, GF_OBJ_HANDLE* const& target) const;

    bool m_setup;  // fn_710055B600 sets it, fn_710055B7E0 clears it
    ::ai::Fsm m_fsm;  // the states: 0 StatePlayerNotActive, 1 StateAutoTargetGimmick
    // per player (StatePlayerNotActive fills m_players; its onLeave makes the searches and targets): the search
    // around it (-1 for none), its handle, its target
    std::vector<GF_SEARCH_OBJ*, ::mm::mtl::StlAllocator<GF_SEARCH_OBJ*> > m_autoSearches;
    std::vector<GF_OBJ_HANDLE*, ::mm::mtl::StlAllocator<GF_OBJ_HANDLE*> > m_players;
    std::vector<Target*, ::mm::mtl::StlAllocator<Target*> > m_targets;
    ::mm::mtl::IntrusivePtr< ::fw::ParamList> m_paramList;  // the parameter manager's list 0 (GfGameTarget's)
};

// 0x28 bytes: a SoundHandle and a GfSound category handle (constructor fn_710055D980; destructor fn_710055D9D0)
class GfWaveBattleSoundCategory {
public:
    GfWaveBattleSoundCategory();
    ~GfWaveBattleSoundCategory();
    // GfArenaJingle::update's twin: counts m_delay down by the frame's time, then plays m_bgm (category 3) and, once
    // that BGM stops playing, runs fn_710055DAE0 (inline)
    void fn_710055D9F0(const ::fw::UpdateInfo& info);
    // puts its category volume back (1, 1), stops its BGM and clears the handle; GfWaveBattleParty::fn_7100556C90 calls
    // it (code in unit_710055D980; GfArenaJingle's stop twin)
    void fn_710055DAE0();

    // the fields mirror GfArenaJingle (Switch 1's twin: same constructor, update and stop code); the names are not
    // the original's
    SoundHandle m_handle;  // GfSound::playBgm's
    GF_SE_CATEGORY_HANDLE* m_category;  // GfSound::createCategoryHandle's; -1 before
    float m_delay;  // time left before m_bgm plays
    float m_fadeTime;  // playBgm's time
    unsigned int m_bgm;  // playBgm's ID
    unsigned char pad_24[0x4];
};

// 0x140 bytes (constructor fn_710055DC10 takes the GfGameWaveBattle; destructor fn_710055DC30)
class GfWaveBattleOwnerData {
public:
    explicit GfWaveBattleOwnerData(GfGameWaveBattle* owner);
    ~GfWaveBattleOwnerData();
    // StateLeave's step calls them in this order before it lets the battle go (code in unit_710055D980); the
    // second waits (GfGameWaveBattle::fn_710054CBE0) and the retry and setup states call it too
    void fn_710055DCF0();
    void fn_710055DEA0();
    // StateRetry's and StateSetupBattle's: the map jump to the wave battle's map, m_playArg
    // (GfPlayFactory::fn_710038DBF0 with the flags 1, 0); sets m_busy
    void fn_710055DCA0();
    // sets m_playArg (code in unit_710055D980)
    void fn_710055DC40(unsigned int arg);
    // unless the battle's fn_710054D310 holds, keeps GfGameManager::getMapJumpID and the party's positions
    // (GfGameParty::getPartyPosition) in m_returnPoint
    void fn_710055DC50();
    void fn_710055DEF0();  // clears m_busy

    // the map jump and party positions fn_710055DC50 keeps (0x130 bytes; its constructor, fn_710055DB60, is out of
    // line). The names are not the original's.
    struct ReturnPoint {
        ReturnPoint();
        unsigned int m_mapJump;
        GfPartyPosInfo m_posInfo;
    };

    GfGameWaveBattle* m_owner;  // the constructor's
    // set by fn_710055DCA0 and fn_710055DCF0 once they start their sequential play; fn_710055DEA0 waits while it is
    // set, fn_710055DEF0 clears it (the name is not the original's)
    bool m_busy;
    // fn_710055DC40 sets it; fn_710055DCA0 passes it to fn_710038DBF0 (the name is not the original's)
    unsigned int m_playArg;
    ReturnPoint m_returnPoint;
};

// Switch 2 only (Mercenaries Plus): 0x1C0 bytes, no table: a wave party member's chara data, one of the six
// GfWaveBattleStorage keeps first (fn_710055EC90 picks the one whose m_objId is the object's). The member's property
// (TUnk_E3FD40, unit_71005BA290) keeps it. No symbol, RTTI or donor names it or its fields (the names are not the
// original's).
struct WavePartyChrData {
    unsigned char pad_0[0xC];
    // 0xC: the name of the bone fn_71005BA6E0 makes the property's bone frame from, and the bone the property's
    // fn_71005BCAB0 starts its effect on (its length is not known: up to m_element)
    char m_boneName[0x19];
    // 0x25: the member's element (GfComBehaviorWavePlayer::procAnimCallback hands it to
    // GfComSound::setAttributeVariable; fn_7100557540 takes bit element-1 of a mask)
    unsigned char m_element;
    unsigned char pad_26[0x2];
    float m_effectScale;  // 0x28: the scale the property's fn_71005BCAB0 starts its "cmn_000_007" effect at
    unsigned char pad_2c[0x4];
    // 0x30: the member's height: GfWaveBattleEffectCtrl's hate arrows end 0.82 of it above the ring (fn_710055D060)
    float m_height;
    unsigned char pad_34[0x4];
    // 0x38: six values the property's fn_71005BB270 hands its effect work as base values (WaveEffectParam, in the
    // order 0, 1, 2, 4, 5, 3); the first is the member's share of the party's HP
    int m_baseValues[6];
    // 0x50: a rate GfComBehaviorWavePlayer::fn_71005A8D00 scales the hit by (one minus it)
    float m_hitCutRate;
    unsigned char pad_54[0x20];
    int m_objId;  // 0x74: what fn_710055EC90 compares with the object's GfObjSetupBlade (its 0x10)
    unsigned char pad_78[0x4];
    unsigned int m_chrBlMpId;  // 0x7C: its CHR_Bl_MP row (GfBdatChrBlMP)
    // 0x80: GfBdatMP rows fn_71005BA6E0 takes the largest of eight values of
    mm::mtl::FixedVector<unsigned int, 16> m_mpIds;
    // 0xC8 and 0x110: the MP rows of the second and third attack of the combo (PlayerStateAttack's entry builds the
    // attack's events from m_mpIds, m_mpIds2 or m_mpIds3 by the property's m_count)
    mm::mtl::FixedVector<unsigned int, 16> m_mpIds2;
    mm::mtl::FixedVector<unsigned int, 16> m_mpIds3;
    // 0x158: a fourth such list (GfWaveBattleStorage's destructor clears the count of all four; what reads it is not
    // known, the name is not the original's)
    mm::mtl::FixedVector<unsigned int, 16> m_mpIds4;
    unsigned char pad_1A0[0x4];
    // 0x1A4: 1, 2 or 3 (fn_71005BC1D0 picks the "EtherCube" rows of the GfDataBdat sheet by it)
    unsigned char m_role;
    unsigned char pad_1A5[0x1B];
};

// 0x3000 bytes (constructor fn_710055E0B0; destructor fn_710055EC20)
class GfWaveBattleStorage {
public:
    GfWaveBattleStorage();
    ~GfWaveBattleStorage();
    // the party member's chara data whose m_objId is the id of the handle's object setup (a GfObjSetupBlade's 0x10);
    // nullptr for none and for the -1 handle (code in unit_710055DF00)
    WavePartyChrData* fn_710055EC90(GF_OBJ_HANDLE* handle);

    // 0x0: the six party members' chara data (the name is not the original's)
    WavePartyChrData m_partyChrData[6];
    unsigned char pad_A80[0x2580];
};

// Switch 2 only (Mercenaries Plus): 0x48 bytes at GfWaveBattleSoundCtrl's 0x18 (constructor fn_710056EDD0 takes the
// allocator, the watcher and the sound control). It calls out the party's element advantage: per element 1-8 of the
// enemies up (the watcher's fn_71005574A0 mask) it keeps the time since that element showed up, and once it is 4 s
// old and a party member has the countering element (fn_7100557540) it requests that element's voice (ids 6-13).
// No symbol, RTTI or donor names it or its fields (the names are not the original's).
class GfWaveBattleElementVoice {
public:
    // the time an enemy element has been up (0x8 bytes, a map value; constructor fn_710056EDC0 takes the element)
    struct Element {
        explicit Element(unsigned char element);
        unsigned char m_element;
        float m_time;
    };

    GfWaveBattleElementVoice(GfAllocator* allocator, GfWaveBattleObjWatcher* watcher, GfWaveBattleSoundCtrl* owner);
    // the per-frame step (GfWaveBattleSoundCtrl::fn_710056F980 passes the frame's delta time)
    void fn_710056EE00(float deltaTime);

    GfWaveBattleObjWatcher* m_watcher;  // 0x0
    GfWaveBattleSoundCtrl* m_owner;     // 0x8
    // 0x10: the enemy elements up and their times, by element
    std::unordered_map<unsigned char, Element, std::hash<unsigned char>, std::equal_to<unsigned char>,
                       ::mm::mtl::StlAllocator<std::pair<const unsigned char, Element> > >
        m_elements;
};

// 0xD0 bytes with a SoundHandle (constructor fn_710056F4C0 takes the allocator and the watcher; destructor
// fn_710056F760): plays the mercenary voices of the 34-entry table lbl_7100E3CE38 by id, one at a time by priority,
// some once per battle, some no more often than their group's interval
class GfWaveBattleSoundCtrl {
public:
    // a voice group's wait: the time since one of its voices played and how long the group waits (0x8 bytes, a map
    // value; constructor fn_710056F4B0; the names are not the original's)
    struct Interval {
        explicit Interval(float interval);
        float m_time;
        float m_interval;
    };
    // a voice of the table: its path, whether it plays once per battle, its priority (a voice cuts a playing one
    // of lower priority) and its group (the group waits, 0 for none); 0x10 bytes (the names are not the original's)
    struct VoiceInfo {
        const char* m_name;
        bool m_once;
        signed char m_priority;
        unsigned char m_group;
    };

    GfWaveBattleSoundCtrl(GfAllocator* allocator, GfWaveBattleObjWatcher* watcher);
    ~GfWaveBattleSoundCtrl();
    // GfGameWaveBattle::fn_710054D0E0 calls it second: forgets the voices played once and restarts the group waits
    void fn_710056F860();
    // a sound request by id (in its range, unit_710056EE00; it may stop the playing voice first); true once made.
    // unit_71005BA290's TUnk_E3FD88 asks 25 and 26
    bool fn_710056F260(int id);
    // whether voice id may play: not yet played if it plays once, its group's wait over
    bool fn_710056FA00(unsigned char id);
    // the per-frame step (the end-wave and exec-battle states' steps pass the frame's info): the element voice,
    // then the group waits
    void fn_710056F980(const fw::UpdateInfo& info);

    SoundHandle m_handle;            // 0x0: the voice playing
    unsigned char m_playingId;       // 0x10: its id, 0 for none
    GfWaveBattleElementVoice m_elementVoice;  // 0x18
    // 0x60: the once-only voices already played
    std::unordered_set<unsigned char, std::hash<unsigned char>, std::equal_to<unsigned char>,
                       ::mm::mtl::StlAllocator<unsigned char> >
        m_played;
    // 0x98: the voice groups' waits, by group
    std::unordered_map<unsigned char, Interval, std::hash<unsigned char>, std::equal_to<unsigned char>,
                       ::mm::mtl::StlAllocator<std::pair<const unsigned char, Interval> > >
        m_intervals;
};

// 0x38 bytes: plays sound effects (bdat "volume"; constructor fn_71005710E0 takes the GfGameWaveBattle; destructor
// fn_7100571240)
class GfWaveBattleSePlayer {
public:
    // a sound played once per key: the (pack, slot, key) fn_71005713E0 / fn_7100571600 played and the time since,
    // dropped by fn_7100571880 once it reaches m_interval (0x10 bytes, a list node's value; the names are not the
    // original's)
    struct PlayedSe {
        unsigned int m_pack;
        unsigned int m_slot;
        int m_key;
        float m_time;
    };

    explicit GfWaveBattleSePlayer(GfGameWaveBattle* owner);
    ~GfWaveBattleSePlayer();
    // the constructor's tail: m_interval from MP_Common row 55's "Value" %, then requests "/sound/se/se_btl_mer.xsp"
    // (category 4, max 8 sounds) and loads its sound bank ("<file>.bnk")
    void fn_7100571130();
    // the destructor's head: forgets the played sounds, unloads the bank and releases m_resource
    void fn_71005712C0();
    // plays BTL_SE "volume" row id of m_resource's pack (category 0); true when it played. GfWaveBattleWork's slot 2
    // calls it with 9
    bool fn_71005717E0(int id);
    // ages the played sounds by the frame's time, dropping those at m_interval (the running battle states' step)
    void fn_7100571880(const ::fw::UpdateInfo& info);
    // fn_71005713E0's twin for a source of m_resource's own pack (pack 0xE2): plays source id's name
    bool fn_7100571600(GfComSound* sound, unsigned int id, int attribute, unsigned char volumeKind,
                       const mm::Vec3& offset, int key, bool withoutSlow);
    // waits a frame at a time (the owner's fn_710054CBE0(0)) until the object at its 0x30 is gone or its slot 3
    // answers true (StateSetupBattle's step; in unit_71005710E0's range)
    void fn_7100571920();
    // plays the battle sound of the "tag" row (pack, slot) with sound at offset, its attribute variable set to
    // attribute meanwhile; volumeKind 1 takes MP_Common row 0x1C's "Value" %, 2 the row's "volume", others 0.8.
    // A key other than -1 plays it once per (pack, slot, key). False when nothing played (slot 0 or no row). The
    // wave projectile (unit_7100639270) plays its muzzle and impact sounds so.
    bool fn_71005713E0(GfComSound* sound, unsigned int pack, unsigned int slot, int attribute,
                       unsigned char volumeKind, const mm::Vec3& offset, int key, bool withoutSlow);

    // the names are not the original's
    GfGameWaveBattle* m_owner;  // the constructor's
    float m_interval;  // how long a keyed sound stays played (fn_7100571130)
    mm::mtl::List<PlayedSe> m_played;  // over gf::getAllocator(0)
    ::fw::SoundResource* m_resource;  // se_btl_mer.xsp
};

// 0x270 bytes: the GfBdatMP "Group" rows (constructor fn_7100571AE0 takes the allocator; destructor fn_7100571C60)
class GfWaveBattleGroupTable {
public:
    // 0x80 bytes at 0x1D0 (constructor fn_71005719B0 clears the two lists and constructs the countdown): the wave
    // properties fn_7100573DF0 takes, the voices playing and a countdown (the names are not the original's)
    struct Voices {
        Voices();
        // the countdown steps by dt; once it finishes, the first property's voice of kind 6 (fn_71005BC810) is kept
        // in m_handles and the property dropped, and while properties are left it runs again for 2-3 seconds
        // (fn_7100573C00 ends with it)
        void fn_71005719D0(float dt);

        // StateResultWin's onEnter pushes the property it picks (fn_7100573DF0)
        mm::mtl::FixedVector<TUnk_E3FD40*, 6> m_properties;  // 0x0
        // fn_7100573F20 stops and drops each one
        mm::mtl::FixedVector<GAME_VOICE_HANDLE*, 6> m_handles;  // 0x38
        GfWaveBattleStateData m_countdown;  // 0x70
    };

    // 0x10 bytes: the chance a voice of a kind plays, in m_chance when m_property is set and its fn_71005BB7B0
    // holds, else in m_otherChance (constructors fn_7100571A90 and fn_7100571AA0, out of line; fn_71005740C0 makes
    // them; the names are not the original's)
    struct VoiceChance {
        explicit VoiceChance(float chance);
        VoiceChance(TUnk_E3FD40* property, float chance, float otherChance);

        TUnk_E3FD40* m_property;  // 0x0
        float m_chance;           // 0x8
        float m_otherChance;      // 0xC
    };

    // 0x20 bytes, one per object and voice kind (constructor fn_7100571AB0, out of line): a voice of the kind plays
    // the first time it is asked for, later only once m_wait has run down (fn_7100573C00 steps it) and the chance
    // draws it; each play waits m_interval again (fn_71005740C0; the names are not the original's)
    struct VoiceTimer {
        VoiceTimer(const VoiceChance& chance, float interval);

        VoiceChance m_chance;  // 0x0
        float m_interval;      // 0x10
        float m_wait;          // 0x14
        bool m_first;          // 0x18
    };

    // 0x10 bytes: a voice kind's row of the table fn_7100573F80 and fn_7100574480 read (lbl_7100C32278, 16 rows;
    // the names are not the original's)
    struct VoiceRow {
        int m_voice;           // 0x0: the voice number when the group has none
        float m_volume;        // 0x4: 0.8 in every row
        CV_PRIO m_prio;        // 0x8
        unsigned char m_results;  // 0xC: the m_result bits it may play under
        bool m_onObject;       // 0xD: played on the object (else as voice type 6)
    };

    // 0x20 bytes: the voice a play builds from its row (the names are not the original's)
    struct VoicePlay {
        mm::mtl::FixStr<16> m_name;  // 0x0: the prefix and the voice number, "%s%06d"
        float m_volume = 0.0f;       // 0x14
        CV_PRIO m_prio = CV_PRIO();  // 0x18
        bool m_onObject = false;     // 0x1C
    };

    // the timers of one voice kind (or kinds), by object
    typedef std::unordered_map<GF_OBJ_HANDLE*, VoiceTimer*, std::hash<GF_OBJ_HANDLE*>, std::equal_to<GF_OBJ_HANDLE*>,
                               ::mm::mtl::StlAllocator<std::pair<GF_OBJ_HANDLE* const, VoiceTimer*> > >
        TimerMap;
    // a group's voice numbers by voice kind (fn_71005729A0 reads them from GfBdatMP sheet 0x205: "Attack" kinds 0-2,
    // "WaveFinish" 3, "EnemySpawn" 4, "LowHitPoint" 5, "Win" 6, "Dead" ...)
    typedef std::vector<int, ::mm::mtl::StlAllocator<int> > VoiceList;
    typedef std::unordered_map<unsigned char, VoiceList*, std::hash<unsigned char>, std::equal_to<unsigned char>,
                               ::mm::mtl::StlAllocator<std::pair<const unsigned char, VoiceList*> > >
        KindVoices;
    typedef std::unordered_map<unsigned short, KindVoices*, std::hash<unsigned short>, std::equal_to<unsigned short>,
                               ::mm::mtl::StlAllocator<std::pair<const unsigned short, KindVoices*> > >
        GroupVoices;

    explicit GfWaveBattleGroupTable(GfAllocator* allocator);
    ~GfWaveBattleGroupTable();
    // GfGameWaveBattle::fn_710054D0E0 calls it last: every timer deleted, the timer maps emptied
    void fn_7100572180();
    // m_voices.m_properties shuffled (ml::mtRand), cut down to the last three, the countdown run for 2-3 seconds
    // (StateResultWin's onEnter)
    void fn_7100573E20();
    // whether a voice of kind may play for handle now (property's chance; nullptr for none): kinds without a timer
    // map always; otherwise its timer, made on first use, decides (see VoiceTimer)
    bool fn_71005740C0(unsigned char kind, GF_OBJ_HANDLE* handle, TUnk_E3FD40* property);
    // reads property's object (in its range, unit_7100571C60); unit_71005BA290's pad listener passes its property
    // and 8 on pad enable. Plays a voice: GfGameVoice::playVoice's handle (tail of its path), nullptr without one
    // (both callers pass a TUnk_E3FD40 and it reads TUnk_E3FD40's fields: m_params[2] as the group,
    // m_voicePrefix; the body in lane p69's wip takes a TUnk_E3FD40*)
    GAME_VOICE_HANDLE* fn_7100573F80(GfComProperty* property, int kind);
    // WaveAttrChange::fn_71005BF560's voice of kind for handle: prefix and the row's own number
    GAME_VOICE_HANDLE* fn_7100574480(GF_OBJ_HANDLE* handle, const char* prefix, int kind);
    // a random voice number of group's kind list (0 when the group or kind has none)
    int fn_7100574560(unsigned char kind, unsigned int group);
    // the per-frame step every running battle state calls with its update info (code in unit_7100571C60)
    void fn_7100573C00(const ::fw::UpdateInfo& info);
    // StateResultReward calls it when it leaves the reward (in its range, unit_7100571C60)
    void fn_7100573F20();
    // pushes property onto m_voices.m_properties (StateResultWin's onEnter, for the property it picks)
    void fn_7100573DF0(TUnk_E3FD40* property);
    // removes id from its list of ids at 0x250 (when there; code in unit_7100571C60); the wave property's
    // fn_71005BB1D0 passes its third bdat value (TUnk_E3FD40::m_params[2])
    void fn_7100573820(unsigned int id);
    // pushes the nonzero voice numbers of row id onto list: column's own value, or with count > 1 the values of
    // "<column>1" .. "<column><count>" (fn_71005729A0's helper). fn_71005729A0 has the count-1 calls inlined with the
    // table pointer kept in a register, which a file-local inline helper gives (lane q5b wip); a member until
    // fn_71005729A0 is written, so that it is emitted
    static void fn_71005735A0(const CBdatWrapper& bdat, const char* column, int count, int id, VoiceList* list);

    GfAllocator* m_allocator;  // 0x0: the constructor's; the timers and the voice lists are made on it
    // the timer maps by the voice kinds fn_71005740C0 keeps them for (the names are not the original's)
    TimerMap m_kind0Timers;     // 0x8
    TimerMap m_kind1Timers;     // 0x40
    TimerMap m_kind2Timers;     // 0x78
    TimerMap m_kind16Timers;    // 0xB0: kinds 16-18
    TimerMap m_kind4Timers;     // 0xE8
    TimerMap m_kind11Timers;    // 0x120: kinds 11-13
    TimerMap m_kind5Timers;     // 0x158
    // 0x190: the battle's result: StateResultWin sets 2, StateResultLose 4 (the name is not the original's)
    unsigned char m_result;
    // 0x192: the first "Group" row (GfBdatMP sheet 0x56) whose value is 0x57, 0x58, 0x59 (the constructor)
    unsigned short m_groupRows[3];
    GroupVoices m_groupVoices;  // 0x198: by group id (fn_71005729A0)
    Voices m_voices;  // 0x1D0
    // 0x250: the group ids fn_71005729A0 loads (fn_7100573820 removes one)
    mm::mtl::FixedVector<unsigned int, 6> m_groupIds;
};

// 0x68 bytes: ten GfMenuCallContext::create results (constructor fn_710055F3C0 takes the GfGameWaveBattle;
// destructor fn_710055F440), the call contexts of the wave battle's HUD menus (Switch 2's mnu3xx layouts), and the
// calls that open, show and close those menus. No symbol names it (the class, field and role names are not the
// original's; the menus are named by the attach id their own initialize uses).
class GfWaveBattleMenuContexts {
public:
    explicit GfWaveBattleMenuContexts(GfGameWaveBattle* owner);
    ~GfWaveBattleMenuContexts();
    // GfWaveBattleWork's constructor calls it with the party's m_menuTarget
    void fn_710055F620(void* target);
    void fn_710055F630();  // GfMenuManager::loadBchUI
    void fn_710055F640();  // GfMenuManager::unloadBchUI
    // waits (GfGameWaveBattle::fn_710054CBE0(0) per try) until GfMenuManager::isLoadedBchUI
    void fn_710055F660();
    // the HUD on: the gauge and bonus menus shown
    void fn_710055F6A0();
    // the HUD off and the target menus shown
    void fn_710055F6D0();
    void fn_710055F720();  // the time menu's fn_71004CCE20
    // opens the HUD menus on their contexts (once: m_hudOpen) and shows the target menus; the enemy status comes
    // back when fn_710055F7E0 hid it. GfWaveBattleArtsScene's end calls it unless its argument is set
    void fn_710055F730();
    // closes what fn_710055F730 opened and hides the target menus; enemyStatus keeps the enemy status to show again
    void fn_710055F7E0(bool enemyStatus);
    // starts the element effect menu for combo
    void fn_710055F870(int combo);
    // GfWaveBattleArtsScene's end calls it when its scene ran with the menu (its 0x52 byte)
    void fn_710055F8A0();
    // whether a menu is up: GfWaveBattleArtsScene::fn_7100546E80 takes no request while it is
    bool fn_710055F8B0();
    // opens the wave-enemy target info for handle on a new context (GfMenuObjTargetInfo::fn_7100521530, at the
    // object's menu offset)
    void fn_710055F8C0(GF_OBJ_HANDLE* handle, GfMenuCallContext*& context);
    // closes a target-info menu and releases its context
    void fn_710055F930(GfMenuCallContext*& context);
    // open a field-gimmick menu of kind 0, 1 and 2 for handle on a new context (at the object's menu offset)
    void fn_710055F990(GF_OBJ_HANDLE* handle, GfMenuCallContext*& context);
    void fn_710055FA00(GF_OBJ_HANDLE* handle, GfMenuCallContext*& context);
    void fn_710055FA80(GF_OBJ_HANDLE* handle, GfMenuCallContext*& context);
    // close a field-gimmick menu of kind 0, 1 and 2 and release its context
    void fn_710055FB00(GfMenuCallContext*& context);
    void fn_710055FB60(GfMenuCallContext*& context);
    void fn_710055FBC0(GfMenuCallContext*& context);
    // opens a PC-target menu for handle on a new context at menu offset offsetId
    void fn_710055FC20(GF_OBJ_HANDLE* handle, int offsetId, GfMenuCallContext*& context);
    // closes a PC-target menu and releases its context
    void fn_710055FC90(GfMenuCallContext*& context);
    void fn_710055FCF0();  // the telop menu's fn_71004CABE0 on m_telopContextA
    void fn_710055FD00();  // the fever menu's fn_71004B48B0, then the telop menu's fn_71004CABF0 on m_telopContextB
    // the telop menu's calls on m_telopContextC (the first two answer the telop's fn_71004CAAB0 / fn_71004CABA0:
    // StateStartBattle's and StateStartWave's steps wait for fn_710055FD80 only when they are true)
    bool fn_710055FD30();
    bool fn_710055FD40(unsigned int wave);  // StateStartWave (0x7100577DE0) passes the wave in w1
    void fn_710055FD50();
    void fn_710055FD60();
    void fn_710055FD70();
    bool fn_710055FD80();  // whether m_telopContextC is set and ended
    bool fn_710055FDE0();  // whether the result menu's context is active
    void fn_710055FDF0();  // SCOM_TARGET_UI::create with no object
    // StateResultReward's onEnter calls it: hands a cleared request to the sound control (m_owner's 0x8) and the
    // result menu (m_resultContext) (code in unit_710055F200's range)
    void fn_710055FD90();
    // SCOM_TARGET_UI::create for handle while the HUD is on
    void fn_710055FE00(GF_OBJ_HANDLE* handle);
    // passes value to the enemy status menu when handle is GfMenuManager's target
    void fn_710055FE20(GF_OBJ_HANDLE* handle, unsigned int value);
    // opens a damage value at pos (level 2 when strong is set)
    void fn_710055FE70(int value, unsigned char target, const mm::Vec3& pos, bool strong, bool large, bool flag1,
                       bool special);
    // opens a damage buff at pos named by BDAT 0x11's row 10 ("Name", "Icon"), text in BDAT 0x19E
    void fn_710055FED0(const mm::Vec3& pos);
    void fn_710055FF70();  // the time menu's fn_71004CCFC0

    GfGameWaveBattle* m_owner;               // 0x0
    void* m_target;                          // 0x8: fn_710055F620's
    GfMenuCallContext* m_elementEffContext;  // 0x10
    GfMenuCallContext* m_bonusContext;       // 0x18
    GfMenuCallContext* m_telopContextA;      // 0x20
    GfMenuCallContext* m_feverContext;       // 0x28
    GfMenuCallContext* m_telopContextB;      // 0x30
    GfMenuCallContext* m_missionContext;     // 0x38
    GfMenuCallContext* m_pcGaugeContext;     // 0x40
    GfMenuCallContext* m_pcStatusContext;    // 0x48
    GfMenuCallContext* m_telopContextC;      // 0x50
    GfMenuCallContext* m_resultContext;      // 0x58
    bool m_hudOn;                            // 0x60
    bool m_enemyStatus;                      // 0x61: fn_710055F7E0's argument
    bool m_hudOpen;                          // 0x62
};

// 0x10 bytes (constructor fn_710055F200): GfGameSpeed requests by bit, two speeds and the play speed it started at.
// fn_710055F290(speed, slot) sets the slot's bit and speed, fn_710055F250(slot) clears them; both then set
// GfGameSpeed's 0x20 speed to the first set slot's (1 when none). The name is not the original's.
class GfWaveBattleGameSpeed {
public:
    // keeps GfGameSpeed's play speed, no slot set
    GfWaveBattleGameSpeed();
    // puts GfGameSpeed's play speed back
    ~GfWaveBattleGameSpeed();
    void fn_710055F250(unsigned int slot);
    void fn_710055F290(float speed, unsigned int slot);

    // (the field names are not the original's)
    unsigned int m_slots;  // 0x0: bit n set while m_speeds[n] applies
    float m_speeds[2];     // 0x4
    float m_playSpeed;     // 0xC: GfGameSpeed's play speed at the constructor
};

// 0x460 bytes (constructor fn_710055C960, code in unit_710055C1C0) at GfWaveBattleParty's 0x28: the wave battle's
// hate rings, a Switch 2 rework of btl::HateRingManager (same RING_DATA reset, UpdateArrow, UpdateRing and SetData
// bodies, without the singleton and the handle): a ring per enemy slot 6..35 of GfWaveBattleObjWatcher, aimed at a
// party slot 0..5 or at 0x42 (the gimmick the party defends, kept in party index 6). No symbol, RTTI or donor names
// it (the class, member and field names are not the original's; the RING_DATA and field names follow 3.0.1 Switch
// 1's HateRingManager).
class GfWaveBattleEffectCtrl {
public:
    // one enemy's ring and arrow (HateRingManager::RING_DATA without its handle: the watcher's slot has it)
    struct RING_DATA {
        RING_DATA() : m_target(-1), m_arrowTime(0.0f), m_ringEffect(0), m_arrowEffect(0) { m_pos = mm::Vec3::zero; }
        // HateRingManager's RING_DATA::Reset
        void Reset() {
            m_target = -1;
            m_arrowTime = 0.0f;
            fw::EffectManager* effect = fw::EffectManager::sys();
            if (m_ringEffect != 0) {
                effect->destroyHateRingVec(m_ringEffect);
            }
            if (m_arrowEffect != 0) {
                effect->destroyHateArrow(m_arrowEffect);
            }
            m_ringEffect = 0;
            m_arrowEffect = 0;
            m_pos = mm::Vec3::zero;
        }

        mm::Vec3 m_pos;  // where the arrow ends (the target's ring position, raised) once taken
        int m_target;  // the party slot it points at (0..5, 0x42), -1 for none
        float m_arrowTime;  // the arrow's animation time in 30ths of a second: grows to 15, then -1 (done)
        unsigned int m_ringEffect;  // EffectManager::createHateRingVec's handle
        unsigned int m_arrowEffect;  // EffectManager::createHateArrow's handle
    };

    // whether target is a party slot a ring can point at (0..5 or the gimmick 0x42)
    static bool isPartyTarget(int target) { return (target >= 0 && target < 6) || target == 0x42; }
    // the party index of target: the gimmick 0x42 keeps index 6
    static int getPartyIndex(int target) { return target == 0x42 ? 6 : target; }

    // sets m_enabled and runs fn_710055CAA0 (inline in it)
    GfWaveBattleEffectCtrl();
    // runs fn_710055CB40
    ~GfWaveBattleEffectCtrl();
    // clears the party rings and counts and starts it (StateRetry's and StateSetupBattle's steps)
    void fn_710055CAA0();
    // destroys every ring and arrow and stops it (the destructor, StateEndBattle's onEnter)
    void fn_710055CB40();
    // HateRingManager::UpdateProc: counts the enemies per party slot, drops the rings nobody aims at, moves the
    // arrows (StateExecBattle's step)
    void fn_710055CC90(const fw::UpdateInfo& info);
    // HateRingManager::UpdateRing: the party slot's ring at pos turned by dir (PlayerStateBattle's step)
    void fn_710055CD00(int target, const mm::Vec3& pos, const mm::Vec3& dir);
    // HateRingManager::SetData: enemy slot index aims at the party slot target
    void fn_710055CE00(int index, int target);
    // HateRingManager::UpdateArrow
    void fn_710055D060(int index, RING_DATA& ring, float deltaTime);
    // switches the enemy rings on (true) or off (false: resets them all)
    void fn_710055D340(bool on);
    // counts the enemies aiming at each party slot; resets the ring of an enemy whose property fails
    // GfComPropertyWaveEnemy::fn_71005B8800
    void fn_710055D420();
    // destroys the ring of each party slot no enemy aims at
    void fn_710055D590();
    // moves the 30 arrows
    void fn_710055D6C0(const fw::UpdateInfo& info);

    RING_DATA m_rings[30];  // by enemy slot - 6
    mm::Vec3 m_partyPos[7];  // 0x3C0: where each party slot's ring is (fn_710055CD00 stores it)
    unsigned int m_ringEffects[7];  // 0x430: each party slot's EffectManager::createHateRing handle
    unsigned char m_hateEnemyNum[7];  // 0x44C: how many enemies aim at each party slot
    bool m_active;  // 0x453: set by fn_710055CAA0, cleared by fn_710055CB40
    bool m_enabled;  // 0x454: fn_710055D340's switch
};

// the wave battle's party members (0xA0 bytes, at GfWaveBattleWork's 0x78; constructor fn_7100556420): fn_7100556F50
// picks the member whose first field is a mover handle. The name is not the original's.
// Switch 2 only (Mercenaries Plus): 0x40 bytes, no table: what GfWaveBattleParty's constructor news at 0x60
// (fn_710056C9E0 takes the GfGameWaveBattle and makes a GfMenuCallContext at 0x8; handle at 0x10, -1 for none; a
// vector at 0x18). unit_71005BA290's pad listener asks it for menu 2 on pause and 1 on help. No symbol, RTTI or
// donor names it (the name is not the original's).
class GfWaveBattleMenuCaller {
public:
    // makes the call context, no pause, and room for 8 requests
    explicit GfWaveBattleMenuCaller(GfGameWaveBattle* owner);  // fn_710056C9E0
    // releases the call context
    ~GfWaveBattleMenuCaller();  // fn_710056CAC0
    // clears m_stopped (StateExecBattle's onLeave)
    void fn_710056CB40();
    // StateExecBattle's step: notes whether the frame's time step is zero, then runs the menu it shows: with none,
    // pauses (GfPause kind 26) and opens the first request (1: the help HUD; 2: common window 313, whose choice 2
    // lists the tips and 0 ends the battle (the owner's fn_710054CCC0); 3..21: the tip of id kind - 1); once the
    // menu is done, lets the pause go
    void fn_710056CB50(const ::fw::UpdateInfo& info);
    // whether a menu is open (its handle is set or its list is not empty)
    bool fn_710056CD00() const;
    // queues menu kind (once)
    void fn_710056CD20(int kind);

    // the "no pause" handle (GfPause: -1 for none)
    static GF_PAUSE_HANDLE* noPause() { return reinterpret_cast<GF_PAUSE_HANDLE*>(-1); }

    // (the names are not the original's)
    GfGameWaveBattle* m_owner;    // 0x0
    GfMenuCallContext* m_context;  // 0x8: the menus' call context (GfMenuCallContext::create)
    GF_PAUSE_HANDLE* m_pause;     // 0x10: while a menu is shown
    std::vector<unsigned char, mm::mtl::StlAllocator<unsigned char> > m_requests;  // 0x18: the menu kinds queued
    unsigned char m_kind;          // 0x38: the kind shown
    unsigned char m_state;         // 0x39: 0 none shown, 1 shown, 2 the tips list over the common window
    bool m_stopped;                // 0x3A: the frame's time step is zero
};

// what GfWaveBattleParty's constructor news at 0x8 (constructor fn_7100540860): a list of {id, count} pairs
// (pointers, from its 0x8). The wave objective's count (GfMenuWaveBattleAdapter) asks it for its enemy's. No symbol,
// RTTI or donor names it (the class name is not the original's).
class GfWaveBattleCountList {
public:
    // one counted enemy: its id, the count so far and the count the objective asks for (the names are not the
    // original's)
    struct Entry {
        Entry(int id, int target) : m_id(id), m_count(0), m_target(target) {}
        int m_id;
        int m_count;
        int m_target;
    };

    GfWaveBattleCountList(mm::mtl::IAllocator* allocator);
    ~GfWaveBattleCountList();
    // one entry per condition of the objective (its enemy and count), all or any of them needed as it says
    // (GfWaveBattleParty::fn_7100556A60)
    void fn_71005408A0(const GfWaveBattleObjective& objective);
    // the count kept for id, -1 when it has none
    int fn_7100540C80(unsigned short id) const;
    // deletes every entry and empties the list (StateEndBattle's onEnter; code in unit_7100540B20)
    void fn_7100540B20();
    // adds count to the count of every entry for id (fn_71002DFC30)
    void fn_7100540BA0(int id, int count);
    // whether the list has entries (GfWaveBattleParty::fn_7100556BC0)
    bool fn_7100540BE0() const;
    // whether the objective is met: every entry (m_needAll) or one entry reached its target; false when empty
    bool fn_7100540C00() const;

    mm::mtl::IAllocator* m_allocator;
    std::vector<Entry*, mm::mtl::StlAllocator<Entry*> > m_entries;
    bool m_needAll;  // the objective's m_needAll: every entry must reach its target, not just one
};

// Switch 2 only (Mercenaries Plus): 0x70 bytes (constructor fn_7100559D50) at GfWaveBattleParty's 0x38: the party's
// three bonus levels (Mnu300's power, armor and haste values and gauges, through GfMenuWaveBattleAdapter). No symbol,
// RTTI or donor names it (the class name is not the original's).
class GfWaveBattleBonus {
public:
    // the stats in each array's order (the strings of fn_7100559DC0's MP table 501 columns: "IncreaseAttackS", ...)
    enum { STAT_ATTACK, STAT_GUARD, STAT_SKILL, STAT_NUM };

    GfWaveBattleBonus(GfWaveBattleObjWatcher* watcher);
    ~GfWaveBattleBonus();
    // clears the levels, the holds and the decay timer, then reads the tables (fn_7100559DC0 with reset)
    void fn_7100559DB0(bool reset);
    // reads MP_Common (500) "Value" rows 3..8, 33 and 34, and (reset) the starting levels from rows 0..2; then the
    // MP table 501's increase and decrease columns at the row of the watcher's member count (fn_7100556E90)
    void fn_7100559DC0(bool reset);
    // a bonus event of the party member handle (100..107, the caller passes the object's count): the member counts it
    // (TUnk_E3FD40::m_bonusCount); 100..105 make its voice 11, 12 or 13 and raise the attack, guard or skill level by
    // the event's increase (the odd events the second one) times count, holding it at the top; 106 and 107 heal
    // every party member by m_memberRate (fn_71002DFC30 calls it)
    void fn_710055A140(GF_OBJ_HANDLE* handle, int event, int count);
    // every second of the decay timer: each stat not held loses its decrease (the second one above 100), a held stat
    // only drops its hold
    void fn_710055A4F0(const fw::UpdateInfo& info);
    // the three values (their 0x14 by 0x20 over 0x8, ...)
    int fn_710055A5E0() const;
    int fn_710055A600() const;
    int fn_710055A620() const;
    // the same three as gauges: the value, and whether it reached its top (always true)
    bool fn_710055A6A0(int& value, bool& top) const;
    bool fn_710055A6D0(int& value, bool& top) const;
    bool fn_710055A700(int& value, bool& top) const;
    // the attack and skill levels as factors (1 + level / 1000), the guard level as 1 - level / 1000
    float fn_710055A640() const;
    float fn_710055A660() const;
    float fn_710055A680() const;

    // the stat's gauge value: its level over m_levelMax in m_gaugeMax units (inline: the name is not the original's)
    int getGauge(int stat) const {
        return m_gaugeMax[stat] * m_level[stat] / m_levelMax[stat];
    }

    // (the field names are not the original's: they follow fn_7100559DC0's table reads and the gauges)
    GfWaveBattleObjWatcher* m_watcher;  // 0x0: the battle's object watcher (its member count picks table 501's row)
    int m_levelMax[STAT_NUM];           // 0x8: MP_Common "Value" rows 3..5 (9990, 500, 2000 before the read)
    int m_gaugeMax[STAT_NUM];           // 0x14: rows 6..8: the gauge's top
    int m_level[STAT_NUM];              // 0x20
    bool m_hold[STAT_NUM];              // 0x2C: fn_710055A140 sets it, the next decay step only clears it
    int m_decrease[STAT_NUM][2];        // 0x30: "DecreaseAttack0"/"DecreaseAttack1", ...: the decay at most 100 / above
    int m_increase[STAT_NUM][2];        // 0x48: "IncreaseAttackS"/"IncreaseAttackL", ...
    float m_decayTimer;                 // 0x60: fn_710055A4F0's second
    float m_memberRate[2];              // 0x64: MP_Common rows 34 and 33 in hundredths: fn_710055A140's rate per size
};

// Switch 2 only (Mercenaries Plus): 0x68 bytes (constructor fn_710055A730) at GfWaveBattleParty's 0x40: the fever
// gauge Mnu303 shows (through GfMenuWaveBattleAdapter). No symbol, RTTI or donor names it (the class and field names
// are not the original's). Its code is in unit_7100559D50 after GfWaveBattleBonus's.
class GfWaveBattleFever {
public:
    // the party's watcher, arts scene, sound control, sound-effect player and menu contexts
    GfWaveBattleFever(GfWaveBattleObjWatcher* watcher, GfWaveBattleArtsScene* artsScene,
                      GfWaveBattleSoundCtrl* soundCtrl, GfWaveBattleSePlayer* sePlayer,
                      GfWaveBattleMenuContexts* menuContexts);  // fn_710055A730
    ~GfWaveBattleFever();                                       // fn_710055A770: ends a running fever
    // ends a running fever and reads the table again (the retry and setup-battle states' steps)
    void fn_710055A7D0();
    // reads MP_Common (500) "Value" rows 31, 49, 9..17 (the BGM id, the pad vibration, the gauge's top, the
    // fever's length, the fill rates) and takes the no-member fill rate
    void fn_710055A840();
    // fills the gauge by count at the current rate; once it fills, the watcher vibrates the pads, the sound
    // control plays 22 and the sound-effect player 7; whether it is full (fn_71005A5B70)
    bool fn_710055AA10(int count);
    // the gauge in percent: m_gauge over m_gaugeMax, 0 when empty, 100 when full
    int fn_710055AAB0() const;
    // starts the fever when the gauge is full and it is not running: sets m_running, has the sound control play
    // 23, opens a menu (GfWaveBattleMenuContexts::fn_710055FD00), overrides the battle BGM and makes the
    // "cmn_000_051" effect; whether it started
    bool fn_710055AAF0();
    // while the fever runs (and no arts scene plays) it drains the gauge over m_duration; once empty it ends, takes
    // the fill rate again and has the sound control play 24 (StateExecBattle's step)
    void fn_710055AB90(const ::fw::UpdateInfo& info);
    // the fill rate by how many party members' second sound trigger is ready (m_memberRate)
    void fn_710055AC60();

    // ends the fever: fades the effect out, drops the BGM override, empties the gauge (defined inline in
    // unit_7100559D50: the destructor, fn_710055A7D0 and fn_710055AB90 inline it; the name is not the original's)
    void stop();

    GfWaveBattleObjWatcher* m_watcher;        // 0x0
    GfWaveBattleArtsScene* m_artsScene;       // 0x8: no draining while its fn_7100546F00 holds
    GfWaveBattleSoundCtrl* m_soundCtrl;       // 0x10
    GfWaveBattleSePlayer* m_sePlayer;         // 0x18
    GfWaveBattleMenuContexts* m_menuContexts;  // 0x20
    unsigned int m_bgmId;                     // 0x28: MP_Common row 31, GfFieldBgm's 0xAC while the fever runs
    int m_vibration;                          // 0x2C: MP_Common row 49, what the watcher's fn_71005580A0 takes
    // the gauge's full value and its value (fn_710055AAB0's ratio; the wave player's idle and move steps take the
    // fever time while m_gaugeMax <= m_gauge)
    float m_gaugeMax;  // 0x30: row 9
    float m_gauge;     // 0x34
    float m_duration;  // 0x38: row 10: the seconds a full gauge drains in
    float m_rate;      // 0x3C: the fill rate fn_710055AA10 uses while no fever runs
    float m_feverRate;  // 0x40: row 11 in hundredths: the fill rate while it runs
    // 0x44: the fill rate by the number of ready party members: 1 for none, rows 12..17 in hundredths
    float m_memberRate[7];
    unsigned int m_effect;  // 0x60: the "cmn_000_051" effect's handle
    bool m_running;  // 0x64: the gauge's adapter tells its listener 0 when the full gauge runs while this is set
};

// Switch 2 only (Mercenaries Plus): 0x28 bytes (constructor fn_710056AE10 clears it and reads the MP_Common "Value"
// row 51 into its 0x14) at GfWaveBattleParty's 0x78: the battle clock Mnu302 shows (through
// GfMenuWaveBattleAdapter). No symbol, RTTI or donor names it (the class and field names are not the original's).
class GfWaveBattleClock {
public:
    // clears it, keeps menuContexts and reads the warning time (MP_Common "Value" row 51)
    GfWaveBattleClock(GfWaveBattleMenuContexts* menuContexts);  // fn_710056AE10
    ~GfWaveBattleClock();                                        // fn_710056AE70: nothing to do
    // whether the gimmick's published wave is over (GmkMplus::sm_battleStatus.m_isEnd)
    bool fn_710056AE80() const;
    // whether the gimmick's published result is 1
    bool fn_710056AE90() const;
    // hands the gimmick's target row on (GmkMplus::sm_targetGmkBdatId)
    void fn_710056AEB0(unsigned int targetGmkBdatId);
    // clears the times and the warning
    void fn_710056AEC0();
    // ends the gimmick (GmkMplus::fn_71006ABDA0)
    void fn_710056AEE0();
    // takes the warning down (the time menu's fn_710055F720) if it is up
    void fn_710056AEF0();
    // adds the wave's time (its wait time less the time left) to m_totalTime
    void fn_710056AF30();
    // takes the time left and the wait time while the result is 0; puts the warning up (the time menu's
    // fn_710055FF70) once the time left is at most m_warnTime
    void fn_710056AF50();
    // takes the gimmick's wave count and wave number
    void fn_710056AFC0();

    unsigned int m_waveNum;    // 0x0: GmkMplus::sm_battleStatus.m_waveNum (fn_710056AFC0)
    unsigned int m_waveIndex;  // 0x4: its m_waveIndex (StateEndWave compares the two)
    unsigned int m_waveCount;  // 0x8: cleared with the rest; StateStartWave's onLeave counts it up
    float m_seconds;           // 0xC: the time Mnu302 shows (minutes and seconds): sm_battleStatus.m_timer
    float m_waitTime;          // 0x10: sm_battleStatus.m_waitTime
    float m_warnTime;          // 0x14: MP_Common "Value" row 51
    float m_totalTime;         // 0x18: the waves' times summed (fn_710056AF30)
    bool m_warning;            // 0x1C: the warning is up
    GfWaveBattleMenuContexts* m_menuContexts;  // 0x20
};

// Switch 2 only (Mercenaries Plus): the wave's object to defend, one MP_DefenseMission row (0x40 bytes; filled by
// fn_7100555EE0, deleted by the objective's destructor through fn_7100555FD0). The defense object's behavior
// (unit_71005A6720) makes its hit component from the collider columns, TUnk_E3FF08::fn_71005BFAB0 takes "Hate" and
// "ObjHP". No symbol, RTTI or donor names it (the struct and field names are not the original's; the columns are).
struct GfWaveBattleDefense {
    mm::mtl::FixStr<32> m_objId;     // 0x0: "DefObjID"
    unsigned short m_objType;        // 0x24: "DefObjType"
    unsigned short m_resourceId;     // 0x26: "RSC_ID"
    unsigned short m_hate;           // 0x28: "Hate"
    unsigned short m_objHp;          // 0x2A: "ObjHP"
    unsigned short m_colliderShape;  // 0x2C: "ColliderShape": 0 box, 1 capsule, 2 sphere
    unsigned short m_colliderId;     // 0x2E: "ColliderID"
    mm::Vec3 m_colliderOffset;       // 0x30: "ColliderOffsetX/Y/Z"

    // fn_7100555EE0: fills the fields from MP_DefenseMission row id (the objective's constructor passes its
    // "DefenseMissionID")
    explicit GfWaveBattleDefense(unsigned int id);
    ~GfWaveBattleDefense();  // out of line, empty (fn_7100555FD0, unit_7100555E40)
};

// Switch 2 only (Mercenaries Plus): the wave's objective GfWaveBattleParty keeps at 0x80 (its constructor clears it).
// No symbol, RTTI or donor names it (the class and field names are not the original's).
class GfWaveBattleObjective {
public:
    // one condition: how many of which enemy, and its text (GfMenuWaveBattleAdapter shows the first)
    struct Condition {
        // fn_7100555E40: id is an MP_DropItem_Mission row (the collection mission's "Item_<n>"), count its
        // "Item_<n>_Value"; the text is the name of the row's "CollectionItemID" (ITM_CollectionList "Name")
        Condition(unsigned short id, unsigned short count);
        ~Condition();  // out of line, empty (fn_7100555ED0, unit_7100555E40)

        unsigned short m_count;
        unsigned short m_enemyId;  // GfWaveBattleCountList's id
        unsigned char pad_4[0x4];
        const char* m_text;
    };

    // fn_7100555FE0 (unit_7100555E40): GfWaveBattleParty::fn_7100556A60 calls it on its new 0x38 bytes with the wave
    // id and the allocator; it fills the fields from the wave's MP_MissionList row: a collection mission's up to
    // three items as conditions, a defense mission's object
    GfWaveBattleObjective(unsigned int waveId, GfAllocator* allocator);
    // deletes the conditions and the defense object (fn_7100556340, unit_7100556340)
    ~GfWaveBattleObjective();

    // 0x0: its MP_MissionList row (StateEndBattle's onEnter hands it to GfWaveBattleResult::fn_710056E220, which
    // reads the row's mission and reward)
    unsigned short m_missionRow;
    unsigned short m_missionId;  // 0x2: the row's "MerMissionID" (the name is not the original's)
    // 0x4: the map jump the wave plays on (GfWaveBattleParty passes it to fn_710055FFC0 as its mapJump and to the
    // owner data's fn_710055DC40; the name is not the original's)
    unsigned short m_mapJump;
    unsigned short m_collectionId;  // 0x6: the row's "CollectionMissionID" (the name is not the original's)
    unsigned short m_defenseId;     // 0x8: the row's "DefenseMissionID" (the name is not the original's)
    unsigned short m_messageId;  // 0xA: its menu_mercenaries_plus_ms row; 0 hides the objective text
    // 0xC: not 0 shows the cleared mark instead of the open one; the constructor sets 0 for a collection mission,
    // 2 for a defense mission, 1 for neither (role unproven)
    unsigned char m_cleared;
    // 0xD: whether all conditions are needed, not just one (GfWaveBattleCountList's; the name is not the original's)
    bool m_needAll;
    std::vector<Condition*, mm::mtl::StlAllocator<Condition*> > m_conditions;  // 0x10
    GfWaveBattleDefense* m_defense;  // 0x30: a defense mission's object (0x38 bytes in all: GfWaveBattleParty::fn_7100556A60)
};

// Switch 2 only (Mercenaries Plus): what GfWaveBattleParty keeps at 0x50 (0x130 bytes, constructor fn_7100552060,
// table lbl_7100E3CD00): its members' effect works by chara id, the bond rows fn_7100552BA0 reads, the modifiers of the
// works filed by the blades they act on, the members' effect listeners and the kizuna lines between members (Link).
// fn_71005538C0 drops the entry of an id; the wave property's fn_71005BB270 has fn_71005533C0 make one for its chara
// data's id. Its code is unit_7100552060's. No symbol, RTTI or donor names it (the class and field names are not the
// original's).
class GfWaveBattleEffectWorks {
public:
    // 0x10 bytes: one bond row (fn_7100552BA0; the field names are the table's column names: Blade1ID..Blade3ID, the
    // efficacy row's Type, Value and Coefficient)
    struct Bond {
        unsigned short m_id;  // the blade whose work the row acts on
        unsigned short m_blades[3];
        unsigned char m_type;
        unsigned short m_value;
        float m_coefficient;
    };

    // 0x10 bytes, no table: a kizuna line between two ids' effect positions (the owner's fn_7100554160 gives each
    // id's listener; fw::EffectManager's createKizunaLine / updateKizunaLine / destroyKizunaLine draw it). Its code
    // is unit_7100551D40's (fn_7100551D40 to fn_7100551F90). The names are not the original's.
    class Link {
    public:
        // fn_7100551D40
        Link(GfWaveBattleEffectWorks* owner, unsigned short id, unsigned short other);
        // fn_7100551D60: empty, out of line
        ~Link();
        // makes the line unless it has one, its ends at the two listeners' positions (or above them / the origin)
        unsigned int fn_7100551D70();
        // destroys the line if it has one; whether it had one
        bool fn_7100551F40();
        // moves the line's ends to the two listeners' positions (count 6) while it has one and both are there
        void fn_7100551F90();
        // whether it joins a and b (either way round; inline in fn_7100553D20, both ids read before the test; the name is
        // not the original's)
        bool joins(unsigned short a, unsigned short b) const {
            return (m_id == a && m_other == b) || (m_id == b && m_other == a);
        }

        GfWaveBattleEffectWorks* m_owner;  // 0x0
        unsigned short m_id;  // 0x8
        unsigned short m_other;  // 0xA
        unsigned int m_line;  // 0xC: the kizuna line's handle, 0 for none
    };

    typedef std::vector<WaveEffectWork::Modifier*, ::mm::mtl::StlAllocator<WaveEffectWork::Modifier*> > ModifierList;
    typedef std::vector<Link*, ::mm::mtl::StlAllocator<Link*> > LinkList;
    typedef std::unordered_map<unsigned short, WaveEffectWork*, std::hash<unsigned short>,
                               std::equal_to<unsigned short>,
                               ::mm::mtl::StlAllocator<std::pair<const unsigned short, WaveEffectWork*> > >
        WorkMap;
    typedef std::unordered_map<unsigned short, ModifierList*, std::hash<unsigned short>, std::equal_to<unsigned short>,
                               ::mm::mtl::StlAllocator<std::pair<const unsigned short, ModifierList*> > >
        ModifierListMap;
    typedef std::unordered_map<unsigned short, IWaveEffectListener*, std::hash<unsigned short>,
                               std::equal_to<unsigned short>,
                               ::mm::mtl::StlAllocator<std::pair<const unsigned short, IWaveEffectListener*> > >
        ListenerMap;
    typedef std::unordered_map<unsigned short, LinkList*, std::hash<unsigned short>, std::equal_to<unsigned short>,
                               ::mm::mtl::StlAllocator<std::pair<const unsigned short, LinkList*> > >
        LinkListMap;

    // fn_7100552060 (GfWaveBattleParty's constructor passes gf's allocator 0)
    explicit GfWaveBattleEffectWorks(::mm::mtl::IAllocator* allocator);
    // fn_7100552460 (slot 0)
    virtual ~GfWaveBattleEffectWorks();
    // fn_7100554160 (slot 2): the listener of id, null for none (Link asks it for its ends)
    virtual IWaveEffectListener* fn_7100554160(unsigned short id);

    // deletes the works, the lists and the lines and empties every table (the destructor; fn_710065A1E0)
    void fn_7100552600();
    // the per-frame step the running battle states call: moves every line
    void fn_7100552B60();
    // makes the effect work of id with the base values and the listener (the wave property's fn_71005BB270)
    WaveEffectWork* fn_71005533C0(unsigned short id, const WaveEffectParam& param, IWaveEffectListener* listener);
    // fn_71005533C0's body: the work of id (made, with its bonds' modifiers, listener and lines, unless there)
    WaveEffectWork* fn_71005533E0(unsigned short id, const WaveEffectParam& param, IWaveEffectListener* listener);
    // drops the entry of id (the wave player's PlayerStateDeadEnd passes the member's blade id, the wave property's
    // fn_71005BB1D0 its chara data's id): turns its modifiers off, destroys its lines, then fn_7100553B80
    void fn_71005538C0(unsigned short id);
    // destroys the lines of id
    void fn_7100553A20(unsigned short id);
    // kills and drops the listener of every work none of whose modifiers is on
    void fn_7100553B80();
    // makes the lines between id and the other blades of a bond row and files them under id
    void fn_7100553D20(unsigned short id, const unsigned short (&blades)[3]);

    // keeps listener as id's and has it make its effect (inline in fn_71005533E0: its by-value copies of id and listener
    // come first in that frame; the name is not the original's)
    inline void addListener(unsigned short id, IWaveEffectListener* listener);

    ::mm::mtl::IAllocator* m_allocator;  // 0x8: the constructor's; the works, lists and lines are made on it
    std::vector<Bond, ::mm::mtl::StlAllocator<Bond> > m_bonds;  // 0x10
    WorkMap m_works;  // 0x30
    ModifierListMap m_modifierLists;  // 0x68: by the blade the modifiers act on
    LinkList m_links;  // 0xA0
    ListenerMap m_listeners;  // 0xC0
    LinkListMap m_linkLists;  // 0xF8: the lines of each id
};

// Switch 2 only (Mercenaries Plus): 0x40 bytes at GfWaveBattleParty's 0x70 (constructor fn_7100578140 in
// unit_7100577560's range): a list of the guide entries not yet shown (table lbl_7100E3D808: 20 entries of an id, a
// menu kind and a condition function), the local flags 0xE045 + n remembering the shown ones; fn_7100578440 opens
// the menu kind (GfWaveBattleMenuCaller::fn_710056CD20) of each whose condition holds. No symbol, RTTI or donor
// names it (the class and field names are not the original's).
class GfWaveBattleGuide {
public:
    // 0x28 bytes the constructor news: what the conditions read and the shown entries' bits
    struct Context {
        // inline in fn_7100578140: sets the local flag 0xE046, marks entry 0 shown unless the owner's
        // fn_710054D4A0 holds and each entry whose local flag 0xE045 + m_flag is set
        Context(GfGameWaveBattle* owner, GfWaveBattleObjWatcher* watcher, GfWaveBattleFever* fever,
                GfWaveBattleObjListener* listener, bool flagE043Clear);

        GfGameWaveBattle* m_owner;            // 0x0
        GfWaveBattleObjWatcher* m_watcher;    // 0x8
        GfWaveBattleFever* m_fever;           // 0x10
        GfWaveBattleObjListener* m_listener;  // 0x18
        // 0x20: GfGameWaveBattle::fn_710054D4A0 (local flag 0xE043 clear) at construction; most conditions fail
        // while it is set
        bool m_flagE043Clear;
        // 0x24: bit id per entry shown (local flag 0xE045 + m_flag set at construction, or its condition held)
        unsigned int m_shown;
    };
    // one guide entry (lbl_7100E3D808 holds 20, indexed by m_id)
    struct Entry {
        unsigned char m_id;        // 0x0
        unsigned char m_menuKind;  // 0x1: what fn_7100578440 opens (GfWaveBattleMenuCaller::fn_710056CD20)
        int m_flag;                // 0x4: local flag 0xE045 + m_flag remembers it was shown
        bool (*m_condition)(Context* context);  // 0x8
    };
    // lbl_7100E3D808 (.data, read through the GOT: a global; the name is not the original's)
    static Entry s_entries[20];
    // the menu kind of entry id, 0 past the table (inline in fn_7100578440; the name is not the original's)
    static int menuKindOf(unsigned int id) { return id < 20 ? s_entries[id].m_menuKind : 0; }

    // fn_7100578140 (GfWaveBattleParty's constructor passes getAllocator(0), the owner, the watcher, the fever,
    // the object listener and the menu caller)
    GfWaveBattleGuide(mm::mtl::IAllocator* allocator, GfGameWaveBattle* owner, GfWaveBattleObjWatcher* watcher,
                      GfWaveBattleFever* fever, GfWaveBattleObjListener* listener,
                      GfWaveBattleMenuCaller* menuCaller);
    ~GfWaveBattleGuide();  // fn_71005783D0
    // StateExecBattle's step: unless a menu is open, opens the menu kind of each pending entry not shown whose
    // condition holds
    void fn_7100578440(const ::fw::UpdateInfo& info);  // info unused; StateExecBattle passes it (x1)
    // the entries' conditions (s_entries): always / a party member's enemy in its level range / a party member's
    // first sound trigger ready / bonus counted / second sound trigger ready / fever gauge full and not running /
    // flag clear / gimmicks kept / an enemy passing fn_71005B8F30 / effect made / an enemy of kind 2 or 3
    static bool fn_7100578510(Context* context);
    static bool fn_7100578520(Context* context);
    static bool fn_7100578590(Context* context);
    static bool fn_71005785A0(Context* context);
    static bool fn_71005785F0(Context* context);
    static bool fn_7100578630(Context* context);
    static bool fn_7100578650(Context* context);
    static bool fn_7100578660(Context* context);
    static bool fn_71005786A0(Context* context);
    static bool fn_71005786E0(Context* context);
    static bool fn_7100578730(Context* context);

    GfGameWaveBattle* m_owner;                // 0x0
    GfWaveBattleMenuCaller* m_menuCaller;     // 0x8
    Context* m_context;  // 0x10
    // 0x18: the constructor takes GfGameWaveBattle::fn_710054D4A0; StateResultWin's onEnter clears it
    bool m_enabled;
    std::vector<unsigned char, mm::mtl::StlAllocator<unsigned char> > m_pending;  // 0x20: the entries not shown
};

class GfWaveBattleParty {
public:
    // the owner and four of GfWaveBattleWork's objects (its 0x18, 0x30, 0x58, 0x60 and 0x70)
    GfWaveBattleParty(GfGameWaveBattle* owner, GfWaveBattleObjWatcher* watcher, GfWaveBattleObjListener* listener,
                      GfWaveBattleSoundCtrl* soundCtrl, GfWaveBattleSePlayer* sePlayer,
                      GfWaveBattleMenuContexts* menuContexts);
    ~GfWaveBattleParty();
    // take GfGameWaveBattle's wave index (its 0xA8 word) by address; their code is in unit_7100556420's range
    void fn_7100556A60(unsigned int& waveId);
    void fn_7100556B20(unsigned int& waveId);
    void fn_7100556B50(unsigned int& waveId);
    // GfGameWaveBattle::fn_710054D0E0 calls it first
    void fn_7100556CD0();
    // clears the battle time (m_time, GfMenuReference::setBattleTime(0), GfMenuObjBtlTime::reset), m_outcome and
    // m_bgmId (ChallengeBattleManager::ResetData's order);
    // StateStartBattle's onEnter calls it (code in unit_7100556340)
    void fn_7100556B70();
    // tells the sound category to stop, stops the battle BGM, creates SCOM_BATTLE_BGM(0); the retry state's
    // gevMapjump calls it (code in unit_7100556340)
    void fn_7100556C90();
    // StateLeave's step calls it before fn_7100556C90 (code in unit_7100556340, an empty body)
    void fn_7100556A50();
    // the battle's outcome kind: StateResultLose opens the result telop by it (3 and 4); the end-wave, end-battle,
    // exec-battle states and PlayerStateBattle read it too (code in unit_7100556340)
    int fn_7100556C80();
    // clears it alone (StateStartWave's onEnter calls it)
    void fn_7100556BB0();
    // sets m_outcome (1..4) from the count list, the watcher, GmkMplus::sm_battleStatus and the owner (code in
    // unit_7100556340); the end-wave and exec-battle states' steps call it unless the owner's fn_710054D290 or
    // fn_710054D2E0 holds
    void fn_7100556BC0();

    GfGameWaveBattle* m_owner;  // 0x0: the constructor's owner (the name is not the original's)
    // 0x8: the constructor news it (fn_7100540860) (the name is not the original's)
    GfWaveBattleCountList* m_countList;
    // 0x10: its hit shapes (GfWaveBattleHitWorld's header: the party holds them); the wave hit components
    // (unit_71005B5DC0) make and let go of their shapes through it (the name is not the original's)
    GfWaveBattleHitWorld* m_hitWorld;
    // what the constructor news at 0x18 (GfWaveBattlePadSlotList's constructor); GfWaveBattleWork's constructor makes
    // itself its switch listener (the name is not the original's)
    GfWaveBattlePadSlotList* m_padSlots;
    // 0x20: unit_71005BF9A0's WaveSlowTimer sets its speed and puts it back (the name is not the original's)
    GfWaveBattleGameSpeed* m_gameSpeed;
    // 0x28: the constructor news it (fn_710055C960) (the name is not the original's)
    GfWaveBattleEffectCtrl* m_effectCtrl;
    GfWaveBattleArtsScene* m_artsScene;  // 0x30: the constructor news it (GfWaveBattleArtsScene's constructor)
    // 0x38 and 0x40: the constructor news them (fn_7100559D50, fn_710055A730) (the names are not the original's)
    GfWaveBattleBonus* m_bonus;
    GfWaveBattleFever* m_fever;
    // 0x48: the wave battle's attacks and their hit records (unit_710054ECC0); the attacks of unit_7100637770
    // register with it (the name is not the original's)
    GfWaveBattleAttackTable* m_attackTable;
    GfWaveBattleEffectWorks* m_effectWorks;  // 0x50 (the name is not the original's)
    // 0x58: the constructor news it (fn_710056B020): the party's shared HP (the name is not the original's)
    GfWaveBattlePartyHp* m_partyHp;
    // 0x60: the constructor news it (fn_710056C9E0, with the owner) (the name is not the original's)
    GfWaveBattleMenuCaller* m_menuCaller;
    // 0x68: the wave projectiles (unit_710056CEA0's list; the constructor news it with fn_710056CEA0): each
    // projectile adds itself (fn_710056D440) and removes itself (fn_710056D590) (the name is not the original's)
    GfWaveBattleProjectileList* m_projectiles;
    // 0x70: the constructor news it (fn_7100578140, with the owner, the watcher, the fever and the menu caller)
    // (the name is not the original's)
    GfWaveBattleGuide* m_guide;
    // 0x78: the constructor news it (fn_710056AE10); 0x80: none until a wave sets it (the names are not the original's)
    GfWaveBattleClock* m_clock;
    GfWaveBattleObjective* m_objective;
    // 0x88: the constructor news it (fn_710056E200, 0x28 bytes); StateEndBattle's onEnter fills it and
    // GfWaveBattleWork's constructor hands it to GfWaveBattleMenuContexts::fn_710055F620 (the name is not the
    // original's)
    GfWaveBattleResult* m_menuTarget;
    // 0x90: fn_7100556BC0 sets it (1..4), fn_7100556B70 clears it, fn_7100556C80 returns it (the name is not the
    // original's)
    int m_outcome;
    // 0x94: the battle time, cleared with GfMenuReference::setBattleTime(0) by fn_7100556B70 (the twin of
    // ChallengeBattleManager::ResetData's m_time; the name is not the original's)
    float m_time;
    // 0x98: cleared with a halfword store right after GfMenuObjBtlTime::reset, as ResetData clears its unsigned
    // short m_bgmId there (the twin's name; no reader found, the name is not the original's)
    unsigned short m_bgmId;
    // 0x9A: fn_7100556A60 takes it from fn_7100563C40 with the wave; the retry and setup-battle states' steps pass it
    // to the bonus's fn_7100559DB0 as its reset (the name is not the original's)
    bool m_bonusReset;
    unsigned char pad_9b[0x5];
};

// table lbl_7100E3C9A8 (0x88 bytes): what GfGameWaveBattle makes at 0xA0 (fn_710054CCE0) and deletes (fn_710054D0A0):
// fourteen owned objects (the first, at 0x8, is GfWaveBattleAiList) and the battle camera at 0x80. No symbol, RTTI or
// donor names it (the name is not the original's).
class GfWaveBattleWork {
public:
    explicit GfWaveBattleWork(GfGameWaveBattle* owner);
    virtual ~GfWaveBattleWork();  // slot 0
    // passes its two indices to the 0x38 object, then has the sound-effect player play 9 (the original keeps w1/w2
    // for fn_710055B980: IGfEvent::gevSwapFormation's (unsigned int, unsigned int))
    virtual void fn_710054D9B0(unsigned int index0, unsigned int index1);  // slot 2
    // makes the battle camera and pushes it on the camera manager's first layer
    void fn_710054D1B0();

    // (the field names are not the original's)
    GfWaveBattleAiList* m_aiList;
    GfWaveBattleValueTable* m_values;
    GfWaveBattleObjWatcher* m_objWatcher;
    GfWaveBattleHashTable* m_hashTable;
    GfWaveBattleObjLink* m_objLink;
    GfWaveBattleObjListener* m_objListener;
    GfWaveBattleFsmCtrl* m_fsmCtrl;
    GfWaveBattleSoundCategory* m_soundCategory;
    GfWaveBattleOwnerData* m_ownerData;
    GfWaveBattleStorage* m_storage;
    GfWaveBattleSoundCtrl* m_soundCtrl;
    GfWaveBattleSePlayer* m_sePlayer;
    GfWaveBattleGroupTable* m_groupTable;
    GfWaveBattleMenuContexts* m_menuContexts;
    GfWaveBattleParty* m_party;
    ::mm::mtl::IntrusivePtr< ::fw::Camera> m_camera;  // the battle camera while pushed (the name is not the original's)
};

// The class itself (vtable lbl_7100E3C988, 0xB0 bytes, its ai::Fsm at 0x8, instance in PtrSingleton::sys()'s
// s_instance at lbl_7101070C48). GfGameManager's getControlMover family hands the control to its mover while one of
// its three state tests holds. The name is not the original's (the states start, run and end waves of a battle).
class GfGameWaveBattle : public ::mm::mtl::PtrSingleton< ::gf::GfGameWaveBattle> {
public:
    explicit GfGameWaveBattle(const GfSetupParam& param);  // (the parameter is not used)
    virtual ~GfGameWaveBattle();  // slot 0
    // registers the fifteen states (IDs 0..14) and starts the state machine at 0
    void fn_710054C760();
    // the MicroUpdater thread's function: steps the state machine with m_updateInfo, tells the menu manager the
    // battle state 9 (flag bit 3), sleeps a frame, forever
    static void fn_710054CA20(GfGameWaveBattle* self);
    // GfGameManager::setupGame calls it on the instance (empty)
    void fn_710054CBB0();
    // passes the message to the object at 0x90 (its slot 3, recieveMessage(itself, msg)); the Mercenaries Plus
    // mapjump commands send MsgGameWaveBattle through it
    void fn_710054CBC0(fw::Message& msg);
    // sleeps the calling micro thread for the given frames
    void fn_710054CBE0(unsigned int frames);
    // keeps the frame's update info, raises flag bit 1 while destroying in state 8, runs the updater
    void fn_710054CC00(const ::fw::UpdateInfo& info);
    void fn_710054CCC0();
    // makes / deletes the GfWaveBattleWork at 0xA0
    void fn_710054CCE0();
    void fn_710054D0A0();
    // the party's, the sound control's and the group table's per-wave calls
    void fn_710054D0E0();
    void fn_710054D120();
    void fn_710054D1A0();
    bool fn_710054D270();
    unsigned int fn_710054D280();
    // flag bits of the word at 0x78
    bool fn_710054D290();
    void fn_710054D2A0();
    void fn_710054D2C0(unsigned int id);
    void fn_710054D2D0();
    bool fn_710054D2E0();
    void fn_710054D2F0();
    void fn_710054D300();
    bool fn_710054D310();
    void fn_710054D320();
    void fn_710054D330();
    void fn_710054D340();
    // bit 0 of m_flags (bool: GfWaveBattleParty::fn_7100556BC0 tests the result's bit 0)
    bool fn_710054D350();
    // state ID tests: != 0, [4, 11), [4, 14), [11, 15), 5, 7, 8, 10, 1
    bool fn_710054D360();
    bool fn_710054D380();
    bool fn_710054D3A0();
    bool fn_710054D3C0();
    bool fn_710054D3E0();
    bool fn_710054D400();
    bool fn_710054D420();
    bool fn_710054D440();
    bool fn_710054D460();
    void fn_710054D480(bool flag);
    // the local flag 0xE043
    bool fn_710054D4A0();
    void fn_710054D4D0();
    // the wave's byte in SDataGame's wave table: 1 -> 2, 0 -> 1
    void fn_710054D4E0();
    void fn_710054D520();
    void fn_710054D570();
    GfWaveBattleParty* fn_710054D590();
    void fn_710054D5A0();
    void fn_710054D5C0();
    bool fn_710054D5E0();
    // stores the flag byte at 0xAC; GfPlayComStartMercenariesPlus sets it while it lives
    void fn_710054D5F0(bool flag);
    // the object at +0x8 of the one at 0xA0 (the mplus_ai plugin's aiSize counts its entries)
    GfWaveBattleAiList* fn_710054D600();
    // the GfWaveBattleWork's objects
    ::fw::Camera* fn_710054D610();
    GfWaveBattleValueTable* fn_710054D620();
    GfWaveBattleObjWatcher* fn_710054D630();
    GfWaveBattleHashTable* fn_710054D640();
    GfWaveBattleObjLink* fn_710054D650();
    GfWaveBattleFsmCtrl* fn_710054D660();
    GfWaveBattleSoundCategory* fn_710054D670();
    GfWaveBattleOwnerData* fn_710054D680();
    GfWaveBattleStorage* fn_710054D690();
    // the mover control object at 0x98
    GfWaveBattleMoverCtrl* fn_710054D6A0();
    GfWaveBattleSoundCtrl* fn_710054D6B0();
    GfWaveBattleSePlayer* fn_710054D6C0();
    GfWaveBattleGroupTable* fn_710054D6D0();
    GfWaveBattleMenuContexts* fn_710054D6E0();
    // inline: GfWaveBattleMsgObj::fn_710055DF40 reads the battle before the message's value (the name is not the
    // original's)
    void setWaveId(unsigned int id) { m_waveId = id; }

    ::ai::Fsm m_fsm;  // the wave-battle states (IDs 0..14)
    // bits 0..4 (the name is not the original's)
    unsigned int m_flags;
    // fn_710054CC00 keeps it; each step passes it to the states (the name is not the original's)
    ::fw::UpdateInfo m_updateInfo;
    MicroUpdater<GfGameWaveBattle>* m_updater;  // runs fn_710054CA20
    GfWaveBattleMsgObj* m_msgObj;               // (the name is not the original's)
    GfWaveBattleMoverCtrl* m_moverCtrl;         // (the name is not the original's)
    GfWaveBattleWork* m_work;                   // (the name is not the original's)
    unsigned int m_waveId;  // indexes SDataGame's wave table (the name is not the original's)
    bool m_isActive;        // fn_710054D5F0 sets it (the name is not the original's)
};

// The wave battle's states (getName answers the class name, as the arena states' do). Their onEnter/onLeave/onStep
// slots tail-call members whose code is in unit_7100577560's, unit_71005767D0's and unit_7100576BE0's ranges.
// table lbl_7100E3C9F0: state 0
class StateWait : public ::ai::State {
public:
    static ai::State* create(void* buffer) { return new (buffer) StateWait; }
    virtual const char* getName() const { return "StateWait"; }
    virtual void onEnter(void* owner, ai::State* prev) { fn_7100578060(static_cast<GfGameWaveBattle*>(owner), prev); }
    virtual void onLeave(void* owner, ai::State* next) { fn_7100578070(static_cast<GfGameWaveBattle*>(owner), next); }
    virtual void onStep(void* owner, void const* arg) {
        fn_7100578080(static_cast<GfGameWaveBattle*>(owner), *static_cast< ::fw::UpdateInfo const*>(arg));
    }
    void fn_7100578060(GfGameWaveBattle* battle, ai::State* prev);
    void fn_7100578070(GfGameWaveBattle* battle, ai::State* next);
    void fn_7100578080(GfGameWaveBattle* battle, ::fw::UpdateInfo const& info);
};

// table lbl_7100E3D058 (0x20 bytes; its slots and key function gevMapjump in unit_7100576BE0's range): state 1 (the
// arena states' form, as StateRetry)
class StateLeave : public ::ai::State, public ::gf::IGfEvent {
public:
    static ai::State* create(void* buffer) { return new (buffer) StateLeave; }
    virtual ~StateLeave() {}  // slot 0
    virtual const char* getName() const { return "StateLeave"; }  // slot 2
    virtual void onEnter(void* owner, ai::State*) {  // slot 3
        GfWaveBattleObjWatcher* watcher = static_cast<GfGameWaveBattle*>(owner)->fn_710054D630();
        watcher->m_active = false;
        watcher->m_idle = true;
        GfEvent::addEventCallback(this);
    }
    virtual void onLeave(void* owner, ai::State*) {  // slot 4
        GfEvent::removeEventCallback(this);
        GfGameWaveBattle* battle = static_cast<GfGameWaveBattle*>(owner);
        battle->fn_710054D0A0();
        battle->fn_710054D330();
        battle->fn_710054D480(false);
        mm::mtl::PtrSingleton< ::fw::EffectManager>::sys()->fn_71001744B0(false);
    }
    virtual void onStep(void* owner, void const*) {  // slot 5
        GfGameWaveBattle* battle = static_cast<GfGameWaveBattle*>(owner);
        GfWaveBattleOwnerData* ownerData = battle->fn_710054D680();
        ownerData->fn_710055DCF0();
        ownerData->fn_710055DEA0();
        GfWaveBattleParty* party = battle->fn_710054D590();
        party->fn_7100556A50();
        party->fn_7100556C90();
        battle->fn_710054D120();
        GfWaveBattleMenuContexts* menuContexts = battle->fn_710054D6E0();
        menuContexts->fn_710055F640();
        menuContexts->fn_710055FDF0();
        requestState(2);
    }
    // primary slot 7 (the key function): on mapjump event 4 sends the battle MsgGameWaveBattle type 1; its IGfEvent
    // table's slot 43 is the this-adjusting copy of it
    virtual void gevMapjump(gf::GEV gev, gf::MapjumpCallbackInfo const& info);
};

// table lbl_7100E3CA38: state 2
class StateDestroy : public ::ai::State {
public:
    static ai::State* create(void* buffer) { return new (buffer) StateDestroy; }
    virtual const char* getName() const { return "StateDestroy"; }
    virtual void onEnter(void* owner, ai::State* prev) { fn_7100575EA0(static_cast<GfGameWaveBattle*>(owner), prev); }
    virtual void onLeave(void* owner, ai::State* next) { fn_7100575EB0(static_cast<GfGameWaveBattle*>(owner), next); }
    virtual void onStep(void* owner, void const* arg) {
        fn_7100575EC0(static_cast<GfGameWaveBattle*>(owner), *static_cast< ::fw::UpdateInfo const*>(arg));
    }
    void fn_7100575EA0(GfGameWaveBattle* battle, ai::State* prev);
    void fn_7100575EB0(GfGameWaveBattle* battle, ai::State* next);
    void fn_7100575EC0(GfGameWaveBattle* battle, ::fw::UpdateInfo const& info);
};

// table lbl_7100E3D348 (0x20 bytes; its slots and key function gevMapjump in unit_7100577560's range): state 3. Its
// table's order (the update member, gevMapjump and its thunk, then the inline slots) is the arena states' form:
// gevMapjump is the key function, the slots are inline (StateArenaReturnBattle's).
class StateRetry : public ::ai::State, public ::gf::IGfEvent {
public:
    static ai::State* create(void* buffer) { return new (buffer) StateRetry; }
    virtual ~StateRetry() {}  // slot 0
    virtual const char* getName() const { return "StateRetry"; }  // slot 2
    virtual void onEnter(void*, ai::State*) { GfEvent::addEventCallback(this); }  // slot 3
    virtual void onLeave(void* owner, ai::State*) {  // slot 4
        GfEvent::removeEventCallback(this);
        static_cast<GfGameWaveBattle*>(owner)->fn_710054D0E0();
    }
    virtual void onStep(void* owner, void const* arg) {  // slot 5
        fn_7100577760(static_cast<GfGameWaveBattle*>(owner), *static_cast< ::fw::UpdateInfo const*>(arg));
    }
    // primary slot 7 (the key function): its IGfEvent table's slot 43 is the this-adjusting copy of it
    virtual void gevMapjump(gf::GEV gev, gf::MapjumpCallbackInfo const& info);
    // what onStep runs: resets the battle's objects and asks for state 5
    void fn_7100577760(GfGameWaveBattle* battle, ::fw::UpdateInfo const& info);
};

// table lbl_7100E3D5A8 (0x20 bytes; its slots and key function gevMapjump in unit_7100577560's range): state 4 (the
// arena states' form, as StateRetry)
class StateSetupBattle : public ::ai::State, public ::gf::IGfEvent {
public:
    static ai::State* create(void* buffer) { return new (buffer) StateSetupBattle; }
    virtual ~StateSetupBattle() {}  // slot 0
    virtual const char* getName() const { return "StateSetupBattle"; }  // slot 2
    virtual void onEnter(void* owner, ai::State*) {  // slot 3
        GfEvent::addEventCallback(this);
        static_cast<GfGameWaveBattle*>(owner)->fn_710054D5C0();
        mm::mtl::PtrSingleton< ::fw::EffectManager>::sys()->fn_71001744B0(true);
    }
    virtual void onLeave(void* owner, ai::State*) {  // slot 4
        GfEvent::removeEventCallback(this);
        static_cast<GfGameWaveBattle*>(owner)->fn_710054D320();
    }
    virtual void onStep(void* owner, void const* arg) {  // slot 5
        fn_71005779C0(static_cast<GfGameWaveBattle*>(owner), *static_cast< ::fw::UpdateInfo const*>(arg));
    }
    // primary slot 7 (the key function): its IGfEvent table's slot 43 is the this-adjusting copy of it
    virtual void gevMapjump(gf::GEV gev, gf::MapjumpCallbackInfo const& info);
    // what onStep runs: sets the battle's objects up and asks for state 5
    void fn_71005779C0(GfGameWaveBattle* battle, ::fw::UpdateInfo const& info);
};

// table lbl_7100E3CA80: state 5
class StateWaitFadeIn : public ::ai::State {
public:
    static ai::State* create(void* buffer) { return new (buffer) StateWaitFadeIn; }
    virtual const char* getName() const { return "StateWaitFadeIn"; }
    virtual void onEnter(void* owner, ai::State* prev) { fn_7100578090(static_cast<GfGameWaveBattle*>(owner), prev); }
    virtual void onLeave(void* owner, ai::State* next) { fn_71005780A0(static_cast<GfGameWaveBattle*>(owner), next); }
    virtual void onStep(void* owner, void const* arg) {
        fn_71005780C0(static_cast<GfGameWaveBattle*>(owner), *static_cast< ::fw::UpdateInfo const*>(arg));
    }
    void fn_7100578090(GfGameWaveBattle* battle, ai::State* prev);
    void fn_71005780A0(GfGameWaveBattle* battle, ai::State* next);
    void fn_71005780C0(GfGameWaveBattle* battle, ::fw::UpdateInfo const& info);
};

// table lbl_7100E3CAC8: state 6
class StateStartBattle : public ::ai::State {
public:
    static ai::State* create(void* buffer) { return new (buffer) StateStartBattle; }
    virtual const char* getName() const { return "StateStartBattle"; }
    virtual void onEnter(void* owner, ai::State* prev) { fn_7100577BD0(static_cast<GfGameWaveBattle*>(owner), prev); }
    virtual void onLeave(void* owner, ai::State* next) { fn_7100577C20(static_cast<GfGameWaveBattle*>(owner), next); }
    virtual void onStep(void* owner, void const* arg) {
        fn_7100577C80(static_cast<GfGameWaveBattle*>(owner), *static_cast< ::fw::UpdateInfo const*>(arg));
    }
    void fn_7100577BD0(GfGameWaveBattle* battle, ai::State* prev);
    void fn_7100577C20(GfGameWaveBattle* battle, ai::State* next);
    void fn_7100577C80(GfGameWaveBattle* battle, ::fw::UpdateInfo const& info);
};

// table lbl_7100E3CB10: state 7
class StateStartWave : public ::ai::State {
public:
    static ai::State* create(void* buffer) { return new (buffer) StateStartWave; }
    virtual const char* getName() const { return "StateStartWave"; }
    virtual void onEnter(void* owner, ai::State* prev) { fn_7100577D30(static_cast<GfGameWaveBattle*>(owner), prev); }
    virtual void onLeave(void* owner, ai::State* next) { fn_7100577D80(static_cast<GfGameWaveBattle*>(owner), next); }
    virtual void onStep(void* owner, void const* arg) {
        fn_7100577DE0(static_cast<GfGameWaveBattle*>(owner), *static_cast< ::fw::UpdateInfo const*>(arg));
    }
    void fn_7100577D30(GfGameWaveBattle* battle, ai::State* prev);
    void fn_7100577D80(GfGameWaveBattle* battle, ai::State* next);
    void fn_7100577DE0(GfGameWaveBattle* battle, ::fw::UpdateInfo const& info);
};

// table lbl_7100E3CB58: state 8
class StateExecBattle : public ::ai::State {
public:
    static ai::State* create(void* buffer) { return new (buffer) StateExecBattle; }
    virtual const char* getName() const { return "StateExecBattle"; }
    virtual void onEnter(void* owner, ai::State* prev) { fn_7100576900(static_cast<GfGameWaveBattle*>(owner), prev); }
    virtual void onLeave(void* owner, ai::State* next) { fn_7100576950(static_cast<GfGameWaveBattle*>(owner), next); }
    virtual void onStep(void* owner, void const* arg) {
        fn_71005769C0(static_cast<GfGameWaveBattle*>(owner), *static_cast< ::fw::UpdateInfo const*>(arg));
    }
    void fn_7100576900(GfGameWaveBattle* battle, ai::State* prev);
    void fn_7100576950(GfGameWaveBattle* battle, ai::State* next);
    void fn_71005769C0(GfGameWaveBattle* battle, ::fw::UpdateInfo const& info);
};

// table lbl_7100E3CBA0: state 9
class StateEndWave : public ::ai::State {
public:
    static ai::State* create(void* buffer) { return new (buffer) StateEndWave; }
    virtual ~StateEndWave() {}
    virtual const char* getName() const { return "StateEndWave"; }
    virtual void onEnter(void* owner, ai::State* prev) { fn_7100576060(static_cast<GfGameWaveBattle*>(owner), prev); }
    virtual void onLeave(void* owner, ai::State* next) { fn_71005767D0(static_cast<GfGameWaveBattle*>(owner), next); }
    virtual void onStep(void* owner, void const* arg) {
        fn_71005767E0(static_cast<GfGameWaveBattle*>(owner), *static_cast< ::fw::UpdateInfo const*>(arg));
    }
    void fn_7100576060(GfGameWaveBattle* battle, ai::State* prev);
    void fn_71005767D0(GfGameWaveBattle* battle, ai::State* next);
    void fn_71005767E0(GfGameWaveBattle* battle, ::fw::UpdateInfo const& info);

    GfWaveBattleStateData m_data;  // (the name is not the original's)
};

// table lbl_7100E3CBE8: state 10
class StateEndBattle : public ::ai::State {
public:
    static ai::State* create(void* buffer) { return new (buffer) StateEndBattle; }
    virtual const char* getName() const { return "StateEndBattle"; }
    virtual void onEnter(void* owner, ai::State* prev) { fn_7100575ED0(static_cast<GfGameWaveBattle*>(owner), prev); }
    virtual void onLeave(void* owner, ai::State* next) { fn_7100575F90(static_cast<GfGameWaveBattle*>(owner), next); }
    virtual void onStep(void* owner, void const* arg) {
        fn_7100575FB0(static_cast<GfGameWaveBattle*>(owner), *static_cast< ::fw::UpdateInfo const*>(arg));
    }
    void fn_7100575ED0(GfGameWaveBattle* battle, ai::State* prev);
    void fn_7100575F90(GfGameWaveBattle* battle, ai::State* next);
    void fn_7100575FB0(GfGameWaveBattle* battle, ::fw::UpdateInfo const& info);
};

// table lbl_7100E3CC30: state 11
class StateResultLose : public ::ai::State {
public:
    static ai::State* create(void* buffer) { return new (buffer) StateResultLose; }
    virtual ~StateResultLose() {}
    virtual const char* getName() const { return "StateResultLose"; }
    virtual void onEnter(void* owner, ai::State* prev) { fn_7100576E20(static_cast<GfGameWaveBattle*>(owner), prev); }
    virtual void onLeave(void* owner, ai::State* next) { fn_7100576EB0(static_cast<GfGameWaveBattle*>(owner), next); }
    virtual void onStep(void* owner, void const* arg) {
        fn_7100576EC0(static_cast<GfGameWaveBattle*>(owner), *static_cast< ::fw::UpdateInfo const*>(arg));
    }
    void fn_7100576E20(GfGameWaveBattle* battle, ai::State* prev);
    void fn_7100576EB0(GfGameWaveBattle* battle, ai::State* next);
    void fn_7100576EC0(GfGameWaveBattle* battle, ::fw::UpdateInfo const& info);

    GfWaveBattleStateData m_data;  // (the name is not the original's)
};

// table lbl_7100E3CC78: state 12
class StateResultWin : public ::ai::State {
public:
    static ai::State* create(void* buffer) { return new (buffer) StateResultWin; }
    virtual ~StateResultWin() {}
    virtual const char* getName() const { return "StateResultWin"; }
    virtual void onEnter(void* owner, ai::State* prev) { fn_7100577560(static_cast<GfGameWaveBattle*>(owner), prev); }
    virtual void onLeave(void* owner, ai::State* next) { fn_71005776D0(static_cast<GfGameWaveBattle*>(owner), next); }
    virtual void onStep(void* owner, void const* arg) {
        fn_71005776E0(static_cast<GfGameWaveBattle*>(owner), *static_cast< ::fw::UpdateInfo const*>(arg));
    }
    void fn_7100577560(GfGameWaveBattle* battle, ai::State* prev);
    void fn_71005776D0(GfGameWaveBattle* battle, ai::State* next);
    void fn_71005776E0(GfGameWaveBattle* battle, ::fw::UpdateInfo const& info);

    GfWaveBattleStateData m_data;  // (the name is not the original's)
};

// table lbl_7100E3D300 (0x30 bytes; its constructor fn_7100577220 and slots in unit_7100576BE0's range): state 13.
// It asks with common window 316 whether to take the reward and opens main menu 5 on yes (GfPlayFactory::
// createOpenMenu2), then leaves to state 1 (or 3 on no).
class StateResultReward : public ::ai::State {
public:
    static ai::State* create(void* buffer) { return new (buffer) StateResultReward; }
    StateResultReward();
    virtual ~StateResultReward() {}  // slot 0
    virtual const char* getName() const { return "StateResultReward"; }  // slot 2
    virtual void onEnter(void* owner, ai::State*) {  // slot 3
        static_cast<GfGameWaveBattle*>(owner)->fn_710054D6E0()->fn_710055FD90();
    }
    virtual void onLeave(void*, ai::State*) {  // slot 4
        if (m_signal != nullptr) {
            delete m_signal;
            m_signal = nullptr;
        }
    }
    virtual void onStep(void* owner, void const* arg) {  // slot 5
        fn_7100577290(static_cast<GfGameWaveBattle*>(owner), *static_cast< ::fw::UpdateInfo const*>(arg));
    }
    // what onStep runs: the result menu, the reward question, then the menu it opens
    void fn_7100577290(GfGameWaveBattle* battle, ::fw::UpdateInfo const& info);

    GfWaveBattleStateData m_data;  // (the name is not the original's)
    // 0x24: 0 waits for the result menu, 1 for the answer, 2 took no, 3 waits for the menu, 4 done (the name is not
    // the original's)
    int m_step;
    // 0x28: the constructor makes it; createOpenMenu2 signals through it while its menu is open, onLeave deletes it
    // (the name is not the original's)
    GfSequentialPlaySignal* m_signal;
};

// table lbl_7100E3D2B8 (0x18 bytes; its constructor fn_7100576F00 and slots in unit_7100576BE0's range): state 14
class StateResultRetrySetup : public ::ai::State {
public:
    static ai::State* create(void* buffer) { return new (buffer) StateResultRetrySetup; }
    StateResultRetrySetup();
    virtual const char* getName() const { return "StateResultRetrySetup"; }  // slot 2
    virtual void onEnter(void*, ai::State*) {}  // slot 3
    virtual void onLeave(void*, ai::State*) {}  // slot 4
    virtual void onStep(void* owner, void const* arg) {  // slot 5
        fn_7100576F20(static_cast<GfGameWaveBattle*>(owner), *static_cast< ::fw::UpdateInfo const*>(arg));
    }
    // what onStep runs: destroys every object, remakes the battle's work keeping the owner data's results, and asks
    // for state 4
    void fn_7100576F20(GfGameWaveBattle* battle, ::fw::UpdateInfo const& info);
};

}  // namespace gf

#endif
