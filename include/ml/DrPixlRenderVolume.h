#ifndef ML_DRPIXLRENDERVOLUME_H
#define ML_DRPIXLRENDERVOLUME_H

#include "grlib/CGLibRenderTarget.h"

namespace ml { class DrMan; }

namespace ml {
// a CGLibRenderVolume that keeps its DrMan: DrPixlPostMan::VolumeWork's two 16x16x16 volumes (Switch 2 has its
// constructor and destructor out of line, 0x710085F930 and 0x710085F960)
class DrPixlRenderVolume : public grlib::CGLibRenderVolume {
public:
    DrPixlRenderVolume(DrMan* drMan);
    ~DrPixlRenderVolume();

    DrMan* m_drMan;
};
}  // namespace ml

#endif
