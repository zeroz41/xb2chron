#include "gf/FileStaticVec3.h"  // Switch 2: these units construct its two constants

#include "classes/gf/unit_71003B8BF0.h"

namespace gf {

void TUnk_E31D60::update(fw::UpdateInfo const&) {
    if ((m_flags & 3) != 0 && m_update.isValid()) {
        setDisp(m_handle != reinterpret_cast<GF_OBJ_HANDLE*>(-1) ? m_update(m_handle) : false);
        m_flags &= ~1;
    }
}

void TUnk_E31D60::changeGfObj(GF_OBJ_HANDLE* handle) {
    if (m_handle != handle) {
        m_handle = handle;
        setChange();
    }
}

TUnk_E31D60::TUnk_E31D60(ui::UIObjectPlugin* plugin, bool changed, GF_OBJ_HANDLE* obj,
                         bool (TUnk_E31D60::*func)(GF_OBJ_HANDLE*))
    : GfMenuAdapter(plugin, false, changed), m_handle(obj) {
    m_update.set(this, func);
}

TUnk_E31D60::~TUnk_E31D60() {}

}  // namespace gf
