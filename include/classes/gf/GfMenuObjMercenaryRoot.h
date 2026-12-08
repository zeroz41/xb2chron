#ifndef CLASSES_GF_GFMENUOBJMERCENARYROOT_H
#define CLASSES_GF_GFMENUOBJMERCENARYROOT_H

#include "classes/gf/GfMenuObject.h"
#include "gf/GfMenuSequence.h"
#include "gf/SoundHandle.h"

namespace gf {
// table 0x7100B63598
class GfMenuObjMercenaryRoot : public ::gf::GfMenuObject {
public:
    class MainListener;
    GfMenuObjMercenaryRoot(unsigned int handle);
    virtual ~GfMenuObjMercenaryRoot();  // slot 0
    static void openBg(int image);
    static void closeBg();
    virtual void initialize();  // slot 2
    virtual void finalize();  // slot 3
    virtual void update(const fw::UpdateInfo& info);  // slot 4
    bool seqWaitBGStream(float deltaTime);
    // the image IMG_bg shows: -1 until openBg's first, which fades it in, then each one fades in over it on
    // IMG_bg_front (the name is not the original's)
    int m_bgImage;
    GfMenuSequence<GfMenuObjMercenaryRoot, 4> m_seq;
    // the menu's music, from GfMenuObjUtil::playBGM; kNone when none plays (Switch 2: the ctor and the close store
    // -1 to the 64-bit field at 0x180) (the name is not the original's)
    SoundHandle::Id m_bgm;
};
}  // namespace gf

#endif
