#ifndef CLASSES_GF_GFFIELDLOCALSTEER_H
#define CLASSES_GF_GFFIELDLOCALSTEER_H

#include "classes/gf/TGfTween.h"
#include "mm/Vec3.h"
#include "fw/ColiCheck.h"

namespace gf { class GF_OBJ_HANDLE; }
namespace gmk { class GmkRouteNavi; }
namespace mm { class Vec3; }
namespace navi { class NvmshAcObj; }

namespace gf {
// a class with no table: an object's local steering (gf_game_stuck_meter's unit). 0x5060 bytes (GfComBehaviorMob
// holds one at 0x2C0, its TIsTargetNotSameSquad right after it)
class GfFieldLocalSteer {
public:
    // what create takes; the class keeps a copy (create copies it whole). Defaults from dispose
    struct CreateInfo {
        CreateInfo() : m_handle(reinterpret_cast<GF_OBJ_HANDLE*>(-1)), m_rayLength(2.0f), pad_c(1.0f), pad_10(0.5f),
                       pad_14(true), pad_18(nullptr) {}
        GF_OBJ_HANDLE* m_handle;  // -1 without one
        float m_rayLength;  // castRay's line length (the name is not the original's)
        float pad_c;
        float pad_10;
        bool pad_14;
        void* pad_18;
    };
    // what update takes (GfComBehaviorMob::update fills it on the stack: its goal m_goalPos and the frame's time)
    class UpdateInfo {
    public:
        mm::Vec3 m_goalPos;  // the behavior's m_goalPos (the name is not the original's)
        // the frame's time: update adds it to m_avoidTime (seconds; the behaviors pass their delta time; the name is
        // not the original's)
        float m_deltaTime;
    };
    template <typename T>
    class TIsTargetNotSameSquad;
    GfFieldLocalSteer(const CreateInfo* info);
    // GfComBehaviorMob's destructor: dispose, then m_result's hits emptied (its member destructor)
    ~GfFieldLocalSteer() { dispose(); }
    void create(const CreateInfo& info);
    void dispose();
    // whether it has an object and m_avoidTime (seconds, as the 5.0 limit reads) passed 5
    bool isTimeOutCollide() const;
    // the steering angle: the tween's value (the name is getCurAngle's)
    float getCurAngle() const;
    // in turned by the steering into out (GfComBehaviorMob::moveToGoal passes its velocity as both; out of line,
    // 0x71002D0C94)
    void apply(mm::Vec3& out, const mm::Vec3& in) const;
    // a line test (flags 2, all groups) against the characters from the object towards pos, at most m_rayLength long
    // and raised by pad_c
    void castRay(const mm::Vec3& pos);  // 0x71002D0610
    void update(const UpdateInfo& info);  // 0x71002D0798

    CreateInfo m_info;
    // the names of these two are not the original's: update sets it when castRay's hits hold a character in the
    // way (it clears it first)
    bool m_avoiding;
    float m_avoidTime;  // update adds the frame's time while m_avoiding holds, else clears it (seconds)
    TGfTween<float> m_angle;  // getCurAngle's value; create resets it to 0
    fw::TColiCheckResult<256> m_result;  // castRay's line test (0x5020 bytes: hits, count, hit flag)
};

// advances navi to its next point once the steering is on and pos is within the steering's m_rayLength of the next
// point (all its callers are behaviour states)
void validateGmkRouteNaviConsideringGfLocalSteer(gmk::GmkRouteNavi& navi, const GfFieldLocalSteer& steer,
                                                 const mm::Vec3& pos);
// whether the navigation object holds a move vector to read (flag bit 1, state 1)
bool canGetMoveVec(const navi::NvmshAcObj* obj);
// the navigation object's move vector into out when canGetMoveVec; returns whether it did
bool getMoveVec(mm::Vec3& out, const navi::NvmshAcObj* obj);
}  // namespace gf

#endif
