#ifndef CLASSES_EVENT_FADECTRL_H
#define CLASSES_EVENT_FADECTRL_H

#include "classes/gf/SCOM_FADE.h"
#include "mm/Col4.h"

namespace event {
// one fade per layer (FadeManager::isFading asks gf::GfGameManager::isFading of each m_layer); 2.0.0's symbols name
// it (ctor 0x710010B7A8, update 0x710010B828, clear, setup, reserve, isFading)
class FadeUpdater {
public:
    // out of line on Switch 2 (0x71000FB0F0, before FadeCtrl's constructor): zeroes m_layer, m_requested and
    // m_hasColor
    FadeUpdater();
    // FadeCtrl::update's per-layer step (2.0.0's FadeUpdater::update, 0x710010B828)
    void update() {
        if (m_requested) {
            gf::SCOM_FADE::createEvent(m_layer, m_frames,
                                       m_fadeOut ? (m_hasColor ? m_color : mm::Col4::black) : mm::Col4::zero);
            m_requested = false;
            m_hasColor = false;
        }
    }

    // the fields' names are not the original's (their roles are update's, fadein's and fadeout's)
    unsigned int m_layer;  // 0x0: the gf::GfGameManager fade layer (0, 1, 2)
    bool m_requested;  // 0x4: a fade was requested (isFading reports it)
    bool m_fadeOut;  // 0x5: fade out (fadeout sets it; update then fades to m_color or black, else to Col4::zero)
    unsigned int m_frames;  // 0x8: the fade's frame count (FadePlanner::play)
    bool m_hasColor;  // 0xc: fadeout got a colour (m_color)
    mm::Col4 m_color;  // 0x10: the fade's colour
};

// table 0x7100B3CF20
class FadeCtrl {
public:
    // a fade's priority (evt_post.playFade passes its 3rd parameter); 1.0.0's mangled names spell the type
    // event::FadeCtrl::PRIO, its values are not known
    enum PRIO {};
    // out of line on Switch 2 (0x71000FB100, as 2.0.0's 0x710010B8E8): every FadeUpdater, then the layers 0-2
    FadeCtrl();
    // inline on Switch 2 (2.0.0's copy 0x71001700B4 sits among its unit's inline functions)
    virtual ~FadeCtrl() {}  // slot 0
    void clear();  // ends every layer's pending fade (update), then drops the requests
    void update();  // hands each requested fade to gf::SCOM_FADE
    // 1.0.0's names (out of line there at 0x71000DFB10 / 0x71000DFAD0); inline in 3.0.1
    void fadein(int frame) {
        m_updaters[0].m_requested = true;
        m_updaters[0].m_fadeOut = false;
        m_updaters[0].m_frames = frame;
        m_updaters[0].m_hasColor = false;
        m_updaters[1].m_requested = true;
        m_updaters[1].m_fadeOut = false;
        m_updaters[1].m_frames = frame;
        m_updaters[1].m_hasColor = false;
        if (!(pad_68 & 1)) {
            m_updaters[2].m_requested = true;
            m_updaters[2].m_fadeOut = false;
            m_updaters[2].m_frames = frame;
            m_updaters[2].m_hasColor = false;
        }
    }
    void fadeout(int frame, PRIO prio, const mm::Col4* color) {
        FadeUpdater& layer = m_updaters[prio];
        layer.m_requested = true;
        layer.m_fadeOut = true;
        layer.m_frames = frame;
        if (color) {
            layer.m_hasColor = true;
            layer.m_color = *color;
        } else {
            layer.m_hasColor = false;
        }
    }

    FadeUpdater m_updaters[3];  // 0x8
    unsigned int pad_68;  // 0x68
};
}  // namespace event

#endif
