#ifndef CLASSES_GF_GFGAMEOBJENEMY_H
#define CLASSES_GF_GFGAMEOBJENEMY_H

#include "classes/mm/mtl/PtrSingleton.h"
#include "mm/mtl/FixedList.h"
#include "mm/mtl/FixedQueue.h"

namespace gf { class GfGameObjEnemy; }
namespace gf { class GF_OBJ_HANDLE; }
namespace fw { class UpdateInfo; }

namespace gf {
// table 0x7100B550F8
// (0x8AC0 bytes: GfGameObj::initialize news it)
class GfGameObjEnemy : public ::mm::mtl::PtrSingleton< ::gf::GfGameObjEnemy> {
public:
    // 16 bytes, 8-aligned (FixedList<GINFO, 64>::erase is this unit's: its nodes are 24 bytes)
    // leaveEnemyObj finds a genus's entry by DataParamAcc::getGenus and erases the handle from its heap list,
    // deleting the list once it is empty
    struct GINFO {
        unsigned int m_genus;  // DataParamAcc::getGenus (the name is not the original's)
        // the entered enemies of the genus (the names are not the original's)
        mm::mtl::FixedList<GF_OBJ_HANDLE*, 64>* m_members;
    };
    // two enemies whose genus link calcGenusLink works out (24 bytes; update queues them)
    struct Pair {
        Pair() = default;
        // enterEnemyObj queues a pair so (no link yet, no bones)
        Pair(GF_OBJ_HANDLE* first, GF_OBJ_HANDLE* second)
            : m_first(first), m_second(second), m_linked(false), m_firstBone(-1), m_secondBone(-1) {}

        // the two enemies, -1 for none (the names are not the original's)
        GF_OBJ_HANDLE* m_first;
        GF_OBJ_HANDLE* m_second;
        bool m_linked;  // calcGenusLink clears and sets it: in range and in sight (the name is not the original's)
        // each one's search base bone index, -1 until looked up (calcGenusLink's getBoneTransform; the names are not
        // the original's)
        short m_firstBone;
        short m_secondBone;
    };

    GfGameObjEnemy() {}  // inline: GfGameObj::initialize builds it in place
    virtual ~GfGameObjEnemy();  // slot 0
    // works out up to 8 queued pairs' genus links, each queued again, until the first one comes round again
    void update(const fw::UpdateInfo& info);
    void calcGenusLink(Pair& pair);
    // GfFieldEnemySensor::update calls it: whether the object is in m_linkedObjs; false with no instance or for a
    // battle object
    static bool isGenusLink(GF_OBJ_HANDLE* handle);

    // the names of these four are not the original's
    mm::mtl::FixedList<GINFO, 64> m_genusInfos;  // one per genus of the entered enemies
    mm::mtl::FixedList<GF_OBJ_HANDLE*, 256> m_enemies;  // the entered (linkable, not blade) enemies
    mm::mtl::FixedList<GF_OBJ_HANDLE*, 256> m_linkedObjs;  // the enemies a genus link reached (isGenusLink)
    mm::mtl::FixedQueue<Pair, 1024> m_pairs;  // update's pairs
    void enterEnemyObj(GF_OBJ_HANDLE* handle);  // GfGameObj::flushEvent: an object entered the game
    void leaveEnemyObj(GF_OBJ_HANDLE* handle);  // GfGameObj::flushEvent: an object left the game
};
}  // namespace gf

#endif
