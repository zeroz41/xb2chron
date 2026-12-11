#ifndef CLASSES_GF_UNIT_710053DA00_H
#define CLASSES_GF_UNIT_710053DA00_H

#include "classes/gf/IGfObjListener.h"
#include "mm/mtl/FixedList.h"
#include "mm/mtl/Vector.h"
#include "mm/Vec3.h"
#include "classes/gf/unit_710054C580.h"

namespace fw { class UpdateInfo; }
namespace gf { class GfWaveBattleAiData; }

namespace gf {
// Switch 2 only: an object of unit_710053DA00 that GfGameWaveBattle reaches through fn_710054D600 (+0x8 of its 0xA0
// object): the wave battle's twin of ai::AiManager (a FixedList of 128 GfWaveBattleAiData) with the 32 script slots
// of ai::AiScriptManager (script ids from 36, each started from its GfBdatMP Ai row's "Script"). The mplus_ai
// plugin's aiSize (the Switch 2 twin of btl_ai's, which asks ai::AiManager::getNumFromId) asks it. No symbol, RTTI
// or donor names it (the name is not the original's).
// Table lbl_7100E3C738 (0xAA8 bytes): a GfObjManager listener (constructor fn_710053DE50 adds it, destructor
// fn_710053DF40 removes it; slot 0 fn_710053ED90).
class GfWaveBattleAiList : public ::gf::IGfObjListener {
public:
    typedef mm::mtl::FixedList<GfWaveBattleAiData*, 128> DataList;
    enum { SCRIPT_COUNT = 32, FIRST_SCRIPT_ID = 36 };
    // ai::AiScriptManager's states (the names describe the transitions; the original names are unknown)
    enum ScriptState { Empty, PendingLoad, Loading, Active, PendingDestroy, PendingReload };
    // one script slot (the name is not the original's)
    struct Script {
        // loads, starts and ends the slot's script as its state asks (ai::AiScriptManager::_update's case for one
        // slot; the name is not the original's)
        void fn_710053E330();

        int m_index;  // the slot's index: its script id is FIRST_SCRIPT_ID + it (the name is not the original's)
        int m_id;     // the GfBdatMP Ai row (the name is not the original's)
        int m_users;  // the AI data using it (the name is not the original's)
        ScriptState m_state;
    };
    // the 32 slots, all empty (the name is not the original's)
    struct ScriptTable {
        ScriptTable();

        Script m_scripts[SCRIPT_COUNT];
    };

    GfWaveBattleAiList();
    virtual ~GfWaveBattleAiList();  // slot 1
    virtual void listenerGfObj(OBJEVT evt, GF_OBJ_HANDLE* handle, unsigned int arg);
    // every AI data deleted and its script released, the slots updated, then all emptied (ai::AiManager::_clear's
    // place; the name is not the original's)
    void fn_710053DFC0();
    // the AI data updated, then the script slots (ai::AiManager::update's place; the name is not the original's)
    void fn_710053E1E0(const fw::UpdateInfo& info);
    // a new AI data for the handle and its Ai row, its script slot taken (ai::AiManager::regist's place; the name
    // is not the original's)
    void fn_710053E470(GF_OBJ_HANDLE* handle, int id);
    // the handle's AI data deleted and its script released (ai::AiManager::unregist's place; the name is not the
    // original's)
    void fn_710053E5A0(GF_OBJ_HANDLE* handle);
    // the index-th AI data of the row `id`, nullptr without one (ai::AiManager::getDataFromId's place)
    GfWaveBattleAiData* fn_710053E6E0(int id, int index);
    // the number of entries whose id is `id` (ai::AiManager::getNumFromId's place)
    int fn_710053E780(int id);
    // every script slot emptied (the name is not the original's)
    void fn_710053E7F0();
    // the slot of the row `id`, -1 without one (the name is not the original's)
    int fn_710053E900(int id);
    // the first empty slot, -1 without one (the name is not the original's)
    int fn_710053EB80();

    DataList m_dataList;         // the name is not the original's
    ScriptTable m_scriptTable;   // the name is not the original's
};

// GfWaveBattleCamera's objects (its code follows the AI list's, from 0x710053EF00). No symbol, RTTI or donor names
// any of them (the names are not the original's).

// what GfWaveBattleCamera::fn_710053F050 hands its controller (fn_71005A5B70 and fn_71005A8D00 build it on the
// stack)
struct GfWaveBattleCameraShake {
    mm::Vec3 m_amplitude;
    float m_duration;  // the shake runs while its time is below it
    float m_interval;  // the shake turns round at each multiple of it
};

// the view the controller gives its camera each frame: the camera looks from m_eye at m_target and takes the clip
// distances and the field of view
struct GfWaveBattleCameraView {
    // the controller's start: from above, at the origin, 0.4 to 80000, 45 degrees
    GfWaveBattleCameraView()
        : m_eye(mm::Vec3::unitZ), m_target(mm::Vec3::zero), m_nearClip(0.4f), m_farClip(80000.0f), m_fov(45.0f) {}

    mm::Vec3 m_eye;
    mm::Vec3 m_target;
    float m_nearClip;
    float m_farClip;
    float m_fov;
};

// table lbl_7100E3C7D8 (0x170 bytes, constructor fn_710053F1C0): follows the party the object watcher hands it
// (fn_7100557120 fills m_slots) and takes the pad's camera input
class GfWaveBattleCameraCtrl {
public:
    GfWaveBattleCameraCtrl(GfAllocator* allocator, GfWaveBattleValueTable* values, GfWaveBattleObjWatcher* watcher);
    // inline: its deleting destructor inlines it (an out-of-line one is an alias, which is not inlined)
    virtual ~GfWaveBattleCameraCtrl() {}  // slot 0
    // steps the view by dt (GfWaveBattleCamera::update passes the frame's time step)
    virtual void fn_710053F3E0(float dt);  // slot 2
    virtual const GfWaveBattleCameraView& fn_710053FED0() const;  // slot 3: the view
    virtual void fn_710053FEE0(const GfWaveBattleCameraShake& shake);  // slot 4: starts a shake
    virtual void fn_710053FFA0();  // slot 5: the pad's reset_camera (sets m_reset)
    virtual void fn_710053FFB0(float value);  // slot 6: the pad's camera_front
    virtual void fn_710053FFC0(float value);  // slot 7: the pad's camera_right

    // a shake of the view: each axis swings by its amplitude, turning round at each interval, until the duration
    // runs out (the names are not the original's)
    struct Shake {
        // slot 4 (fn_710053FEE0) clears the offset, takes the amplitude, picks each sign at random, clears the
        // time and takes the duration and interval (wip: 2 words of scheduling off)
        Shake()
            : m_offset(mm::Vec3::zero), m_amplitude(mm::Vec3::zero), m_sign(mm::Vec3::unit), m_time(0.0f),
              m_duration(0.0f), m_interval(0.0f), m_turnTime(0.0f) {}

        mm::Vec3 m_offset;  // added to the view while the shake runs
        mm::Vec3 m_amplitude;
        mm::Vec3 m_sign;  // each axis +1 or -1 at random; turned round at each interval
        float m_time;
        float m_duration;
        float m_interval;
        float m_turnTime;  // the last multiple of the interval the shake turned round at
    };

    int m_targetId;  // the followed member's property id (its +0x50), -1 while none is followed
    float m_inputRight;  // camera_right adds to it; the step turns the yaw by it and clears it
    float m_inputFront;  // camera_front adds to it; the step turns the pitch by it and clears it
    float m_pitch;  // the step adds the front input and keeps it between two of the value table's limits
    GfWaveBattleValueTable* m_values;  // the constructor's
    GfWaveBattleObjWatcher* m_watcher;  // the constructor's
    GF_OBJ_HANDLE* m_target;  // -1 from the constructor and while no party member is followed
    GfWaveBattleCameraView m_view;
    Shake m_shake;
    // what the step works with (the names are not the original's)
    mm::Vec3 m_eye;  // the eye before the shake
    mm::Vec3 m_lookAt;  // the target before the shake
    mm::Vec3 m_followFrom;  // where the follow blend starts
    mm::Vec3 m_follow;  // the blended point the view follows
    mm::Vec3 m_lastPosition;  // the followed member's position at the last step
    mm::Vec3 m_direction;  // eased towards m_targetDirection
    mm::Vec3 m_targetDirection;  // the followed member's facing
    // the yaw, follow and distance state of the step, all cleared by its constructor (the constructor's single
    // 0x25-byte zero fill comes before the slot vector's stores, as an inlined constructor's own merged stores do;
    // the names are not the original's)
    struct Motion {
        Motion()
            : m_yaw(0.0f), m_yawGoal(0.0f), m_yawFrom(0.0f), m_followTime(0.0f), m_turnBlend(0.0f),
              m_aimTurnBlend(0.0f), m_followRate(0.0f), m_distance(0.0f), m_distanceType(0), m_blocked(false) {}

        float m_yaw;  // degrees, 0 to 360
        float m_yawGoal;  // the facing's yaw a new target turns to
        float m_yawFrom;  // the yaw the turn starts from (within 180 of the goal)
        float m_followTime;  // the time the follow blend has run
        float m_turnBlend;  // 1 when another member is followed; runs down to 0, turning the yaw to the goal
        float m_aimTurnBlend;  // 1 when the member aims at another point or the camera is reset; runs down first
        float m_followRate;  // the follow blend's share of the new point
        float m_distance;  // eased half way to the value table's distance each step
        int m_distanceType;  // the followed member's property +0x58, the value table's index for the distance
        bool m_blocked;  // fn_7100560CC0's answer at the last step: the distance is kept while it is set
    };
    Motion m_motion;
    unsigned char pad_138[0x8];  // the constructor leaves it; the step does not read it
    mm::mtl::Vector<GfWaveBattleObjWatcher::Slot*> m_slots;  // reserves 6
    bool m_reset;  // reset_camera sets it; the step clears it
};

// what GfWaveBattleCamera::m_work points at (0x10 bytes)
class GfWaveBattleCameraWork {
public:
    GfWaveBattleCameraWork() : m_paused(false), m_ctrl(nullptr) {}
    ~GfWaveBattleCameraWork() { delete m_ctrl; }

    bool m_paused;  // the camera does not step its controller while it is set
    GfWaveBattleCameraCtrl* m_ctrl;
};
}  // namespace gf

#endif
