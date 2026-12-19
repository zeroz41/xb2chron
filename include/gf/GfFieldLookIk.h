#ifndef GF_GFFIELDLOOKIK_H
#define GF_GFFIELDLOOKIK_H

#include "mm/Vec3.h"

class CBdatWrapper;
namespace gf { class GF_OBJ_HANDLE; }

namespace gf {
// no table: an object's look-at ik (gf_game_stuck_meter's unit); GfComBehaviorMob keeps one at 0x210, its
// TFieldExecCmdTurn next at 0x250 (0x40 bytes). Field names are the constructor's and dispose's uses
class GfFieldLookIk {
public:
    explicit GfFieldLookIk(GF_OBJ_HANDLE* handle);
    ~GfFieldLookIk() { dispose(); }
    void dispose();
    // the object's settings from its row of a table with LookAt (0: none, 1..2: the solver) and LookAtRange columns
    void create(GF_OBJ_HANDLE* handle, const CBdatWrapper& bdat, int id);
    void update(float deltaTime);  // 0x71002D2964
    // the point to look at on the object: its answer to MsgPcGetLookPoint, else its world position; false when it
    // has neither
    bool findPos(mm::Vec3& pos) const;
    // the point the object looks at: the gimmicks' interest position in mode 1, else the party leader's answer to
    // MsgPcGetLookPoint; false when there is none
    bool findTargetPos(mm::Vec3& pos) const;
    bool isCondMatched(const mm::Vec3& pos) const;
    // fades the solver in or out by isCondMatched and eases m_target towards the target position
    template <typename T>
    void updateIkSolver(T& solver);

    GF_OBJ_HANDLE* m_handle;  // -1 without one
    // which of the object's GfComIK solvers dispose fades out (3 at first; the name is not the original's)
    unsigned int m_solverIndex;
    // the names of these are not the original's:
    // create reads it from the BDAT column "LookAtRange"; isCondMatched: no look beyond it (5 at first)
    float m_lookAtRange;
    float m_maxYaw;    // isCondMatched: no look further to the side, in radians (3 pi / 4 at first)
    float m_maxPitch;  // isCondMatched: no look further up or down, in radians (pi / 3 at first)
    float m_fadeTime;  // 0.7 at first: dispose's LookIkSolver::fadeOut time (the name is not the original's)
    // update runs only while it is set: create sets it for a "LookAt" of 1 or 2, clears it for 0 (true at first;
    // the name is not the original's)
    bool m_enabled;
    unsigned char pad_1d[0x3];
    // the point the solver looks at, eased towards the target (zero at first; the name is not the original's)
    mm::Vec3 m_target;
    // isCondMatched's last answer: the solver is faded in (false at first; dispose clears it; the name is not the
    // original's)
    bool m_looking;
    unsigned char pad_31[0xF];
};
}  // namespace gf

#endif
