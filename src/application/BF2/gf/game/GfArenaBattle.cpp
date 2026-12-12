#include "classes/gf/GfArenaBattle.h"

namespace gf {

GfArenaBattle::~GfArenaBattle() {
    if (m_context != nullptr) {
        m_context->release();
        m_context = nullptr;
    }
}

}  // namespace gf
