#ifndef CLASSES_EVENT_CHARALENSPLAYER_H
#define CLASSES_EVENT_CHARALENSPLAYER_H

#include "mm/Vec2.h"
#include "mm/Vec3.h"

namespace event { class CharaIKUpdater; }

namespace event {
// table 0x7100B3CA58
class CharaLensPlayer {
public:
    CharaLensPlayer();  // out of line on Switch 2 (0x71000D75B0)
    virtual ~CharaLensPlayer() {}  // slot 0
    // debug box over the character (CharaObj draws it at its position, height above it): "LENS", the mode and the
    // lens point as text and as a marker in a small square
    void render(const mm::Vec3& pos, float height);  // 0x71000D75F0 (not written yet: 2 words of order off)

    // bit 1: manual (render prints "(manual)", else "(auto)"); the name is not the original's
    unsigned int m_flags;  // 0x8
    unsigned char pad_c[0x4];
    mm::Vec2 m_lens;  // 0x10: the point render prints and marks; the name is not the original's
    mm::Vec2 pad_20;
    mm::Vec2 pad_30;
    // the IK updater 1.0.0's create(CharaIKUpdater*) stores; the name is not the original's
    CharaIKUpdater* m_ik;  // 0x40
};
}  // namespace event

#endif
