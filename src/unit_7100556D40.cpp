#include "classes/gf/unit_710054C580.h"
#include "classes/gf/GfObjManager.h"
#include "classes/gf/unit_71005BA290.h"

#include <cstring>

// The wave battle's object watcher (Switch 2 only, Mercenaries Plus): 87 slots for the objects it follows, the first
// six for the party. No symbol, RTTI or donor names its members.

namespace gf {

GfWaveBattleObjWatcher::GfWaveBattleObjWatcher() {
    std::memset(m_slots, 0, sizeof(m_slots));
    for (int i = 0; i < 87; i++) {
        m_slots[i].m_handle = reinterpret_cast<GF_OBJ_HANDLE*>(-1);
        m_slots[i].m_property = nullptr;
        m_slots[i].m_id = -1;
    }
    m_target = nullptr;
    m_active = false;
    m_idle = true;
    GfObjManager::addListener(this, static_cast<OBJEVT>(0));
}

GfWaveBattleObjWatcher::~GfWaveBattleObjWatcher() {
    GfObjManager::removeListener(this);
}

int GfWaveBattleObjWatcher::fn_7100556E20(GF_OBJ_HANDLE* handle) {
    if (handle == reinterpret_cast<GF_OBJ_HANDLE*>(-1)) {
        return -1;
    }
    int index = 0;
    for (Slot& slot : m_slots) {
        if (slot.m_handle == handle) {
            return index;
        }
        index++;
    }
    return -1;
}

int GfWaveBattleObjWatcher::fn_7100556E90() {
    int count = 0;
    for (int i = 0; i < 6; i++) {
        if (m_slots[i].m_handle != reinterpret_cast<GF_OBJ_HANDLE*>(-1)) {
            count++;
        }
    }
    return count;
}

GfWaveBattleObjWatcher::Slot* GfWaveBattleObjWatcher::fn_7100556F50(unsigned int index) {
    if (index < 87) {
        return &m_slots[index];
    }
    return nullptr;
}

bool GfWaveBattleObjWatcher::fn_7100557F50() {
    for (int i = 0; i < 6; i++) {
        if (m_slots[i].m_handle != reinterpret_cast<GF_OBJ_HANDLE*>(-1)) {
            return false;
        }
    }
    return true;
}

void GfWaveBattleObjWatcher::fn_7100558530(int mode) {
    if (m_active == true) {
        unsigned int padEnable = mode == 1 ? 0x3FFF : mode == 2 ? 0x3F00 : 0;
        for (int i = 0; i < 6; i++) {
            Slot& slot = m_slots[i];
            if (slot.m_handle != reinterpret_cast<GF_OBJ_HANDLE*>(-1) && slot.m_property != nullptr) {
                static_cast<TUnk_E3FD40*>(slot.m_property)->m_padEnable = padEnable;
            }
        }
    }
}

GfWaveBattleObjWatcher::Slot* GfWaveBattleObjWatcher::fn_7100558C10() {
    return m_target;
}

void GfWaveBattleObjWatcher::fn_7100558C90() {
    for (int i = 0; i < 6; i++) {
        Slot& slot = m_slots[i];
        if (slot.m_handle != reinterpret_cast<GF_OBJ_HANDLE*>(-1) && slot.m_property != nullptr) {
            static_cast<TUnk_E3FD40*>(slot.m_property)->fn_71005BBD80();
        }
    }
}

}  // namespace gf
