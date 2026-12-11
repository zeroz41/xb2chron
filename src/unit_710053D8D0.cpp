// gf::GfWaveBattleAiData (role name, not the original's; see classes/gf/unit_710053D8D0.h).
// The original TU runs 0x710053D8D0-0x710053DE50; the splits cut it at 0x710053D9F0 and 0x710053DA00.
#include "classes/gf/unit_710053D8D0.h"
#include "fw/UpdateInfo.h"
#include "unit_7100568D60.h"

namespace gf {

static GF_OBJ_HANDLE* const INVALID_HANDLE = reinterpret_cast<GF_OBJ_HANDLE*>(-1);

GfWaveBattleAiData::GfWaveBattleAiData() : m_handle(INVALID_HANDLE), m_id(-1), m_frameCount(0.0f), m_invalid(false) {}

GfWaveBattleAiData::~GfWaveBattleAiData() {}

void GfWaveBattleAiData::update(const fw::UpdateInfo& info) {
    if (m_frameCount > 0.0f && m_handle != INVALID_HANDLE && !fn_710056A270(m_handle, 5, 0)) {
        m_frameCount -= info.m_deltaTime * 30.0f;
    }
}

GF_OBJ_HANDLE* GfWaveBattleAiData::getHandle() const { return m_handle; }

void GfWaveBattleAiData::setHandle(GF_OBJ_HANDLE* handle) { m_handle = handle; }

GF_OBJ_HANDLE* GfWaveBattleAiData::getHandleTarget() const {
    if (m_handle == INVALID_HANDLE) {
        return INVALID_HANDLE;
    }
    return fn_7100568DA0(fn_7100568E50(m_handle));
}

int GfWaveBattleAiData::getId() const { return m_id; }

}  // namespace gf
