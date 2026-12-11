#ifndef CLASSES_EVENT_CHARATARPLAYER_H
#define CLASSES_EVENT_CHARATARPLAYER_H

#include "classes/event/AnmF32.h"
#include "mm/Vec3.h"

namespace gf { class GF_OBJ_HANDLE; }
namespace event { class CharaIKUpdater; }

namespace event {
// table 0x7100B3CA10
class CharaTarPlayer {
public:
    // out of line on Switch 2 (0x71000D6410; CharaObj's constructor calls it; 2.0.0's CharaTarPlayer::CharaTarPlayer)
    CharaTarPlayer();
    virtual ~CharaTarPlayer() {}  // slot 0
    void update(float);
    // a 16-byte entry of m_items (update reads the first one's +0x4, +0x8 byte and +0xC float); the name is not the
    // original's
    struct Item {
        unsigned int pad_0[4];
    };
    // the handle and IK updater 1.0.0's create(GF_OBJ_HANDLE*, CharaIKUpdater*) stores; the names are not the
    // original's
    gf::GF_OBJ_HANDLE* m_handle;  // 0x8
    CharaIKUpdater* m_ik;  // 0x10
    // bit 0: update hands m_target to the IK updater (Switch 2's update tests and clears it); the name is not the
    // original's
    unsigned int m_flags;  // 0x18
    unsigned char pad_1c[0x4];
    // update erases the first entry once its time runs out, setEnable empties it; the name is not the original's
    mm::mtl::FixedVector<Item, 6> m_items;  // 0x20, count at 0x80
    // SW2 puts the curve right after the items and three targets after it (CharaObj's slot is 0x1c0)
    AnmF32 m_anm;  // 0x88
    // Switch 2's update starts from m_to, blends m_from to m_to by m_anm's value (CharaTarUtil::calcTarget with the
    // eye position and rotation) and writes the result into the IK updater; the constructor sets all three to
    // mm::Vec3::zero. The names are not the original's
    mm::Vec3 m_target;  // 0x190
    mm::Vec3 m_from;  // 0x1a0
    mm::Vec3 m_to;  // 0x1b0
};
}  // namespace event

#endif
