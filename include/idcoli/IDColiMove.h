#ifndef IDCOLI_IDCOLIMOVE_H
#define IDCOLI_IDCOLIMOVE_H

#include "idcoli/IDColiResult.h"
#include "mm/Vec3.h"

namespace idcoli { class IDColiObj; }

namespace idcoli {
// one collision-checked move of an object, built on the stack (0x200 bytes; 0x1F0 on Switch 2)
class IDColiMove {
public:
    // calcWallHitChkVec's scratch (calcColiStateParams keeps one on the stack: 0x100 bytes)
    struct wrlResTempVec {
        // the horizontal directions (x, z; length 1) to the wall hits calcWallHitChkVec has kept, m_wallCount of
        // them (names inferred)
        struct Dir {
            float x;
            float z;
        };
        Dir m_dir[32];
    };

    IDColiMove();
    void setShapeParms(float parm0, float parm1);
    void setFloor(float floor);
    void setAccuracy(bool accuracy);
    // moves `obj` by `move` as far as the collision allows; m_result holds how far it went
    bool moveColi(IDColiObj* obj, mm::Vec3 const& move);
    // moves a body standing at `pos` by `move` against the grand objects; true when it ended on the ground
    bool moveColi(mm::Vec3 const& pos, mm::Vec3 const& move);
    // m_move = move, the per-move flags cleared, m_slopeCos and the horizontal back direction m_backDir
    void setupParms(mm::Vec3 const& move);
    // splits `move` into m_stepCount steps of m_step (one per m_shapeParms[0] of its length, times 2/3/5/8)
    void calcCheckParams(mm::Vec3 const& move);
    // m_result = m_pos at the height the vertical hits allow: the highest upward-facing hit within two radii above
    // m_pos.y, else the highest one below the lowest downward-facing hit under `top`
    void calcColiYVecParms(float top);
    bool testWallCheck();
    void calcColiBaseParms(wrlResTempVec* temp);
    bool testVecYCheck(mm::Vec3 const& top);
    bool moveDataColi();
    bool moveDefColi();
    // pushes m_pos out of each hit by m_shapeParms[0] (along the base segment when m_baseFlag); m_hit = whether a
    // hit facing up is a wall (calcWallHitChkVec)
    void calcColiShapeParms();
    // m_wallHit |= whether a hit (m_coliResult.m_hitBits/m_slopeCos choose which) is a wall for calcWallHitChkVec, on a move down
    bool calcColiStateParams();
    bool calcWallHitChkVec(mm::Vec3 const& normal, mm::Vec3 const& pos, wrlResTempVec* temp);

    // GfComBehaviorPc::detectHead sets these three and m_coliResult.m_ignoreMaterial (0x1000D) before its moveColi (names are not the original's)
    bool m_detectFlag0;
    bool m_detectFlag1;
    bool m_detectFlag2;
    unsigned char m_reservedAlign;  // name is not the original's
    float m_instSizeMin;  // testWallCheck's input.m_instSizeMin (name is not the original's)
    void* m_callback;  // name is not the original's
    // 0x10, the hits of a move: moveColi points m_tblPos/m_tblNormal at two 32-entry stack arrays and m_hitBits at a
    // bit per hit, m_type 2 (a table); m_skipObj is the object moved (null for a move without one). The test*
    // functions hand it to the grand, character and grdChar tests. The name is inferred.
    IDColiResult m_coliResult;
    // Switch 2 keeps the counters after the vectors (its constructor sets the eight vectors from
    // 0x120 to Vec3::zero and zeroes 0x1A0..0x1AF; calcWallHitChkVec reads m_wallCount at 0x1A0, moveColi stores
    // m_halfLength at 0x1A8 and m_stepLength at 0x1AC); every field from m_shapeParms on sits 8 bytes lower
    mm::Vec3 m_result;  // 0x120
    mm::Vec3 m_move;  // 0x130
    mm::Vec3 m_pos;  // 0x140
    mm::Vec3 m_startPos;  // 0x150
    mm::Vec3 m_basePos;  // 0x160
    mm::Vec3 m_baseOffset;  // 0x170
    mm::Vec3 m_step;  // 0x180
    mm::Vec3 m_backDir;  // 0x190
    int m_wallCount;  // 0x1A0
    unsigned int m_wallReserved;  // 0x1A4 (moveColi clears it, name is not the original's)
    float m_halfLength;  // 0x1A8
    float m_stepLength;  // 0x1AC
    float m_shapeParms[2];  // 0x1B0, setShapeParms (the constructor's 1 and 2); s_CallBasePos's radius and height
    float m_slopeAngle;  // 0x1B8, degrees (the constructor's 45); setupParms keeps its cosine in m_slopeCos
    float m_floor;  // 0x1BC, setFloor
    float m_adsorption;  // 0x1C0, the object's IDColiObjData::m_adsorption (the constructor's 0.05)
    float m_radiusSq;  // 0x1C4, m_shapeParms[0] squared
    float m_slopeCos;  // 0x1C8
    float m_paramReservedA;  // name is not the original's
    float m_paramReservedB;  // name is not the original's
    int m_stepCount;  // 0x1D4, calcCheckParams
    IDColiObj* m_baseObj;  // 0x1D8, the object moved (null for a move without one)
    bool m_moveFlagA;  // name is not the original's
    bool m_moveFlagB;  // name is not the original's
    bool m_baseFlag;  // 0x1E2, IDColiPrimitive::s_CallBasePos's flag
    bool m_hit;  // 0x1E3, moveColi(pos, move)'s result
    bool m_moveFlagC;  // name is not the original's
    bool m_accuracy;  // 0x1E5, setAccuracy
    bool m_moveFlagD;  // name is not the original's
    bool m_extraSteps;  // calcCheckParams multiplies the step count further when set, and clears it (name is not the original's)
    bool m_wallStopZeroLen;  // name is not the original's
    bool m_wallIgnoreZeroLen;  // name is not the original's
    bool m_wallCheckAngle;  // name is not the original's
    bool m_hasBackDir;  // 0x1EB, setupParms: m_backDir is valid (an accurate move with a horizontal part)
    bool m_wallHit;  // name is not the original's
    bool m_moveGroundFlag;  // name is not the original's
};
}  // namespace idcoli

#endif
