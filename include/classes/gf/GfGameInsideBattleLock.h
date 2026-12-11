#ifndef CLASSES_GF_GFGAMEINSIDEBATTLELOCK_H
#define CLASSES_GF_GFGAMEINSIDEBATTLELOCK_H

#include "classes/mm/mtl/PtrSingleton.h"
#include "mm/mtl/Map.h"

namespace fw { class UpdateInfo; }
namespace gf { class GF_OBJ_HANDLE; }
namespace gf { class GfGameInsideBattleLock; }
namespace gf { class GfSetupParam; }
namespace mm { class Vec3; }

namespace gf {
// table 0x7100B548F8: whether the field's enemies stand inside a battle-lock gimmick's shape, kept per enemy
class GfGameInsideBattleLock : public ::mm::mtl::PtrSingleton< ::gf::GfGameInsideBattleLock> {
public:
    // one enemy's answer (8 bytes): Switch 2 stamps it with the update that computed it (isInside trusts only the
    // current update's); the names are not the original's
    struct Info {
        // the map's new entries store the two fields apart (the padding untouched): a constructor, not zeroing
        Info() : m_inside(false), m_updateCount(0) {}

        bool m_inside;
        unsigned int m_updateCount;  // m_updateCount when it was computed
    };

    // out of line on Switch 2 (0x7100303330; build tail-calls it): m_infos on FrameworkMemory's allocator 5
    GfGameInsideBattleLock();
    virtual ~GfGameInsideBattleLock() {}  // slot 0
    static void build(const GfSetupParam& param);
    static void destroy();
    static void update(const fw::UpdateInfo& info);
    void updateInfos();
    static void updateInfo(GF_OBJ_HANDLE* handle);
    bool isInsideBattleLock(GF_OBJ_HANDLE* handle) const;
    static bool isInside(GF_OBJ_HANDLE* handle);
    static bool isInside(const mm::Vec3& pos);
    template <typename T>
    void updateInfoByGmk();

    // whether each enemy stands inside a battle lock (updateInfos's; the name is not the original's)
    mm::mtl::Map<GF_OBJ_HANDLE*, Info> m_infos;
    bool m_hasLock;  // update sets it while any of the gimmick sets' battle-lock gimmicks holds something
    // Switch 2: update counts its calls (before updateInfos); the name is not the original's
    unsigned int m_updateCount;
};
}  // namespace gf

#endif
