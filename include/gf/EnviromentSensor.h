#ifndef GF_ENVIROMENTSENSOR_H
#define GF_ENVIROMENTSENSOR_H

#include "mm/Vec3.h"
#include "mm/Plane.h"
#include "mm/Col4.h"
#include "fw/ColiDamage.h"
#include <new>
#include "fw/ColiCheck.h"

namespace gf { class GF_OBJ_HANDLE; }
namespace gf { class GfEnvProperty; }
namespace fw { class ParamAdapter; }
namespace fw { class Transform; }

namespace gf {

// searchVertical's std::sort order for the hits: nearest first along the search direction (the name is the
// original's, from the sort's template arguments; the member's is not)
struct ContactLess {
    bool operator()(const fw::ContactInfo& a, const fw::ContactInfo& b) const {
        return m_dir->dot(a.m_position) < m_dir->dot(b.m_position);
    }
    const mm::Vec3* m_dir;
};

// no table: what a GfComEnvSensor finds around its object (the component holds one at 0x10, its constructor
// builds it); m_flags says which of its findings hold
class EnviromentSensor {
public:
    // the ground under the object
    class GroundInfo {
    public:
        // inline on Switch 2: no out-of-line copy is left, the sensor's constructor builds both of its own
        GroundInfo()
            : m_pos(mm::Vec3::zero), m_attr(0), m_obj(reinterpret_cast<GF_OBJ_HANDLE*>(-1)),
              m_velocity(mm::Vec3::zero), pad_50(mm::Col4::white), pad_60(0) {
            new (&m_plane) mm::Plane(mm::Vec3::unitY, mm::Vec3::zero);
        }

        mm::Vec3 m_pos;          // the point found (the constructor: zero)
        mm::Plane m_plane;       // the ground's plane (the constructor: facing unit Y through zero)
        // what kind of ground it is: bit 5 a ground the PC slides on (StateUtil::isOnSlideGround; the name is not the
        // original's). The constructor: 0
        unsigned long m_attr;
        // the object the ground belongs to, -1 for none (AttachPlugin::update attaches the PC to it; the name is
        // not the original's)
        gf::GF_OBJ_HANDLE* m_obj;
        mm::Vec3 m_velocity;     // the ground's own movement (the constructor: zero)
        mm::Col4 pad_50;         // the constructor: white
        unsigned int pad_60;     // the constructor: 0
        unsigned char pad_64[0xC];
    };
    // the water around the object; the name is not the original's (StateUtil::getWaterInfo returns it)
    struct WaterInfo {
        WaterInfo()
            : m_height(0.0f), m_plane(mm::Vec3::unitY, mm::Vec3::zero), m_damageId(fw::COLI_INVALID_DAMAGE_ID),
              m_kind(0), pad_38(0) {}

        float m_height;          // the water surface's height
        unsigned char pad_4[0xC];
        // the water surface's plane (VerticalData's constructor: facing unit Y through zero; the name is not the
        // original's)
        mm::Plane m_plane;
        unsigned int m_damageId; // the terrain damage the water deals (GfFieldDmgManager::findBdatInfo's)
        // what kind of water it is: 11 is the cloud sea (StateUtilField::testCloud; the name is not the original's)
        unsigned int m_kind;
        unsigned int pad_38;  // VerticalData's constructor: 0
        unsigned char pad_3c[0x4];
    };
    // the plane below which the object dies; the name is not the original's (StateUtil::getDeadPlaneInfo)
    struct DeadPlaneInfo {
        unsigned char pad_0[0x4];
        float m_height;          // the plane's height
    };
    // with m_flags bit 4, a face in the object's way: TaskFieldSensor::update counts it as an obstacle when it
    // leans further from level than the AI's obstacleAngle, and lets the PC jump onto it when its target is at
    // least enableJumpOffset above it (the name is not the original's)
    struct ObstacleInfo {
        ObstacleInfo() : m_normal(mm::Vec3::zero), m_planeDist(0.0f) {}

        mm::Vec3 m_normal;  // the face's plane: its normal
        float m_planeDist;  // and the plane's distance term
    };
    // what a vertical search finds (its constructor builds the ground info first); 0x120 bytes:
    // TaskFieldCheckWarpBattleWaterDead::update keeps one on its stack right below its search packet
    struct VerticalData {
        // inline: Switch 2 builds it within the sensor's constructor (TaskFieldCheckWarpBattleWaterDead keeps an
        // out-of-line copy)
        VerticalData() : m_ceilHeight(0.0f), pad_110(0) {
            new (&m_ceilPlane) mm::Plane(mm::Vec3::unitY, mm::Vec3::zero);
        }

        GroundInfo m_ground;
        WaterInfo m_water;
        DeadPlaneInfo m_deadPlane;
        unsigned char pad_b8[0x8];
        mm::Plane pad_c0;  // the constructor: default (zero)
        // with m_flags bit 3: the height of what is above the object (TaskFieldSensor::update allows no jump while it
        // is within the AI's enableJumpCeil above the PC; the name is not the original's)
        float m_ceilHeight;
        unsigned char pad_e4[0xC];
        // what is above the object: its plane (the constructor: facing unit Y through zero; the name is not the
        // original's)
        mm::Plane m_ceilPlane;
        unsigned int pad_110;  // the constructor: 0
        unsigned char pad_114[0xC];
    };

    // a search along a direction from a position (searchVertical's): what to look for, which way and how far, and
    // where to put what it finds. The field names are not the original's.
    struct VerticalPacket {
        VerticalPacket() : m_rangeMin(0.0f), m_rangeMax(0.0f), m_resultFlags(0), m_data(nullptr) {}

        int m_type;
        mm::Vec3 m_dir;
        float m_rangeMin;            // the search's reach along m_dir, from (negative: behind the position) and to
        float m_rangeMax;
        unsigned int m_resultFlags;  // which findings hold, as m_flags (bit 1: m_data's m_water)
        VerticalData* m_data;
    };

    EnviromentSensor();
    static void searchVertical(const mm::Vec3& pos, VerticalPacket* packet);
    // what is around the object at transform, by param's settings (GfComEnvSensor::flushEnv)
    void check(const fw::Transform& transform, fw::ParamAdapter param);
    // the findings written into property; onGround: the object's collision touches the ground (flushEnv's
    // attribute 0 test; the parameter name is not the original's)
    void writeBackProperty(bool onGround, GfEnvProperty* property) const;

    // the obstacle a bit 4 in m_flags says it found (the name is not the original's)
    const ObstacleInfo* getObstacleInfo() const { return (m_flags & 0x10) ? &m_obstacle : nullptr; }

    unsigned char pad_0[0x20];
    // what it checks for: GfComPropertyPc::setEnvSensorCheckFlags sets and clears its bits (TaskFieldSensor's
    // onChangeActivate bit 5 while the sensor task is active; the name is not the original's)
    unsigned int m_checkFlags;
    // which findings hold: bit 0 m_vertical.m_ground, bit 1 m_water (AttachPlugin::changeWallMode reads m_wallObj
    // with it), bit 2 m_deadPlane, bit 3 m_vertical.m_ceilHeight, bit 4 m_obstacle; with bit 5
    // TaskFieldSensor::update allows no jump
    unsigned int m_flags;
    unsigned char pad_28[0x8];
    VerticalData m_vertical;
    ObstacleInfo m_obstacle;  // with m_flags bit 4
    unsigned char pad_170[0x10];
    mm::Plane pad_180;  // the constructor: default (zero)
    unsigned char pad_1a0[0x10];
    // with m_flags bit 6, the wall found by the object (GfPropertyField keeps one; the names are not the original's)
    struct WallInfo {
        mm::Plane m_plane;     // the wall's plane (GfPropertyField::flashWallInfo hands it to the target property)
        float m_blend;         // StateFieldWall::enter copies it to m_wallBlend
        unsigned int m_flags;  // bit 7: StateFieldWall::flushWallType's sound variable 2
        // (8 bytes of tail padding to the plane's 16-byte alignment: StateFieldOnWall::enter's copy skips them)
    };
    WallInfo m_wallInfo;
    // the wall a bit 6 in m_flags says it found (inline: the name is not the original's)
    const WallInfo* getWallInfo() const { return (m_flags & 0x40) ? &m_wallInfo : nullptr; }
    // with m_flags bit 1, the object of a wall by the object: AttachPlugin::changeWallMode attaches the PC to it
    // (the name is not the original's)
    gf::GF_OBJ_HANDLE* m_wallObj;
    unsigned char pad_1e8[0x8];
    // a second ground the constructor builds (what it holds is not known yet; the name is not the original's)
    GroundInfo m_ground2;
    mm::Plane pad_260;  // the constructor: default (zero)
    unsigned char pad_280[0x10];
    float pad_290;  // the constructor: 1
};

}  // namespace gf

#endif
