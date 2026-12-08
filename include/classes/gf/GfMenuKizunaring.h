#ifndef CLASSES_GF_GFMENUKIZUNARING_H
#define CLASSES_GF_GFMENUKIZUNARING_H

#include "classes/mm/mtl/PtrSingleton.h"

namespace fw { class UpdateInfo; }
namespace gf { class GfSetupParam; }

namespace gf {
// table 0x7100B5E8D0; its destructor is its singleton's
class GfMenuKizunaring : public ::mm::mtl::PtrSingleton<GfMenuKizunaring> {
public:
    GfMenuKizunaring(const GfSetupParam& param);
    virtual ~GfMenuKizunaring();  // slot 0
    // initialize and finalize are inline: Switch 2 has no copy of either (the constructor and destroy inline them)
    void initialize(const GfSetupParam& param) { m_initialized = true; }
    static void build(const GfSetupParam& param);
    static void destroy();
    void finalize() { m_initialized = false; }
    static bool isInitialized();
    void postUpdate(const fw::UpdateInfo& info);
    bool m_initialized;  // set by initialize, cleared by finalize
};
}  // namespace gf

#endif
