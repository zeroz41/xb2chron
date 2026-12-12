// Switch 2 only (Mercenaries Plus): GfWaveBattleMenuCaller, the menus the wave battle shows over the battle (help
// HUD, common window, tips; see classes/gf/unit_710054C580.h).
#include "classes/gf/unit_710054C580.h"
#include "classes/gf/GfMenuCallContext.h"
#include "classes/gf/GfMenuManager.h"
#include "classes/gf/GfPause.h"
#include "classes/gf/unit_71004BDBA0.h"
#include "classes/gf/unit_71004CAAB0.h"
#include <cmath>

namespace gf {

GfWaveBattleMenuCaller::GfWaveBattleMenuCaller(GfGameWaveBattle* owner)
    : m_owner(owner), m_context(GfMenuCallContext::create()), m_pause(noPause()), m_kind(0), m_state(0),
      m_stopped(false) {
    m_requests.reserve(8);
}

GfWaveBattleMenuCaller::~GfWaveBattleMenuCaller() {
    if (m_context != nullptr) {
        m_context->release();
        m_context = nullptr;
    }
}

void GfWaveBattleMenuCaller::fn_710056CB40() {
    m_stopped = false;
}

// fn_710056CB50 (StateExecBattle's step) is not identical yet: wip/unit_710056C9E0.best.cpp (block layout of the
// help/tips close path and where the tips id's 0 is set differ)

bool GfWaveBattleMenuCaller::fn_710056CD00() const {
    return !m_requests.empty() || m_pause != noPause();
}

void GfWaveBattleMenuCaller::fn_710056CD20(int kind) {
    unsigned char request = kind;
    for (unsigned char queued : m_requests) {
        if (queued == request) {
            return;
        }
    }
    m_requests.push_back(request);
}

}  // namespace gf
