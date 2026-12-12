#ifndef CLASSES_GF_GFWAVEFIELDUNDULATOR_H
#define CLASSES_GF_GFWAVEFIELDUNDULATOR_H

#include "mm/Vec3.h"
#include "mm/mtl/IntrusivePtr.h"

namespace fw { class ReferenceFrame; }
namespace fw { class UpdateInfo; }

namespace gf {
// Switch 2 only (Mercenaries Plus): the wave battle's copy of GfFieldUndulator (no table, 0x1C bytes): it tilts a
// wave enemy's reference frame to the ground under it (one line test down, the hit's normal applied as rotations
// about X and Z within the row's bounds), set up from the BDAT row the enemy's id leads to (ParamID -> ResourceID ->
// Unduration -> RSC_EnUnd), the same lookups and columns as GfFieldUndulator. GfComBehaviorWaveEnemy holds one at
// 0x160 (its constructor fn_71005A3CE0 constructs it, its destructor fn_71005A3D80 destroys it). No symbol, RTTI or
// donor names it (the name is not the original's: it rests on that twin).
class GfWaveFieldUndulator {
public:
    // what the BDAT row sets up (GfFieldUndulator::BdatInfo's twin; the names are not the original's)
    struct BdatInfo {
        // the row's Flag bits UndX and UndZ
        struct Flag {
            bool m_x;
            bool m_z;
        };
        // out of line (fn_71005AA2E0, its own unit: GfWaveFieldUndulator's constructor calls it and does not inline
        // it): both flags and the five values cleared
        BdatInfo();
        Flag m_flag;     // update runs while either is set
        float m_minX;    // UndMinX, as radians
        float m_maxX;    // UndMaxX
        float m_minZ;    // UndMinZ
        float m_maxZ;    // UndMaxZ
        float m_speed;   // UndDeg, in 3-degree steps, as radians per unit of the frame's time
    };
    // where the line test starts (update fills it: the frame's world position and the radius)
    struct RayInfo {
        mm::Vec3 m_pos;
        float m_radius;
    };
    // what the line test found (update starts it at zero, unitY, no hit)
    struct RayResult {
        mm::Vec3 m_pos;     // the hit's position
        mm::Vec3 m_normal;  // the hit's normal (apply's target up)
        bool m_hit;
    };

    GfWaveFieldUndulator();
    ~GfWaveFieldUndulator();
    // the BDAT row of enemy id (EnArrange's ParamID -> EnParam's ResourceID -> RSC_En's Unduration -> RSC_EnUnd)
    void create(int id);
    // create(id), then the line test's radius
    void create(int id, float radius);
    // both flags and the radius cleared
    void dispose();
    // while either flag is set: one line test down from the frame's world position, and on a hit apply
    void update(const fw::UpdateInfo& info, mm::mtl::IntrusivePtr<fw::ReferenceFrame>& frame);
    // a line test (ColiCheck::testLineChara, radius from ray) two units down from ray's position; result: the hit
    // facing up nearest to the start (fn_71005AA660; its object is not read)
    bool castRay(const RayInfo& ray, RayResult& result);
    // rotates the frame's world rotation toward normal about its X and Z axes, by at most m_speed * time
    // (fn_71005AA880)
    void apply(const mm::Vec3& normal, mm::mtl::IntrusivePtr<fw::ReferenceFrame>& frame, float time);

    BdatInfo m_bdat;
    float m_radius;  // 0x18: the line test's radius (ColiCheckConfig::m_radius; create(id, radius) sets it)
};
}  // namespace gf

#endif
