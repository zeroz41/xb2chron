#ifndef CLASSES_EVENT_CAMEVAPLAYER_H
#define CLASSES_EVENT_CAMEVAPLAYER_H

#include "mm/Vec3.h"
#include "classes/RchaCam.h"

class RchaCam;
namespace event { class CamBase; }

namespace event {
// table 0x7100B3C7D8
class CamEvaPlayer {
public:
    CamEvaPlayer();  // out of line on Switch 2 (0x71000CC610; CamMotion's constructor calls it)
    virtual ~CamEvaPlayer();  // slot 0
    void update(float step);  // CamMotion::update calls it with the frame's step (3.0.1 symbol)
    // play (0x71000CA354) clears and frees the previous RchaCam, then stores its camera and a new RchaCam it sets up
    // (the names are not the original's)
    // 1.0.0's CamEvaPlayer::stop (0x71000AD588; 3.0.1 inlines it): clears and frees the RchaCam, forgets the camera
    void stop() {
        if (m_rcha) {
            m_rcha->clear();
            if (m_rcha) {
                delete m_rcha;
                m_rcha = nullptr;
            }
        }
        m_cam = nullptr;
    }
    // named by the symbols: frees the previous RchaCam, keeps the camera, sets up a new RchaCam on data and keeps pos
    void play(CamBase* cam, void* data, const mm::Vec3& pos);
    CamBase* m_cam;  // 0x8
    RchaCam* m_rcha;  // 0x10
    // 0x18: play clears it; update clamps it to the RchaCam's last frame and advances it by the step (the name is
    // not the original's)
    float m_frame;
    // Switch 2 keeps the second cleared word before the position (play, 0x71000CDAB0, stores 0x18 and 0x1c, then
    // the position at 0x20; CamMotion keeps the player 0x30 bytes)
    // 0x1c: play clears it; update keeps the EVT_nearfar row it last applied to the camera (the name is not the
    // original's)
    int m_nearFarId;
    mm::Vec3 m_pos;  // 0x20: play copies its position argument here; the name is not the original's
};
}  // namespace event

#endif
