#ifndef CLASSES_GF_GFBEHAVIORENEMYFIELD_H
#define CLASSES_GF_GFBEHAVIORENEMYFIELD_H

#include "classes/gf/DataParamAcc.h"
#include "classes/gf/GfFieldEnemySensor.h"
#include "gf/SDataEnemy.h"
#include "classes/gf/GfFieldLocalSteer.h"
#include "classes/gf/GfFieldLocalSteer/TIsTargetNotSameSquad.h"
#include "classes/gmk/GmkSquadNavi.h"
#include "gf/GfFieldMoveSpeed.h"
#include "gf/GfFieldPitchRollController.h"

namespace fw { class ColiMoveObject; }
namespace gf { class GfComBehaviorEnemy; }
namespace gf { class GF_OBJ_HANDLE; }
namespace gf { class IGfBehFieldOwner; }
namespace gmk { class GmkRouteNavi; }
namespace navi { class NvmshAcObj; }
namespace gf { namespace enemy { enum STATE_ID : int; } }

namespace gf {
// table 0x7100B65E10; GfComBehaviorEnemy's field movement, embedded in it at 0x140 (its constructor stores this
// table at 0x140; the field states pass owner+0x140 to these functions)
class GfBehaviorEnemyField {
public:
    // a field move speed (StateFieldBlade::enter passes 0, StateFieldHome::seqWaitTurnEnd and
    // StateFieldAreaWalk::seqMoveToGoal 1; the values' names are not known)
    enum MoveSpeed : int {};
    // the first block of the ninth param list (fw::ParamManager::m_paramLists[8]): applyLinearVelocityAndRotY
    // limits a frame's fall to pad_4 - 0.1 (the struct's name is not the original's)
    struct FallParam {
        float pad_0;
        float pad_4;
    };
    // what create takes (GfComBehaviorEnemy::createBehField fills it; the names are not the original's)
    struct CreateInfo {
        // GfBehaviorEnemyField's constructor stores these defaults into its m_info, dispose resets it to them
        CreateInfo()
            : m_owner(nullptr), m_handle(reinterpret_cast<GF_OBJ_HANDLE*>(-1)), m_radius(1.0f), m_height(2.0f),
              m_actType(0) {}
        IGfBehFieldOwner* m_owner;
        GF_OBJ_HANDLE* m_handle;
        // half the horizontal diagonal of its collision box (else the BDAT collision radius), at least 1
        float m_radius;
        // the height of its collision box (else twice the radius), at least 2
        float m_height;
        unsigned char m_actType;  // SDataEnemy::m_actType
    };
    // its defaults, then create(*info) when given one (GfComBehaviorEnemy's constructor passes none; the symbols
    // name it)
    GfBehaviorEnemyField(const CreateInfo* info);
    // its table's key function: disposes, then its members go (the D2 copy follows TFieldExecCmdTurn's)
    virtual ~GfBehaviorEnemyField();  // slot 0
    void create(const CreateInfo& info);
    void dispose();
    void applyLinearVelocityAndRotY(float dt);
    // disposes its squad place, then joins the squad of its object's enemy gimmick (type 0 or 1) when it has one
    void createSquadNavi();
    // disposes its sensor, then creates it at the owner's transform with its object's rows and battle lock info
    void createSensor();
    // advances the field movement by dt (GfComBehaviorEnemy::updateField calls it each frame)
    void update(float dt);
    // whether the enemy reached its goal (m_goalPos) within m_info.m_radius, or its local steer timed out colliding
    bool isArrivedToGoal() const;
    // the route navigation of its gimmick, none without one
    gmk::GmkRouteNavi* getGmkRouteNavi() const;
    // its object's first collision object when that is a move object (GfComBehaviorNpc::getColiObject's shape)
    fw::ColiMoveObject* getColiObject() const;
    void moveToGoal(float dt);
    // moves its navigation mesh object on toward the goal unless it arrived (isArrivedToGoal)
    void updateNaviMeshObj(float dt);
    // the direction to move in: its navigation mesh object's move vector, else toward the goal (level unless it
    // flies), normalized
    void getMoveDir(mm::Vec3& dir) const;
    void applyFieldMoveSpeed(enemy::STATE_ID state, GfComBehaviorEnemy& owner);
    // the move speed a state runs at (1.0.0's name; inline in this build): 0 for states 1..7, 1 for 8, 9 and
    // 13..15, 2 for 10 and 11, else 0
    MoveSpeed getFieldMoveSpeedType(enemy::STATE_ID state) const {
        if (state >= 1 && state <= 7) {
            return MoveSpeed(0);
        }
        if (state >= 8 && state <= 9) {
            return MoveSpeed(1);
        }
        if (state >= 10 && state <= 11) {
            return MoveSpeed(2);
        }
        if (state >= 13 && state <= 15) {
            return MoveSpeed(1);
        }
        return MoveSpeed(0);
    }
    // its object's walk and run speeds (SDataEnemy's; 1.0.0's names, inline in this build)
    float getWalkSpeed() const {
        DataParamAcc acc(m_info.m_handle);
        return acc.getSDataEnemy()->m_walkSpeed;
    }
    float getRunSpeed() const {
        DataParamAcc acc(m_info.m_handle);
        return acc.getSDataEnemy()->m_runSpeed;
    }
    void applyFieldMoveSpeed(MoveSpeed speed, GfComBehaviorEnemy& owner);
    void applyFieldMoveSpeed(MoveSpeed speed, MoveSpeed speed2, GfComBehaviorEnemy& owner);
    // what create was given (create copies it whole: 0x19 bytes, the struct's data size; the constructor and
    // dispose store CreateInfo's defaults). m_radius: how near the goal counts as arrived (isArrivedToGoal compares
    // the squared distance with its square; StateFieldHome's type 0 gimmick check); m_height: how far above the
    // goal still counts; m_actType 3 (flying) counts the height in isArrivedToGoal's distance. The name is not
    // the original's
    CreateInfo m_info;
    // 0x28..0x36: create reads them from the enemy's row of BDAT table 0x6e by these column names when the
    // setup has one (the member names follow the columns; they are not the original's)
    unsigned char m_dirPer;  // "Dir_Per"
    // "Dir_Line" in degrees, kept in radians: moveToGoal turns its velocity toward the facing only while the angle
    // between them is above this (and at most m_dirCurve)
    float m_dirLine;
    // "Dir_Curve" in radians; also the turn threshold GfComBehaviorEnemy::execTurnCmd(float) passes to its turn
    // command
    float m_dirCurve;
    unsigned char m_disMin;  // "Dis_Min"
    unsigned char m_disMax;  // "Dis_Max"
    // "fldEne_Param": its getEnemeyMoveParam index (applyFieldMoveSpeed)
    unsigned char m_fldEneParam;
    // its gimmick row's "party_flag" (create): the enemy belongs to a squad gimmick's members
    // (GfComBehaviorEnemy::isOtherMemberHome; GfWeapon's link reads it). The name is not the original's
    unsigned char m_partyFlag;
    // its gimmick row's "noNaviMesh" flag, else BDAT table 0x8d's "NoNaviMesh" flag: create makes no navigation
    // mesh object with it (the name is not the original's)
    bool m_noNaviMesh;
    unsigned char pad_39[0x7];
    // its navigation mesh object (StateFieldAreaWalk::seqMoveToGoal asks canGetMoveVec of it)
    navi::NvmshAcObj* m_navObj;  // the name is not the original's
    unsigned char pad_48[0x8];
    // its place in its squad (the name is not the original's)
    gmk::GmkSquadNavi m_squadNavi;
    // whether gravity pulls the enemy (update): create sets it for act types 0 and 2, clears it for 1 and 3;
    // update clears it while a type 1 enemy floats at the water surface (the name is not the original's)
    bool m_useGravity;
    unsigned char pad_91[0xf];
    // the velocity applyLinearVelocityAndRotY moves its collision object by (update clears x and z each frame and
    // lets gravity act on y; the name is not the original's)
    mm::Vec3 m_velocity;
    // the turn speed applyLinearVelocityAndRotY turns the object by (update clears it, moveToGoal sets it; the
    // name is not the original's)
    float m_turnSpeed;
    unsigned char pad_b4[0xc];
    // the goal position (isArrivedToGoal; updateNaviMeshObj hands it to its navigation mesh object as the end
    // position, so it is a Vec3; the name is not the original's)
    mm::Vec3 m_goalPos;
    // the names of these four are not the original's
    GfFieldEnemySensor m_sensor;
    GfEnemyFieldMoveSpeed m_moveSpeed;
    GfFieldLocalSteer m_localSteer;
    // the filter create hands its local steer (GfFieldLocalSteer::CreateInfo; the constructor stores its table
    // here, as GfComBehaviorMob's keeps its own; the name is not the original's)
    GfFieldLocalSteer::TIsTargetNotSameSquad<GfComBehaviorEnemy> m_steerFilter;
    GfFieldPitchRollController m_pitchRoll;
    // update counts m_elapsedTimer up by dt while it is below m_elapsedTimerLimit (the names are not the original's)
    float m_elapsedTimerLimit;
    float m_elapsedTimer;
    unsigned char m_isTargetable;  // the name is not the original's
    // set when the enemy is where its act type cannot stay (out of water for 1, in it for 0, under it for 2;
    // update), GfComBehaviorEnemy::updateField's state 13 condition (the name is not the original's)
    bool m_outOfHabitat;
    unsigned char pad_52aa[0x6];
};
}  // namespace gf

#endif
